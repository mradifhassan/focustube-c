#ifndef OPENLECTURE_CATALOG_DATA_H
#define OPENLECTURE_CATALOG_DATA_H

#include <glib.h>

#include "catalog.h"

/*
 * Seed records for the built-in catalog.  Each channel lives in its own
 * src/catalog_data/<channel>.c file; registry.c turns these records into the
 * FtChannel/FtCatalog objects used by the rest of the application.
 */

typedef struct {
    const char *id;
    const char *title;
    const char *duration;     /* "M:SS" */
    const char *description;  /* may carry a "Subject: ..." line */

    /* Optional per-video overrides. NULL inherits the channel defaults. */
    const char *channel_name;
    const char *avatar_color;
    const char *initials;
} FtVideoSeed;

typedef struct {
    const char *id;
    const char *title;
    guint video_count;        /* kept explicit for legacy playlists */
    const char *const *video_ids;
    guint video_id_count;
} FtPlaylistSeed;

typedef struct {
    const char *id;
    const char *url;
    const char *name;
    const char *handle;
    const char *avatar_color;
    const char *initials;
    const char *subscriber_count;
    const char *description;

    /* Defaults applied to this channel's video cards and playlists. */
    const char *video_channel_name;
    const char *video_avatar_color;
    const char *video_initials;

    const FtVideoSeed *videos;
    guint video_count;
    const FtPlaylistSeed *playlists;
    guint playlist_count;
} FtChannelSeed;

/* Common video metadata derives from the channel seed and the video id. */
#define FT_SEED_VIDEO(id_, title_, duration_, description_) \
    { .id = (id_), .title = (title_), .duration = (duration_), \
      .description = (description_) }

#define FT_SEED_VIDEO_NAMED(id_, title_, duration_, description_, name_) \
    { .id = (id_), .title = (title_), .duration = (duration_), \
      .description = (description_), .channel_name = (name_) }

#define FT_SEED_VIDEO_CUSTOM(id_, title_, duration_, description_, name_, \
                             color_, initials_) \
    { .id = (id_), .title = (title_), .duration = (duration_), \
      .description = (description_), .channel_name = (name_), \
      .avatar_color = (color_), .initials = (initials_) }

/* FT_SEED_PLAYLIST derives the displayed count; use _COUNT for the old
 * playlists whose stored count intentionally differs from the id list. */
#define FT_SEED_PLAYLIST(id_, title_, video_ids_) \
    { .id = (id_), .title = (title_), \
      .video_count = G_N_ELEMENTS(video_ids_), \
      .video_ids = (video_ids_), \
      .video_id_count = G_N_ELEMENTS(video_ids_) }

#define FT_SEED_PLAYLIST_COUNT(id_, title_, count_, video_ids_) \
    { .id = (id_), .title = (title_), .video_count = (count_), \
      .video_ids = (video_ids_), \
      .video_id_count = G_N_ELEMENTS(video_ids_) }

/* NULL-terminated registry defined in src/catalog_data/registry.c. */
extern const FtChannelSeed *const ft_catalog_channel_seeds[];

#endif /* OPENLECTURE_CATALOG_DATA_H */
