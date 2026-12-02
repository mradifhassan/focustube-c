#ifndef OPENLECTURE_FLOW_WRAP_H
#define OPENLECTURE_FLOW_WRAP_H

#include <gtk/gtk.h>

#define FT_TYPE_FLOW_WRAP (ft_flow_wrap_get_type())
G_DECLARE_FINAL_TYPE(FtFlowWrap, ft_flow_wrap, FT, FLOW_WRAP, GtkWidget)

/*
 * GtkFlowBox reports a minimum height measured at minimum card width and a
 * natural height measured at the real column width.  A GtkViewport allocates
 * MAX(minimum, MIN(natural, page)), so once the grid is taller than the
 * viewport the flow box is squeezed to its minimum and the 16:9 rows collapse.
 *
 * This wrapper reports min-height == natural-height for the current width and
 * allocates the flow box at that height, so the viewport scrolls it instead of
 * compressing it.
 */

/* Takes ownership of an unparented GtkFlowBox. */
GtkWidget *ft_flow_wrap_new(GtkWidget *flow);

/* Borrowed. */
GtkWidget *ft_flow_wrap_get_flow(GtkWidget *wrap);

#endif
