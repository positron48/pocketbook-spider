# Spider Solitaire for PocketBook

**English** · [Русский](README.ru.md)

Play Spider offline on a PocketBook Verse. Tap a card, then its destination. Choose one, two or four suits, rotate the board and pick up where you left off.

**[Download English ZIP](https://github.com/positron48/pocketbook-spider/releases/latest/download/Spider-PocketBook-en.zip)** · [Скачать русскую версию](https://github.com/positron48/pocketbook-spider/releases/latest/download/Spider-PocketBook-ru.zip) · [All releases and checksums](https://github.com/positron48/pocketbook-spider/releases)

<p>
  <img src="docs/screenshots/en/game.png" width="34%" alt="Portrait board with illustrated kings, queens and jacks">
  <img src="docs/screenshots/en/wide.png" width="62%" alt="Landscape board with a highlighted jack and an arrow under the suggested queen">
</p>

[Difficulty menu](docs/screenshots/en/menu.png) · [Watch the victory animation](docs/screenshots/en/victory.gif)

The screenshots come from the ARM builds running with simulated InkView drawing and touch input. Fonts and E Ink refresh timing vary on the reader.

## Compatibility

| Reader | Status |
| --- | --- |
| PocketBook Verse **PB629**, 6″, 8 GB, firmware **U629.6.11.2020** | Target device. The original Russian build ran on this reader. The launcher icon also worked. Both release builds passed emulator tests, including rotation and the victory sequence. |
| Other PB629 firmware, Verse Pro, Verse Lite, Era, Touch and InkPad | Untested. There is no verified minimum firmware version. |
| Android, iOS, Kindle, Kobo and desktop computers | Unsupported. The executable targets PocketBook Linux with InkView. |

The game targets a 758 × 1024 touchscreen, 32-bit ARM Linux and the InkView 6.11 API. It uses the reader's own fonts and libraries. It needs no Wi-Fi, account or firmware modification. This is an independent project.

## Install

1. Download **one** language ZIP above and extract it on your computer. The GitHub **Source code** archives contain the development files.
2. Connect the powered-on reader with a USB data cable and select **PC link** or **Data transfer**.
3. Copy `applications/Spider.app` from the ZIP into the **applications** folder at the root of the reader's **internal storage**. The resulting path must be `applications/Spider.app`. Keep the filename unchanged. On macOS, copy the file without opening it.
4. For a custom icon and a **Games** entry, follow the optional steps below before ejecting.
5. Safely eject the reader, unplug it and open **Applications**. Look for **Spider** or **@Spider**. If the menu has not refreshed, restart the reader.

## Optional icon and Games entry

Copy the two BMPs from `applications/icons/` into the same folder on the reader. Create that folder if necessary. Keep any existing icons. The following instructions cover `system/config/desktop/view.json` with **version 8**. Other menu versions may differ.

**With Python 3.9+** — open a terminal in the extracted ZIP folder. Run the helper on your computer with the reader's actual mount point and the language you downloaded.

```sh
python3 launcher.py /Volumes/PB629 en
```

On Windows, for example, use `py launcher.py E:/ en` if the reader is drive E. The helper adds the game to **Games** and saves the previous menu as `view.spider-*.bak` next to `view.json`. It leaves an already configured menu alone.

**Manual setup** — back up `view.json` on your computer. If `system` is hidden on macOS, press **⌘⇧.** in Finder.

1. Open `menu-entry.json` from the ZIP. Merge its `U_Spider` entry into the existing `applications` object in `view.json`.
2. Find the group with `"title": "@Games"` in `view.groups`. Add `"U_Spider"` once to its `apps` array.
3. Keep the other entries, check the commas and save as UTF-8. Eject and restart. If the menu breaks, restore the backup as `view.json`.

## Play

- **New** starts a fresh game after you choose a suit count. The first deal uses one suit.
- Tap a card or the top card of a descending same-suit run. Tap an underlined column to move it. You can build on a card one rank higher in any suit, or move to an empty column.
- **Deal** adds ten cards. Fill every empty column first. **Hint** cycles through moves. **Undo** goes back up to 256 moves during the current session.
- The rotate button beside **New** switches between portrait and landscape. The game remembers your choice. A `+N` badge counts compressed cards near the top of a very long column.
- Complete eight same-suit runs from king to ace to win. Tap the board to skip the animation or **Replay** to watch it again.

## Updates, language and removal

Both ZIPs use the same filename and save format. Exit the game, replace `Spider.app` with the other build and update the icons if needed. To change the launcher title too, run the helper with `ru` or `en`. The two builds share one installation.

The game saves after each move in `system/config/spider-verse-v1.sav`. Rotation is stored in `system/config/spider-verse.rotation`. Back up these files before resetting your reader.

To uninstall, remove `applications/Spider.app`, the two `desktop_app_spider*.bmp` files and the two `U_Spider` menu entries if you added them. Keep the save for a future reinstall, or delete both data files for a full reset.

**Two entries on macOS?** If the reader shows **@_Spider** as well as **@Spider**, remove only the hidden `applications/._Spider.app` metadata file on the reader. Keep `applications/Spider.app`.

[Build and test](docs/BUILD.md) · [PocketBook Verse manual](https://support.pocketbook-int.com/fw/629/u/6.10.1461/manual/User_Manual_Verse_EN.pdf) · [Launcher configuration reference](https://wiki.mobileread.com/wiki/Pocketbook_Configuration)
