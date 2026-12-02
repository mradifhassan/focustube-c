#ifndef OPENLECTURE_STORAGE_H
#define OPENLECTURE_STORAGE_H

#include <glib.h>

#include "app.h"
#include "catalog.h"

/* GKeyFile-backed INI file in the user config directory. */
typedef struct {
    GKeyFile *keyfile;
    gchar *file_path;
} FtStorage;

gboolean ft_storage_open(const gchar *file_path, FtStorage *storage);
void ft_storage_close(FtStorage *storage);
gboolean ft_storage_save(FtStorage *storage);

gboolean ft_storage_load_setting(FtStorage *storage, const gchar *key, gchar **out_value);
gboolean ft_storage_save_setting(FtStorage *storage, const gchar *key, const gchar *value);

gboolean ft_storage_load_channels(FtStorage *storage, GList **out_channels);
gboolean ft_storage_save_channels(FtStorage *storage, GList *channels);

gboolean ft_storage_load_catalog_cache(FtStorage *storage, GHashTable **out_catalog);
gboolean ft_storage_save_catalog_cache(FtStorage *storage, GHashTable *catalog);

gboolean ft_storage_save_history(FtStorage *storage, const gchar *video_id,
                                 const gchar *title, const gchar *channel_id,
                                 const gchar *channel_name);
GList *ft_storage_load_history(FtStorage *storage);

/* User-created playlists. */
gboolean ft_storage_save_playlist(FtStorage *storage, FtPlaylist *pl);
gboolean ft_storage_delete_playlist(FtStorage *storage, const gchar *playlist_id);
GList *ft_storage_load_playlists(FtStorage *storage);

/* Last visited route, restored on startup. */
gboolean ft_storage_load_last_route(FtStorage *storage, gchar **out_route);
gboolean ft_storage_save_last_route(FtStorage *storage, const gchar *route);

#endif /* OPENLECTURE_STORAGE_H */
