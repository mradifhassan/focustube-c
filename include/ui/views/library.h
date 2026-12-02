#ifndef OPENLECTURE_VIEW_LIBRARY_H
#define OPENLECTURE_VIEW_LIBRARY_H

#include <gtk/gtk.h>
#include "app.h"

/* Builds the library / playlists page. */
GtkWidget *ft_view_library_new(FtApp *app);
void ft_view_library_update(GtkWidget *view, FtApp *app);

#endif /* OPENLECTURE_VIEW_LIBRARY_H */
