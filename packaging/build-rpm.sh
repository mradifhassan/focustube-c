#!/bin/sh
# Build a Fedora/RHEL .rpm from the current source tree.
#
#   ./packaging/build-rpm.sh
#
# Requires rpmbuild (package "rpm-build" on Fedora, "rpm" on Debian/Ubuntu).

set -eu
. "$(dirname -- "$0")/common.sh"

command -v rpmbuild >/dev/null 2>&1 || {
    echo "error: rpmbuild is required (install rpm-build or rpm)" >&2
    exit 1
}

ensure_package_build
make_outdir

stage=$(mktemp -d "${TMPDIR:-/tmp}/openlecture-rpm.XXXXXX")
top=$(mktemp -d "${TMPDIR:-/tmp}/openlecture-rpmtop.XXXXXX")
trap 'rm -rf "$stage" "$top"' EXIT INT TERM
stage_tree "$stage"
mkdir -p "$top/SPECS" "$top/BUILD" "$top/RPMS" "$top/SRPMS"

spec="$top/SPECS/openlecture.spec"
cat > "$spec" <<EOF
Name:           $PKG_NAME
Version:        $VERSION
Release:        1
Summary:        Native GTK4 client for educational YouTube lectures
License:        AGPL-3.0-only
URL:            $PROJECT_URL
BuildArch:      $(uname -m)
Requires:       hicolor-icon-theme
Recommends:     yt-dlp

%description
Open Lecture plays lectures from the OnnoRokom, Alchemy, Logical Beliefs,
and One Hour Classroom catalogs with a lightweight GTK4 interface.  It uses
FFmpeg for playback, SDL2 for audio, and yt-dlp to resolve stream URLs.

%install
mkdir -p %{buildroot}
cp -a "$stage/usr" %{buildroot}/

%post
if command -v gtk-update-icon-cache >/dev/null 2>&1; then
    gtk-update-icon-cache -q -t %{_datadir}/icons/hicolor || true
fi
if command -v update-desktop-database >/dev/null 2>&1; then
    update-desktop-database -q %{_datadir}/applications || true
fi

%postun
if command -v gtk-update-icon-cache >/dev/null 2>&1; then
    gtk-update-icon-cache -q -t %{_datadir}/icons/hicolor || true
fi

%files
%{_bindir}/$PKG_NAME
%{_datadir}/applications/com.openlecture.desktop
%{_datadir}/icons/hicolor/*/apps/$PKG_NAME.png

%changelog
* $(date '+%a %b %d %Y') $MAINTAINER - $VERSION-1
- Release $VERSION
EOF

rpmbuild -bb \
    --define "_topdir $top" \
    --define "_rpmdir $OUTDIR" \
    --define "_build_id_links none" \
    "$spec" >/dev/null

# rpmbuild writes into an architecture subdirectory; flatten it.
built=$(find "$OUTDIR" -maxdepth 2 -name "$PKG_NAME-$VERSION-1.*.rpm" | head -n 1)
if [ -z "$built" ]; then
    echo "error: rpmbuild did not produce a package" >&2
    exit 1
fi
if [ "$(dirname "$built")" != "$OUTDIR" ]; then
    mv "$built" "$OUTDIR/"
    rmdir "$(dirname "$built")" 2>/dev/null || true
fi
echo "$OUTDIR/$(basename "$built")"
