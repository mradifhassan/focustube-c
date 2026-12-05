# Open Lecture

Open Lecture is a native desktop client for educational YouTube lectures,
written in C with GTK4. It is a ground-up rewrite of the original Electron/React
UI using an event-driven, retained-widget architecture: no browser engine, no
JavaScript runtime, and no webview.

<p align="center">
  <img src="data/icons/hicolor/256x256/apps/openlecture.png" alt="Open Lecture" width="128">
</p>

![Home feed](docs/screenshots/home.png)

![Watch page](docs/screenshots/watch.png)

## Features

- **Retained GTK4 UI** — one page per view is built once and patched in place.
  Navigating or switching videos never tears down and rebuilds the widget tree.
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
  finished videos start over from the beginning.
- **Playback controls** — persistent volume and mute state, 0.75×–2× playback
  speed, a four-rung quality menu, and fullscreen playback.
- **Fast stream resolution** — yt-dlp results are cached in memory and on disk
  for four hours, concurrent requests are coalesced, and the next playlist item
  is pre-resolved in the background. The `mediaconnect` player client is tried
  first, with the default, TV, and Android clients as fallbacks.
- **Smooth playback** — video and audio inputs are probed in parallel with a
  small FFmpeg probe window, then buffered with a 16 MB I/O buffer and a
  three-second audio cushion. Frames use fast bilinear scaling to keep high
  resolutions responsive on modest hardware.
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

For a per-user install without `sudo`:

```bash
meson setup builddir --reconfigure --prefix="$HOME/.local"
meson install -C builddir
update-desktop-database ~/.local/share/applications
gtk-update-icon-cache -f -t ~/.local/share/icons/hicolor
```

Refresh the icon cache whenever the icons change; otherwise the panel keeps
showing the previously installed image.

Replacing `data/openlecture-logo.png`? Regenerate the committed hicolor
icon set with `data/render-icons.sh` (requires ImageMagick). Normal builds do
not need ImageMagick because the rendered PNGs are checked in.

The desktop entry is what lets the panel and task switcher associate the
running window with `openlecture.png`. When running straight from `builddir/`,
the window itself uses the logo but some panels show a generic executable icon
until the entry is installed.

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
   format ladder with json-c.
2. A successful response is cached for four hours in memory and in
   `~/.cache/openlecture/streams/`. A single entry covers every quality rung, so
   changing quality or reopening the app does not spawn another extractor.
3. The watch page passes the selected video/audio URLs to `player.c`, which
   opens both inputs concurrently with FFmpeg using a small probe/analyze
   window and a 16 MB I/O buffer.
4. A decode thread scales frames to BGRA and paces them against the audible
   SDL2 clock, keeping a three-second audio cushion for network and decode
   jitter. Seeking flushes stale packets and aborts a stalled network read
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
│   ├── openlecture.desktop  Desktop entry
│   ├── openlecture-logo.png Source logo
│   ├── render-icons.sh      Regenerates the hicolor icon set
│   └── icons/hicolor/       Application icon at standard sizes
├── include/                 Public headers and widget/view interfaces
│   ├── app.h                Application state and view routing
│   ├── api.h                Async API, stream ladder, resolver cache
│   ├── player.h             FFmpeg + SDL2 playback engine
│   └── ui/                  View and widget headers
├── src/
│   ├── main.c               GtkApplication entry point
│   ├── app.c                Shell, retained-view router, search state
│   ├── api.c                libcurl workers, yt-dlp resolver, disk cache
│   ├── player.c             Decode thread, A/V sync, seeking, buffering
│   ├── catalog.c            Built-in catalog + related-video engine
│   ├── catalog_data_gen.c   Generated catalog data
│   ├── router.c             Deep-link route parsing and hash sync
│   ├── storage.c            GKeyFile persistence
│   └── ui/
│       ├── widgets/         Video cards, seekbar, avatars, async thumbs
│       └── views/           Home, watch, search, channel, playlist, library
├── docs/screenshots/        README screenshots
├── gen_catalog.py           Catalog generator
└── builddir/                Meson build directory (generated)
```

## Testing

The binary includes two optional harnesses, both driven by environment
variables:

```bash
# Full UI smoke test: 183 checks over retained views, search restore,
# seek semantics, fullscreen auto-hide, and keyboard shortcuts.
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

The resolver prefers `$OPENLECTURE_YTDLP`, then `~/.local/bin/yt-dlp` (the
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
