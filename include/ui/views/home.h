#ifndef OPENLECTURE_VIEW_HOME_H
#define OPENLECTURE_VIEW_HOME_H

#include <gtk/gtk.h>
#include "app.h"

/* Builds the home view (category filter pills + paged video grid).
 * Returns a GtkWidget* to push onto the GtkStack. */
GtkWidget *ft_view_home_new(FtApp *app);

/* Patches the retained home view from current app state.  Never destroys or
 * recreates the view. */
void ft_view_home_update(GtkWidget *view, FtApp *app);

#endif /* OPENLECTURE_VIEW_HOME_H */
