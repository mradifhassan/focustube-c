#ifndef OPENLECTURE_SEEKBAR_H
#define OPENLECTURE_SEEKBAR_H

#include <gtk/gtk.h>
#include <cairo.h>
#include <pango/pangocairo.h>

/*
 * Cairo/Pango timeline scrubber showing the buffered range, the played range
 * and the playhead.  Supports click and drag seeking; "hover-changed" reports
 * the hover time and pixel position so the view can draw its preview pill.
 */

#define FT_TYPE_SEEKBAR ft_seekbar_get_type()
G_DECLARE_FINAL_TYPE (FtSeekbar, ft_seekbar, FT, SEEKBAR, GtkDrawingArea)

GtkWidget *ft_seekbar_new(void);

/* All times are in seconds. */
void ft_seekbar_set_duration(FtSeekbar *bar, gdouble duration);
void ft_seekbar_set_position(FtSeekbar *bar, gdouble position);

/* Buffered range, 0.0 .. duration. */
void ft_seekbar_set_buffered(FtSeekbar *bar, gdouble buffered);

gdouble ft_seekbar_get_duration(FtSeekbar *bar);
gdouble ft_seekbar_get_position(FtSeekbar *bar);

/* TRUE between press and release.  Progress timers use this to avoid
 * overwriting an in-progress drag with the old playback position. */
gboolean ft_seekbar_get_dragging(FtSeekbar *bar);

#define FT_SEEKBAR_SIGNAL_SEEK_REQUESTED "seek-requested"
/* (gboolean visible, gdouble seconds, gdouble x_pixels) */
#define FT_SEEKBAR_SIGNAL_HOVER_CHANGED "hover-changed"

#endif /* OPENLECTURE_SEEKBAR_H */
