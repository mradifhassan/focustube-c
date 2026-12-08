/*
 * Built-in catalog loader.  The seed data itself lives in one .c file per
 * channel; this file only adds each seed to the registry and converts the
 * seeds into the FtChannel/FtCatalog objects used by the application.
 */

#include "catalog_data.h"

extern const FtChannelSeed ft_channel_seed_onnorokom_pathshala;
extern const FtChannelSeed ft_channel_seed_khan_academy;
extern const FtChannelSeed ft_channel_seed_alchemy;
extern const FtChannelSeed ft_channel_seed_one_hour_classroom;
extern const FtChannelSeed ft_channel_seed_logical_beliefs;
extern const FtChannelSeed ft_channel_seed_organic_chemistry_tutor;
extern const FtChannelSeed ft_channel_seed_mit_ocw;

/* Add a channel by declaring its seed above and adding it to this array. */
const FtChannelSeed *const ft_catalog_channel_seeds[] = {
    &ft_channel_seed_onnorokom_pathshala,
    &ft_channel_seed_khan_academy,
    &ft_channel_seed_alchemy,
    &ft_channel_seed_one_hour_classroom,
    &ft_channel_seed_logical_beliefs,
    &ft_channel_seed_organic_chemistry_tutor,
    &ft_channel_seed_mit_ocw,
    NULL,
};

static FtChannel *
channel_from_seed(const FtChannelSeed *seed)
{
    FtChannel *ch = g_new0(FtChannel, 1);
    ch->id = g_strdup(seed->id);
    ch->url = g_strdup(seed->url);
    ch->name = g_strdup(seed->name);
    ch->handle = g_strdup(seed->handle);
    ch->avatar_color = g_strdup(seed->avatar_color);
    ch->initials = g_strdup(seed->initials);
    ch->subscriber_count =
        g_strdup(seed->subscriber_count ? seed->subscriber_count : "");
    ch->description = g_strdup(seed->description ? seed->description : "");
    return ch;
}

static FtVideo *
video_from_seed(const FtChannelSeed *channel, const FtVideoSeed *seed)
{
    FtVideo *v = ft_video_new();
    v->id = g_strdup(seed->id);
    v->title = g_strdup(seed->title);
    v->duration = g_strdup(seed->duration);
    v->thumbnail = g_strdup_printf("https://i.ytimg.com/vi/%s/hqdefault.jpg",
                                   seed->id);
    v->channel_id = g_strdup(channel->id);
    v->channel_name =
        g_strdup(seed->channel_name ? seed->channel_name
                                    : channel->video_channel_name);
    v->description = g_strdup(seed->description ? seed->description : "");
    v->avatar_color =
        g_strdup(seed->avatar_color ? seed->avatar_color
                                    : channel->video_avatar_color);
    v->initials =
        g_strdup(seed->initials ? seed->initials : channel->video_initials);
    return v;
}

static FtPlaylist *
playlist_from_seed(const FtChannelSeed *channel, const FtPlaylistSeed *seed)
{
    FtPlaylist *p = ft_playlist_new();
    p->id = g_strdup(seed->id);
    p->title = g_strdup(seed->title);
    p->channel_id = g_strdup(channel->id);
    p->channel_name = g_strdup(channel->video_channel_name);
    p->video_count = seed->video_count;

    if (seed->video_id_count > 0) {
        p->thumbnail = g_strdup_printf(
            "https://i.ytimg.com/vi/%s/hqdefault.jpg", seed->video_ids[0]);
    } else {
        p->thumbnail = g_strdup("");
    }

    for (guint i = 0; i < seed->video_id_count; i++) {
        FtVideo *child = ft_video_new();
        child->id = g_strdup(seed->video_ids[i]);
        p->videos = g_list_append(p->videos, child);
    }

    return p;
}

GList *
ft_catalog_get_subscribed_channels(void)
{
    GList *list = NULL;

    for (const FtChannelSeed *const *it = ft_catalog_channel_seeds; *it; it++)
        list = g_list_append(list, channel_from_seed(*it));

    return list;
}

GHashTable *
ft_catalog_get_builtin_catalog(void)
{
    GHashTable *catalog = g_hash_table_new_full(g_str_hash, g_str_equal,
                                                g_free,
                                                (GDestroyNotify)ft_catalog_free);

    for (const FtChannelSeed *const *it = ft_catalog_channel_seeds; *it; it++) {
        const FtChannelSeed *seed = *it;
        FtCatalog *cat = ft_catalog_new(seed->id);

        for (guint i = 0; i < seed->video_count; i++)
            cat->videos = g_list_append(cat->videos,
                                        video_from_seed(seed, &seed->videos[i]));

        for (guint i = 0; i < seed->playlist_count; i++)
            cat->playlists = g_list_append(
                cat->playlists, playlist_from_seed(seed, &seed->playlists[i]));

        g_hash_table_insert(catalog, g_strdup(cat->channel_id), cat);
    }

    return catalog;
}
