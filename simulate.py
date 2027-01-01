from elftools.elf.elffile import ELFFile
import unicorn as u
from unicorn.arm_const import *
from PIL import Image, ImageDraw, ImageFont
import random, struct, re, sys
from pathlib import Path

lang = sys.argv[1]
assert lang in ("ru", "en")
outdir = Path("build") / lang


def tr(ru, en):
    return ru if lang == "ru" else en


def font_file(bold):
    for prefix, regular, heavy in [
        ("/System/Library/Fonts/Supplemental", "Arial.ttf", "Arial Bold.ttf"),
        (
            "/usr/share/fonts/truetype/liberation2",
            "LiberationSans-Regular.ttf",
            "LiberationSans-Bold.ttf",
        ),
        (
            "/usr/share/fonts/truetype/liberation",
            "LiberationSans-Regular.ttf",
            "LiberationSans-Bold.ttf",
        ),
    ]:
        file = Path(prefix) / (heavy if bold else regular)
        if file.exists():
            return str(file)
    raise RuntimeError("Install Arial or Liberation Sans")


cpu = u.Uc(u.UC_ARCH_ARM, u.UC_MODE_ARM)
cpu.mem_map(0x10000, 0x3F0000)
cpu.reg_write(UC_ARM_REG_C1_C0_2, 0xF << 20)
cpu.reg_write(UC_ARM_REG_FPEXC, 1 << 30)


def put(addr, v):
    cpu.mem_write(addr, struct.pack("<I", v))


def get(addr):
    return struct.unpack("<I", cpu.mem_read(addr, 4))[0]


def string(addr):
    return bytes(cpu.mem_read(addr, 240)).split(b"\0")[0].decode()


links = {}
with open(outdir / "Spider.app", "rb") as f:
    e = ELFFile(f)
    entry = e.header.e_entry
    for p in e.iter_segments():
        if p.header.p_type == "PT_LOAD":
            cpu.mem_write(p.header.p_vaddr, p.data())
    for r in e.get_section_by_name(".rel.plt").iter_relocations():
        name = e.get_section_by_name(".dynsym").get_symbol(r["r_info_sym"]).name
        addr = 0x100000 + 4 * len(links)
        links[addr] = name
        put(r["r_offset"], addr)
        put(addr, 0xE12FFF1E)
screen = Image.new("L", (758, 1024), 255)
d = ImageDraw.Draw(screen)
files = {}
trace = []
timer = None


