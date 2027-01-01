"""Build two installable archives from a strict list of release files."""

from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED
import hashlib
import json
from launcher import entry

dist = Path("dist")
dist.mkdir(exist_ok=True)
checks = []
for lang in ("en", "ru"):
    zip_path = dist / f"Spider-PocketBook-{lang}.zip"
    with ZipFile(zip_path, "w", compression=ZIP_DEFLATED) as z:
        z.write(f"build/{lang}/Spider.app", "applications/Spider.app")
        for icon in ("desktop_app_spider.bmp", "desktop_app_spider_f.bmp"):
            z.write(Path("icons") / icon, "applications/icons/" + icon)
        z.write("tools/launcher.py", "launcher.py")
        readme = Path("README.md" if lang == "en" else "README.ru.md").read_text(
            encoding="utf-8"
        )
        base = "https://github.com/positron48/pocketbook-spider/blob/main/"
        for prefix in ("README", "docs/"):
            readme = readme.replace("](" + prefix, "](" + base + prefix)
        readme = readme.replace(
            'src="docs/',
            'src="https://raw.githubusercontent.com/positron48/pocketbook-spider/main/docs/',
        )
        z.writestr("README.md", readme)
        z.writestr(
            "menu-entry.json",
            json.dumps({"U_Spider": entry(lang)}, indent=4, ensure_ascii=False) + "\n",
        )
    checks.append(
        hashlib.sha256(zip_path.read_bytes()).hexdigest() + "  " + zip_path.name
    )
(dist / "SHA256SUMS.txt").write_text("\n".join(checks) + "\n")
