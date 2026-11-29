# meson.build — FocusTube pure C rewrite (GTK4 + SDL2 + Cairo + Pango + libcurl + json-c + sqlite3)
project('focustube-c', 'c',
  version: '3.0.0',
  license: 'AGPL-3.0',
  default_options: [
    'c_std=c11',
    'warning_level=1',
    'buildtype=release',
  ],
)

# ---------------------------------------------------------------- dependencies
gtk4_dep = dependency('gtk4', version: '>=4.0')
sdl2_dep = dependency('sdl2')
cairo_dep = dependency('cairo')
pango_dep = dependency('pango')
pangocairo_dep = dependency('pangocairo')
curl_dep = dependency('libcurl')
jsonc_dep = dependency('json-c')
glib_dep = dependency('glib-2.0', version: '>=2.60')
gobject_dep = dependency('gobject-2.0')
ffmpeg_deps = [
    dependency('libavformat'),
    dependency('libavcodec'),
    dependency('libswscale'),
    dependency('libswresample'),
    dependency('libavutil'),
]

# ---------------------------------------------------------------- include dirs
inc_dirs = include_directories('include')

# ---------------------------------------------------------------- sources
sources = [
  'src/main.c',
  'src/app.c',
  'src/smoke.c',
  'src/config.c',
  'src/storage.c',
  'src/api.c',
  'src/catalog.c',
  'src/catalog_data_gen.c',
  'src/router.c',
  'src/player.c',
  'src/ui/widgets/video_card.c',
  'src/ui/widgets/avatar.c',
  'src/ui/widgets/seekbar.c',
  'src/ui/widgets/icon_render.c',
  'src/ui/widgets/card_pool.c',
  'src/ui/widgets/flow_wrap.c',
  'src/ui/widgets/thumb_async.c',
  'src/ui/views/home.c',
  'src/ui/views/watch.c',
  'src/ui/views/search.c',
  'src/ui/views/channel.c',
  'src/ui/views/playlist.c',
  'src/ui/views/library.c',
  'src/ui/views/isolated.c',
]

# ---------------------------------------------------------------- executable
executable('focustube',
  sources,
  include_directories: inc_dirs,
  dependencies: [
    gtk4_dep, sdl2_dep, cairo_dep, pango_dep, pangocairo_dep,
    curl_dep, jsonc_dep, glib_dep, gobject_dep,
  ] + ffmpeg_deps,
)

# ---------------------------------------------------------------- install
install_subdir('data', install_dir: join_paths(get_option('datadir'), 'focustube'))
