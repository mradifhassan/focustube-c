# FocusTube

FocusTube is a native desktop YouTube client written in C with GTK4. It is a
ground-up rewrite of the original Electron/React UI using an event-driven,
retained-widget architecture: no browser engine, no JavaScript runtime, and no
webview.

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
- **Real playback** — FFmpeg demuxes/decodes the resolved streams and SDL2
  provides the audio output; video frames are uploaded as `GdkTexture`s.
- **Fast stream resolution** — yt-dlp results are cached in memory for four
  hours, concurrent requests are coalesced, and the next playlist item is
  pre-resolved in the background.
- **Smooth seeking** — dragging only previews the playhead, release performs a
  single flushing seek, and an AVIO interrupt callback aborts stalled reads.
- **Keyboard controls** — playback shortcuts are handled at the window level in
  the capture phase and never fire while typing in the search box.
- **Playlist-aware queue** — Up Next follows the active playlist, repeat and
  shuffle are supported, and the queue is reused instead of rebuilt. The active
  row is automatically scrolled to the top of the sidebar.
- **Persistent state** — settings, the last route, and the catalog cache live in
  `~/.config/focustube/focustube.ini`.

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

- [`yt-dlp`](https://github.com/yt-dlp/yt-dlp) must be available on `PATH`
  (or in `~/.local/bin`). It resolves the direct video/audio URLs.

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

## Build and run

```bash
meson setup builddir --buildtype=release
ninja -C builddir
./builddir/focustube
```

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
2. A successful response is cached for four hours. A single entry covers every
   quality rung, so changing quality does not spawn another extractor.
3. The watch page passes the selected video/audio URLs to `player.c`, which
   opens them with FFmpeg using a small probe/analyze window so playback starts
   after 1–2 seconds of buffering.
4. A decode thread scales frames to BGRA and paces them against the audible SDL2
   clock. Seeking flushes stale packets and aborts a stalled network read via an
   `AVIOInterruptCB`.
5. For playlists, the next item's formats are resolved after playback starts, so
   pressing Next opens instantly.

## Project layout

```
focustube-c/
├── meson.build              Build definition
├── include/                 Public headers and widget/view interfaces
│   ├── app.h                Application state and view routing
│   ├── api.h                Async API, stream ladder, resolver cache
│   ├── player.h             FFmpeg + SDL2 playback engine
│   └── ui/                  View and widget headers
├── src/
│   ├── main.c               GtkApplication entry point
│   ├── app.c                Shell, retained-view router, search state
│   ├── api.c                libcurl workers, yt-dlp resolver, cache
│   ├── player.c             Decode thread, A/V sync, seeking
│   ├── catalog.c            Built-in catalog + related-video engine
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
# Full UI smoke test: 179 checks over retained views, search restore,
# seek semantics, fullscreen auto-hide, and keyboard shortcuts.
FOCUSTUBE_SMOKE=1 FOCUSTUBE_CONTROLS_HIDE_MS=120 \
  timeout 90 ./builddir/focustube

# Live player test: 27 checks covering resolution, the memory cache,
# playback, pause, seek, resume, keyboard shortcuts, and a 1080p -> 720p
# quality switch.
FOCUSTUBE_PLAYER_TEST=DWCUCsXoMQc \
  timeout 240 ./builddir/focustube
```

Useful environment variables:

| Variable | Effect |
|----------|--------|
| `FOCUSTUBE_YTDLP=<path>` | Use a specific yt-dlp binary |
| `FOCUSTUBE_DISABLE_PREFETCH=1` | Disable background next-item resolution |
| `FOCUSTUBE_CONTROLS_HIDE_MS=<ms>` | Auto-hide delay for fullscreen controls |
| `FOCUSTUBE_SMOKE=1` | Run the scripted UI test and quit |
| `FOCUSTUBE_PLAYER_TEST=<id>` | Run the live playback test and quit |

The resolver prefers `$FOCUSTUBE_YTDLP`, then `~/.local/bin/yt-dlp` (the
self-updating install), then `yt-dlp`/`yt-dlp_linux`/`youtube-dl` on `PATH`.

## Formatting

A `.clang-format` matching the project style (Allman braces, 4-space indent,
right-aligned pointers, 80 columns) is included:

```bash
find src include -name '*.[ch]' -print0 | xargs -0 clang-format -i
```

## License

AGPL-3.0. See `meson.build` for the project metadata.
# focustube-c
