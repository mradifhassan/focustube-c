/*
 * Cairo-drawn scrubber showing the buffered range, played range and playhead.
 * Click or drag emits "seek-requested" once, on release.
 */

#include <string.h>
#include <math.h>

#include "ui/widgets/seekbar.h"

struct _FtSeekbar {
    GtkDrawingArea parent_instance;

    gdouble duration;   /* seconds */
    gdouble position;   /* seconds */
    gdouble buffered;   /* seconds (0..duration) */

    gboolean hovering;
    gdouble hover_x;    /* 0..1 fraction */

    /* Press and motion preview locally; release commits the seek. */
    gboolean dragging;
    gdouble drag_fraction;
};

G_DEFINE_TYPE(FtSeekbar, ft_seekbar, GTK_TYPE_DRAWING_AREA)

enum {
    SEEK_REQUESTED,
    HOVER_CHANGED,
    LAST_SIGNAL
};

static guint seekbar_signals[LAST_SIGNAL] = { 0 };

static void
draw_bar_segment(cairo_t *cr, gdouble x, gdouble y, gdouble w, gdouble h,
                 const gdouble *rgba)
{
    cairo_save(cr);
    cairo_set_source_rgba(cr, rgba[0], rgba[1], rgba[2], rgba[3]);
    cairo_rectangle(cr, x, y, w, h);
    cairo_fill(cr);
    cairo_restore(cr);
}

static void
ft_seekbar_draw(GtkDrawingArea *area, cairo_t *cr, gint width, gint height,
                gpointer user_data)
{
    FtSeekbar *bar = FT_SEEKBAR(user_data);

    gdouble bar_y = height / 2 - 4;
    gdouble bar_h = 8;
    gdouble pad = 6;

    const gdouble track_rgba[] = { 0.25, 0.25, 0.25, 1.0 };
    draw_bar_segment(cr, pad, bar_y, width - 2 * pad, bar_h, track_rgba);

    if (bar->duration <= 0)
        return;

    gdouble usable = width - 2 * pad;

    /* Buffered range */
    if (bar->buffered > 0) {
        gdouble bw = usable * (bar->buffered / bar->duration);
        const gdouble buf_rgba[] = { 0.45, 0.45, 0.45, 1.0 };
        draw_bar_segment(cr, pad, bar_y, bw, bar_h, buf_rgba);
    }

    /* Played range */
    if (bar->position > 0) {
        gdouble pw = usable * (bar->position / bar->duration);
        const gdouble play_rgba[] = { 0.24, 0.66, 0.95, 1.0 }; /* #3ea6ff */
        draw_bar_segment(cr, pad, bar_y, pw, bar_h, play_rgba);
    }

    /* Playhead */
    gdouble playhead_x = pad + usable * (bar->position / bar->duration);
    cairo_save(cr);
    cairo_set_source_rgb(cr, 1, 1, 1);
    cairo_arc(cr, playhead_x, bar_y + bar_h / 2, 5, 0, 2 * G_PI);
    cairo_fill(cr);
    cairo_set_source_rgb(cr, 0.24, 0.66, 0.95);
    cairo_set_line_width(cr, 2);
    cairo_arc(cr, playhead_x, bar_y + bar_h / 2, 5, 0, 2 * G_PI);
    cairo_stroke(cr);
    cairo_restore(cr);

    /* The hover timestamp is an overlay pill in the watch view; drawing it in
     * this 40 px area clipped the text at the top edge. */
}

static gdouble
x_to_fraction(FtSeekbar *bar, gint width, gdouble x)
{
    gdouble pad = 6;
    gdouble usable = width - 2 * pad;
    if (usable <= 0) return 0;
    gdouble f = (x - pad) / usable;
    if (f < 0) f = 0;
    if (f > 1) f = 1;
    return f;
}

