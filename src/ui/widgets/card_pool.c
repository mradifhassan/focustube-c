/*
 * A pool never destroys a widget just because an item left the list: the
 * container drops its reference, the pool keeps the widget alive, and the next
 * sync reparents and updates it.  This is what keeps scrolling and typing from
 * allocating hundreds of FtVideoCards.
 */

#include <string.h>

#include "ui/widgets/card_pool.h"
#include "ui/widgets/video_card.h"
#include "catalog.h"

typedef struct {
    GtkWidget *inner;   /* created by the create callback */
    GtkWidget *outer;   /* GtkFlowBoxChild or GtkListBoxRow wrapping inner */
} PoolEntry;

struct _FtCardPool {
    GHashTable *entries;      /* id (owned) -> PoolEntry* */
    FtPoolCreateFn create;
    FtPoolUpdateFn update;
    FtPoolKeyFn key;
    gpointer user_data;
    GDestroyNotify user_data_free;
};

static void
pool_entry_free(gpointer data)
{
    PoolEntry *e = data;
    if (!e) return;
    /* Dropping the pool's reference finalizes the widget and, for list boxes,
     * the wrapper row with its child. */
    g_clear_object(&e->outer);
    g_free(e);
}

FtCardPool *
ft_card_pool_new(FtPoolCreateFn create, FtPoolUpdateFn update,
                 FtPoolKeyFn key, gpointer user_data,
                 GDestroyNotify user_data_free)
{
    g_return_val_if_fail(create != NULL, NULL);
    g_return_val_if_fail(key != NULL, NULL);

    FtCardPool *pool = g_new0(FtCardPool, 1);
    pool->entries = g_hash_table_new_full(g_str_hash, g_str_equal,
                                          g_free, pool_entry_free);
    pool->create = create;
    pool->update = update;
    pool->key = key;
    pool->user_data = user_data;
    pool->user_data_free = user_data_free;
    return pool;
}

void
ft_card_pool_free(FtCardPool *pool)
{
    if (!pool) return;
    g_hash_table_destroy(pool->entries);
    if (pool->user_data_free)
        pool->user_data_free(pool->user_data);
    g_free(pool);
}

guint
ft_card_pool_size(FtCardPool *pool)
{
    return pool ? g_hash_table_size(pool->entries) : 0;
}

static gboolean
container_is_listbox(GtkWidget *container)
{
    return GTK_IS_LIST_BOX(container);
}

/* The widget the container treats as a direct child at index `i`. */
static GtkWidget *
container_child_at(GtkWidget *container, guint i)
{
    if (GTK_IS_FLOW_BOX(container))
        return GTK_WIDGET(gtk_flow_box_get_child_at_index(GTK_FLOW_BOX(container), i));
    if (GTK_IS_LIST_BOX(container))
        return GTK_WIDGET(gtk_list_box_get_row_at_index(GTK_LIST_BOX(container), (gint)i));
    return NULL;
}

static void
container_insert(GtkWidget *container, PoolEntry *e, guint i)
{
    if (GTK_IS_FLOW_BOX(container))
        gtk_flow_box_insert(GTK_FLOW_BOX(container), e->outer, (gint)i);
    else if (GTK_IS_LIST_BOX(container))
        gtk_list_box_insert(GTK_LIST_BOX(container), e->outer, (gint)i);
}

/* GtkFlowBox and GtkListBox keep their own item sequences next to the widget
 * tree.  gtk_widget_unparent() leaves a stale entry behind, so later inserts
 * land at the wrong index and every filter switch accumulates ghost rows; the
 * container-specific remove calls update both sides. */
static void
container_remove(GtkWidget *child)
{
    GtkWidget *parent = gtk_widget_get_parent(child);
    if (!parent)
        return;

    if (GTK_IS_FLOW_BOX(parent))
        gtk_flow_box_remove(GTK_FLOW_BOX(parent), child);
    else if (GTK_IS_LIST_BOX(parent))
        gtk_list_box_remove(GTK_LIST_BOX(parent), child);
    else
        gtk_widget_unparent(child);
}

static PoolEntry *
pool_entry_new(FtCardPool *pool, GtkWidget *container, const gchar *id,
               gpointer item)
{
    PoolEntry *e = g_new0(PoolEntry, 1);
    e->inner = pool->create(id, item, pool->user_data);

    if (container_is_listbox(container)) {
        e->outer = gtk_list_box_row_new();
        gtk_list_box_row_set_child(GTK_LIST_BOX_ROW(e->outer), e->inner);
    } else {
        /* Create the wrapper explicitly so reordering compares the right
         * widget; unparenting the inner card would leave empty cells. */
        e->outer = gtk_flow_box_child_new();
        gtk_flow_box_child_set_child(GTK_FLOW_BOX_CHILD(e->outer), e->inner);
    }

    g_object_ref_sink(e->outer);
    return e;
}

