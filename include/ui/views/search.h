#ifndef OPENLECTURE_VIEW_SEARCH_H
#define OPENLECTURE_VIEW_SEARCH_H

#include <gtk/gtk.h>
#include "app.h"

typedef struct _SearchView SearchView;

/* Builds the search results page (playlists + videos sections). */
GtkWidget *ft_view_search_new(FtApp *app);
void ft_view_search_update(GtkWidget *view, FtApp *app);

#endif /* OPENLECTURE_VIEW_SEARCH_H */
