import json
from pathlib import Path
import tempfile
from launcher import configure

with tempfile.TemporaryDirectory() as work:
    root = Path(work)
    desktop = root / "system/config/desktop"
    desktop.mkdir(parents=True)
    icons = root / "applications/icons"
    icons.mkdir(parents=True)
    (root / "applications/Spider.app").touch()
    for icon in Path("icons").glob("*.bmp"):
        (icons / icon.name).touch()
    path = desktop / "view.json"
    original = {
        "version": "8",
        "applications": {"PB_Chess": {"title": "Chess"}},
        "view": {"groups": [{"title": "@Games", "apps": ["PB_Chess"]}]},
    }
    path.write_text(json.dumps(original))
    configure(root, "en")
    configure(root, "en")
    assert len(list(desktop.glob("*.bak"))) == 1
    assert json.loads(next(desktop.glob("*.bak")).read_bytes()) == original
    assert (
        json.loads(path.read_bytes())["applications"]["U_Spider"]["title"] == "Spider"
    )
    configure(root, "ru")
    current = json.loads(path.read_bytes())
    assert current["applications"].pop("U_Spider")["title"] == "Паук"
    assert current["view"]["groups"][0]["apps"].pop() == "U_Spider"
    assert current == original
    path.write_bytes(b'{"version":"5"}')
    try:
        configure(root, "en")
    except ValueError:
        pass
    else:
        raise AssertionError("Unexpected desktop version accepted")
    assert path.read_bytes() == b'{"version":"5"}'
    print("Launcher integration OK")