void
ft_card_pool_sync(GtkWidget *container, FtCardPool *pool, GList *items)
{
    g_return_if_fail(GTK_IS_FLOW_BOX(container) || GTK_IS_LIST_BOX(container));
    g_return_if_fail(pool != NULL);

    /* Build the desired set, creating and updating widgets as needed. */
    GHashTable *desired = g_hash_table_new(g_str_hash, g_str_equal);
    GList *order = NULL;   /* borrowed PoolEntry* */

    for (GList *l = items; l; l = l->next) {
        gpointer item = l->data;
        const gchar *id = pool->key(item, pool->user_data);
        if (!id || !*id)
            continue;
        if (g_hash_table_contains(desired, id))
            continue;   /* duplicate id: show once */

        PoolEntry *e = g_hash_table_lookup(pool->entries, id);
        if (!e) {
            e = pool_entry_new(pool, container, id, item);
            g_hash_table_insert(pool->entries, g_strdup(id), e);
        }

        /* create() provides the static structure; update() applies
         * state-dependent details (active row, index number). */
        if (pool->update)
            pool->update(e->inner, id, item, pool->user_data);

        g_hash_table_add(desired, (gpointer)id);  /* keys are borrowed here */
        order = g_list_prepend(order, e);
    }
    order = g_list_reverse(order);

    GHashTableIter iter;
    gpointer hkey, hvalue;
    g_hash_table_iter_init(&iter, pool->entries);
    while (g_hash_table_iter_next(&iter, &hkey, &hvalue)) {
        if (!g_hash_table_contains(desired, hkey)) {
            PoolEntry *e = hvalue;
            if (e->outer && gtk_widget_get_parent(e->outer))
                container_remove(e->outer);
        }
    }

    guint i = 0;
    for (GList *l = order; l; l = l->next, i++) {
        PoolEntry *e = l->data;
        GtkWidget *current = container_child_at(container, i);
        if (current == e->outer)
            continue;

        if (gtk_widget_get_parent(e->outer))
            container_remove(e->outer);
        container_insert(container, e, i);
    }

    g_list_free(order);
    g_hash_table_destroy(desired);
}

typedef struct {
    GCallback callback;
    GCallback remove_callback;
    gpointer user_data;
} VideoPoolCtx;

static void
video_pool_ctx_free(gpointer data)
{
    g_free(data);
}

static GtkWidget *
video_pool_create_ctx(const gchar *id, gpointer item, gpointer user_data)
{
    (void)id;
    VideoPoolCtx *ctx = user_data;
    GtkWidget *card = ft_video_card_new(item);
    if (ctx->callback)
        g_signal_connect(card, "video-activated", ctx->callback, ctx->user_data);
    if (ctx->remove_callback) {
        ft_video_card_set_removable(FT_VIDEO_CARD(card), TRUE);
        g_signal_connect(card, FT_VIDEO_CARD_SIGNAL_REMOVE,
                         ctx->remove_callback, ctx->user_data);
    }
    return card;
}

static void
video_pool_update(GtkWidget *widget, const gchar *id, gpointer item,
                  gpointer user_data)
{
    (void)id; (void)user_data;
    FtVideo *next = item;
    FtVideo *cur = ft_video_card_get_video(FT_VIDEO_CARD(widget));

    if (cur &&
        g_strcmp0(cur->title, next->title) == 0 &&
        g_strcmp0(cur->channel_name, next->channel_name) == 0 &&
        g_strcmp0(cur->duration, next->duration) == 0 &&
        g_strcmp0(cur->thumbnail, next->thumbnail) == 0)
        return;

    ft_video_card_set_video(FT_VIDEO_CARD(widget), next);
}

static const gchar *
video_pool_key(gpointer item, gpointer user_data)
{
    (void)user_data;
    FtVideo *v = item;
    return v ? v->id : NULL;
}

FtCardPool *
ft_video_card_pool_new(GCallback on_activated, gpointer user_data)
{
    VideoPoolCtx *ctx = g_new0(VideoPoolCtx, 1);
    ctx->callback = on_activated;
    ctx->user_data = user_data;

    return ft_card_pool_new(video_pool_create_ctx, video_pool_update,
                            video_pool_key, ctx, video_pool_ctx_free);
}

FtCardPool *
ft_video_card_pool_new_removable(GCallback on_activated,
                                 GCallback on_remove_requested,
                                 gpointer user_data)
{
    VideoPoolCtx *ctx = g_new0(VideoPoolCtx, 1);
    ctx->callback = on_activated;
    ctx->remove_callback = on_remove_requested;
    ctx->user_data = user_data;

    return ft_card_pool_new(video_pool_create_ctx, video_pool_update,
                            video_pool_key, ctx, video_pool_ctx_free);
}
