#ifndef OPENLECTURE_CARD_POOL_H
#define OPENLECTURE_CARD_POOL_H

#include <gtk/gtk.h>

/*
 * Widgets are created once per stable item id and updated in place.  The pool
 * holds a strong reference to every widget it hands out, so removing one from
 * its container does not destroy it and it can be reparented and reused on the
 * next update.  Supports GtkFlowBox and GtkListBox containers; list box
 * children are wrapped in a GtkListBoxRow owned by the pool.
 */

typedef struct _FtCardPool FtCardPool;

/* Create the widget for item.  id is the stable key, e.g. the video id. */
typedef GtkWidget *(*FtPoolCreateFn)(const gchar *id, gpointer item,
                                     gpointer user_data);
/* Refresh an existing widget; not called for freshly created ones. */
typedef void (*FtPoolUpdateFn)(GtkWidget *widget, const gchar *id,
                               gpointer item, gpointer user_data);
/* Return the stable key for an item; NULL skips the item. */
typedef const gchar *(*FtPoolKeyFn)(gpointer item, gpointer user_data);

FtCardPool *ft_card_pool_new(FtPoolCreateFn create, FtPoolUpdateFn update,
                             FtPoolKeyFn key, gpointer user_data,
                             GDestroyNotify user_data_free);
void ft_card_pool_free(FtCardPool *pool);

/* Make container show exactly items, in order.  Items are borrowed and only
 * read during the call.  Widgets already in the pool are reused; only new ids
 * allocate new widgets. */
void ft_card_pool_sync(GtkWidget *container, FtCardPool *pool, GList *items);

/* Number of widgets currently held by the pool (diagnostics/tests). */
guint ft_card_pool_size(FtCardPool *pool);

/* Pool for FtVideo* lists: creates FtVideoCards and connects
 * "video-activated" to on_activated (may be NULL).  A card is only updated
 * when its visible metadata actually changed. */
FtCardPool *ft_video_card_pool_new(GCallback on_activated, gpointer user_data);

/* Same, but cards show a remove button; on_remove_requested receives the
 * "video-remove-requested" signal with the video id. */
FtCardPool *ft_video_card_pool_new_removable(GCallback on_activated,
                                             GCallback on_remove_requested,
                                             gpointer user_data);

#endif /* OPENLECTURE_CARD_POOL_H */
