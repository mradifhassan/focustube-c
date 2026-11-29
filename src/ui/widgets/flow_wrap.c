/*
 * A bare GtkWidget with one child and no layout manager, so GTK calls its
 * measure()/size_allocate() vfuncs directly; a GtkBox subclass would be
 * bypassed by GtkBoxLayout.  See flow_wrap.h for the sizing problem.
 */

#include "ui/widgets/flow_wrap.h"

struct _FtFlowWrap {
    GtkWidget parent_instance;
    GtkWidget *flow;
};

struct _FtFlowWrapClass {
    GtkWidgetClass parent_class;
};

G_DEFINE_TYPE(FtFlowWrap, ft_flow_wrap, GTK_TYPE_WIDGET)

static GtkSizeRequestMode
ft_flow_wrap_get_request_mode(GtkWidget *widget)
{
    FtFlowWrap *self = (FtFlowWrap *)widget;
    return self->flow
        ? gtk_widget_get_request_mode(self->flow)
        : GTK_SIZE_REQUEST_CONSTANT_SIZE;
}

static void
ft_flow_wrap_measure(GtkWidget *widget, GtkOrientation orientation,
                     int for_size, int *minimum, int *natural,
                     int *minimum_baseline, int *natural_baseline)
{
    FtFlowWrap *self = (FtFlowWrap *)widget;

    if (!self->flow) {
        *minimum = 0;
        *natural = 0;
        if (minimum_baseline)
            *minimum_baseline = -1;
        if (natural_baseline)
            *natural_baseline = -1;
        return;
    }

    gtk_widget_measure(self->flow, orientation, for_size,
                       minimum, natural, minimum_baseline, natural_baseline);

    /* Never let a viewport allocate less height than the flow box needs at
     * this width.  Width is untouched. */
    if (orientation == GTK_ORIENTATION_VERTICAL && *minimum < *natural)
        *minimum = *natural;
}

static void
ft_flow_wrap_size_allocate(GtkWidget *widget, int width, int height,
                           int baseline)
{
    FtFlowWrap *self = (FtFlowWrap *)widget;
    if (!self->flow)
        return;

    GtkAllocation alloc = { 0, 0, width, height };
    gtk_widget_size_allocate(self->flow, &alloc, baseline);
}

static void
ft_flow_wrap_dispose(GObject *object)
{
    FtFlowWrap *self = (FtFlowWrap *)object;
    if (self->flow) {
        gtk_widget_unparent(self->flow);
        self->flow = NULL;
    }
    G_OBJECT_CLASS(ft_flow_wrap_parent_class)->dispose(object);
}

static void
ft_flow_wrap_class_init(FtFlowWrapClass *klass)
{
    GObjectClass *object_class = G_OBJECT_CLASS(klass);
    GtkWidgetClass *widget_class = GTK_WIDGET_CLASS(klass);

    object_class->dispose = ft_flow_wrap_dispose;
    widget_class->get_request_mode = ft_flow_wrap_get_request_mode;
    widget_class->measure = ft_flow_wrap_measure;
    widget_class->size_allocate = ft_flow_wrap_size_allocate;
}

static void
ft_flow_wrap_init(FtFlowWrap *self)
{
    self->flow = NULL;
}

GtkWidget *
ft_flow_wrap_new(GtkWidget *flow)
{
    g_return_val_if_fail(GTK_IS_FLOW_BOX(flow), NULL);
    g_return_val_if_fail(gtk_widget_get_parent(flow) == NULL, NULL);

    FtFlowWrap *self = g_object_new(FT_TYPE_FLOW_WRAP, NULL);
    self->flow = flow;
    gtk_widget_set_parent(flow, GTK_WIDGET(self));

    /* Short grids stay at the top; tall grids scroll. */
    gtk_widget_set_hexpand(GTK_WIDGET(self), TRUE);
    gtk_widget_set_valign(GTK_WIDGET(self), GTK_ALIGN_START);

    return GTK_WIDGET(self);
}

GtkWidget *
ft_flow_wrap_get_flow(GtkWidget *wrap)
{
    g_return_val_if_fail(FT_IS_FLOW_WRAP(wrap), NULL);
    return ((FtFlowWrap *)wrap)->flow;
}
