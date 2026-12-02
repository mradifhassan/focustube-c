#ifndef OPENLECTURE_ICON_RENDER_H
#define OPENLECTURE_ICON_RENDER_H

#include <gtk/gtk.h>
#include <cairo.h>

/*
 * Monochrome vector icons drawn with Cairo, either into a GdkTexture for
 * GtkImage/GtkButton or directly onto a cairo_t.
 */

typedef enum {
    FT_ICON_PLAY,
    FT_ICON_PAUSE,
    FT_ICON_STOP,
    FT_ICON_CLOSE,
    FT_ICON_SEARCH,
    FT_ICON_BACK,
    FT_ICON_REPEAT,
    FT_ICON_SHUFFLE,
    FT_ICON_FAVORITE,
    FT_ICON_SHARE,
    FT_ICON_DOWNLOAD,
    FT_ICON_SETTINGS,
    FT_ICON_MENU,
    FT_ICON_VIDEO,
    FT_ICON_CHANNEL,
} FtIconName;

/* Render an icon into a size x size GdkTexture. */
GdkTexture *ft_icon_render_texture(FtIconName name, gint size, const gchar *hex_color);

/* Draw an icon at (x, y) with the given size and RGBA colour. */
void ft_icon_render_cairo(cairo_t *cr, FtIconName name, gdouble x, gdouble y,
                          gdouble size, const gdouble *rgba);

#endif /* OPENLECTURE_ICON_RENDER_H */
