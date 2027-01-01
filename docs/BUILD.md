# Build and test · Сборка и тестирование

[English README](../README.md) · [Инструкция на русском](../README.ru.md)

The game is written in C and targets ARM Linux EABI with the PocketBook InkView API. The build downloads headers and a link stub from a [pinned revision of KOReader's InkView collection](https://github.com/koreader/pocketbook-inkview/tree/573e64298c47b1f8e444640d89e80df4b8e2808f/611) and checks their SHA-256 digests. The reader supplies the runtime libraries.

Игра написана на C для ARM Linux EABI и InkView. Сборка загружает заголовки и библиотеку-заглушку из зафиксированной версии коллекции InkView, затем сверяет SHA-256. При запуске используются библиотеки читалки.

## Requirements · Что понадобится

- macOS or Linux, Python 3.11–3.14 with venv, curl and a C compiler with AddressSanitizer and UndefinedBehaviorSanitizer.
- Arial on macOS or Liberation Sans on Linux for screenshots. FFmpeg is only needed to regenerate the GIFs.
- На macOS или Linux нужны Python 3.11–3.14 с venv, curl и компилятор C с поддержкой AddressSanitizer и UndefinedBehaviorSanitizer. Для снимков экрана нужны Arial или Liberation Sans, для анимации в README нужен FFmpeg.

```sh
python3 -m venv .venv
. .venv/bin/activate
python3 -m pip install -r requirements.txt
./build.sh
./test.sh
python3 tools/package.py
```

The two ARM binaries are in `build/en/` and `build/ru/`. The ZIPs and checksums are in `dist/`. The scripts never copy anything to a reader.

Готовые приложения находятся в `build/en/` и `build/ru/`, архивы и контрольные суммы в `dist/`. Скрипты сборки и тестов не обращаются к читалке.

## Tests and artwork · Тесты и графика

- `test.c` exercises the rules, card conservation, undo and winning moves across 300 deals.
- `simulate.py` executes the release binaries with Unicorn. It substitutes InkView and C library calls, checks both screen orientations, reads a generated save across languages, and captures the winning sequence. It cannot verify the hardware display driver.
- `tools/test_launcher.py` tests the optional menu helper on a temporary filesystem.
- `tools/screenshots.sh` updates both README galleries after the tests.
- `npm ci && npm run art` regenerates the embedded court cards and BMP icons from the original vector drawings. The generated files are included, so the standard build does not require Node.js.

Тесты проверяют правила, состав колоды и отмену на 300 раздачах. Эмулятор запускает ARM-файлы с имитацией InkView и системных функций. Он проверяет смену языка, ориентации и финальный ход. Скрипт настройки меню проходит проверку во временной папке. Для обновления снимков после тестов запустите `tools/screenshots.sh`. Перерисовать портреты и иконки можно командой `npm ci && npm run art`. Для обычной сборки Node.js не нужен.