static void
do_seek(FtSeekbar *bar, gdouble fraction)
{
    gdouble secs = fraction * bar->duration;
    g_signal_emit(bar, seekbar_signals[SEEK_REQUESTED], 0, secs);
}

static gboolean
ft_seekbar_press(GtkGestureClick *gesture, gint n_press, gdouble x, gdouble y,
                 gpointer user_data)
{
    (void)gesture; (void)n_press; (void)y;
    FtSeekbar *bar = FT_SEEKBAR(user_data);
    GtkWidget *widget = GTK_WIDGET(bar);
    gint width = gtk_widget_get_width(widget);

    /* Update the local playhead only; seeking on release avoids fighting the
     * progress timer and the playhead snapping backwards. */
    bar->dragging = TRUE;
    bar->drag_fraction = x_to_fraction(bar, width, x);
    if (bar->duration > 0)
        bar->position = bar->drag_fraction * bar->duration;
    gtk_widget_queue_draw(widget);
    return TRUE;
}

static void
ft_seekbar_release(GtkGestureClick *gesture, gint n_press, gdouble x,
                   gdouble y, gpointer user_data)
{
    (void)gesture; (void)n_press; (void)y;
    FtSeekbar *bar = FT_SEEKBAR(user_data);
    if (!bar->dragging)
        return;

    GtkWidget *widget = GTK_WIDGET(bar);
    gint width = gtk_widget_get_width(widget);
    gdouble fraction = x_to_fraction(bar, width, x);
    bar->dragging = FALSE;
    bar->drag_fraction = fraction;

    /* A click is a zero-length drag and still performs one seek. */
    if (bar->duration > 0)
        bar->position = fraction * bar->duration;
    do_seek(bar, fraction);
    gtk_widget_queue_draw(widget);
}

static gboolean
ft_seekbar_motion(GtkEventControllerMotion *controller, gdouble x,
                  gdouble y, gpointer user_data)
{
    (void)controller; (void)y;
    FtSeekbar *bar = FT_SEEKBAR(user_data);
    GtkWidget *widget = GTK_WIDGET(bar);
    gint width = gtk_widget_get_width(widget);

    bar->hover_x = x_to_fraction(bar, width, x);
    bar->hovering = TRUE;

    /* During a drag only the drawn playhead moves; the seek is emitted on
     * release so one drag does not trigger dozens of av_seek_frame() calls. */
    if (bar->dragging && bar->duration > 0) {
        bar->position = bar->hover_x * bar->duration;
        bar->drag_fraction = bar->hover_x;
    }

    gdouble secs = bar->duration > 0 ? bar->hover_x * bar->duration : 0;
    gdouble px = width > 12 ? 6 + (width - 12) * bar->hover_x : 0;
    g_signal_emit(bar, seekbar_signals[HOVER_CHANGED], 0,
                  TRUE, secs, px);

    gtk_widget_queue_draw(widget);
    return TRUE;
}

static void
ft_seekbar_leave(GtkEventControllerMotion *controller, gpointer user_data)
{
    (void)controller;
    FtSeekbar *bar = FT_SEEKBAR(user_data);
    bar->hovering = FALSE;
    /* Keep dragging: the click gesture retains the pointer sequence outside
     * the widget, and release must still commit the seek. */
    g_signal_emit(bar, seekbar_signals[HOVER_CHANGED], 0, FALSE, 0.0, 0.0);
    gtk_widget_queue_draw(GTK_WIDGET(bar));
}

static void
ft_seekbar_cancel(GtkGesture *gesture, gpointer user_data)
{
    (void)gesture;
    FtSeekbar *bar = FT_SEEKBAR(user_data);
    bar->dragging = FALSE;
    gtk_widget_queue_draw(GTK_WIDGET(bar));
}

