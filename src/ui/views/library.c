/*
 * "Saved Playlists": every cached playlist across subscribed channels, pooled
 * by playlist id and patched when the catalog revision changes.
 */

#include <gtk/gtk.h>
#include "ui/views/library.h"
#include "app.h"
#include "router.h"
#include "ui/widgets/card_pool.h"
#include "ui/widgets/video_card.h"
#include "ui/widgets/flow_wrap.h"

typedef struct {
    FtApp *app;
    GtkWidget *title;
    GtkWidget *grid;
    GtkWidget *grid_wrap;
    GtkWidget *empty;
    GList *playlists;   /* owned deep copies */
    GList *cards;       /* owned synthetic FtVideo* for FtVideoCard */
    guint last_rev;
    FtCardPool *pool;
} LibraryViewData;

static void
library_view_data_free(gpointer user_data)
{
    LibraryViewData *d = user_data;
    if (!d) return;
    ft_card_pool_free(d->pool);
    g_list_free_full(d->cards, (GDestroyNotify)ft_video_free);
    g_list_free_full(d->playlists, (GDestroyNotify)ft_playlist_free);
    g_free(d);
}

static void
on_library_back_clicked(GtkButton *btn, gpointer user_data)
{
    (void)btn;
    ft_router_go_back(user_data);
}

static void
on_library_card_activated(FtVideoCard *card, const gchar *playlist_id,
                          gpointer user_data)
{
    (void)card;
    LibraryViewData *d = user_data;
    FtApp *app = d->app;
    if (!playlist_id) return;

    FtPlaylist *copy = NULL;
    for (GList *l = d->playlists; l; l = l->next) {
        FtPlaylist *p = l->data;
        if (g_strcmp0(p->id, playlist_id) == 0) {
            copy = ft_playlist_copy(p);
            break;
        }
    }
    if (!copy) return;

    ft_app_set_selected_playlist(app, copy);
    ft_app_set_watch_video(app, NULL);
    app->active_view = FT_VIEW_PLAYLIST_DETAIL;
    ft_app_render(app);
    ft_router_sync_hash(app);
}

static gboolean
contains_bengali(const gchar *text)
{
    if (!text)
        return FALSE;
    for (const gchar *p = text; *p; p = g_utf8_next_char(p)) {
        gunichar ch = g_utf8_get_char(p);
        if (ch >= 0x0980 && ch <= 0x09FF)
            return TRUE;
    }
    return FALSE;
}

static gboolean
name_matches_any(const gchar *name, const gchar * const *choices)
{
    if (!name)
        return FALSE;
    for (guint i = 0; choices[i]; i++)
        if (g_strcmp0(name, choices[i]) == 0)
            return TRUE;
    return FALSE;
}

/* 0 = Bangla/local, 1 = neutral, 2 = English.  Known English channels are
 * checked first so a stray Bengali character in a title cannot promote them. */
static gint
playlist_sort_rank(const FtPlaylist *p)
{
    static const gchar * const english[] = {
        "Khan Academy", "MIT OCW", "The Organic Chemistry Tutor", NULL
    };
    static const gchar * const local[] = {
        "OnnoRokom Pathshala", "আলকেমি (Alchemy)", "Logical Beliefs",
        "One Hour Classroom",
        "Bangladesh Olympiad on Astronomy and Astrophysics", NULL
    };

    if (name_matches_any(p->channel_name, english))
        return 2;

    if (contains_bengali(p->channel_name) || contains_bengali(p->title))
        return 0;
    if (name_matches_any(p->channel_name, local))
        return 0;

    for (GList *l = p->videos; l; l = l->next) {
        FtVideo *v = l->data;
        if (v && (contains_bengali(v->title) ||
                  contains_bengali(v->channel_name) ||
                  contains_bengali(v->description)))
            return 0;
    }
    return 1;
}

static gint
playlist_sort_cmp(gconstpointer a, gconstpointer b, gpointer user_data)
{
    (void)user_data;
    const FtPlaylist *pa = a;
    const FtPlaylist *pb = b;
    gint ra = playlist_sort_rank(pa);
    gint rb = playlist_sort_rank(pb);
    if (ra != rb)
        return ra < rb ? -1 : 1;

    gint by_channel = g_utf8_collate(
        pa->channel_name ? pa->channel_name : "",
        pb->channel_name ? pb->channel_name : "");
    if (by_channel != 0)
        return by_channel;
    return g_utf8_collate(pa->title ? pa->title : "",
                          pb->title ? pb->title : "");
}

