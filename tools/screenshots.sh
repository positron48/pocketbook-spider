#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
for lang in en ru; do
    dest=docs/screenshots/$lang
    mkdir -p "$dest"
    for image in game wide menu; do
        cp "build/$lang/$image.png" "$dest/$image.png"
    done
    ffmpeg -v error -y -framerate 20/3 -i "build/$lang/victory-%02d.png" \
      -filter_complex '[0:v]split[a][b];[a]palettegen[p];[b][p]paletteuse' \
      -final_delay 160 -loop 0 "$dest/victory.gif"
done
