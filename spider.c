#include <inkview.h>
#include "game.h"
#include "strings_ui.h"

#define SAVE "/mnt/ext1/system/config/spider-verse-v1.sav"
#define GRAY 0x777777
#define PALE 0xededed
#include "faces.h"
#define ROTFILE "/mnt/ext1/system/config/spider-verse.rotation"
static int wide, topY, height;
static int w, h, bar, menu, refresh, choice = -1, start, target = -1, cycle;
static int positions[10][104];
static const char *status = "";
static ifont *fonts[7];
static const char *ranks[] = {"A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};
static const char *levels[] = {"", TXT_LEVEL_ONE, TXT_LEVEL_TWO, "", TXT_LEVEL_FOUR};
static int minint(int a, int b) {
    return a < b ? a : b;
}
static int maxint(int a, int b) {
    return a > b ? a : b;
}
static int left(int c) {
    return 6 + c * (w - 12) / 10;
}
static void save(void) {
    FILE *f = fopen(SAVE ".tmp", "wb");
    if (f) {
        int ok = fwrite(&g, sizeof g, 1, f) == 1;
        if (!fclose(f) && ok && !rename(SAVE ".tmp", SAVE))
            return;
    }
    status = TXT_SAVE_ERROR;
}
static void load(void) {
    FILE *f = fopen(SAVE, "rb");
    if (f) {
        int ok = fread(&g, sizeof g, 1, f) == 1;
        fclose(f);
        if (ok && valid(&g))
            return;
    }
    newgame(1);
    save();
}
static void label(int x, int y, int width, int height, const char *s, int font, int color) {
    SetFont(fonts[font], color);
    DrawTextRect(x, y, width, height, s, ALIGN_CENTER | VALIGN_MIDDLE);
}
static void box(int x, int y, int width, int height, int edge, int fill, int border) {
    FillArea(x + 2, y, width - 4, height, edge);
    FillArea(x + 1, y + 1, width - 2, height - 2, edge);
    FillArea(x, y + 2, width, height - 4, edge);
    FillArea(x + border, y + border, width - border * 2, height - border * 2, fill);
}
static void button(int x, int y, int width, int height, const char *name, int active) {
    box(x, y, width, height, BLACK, active ? BLACK : WHITE, 2);
    label(x + 2, y, width - 4, height, name, 1, active ? WHITE : BLACK);
}
static void disk(int x, int y, int r, int color) {
    int dx = r;
    for (int i = 0; i <= r; i++) {
        while (dx * dx + i * i > r * r)
            dx--;
        FillArea(x - dx, y + i, 2 * dx + 1, 1, color);
        if (i)
            FillArea(x - dx, y - i, 2 * dx + 1, 1, color);
    }
}
static void emblem(int x, int y) {
    for (int s = -1; s <= 1; s += 2)
        for (int i = 0; i < 4; i++) {
            int dx = 15 + (i == 1 || i == 2 ? 5 : 0), dy = 10 * i - 16;
            for (int t = -1; t <= 1; t++) {
                DrawLine(x + s * 5, y + i * 4 - 7 + t, x + s * dx, y + dy + t, BLACK);
                DrawLine(x + s * dx, y + dy + t, x + s * (dx + 6), y + dy + (i < 2 ? -8 : 8) + t,
                         BLACK);
            }
        }
    disk(x, y - 10, 6, BLACK);
    disk(x, y + 5, 10, BLACK);
    disk(x - 3, y + 1, 2, WHITE);
}
static void pip(int x, int y, int r, int s, int color) {
    if (s == 0 || s == 1) {
        int d = s ? 1 : -1;
        for (int i = 0; i <= r; i++) {
            int t = i * 4 / 5;
            FillArea(x - t, y + d * (r - i), 2 * t + 1, 1, color);
        }
        disk(x - r / 2, y - d * r / 4, r / 2, color);
        disk(x + r / 2, y - d * r / 4, r / 2, color);
        if (s == 1 && color != WHITE)
            disk(x - r / 2, y - r / 3, r / 5, WHITE);
    } else if (s == 2) {
        disk(x, y - r / 2, r / 2, color);
        disk(x - r / 2, y + r / 4, r / 2, color);
        disk(x + r / 2, y + r / 4, r / 2, color);
    } else {
        for (int i = -r; i <= r; i++) {
            int t = (r - abs(i)) * 3 / 4;
            FillArea(x - t, y + i, 2 * t + 1, 1, color);
        }
    }
    if (s == 0 || s == 2)
        for (int i = 0; i <= r; i++) {
            int t = 1 + i * i / (3 * r);
            FillArea(x - t, y + i, 2 * t + 1, 1, color);
        }
}
static void face(int x, int y, int cw, Card card, int band, int last, int marked) {
    int ink = suit(card) % 2 ? 0x555555 : BLACK;
    int r = rankof(card);
    box(x, y, cw, last ? height : band + 4, BLACK, WHITE, 2);
    if (band >= 16) {
        int font = band < 28 ? 5 : band < 37 ? 0 : 3;
        label(x + 2, y + 1, cw - 28, band, ranks[r - 1], font, BLACK);
        pip(x + cw - 16, y + band / 2 + 1, minint(11, (band - 4) / 2), suit(card), ink);
    }
    if (last) {
        if (r >= 11) {
            int n = wide ? 76 : 60;
            const unsigned char *pixels = wide ? faces76[r - 11] : faces60[r - 11];
            Stretch(pixels, IMAGE_GRAY8, n, n, n, x + (cw - n) / 2, y + height - n - 5, n, n,
                    ROTATE0);
        } else
            pip(x + cw / 2, y + (height + band) / 2 - 2, wide ? 27 : 22, suit(card), ink);
    }
    if (marked)
        InvertArea(x + 2, y + 2, cw - 4, (last ? height - 4 : band - 2));
}
static void column(int c) {
    int x = left(c) + 2, cw = left(c + 1) - x - 2, n = g.count[c], hidden = g.hidden[c];
    int room = bar - topY - height - 34;
    int down = minint(wide ? 16 : 25, room / (hidden + maxint(n - hidden - 1, 0) * 2 + 1));
    int open = maxint(0, n - hidden - 1);
    // Keep the movable tail selectable, even when earlier cards must be compressed.
    int tail = n ? n - 1 - first(c) : 0;
    int space = room - hidden * down;
    int gap = minint(wide ? 40 : 49, space / maxint(open, 1));
    int step = gap;
    if (gap < 26 && tail) {
        // Prefer visible ranks for all cards before giving the tail extra space.
        int reserve = (open - tail) * (gap >= 18 ? 18 : 2);
        if (open > tail)
            reserve = maxint(26, reserve);
        step = minint(26, (space - reserve) / tail);
        gap = (space - tail * step) / maxint(1, open - tail);
    }
    int folded = 0;
    if (gap < 16 && open > tail) {
        int available = space - tail * step - 26;
        folded = open - tail - maxint(0, available / 19);
        if (folded > 0)
            gap = 19;
    }
    int y = topY, end = y;
    if (!n)
        box(x, y, cw, height, GRAY, PALE, 2);
    for (int i = 0; i < n; i++) {
        positions[c][i] = end = y;
        int last = i == n - 1;
        if (i < hidden) {
            box(x, y, cw, down + 5, BLACK, WHITE, 2);
            if (down > 5)
                FillArea(x + 4, y + 4, cw - 8, down - 4, 0x444444);
            if (down >= 13)
                for (int j = 8; j < cw - 12; j += 10) {
                    DrawLine(x + j, y + 5, x + j + 4, y + 9, WHITE);
                    DrawLine(x + j + 4, y + 9, x + j, y + 13, WHITE);
                }
            y += down;
            continue;
        }
        if (i < hidden + folded) {
            if (i == hidden) {
                char total[12];
                snprintf(total, sizeof total, "+%d", folded);
                box(x, y, cw, 29, BLACK, PALE, 2);
                label(x, y, cw, 26, total, 5, BLACK);
            }
            if (i == hidden + folded - 1)
                y += 26;
            continue;
        }
        int band = last ? 42 : i >= n - 1 - tail ? step : gap;
        face(x, y, cw, g.pile[c][i], band, last, c == choice && i >= start);
        y += band;
    }
    if (choice >= 0 && legal((Move){choice, start, c})) {
        int bottom = end + height + 6;
        FillArea(x + 3, bottom, cw - 6, 5, BLACK);
        if (target == c)
            for (int i = 0; i < 14; i++)
                FillArea(x + cw / 2 - i, bottom + 8 + i, 2 * i + 1, 1, BLACK);
    }
}
static void geometry(void) {
    w = ScreenWidth();
    h = ScreenHeight();
    wide = w > h;
    bar = h - (wide ? 116 : 164);
    topY = wide ? 92 : 114;
    height = wide ? 124 : 108;
}
static void rotate(void) {
    unsigned char mode = wide ? ROTATE0 : ROTATE90;
    SetOrientation(mode);
    geometry();
    FILE *f = fopen(ROTFILE, "wb");
    if (f) {
        fwrite(&mode, 1, 1, f);
        fclose(f);
    }
}
static void rotation_button(void) {
    int cx = w - 340, cy = wide ? 40 : 49;
    box(cx - 37, cy - 32, 74, 64, BLACK, WHITE, 2);
    int dx = wide ? 11 : 18, dy = wide ? 18 : 11;
    box(cx - dx - 3, cy - dy + 3, 2 * dx, 2 * dy, BLACK, WHITE, 3);
    for (int t = 0; t < 3; t++) {
        DrawLine(cx + 4, cy - 21 + t, cx + 13, cy - 21 + t, BLACK);
        DrawLine(cx + 13, cy - 21 + t, cx + 23, cy - 11 + t, BLACK);
        DrawLine(cx + 23 - t, cy - 11, cx + 23 - t, cy - 4, BLACK);
    }
    for (int i = 0; i < 8; i++)
        FillArea(cx + 22 - i, cy - i, 2 * i + 1, 1, BLACK);
}
#define LAST_FRAME 18
static int frame = LAST_FRAME;
static void tick(void);
static void stop_animation(void) {
    if (frame < LAST_FRAME)
        ClearTimer(tick);
    frame = LAST_FRAME;
}
static void sparkle(int x, int y, int r) {
    for (int i = -r; i <= r; i++) {
        int half = (r - abs(i)) * (r - abs(i)) / r;
        FillArea(x - half, y + i, half * 2 + 1, 1, BLACK);
    }
}
static void victory(void) {
    int center = (topY + bar) / 2;
    int cw = wide ? 96 : 74, pitch = wide ? 112 : 87;
    int floor = center + (wide ? 50 : 90);
    int titleY = center - (wide ? 186 : 240);
    label(0, titleY, w, 84, TXT_WIN, 6, BLACK);
    label(0, titleY + 84, w, 52, TXT_ALL_DONE, 1, BLACK);
    for (int s = -1; s <= 1; s += 2) {
        sparkle(w / 2 + s * 176, titleY + 41, 13 + frame % 4);
        sparkle(w / 2 + s * 203, titleY + 14, 6 + frame % 3);
        sparkle(w / 2 + s * 222, titleY + 57, 8 + frame % 2);
    }
    // Four staggered pairs fly out from the centre, land and bounce once.
    for (int j = 3; j >= 0; j--) {
        int t = frame - 2 * (3 - j);
        if (t < 0)
            continue;
        int travel = minint(12, t);
        int lift = t <= 8 ? (wide ? 6 : 11) * t * (8 - t) : t < 12 ? 8 * (t - 8) * (12 - t) : 0;
        for (int s = -1; s <= 1; s += 2) {
            int x = w / 2 - cw / 2 + s * ((2 * j + 1) * pitch * travel / 24);
            int i = s < 0 ? 3 - j : 4 + j;
            int rank = (int[]){0, 10, 11, 12, 12, 11, 10, 0}[i];
            face(x, floor - lift, cw, rank + 13 * (i % g.suits), 42, 1, 0);
        }
    }
}
static void draw(int full) {
    char info[100];
    ClearScreen();
    int cy = wide ? 40 : 49;
    emblem(37, cy);
    label(67, cy - 40, 102, 80, TXT_TITLE, TITLE_FONT, BLACK);
    snprintf(info, sizeof info, MOVE_FORMAT, levels[g.suits], g.moves, move_suffix(g.moves));
    label(169, 0, w - 550, cy + 4, info, g.moves >= 10 && !wide ? 5 : 0, BLACK);
    for (int i = 0; i < 8; i++) {
        int x = 169 + (w - 550) / 2 - 88 + 23 * i;
        box(x, cy + 8, 15, 20, BLACK, i < g.done ? BLACK : WHITE, 2);
    }
    rotation_button();
    button(w - 291, cy - 32, 164, 64, TXT_NEW, 0);
    button(w - 117, cy - 32, 105, 64, TXT_EXIT, 0);
    FillArea(8, topY - (wide ? 10 : 18), w - 16, 2, BLACK);
    if (g.done == 8)
        victory();
    else
        for (int c = 0; c < 10; c++)
            column(c);
    FillArea(8, bar, w - 16, 2, BLACK);
    const char *message = *status ? status : choice >= 0 ? TXT_TAP_MARK : TXT_TAP_CARD;
    int bw = (w - 44) / 3, bh = wide ? 62 : 80, by = bar + (wide ? 46 : 70);
    if (g.done == 8)
        message = frame < LAST_FRAME ? TXT_SKIP : TXT_FINISHED;
    label(5, bar + 2, w - 10, by - bar - 4, message, wide ? 0 : 1, BLACK);
    button(12, by, bw, bh, TXT_UNDO, 0);
    button(22 + bw, by, bw, bh, g.done == 8 ? TXT_REPLAY : TXT_HINT, 0);
    snprintf(info, sizeof info, TXT_DEAL, g.rows);
    button(32 + 2 * bw, by, bw, bh, g.done == 8 ? TXT_NEW_GAME : info, g.rows > 0 || g.done == 8);
    if (menu) {
        int y = h / 2 - 264;
        FillArea(55, y - 9, w - 110, 546, WHITE);
        box(64, y, w - 128, 528, BLACK, WHITE, 4);
        label(68, y + 10, w - 136, 72, TXT_NEW_GAME, 4, BLACK);
        label(68, y + 82, w - 136, 44, g.done == 8 ? TXT_DIFFICULTY : TXT_REPLACE, 0, BLACK);
        const char *names[] = {TXT_LEVEL_ONE, TXT_LEVEL_TWO, TXT_LEVEL_FOUR, TXT_CONTINUE};
        if (g.done == 8)
            names[3] = TXT_BACK;
        for (int i = 0; i < 4; i++)
            button(100, y + 140 + i * 92, w - 200, 76, names[i], i == 3);
    }
    if (full || ++refresh >= 16) {
        FullUpdate();
        refresh = 0;
    } else
        PartialUpdate(0, 0, w, h);
}
static void tick(void) {
    if (frame >= LAST_FRAME || g.done != 8 || menu)
        return;
    if (++frame == LAST_FRAME) {
        draw(1);
        return;
    }
    FillArea(0, topY, w, bar - topY, WHITE);
    victory();
    PartialUpdate(0, topY, w, bar - topY);
    SetHardTimer("spider_victory", tick, 150);
}
static void celebrate(void) {
    stop_animation();
    frame = 0;
    draw(0);
    SetHardTimer("spider_victory", tick, 150);
}
static void reset_selection(void) {
    status = "";
    choice = target = -1;
    cycle = 0;
}
static void tap(int x, int y) {
    if (menu) {
        int dy = y - (h / 2 - 264 + 140);
        if (x >= 100 && x < w - 100 && dy >= 0 && dy < 4 * 92 && dy % 92 < 76) {
            int row = dy / 92;
            if (row < 3) {
                newgame(1 << row);
                reset_selection();
                save();
            }
            menu = 0;
        } else if (x < 64 || x > w - 64 || y < h / 2 - 264 || y > h / 2 + 264)
            menu = 0;
        draw(1);
        return;
    }
    if (frame < LAST_FRAME) {
        stop_animation();
        if (y >= topY - 8 && y < bar) {
            draw(1);
            return;
        }
        draw(1);
    }
    if (y < topY - 8) {
        if (x > w - 122) {
            CloseApp();
            return;
        }
        if (x >= w - 295) {
            menu = 1;
            draw(1);
        } else if (x >= w - 383) {
            rotate();
            draw(1);
        }
        return;
    }
    int won = g.done == 8;
    if (y >= bar + (wide ? 42 : 60)) {
        if (won && x >= w / 3) {
            if (x < 2 * w / 3)
                celebrate();
            else {
                menu = 1;
                draw(1);
            }
            return;
        }
        if (x < w / 3) {
            reset_selection();
            if (undo())
                save();
            else
                status = TXT_EMPTY_UNDO;
        } else if (x < 2 * w / 3) {
            Move options[1300];
            int n = hints(options);
            if (n) {
                Move m = options[cycle++ % n];
                choice = m.from;
                start = m.start;
                target = m.to;
                status = TXT_TAP_ARROW;
            } else {
                reset_selection();
                status = g.rows ? TXT_DEAL_NEXT : TXT_NO_MOVES;
            }
        } else {
            reset_selection();
            if (deal())
                save();
            else
                status = g.rows ? TXT_FILL : TXT_NO_STOCK;
        }
    } else if (y < bar && !won) {
        int c = 0;
        while (c < 9 && x >= left(c + 1))
            c++;
        int i = g.count[c] - 1;
        while (i > g.hidden[c] && y < positions[c][i])
            i--;
        if (choice >= 0 && play((Move){choice, start, c})) {
            reset_selection();
            save();
        } else if (c == choice && (i == start || y > positions[c][g.count[c] - 1] + height)) {
            reset_selection();
        } else if (i >= 0 && i >= first(c) && y >= positions[c][i] &&
                   y <= positions[c][g.count[c] - 1] + height) {
            reset_selection();
            choice = c;
            start = i;
            int dest = 0;
            for (int k = 0; k < 10; k++)
                dest += legal((Move){c, i, k});
            if (!dest)
                status = TXT_NO_TARGET;
        } else {
            reset_selection();
            if (i >= 0 && i < first(c))
                status = TXT_SAME_SUIT;
        }
    } else
        reset_selection();
    if (!won && g.done == 8)
        celebrate();
    else
        draw(0);
}
static int handler(int type, int a, int b) {
    switch (type) {
    case EVT_INIT: {
        SetPanelType(PANEL_DISABLED);
        unsigned char mode = ROTATE0;
        FILE *f = fopen(ROTFILE, "rb");
        if (f) {
            if (fread(&mode, 1, 1, f) != 1 || mode != ROTATE90)
                mode = ROTATE0;
            fclose(f);
        }
        if ((ScreenWidth() > ScreenHeight()) != (mode == ROTATE90))
            SetOrientation(mode);
        geometry();
        const int size[] = {22, 26, 28, 31, 38, 17, 56};
        for (int i = 0; i < 7; i++)
            fonts[i] = OpenFont(i >= 3 ? DEFAULTFONTB : DEFAULTFONT, size[i], 1);
        srand((unsigned)time(NULL));
        load();
        break;
    }
    case EVT_SHOW:
    case EVT_REPAINT:
        geometry();
        draw(1);
        break;
    case EVT_HIDE:
    case EVT_BACKGROUND:
        stop_animation();
        break;
    case EVT_POINTERUP:
        tap(a, b);
        break;
    case EVT_KEYPRESS:
        if (a == IV_KEY_BACK) {
            if (frame < LAST_FRAME) {
                stop_animation();
                draw(1);
            } else if (menu || choice >= 0) {
                menu = 0;
                reset_selection();
                draw(1);
            } else
                CloseApp();
        }
        break;
    case EVT_EXIT:
        stop_animation();
        save();
        for (int i = 0; i < 7; i++)
            if (fonts[i])
                CloseFont(fonts[i]);
        break;
    }
    return 0;
}
int main(void) {
    InkViewMain(handler);
    return 0;
}