static void
library_reload(LibraryViewData *d)
{
    g_list_free_full(d->cards, (GDestroyNotify)ft_video_free);
    d->cards = NULL;
    g_list_free_full(d->playlists, (GDestroyNotify)ft_playlist_free);
    d->playlists = ft_app_get_all_cached_playlists(d->app);
    d->playlists = g_list_sort_with_data(d->playlists,
                                         playlist_sort_cmp, NULL);

    /* Playlists render through the same 16:9 cards as videos. */
    for (GList *l = d->playlists; l; l = l->next)
        d->cards = g_list_append(d->cards,
            ft_video_card_item_from_playlist(l->data));

    d->last_rev = d->app->data_revision;
}

static void
library_sync(LibraryViewData *d)
{
    guint count = g_list_length(d->playlists);

    gchar *heading_text = g_strdup_printf("Saved Playlists (%u)", count);
    gtk_label_set_text(GTK_LABEL(d->title), heading_text);
    g_free(heading_text);

    ft_card_pool_sync(d->grid, d->pool, d->cards);
    gtk_widget_set_visible(d->empty, count == 0);
}

GtkWidget *
ft_view_library_new(FtApp *app)
{
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_hexpand(box, TRUE);
    gtk_widget_set_vexpand(box, TRUE);
    gtk_widget_set_margin_start(box, 12);
    gtk_widget_set_margin_end(box, 12);
    gtk_widget_set_margin_top(box, 8);

    LibraryViewData *d = g_new0(LibraryViewData, 1);
    d->app = app;
    d->last_rev = G_MAXUINT;

    GtkWidget *header = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_widget_set_hexpand(header, TRUE);

    GtkWidget *back = gtk_button_new_with_label("Back");
    gtk_box_append(GTK_BOX(header), back);
    g_signal_connect(back, "clicked", G_CALLBACK(on_library_back_clicked), app);

    d->title = gtk_label_new("Saved Playlists");
    gtk_widget_set_halign(d->title, GTK_ALIGN_START);
    gtk_label_set_xalign(GTK_LABEL(d->title), 0);
    gtk_widget_set_hexpand(d->title, TRUE);
    gtk_widget_add_css_class(d->title, "heading");
    gtk_box_append(GTK_BOX(header), d->title);

    gtk_box_append(GTK_BOX(box), header);

    GtkWidget *content = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_hexpand(content, TRUE);

    d->grid = gtk_flow_box_new();
    gtk_flow_box_set_max_children_per_line(GTK_FLOW_BOX(d->grid), 5);
    gtk_flow_box_set_min_children_per_line(GTK_FLOW_BOX(d->grid), 1);
    gtk_flow_box_set_row_spacing(GTK_FLOW_BOX(d->grid), 24);
    gtk_flow_box_set_column_spacing(GTK_FLOW_BOX(d->grid), 18);
    gtk_flow_box_set_selection_mode(GTK_FLOW_BOX(d->grid), GTK_SELECTION_NONE);
    gtk_flow_box_set_homogeneous(GTK_FLOW_BOX(d->grid), TRUE);
    gtk_widget_set_hexpand(d->grid, TRUE);
    gtk_widget_set_valign(d->grid, GTK_ALIGN_START);
    gtk_widget_set_margin_top(d->grid, 10);

    d->grid_wrap = ft_flow_wrap_new(d->grid);
    gtk_box_append(GTK_BOX(content), d->grid_wrap);

    d->empty = gtk_label_new("No saved playlists yet.");
    gtk_widget_set_halign(d->empty, GTK_ALIGN_START);
    gtk_label_set_xalign(GTK_LABEL(d->empty), 0);
    gtk_widget_set_margin_top(d->empty, 16);
    gtk_widget_add_css_class(d->empty, "dim-label");
    gtk_box_append(GTK_BOX(content), d->empty);

    GtkWidget *scrolled = gtk_scrolled_window_new();
    gtk_widget_set_hexpand(scrolled, TRUE);
    gtk_widget_set_vexpand(scrolled, TRUE);
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scrolled), content);
    gtk_box_append(GTK_BOX(box), scrolled);

    d->pool = ft_video_card_pool_new(
        G_CALLBACK(on_library_card_activated), d);

    g_object_set_data_full(G_OBJECT(box), "library-data", d,
                           library_view_data_free);

    library_reload(d);
    library_sync(d);

    return box;
}

void
ft_view_library_update(GtkWidget *view, FtApp *app)
{
    LibraryViewData *d = g_object_get_data(G_OBJECT(view), "library-data");
    if (!d) return;
    if (d->last_rev == app->data_revision)
        return;

    library_reload(d);
    library_sync(d);
}
