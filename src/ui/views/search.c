/*
 * Searches the local catalog for videos and playlists.  The retained view
 * patches its headings and grids in place, reusing cards by id.
 */

#include <gtk/gtk.h>
#include <string.h>
#include "ui/views/search.h"
#include "app.h"
#include "router.h"
#include "ui/widgets/video_card.h"
#include "ui/widgets/card_pool.h"
#include "ui/widgets/flow_wrap.h"

#define SEARCH_PAGE_SIZE 24

typedef struct {
    FtApp *app;
    GtkWidget *heading;
    GtkWidget *sub;
    GtkWidget *content;

    GtkWidget *pl_section;
    GtkWidget *pl_head_row;
    GtkWidget *pl_head_label;
    GtkWidget *pl_list;
    GtkWidget *pl_wrap;

    GtkWidget *v_head_row;
    GtkWidget *v_head_label;
    GtkWidget *grid;
    GtkWidget *grid_wrap;
    GtkWidget *status;
    GtkWidget *more_btn;
    GtkWidget *none_label;

    GList *videos;      /* borrowed matching videos (catalog owns) */
    GList *playlists;   /* owned, enriched matching playlists */
    gchar *query;       /* owned query the lists were built for */
    guint shown;
    guint last_rev;

    FtCardPool *video_pool;
    FtCardPool *playlist_pool;
} SearchViewData;

static void
search_view_data_free(gpointer user_data)
{
    SearchViewData *sv = user_data;
    if (!sv) return;
    ft_card_pool_free(sv->video_pool);
    ft_card_pool_free(sv->playlist_pool);
    g_list_free(sv->videos);
    g_list_free_full(sv->playlists, (GDestroyNotify)ft_playlist_free);
    g_clear_pointer(&sv->query, g_free);
    g_free(sv);
}

static void
on_search_card_activated(FtVideoCard *card, const gchar *video_id,
                         gpointer user_data)
{
    (void)card;
    SearchViewData *sv = user_data;
    FtApp *app = sv->app;

    FtVideo *new_video = NULL;
    for (GList *l = sv->videos; l; l = l->next) {
        FtVideo *v = l->data;
        if (g_strcmp0(v->id, video_id) == 0) { new_video = ft_video_copy(v); break; }
    }

    if (!new_video) {
        new_video = ft_video_new();
        new_video->id = g_strdup(video_id);
        new_video->title = g_strdup("Video");
        new_video->channel_name = g_strdup("YouTube Channel");
    }

    ft_app_set_watch_video(app, new_video);
    ft_app_clear_selected_playlist(app);

    app->active_view = FT_VIEW_WATCH;
    ft_app_render(app);
    ft_router_sync_hash(app);
}

static void
on_search_playlist_activated(FtVideoCard *card, const gchar *playlist_id,
                             gpointer user_data)
{
    (void)card;
    SearchViewData *sv = user_data;
    FtApp *app = sv->app;
    if (!playlist_id) return;

    FtPlaylist *copy = NULL;
    for (GList *l = sv->playlists; l; l = l->next) {
        FtPlaylist *p = l->data;
        if (g_strcmp0(p->id, playlist_id) == 0) { copy = ft_playlist_copy(p); break; }
    }
    if (!copy) return;

    ft_app_set_watch_video(app, NULL);
    ft_app_set_selected_playlist(app, copy);
    app->active_view = FT_VIEW_PLAYLIST_DETAIL;
    ft_app_render(app);
    ft_router_sync_hash(app);
}

static gboolean
contains_ci(const gchar *haystack, const gchar *needle_lower)
{
    if (!haystack || !*haystack) return FALSE;
    gchar *lower = g_utf8_strdown(haystack, -1);
    gboolean match = g_strstr_len(lower, -1, needle_lower) != NULL;
    g_free(lower);
    return match;
}

typedef struct {
    SearchViewData *sv;
    const gchar *needle_lower;
} SearchScan;

static gboolean
scan_video_cb(FtVideo *v, gpointer user_data)
{
    SearchScan *scan = user_data;
    if (contains_ci(v->title, scan->needle_lower) ||
        contains_ci(v->channel_name, scan->needle_lower) ||
        contains_ci(v->description, scan->needle_lower))
        scan->sv->videos = g_list_append(scan->sv->videos, v);
    return TRUE;
}

