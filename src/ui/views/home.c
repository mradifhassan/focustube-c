/*
 * Category chips over a paged, channel-balanced feed.  The grid is reconciled
 * against the catalog with an id-keyed widget pool, so filter and data changes
 * reuse existing cards.
 */

#include <gtk/gtk.h>
#include <string.h>

#include "ui/views/home.h"
#include "app.h"
#include "router.h"
#include "ui/widgets/video_card.h"
#include "ui/widgets/card_pool.h"
#include "ui/widgets/flow_wrap.h"

/* 20 cards = four exact rows in the five-column desktop grid. */
#define PAGE_SIZE 20

typedef struct {
    FtApp *app;
    GtkWidget *grid;
    GtkWidget *grid_wrap;
    GtkWidget *status;
    GtkWidget *more_btn;

    GList *videos;      /* borrowed FtVideo* (catalog owns; filtered) */
    gchar *filter;      /* owned: "all" | "science" | "tech" */
    guint shown;        /* number of entries currently handed to the grid */
    guint last_rev;     /* data_revision this snapshot was built from */

    GRand *rng;         /* seeded once so the feed stays random but stable */

    FtCardPool *pool;

    GtkWidget *chips[8];
    guint n_chips;
} HomeViewData;

static void
home_view_data_free(gpointer user_data)
{
    HomeViewData *d = user_data;
    if (!d) return;
    ft_card_pool_free(d->pool);
    g_list_free(d->videos);
    g_clear_pointer(&d->filter, g_free);
    if (d->rng)
        g_rand_free(d->rng);
    g_free(d);
}

static void
home_sync(HomeViewData *d)
{
    guint total = g_list_length(d->videos);
    if (d->shown > total)
        d->shown = total;

    GList *prefix = NULL;
    guint n = 0;
    for (GList *l = d->videos; l && n < d->shown; l = l->next, n++)
        prefix = g_list_prepend(prefix, l->data);
    prefix = g_list_reverse(prefix);

    ft_card_pool_sync(d->grid, d->pool, prefix);
    g_list_free(prefix);

    if (d->more_btn)
        gtk_widget_set_visible(d->more_btn, d->shown < total);

    if (d->status) {
        gchar *txt;
        if (total == 0)
            txt = g_strdup("No videos in your feed yet.");
        else
            txt = g_strdup_printf("Showing %u of %u videos", d->shown, total);
        gtk_label_set_text(GTK_LABEL(d->status), txt);
        g_free(txt);
    }
}

