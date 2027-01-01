"""Optional desktop integration for PocketBook view.json version 8."""

import argparse
import json
import os
from pathlib import Path
import tempfile


def entry(lang):
    return {
        "path": "/mnt/ext1/applications/Spider.app",
        "title": {"en": "Spider", "ru": "Паук"}[lang],
        "icon": "/mnt/ext1/applications/icons/desktop_app_spider.bmp",
        "focused_icon": "/mnt/ext1/applications/icons/desktop_app_spider_f.bmp",
    }


def configure(root, lang):
    path = root / "system/config/desktop/view.json"
    original = path.read_bytes()
    config = json.loads(original)
    if str(config.get("version")) != "8":
        raise ValueError("Expected view.json version 8")
    applications = config["applications"]
    groups = config["view"]["groups"]
    (games,) = [g for g in groups if g.get("title") == "@Games"]
    item = entry(lang)
    for key in ("path", "icon", "focused_icon"):
        file = root / item[key].removeprefix("/mnt/ext1/")
        if not file.is_file():
            raise FileNotFoundError(file)
    name = "U_Spider"
    if name in applications and applications[name].get("path") != item["path"]:
        raise ValueError("U_Spider already points to another application")
    if any(name in g.get("apps", []) for g in groups if g is not games):
        raise ValueError("U_Spider already belongs to another group")
    applications.setdefault(name, {}).update(item)
    items = games.setdefault("apps", [])
    if name not in items:
        items.append(name)
    if config == json.loads(original):
        print("Already configured / Уже настроено")
        return
    with tempfile.NamedTemporaryFile(
        dir=path.parent, prefix="view.spider-", suffix=".bak", delete=False
    ) as copy:
        copy.write(original)
    print("Backup / Резервная копия", copy.name)
    with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as temp:
        tmp = Path(temp.name)
        temp.write((json.dumps(config, ensure_ascii=False, indent=4) + "\n").encode())
    try:
        if path.read_bytes() != original or json.loads(tmp.read_bytes()) != config:
            raise ValueError("Config changed during update")
        os.replace(tmp, path)
    finally:
        tmp.unlink(missing_ok=True)
    print("Updated / Обновлено", path)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "reader", type=Path, help="Mounted reader root, e.g. /Volumes/PB629"
    )
    parser.add_argument("language", choices=["en", "ru"])
    args = parser.parse_args()
    configure(args.reader, args.language)
