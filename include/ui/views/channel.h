#ifndef OPENLECTURE_VIEW_CHANNEL_H
#define OPENLECTURE_VIEW_CHANNEL_H

#include <gtk/gtk.h>
#include "app.h"

/* Builds the channel page (videos / playlists tabs). */
GtkWidget *ft_view_channel_new(FtApp *app, FtChannel *channel);
void ft_view_channel_update(GtkWidget *view, FtApp *app);

#endif /* OPENLECTURE_VIEW_CHANNEL_H */
