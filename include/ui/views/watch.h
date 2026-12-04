#ifndef OPENLECTURE_VIEW_WATCH_H
#define OPENLECTURE_VIEW_WATCH_H

#include <gtk/gtk.h>
#include "app.h"

/* Builds the watch page (player + title/channel/description + related/queue). */
GtkWidget *ft_view_watch_new(FtApp *app);
void ft_view_watch_update(GtkWidget *view, FtApp *app);

/* Leave cinema/fullscreen mode (called when navigating away). */
void ft_view_watch_exit_fullscreen(GtkWidget *view);

/* Persist the current playback position before the player is stopped. */
void ft_view_watch_save_progress(FtApp *app);

/* Keyboard playback controls (Space/k, Left/Right, Up/Down, f, Escape).
 * Returns TRUE when the key was consumed.  Implemented by the watch page so
 * the same logic serves both the app-level capture controller and the page's
 * GtkShortcutController. */
gboolean ft_view_watch_handle_key(FtApp *app, guint keyval);

/* Give the video surface keyboard focus (leaves the header search entry). */
void ft_view_watch_focus_player(FtApp *app);

/* Test hook: ignore real pointer motion so the auto-hide countdown can be
 * observed deterministically in the smoke harness.  Not used by the app. */
void ft_view_watch_debug_set_motion_enabled(gboolean enabled);

#endif /* OPENLECTURE_VIEW_WATCH_H */
