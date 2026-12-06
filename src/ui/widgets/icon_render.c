/*
 * Each icon is a monochrome path drawn in normalized 0..1 space onto a
 * cairo_t, then optionally snapshotted into a GdkTexture.
 */

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "ui/widgets/icon_render.h"

static void
draw_play(cairo_t *cr)
{
    cairo_move_to(cr, 0.22, 0.18);
    cairo_line_to(cr, 0.22, 0.82);
    cairo_line_to(cr, 0.80, 0.50);
    cairo_close_path(cr);
    cairo_fill(cr);
}

static void
draw_pause(cairo_t *cr)
{
    cairo_rectangle(cr, 0.30, 0.18, 0.14, 0.64);
    cairo_rectangle(cr, 0.56, 0.18, 0.14, 0.64);
    cairo_fill(cr);
}

static void
draw_stop(cairo_t *cr)
{
    cairo_rectangle(cr, 0.30, 0.30, 0.40, 0.40);
    cairo_fill(cr);
}

static void
draw_close(cairo_t *cr)
{
    cairo_move_to(cr, 0.22, 0.22);
    cairo_line_to(cr, 0.78, 0.78);
    cairo_move_to(cr, 0.78, 0.22);
    cairo_line_to(cr, 0.22, 0.78);
    cairo_set_line_width(cr, 0.08);
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_ROUND);
    cairo_stroke(cr);
}

static void
draw_search(cairo_t *cr)
{
    cairo_arc(cr, 0.50, 0.50, 0.30, 0, 2 * G_PI);
    cairo_move_to(cr, 0.66, 0.66);
    cairo_line_to(cr, 0.82, 0.82);
    cairo_set_line_width(cr, 0.08);
    cairo_stroke(cr);
}

static void
draw_back(cairo_t *cr)
{
    cairo_move_to(cr, 0.78, 0.22);
    cairo_line_to(cr, 0.22, 0.50);
    cairo_line_to(cr, 0.78, 0.78);
    cairo_set_line_width(cr, 0.09);
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_ROUND);
    cairo_set_line_join(cr, CAIRO_LINE_JOIN_ROUND);
    cairo_stroke(cr);
}

static void
draw_repeat(cairo_t *cr)
{
    cairo_arc(cr, 0.50, 0.50, 0.30, 0.2 * G_PI, 1.4 * G_PI);
    cairo_move_to(cr, 0.34, 0.20);
    cairo_line_to(cr, 0.26, 0.32);
    cairo_line_to(cr, 0.34, 0.44);
    cairo_set_line_width(cr, 0.08);
    cairo_stroke(cr);
}

static void
draw_shuffle(cairo_t *cr)
{
    cairo_move_to(cr, 0.22, 0.32);
    cairo_line_to(cr, 0.78, 0.68);
    cairo_move_to(cr, 0.22, 0.68);
    cairo_line_to(cr, 0.78, 0.32);
    cairo_set_line_width(cr, 0.08);
    cairo_stroke(cr);
}

static void
draw_favorite(cairo_t *cr)
{
    cairo_move_to(cr, 0.50, 0.20);
    cairo_curve_to(cr, 0.62, 0.20, 0.70, 0.34, 0.70, 0.46);
    cairo_curve_to(cr, 0.70, 0.56, 0.62, 0.68, 0.50, 0.78);
    cairo_curve_to(cr, 0.38, 0.68, 0.30, 0.56, 0.30, 0.46);
    cairo_curve_to(cr, 0.30, 0.34, 0.38, 0.20, 0.50, 0.20);
    cairo_fill(cr);
}

static void
draw_share(cairo_t *cr)
{
    cairo_move_to(cr, 0.50, 0.22);
    cairo_line_to(cr, 0.50, 0.78);
    cairo_move_to(cr, 0.22, 0.50);
    cairo_line_to(cr, 0.50, 0.78);
    cairo_line_to(cr, 0.78, 0.50);
    cairo_set_line_width(cr, 0.08);
    cairo_stroke(cr);
}

static void
draw_download(cairo_t *cr)
{
    cairo_move_to(cr, 0.50, 0.22);
    cairo_line_to(cr, 0.50, 0.78);
    cairo_move_to(cr, 0.32, 0.60);
    cairo_line_to(cr, 0.50, 0.78);
    cairo_line_to(cr, 0.68, 0.60);
    cairo_set_line_width(cr, 0.08);
    cairo_stroke(cr);
}

static void
draw_settings(cairo_t *cr)
{
    cairo_arc(cr, 0.50, 0.50, 0.30, 0, 2 * G_PI);
    cairo_move_to(cr, 0.50, 0.22);
    cairo_line_to(cr, 0.50, 0.14);
    cairo_move_to(cr, 0.84, 0.50);
    cairo_line_to(cr, 0.92, 0.50);
    cairo_move_to(cr, 0.50, 0.84);
    cairo_line_to(cr, 0.50, 0.92);
    cairo_move_to(cr, 0.22, 0.50);
    cairo_line_to(cr, 0.14, 0.50);
    cairo_set_line_width(cr, 0.08);
    cairo_stroke(cr);
}

