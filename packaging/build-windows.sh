#!/bin/sh
# Assemble a portable Windows bundle.  Run from an MSYS2 MINGW64 shell after
# "meson setup builddir && ninja -C builddir".
#
# The result is dist/OpenLecture/{bin,share,lib}; openlecture.exe finds the
# bundled GTK data, icons and gdk-pixbuf loaders at startup, and yt-dlp.exe is
# placed in bin/ by the release workflow.

set -eu

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
BUILDDIR=${BUILDDIR:-$ROOT/builddir}
OUT=${OUT:-$ROOT/dist/OpenLecture}
MINGW=${MINGW_PREFIX:-/mingw64}

[ -f "$BUILDDIR/openlecture.exe" ] || {
    echo "error: $BUILDDIR/openlecture.exe not found; build first" >&2
    exit 1
}

rm -rf "$OUT"
mkdir -p "$OUT/bin" "$OUT/share/icons" "$OUT/lib"

copy_dlls() {
    ldd "$1" 2>/dev/null |
        awk -v prefix="$MINGW" '$2 == "=>" && index($3, prefix) == 1 { print $3 }' |
        while IFS= read -r dll; do
            [ -n "$dll" ] || continue
            base=$(basename "$dll")
            [ -f "$OUT/bin/$base" ] || cp "$dll" "$OUT/bin/$base"
        done
}

cp "$BUILDDIR/openlecture.exe" "$OUT/bin/"
copy_dlls "$BUILDDIR/openlecture.exe"

# gdk-pixbuf loaders are DLLs too, so their dependencies must be beside them.
if [ -d "$MINGW/lib/gdk-pixbuf-2.0" ]; then
    cp -a "$MINGW/lib/gdk-pixbuf-2.0" "$OUT/lib/"
    for loader in "$OUT"/lib/gdk-pixbuf-2.0/2.10.0/loaders/*.dll; do
        [ -f "$loader" ] || continue
        copy_dlls "$loader"
    done
fi
if [ -f "$MINGW/bin/gdk-pixbuf-query-loaders.exe" ]; then
    cp "$MINGW/bin/gdk-pixbuf-query-loaders.exe" "$OUT/bin/"
    copy_dlls "$MINGW/bin/gdk-pixbuf-query-loaders.exe"
fi

# Runtime data that GTK normally finds under its installation prefix.
for dir in glib-2.0 gtk-4.0 mime; do
    [ -d "$MINGW/share/$dir" ] && cp -a "$MINGW/share/$dir" "$OUT/share/"
done
if [ -d "$MINGW/share/icons/Adwaita" ]; then
    cp -a "$MINGW/share/icons/Adwaita" "$OUT/share/icons/"
fi
[ -d "$MINGW/etc/fonts" ] && cp -a "$MINGW/etc/fonts" "$OUT/etc/"
[ -d "$MINGW/lib/gio/modules" ] && {
    mkdir -p "$OUT/lib/gio"
    cp -a "$MINGW/lib/gio/modules" "$OUT/lib/gio/"
}

# A short readme makes the portable folder self-explanatory.
cat > "$OUT/README.txt" <<'EOF'
Open Lecture (Windows portable preview)

Run bin\openlecture.exe.  Keep the bin, lib and share folders together:
they contain the GTK4, SDL2 and FFmpeg runtime.  yt-dlp.exe is included in
bin\ and is required to resolve YouTube streams.

The build is unsigned; Windows SmartScreen may ask for confirmation.
EOF

echo "$OUT"
