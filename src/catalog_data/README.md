# Built-in catalog data

Each channel has its own C file in this directory.  The rest of the
application never reads these seed tables directly: `registry.c` converts them
into the `FtChannel` and `FtCatalog` objects defined in `include/catalog.h`.

Keeping the data split this way means a new video, playlist, or channel only
touches the relevant file instead of one generated 38k-line source file.

## Add or edit a video

Find the channel's `videos[]` array and add a record:

```c
FT_SEED_VIDEO("VIDEO_ID", "Video title", "12:34",
              "Description text\nSubject: Physics\nClass: HSC"),
```

- `VIDEO_ID` is the 11-character YouTube id.  The thumbnail is derived as
  `https://i.ytimg.com/vi/VIDEO_ID/hqdefault.jpg`.
- Duration is a display string such as `"9:54"` or `"1:02:11"`.
- The channel id, channel name, avatar color, and initials come from the
  channel seed at the bottom of the file.
- The description can contain `Subject: ...` and other lines; the home feed
  uses the subject line for filtering.
- For an individual video that belongs to a different display channel, use
  `FT_SEED_VIDEO_NAMED(..., "Other channel name")`.  To override the color or
  initials as well, use `FT_SEED_VIDEO_CUSTOM(...)`.

Records are read in array order.  Duplicate ids are allowed, matching the
original catalog where two videos appeared twice.

## Add or edit a playlist

Playlists hold a list of video ids.  Define the id array first, then add one
`FT_SEED_PLAYLIST` entry to `playlists[]`:

```c
static const char *const playlist_82_videos[] = {
    "firstVideoId", "secondVideoId", "thirdVideoId",
};

static const FtPlaylistSeed playlists[] = {
    /* ... */
    FT_SEED_PLAYLIST("Playlist_Id", "Playlist title", playlist_82_videos),
};
```

The card thumbnail comes from the first video id and the displayed video count
comes from the array length.  If a legacy playlist intentionally stores a
different count, use `FT_SEED_PLAYLIST_COUNT("id", "title", 12, ids)`.

## Add a channel

1. Copy the closest existing channel file (for example `khan_academy.c`) to a
   new file, e.g. `my_channel.c`.
2. Change the `ft_channel_seed_my_channel` record and its `videos[]` /
   `playlists[]` arrays.  Keep the seed name unique.
3. Add the new file to this directory's `meson.build`.
4. Declare the seed and add it to `ft_catalog_channel_seeds[]` in `registry.c`.
   The array order is the order shown on the Channels page.
5. Re-run `meson setup --reconfigure builddir` (or simply run `ninja`, which
   reconfigure automatically after a `meson.build` change) and rebuild.

No routing, UI, or catalog code changes are needed.  A channel file exports
exactly one `const FtChannelSeed ft_channel_seed_<name>` symbol.

## Legacy notes

The original Electron data contained a few quirks that are preserved here:

- Some OnnoRokom Pathshala videos use the display channel
  `Bangladesh Olympiad on Astronomy and Astrophysics`.
- One old record has a truncated channel name and `bg-reg-600`.
- A handful of descriptions contain literal `\n` text rather than newlines.
- `Physics_Current_Electricity_07` stores 12 as its video count while listing
  13 ids; it uses `FT_SEED_PLAYLIST_COUNT`.
