#!/bin/sh
# Build and install Open Lecture for the current user, including the launcher
# entry and icon set.  This is the recommended path on KDE Plasma, where the
# menu and taskbar read ~/.local/share/applications and ~/.local/share/icons.
#
#   ./packaging/install-local.sh          # build + install
#   ./packaging/install-local.sh --run    # ...then launch it

set -eu
. "$(dirname -- "$0")/common.sh"

prefix="${PREFIX:-$HOME/.local}"
bindir="$prefix/bin"
datadir="$prefix/share"
builddir="${BUILDDIR:-$ROOT/builddir-local}"
run_after=0
[ "${1:-}" = "--run" ] && run_after=1

if [ ! -f "$builddir/build.ninja" ]; then
    meson setup "$builddir" "$ROOT" \
        --buildtype=release --prefix="$prefix"
else
    meson configure "$builddir" -Dprefix="$prefix" >/dev/null
fi
ninja -C "$builddir" -j "$JOBS"
meson install -C "$builddir" --no-rebuild --quiet

# KDE launches Exec through the session PATH, which does not always contain
# ~/.local/bin.  Point the per-user entry at the installed binary directly.
desktop="$datadir/applications/com.openlecture.desktop"
if [ -f "$desktop" ]; then
    tmp="$desktop.tmp.$$"
    sed "s|^Exec=.*|Exec=$bindir/$PKG_NAME|" "$desktop" > "$tmp"
    mv "$tmp" "$desktop"
fi

if command -v update-desktop-database >/dev/null 2>&1; then
    update-desktop-database "$datadir/applications" >/dev/null 2>&1 || true
fi
if command -v gtk-update-icon-cache >/dev/null 2>&1; then
    gtk-update-icon-cache -f -t "$datadir/icons/hicolor" >/dev/null 2>&1 || true
fi

# Plasma caches the application menu; rebuild it so the entry appears without
# logging out.  Both Plasma 6 and Plasma 5 names are tried.
for sycoca in kbuildsycoca6 kbuildsycoca5; do
    if command -v "$sycoca" >/dev/null 2>&1; then
        "$sycoca" --noincremental >/dev/null 2>&1 || true
    fi
done

echo "Installed: $bindir/$PKG_NAME"
echo "Launcher:  $desktop"
echo "Run it from the application menu, or: $bindir/$PKG_NAME"
echo "yt-dlp is required for playback: https://github.com/yt-dlp/yt-dlp"

if [ "$run_after" -eq 1 ]; then
    exec "$bindir/$PKG_NAME"
fi
