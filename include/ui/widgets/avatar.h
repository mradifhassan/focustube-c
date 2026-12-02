#ifndef OPENLECTURE_UI_WIDGETS_AVATAR_H
#define OPENLECTURE_UI_WIDGETS_AVATAR_H

#include <gtk/gtk.h>

/* Uppercase first letters of the first two words in name.  Returns "CH" for
 * an unnamed channel.  Caller frees. */
gchar *ft_avatar_initials(const gchar *name);

/* Palette index (0..4), stable for a given name. */
guint ft_avatar_color_index(const gchar *name);

/* Set a GtkLabel's text and palette class.  initials_hint is used only when
 * the name is missing; stale "??" hints are ignored. */
void ft_avatar_apply(GtkWidget *label, const gchar *name,
                     const gchar *initials_hint);

#endif /* OPENLECTURE_UI_WIDGETS_AVATAR_H */
