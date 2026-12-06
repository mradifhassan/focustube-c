#!/bin/sh
# Shared settings for the Open Lecture release packagers.
# Sourced by packaging/build-*.sh; not meant to be run directly.

set -eu

PKG_NAME=openlecture
APP_NAME="Open Lecture"
MAINTAINER="Muhammad Radif Hassan <m.radifhassan11@gmail.com>"
PROJECT_URL="https://github.com/mradifhassan/focustube-c"

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
VERSION=${VERSION:-$(sed -n "s/^  version: '\([^']*\)',/\1/p" "$ROOT/meson.build" | head -n 1)}
BUILDDIR=${BUILDDIR:-$ROOT/builddir-package}
OUTDIR=${OUTDIR:-$ROOT/dist}
JOBS=${JOBS:-$(getconf _NPROCESSORS_ONLN 2>/dev/null || echo 2)}

if [ -z "$VERSION" ]; then
    echo "error: could not read the project version from meson.build" >&2
    exit 1
fi

# Build once with the prefix a distro package expects.  The regular developer
# builddir keeps its /usr/local prefix, so the two never fight.
ensure_package_build() {
    if [ ! -f "$BUILDDIR/build.ninja" ]; then
        meson setup "$BUILDDIR" "$ROOT" \
            --buildtype=release --prefix=/usr
    fi
    meson configure "$BUILDDIR" -Dprefix=/usr >/dev/null
    ninja -C "$BUILDDIR" -j "$JOBS"
}

# stage_tree <dir>: install the built files under <dir>/usr.
stage_tree() {
    stage=$1
    rm -rf "$stage"
    mkdir -p "$stage"
    DESTDIR="$stage" meson install -C "$BUILDDIR" \
        --no-rebuild --quiet
}

make_outdir() {
    mkdir -p "$OUTDIR"
}

size_kib() {
    du -sk "$1" | cut -f1
}