static void
open_watch(FtApp *app, const gchar *video_id)
{
    /* One lookup instead of deep-copying the whole catalog. */
    FtVideo *new_video = ft_app_lookup_video_copy(app, video_id);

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
on_card_activated(FtVideoCard *card, const gchar *video_id, gpointer user_data)
{
    (void)card;
    HomeViewData *d = user_data;
    open_watch(d->app, video_id);
}

static gboolean
video_matches_filter(FtApp *app, const FtVideo *v, const gchar *filter)
{
    if (!filter || g_strcmp0(filter, "all") == 0)
        return TRUE;

    /* Classify from the "Subject:" line, not fragile title keywords. */
    const gchar *cat = ft_app_classify_video_subject(app, (FtVideo *)v);

    if (g_strcmp0(filter, "science") == 0)
        return g_strcmp0(cat, "science") == 0;

    if (g_strcmp0(filter, "tech") == 0)
        return g_strcmp0(cat, "math") == 0 || g_strcmp0(cat, "other") == 0;

    return TRUE;
}

static const gchar *
valid_filter(const gchar *filter)
{
    if (g_strcmp0(filter, "science") == 0) return "science";
    if (g_strcmp0(filter, "tech") == 0)    return "tech";
    return "all";
}

/* Rebuilds the snapshot from the app cache.  keep_shown preserves the user's
 * "Load more" expansion; a filter change starts again from page one. */
typedef struct {
    HomeViewData *d;
    FtApp *app;
} HomeScan;

static gboolean
scan_home_video_cb(FtVideo *v, gpointer user_data)
{
    HomeScan *scan = user_data;
    if (video_matches_filter(scan->app, v, scan->d->filter))
        scan->d->videos = g_list_append(scan->d->videos, v);
    return TRUE;
}

/* Fisher-Yates over a borrowed GList; only the order changes. */
static void
home_shuffle_list(GList **list, GRand *rng)
{
    guint n = g_list_length(*list);
    if (n < 2)
        return;

    gpointer *items = g_new(gpointer, n);
    guint i = 0;
    for (GList *l = *list; l; l = l->next)
        items[i++] = l->data;

    for (i = n; i > 1; i--) {
        guint j = g_rand_int_range(rng, 0, (gint32)i);
        gpointer tmp = items[i - 1];
        items[i - 1] = items[j];
        items[j] = tmp;
    }

    g_list_free(*list);
    *list = NULL;
    for (i = 0; i < n; i++)
        *list = g_list_prepend(*list, items[i]);
    *list = g_list_reverse(*list);
    g_free(items);
}

static const gchar *
home_channel_key(const FtVideo *v)
{
    if (v->channel_id && *v->channel_id &&
        g_strcmp0(v->channel_id, "CHANNEL_ID") != 0)
        return v->channel_id;
    if (v->channel_name && *v->channel_name)
        return v->channel_name;
    return "unknown";
}

/* Owns only the GList nodes; the FtVideo pointers belong to the catalog. */
typedef struct {
    GList *items;
} FeedBucket;

static void
feed_bucket_free(gpointer data)
{
    FeedBucket *b = data;
    g_list_free(b->items);
    g_free(b);
}

/* Builds a channel-balanced random feed.  Shuffling the whole catalog lets a
 * 3,000-video channel dominate the first page, so videos are bucketed by
 * channel and taken one per channel per round. */
static void
home_shuffle_feed(HomeViewData *d)
{
    GList *input = d->videos;
    d->videos = NULL;
    if (!input)
        return;

    GHashTable *by_channel = g_hash_table_new_full(
        g_str_hash, g_str_equal, g_free, NULL);
    GHashTable *seen_ids = g_hash_table_new(g_str_hash, g_str_equal);
    GPtrArray *buckets = g_ptr_array_new_with_free_func(feed_bucket_free);
    guint total = 0;

    for (GList *l = input; l; l = l->next) {
        FtVideo *v = l->data;

        /* The merged catalog can list the same upload twice; cards are keyed
         * by video id, so a duplicate would shrink the grid. */
        if (v->id && *v->id) {
            if (g_hash_table_contains(seen_ids, v->id))
                continue;
            g_hash_table_add(seen_ids, v->id);
        }

        const gchar *key = home_channel_key(v);
        FeedBucket *bucket = g_hash_table_lookup(by_channel, key);
        if (!bucket) {
            bucket = g_new0(FeedBucket, 1);
            g_ptr_array_add(buckets, bucket);
            g_hash_table_insert(by_channel, g_strdup(key), bucket);
        }
        bucket->items = g_list_append(bucket->items, v);
        total++;
    }
    g_list_free(input);          /* nodes only */
    g_hash_table_destroy(seen_ids);
    g_hash_table_destroy(by_channel);

    for (guint i = 0; i < buckets->len; i++) {
        FeedBucket *bucket = g_ptr_array_index(buckets, i);
        home_shuffle_list(&bucket->items, d->rng);
    }

    /* Vary which channel leads each feed. */
    for (guint i = buckets->len; i > 1; i--) {
        guint j = g_rand_int_range(d->rng, 0, (gint32)i);
        gpointer tmp = g_ptr_array_index(buckets, i - 1);
        g_ptr_array_index(buckets, i - 1) = g_ptr_array_index(buckets, j);
        g_ptr_array_index(buckets, j) = tmp;
    }

    guint remaining = total;
    while (remaining > 0) {
        gboolean took = FALSE;
        for (guint i = 0; i < buckets->len; i++) {
            FeedBucket *bucket = g_ptr_array_index(buckets, i);
            if (!bucket->items)
                continue;
            d->videos = g_list_prepend(d->videos, bucket->items->data);
            bucket->items = g_list_delete_link(bucket->items,
                                               bucket->items);
            remaining--;
            took = TRUE;
        }
        if (!took)
            break;
    }
    d->videos = g_list_reverse(d->videos);
    g_ptr_array_free(buckets, TRUE);
}

static void
home_reload(HomeViewData *d, gboolean keep_shown)
{
    FtApp *app = d->app;
    guint previous_shown = d->shown;

    g_list_free(d->videos);
    d->videos = NULL;

    g_free(d->filter);
    d->filter = g_strdup(valid_filter(app->feed_filter));

    /* Filter borrowed catalog entries.  The catalog outlives the view and API
     * arrivals only prepend, so the pointers stay valid until the next
     * reload. */
    HomeScan scan = { d, app };
    ft_app_foreach_cached_video(app, scan_home_video_cb, &scan);
    home_shuffle_feed(d);

    guint total = g_list_length(d->videos);
    if (keep_shown && previous_shown > 0)
        d->shown = MIN(previous_shown, total);
    else
        d->shown = MIN((guint)PAGE_SIZE, total);
    d->last_rev = app->data_revision;
}

static void
home_highlight_chips(HomeViewData *d)
{
    for (guint i = 0; i < d->n_chips; i++) {
        const gchar *chip_key = g_object_get_data(G_OBJECT(d->chips[i]),
                                                  "filter-key");
        gboolean active = g_strcmp0(chip_key, d->filter) == 0;
        gtk_widget_remove_css_class(d->chips[i],
            active ? "flat" : "suggested-action");
        gtk_widget_add_css_class(d->chips[i],
            active ? "suggested-action" : "flat");
    }
}

static void
on_load_more(GtkButton *btn, gpointer user_data)
{
    (void)btn;
    HomeViewData *d = user_data;
    d->shown += PAGE_SIZE;
    home_sync(d);
}

static void
on_chip_clicked(GtkButton *btn, gpointer user_data)
{
    HomeViewData *d = user_data;
    FtApp *app = d->app;
    const gchar *key = g_object_get_data(G_OBJECT(btn), "filter-key");
    if (!key) key = "all";

    /* "Playlists" navigates to the library instead of filtering. */
    if (g_strcmp0(key, "playlists") == 0) {
        ft_app_set_watch_video(app, NULL);
        ft_app_clear_selected_playlist(app);
        g_clear_pointer(&app->selected_channel_id, g_free);
        g_clear_pointer(&app->feed_filter, g_free);
        app->feed_filter = g_strdup("playlists");
        app->active_view = FT_VIEW_LIBRARY;
        ft_app_render(app);
        ft_router_sync_hash(app);
        return;
    }

    g_clear_pointer(&app->feed_filter, g_free);
    app->feed_filter = g_strdup(key);

    /* Patch the retained grid; do not rebuild the view. */
    home_reload(d, FALSE);
    home_highlight_chips(d);
    home_sync(d);
}

/* Explicit background so the grid area looks the same on every GTK theme. */
static GtkCssProvider *
home_css(void)
{
    static GtkCssProvider *css = NULL;
    if (css)
        return css;

    css = gtk_css_provider_new();
    gtk_css_provider_load_from_string(css,
        ".ft-home { background-color: #0f0f0f; }"
        ".ft-home-scroll, .ft-home-scroll viewport {"
        "  background-color: transparent;"
        "}"
        ".ft-home-grid { background-color: transparent; }");
    gtk_style_context_add_provider_for_display(
        gdk_display_get_default(), GTK_STYLE_PROVIDER(css),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    return css;
}

GtkWidget *
ft_view_home_new(FtApp *app)
{
    home_css();

    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_hexpand(box, TRUE);
    gtk_widget_set_vexpand(box, TRUE);
    gtk_widget_set_margin_start(box, 12);
    gtk_widget_set_margin_end(box, 12);
    gtk_widget_set_margin_top(box, 8);
    gtk_widget_add_css_class(box, "ft-home");

    HomeViewData *d = g_new0(HomeViewData, 1);
    d->app = app;
    d->filter = g_strdup("all");
    d->last_rev = G_MAXUINT;
    d->rng = g_rand_new_with_seed((guint32)(
        g_get_real_time() ^ (gint64)g_get_monotonic_time()));

    GtkWidget *chips = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
    gtk_widget_set_halign(chips, GTK_ALIGN_START);
    gtk_widget_set_margin_bottom(chips, 8);

    static const struct { const gchar *label, *key; } filters[] = {
        { "All",               "all"       },
        { "Playlists",         "playlists" },
        { "Science & Physics", "science"   },
        { "Technology & Math", "tech"      },
    };
    static GtkCssProvider *chip_css = NULL;
    if (!chip_css) {
        chip_css = gtk_css_provider_new();
        gtk_css_provider_load_from_string(chip_css,
            "button { border-radius: 999px; padding: 4px 14px; }");
        gtk_style_context_add_provider_for_display(
            gdk_display_get_default(), GTK_STYLE_PROVIDER(chip_css),
            GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }

    for (guint i = 0; i < G_N_ELEMENTS(filters); i++) {
        GtkWidget *btn = gtk_button_new_with_label(filters[i].label);
        gtk_widget_add_css_class(btn, "flat");
        gtk_widget_add_css_class(btn, "ft-chip");
        g_object_set_data(G_OBJECT(btn), "filter-key", (gpointer)filters[i].key);
        gtk_box_append(GTK_BOX(chips), btn);
        d->chips[d->n_chips++] = btn;
        g_signal_connect(btn, "clicked", G_CALLBACK(on_chip_clicked), d);
    }

    d->status = gtk_label_new(NULL);
    gtk_widget_set_halign(d->status, GTK_ALIGN_START);
    gtk_label_set_xalign(GTK_LABEL(d->status), 0);
    gtk_widget_add_css_class(d->status, "dim-label");
    gtk_widget_set_margin_bottom(d->status, 6);

    d->grid = gtk_flow_box_new();
    gtk_flow_box_set_max_children_per_line(GTK_FLOW_BOX(d->grid), 5);
    gtk_flow_box_set_min_children_per_line(GTK_FLOW_BOX(d->grid), 1);
    gtk_flow_box_set_row_spacing(GTK_FLOW_BOX(d->grid), 24);
    gtk_flow_box_set_column_spacing(GTK_FLOW_BOX(d->grid), 18);
    gtk_flow_box_set_selection_mode(GTK_FLOW_BOX(d->grid), GTK_SELECTION_NONE);
    gtk_flow_box_set_homogeneous(GTK_FLOW_BOX(d->grid), TRUE);
    gtk_widget_set_hexpand(d->grid, TRUE);
    gtk_widget_set_valign(d->grid, GTK_ALIGN_START);
    gtk_widget_set_vexpand(d->grid, TRUE);
    gtk_widget_set_margin_start(d->grid, 4);
    gtk_widget_set_margin_end(d->grid, 4);
    gtk_widget_add_css_class(d->grid, "ft-home-grid");

    d->grid_wrap = ft_flow_wrap_new(d->grid);

    GtkWidget *scrolled = gtk_scrolled_window_new();
    gtk_widget_set_vexpand(scrolled, TRUE);
    gtk_widget_set_hexpand(scrolled, TRUE);
    gtk_widget_add_css_class(scrolled, "ft-home-scroll");
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scrolled), d->grid_wrap);

    d->more_btn = gtk_button_new_with_label("Load more");
    gtk_widget_set_halign(d->more_btn, GTK_ALIGN_CENTER);
    gtk_widget_set_margin_top(d->more_btn, 12);
    gtk_widget_set_margin_bottom(d->more_btn, 12);
    g_signal_connect(d->more_btn, "clicked", G_CALLBACK(on_load_more), d);

    gtk_box_append(GTK_BOX(box), chips);
    gtk_box_append(GTK_BOX(box), d->status);
    gtk_box_append(GTK_BOX(box), scrolled);
    gtk_box_append(GTK_BOX(box), d->more_btn);

    d->pool = ft_video_card_pool_new(G_CALLBACK(on_card_activated), d);

    g_object_set_data_full(G_OBJECT(box), "home-data", d, home_view_data_free);

    home_reload(d, FALSE);
    home_highlight_chips(d);
    home_sync(d);

    return box;
}

void
ft_view_home_update(GtkWidget *view, FtApp *app)
{
    HomeViewData *d = g_object_get_data(G_OBJECT(view), "home-data");
    if (!d) return;

    const gchar *want = valid_filter(app->feed_filter);
    gboolean filter_changed = g_strcmp0(d->filter, want) != 0;
    gboolean data_changed = d->last_rev != app->data_revision;

    if (!filter_changed && !data_changed)
        return;

    /* A filter change starts from page one; new data keeps the expansion. */
    home_reload(d, !filter_changed);
    home_highlight_chips(d);
    home_sync(d);
}
