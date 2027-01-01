#!/bin/sh
set -eu
cd "$(dirname "$0")"
sdk=build/611
base=https://raw.githubusercontent.com/koreader/pocketbook-inkview/573e64298c47b1f8e444640d89e80df4b8e2808f/611
mkdir -p "$sdk" build/include
while read -r hash file; do
    if [ ! -f "$sdk/$file" ]; then
        curl -fsSL --retry 3 "$base/$file" -o "$sdk/$file.part"
        mv "$sdk/$file.part" "$sdk/$file"
    fi
    python3 -c 'import hashlib,sys
if hashlib.sha256(open(sys.argv[1],"rb").read()).hexdigest()!=sys.argv[2]:
    sys.exit("Checksum mismatch: "+sys.argv[1])' "$sdk/$file" "$hash"
done < tools/inkview.sha256
# This public API header includes zlib but uses no zlib types.
sed '/^#include <zlib.h>/d' "$sdk/inkview.h" > build/include/inkview.h
for lang in en ru; do
    mkdir -p "build/$lang"
    flag=$(printf '%s' "$lang" | tr '[:lower:]' '[:upper:]')
    python3 -m ziglang cc -target arm-linux-gnueabi -mcpu=cortex_a7 -Os -Wall -Wextra \
        -Ibuild/include -I"$sdk" -D"SPIDER_$flag" spider.c "./$sdk/libinkview.so" -o "build/$lang/Spider.app"
done
