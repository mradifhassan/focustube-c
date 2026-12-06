#!/bin/sh
# Assemble OpenLecture.app and (when hdiutil is available) a .dmg.
# Run on macOS after "meson setup builddir && ninja -C builddir".

set -eu

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
BUILDDIR=${BUILDDIR:-$ROOT/builddir}
OUT=${OUT:-$ROOT/dist}
VERSION=$(sed -n "s/^  version: '\([^']*\)',/\1/p" "$ROOT/meson.build" | head -n 1)
BREW=$(brew --prefix)
APP="$OUT/OpenLecture.app"
CONTENTS="$APP/Contents"

command -v dylibbundler >/dev/null 2>&1 || {
    echo "error: dylibbundler is required (brew install dylibbundler)" >&2
    exit 1
}
[ -x "$BUILDDIR/openlecture" ] || {
    echo "error: $BUILDDIR/openlecture not found; build first" >&2
    exit 1
}

rm -rf "$APP"
mkdir -p "$CONTENTS/MacOS" "$CONTENTS/Frameworks" \
         "$CONTENTS/Resources/share" "$CONTENTS/Resources/lib" \
         "$CONTENTS/Resources/etc"

cp "$BUILDDIR/openlecture" "$CONTENTS/MacOS/openlecture"
cp "$BREW/bin/gdk-pixbuf-query-loaders" "$CONTENTS/MacOS/"

for dir in glib-2.0 gtk-4.0 mime icons; do
    [ -d "$BREW/share/$dir" ] && cp -a "$BREW/share/$dir" "$CONTENTS/Resources/share/"
done
[ -d "$BREW/lib/gdk-pixbuf-2.0" ] && \
    cp -a "$BREW/lib/gdk-pixbuf-2.0" "$CONTENTS/Resources/lib/"
[ -d "$BREW/lib/gio/modules" ] && {
    mkdir -p "$CONTENTS/Resources/lib/gio"
    cp -a "$BREW/lib/gio/modules" "$CONTENTS/Resources/lib/gio/"
}
[ -d "$BREW/lib/gtk-4.0" ] && \
    cp -a "$BREW/lib/gtk-4.0" "$CONTENTS/Resources/lib/"
[ -d "$BREW/etc/fonts" ] && cp -a "$BREW/etc/fonts" "$CONTENTS/Resources/etc/"
# The app also looks for yt-dlp in Resources/bin.
mkdir -p "$CONTENTS/Resources/bin"

# Collect every Mach-O file whose non-system dependencies need rewriting.
extra=""
for pattern in \
    "$CONTENTS/Resources/lib/gdk-pixbuf-2.0/2.10.0/loaders/"*.so \
    "$CONTENTS/Resources/lib/gio/modules/"*.so \
    "$CONTENTS/Resources/lib/gtk-4.0/"*.so; do
    for file in $pattern; do
        [ -f "$file" ] && extra="$extra -x $file"
    done
done

# shellcheck disable=SC2086
dylibbundler -od -b \
    -x "$CONTENTS/MacOS/openlecture" \
    -x "$CONTENTS/MacOS/gdk-pixbuf-query-loaders" \
    $extra \
    -d "$CONTENTS/Frameworks" \
    -p "@executable_path/../Frameworks"

# App icon from the already-rendered PNG sizes.
iconset="$OUT/OpenLecture.iconset"
rm -rf "$iconset"
mkdir -p "$iconset"
png="$ROOT/data/icons/hicolor"
cp "$png/16x16/apps/openlecture.png" "$iconset/icon_16x16.png"
cp "$png/32x32/apps/openlecture.png" "$iconset/icon_16x16@2x.png"
cp "$png/32x32/apps/openlecture.png" "$iconset/icon_32x32.png"
cp "$png/64x64/apps/openlecture.png" "$iconset/icon_32x32@2x.png"
cp "$png/128x128/apps/openlecture.png" "$iconset/icon_128x128.png"
cp "$png/256x256/apps/openlecture.png" "$iconset/icon_128x128@2x.png"
cp "$png/256x256/apps/openlecture.png" "$iconset/icon_256x256.png"
cp "$png/512x512/apps/openlecture.png" "$iconset/icon_256x256@2x.png"
cp "$png/512x512/apps/openlecture.png" "$iconset/icon_512x512.png"
# iconutil wants a 1024 px image for the @2x slot; upscale the 512 px source.
sips -z 1024 1024 "$png/512x512/apps/openlecture.png" \
    --out "$iconset/icon_512x512@2x.png" >/dev/null
iconutil -c icns "$iconset" -o "$CONTENTS/Resources/OpenLecture.icns"
rm -rf "$iconset"

cat > "$CONTENTS/Info.plist" <<EOF
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>CFBundleName</key><string>Open Lecture</string>
    <key>CFBundleDisplayName</key><string>Open Lecture</string>
    <key>CFBundleIdentifier</key><string>com.openlecture.desktop</string>
    <key>CFBundleExecutable</key><string>openlecture</string>
    <key>CFBundleIconFile</key><string>OpenLecture.icns</string>
    <key>CFBundlePackageType</key><string>APPL</string>
    <key>CFBundleShortVersionString</key><string>$VERSION</string>
    <key>CFBundleVersion</key><string>$VERSION</string>
    <key>LSMinimumSystemVersion</key><string>12.0</string>
    <key>NSHighResolutionCapable</key><true/>
    <key>NSRequiresAquaSystemAppearance</key><false/>
</dict>
</plist>
EOF
printf 'APPL????' > "$CONTENTS/PkgInfo"

# Ad-hoc signature keeps Apple Silicon happy.  Release builds are unsigned and
# not notarized; the README documents the quarantine bypass.
codesign --force --deep --sign - "$APP" >/dev/null 2>&1 || \
    echo "note: ad-hoc codesign failed; the app may need manual signing" >&2

echo "$APP"
