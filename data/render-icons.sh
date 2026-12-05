#!/bin/sh
# Regenerate the hicolor application icon set from the source logo.
#
# Usage: data/render-icons.sh
#
# Requires ImageMagick 7 (magick) or ImageMagick 6 (convert).  The generated
# PNGs are committed to the repository so normal builds do not need
# ImageMagick; run this script only after replacing data/openlecture-logo.png.
set -eu

script_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
source_png="$script_dir/openlecture-logo.png"
icon_root="$script_dir/icons/hicolor"

if ! command -v magick >/dev/null 2>&1; then
    if command -v convert >/dev/null 2>&1; then
        magick() { convert "$@"; }
    else
        echo "error: ImageMagick (magick or convert) is required" >&2
        exit 1
    fi
fi

if [ ! -f "$source_png" ]; then
    echo "error: missing source logo: $source_png" >&2
    exit 1
fi

for size in 16 24 32 48 64 128 256 512; do
    out_dir="$icon_root/${size}x${size}/apps"
    mkdir -p "$out_dir"
    magick "$source_png" \
        -filter Lanczos \
        -resize "${size}x${size}" \
        -strip \
        -define png:compression-level=9 \
        "$out_dir/openlecture.png"
    printf 'rendered %s\n' "$out_dir/openlecture.png"
done