static void
draw_menu(cairo_t *cr)
{
    cairo_rectangle(cr, 0.20, 0.42, 0.60, 0.07);
    cairo_rectangle(cr, 0.20, 0.49, 0.60, 0.07);
    cairo_rectangle(cr, 0.20, 0.56, 0.60, 0.07);
    cairo_fill(cr);
}

static void
draw_video(cairo_t *cr)
{
    cairo_rectangle(cr, 0.24, 0.24, 0.52, 0.52);
    cairo_move_to(cr, 0.38, 0.38);
    cairo_line_to(cr, 0.50, 0.50);
    cairo_line_to(cr, 0.38, 0.62);
    cairo_set_line_width(cr, 0.07);
    cairo_stroke(cr);
}

static void
draw_channel(cairo_t *cr)
{
    cairo_arc(cr, 0.50, 0.38, 0.16, 0, 2 * G_PI);
    cairo_move_to(cr, 0.32, 0.70);
    cairo_line_to(cr, 0.68, 0.70);
    cairo_line_to(cr, 0.68, 0.94);
    cairo_line_to(cr, 0.32, 0.94);
    cairo_close_path(cr);
    cairo_fill(cr);
}

static void
render_icon_path(cairo_t *cr, FtIconName name)
{
    cairo_save(cr);
    switch (name) {
    case FT_ICON_PLAY: draw_play(cr); break;
    case FT_ICON_PAUSE: draw_pause(cr); break;
    case FT_ICON_STOP: draw_stop(cr); break;
    case FT_ICON_CLOSE: draw_close(cr); break;
    case FT_ICON_SEARCH: draw_search(cr); break;
    case FT_ICON_BACK: draw_back(cr); break;
    case FT_ICON_REPEAT: draw_repeat(cr); break;
    case FT_ICON_SHUFFLE: draw_shuffle(cr); break;
    case FT_ICON_FAVORITE: draw_favorite(cr); break;
    case FT_ICON_SHARE: draw_share(cr); break;
    case FT_ICON_DOWNLOAD: draw_download(cr); break;
    case FT_ICON_SETTINGS: draw_settings(cr); break;
    case FT_ICON_MENU: draw_menu(cr); break;
    case FT_ICON_VIDEO: draw_video(cr); break;
    case FT_ICON_CHANNEL: draw_channel(cr); break;
    }
    cairo_restore(cr);
}

GdkTexture *
ft_icon_render_texture(FtIconName name, gint size, const gchar *hex_color)
{
    cairo_surface_t *surf = cairo_image_surface_create(CAIRO_FORMAT_ARGB32,
                                                       size, size);
    cairo_t *cr = cairo_create(surf);
    cairo_set_source_rgba(cr, 0, 0, 0, 0);
    cairo_paint(cr);

    if (hex_color) {
        gdouble r = 1, g = 1, b = 1;
        if (g_str_has_prefix(hex_color, "#")) {  /* #RRGGBB */
            guint r2 = 255, g2 = 255, b2 = 255;
            sscanf(hex_color + 1, "%2x%2x%2x", &r2, &g2, &b2);
            r = r2 / 255.0; g = g2 / 255.0; b = b2 / 255.0;
        }
        cairo_set_source_rgb(cr, r, g, b);
    } else {
        cairo_set_source_rgb(cr, 1, 1, 1);
    }

    cairo_scale(cr, size, size);
    render_icon_path(cr, name);
    cairo_destroy(cr);

    guchar *data = cairo_image_surface_get_data(surf);
    gint stride = cairo_image_surface_get_stride(surf);
    /* Cairo ARGB32 is premultiplied and in native byte order, which is
     * exactly GDK_MEMORY_DEFAULT.  g_bytes_new() copies the pixels so the
     * surface can be released immediately. */
    GBytes *bytes = g_bytes_new(data, (gsize)stride * (gsize)size);
    GdkTexture *tex = gdk_memory_texture_new(size, size, GDK_MEMORY_DEFAULT,
                                             bytes, stride);
    g_bytes_unref(bytes);
    cairo_surface_destroy(surf);
    return tex;
}

void
ft_icon_render_cairo(cairo_t *cr, FtIconName name, gdouble x, gdouble y,
                     gdouble size, const gdouble *rgba)
{
    cairo_save(cr);
    cairo_translate(cr, x, y);
    cairo_scale(cr, size, size);
    if (rgba) cairo_set_source_rgba(cr, rgba[0], rgba[1], rgba[2], rgba[3]);
    else cairo_set_source_rgb(cr, 1, 1, 1);
    render_icon_path(cr, name);
    cairo_restore(cr);
}