GtkWidget *
ft_seekbar_new(void)
{
    FtSeekbar *bar = g_object_new(FT_TYPE_SEEKBAR, NULL);
    gtk_widget_add_css_class(GTK_WIDGET(bar), "ft-seekbar");
    gtk_widget_set_cursor_from_name(GTK_WIDGET(bar), "pointer");
    gtk_widget_set_hexpand(GTK_WIDGET(bar), TRUE);
    gtk_widget_set_size_request(GTK_WIDGET(bar), -1, 40);

    GtkGesture *click = gtk_gesture_click_new();
    gtk_widget_add_controller(GTK_WIDGET(bar), GTK_EVENT_CONTROLLER(click));
    g_signal_connect(click, "pressed", G_CALLBACK(ft_seekbar_press), bar);
    g_signal_connect(click, "released", G_CALLBACK(ft_seekbar_release), bar);
    g_signal_connect(click, "cancel", G_CALLBACK(ft_seekbar_cancel), bar);

    GtkEventController *motion = gtk_event_controller_motion_new();
    gtk_widget_add_controller(GTK_WIDGET(bar), motion);
    g_signal_connect(motion, "enter", G_CALLBACK(ft_seekbar_motion), bar);
    g_signal_connect(motion, "motion", G_CALLBACK(ft_seekbar_motion), bar);
    g_signal_connect(motion, "leave", G_CALLBACK(ft_seekbar_leave), bar);

    return GTK_WIDGET(bar);
}

void
ft_seekbar_set_duration(FtSeekbar *bar, gdouble duration)
{
    g_return_if_fail(FT_IS_SEEKBAR(bar));
    bar->duration = duration;
    gtk_widget_queue_draw(GTK_WIDGET(bar));
}

void
ft_seekbar_set_position(FtSeekbar *bar, gdouble position)
{
    g_return_if_fail(FT_IS_SEEKBAR(bar));
    bar->position = position;
    gtk_widget_queue_draw(GTK_WIDGET(bar));
}

void
ft_seekbar_set_buffered(FtSeekbar *bar, gdouble buffered)
{
    g_return_if_fail(FT_IS_SEEKBAR(bar));
    bar->buffered = buffered;
    gtk_widget_queue_draw(GTK_WIDGET(bar));
}

gdouble
ft_seekbar_get_duration(FtSeekbar *bar)
{
    g_return_val_if_fail(FT_IS_SEEKBAR(bar), 0);
    return bar->duration;
}

gdouble
ft_seekbar_get_position(FtSeekbar *bar)
{
    g_return_val_if_fail(FT_IS_SEEKBAR(bar), 0);
    return bar->position;
}

gboolean
ft_seekbar_get_dragging(FtSeekbar *bar)
{
    g_return_val_if_fail(FT_IS_SEEKBAR(bar), FALSE);
    return bar->dragging;
}

static void
ft_seekbar_class_init(FtSeekbarClass *klass)
{
    seekbar_signals[SEEK_REQUESTED] = g_signal_new(
        FT_SEEKBAR_SIGNAL_SEEK_REQUESTED, G_TYPE_FROM_CLASS(klass),
        G_SIGNAL_RUN_LAST, 0, NULL, NULL, g_cclosure_marshal_generic,
        G_TYPE_NONE, 1, G_TYPE_DOUBLE);

    /* visible, seconds, x within the bar */
    seekbar_signals[HOVER_CHANGED] = g_signal_new(
        FT_SEEKBAR_SIGNAL_HOVER_CHANGED, G_TYPE_FROM_CLASS(klass),
        G_SIGNAL_RUN_LAST, 0, NULL, NULL, g_cclosure_marshal_generic,
        G_TYPE_NONE, 3, G_TYPE_BOOLEAN, G_TYPE_DOUBLE, G_TYPE_DOUBLE);
}

static void
ft_seekbar_init(FtSeekbar *bar)
{
    gtk_widget_set_can_focus(GTK_WIDGET(bar), TRUE);
    gtk_drawing_area_set_draw_func(GTK_DRAWING_AREA(bar),
                                   ft_seekbar_draw, bar, NULL);
}
