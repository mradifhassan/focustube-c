#ifndef OPENLECTURE_VIEW_PLAYLIST_H
#define OPENLECTURE_VIEW_PLAYLIST_H

#include <gtk/gtk.h>
#include "app.h"

/* Builds the playlist detail page (video queue in a playlist). */
GtkWidget *ft_view_playlist_new(FtApp *app, FtPlaylist *playlist);
void ft_view_playlist_update(GtkWidget *view, FtApp *app);

#endif /* OPENLECTURE_VIEW_PLAYLIST_H */