static gboolean
scan_playlist_cb(FtPlaylist *p, gpointer user_data)
{
    SearchScan *scan = user_data;
    if (contains_ci(p->title, scan->needle_lower) ||
        contains_ci(p->channel_name, scan->needle_lower)) {
        /* The catalog stores bare child ids, so the copy must be enriched
         * before a missing channel name can be inherited. */
        FtPlaylist *copy = ft_playlist_copy(p);
        ft_app_enrich_playlist(scan->sv->app, copy);
        scan->sv->playlists = g_list_append(scan->sv->playlists, copy);
    }
    return TRUE;
}

static void
fill_results(SearchViewData *sv, const gchar *query)
{
    FtApp *app = sv->app;
    gchar *q_lower = g_utf8_strdown(query, -1);
    SearchScan scan = { sv, q_lower };

    /* Scan borrowed entries and copy only the matches; deep-copying the whole
     * catalog on each keystroke blocked the main thread. */
    ft_app_foreach_cached_video(app, scan_video_cb, &scan);
    ft_app_foreach_cached_playlist(app, scan_playlist_cb, &scan);

    g_free(q_lower);
}

static GtkCssProvider *
section_css(void)
{
    static GtkCssProvider *css = NULL;
    if (!css) {
        css = gtk_css_provider_new();
        gtk_css_provider_load_from_string(css,
            ".ft-section-bar { background-color: #3ea6ff; border-radius: 2px; }"
            ".ft-section-title { font-weight: bold; font-size: 1.05rem; }"
            ".ft-page-title { font-weight: bold; font-size: 1.4rem; }");
        gtk_style_context_add_provider_for_display(
            gdk_display_get_default(), GTK_STYLE_PROVIDER(css),
            GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    return css;
}

static GtkWidget *
section_heading(const gchar *text, GtkWidget **out_label)
{
    section_css();

    GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_widget_set_margin_top(row, 8);
    gtk_widget_set_margin_bottom(row, 4);

    GtkWidget *bar = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_size_request(bar, 4, -1);
    gtk_widget_set_valign(bar, GTK_ALIGN_FILL);
    gtk_widget_add_css_class(bar, "ft-section-bar");
    gtk_box_append(GTK_BOX(row), bar);

    GtkWidget *label = gtk_label_new(text);
    gtk_widget_set_halign(label, GTK_ALIGN_START);
    gtk_label_set_xalign(GTK_LABEL(label), 0);
    gtk_widget_add_css_class(label, "ft-section-title");
    gtk_box_append(GTK_BOX(row), label);

    if (out_label)
        *out_label = label;
    return row;
}

static void
search_sync(SearchViewData *sv)
{
    guint n_videos = g_list_length(sv->videos);
    guint n_playlists = g_list_length(sv->playlists);
    guint total = n_videos + n_playlists;

    if (sv->shown > n_videos)
        sv->shown = n_videos;

    const gchar *query = sv->query ? sv->query : "";

    gchar *header_text = g_strdup_printf("Search results for \"%s\"", query);
    gtk_label_set_text(GTK_LABEL(sv->heading), header_text);
    g_free(header_text);

    gchar *sub_text = g_strdup_printf(
        "%u result%s found across your channels", total, total == 1 ? "" : "s");
    gtk_label_set_text(GTK_LABEL(sv->sub), sub_text);
    g_free(sub_text);

    gtk_widget_set_visible(sv->pl_section, n_playlists > 0);
    if (n_playlists > 0) {
        gchar *pl_head = g_strdup_printf("Playlists (%u)", n_playlists);
        gtk_label_set_text(GTK_LABEL(sv->pl_head_label), pl_head);
        g_free(pl_head);

        GList *cards = NULL;
        for (GList *l = sv->playlists; l; l = l->next)
            cards = g_list_append(cards,
                ft_video_card_item_from_playlist(l->data));
        ft_card_pool_sync(sv->pl_list, sv->playlist_pool, cards);
        g_list_free_full(cards, (GDestroyNotify)ft_video_free);
    }

    gtk_widget_set_visible(sv->v_head_row, n_videos > 0);
    gtk_widget_set_visible(sv->grid, n_videos > 0);
    if (n_videos > 0) {
        gchar *v_head = g_strdup_printf("Videos (%u)", n_videos);
        gtk_label_set_text(GTK_LABEL(sv->v_head_label), v_head);
        g_free(v_head);

        GList *prefix = NULL;
        guint n = 0;
        for (GList *l = sv->videos; l && n < sv->shown; l = l->next, n++)
            prefix = g_list_prepend(prefix, l->data);
        prefix = g_list_reverse(prefix);
        ft_card_pool_sync(sv->grid, sv->video_pool, prefix);
        g_list_free(prefix);
    }

    gboolean show_pager = n_videos > 0;
    gtk_widget_set_visible(sv->status, show_pager);
    gtk_widget_set_visible(sv->more_btn, show_pager && sv->shown < n_videos);
    if (show_pager) {
        gchar *txt = g_strdup_printf("Showing %u of %u videos",
                                     sv->shown, n_videos);
        gtk_label_set_text(GTK_LABEL(sv->status), txt);
        g_free(txt);
    }

    gtk_widget_set_visible(sv->none_label, total == 0);
    if (total == 0) {
        gchar *none_text = g_strdup_printf(
            "No results found for \"%s\".\nTry different keywords or check "
            "your spelling.", query);
        gtk_label_set_text(GTK_LABEL(sv->none_label), none_text);
        g_free(none_text);
    }
}

static void
search_reload(SearchViewData *sv, const gchar *query)
{
    g_list_free(sv->videos);
    g_list_free_full(sv->playlists, (GDestroyNotify)ft_playlist_free);
    sv->videos = NULL;
    sv->playlists = NULL;

    g_free(sv->query);
    sv->query = g_strdup(query ? query : "");

    fill_results(sv, sv->query);
    sv->shown = MIN((guint)SEARCH_PAGE_SIZE, g_list_length(sv->videos));
    sv->last_rev = sv->app->data_revision;
}

static void
search_apply(SearchViewData *sv)
{
    search_sync(sv);
}

static void
on_search_load_more(GtkButton *btn, gpointer user_data)
{
    (void)btn;
    SearchViewData *sv = user_data;
    sv->shown += SEARCH_PAGE_SIZE;
    search_sync(sv);
}

GtkWidget *
ft_view_search_new(FtApp *app)
{
    const gchar *query = app->search_query ? app->search_query : "";

    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_hexpand(box, TRUE);
    gtk_widget_set_vexpand(box, TRUE);
    gtk_widget_set_margin_start(box, 12);
    gtk_widget_set_margin_end(box, 12);
    gtk_widget_set_margin_top(box, 8);

    SearchViewData *sv = g_new0(SearchViewData, 1);
    sv->app = app;
    sv->last_rev = G_MAXUINT;

    sv->heading = gtk_label_new(NULL);
    gtk_widget_set_halign(sv->heading, GTK_ALIGN_START);
    gtk_label_set_xalign(GTK_LABEL(sv->heading), 0);
    gtk_label_set_wrap(GTK_LABEL(sv->heading), TRUE);
    gtk_widget_set_margin_bottom(sv->heading, 2);
    gtk_widget_add_css_class(sv->heading, "ft-page-title");
    gtk_box_append(GTK_BOX(box), sv->heading);

    sv->sub = gtk_label_new(NULL);
    gtk_widget_set_halign(sv->sub, GTK_ALIGN_START);
    gtk_label_set_xalign(GTK_LABEL(sv->sub), 0);
    gtk_widget_add_css_class(sv->sub, "dim-label");
    gtk_widget_set_margin_bottom(sv->sub, 10);
    gtk_box_append(GTK_BOX(box), sv->sub);

    sv->content = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_hexpand(sv->content, TRUE);

    sv->pl_section = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    sv->pl_head_row = section_heading("", &sv->pl_head_label);
    gtk_box_append(GTK_BOX(sv->pl_section), sv->pl_head_row);

    sv->pl_list = gtk_flow_box_new();
    gtk_flow_box_set_max_children_per_line(GTK_FLOW_BOX(sv->pl_list), 5);
    gtk_flow_box_set_min_children_per_line(GTK_FLOW_BOX(sv->pl_list), 1);
    gtk_flow_box_set_row_spacing(GTK_FLOW_BOX(sv->pl_list), 24);
    gtk_flow_box_set_column_spacing(GTK_FLOW_BOX(sv->pl_list), 18);
    gtk_flow_box_set_selection_mode(GTK_FLOW_BOX(sv->pl_list),
                                    GTK_SELECTION_NONE);
    gtk_flow_box_set_homogeneous(GTK_FLOW_BOX(sv->pl_list), TRUE);
    gtk_widget_add_css_class(sv->pl_list, "ft-search-playlists");
    gtk_widget_set_hexpand(sv->pl_list, TRUE);
    gtk_widget_set_valign(sv->pl_list, GTK_ALIGN_START);
    gtk_widget_set_margin_bottom(sv->pl_list, 12);
    sv->pl_wrap = ft_flow_wrap_new(sv->pl_list);
    gtk_box_append(GTK_BOX(sv->pl_section), sv->pl_wrap);
    gtk_box_append(GTK_BOX(sv->content), sv->pl_section);

    sv->v_head_row = section_heading("", &sv->v_head_label);
    gtk_box_append(GTK_BOX(sv->content), sv->v_head_row);

    sv->grid = gtk_flow_box_new();
    gtk_flow_box_set_max_children_per_line(GTK_FLOW_BOX(sv->grid), 5);
    gtk_flow_box_set_min_children_per_line(GTK_FLOW_BOX(sv->grid), 1);
    gtk_flow_box_set_row_spacing(GTK_FLOW_BOX(sv->grid), 24);
    gtk_flow_box_set_column_spacing(GTK_FLOW_BOX(sv->grid), 18);
    gtk_flow_box_set_selection_mode(GTK_FLOW_BOX(sv->grid), GTK_SELECTION_NONE);
    gtk_flow_box_set_homogeneous(GTK_FLOW_BOX(sv->grid), TRUE);
    gtk_widget_set_hexpand(sv->grid, TRUE);
    gtk_widget_set_valign(sv->grid, GTK_ALIGN_START);
    gtk_widget_set_margin_start(sv->grid, 4);
    gtk_widget_set_margin_end(sv->grid, 4);
    sv->grid_wrap = ft_flow_wrap_new(sv->grid);
    gtk_box_append(GTK_BOX(sv->content), sv->grid_wrap);

    sv->status = gtk_label_new(NULL);
    gtk_widget_set_halign(sv->status, GTK_ALIGN_START);
    gtk_label_set_xalign(GTK_LABEL(sv->status), 0);
    gtk_widget_add_css_class(sv->status, "dim-label");
    gtk_widget_set_margin_top(sv->status, 6);
    gtk_widget_set_margin_bottom(sv->status, 6);
    gtk_box_append(GTK_BOX(sv->content), sv->status);

    sv->more_btn = gtk_button_new_with_label("Load more");
    gtk_widget_set_halign(sv->more_btn, GTK_ALIGN_CENTER);
    gtk_widget_set_margin_top(sv->more_btn, 12);
    gtk_widget_set_margin_bottom(sv->more_btn, 12);
    g_signal_connect(sv->more_btn, "clicked",
                     G_CALLBACK(on_search_load_more), sv);
    gtk_box_append(GTK_BOX(sv->content), sv->more_btn);

    sv->none_label = gtk_label_new(NULL);
    gtk_widget_set_halign(sv->none_label, GTK_ALIGN_START);
    gtk_label_set_xalign(GTK_LABEL(sv->none_label), 0);
    gtk_label_set_wrap(GTK_LABEL(sv->none_label), FALSE);
    gtk_widget_set_margin_top(sv->none_label, 16);
    gtk_widget_set_margin_start(sv->none_label, 6);
    gtk_widget_add_css_class(sv->none_label, "dim-label");
    gtk_box_append(GTK_BOX(sv->content), sv->none_label);

    GtkWidget *scrolled = gtk_scrolled_window_new();
    gtk_widget_set_hexpand(scrolled, TRUE);
    gtk_widget_set_vexpand(scrolled, TRUE);
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scrolled), sv->content);
    gtk_box_append(GTK_BOX(box), scrolled);

    /* Pools reuse cards across queries and data revisions. */
    sv->video_pool = ft_video_card_pool_new(
        G_CALLBACK(on_search_card_activated), sv);
    sv->playlist_pool = ft_video_card_pool_new(
        G_CALLBACK(on_search_playlist_activated), sv);

    g_object_set_data_full(G_OBJECT(box), "search-data", sv,
                           search_view_data_free);

    search_reload(sv, query);
    search_apply(sv);

    return box;
}

void
ft_view_search_update(GtkWidget *view, FtApp *app)
{
    SearchViewData *sv = g_object_get_data(G_OBJECT(view), "search-data");
    if (!sv) return;

    const gchar *query = app->search_query ? app->search_query : "";
    gboolean query_changed = g_strcmp0(sv->query, query) != 0;
    gboolean data_changed = sv->last_rev != app->data_revision;

    if (!query_changed && !data_changed)
        return;

    search_reload(sv, query);
    search_apply(sv);
}
