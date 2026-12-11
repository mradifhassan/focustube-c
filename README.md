# Open Lecture

Open Lecture is a native desktop client for educational YouTube lectures,
written in C with GTK4. It is a ground-up rewrite of the original Electron/React
UI using an event-driven, retained-widget architecture: no browser engine, no
JavaScript runtime, and no webview.

<p align="center">
  <img src="data/icons/hicolor/256x256/apps/openlecture.png" alt="Open Lecture" width="128">
</p>

[![Open Lecture demo](view/assets/promo.gif)](view/assets/promo.mp4)

*The demo plays automatically. Click it for the full-quality video with sound.*

## Download

Prebuilt packages are attached to the
[latest release](https://github.com/mradifhassan/focustube-c/releases/latest).
The native Linux build is the supported one; the Windows and macOS files are
preview bundles for testing.

| Platform | File | Install |
|----------|------|---------|
| Debian / Ubuntu | `openlecture_<version>_amd64.deb` | `sudo apt install ./openlecture_*.deb` |
| Fedora / RHEL | `openlecture-<version>-1.x86_64.rpm` | `sudo dnf install ./openlecture-*.rpm` |
| Arch Linux | `openlecture-<version>-1-x86_64.pkg.tar.zst` | `sudo pacman -U ./openlecture-*.pkg.tar.zst` |
| Windows (preview) | `OpenLecture-Setup-<version>.exe` | run the installer |
| Windows portable (preview) | `OpenLecture-<version>-windows-x64.zip` | unzip and run `bin\openlecture.exe` |
| macOS (preview) | `OpenLecture-<version>-macos.dmg` | drag **Open Lecture** to Applications |

Every build needs [`yt-dlp`](https://github.com/yt-dlp/yt-dlp); the Windows and
macOS bundles ship a copy, while Linux packages recommend the distro package.
The preview builds are unsigned, so SmartScreen/Gatekeeper may ask for
confirmation. On macOS, clear the download quarantine once:

```bash
xattr -dr com.apple.quarantine /Applications/Open\ Lecture.app
```

On KDE Plasma, GNOME, Xfce, and other freedesktop desktops the installed entry
appears in the application menu with the Open Lecture icon. The KDE menu cache
and hicolor icon cache are refreshed by the per-user installer below.

## Features

- **Retained GTK4 UI** — one page per view is built once and patched in place.
  Navigating or switching videos never tears down and rebuilds the widget tree.
- **Self-contained icon** — the logo and the 16–512 px hicolor icon set are
  compiled into the executable as a GResource, so a copied or portable binary
  still shows the Open Lecture icon in the launcher and task switcher.
- **Five-column HD grid** — strict 16:9 thumbnails, async loading, and a
  homogeneous layout that reflows cleanly on narrower windows. Thumbnails fall
  back from `maxresdefault` to `hqdefault` and `mqdefault` for older uploads;
  YouTube's 120x90 “maxres unavailable” placeholder is rejected by source size
  and evicted from the disk cache so the real artwork is fetched.
- **Mixed home feed** — exactly 20 videos per page, randomly interleaved across
  every added channel instead of a sequential catalog block.
- **Saved-playlist ordering** — Bangla and local educational playlists come
  first; known English channels (Khan Academy, MIT OCW, Organic Chemistry
  Tutor) are kept last.
- **Real playback** — FFmpeg demuxes and decodes the resolved streams and SDL2
  provides the audio output; video frames are uploaded as `GdkTexture`s.
- **Resume and watch history** — the last position is saved while you watch and
  restored when you return. Library shows a Continue Watching row with progress;
  finished videos start over from the beginning. Individual entries can be
  removed from history, or the whole list cleared after confirmation.
- **Playback controls** — persistent volume and mute state, 0.75×–2× playback
  speed, a four-rung quality menu, and fullscreen playback.
- **Fast stream resolution** — yt-dlp results are cached in memory and on disk
  for four hours, concurrent requests are coalesced, and the next playlist item
  is pre-resolved in the background. The `mediaconnect` player client is tried
  first, with the default, TV, and Android clients as fallbacks.
- **Smooth playback** — video and audio inputs are probed in parallel with a
  small FFmpeg probe window, then drained by per-input reader threads into
  compressed read-ahead queues (32 MiB video, 4 MiB audio). A one-second audio
  cushion absorbs short decode hiccups without letting sound run ahead of the
  picture. If a video input falls more than 1.5 seconds behind the audible
  audio clock, playback re-syncs to the audio position instead of freezing on a
  stale backlog. Frames use fast bilinear scaling to keep high resolutions
  responsive on modest hardware.
- **Hardware-friendly codecs** — the resolver prefers H.264 (`avc1`), then VP9,
  and never selects AV1. AV1 1080p60 cannot be software-decoded smoothly on
  typical machines, while H.264 is hardware-decoded by VAAPI when available.
- **Resilient high-quality loading** — HTTP inputs retry with backoff and enable
  FFmpeg reconnect handling. If a 1080p rung cannot open, playback steps down to
  the next available quality; expired signed URLs trigger a fresh resolver run.
  The buffering notice stays up until the first frame is actually on screen, and
  unrecoverable failures expose a Retry playback button.
- **Smooth seeking** — dragging only previews the playhead, release performs a
  single flushing seek, and the playhead stays on the requested position until
  the decode thread reaches it. An AVIO interrupt callback aborts stalled reads.
- **Keyboard controls** — playback shortcuts are handled at the window level in
  the capture phase and never fire while typing in the search box.
- **Playlist-aware queue** — Up Next follows the active playlist, repeat and
  shuffle are supported, and the queue is reused instead of rebuilt. The active
  row is automatically scrolled to the top of the sidebar.
- **Persistent state** — settings, playback preferences, watch history, and the
  catalog cache live in `~/.config/openlecture/openlecture.ini`.

## Requirements

Build dependencies:

| Dependency | Minimum / notes |
|------------|-----------------|
| GTK4 | 4.0 or newer |
| GLib / GObject | 2.60 or newer |
| SDL2 | audio output |
| Cairo, Pango, PangoCairo | custom widgets and thumbnails |
| libcurl | HTTP client |
| json-c | API response parsing |
| FFmpeg | libavformat, libavcodec, libswscale, libswresample, libavutil |
| Meson + Ninja | build system |
| A C11 compiler | GCC or Clang |

Runtime dependency:

- A current [`yt-dlp`](https://github.com/yt-dlp/yt-dlp) release. It resolves
  the direct video and audio URLs. Distribution packages are frequently months
  out of date and stop working when YouTube changes its player; the
  self-updating install in `~/.local/bin` is preferred.

Install examples:

```bash
# Debian / Ubuntu
sudo apt install build-essential meson ninja-build \
  libgtk-4-dev libsdl2-dev libcairo2-dev libpango1.0-dev \
  libcurl4-openssl-dev libjson-c-dev \
  libavformat-dev libavcodec-dev libswscale-dev \
  libswresample-dev libavutil-dev

# Fedora
sudo dnf install gcc meson ninja-build gtk4-devel SDL2-devel \
  cairo-devel pango-devel libcurl-devel json-c-devel ffmpeg-devel

# Arch Linux
sudo pacman -S base-devel meson ninja gtk4 sdl2 cairo pango curl json-c ffmpeg
```

Install a current yt-dlp without touching the system package:

```bash
curl -L https://github.com/yt-dlp/yt-dlp/releases/latest/download/yt-dlp \
  -o ~/.local/bin/yt-dlp
chmod +x ~/.local/bin/yt-dlp
~/.local/bin/yt-dlp -U
```

## Build and run

```bash
meson setup builddir --buildtype=release
ninja -C builddir
./builddir/openlecture
```

To install the binary, desktop entry, and icons system-wide:

```bash
sudo meson install -C builddir
sudo update-desktop-database /usr/local/share/applications
sudo gtk-update-icon-cache -f -t /usr/local/share/icons/hicolor
```

### Install for the current user (KDE Plasma and other desktops)

```bash
./packaging/install-local.sh          # build + install to ~/.local
./packaging/install-local.sh --run    # ...and launch it
```

The script installs the binary, `com.openlecture.desktop`, and the full icon
set under `~/.local`, then refreshes `update-desktop-database`,
`gtk-update-icon-cache`, and the Plasma menu cache (`kbuildsycoca6` or
`kbuildsycoca5`). On Plasma the launcher entry, taskbar grouping, and window
icon all resolve without a logout. The application ID is `com.openlecture`,
so Wayland matches its `com.openlecture.desktop` entry; the entry's
`StartupWMClass=openlecture` covers X11. The app ID must not include the
`.desktop` suffix, or Plasma and GNOME cannot associate the window with the
launcher and show a generic executable icon.

You can also install manually with Meson:

```bash
meson setup builddir --reconfigure --prefix="$HOME/.local"
meson install -C builddir
update-desktop-database ~/.local/share/applications
gtk-update-icon-cache -f -t ~/.local/share/icons/hicolor
kbuildsycoca6   # Plasma 6 menu cache, if present
```

Refresh the icon cache whenever the icons change; otherwise the panel keeps
showing the previously installed image.

Replacing `data/openlecture-logo.png`? Regenerate the committed hicolor
icon set with `data/render-icons.sh` (requires ImageMagick). Normal builds do
not need ImageMagick because the rendered PNGs are checked in. The icon and
logo are also embedded in the executable, so the window still has its icon when
run straight from `builddir/` or copied somewhere else.

### Build release packages

The `packaging/` scripts use the same source tree and write to `dist/`:

```bash
./packaging/build-deb.sh    # Debian / Ubuntu (.deb)
./packaging/build-rpm.sh    # Fedora / RHEL (.rpm, needs rpm-build)
./packaging/build-arch.sh   # Arch Linux (.pkg.tar.zst)
```

Windows and macOS bundles are assembled on their native CI runners by
`packaging/build-windows.sh` and `packaging/build-macos.sh`. Pushing a `v*` tag
runs `.github/workflows/release.yml`, which tests the UI under Xvfb, builds all
five package types, and attaches them to the GitHub release.

## Adding catalog content

The built-in catalog is split into one file per channel under
`src/catalog_data/`. Each channel file contains an editable `videos[]` array
and `playlists[]` array:

```c
FT_SEED_VIDEO("dQw4w9WgXcQ", "Video title", "3:33",
              "Description text\nSubject: Physics\nClass: HSC"),
```

Thumbnails are derived from the YouTube video id, and the channel id, name,
color, and initials are inherited from the channel seed at the bottom of the
file. To add a channel, copy a channel file, add it to
`src/catalog_data/meson.build`, and register its seed in
`src/catalog_data/registry.c`. No routing or UI code changes are needed. See
`src/catalog_data/README.md` for playlist syntax, per-video overrides, and
legacy data notes.

## Keyboard shortcuts

Shortcuts work while the watch page is active and are ignored whenever a text
entry (including the header search field) has focus.

| Key | Action |
|-----|--------|
| `Space` / `k` | Play or pause |
| `Left` / `Right` | Seek back / forward 10 seconds |
| `Up` / `Down` | Volume up / down 5% |
| `f` / `F11` | Toggle fullscreen |
| `Escape` | Leave fullscreen |

Clicking the video surface returns keyboard focus to the player. Clearing the
search box with `Backspace` or `Escape` restores the previous view (watch,
playlist, home, …) without interrupting playback.

## How playback works

1. `api.c` runs `yt-dlp -j --no-playlist` on a background thread and parses the
   format ladder with json-c. H.264 (`avc1`) wins, VP9 is the fallback, and AV1
   (`av01`) is excluded even when it is the only 1080p option; the audio track
   still prefers the creator's original mix or Bangla.
2. A successful response is cached for four hours in memory and in
   `~/.cache/openlecture/streams/`. A single entry covers every quality rung, so
   changing quality or reopening the app does not spawn another extractor.
3. The watch page passes the selected video/audio URLs to `player.c`, which
   opens both inputs concurrently with FFmpeg using a small probe/analyze
   window and reader threads feed compressed packet queues (32 MiB video,
   4 MiB audio) ahead of the decoder.
4. A decode thread scales frames to BGRA and paces them against the audible
   SDL2 clock, keeping a one-second audio cushion for network and decode
   jitter. If a video packet falls more than 1.5 seconds behind the audible
   clock, the player seeks to the audio position instead of showing a frozen
   backlog. Seeking flushes stale packets and aborts a stalled network read
   through an `AVIOInterruptCB`; the UI keeps the playhead on the requested
   target until the new position is decoded.
5. For playlists, the next item's formats are resolved after playback starts, so
   pressing Next opens instantly.

## Troubleshooting

### “all Invidious instances failed”

Open Lecture tries yt-dlp first. Public Invidious mirrors are only a fallback,
and many of them are routinely rate-limited, blocked, or offline. When both
paths fail the status message now includes the yt-dlp error as well.

On a fresh machine this almost always means yt-dlp is missing or too old:

```bash
command -v yt-dlp && yt-dlp --version
yt-dlp -v 'https://www.youtube.com/watch?v=dQw4w9WgXcQ'
```

If that prints “Sign in to confirm you’re not a bot”, YouTube is challenging the
network or the specific video. Update yt-dlp first; the resolver then tries the
`mediaconnect`, default, TV, and Android clients before giving up. Some videos
will still expose only lower resolutions without cookies.

Install or update yt-dlp as shown above, or point the app at a specific binary:

```bash
OPENLECTURE_YTDLP=/path/to/yt-dlp ./builddir/openlecture
```

If a stream resolves but playback stutters, check the connection speed and
whether the log reports `VAAPI` or a software decode path. The resolver cache is
safe to remove if a signed URL has expired early:

```bash
rm -rf ~/.cache/openlecture/streams
```

If yt-dlp itself works but the app reports a network error, check that the
machine can reach `www.youtube.com` and that no firewall is intercepting TLS.

## Project layout

```
openlecture/
├── meson.build              Build and install rules
├── data/
│   ├── com.openlecture.desktop  Desktop entry (matches app ID)
│   ├── openlecture.gresource.xml  Compiled-in logo and icon set
│   ├── openlecture-logo.png     Source logo
│   ├── openlecture.ico          Windows executable icon
│   ├── render-icons.sh          Regenerates the hicolor icon set
│   └── icons/hicolor/           Application icon at standard sizes
├── packaging/               deb/rpm/Arch/KDE/Windows/macOS packagers
├── .github/workflows/       Tagged-release package builds
├── include/                 Public headers and widget/view interfaces
│   ├── app.h                Application state and view routing
│   ├── api.h                Async API, stream ladder, resolver cache
│   ├── player.h             FFmpeg + SDL2 playback engine
│   └── ui/                  View and widget headers
├── src/
│   ├── main.c               GtkApplication entry point
│   ├── platform.c           Executable paths and portable bundle setup
│   ├── app.c                Shell, retained-view router, search state
│   ├── api.c                libcurl workers, yt-dlp resolver, disk cache
│   ├── player.c             Decode thread, A/V sync, seeking, buffering
│   ├── catalog.c            Catalog model + related-video engine
│   ├── catalog_data/        One editable seed file per channel
│   │   ├── README.md        How to add videos, playlists, and channels
│   │   ├── registry.c       Seed registry and catalog loader
│   │   ├── onnorokom_pathshala.c
│   │   ├── khan_academy.c
│   │   ├── alchemy.c
│   │   ├── one_hour_classroom.c
│   │   ├── logical_beliefs.c
│   │   ├── organic_chemistry_tutor.c
│   │   └── mit_ocw.c
│   ├── router.c             Deep-link route parsing and hash sync
│   ├── storage.c            GKeyFile persistence
│   └── ui/
│       ├── widgets/         Video cards, seekbar, avatars, async thumbs
│       └── views/           Home, watch, search, channel, playlist, library
├── docs/screenshots/        README screenshots
└── builddir/                Meson build directory (generated)
```

## Testing

The binary includes two optional harnesses, both driven by environment
variables:

```bash
# Full UI smoke test: 200 checks over retained views, search restore,
# seek semantics, fullscreen auto-hide, keyboard shortcuts, history removal,
# the AV1/VP9 resolver ladder, and the embedded icon set.
GDK_BACKEND=x11 OPENLECTURE_SMOKE=1 OPENLECTURE_CONTROLS_HIDE_MS=120 \
  timeout 90 ./builddir/openlecture

# Live player test: 27 checks covering resolution, the resolver cache,
# playback, pause, seek, resume, keyboard shortcuts, and a 1080p -> 720p
# quality switch.
GDK_BACKEND=x11 OPENLECTURE_PLAYER_TEST=dQw4w9WgXcQ \
  timeout 240 ./builddir/openlecture
```

The player test needs a public video whose resolved formats include 720p. The
UI harness expects the window to receive frames. On compositors that throttle
fully occluded windows, run it with `GDK_BACKEND=x11` or keep the test window
visible.

Useful environment variables:

| Variable | Effect |
|----------|--------|
| `OPENLECTURE_YTDLP=<path>` | Use a specific yt-dlp binary |
| `OPENLECTURE_DISABLE_PREFETCH=1` | Disable background next-item resolution |
| `OPENLECTURE_CONTROLS_HIDE_MS=<ms>` | Auto-hide delay for fullscreen controls |
| `OPENLECTURE_SMOKE=1` | Run the scripted UI test and quit |
| `OPENLECTURE_PLAYER_TEST=<id>` | Run the live playback test and quit |

The resolver prefers `$OPENLECTURE_YTDLP`, then a copy bundled beside the
executable (portable Windows/macOS builds), then `~/.local/bin/yt-dlp` (the
self-updating install), then `yt-dlp`/`yt-dlp_linux`/`youtube-dl` on `PATH`.

## Formatting

A `.clang-format` matching the project style (Allman braces, 4-space indent,
right-aligned pointers, 80 columns) is included:

```bash
find src include -name '*.[ch]' -print0 | xargs -0 clang-format -i
```

## License

Open Lecture is free software: you can redistribute it and/or modify it under
the terms of the GNU Affero General Public License as published by the Free
Software Foundation, either version 3 of the License, or (at your option) any
later version.

It is distributed in the hope that it will be useful, but **without any
warranty**; without even the implied warranty of merchantability or fitness for
a particular purpose. See [`LICENSE`](LICENSE) for the full text.
