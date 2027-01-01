#!/bin/sh
set -eu
cd "$(dirname "$0")"
mkdir -p build
cc -std=c11 -O1 -g -Wall -Wextra -fsanitize=address,undefined test.c -o build/test
build/test
for lang in en ru; do
    python3 simulate.py "$lang"
done
cmp build/en/fixture.bin build/ru/fixture.bin
python3 tools/test_launcher.py