def hook(cpu, pc, size, user):
    global handler, main, font, ink, readpath, trace, screen, d, timer
    a, b, c, z = [cpu.reg_read(UC_ARM_REG_R0 + i) for i in range(4)]
    sp = cpu.reg_read(UC_ARM_REG_SP)
    k = get(sp)
    fn = links[pc]
    out = 0
    if fn == "__libc_start_main":
        main = a
        cpu.emu_stop()
    elif fn == "InkViewMain":
        handler = a
        cpu.emu_stop()
    elif fn == "ScreenWidth":
        out = screen.width
    elif fn == "ScreenHeight":
        out = screen.height
    elif fn == "SetOrientation":
        screen = Image.new("L", (1024, 758) if a == 1 else (758, 1024), 255)
        d = ImageDraw.Draw(screen)
    elif fn == "strlen":
        out = len(string(a).encode())
    elif fn == "fputc":
        files[readpath] = bytes([a])
        out = a
    elif fn == "SetHardTimer":
        assert timer is None and c == 150
        timer = b
    elif fn == "ClearTimer":
        assert timer in (None, a)
        timer = None
    elif fn == "Stretch":
        stride, x, y, width, height, rot = [get(sp + i * 4) for i in range(6)]
        assert b == 8 and stride == width == c and z == height and rot == 0
        assert x + width <= screen.width and y + height <= screen.height
        screen.paste(
            Image.frombytes(
                "L", (width, height), bytes(cpu.mem_read(a, width * height))
            ),
            (x, y),
        )
    elif fn == "InvertArea":
        screen.paste(screen.crop((a, b, a + c, b + z)).point(lambda p: 255 - p), (a, b))
    elif fn == "time":
        out = 1700000000
    elif fn == "srand":
        random.seed(a)
    elif fn == "rand":
        out = random.randrange(2147483648)
    elif fn == "fopen":
        readpath = string(a)
        out = int(string(b) == "wb" or readpath in files)
    elif fn == "fwrite":
        files[readpath] = bytes(cpu.mem_read(a, b))
        out = 1
    elif fn == "fread":
        cpu.mem_write(a, files[readpath])
        out = 1
    elif fn == "rename":
        files[string(b)] = files.pop(string(a))
    elif fn == "snprintf":
        fmt = string(c)
        words = [z, get(sp), get(sp + 4)]
        vals = tuple(
            string(v) if t == "%s" else v
            for t, v in zip(re.findall(r"%[sud]", fmt), words)
        )
        msg = (fmt % vals).encode()
        cpu.mem_write(a, msg[: b - 1] + b"\0")
        out = len(msg)
    elif fn == "iv_get_default_font":
        out = a + 1
    elif fn == "OpenFont":
        out = a * 100 + b
    elif fn == "SetFont":
        font = ImageFont.truetype(font_file(a >= 200), a % 100)
        ink = b & 255
    elif fn == "ClearScreen":
        d.rectangle((0, 0, screen.width - 1, screen.height - 1), fill=255)
        trace = []
    elif fn == "DrawTextRect":
        trace.append(string(k))
        assert a + c <= screen.width and b + z <= screen.height
        assert font.getlength(string(k)) <= c + 2, (
            string(k),
            font.getlength(string(k)),
            c,
        )
        d.text((a + c // 2, b + z // 2), string(k), font=font, fill=ink, anchor="mm")
    elif fn == "DrawLine":
        d.line((a, b, c, z), fill=k & 255)
    elif fn == "FillArea":
        assert a + c <= screen.width and b + z <= screen.height and c > 0 and z > 0, (
            a,
            b,
            c,
            z,
        )
        d.rectangle((a, b, a + c - 1, b + z - 1), fill=k & 255)
    elif fn not in [
        "SetPanelType",
        "PartialUpdate",
        "FullUpdate",
        "fclose",
        "CloseApp",
        "CloseFont",
    ]:
        raise Exception(fn)
    cpu.reg_write(UC_ARM_REG_R0, out)


cpu.hook_add(u.UC_HOOK_CODE, hook, begin=0x100000, end=0x101000)


def run(addr, *args):
    cpu.reg_write(UC_ARM_REG_SP, 0x3FF000)
    cpu.reg_write(UC_ARM_REG_LR, 0x110000)
    for i, a in enumerate(args):
        cpu.reg_write(UC_ARM_REG_R0 + i, a)
    cpu.emu_start(addr, 0x110000, count=4000000)


def tap(x, y):
    run(handler, 29, x, y)


def boot():
    run(handler, 21, 0, 0)
    run(handler, 23, 0, 0)


def advance():
    global timer
    addr = timer
    timer = None
    assert addr
    run(addr)


run(entry)
run(main)
boot()
screen.save(outdir / "start.png")
assert trace[0] == tr("Паук", "Spider")
tap(112, 289)
tap(488, 260)
assert tr("1 ход", "1 move") in trace[1]
tap(110, 950)
assert tr("0 ходов", "0 moves") in trace[1]
tap(380, 950)
screen.save(outdir / "hint.png")
assert tr("Коснитесь столбца со стрелкой", "Tap the column with the arrow") in trace
tap(650, 950)
assert tr("Раздать (4)", "Deal (4)") in trace
screen.save(outdir / "deal.png")
tap(110, 950)
assert tr("Раздать (5)", "Deal (5)") in trace
tap(525, 50)
screen.save(outdir / "menu.png")
tap(390, 605)
assert tr("4 масти", "4 suits") in trace[1]
tap(620, 950)
screen.save(outdir / "suits.png")
saved = screen.tobytes()
run(handler, 22, 0, 0)
run(handler, 21, 0, 0)
run(handler, 23, 0, 0)
assert saved == screen.tobytes()
print("ARM startup, hint, deal, undo, new game, save and resume OK")
SAVE = "/mnt/ext1/system/config/spider-verse-v1.sav"
ROT = "/mnt/ext1/system/config/spider-verse.rotation"
# A reproducible first deal for save/restore and language switching tests.
files.clear()
boot()
original = files[SAVE]
(outdir / "fixture.bin").write_bytes(original)
other = Path("build") / tr("en", "ru") / "fixture.bin"
if other.exists():
    assert original == other.read_bytes()
    original = other.read_bytes()
files[SAVE] = original
boot()
assert files[SAVE] == original and tr("0 ходов", "0 moves") in trace[1]
screen.save(outdir / "saved.png")
tap(418, 50)
assert screen.width == 1024
screen.save(outdir / "landscape.png")
assert files[ROT] == b"\1"
tap(520, 700)
assert tr("Коснитесь столбца со стрелкой", "Tap the column with the arrow") in trace
tap(684, 40)
assert screen.width == 758
assert tr("Коснитесь столбца со стрелкой", "Tap the column with the arrow") in trace
tap(418, 50)
tap(895, 690)
assert tr("Раздать (4)", "Deal (4)") in trace
tap(110, 700)
assert files[SAVE] == original
run(handler, 22, 0, 0)
boot()
assert screen.width == 1024 and files[SAVE] == original
print("Existing save, rotate selected cards, deal/undo, orientation persistence OK")


def position(piles, done=0, suits=1):
    buf = bytearray(1120)
    struct.pack_into("<IBBB", buf, 0, 246, suits, 0, done)
    for i, cards in enumerate(piles):
        buf[7 + i] = len(cards)
        offset = 27 + 104 * i
        buf[offset : offset + len(cards)] = bytes(cards)
    return bytes(buf)


# Balanced two-suit layout with visible portraits.
front = [10, 11, 12, 23, 24, 25, 0, 14, 9, 21]
deck = list(range(26)) * 4
for a in front:
    deck.remove(a)
files[SAVE] = position([deck[i::10] + [a] for i, a in enumerate(front)], 0, 2)
boot()
screen.save(outdir / "portraits-wide.png")
tap(684, 40)
screen.save(outdir / "portraits.png")
# A mid-game screenshot, with all four suits and court cards.
front = [12, 10, 26, 37, 35, 16, 24, 7, 44, 28]
deck = list(range(52)) * 2
for a in front:
    deck.remove(a)
random.Random(23).shuffle(deck)
demo = bytearray(position([deck[i:64:10] + [a] for i, a in enumerate(front)], 0, 4))
struct.pack_into("<I", demo, 0, 38)
demo[5] = 3
demo[17:27] = bytes([4, 3, 2, 3, 4, 2, 4, 3, 1, 2])
demo[1067:1097] = bytes(deck[64:])
files[SAVE] = bytes(demo)
boot()
screen.save(outdir / "game.png")
tap(380, 950)
screen.save(outdir / "suggestion.png")
tap(418, 50)
screen.save(outdir / "wide.png")
for wide in [False, True]:
    files[ROT] = bytes([int(wide)])
    files[SAVE] = position([list(range(12, 0, -1)), [0]], 7)
    boot()
    assert screen.width == (1024 if wide else 758)
    screen.save(outdir / f"finish{wide}.png")
    tap(150 if wide else 115, 146)
    tap(53 if wide else 42, 280)
    assert timer and tr("Победа!", "You win!") in trace and files[SAVE][6] == 8
    if wide:
        screen.save(outdir / "victory-00.png")
    for i in range(1, 19):
        advance()
        if wide:
            screen.save(outdir / f"victory-{i:02}.png")
        if i in (4, 8, 12, 18):
            screen.save(outdir / f"win{wide}-{i}.png")
    assert timer is None
    tap(screen.width // 2, screen.height - 44)
    assert timer
    advance()
    tap(55, 315)
    assert not timer
    tap(100, screen.height - 44)
    assert files[SAVE][6] == 7
    print("Victory, 18 frames, replay, skip, undo OK", screen.size)
files[SAVE] = position(
    [list(range(13)) * 4 + [0] + list(range(12, 0, -1))] + [list(range(13))] * 3
)
boot()
assert any(k.startswith("+") for k in trace)
print("Dense column bounds OK")
