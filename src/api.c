/*
 * Async HTTP via libcurl and JSON parsing via json-c.  Stream resolution tries
 * yt-dlp first, then public Invidious instances; callbacks run on the main loop.
 */

#include <string.h>

#include <glib/gstdio.h>

#include "api.h"
#include "app.h"
#include "config.h"
#include "platform.h"
#include "storage.h"

static gchar *g_last_working_instance = NULL;
static GMutex g_instance_mutex;

const gchar *
ft_api_get_next_instance(void)
{
    g_mutex_lock(&g_instance_mutex);
    if (g_last_working_instance) {
        const gchar *inst = g_last_working_instance;
        g_mutex_unlock(&g_instance_mutex);
        return inst;
    }
    g_mutex_unlock(&g_instance_mutex);
    return INVIDIOUS_INSTANCES[0];
}

void
ft_api_remember_instance(const gchar *instance)
{
    g_return_if_fail(instance != NULL);
    g_mutex_lock(&g_instance_mutex);
    g_clear_pointer(&g_last_working_instance, g_free);
    g_last_working_instance = g_strdup(instance);
    g_mutex_unlock(&g_instance_mutex);
}

static size_t
curl_write_cb(char *ptr, size_t size, size_t nmemb, gpointer user_data)
{
    GByteArray *ba = user_data;
    size_t total = size * nmemb;
    g_byte_array_append(ba, (const guint8 *)ptr, total);
    return total;
}

typedef struct FtApiRequest {
    gchar *url;
    FtApiCallback callback;
    gpointer user_data;
    GCancellable *cancellable;
    json_object *result;
    gchar *error_message;
} FtApiRequest;

static gboolean ft_api_invoke_callback(gpointer user_data);

static void
ft_api_request_free(FtApiRequest *req)
{
    if (!req) return;
    g_clear_pointer(&req->url, g_free);
    g_clear_pointer(&req->error_message, g_free);
    if (req->result) json_object_put(req->result);
    if (req->cancellable) g_object_unref(req->cancellable);
    g_free(req);
}

static void
ft_api_worker(GTask *task, gpointer source_object, gpointer task_data,
              GCancellable *cancellable)
{
    (void)task; (void)source_object; (void)cancellable;
    FtApiRequest *req = task_data;

    CURL *curl = curl_easy_init();
    if (!curl) {
        req->error_message = g_strdup("failed to init curl");
        goto done;
    }

    GByteArray *ba = g_byte_array_new();

    curl_easy_setopt(curl, CURLOPT_URL, req->url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, curl_write_cb);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, ba);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, API_FETCH_TIMEOUT_MS);
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT_MS, API_CONNECT_TIMEOUT_MS);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "OpenLecture/3.0");
    curl_easy_setopt(curl, CURLOPT_ACCEPT_ENCODING, "");
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);

    if (req->cancellable && g_cancellable_is_cancelled(req->cancellable)) {
        req->error_message = g_strdup("cancelled");
        goto cleanup;
    }

    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        req->error_message = g_strdup_printf("curl error: %s", curl_easy_strerror(res));
        goto cleanup;
    }

    long http_code = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
    if (http_code < 200 || http_code >= 300) {
        req->error_message = g_strdup_printf("HTTP %ld", http_code);
        goto cleanup;
    }

    gsize len = ba->len;
    gchar *json_text = g_malloc(len + 1);
    memcpy(json_text, ba->data, len);
    json_text[len] = '\0';

    json_tokener *tok = json_tokener_new();
    req->result = json_tokener_parse_ex(tok, json_text, len);
    json_tokener_free(tok);
    g_free(json_text);

    if (!req->result) {
        req->error_message = g_strdup("failed to parse JSON");
    }

cleanup:
    curl_easy_cleanup(curl);
    g_byte_array_free(ba, TRUE);

done:
    /* Marshal to the main thread.  req is freed by the GTask after this
     * returns, so its fields are transferred, never shared. */
    typedef struct {
        FtApiCallback cb;
        json_object *result;
        gchar *error;
        gpointer user_data;
    } CbData;
    CbData *cd = g_new0(CbData, 1);
    cd->cb = req->callback;
    cd->result = req->result;            /* transfer */
    req->result = NULL;
    cd->error = req->error_message;      /* transfer */
    req->error_message = NULL;
    cd->user_data = req->user_data;

    g_idle_add((GSourceFunc)ft_api_invoke_callback, cd);
}

static gboolean
ft_api_invoke_callback(gpointer user_data)
{
    typedef struct {
        FtApiCallback cb;
        json_object *result;
        gchar *error;
        gpointer user_data;
    } CbData;
    CbData *cd = user_data;

    if (cd->cb) cd->cb(cd->result, cd->error, cd->user_data);
    if (cd->result) json_object_put(cd->result);
    g_clear_pointer(&cd->error, g_free);
    g_free(cd);
    return G_SOURCE_REMOVE;
}

static gsize g_curl_once = 0;

void
ft_api_ensure_curl_init(void)
{
    if (g_once_init_enter(&g_curl_once)) {
        curl_global_init(CURL_GLOBAL_DEFAULT);
        g_once_init_leave(&g_curl_once, 1);
    }
}

void
ft_api_get_json(const gchar *url, FtApiCallback callback, gpointer user_data,
                GCancellable *cancellable)
{
    g_return_if_fail(url != NULL && callback != NULL);
    ft_api_ensure_curl_init();

    FtApiRequest *req = g_new0(FtApiRequest, 1);
    req->url = g_strdup(url);
    req->callback = callback;
    req->user_data = user_data;
    req->cancellable = cancellable ? g_object_ref(cancellable) : NULL;

    GTask *task = g_task_new(NULL, NULL, NULL, NULL);
    g_task_set_task_data(task, req, (GDestroyNotify)ft_api_request_free);
    g_task_run_in_thread(task, ft_api_worker);
    g_object_unref(task);
}

typedef struct {
    FtApp *app;
    gchar *path;
    FtApiCallback callback;
    gpointer user_data;
    GCancellable *cancellable;
    gint remaining;
    gboolean done;
    gchar *last_error;
    GMutex mutex;
} FtRaceContext;

static void
ft_race_context_free(FtRaceContext *rc)
{
    if (!rc) return;
    g_free(rc->path);
    g_free(rc->last_error);
    if (rc->cancellable) g_object_unref(rc->cancellable);
    g_mutex_clear(&rc->mutex);
    g_free(rc);
}

static void
ft_race_instance_cb(json_object *result, const gchar *error, gpointer user_data)
{
    FtRaceContext *rc = user_data;
    gboolean deliver_ok = FALSE;
    gboolean deliver_fail = FALSE;
    gboolean free_now = FALSE;

    g_mutex_lock(&rc->mutex);
    rc->remaining--;

    if (!rc->done) {
        if (result && !error) {
            rc->done = TRUE;
            deliver_ok = TRUE;
        } else if (rc->remaining <= 0) {
            rc->done = TRUE;
            deliver_fail = TRUE;
        }
    }
    if (error && *error) {
        g_free(rc->last_error);
        rc->last_error = g_strdup(error);
    }
    free_now = rc->remaining <= 0;
    g_mutex_unlock(&rc->mutex);

    if (deliver_ok && rc->callback)
        rc->callback(result, NULL, rc->user_data);
    else if (deliver_fail && rc->callback) {
        gchar *message = rc->last_error
            ? g_strdup_printf("all Invidious instances failed (%s)",
                              rc->last_error)
            : g_strdup("all Invidious instances failed");
        rc->callback(NULL, message, rc->user_data);
        g_free(message);
    }

    if (free_now)
        ft_race_context_free(rc);
}

void
ft_api_race_instances(const gchar *path, FtApiCallback callback,
                      gpointer user_data, GCancellable *cancellable)
{
    g_return_if_fail(path != NULL && callback != NULL);

    const gchar *first = ft_api_get_next_instance();

    GList *order = NULL;
    order = g_list_append(order, g_strdup(first));
    for (guint i = 0; i < INVIDIOUS_INSTANCE_COUNT; i++) {
        if (g_strcmp0(INVIDIOUS_INSTANCES[i], first) != 0)
            order = g_list_append(order, g_strdup(INVIDIOUS_INSTANCES[i]));
    }

    FtRaceContext *rc = g_new0(FtRaceContext, 1);
    rc->path = g_strdup(path);
    rc->callback = callback;
    rc->user_data = user_data;
    rc->cancellable = cancellable ? g_object_ref(cancellable) : NULL;
    rc->remaining = g_list_length(order);
    g_mutex_init(&rc->mutex);

    for (GList *l = order; l; l = l->next) {
        gchar *instance = l->data;
        gchar *url = g_strdup_printf("%s%s", instance, path);

        GCancellable *child_canc = g_cancellable_new();

        ft_api_get_json(url, ft_race_instance_cb, rc, child_canc);
        g_object_unref(child_canc);

        g_free(url);
    }

    g_list_free_full(order, g_free);
}

/* The response is stored under the channel that was requested, not whatever
 * channel happens to be selected when it arrives. */
typedef struct {
    FtApp *app;
    gchar *channel_id;
} ChannelFetchCtx;

static void
on_channel_videos(json_object *result, const gchar *error, gpointer user_data)
{
    ChannelFetchCtx *ctx = user_data;
    FtApp *app = ctx->app;
    const gchar *channel_id = ctx->channel_id;

    if (error || !result) {
        g_warning("fetch channel videos failed: %s", error ? error : "unknown");
        goto out;
    }

    if (!json_object_is_type(result, json_type_array))
        goto out;

    FtCatalog *cat = ft_catalog_new(channel_id);

    size_t n = json_object_array_length(result);
    for (size_t i = 0; i < n && i < 20; i++) {
        json_object *item = json_object_array_get_idx(result, i);
        if (!json_object_is_type(item, json_type_object)) continue;

        FtVideo *v = ft_video_new();
        json_object *vid = NULL, *title = NULL, *len = NULL, *author = NULL;

        json_object_object_get_ex(item, "videoId", &vid);
        json_object_object_get_ex(item, "title", &title);
        json_object_object_get_ex(item, "lengthSeconds", &len);
        json_object_object_get_ex(item, "author", &author);

        if (vid) v->id = g_strdup(json_object_get_string(vid));
        if (title) v->title = g_strdup(json_object_get_string(title));
        if (len) v->duration = g_strdup_printf("%ld", json_object_get_int64(len));
        if (author) v->channel_name = g_strdup(json_object_get_string(author));
        if (!v->channel_name) v->channel_name = g_strdup("YouTube Channel");
        v->channel_id = g_strdup(channel_id);

        gchar *thumb_url = g_strdup_printf("%s%s%s", YT_THUMBNAIL_BASE,
                                           v->id ? v->id : "", YT_THUMBNAIL_SUFFIX);
        v->thumbnail = thumb_url;

        cat->videos = g_list_append(cat->videos, v);
    }

    /* Merge into the cache rather than replacing the existing entry. */
    FtCatalog *existing = g_hash_table_lookup(app->data_cache, channel_id);
    if (!existing) {
        g_hash_table_insert(app->data_cache, g_strdup(channel_id), cat);
    } else {
        GList *fresh = NULL;
        for (GList *l = cat->videos; l; l = l->next) {
            FtVideo *v = l->data;
            gboolean found = FALSE;
            for (GList *e = existing->videos; e; e = e->next) {
                FtVideo *ev = e->data;
                if (g_strcmp0(ev->id, v->id) == 0) { found = TRUE; break; }
            }
            if (!found) fresh = g_list_prepend(fresh, v);
        }
        /* Transfer the fresh videos, then detach them from cat so
         * ft_catalog_free() cannot free them a second time. */
        for (GList *l = fresh; l; l = l->next)
            existing->videos = g_list_prepend(existing->videos, l->data);
        g_list_free(fresh);
        g_list_free(cat->videos);
        cat->videos = NULL;
        ft_catalog_free(cat);
    }

    ft_app_bump_revision(app);

    if (app->active_view == FT_VIEW_CHANNEL &&
        g_strcmp0(app->selected_channel_id, channel_id) == 0)
        ft_app_refresh(app);

out:
    g_free(ctx->channel_id);
    g_free(ctx);
}

void
ft_api_fetch_channel_videos(FtApp *app, const gchar *channel_id)
{
    g_return_if_fail(app && channel_id);
    gchar *path = g_strdup_printf("/api/v1/channels/%s/videos", channel_id);

    ChannelFetchCtx *ctx = g_new0(ChannelFetchCtx, 1);
    ctx->app = app;
    ctx->channel_id = g_strdup(channel_id);
    ft_api_race_instances(path, on_channel_videos, ctx, NULL);

    g_free(path);
}

/* Keyed by video id so a late response cannot be applied to another video. */
typedef struct {
    FtApp *app;
    gchar *video_id;
} VideoMetaCtx;

static void
on_video_meta(json_object *result, const gchar *error, gpointer user_data)
{
    VideoMetaCtx *ctx = user_data;
    FtApp *app = ctx->app;
    const gchar *video_id = ctx->video_id;

    if (error || !result) {
        g_warning("fetch video meta failed: %s", error ? error : "unknown");
        goto out;
    }

    if (g_strcmp0(app->isolated_video_id, video_id) != 0)
        goto out;

    if (app->isolated_video_data) {
        ft_video_free(app->isolated_video_data);
        app->isolated_video_data = NULL;
    }

    FtVideo *v = ft_video_new();
    v->id = g_strdup(video_id);

    json_object *title = NULL, *len = NULL, *desc = NULL;
    json_object_object_get_ex(result, "title", &title);
    json_object_object_get_ex(result, "lengthSeconds", &len);
    json_object_object_get_ex(result, "description", &desc);

    v->title = title ? g_strdup(json_object_get_string(title)) : g_strdup("Untitled Video");
    v->duration = len ? g_strdup_printf("%ld", json_object_get_int64(len)) : g_strdup("--:--");
    v->description = desc ? g_strdup(json_object_get_string(desc)) : g_strdup("No description available.");

    app->isolated_video_data = v;

    app->watch_rev++;
    if (app->active_view == FT_VIEW_ISOLATED)
        ft_app_refresh(app);

out:
    g_free(ctx->video_id);
    g_free(ctx);
}

void
ft_api_fetch_video_meta(FtApp *app, const gchar *video_id)
{
    g_return_if_fail(app && video_id);
    gchar *path = g_strdup_printf("/api/v1/videos/%s?fields=title,lengthSeconds,description", video_id);

    VideoMetaCtx *ctx = g_new0(VideoMetaCtx, 1);
    ctx->app = app;
    ctx->video_id = g_strdup(video_id);
    ft_api_race_instances(path, on_video_meta, ctx, NULL);

    g_free(path);
}

static void
on_embeddable(json_object *result, const gchar *error, gpointer user_data)
{
    (void)result; (void)error; (void)user_data;
    if (error) g_warning("oEmbed check failed: %s", error);
}

void
ft_api_check_embeddable(FtApp *app, const gchar *video_id)
{
    g_return_if_fail(app && video_id);
    gchar *url = g_strdup_printf("https://www.youtube.com/oembed?url=https://www.youtube.com/watch?v=%s&format=json", video_id);
    ft_api_get_json(url, on_embeddable, app, NULL);
    g_free(url);
}

typedef struct {
    gchar *video_id;
    FtApiCallback callback;
    gpointer user_data;
} FtYtDlpRequest;

static void
ft_ytdlp_request_free(FtYtDlpRequest *req)
{
    if (!req) return;
    g_clear_pointer(&req->video_id, g_free);
    g_free(req);
}

static gboolean
ft_ytdlp_invoke_callback(gpointer user_data)
{
    typedef struct {
        FtApiCallback cb;
        json_object *result;
        gchar *error;
        gpointer user_data;
    } CbData;
    CbData *cd = user_data;
    if (cd->cb) cd->cb(cd->result, cd->error, cd->user_data);
    if (cd->result) json_object_put(cd->result);
    g_clear_pointer(&cd->error, g_free);
    g_free(cd);
    return G_SOURCE_REMOVE;
}

static gboolean
is_program_file(const gchar *path)
{
#ifdef G_OS_WIN32
    return g_file_test(path, G_FILE_TEST_IS_REGULAR);
#else
    return g_file_test(path, G_FILE_TEST_IS_EXECUTABLE);
#endif
}

/* Honours $OPENLECTURE_YTDLP, then a copy bundled next to the program, then
 * ~/.local/bin (where users run yt-dlp -U), then PATH.  Distro packages are
 * often too old to resolve YouTube formats, so the user-local copy must win
 * over /usr/bin/yt-dlp. */
static gchar *
resolve_ytdlp_program(void)
{
    const gchar *env = g_getenv("OPENLECTURE_YTDLP");
    if (env && *env)
        return g_strdup(env);

    /* Portable Windows/macOS bundles ship yt-dlp beside the executable (or in
     * Contents/Resources/bin on macOS). */
    gchar *bindir = ft_executable_dir();
    if (bindir) {
        const gchar *names[] = {
            "yt-dlp", "yt-dlp.exe", "yt-dlp_macos", "youtube-dl",
        };
        for (guint i = 0; i < G_N_ELEMENTS(names); i++) {
            gchar *path = g_build_filename(bindir, names[i], NULL);
            if (is_program_file(path)) {
                g_free(bindir);
                return path;
            }
            g_free(path);
        }
#ifdef __APPLE__
        gchar *resources = g_build_filename(bindir, "..", "Resources", "bin",
                                            NULL);
        gchar *candidate = g_build_filename(resources, "yt-dlp", NULL);
        if (is_program_file(candidate)) {
            g_free(resources);
            g_free(bindir);
            return candidate;
        }
        g_free(candidate);
        g_free(resources);
#endif
        g_free(bindir);
    }

    gchar *local = g_build_filename(g_get_home_dir(), ".local", "bin", "yt-dlp", NULL);
    if (is_program_file(local))
        return local;
    g_free(local);

    const gchar *names[] = { "yt-dlp", "yt-dlp_linux", "youtube-dl" };
    for (guint i = 0; i < G_N_ELEMENTS(names); i++) {
        gchar *path = g_find_program_in_path(names[i]);
        if (path)
            return path;
    }
    return NULL;
}

/* Runs yt-dlp once.  A non-NULL extractor_args is passed to --extractor-args,
 * e.g. "youtube:player_client=android". */
static gboolean
ytdlp_spawn_sync(const gchar *program, const gchar *url,
                 const gchar *extractor_args,
                 gchar **stdout_str, gchar **stderr_str,
                 gint *wait_status, GError **spawn_err)
{
    /* Prefer hardware-decodable H.264, then VP9, and never let yt-dlp fall
     * back to AV1 (1080p60 AV1 cannot be software-decoded smoothly here).
     * Audio still prefers the creator's original track over auto-dubs. */
    const gchar *fmt =
        "bv*[vcodec^=avc1]+ba[format_note*=original]/"
        "bv*[vcodec^=avc1]+ba[language^=bn]/"
        "bv*[vcodec^=avc1]+ba/"
        "bv*[vcodec^=vp9]+ba[format_note*=original]/"
        "bv*[vcodec^=vp9]+ba[language^=bn]/"
        "bv*[vcodec^=vp9]+ba/"
        "bv*[vcodec!*=av01]+ba[format_note*=original]/"
        "bv*[vcodec!*=av01]+ba/"
        "b[ext=mp4]/b";

    GPtrArray *argv = g_ptr_array_new();
    g_ptr_array_add(argv, (gpointer)program);
    g_ptr_array_add(argv, (gpointer)"-j");
    g_ptr_array_add(argv, (gpointer)"--no-playlist");
    g_ptr_array_add(argv, (gpointer)"--no-warnings");
    g_ptr_array_add(argv, (gpointer)"--no-progress");
    /* Fail fast instead of waiting on yt-dlp's default retry ladder. */
    g_ptr_array_add(argv, (gpointer)"--socket-timeout");
    g_ptr_array_add(argv, (gpointer)"10");
    g_ptr_array_add(argv, (gpointer)"--retries");
    g_ptr_array_add(argv, (gpointer)"1");
    g_ptr_array_add(argv, (gpointer)"--extractor-retries");
    g_ptr_array_add(argv, (gpointer)"1");
    g_ptr_array_add(argv, (gpointer)"--no-check-formats");
    if (extractor_args) {
        g_ptr_array_add(argv, (gpointer)"--extractor-args");
        g_ptr_array_add(argv, (gpointer)extractor_args);
    }
    g_ptr_array_add(argv, (gpointer)"-f");
    g_ptr_array_add(argv, (gpointer)fmt);
    g_ptr_array_add(argv, (gpointer)url);
    g_ptr_array_add(argv, NULL);

    gboolean ok = g_spawn_sync(NULL, (gchar **)argv->pdata, NULL,
                               G_SPAWN_SEARCH_PATH, NULL, NULL,
                               stdout_str, stderr_str, wait_status, spawn_err);
    g_ptr_array_free(argv, TRUE);
    return ok;
}

/* Spawns yt-dlp synchronously; we are already on a GTask worker thread.
 * g_spawn_sync() reaps the child, unlike G_SPAWN_DO_NOT_REAP_CHILD. */
static void
ft_ytdlp_worker(GTask *task, gpointer source_object, gpointer task_data,
                GCancellable *cancellable)
{
    (void)task; (void)source_object; (void)cancellable;
    FtYtDlpRequest *req = task_data;

    json_object *result = NULL;
    gchar *error = NULL;
    gchar *url = g_strdup_printf("https://www.youtube.com/watch?v=%s", req->video_id);
    gchar *program = resolve_ytdlp_program();

    /* Declared before the early jump so done: never frees indeterminate
     * stack pointers when yt-dlp is missing. */
    gchar *stdout_str = NULL;
    gchar *stderr_str = NULL;
    gint wait_status = 0;
    GError *spawn_err = NULL;

    if (!program) {
        error = g_strdup("yt-dlp not found (install it or set OPENLECTURE_YTDLP)");
        goto done;
    }

    /* mediaconnect is consistently faster and is less likely to trigger the
     * web bot check.  The default, TV, and Android clients remain fallbacks. */
    static const gchar *const extractor_args[] = {
        "youtube:player_client=mediaconnect",
        NULL,
        "youtube:player_client=tv_embedded",
        "youtube:player_client=android,web",
        "youtube:player_client=android",
    };

    for (guint attempt = 0; attempt < G_N_ELEMENTS(extractor_args) && !result; attempt++) {
        g_clear_pointer(&stdout_str, g_free);
        g_clear_pointer(&stderr_str, g_free);
        g_clear_pointer(&error, g_free);
        g_clear_error(&spawn_err);
        wait_status = 0;

        gboolean ok = ytdlp_spawn_sync(program, url, extractor_args[attempt],
                                       &stdout_str, &stderr_str,
                                       &wait_status, &spawn_err);
        if (!ok) {
            error = g_strdup_printf("failed to run yt-dlp: %s",
                                    spawn_err ? spawn_err->message : "unknown error");
            break;
        }

        if (!g_spawn_check_wait_status(wait_status, NULL) ||
            !stdout_str || !*stdout_str) {
            gchar *tail = g_strdup(stderr_str ? stderr_str : "");
            g_strstrip(tail);
            if (strlen(tail) > 300)
                tail[300] = '\0';
            error = g_strdup_printf("yt-dlp failed: %s", *tail ? tail : "no output");
            g_free(tail);
            continue;
        }

        json_tokener *tok = json_tokener_new();
        result = json_tokener_parse_ex(tok, stdout_str, (int)strlen(stdout_str));
        json_tokener_free(tok);

        if (!result)
            error = g_strdup("yt-dlp: failed to parse JSON output");
    }

done:
    g_free(program);
    g_free(url);
    g_free(stdout_str);
    g_free(stderr_str);

    typedef struct {
        FtApiCallback cb;
        json_object *result;
        gchar *error;
        gpointer user_data;
    } CbData;
    CbData *cd = g_new0(CbData, 1);
    cd->cb = req->callback;
    cd->result = result;
    cd->error = error;
    cd->user_data = req->user_data;

    g_idle_add((GSourceFunc)ft_ytdlp_invoke_callback, cd);
}

void
ft_api_extract_stream_url_ytdlp_only(FtApp *app, const gchar *video_id,
                                     FtApiCallback callback, gpointer user_data)
{
    g_return_if_fail(app && video_id && callback);

    FtYtDlpRequest *req = g_new0(FtYtDlpRequest, 1);
    req->video_id = g_strdup(video_id);
    req->callback = callback;
    req->user_data = user_data;

    GTask *task = g_task_new(NULL, NULL, NULL, NULL);
    g_task_set_task_data(task, req, (GDestroyNotify)ft_ytdlp_request_free);
    g_task_run_in_thread(task, ft_ytdlp_worker);
    g_object_unref(task);
}

/*
 * Successful resolver responses are cached for four hours; one entry holds the
 * entire quality ladder, so switching quality or revisiting a video costs
 * nothing.  Concurrent requests for the same id wait on one in-flight yt-dlp
 * process instead of spawning another.
 */

#define FT_STREAM_CACHE_TTL_US (4 * G_TIME_SPAN_HOUR)

typedef struct {
    json_object *result;
    gint64 stored_us;
} StreamCacheEntry;

typedef struct {
    FtApiCallback callback;
    gpointer user_data;
} StreamWaiter;

typedef struct {
    gchar *video_id;
    GPtrArray *waiters;
} StreamPending;

typedef struct {
    GPtrArray *waiters;
    json_object *result;
    gchar *error;
} StreamDelivery;

static GHashTable *g_stream_cache = NULL;
static GHashTable *g_stream_pending = NULL;
static GMutex g_stream_mutex;

static void
stream_cache_entry_free(gpointer data)
{
    StreamCacheEntry *entry = data;
    if (!entry)
        return;
    if (entry->result)
        json_object_put(entry->result);
    g_free(entry);
}

static void
stream_waiter_free(gpointer data)
{
    g_free(data);
}

static void
stream_pending_free(gpointer data)
{
    StreamPending *pending = data;
    if (!pending)
        return;
    g_clear_pointer(&pending->video_id, g_free);
    if (pending->waiters)
        g_ptr_array_unref(pending->waiters);
    g_free(pending);
}

/* Caller holds g_stream_mutex. */
static void
ensure_stream_tables_locked(void)
{
    if (!g_stream_cache) {
        g_stream_cache = g_hash_table_new_full(
            g_str_hash, g_str_equal, g_free, stream_cache_entry_free);
    }
    if (!g_stream_pending) {
        g_stream_pending = g_hash_table_new_full(
            g_str_hash, g_str_equal, g_free, stream_pending_free);
    }
}

/* Caller holds g_stream_mutex.  Expired entries are evicted on lookup. */
static json_object *
stream_cache_lookup_locked(const gchar *video_id)
{
    if (!video_id || !g_stream_cache)
        return NULL;

    StreamCacheEntry *entry = g_hash_table_lookup(g_stream_cache, video_id);
    if (!entry)
        return NULL;

    if (g_get_monotonic_time() - entry->stored_us > FT_STREAM_CACHE_TTL_US) {
        g_hash_table_remove(g_stream_cache, video_id);
        return NULL;
    }
    return entry->result;
}

/* A video id is part of a cache path, so accept only the YouTube alphabet. */
static gboolean
stream_id_is_safe(const gchar *video_id)
{
    if (!video_id || strlen(video_id) != 11)
        return FALSE;
    for (const gchar *p = video_id; *p; p++) {
        if (!g_ascii_isalnum(*p) && *p != '-' && *p != '_')
            return FALSE;
    }
    return TRUE;
}

static gchar *
stream_disk_cache_path(const gchar *video_id)
{
    if (!stream_id_is_safe(video_id))
        return NULL;
    gchar *name = g_strconcat(video_id, ".json", NULL);
    gchar *path = g_build_filename(g_get_user_cache_dir(), "openlecture",
                                   "streams", name, NULL);
    g_free(name);
    return path;
}

/* Keeps the resolved ladder across launches; the signed URLs are valid for
 * roughly six hours, so the four-hour memory TTL is also used here. */
static json_object *
stream_disk_cache_load(const gchar *video_id)
{
    gchar *path = stream_disk_cache_path(video_id);
    if (!path)
        return NULL;

    GStatBuf st;
    if (g_stat(path, &st) != 0) {
        g_free(path);
        return NULL;
    }

    gint64 age = g_get_real_time() -
                 (gint64)st.st_mtime * G_USEC_PER_SEC;
    if (age < 0 || age > FT_STREAM_CACHE_TTL_US) {
        g_unlink(path);
        g_free(path);
        return NULL;
    }

    gchar *text = NULL;
    gsize len = 0;
    if (!g_file_get_contents(path, &text, &len, NULL)) {
        g_free(path);
        return NULL;
    }

    json_tokener *tok = json_tokener_new();
    json_object *result = json_tokener_parse_ex(tok, text, (int)len);
    json_tokener_free(tok);
    g_free(text);

    if (!result || !json_object_is_type(result, json_type_object)) {
        if (result)
            json_object_put(result);
        g_unlink(path);
        g_free(path);
        return NULL;
    }
    g_free(path);
    return result;
}

static void
stream_disk_cache_store(const gchar *video_id, json_object *result)
{
    if (!result)
        return;
    gchar *path = stream_disk_cache_path(video_id);
    if (!path)
        return;

    gchar *dir = g_path_get_dirname(path);
    if (g_mkdir_with_parents(dir, 0700) == 0) {
        const gchar *text = json_object_to_json_string_ext(
            result, JSON_C_TO_STRING_PLAIN);
        if (text)
            g_file_set_contents(path, text, -1, NULL);
    }
    g_free(dir);
    g_free(path);
}

static StreamDelivery *
stream_delivery_new(json_object *owned_result, const gchar *error)
{
    StreamDelivery *delivery = g_new0(StreamDelivery, 1);
    delivery->waiters = g_ptr_array_new_with_free_func(stream_waiter_free);
    delivery->result = owned_result;
    delivery->error = g_strdup(error);
    return delivery;
}

static void
stream_delivery_add(StreamDelivery *delivery, FtApiCallback callback,
                    gpointer user_data)
{
    StreamWaiter *waiter = g_new0(StreamWaiter, 1);
    waiter->callback = callback;
    waiter->user_data = user_data;
    g_ptr_array_add(delivery->waiters, waiter);
}

static gboolean
stream_delivery_idle(gpointer user_data)
{
    StreamDelivery *delivery = user_data;

    for (guint i = 0; i < delivery->waiters->len; i++) {
        StreamWaiter *waiter = g_ptr_array_index(delivery->waiters, i);
        if (waiter->callback)
            waiter->callback(delivery->result, delivery->error, waiter->user_data);
    }

    if (delivery->result)
        json_object_put(delivery->result);
    g_clear_pointer(&delivery->error, g_free);
    g_ptr_array_unref(delivery->waiters);
    g_free(delivery);
    return G_SOURCE_REMOVE;
}

/* Store the response and wake every waiter, including those that joined while
 * the extraction was still running. */
static void
stream_resolve_finish(const gchar *video_id, json_object *result,
                      const gchar *error)
{
    GPtrArray *waiters = NULL;

    if (result)
        stream_disk_cache_store(video_id, result);

    g_mutex_lock(&g_stream_mutex);
    ensure_stream_tables_locked();

    if (result) {
        StreamCacheEntry *entry = g_new0(StreamCacheEntry, 1);
        entry->result = json_object_get(result);
        entry->stored_us = g_get_monotonic_time();
        g_hash_table_replace(g_stream_cache, g_strdup(video_id), entry);
    }

    StreamPending *pending = g_hash_table_lookup(g_stream_pending, video_id);
    if (pending) {
        /* Keep the array alive across g_hash_table_remove(). */
        waiters = g_ptr_array_ref(pending->waiters);
        g_hash_table_remove(g_stream_pending, video_id);
    }
    g_mutex_unlock(&g_stream_mutex);

    if (!waiters)
        return;

    for (guint i = 0; i < waiters->len; i++) {
        StreamWaiter *waiter = g_ptr_array_index(waiters, i);
        if (waiter->callback)
            waiter->callback(result, error, waiter->user_data);
    }
    g_ptr_array_unref(waiters);
}

/* Final callback for the resolver chain; user_data is the duplicated video id
 * allocated in ft_api_extract_stream_url(). */
static void
on_stream_resolve_finished(json_object *result, const gchar *error,
                           gpointer user_data)
{
    gchar *video_id = user_data;
    stream_resolve_finish(video_id, result, error);
    g_free(video_id);
}

/* Caller holds g_stream_mutex.  The callback runs from an idle so cache hits
 * have the same asynchronous contract as network results. */
static void
stream_deliver_locked(json_object *result, FtApiCallback callback,
                      gpointer user_data)
{
    StreamDelivery *delivery = stream_delivery_new(json_object_get(result), NULL);
    stream_delivery_add(delivery, callback, user_data);
    g_idle_add(stream_delivery_idle, delivery);
}

gboolean
ft_api_stream_cache_has(const gchar *video_id)
{
    if (!video_id)
        return FALSE;

    g_mutex_lock(&g_stream_mutex);
    ensure_stream_tables_locked();
    json_object *result = stream_cache_lookup_locked(video_id);
    g_mutex_unlock(&g_stream_mutex);
    return result != NULL;
}

guint
ft_api_stream_cache_size(void)
{
    g_mutex_lock(&g_stream_mutex);
    ensure_stream_tables_locked();
    GHashTableIter iter;
    gpointer key, value;
    gint64 now = g_get_monotonic_time();
    GList *expired = NULL;
    g_hash_table_iter_init(&iter, g_stream_cache);
    while (g_hash_table_iter_next(&iter, &key, &value)) {
        StreamCacheEntry *entry = value;
        if (now - entry->stored_us > FT_STREAM_CACHE_TTL_US)
            expired = g_list_prepend(expired, g_strdup(key));
    }
    for (GList *l = expired; l; l = l->next)
        g_hash_table_remove(g_stream_cache, l->data);
    g_list_free_full(expired, g_free);

    guint size = g_hash_table_size(g_stream_cache);
    g_mutex_unlock(&g_stream_mutex);
    return size;
}

void
ft_api_stream_cache_clear(void)
{
    g_mutex_lock(&g_stream_mutex);
    if (g_stream_cache)
        g_hash_table_remove_all(g_stream_cache);
    g_mutex_unlock(&g_stream_mutex);
}

void
ft_api_stream_cache_remove(const gchar *video_id)
{
    if (!video_id)
        return;

    g_mutex_lock(&g_stream_mutex);
    if (g_stream_cache)
        g_hash_table_remove(g_stream_cache, video_id);
    g_mutex_unlock(&g_stream_mutex);

    gchar *path = stream_disk_cache_path(video_id);
    if (path) {
        g_unlink(path);
        g_free(path);
    }
}

typedef struct {
    FtApp *app;
    gchar *video_id;
    gchar *ytdlp_error;
    FtApiCallback final_cb;
    gpointer final_user_data;
} FallbackCtx;

static void
fallback_ctx_free(FallbackCtx *c)
{
    if (!c) return;
    g_free(c->video_id);
    g_free(c->ytdlp_error);
    g_free(c);
}

static gchar *
stream_error_message(const gchar *ytdlp_error, const gchar *invidious_error)
{
    const gchar *advice =
        "Update yt-dlp with 'yt-dlp -U' and check your network.";
    if (ytdlp_error && strstr(ytdlp_error, "not found"))
        advice = "Install yt-dlp and set OPENLECTURE_YTDLP if it is not on PATH.";

    return g_strdup_printf("Could not resolve this video. yt-dlp: %s. "
                           "Invidious: %s. %s",
                           ytdlp_error ? ytdlp_error : "unknown error",
                           invidious_error ? invidious_error : "unknown error",
                           advice);
}

static void
on_inv_result_or_fallback(json_object *result, const gchar *error, gpointer ud)
{
    FallbackCtx *c = ud;
    if (result && !error) {
        if (c->final_cb) c->final_cb(result, NULL, c->final_user_data);
    } else if (c->final_cb) {
        gchar *message = stream_error_message(c->ytdlp_error, error);
        g_warning("stream resolution failed: %s", message);
        c->final_cb(NULL, message, c->final_user_data);
        g_free(message);
    }
    fallback_ctx_free(c);
}

static void
on_ytdlp_result_or_fallback(json_object *result, const gchar *error, gpointer ud)
{
    FallbackCtx *c = ud;

    if (result && !error) {
        if (c->final_cb) c->final_cb(result, NULL, c->final_user_data);
        fallback_ctx_free(c);
        return;
    }

    g_free(c->ytdlp_error);
    c->ytdlp_error = g_strdup(error ? error : "unknown error");
    g_warning("yt-dlp extraction failed (%s), trying Invidious", c->ytdlp_error);

    gchar *inv_path = g_strdup_printf("/api/v1/videos/%s", c->video_id);
    ft_api_race_instances(inv_path, on_inv_result_or_fallback, c, NULL);
    g_free(inv_path);
}

/*
 * yt-dlp is attempted first because it copes with YouTube's frequent player
 * changes; if it is missing or blocked we fall back to Invidious.  On success
 * the callback's result is borrowed and must not be unreffed.
 *
 * The result is a yt-dlp "formats" array or Invidious "formatStreams" /
 * "adaptiveFormats"; watch.c understands all three.
 */
void
ft_api_extract_stream_url(FtApp *app, const gchar *video_id,
                          FtApiCallback callback, gpointer user_data)
{
    g_return_if_fail(app && video_id && callback);

    g_mutex_lock(&g_stream_mutex);
    ensure_stream_tables_locked();

    json_object *cached = stream_cache_lookup_locked(video_id);
    if (cached) {
        stream_deliver_locked(cached, callback, user_data);
        g_mutex_unlock(&g_stream_mutex);
        return;
    }

    StreamPending *pending = g_hash_table_lookup(g_stream_pending, video_id);
    if (pending) {
        StreamWaiter *waiter = g_new0(StreamWaiter, 1);
        waiter->callback = callback;
        waiter->user_data = user_data;
        g_ptr_array_add(pending->waiters, waiter);
        g_mutex_unlock(&g_stream_mutex);
        return;
    }
    g_mutex_unlock(&g_stream_mutex);

    json_object *disk = stream_disk_cache_load(video_id);
    if (disk) {
        g_mutex_lock(&g_stream_mutex);
        ensure_stream_tables_locked();

        cached = stream_cache_lookup_locked(video_id);
        if (cached) {
            json_object_put(disk);
            stream_deliver_locked(cached, callback, user_data);
            g_mutex_unlock(&g_stream_mutex);
            return;
        }

        pending = g_hash_table_lookup(g_stream_pending, video_id);
        if (pending) {
            json_object_put(disk);
            StreamWaiter *waiter = g_new0(StreamWaiter, 1);
            waiter->callback = callback;
            waiter->user_data = user_data;
            g_ptr_array_add(pending->waiters, waiter);
            g_mutex_unlock(&g_stream_mutex);
            return;
        }

        StreamCacheEntry *entry = g_new0(StreamCacheEntry, 1);
        entry->result = disk;
        entry->stored_us = g_get_monotonic_time();
        g_hash_table_replace(g_stream_cache, g_strdup(video_id), entry);

        stream_deliver_locked(disk, callback, user_data);
        g_mutex_unlock(&g_stream_mutex);
        return;
    }

    g_mutex_lock(&g_stream_mutex);
    ensure_stream_tables_locked();

    cached = stream_cache_lookup_locked(video_id);
    if (cached) {
        stream_deliver_locked(cached, callback, user_data);
        g_mutex_unlock(&g_stream_mutex);
        return;
    }

    pending = g_hash_table_lookup(g_stream_pending, video_id);
    if (pending) {
        StreamWaiter *waiter = g_new0(StreamWaiter, 1);
        waiter->callback = callback;
        waiter->user_data = user_data;
        g_ptr_array_add(pending->waiters, waiter);
        g_mutex_unlock(&g_stream_mutex);
        return;
    }

    pending = g_new0(StreamPending, 1);
    pending->video_id = g_strdup(video_id);
    pending->waiters = g_ptr_array_new_with_free_func(stream_waiter_free);
    StreamWaiter *waiter = g_new0(StreamWaiter, 1);
    waiter->callback = callback;
    waiter->user_data = user_data;
    g_ptr_array_add(pending->waiters, waiter);
    g_hash_table_insert(g_stream_pending, g_strdup(video_id), pending);
    g_mutex_unlock(&g_stream_mutex);

    FallbackCtx *ctx = g_new0(FallbackCtx, 1);
    ctx->app = app;
    ctx->video_id = g_strdup(video_id);
    ctx->final_cb = on_stream_resolve_finished;
    ctx->final_user_data = g_strdup(video_id);

    ft_api_extract_stream_url_ytdlp_only(app, video_id,
                                         on_ytdlp_result_or_fallback, ctx);
}

enum { PICK_MUXED, PICK_VIDEO, PICK_ANY };

static gboolean
format_has(json_object *fmt, gboolean *has_video, gboolean *has_audio)
{
    json_object *vc = NULL, *ac = NULL, *type = NULL, *video_only = NULL;
    gboolean v = TRUE, a = TRUE;

    if (json_object_object_get_ex(fmt, "vcodec", &vc) ||
        json_object_object_get_ex(fmt, "acodec", &ac)) {
        const gchar *vs = vc ? json_object_get_string(vc) : "";
        const gchar *as = ac ? json_object_get_string(ac) : "";
        v = !(vs && g_strcmp0(vs, "none") == 0);
        a = !(as && g_strcmp0(as, "none") == 0);
    } else if (json_object_object_get_ex(fmt, "type", &type)) {
        const gchar *t = json_object_get_string(type);
        v = t && g_str_has_prefix(t, "video/");
        a = t && (strstr(t, "audio/") || strstr(t, "mp4a") ||
                  strstr(t, "opus") || strstr(t, "vorbis"));
        if (json_object_object_get_ex(fmt, "videoOnly", &video_only) &&
            json_object_get_boolean(video_only))
            a = FALSE;
    }

    if (has_video) *has_video = v;
    if (has_audio) *has_audio = a;
    return v || a;
}

static const gchar *
pick_from_array(json_object *arr, int mode)
{
    if (!arr || !json_object_is_type(arr, json_type_array))
        return NULL;

    size_t n = json_object_array_length(arr);
    for (int pass = 0; pass < 2; pass++) {
        for (size_t i = 0; i < n; i++) {
            json_object *fmt = json_object_array_get_idx(arr, i);
            if (!json_object_is_type(fmt, json_type_object))
                continue;

            json_object *url = NULL;
            if (!json_object_object_get_ex(fmt, "url", &url))
                continue;
            const gchar *u = json_object_get_string(url);
            if (!u || !*u)
                continue;

            gboolean hv = FALSE, ha = FALSE;
            format_has(fmt, &hv, &ha);

            if (mode == PICK_MUXED && !(hv && ha))
                continue;
            if (mode == PICK_VIDEO && !hv)
                continue;

            /* Pass 0 prefers https URLs (chrome-extension:// pairs are not
             * directly playable by FFmpeg). */
            if (pass == 0 && !g_str_has_prefix(u, "http"))
                continue;
            return u;
        }
    }
    return NULL;
}

const gchar *
ft_api_find_stream_url(json_object *result)
{
    if (!result || !json_object_is_type(result, json_type_object))
        return NULL;

    json_object *arr = NULL;
    const gchar *u = NULL;

    if (json_object_object_get_ex(result, "formatStreams", &arr) &&
        (u = pick_from_array(arr, PICK_MUXED)))
        return u;

    if (json_object_object_get_ex(result, "formats", &arr) &&
        (u = pick_from_array(arr, PICK_MUXED)))
        return u;

    if (json_object_object_get_ex(result, "adaptiveFormats", &arr) &&
        (u = pick_from_array(arr, PICK_VIDEO)))
        return u;

    if (json_object_object_get_ex(result, "formats", &arr) &&
        (u = pick_from_array(arr, PICK_ANY)))
        return u;

    json_object *url = NULL;
    if (json_object_object_get_ex(result, "url", &url))
        return json_object_get_string(url);

    return NULL;
}

static const gint quality_heights[FT_STREAM_QUALITY_COUNT] = {
    1080, 720, 480, 360
};

static const gchar *
json_string_member(json_object *obj, const gchar *key)
{
    json_object *v = NULL;
    if (!json_object_object_get_ex(obj, key, &v))
        return NULL;
    return json_object_get_string(v);
}

static gint
json_int_member(json_object *obj, const gchar *key, gint fallback)
{
    json_object *v = NULL;
    if (!json_object_object_get_ex(obj, key, &v))
        return fallback;
    return json_object_get_int(v);
}

static gint
quality_slot_for_height(gint height)
{
    for (guint i = 0; i < G_N_ELEMENTS(quality_heights); i++)
        if (height >= quality_heights[i] - 8 &&
            height <= quality_heights[i] + 8)
            return (gint)i;
    return -1;
}

static gint
format_height(json_object *fmt)
{
    gint h = json_int_member(fmt, "height", 0);
    if (h > 0)
        return h;

    /* Some Invidious instances only expose human-readable fields. */
    const gchar *res = json_string_member(fmt, "resolution");
    if (res) {
        const gchar *x = strchr(res, 'x');
        if (x && x[1])
            return (gint)g_ascii_strtoll(x + 1, NULL, 10);
    }
    const gchar *ql = json_string_member(fmt, "qualityLabel");
    if (ql && g_ascii_isdigit(*ql))
        return (gint)g_ascii_strtoll(ql, NULL, 10);
    return 0;
}

typedef struct {
    gchar *url;
    gint score;
} UrlCandidate;

static void
candidate_offer(UrlCandidate *c, const gchar *url, gint score)
{
    if (!url || !g_str_has_prefix(url, "http"))
        return;
    if (c->url && c->score >= score)
        return;
    g_free(c->url);
    c->url = g_strdup(url);
    c->score = score;
}

/* YouTube generates AI-dubbed tracks that otherwise tie with or beat the
 * original when only codec and bitrate are compared.  Prefer an explicit
 * "original"/"default" note and Bangla, and sink dubbed tracks. */
static gint
audio_track_bonus(json_object *fmt)
{
    const gchar *lang = json_string_member(fmt, "language");
    const gchar *note = json_string_member(fmt, "format_note");
    gint bonus = 0;

    if (lang && *lang) {
        gchar *lower = g_ascii_strdown(lang, -1);
        if (g_str_has_prefix(lower, "bn"))
            bonus += 20000;
        g_free(lower);
    }

    if (note && *note) {
        gchar *lower = g_ascii_strdown(note, -1);
        if (strstr(lower, "dubbed") || strstr(lower, "auto-dub"))
            bonus -= 200000;
        if (strstr(lower, "original"))
            bonus += 100000;
        if (strstr(lower, "default"))
            bonus += 50000;
        g_free(lower);
    }

    return bonus;
}

/* Feeds one yt-dlp "formats" or Invidious "adaptiveFormats" / "formatStreams"
 * array into the ladder accumulators. */
static void
parse_format_array(UrlCandidate adaptive[FT_STREAM_QUALITY_COUNT],
                   UrlCandidate muxed[FT_STREAM_QUALITY_COUNT],
                   UrlCandidate *audio,
                   json_object *arr, gboolean invidious)
{
    if (!arr || !json_object_is_type(arr, json_type_array))
        return;

    size_t n = json_object_array_length(arr);
    for (size_t i = 0; i < n; i++) {
        json_object *fmt = json_object_array_get_idx(arr, i);
        if (!json_object_is_type(fmt, json_type_object))
            continue;

        const gchar *url = json_string_member(fmt, "url");
        if (!url || !g_str_has_prefix(url, "http"))
            continue;

        gboolean has_video = FALSE, has_audio = FALSE;
        gint vscore = 0, ascore = 0;

        if (invidious) {
            const gchar *type = json_string_member(fmt, "type");
            if (!type)
                continue;

            has_video = strstr(type, "video/") != NULL;
            has_audio = strstr(type, "audio/") != NULL ||
                        strstr(type, "mp4a") != NULL ||
                        strstr(type, "opus") != NULL ||
                        strstr(type, "vorbis") != NULL;

            json_object *video_only = NULL;
            if (json_object_object_get_ex(fmt, "videoOnly", &video_only) &&
                json_object_get_boolean(video_only))
                has_audio = FALSE;

            if (has_video) {
                vscore = 100;
                if (strstr(type, "avc1") || strstr(type, "h264"))
                    vscore += 500;
                else if (strstr(type, "vp9") || strstr(type, "vp09"))
                    vscore += 200;
                if (strstr(type, "av01"))
                    vscore -= 100000;
                if (strstr(type, "mp4"))
                    vscore += 50;
                if (strstr(type, "m3u8"))
                    vscore -= 200;
            }
            if (has_audio) {
                ascore = 100;
                if (strstr(type, "mp4a"))
                    ascore += 500;
                if (strstr(type, "mp4"))
                    ascore += 50;
            }
        } else {
            const gchar *vcodec = json_string_member(fmt, "vcodec");
            const gchar *acodec = json_string_member(fmt, "acodec");
            const gchar *ext = json_string_member(fmt, "ext");
            const gchar *protocol = json_string_member(fmt, "protocol");

            has_video = vcodec && g_strcmp0(vcodec, "none") != 0;
            has_audio = acodec && g_strcmp0(acodec, "none") != 0;

            if (has_video) {
                vscore = 100;
                if (vcodec && (g_str_has_prefix(vcodec, "avc1") ||
                               g_str_has_prefix(vcodec, "h264") ||
                               g_str_has_prefix(vcodec, "avc3")))
                    vscore += 500;
                else if (vcodec && (g_str_has_prefix(vcodec, "vp9") ||
                                    g_str_has_prefix(vcodec, "vp09")))
                    vscore += 200;
                /* Last resort only: AV1 is too slow without hardware decode. */
                if (vcodec && g_str_has_prefix(vcodec, "av01"))
                    vscore -= 100000;
                if (ext && g_strcmp0(ext, "mp4") == 0)
                    vscore += 50;
                if (protocol && strstr(protocol, "m3u8"))
                    vscore -= 200;
                vscore += json_int_member(fmt, "fps", 0);
            }
            if (has_audio) {
                ascore = 100;
                if (acodec && g_str_has_prefix(acodec, "mp4a"))
                    ascore += 500;
                if (ext && g_strcmp0(ext, "m4a") == 0)
                    ascore += 50;
                ascore += json_int_member(fmt, "abr", 0) * 10;
                ascore += json_int_member(fmt, "tbr", 0);
            }
        }

        if (has_video && !has_audio) {
            gint slot = quality_slot_for_height(format_height(fmt));
            if (slot >= 0)
                candidate_offer(&adaptive[slot], url, vscore);
        } else if (!has_video && has_audio) {
            gint extra = json_int_member(fmt, "abr", 0) * 10 +
                         json_int_member(fmt, "bitrate", 0);
            candidate_offer(audio, url,
                            ascore + extra + audio_track_bonus(fmt));
        } else if (has_video && has_audio) {
            gint slot = quality_slot_for_height(format_height(fmt));
            if (slot >= 0) {
                vscore += json_int_member(fmt, "tbr", 0);
                candidate_offer(&muxed[slot], url, vscore);
            }
        }
    }
}

FtStreamQualitySet *
ft_api_parse_stream_qualities(json_object *result)
{
    if (!result || !json_object_is_type(result, json_type_object))
        return NULL;

    UrlCandidate adaptive[FT_STREAM_QUALITY_COUNT] = { { 0 } };
    UrlCandidate muxed[FT_STREAM_QUALITY_COUNT] = { { 0 } };
    UrlCandidate audio = { 0 };
    json_object *arr = NULL;

    if (json_object_object_get_ex(result, "formats", &arr))
        parse_format_array(adaptive, muxed, &audio, arr, FALSE);
    if (json_object_object_get_ex(result, "adaptiveFormats", &arr))
        parse_format_array(adaptive, muxed, &audio, arr, TRUE);
    if (json_object_object_get_ex(result, "formatStreams", &arr))
        parse_format_array(adaptive, muxed, &audio, arr, TRUE);

    FtStreamQualitySet *set = g_new0(FtStreamQualitySet, 1);
    set->audio_url = audio.url;      /* transfer */
    audio.url = NULL;
    gboolean any = FALSE;

    for (guint i = 0; i < FT_STREAM_QUALITY_COUNT; i++) {
        FtStreamQuality *q = &set->qualities[i];
        q->height = quality_heights[i];

        if (adaptive[i].url && set->audio_url) {
            /* Preferred: adaptive video + shared audio-only track. */
            q->video_url = adaptive[i].url;
            adaptive[i].url = NULL;
            q->audio_url = g_strdup(set->audio_url);
            q->muxed = FALSE;
        } else if (muxed[i].url) {
            /* No separate audio (e.g. android client): use the muxed file. */
            q->video_url = muxed[i].url;
            muxed[i].url = NULL;
            q->muxed = TRUE;
        } else if (adaptive[i].url) {
            /* Rare: video-only ladder but no audio format at all. */
            q->video_url = adaptive[i].url;
            adaptive[i].url = NULL;
            q->muxed = FALSE;
        }
        q->available = q->video_url != NULL;
        if (q->available)
            any = TRUE;
    }

    for (guint i = 0; i < FT_STREAM_QUALITY_COUNT; i++) {
        g_free(adaptive[i].url);
        g_free(muxed[i].url);
    }

    if (!any) {
        ft_stream_quality_set_free(set);
        return NULL;
    }
    return set;
}

void
ft_stream_quality_set_free(FtStreamQualitySet *set)
{
    if (!set)
        return;
    g_free(set->audio_url);
    for (guint i = 0; i < FT_STREAM_QUALITY_COUNT; i++) {
        g_free(set->qualities[i].video_url);
        g_free(set->qualities[i].audio_url);
    }
    g_free(set);
}

const FtStreamQuality *
ft_stream_quality_set_find(const FtStreamQualitySet *set, gint height)
{
    if (!set)
        return NULL;
    for (guint i = 0; i < FT_STREAM_QUALITY_COUNT; i++)
        if (set->qualities[i].available &&
            set->qualities[i].height == height)
            return &set->qualities[i];
    return NULL;
}

const FtStreamQuality *
ft_stream_quality_set_default(const FtStreamQualitySet *set)
{
    if (!set)
        return NULL;
    for (guint i = 0; i < FT_STREAM_QUALITY_COUNT; i++)
        if (set->qualities[i].available)
            return &set->qualities[i];
    return NULL;
}

void
ft_api_shutdown(void)
{
    g_mutex_lock(&g_stream_mutex);
    g_clear_pointer(&g_stream_cache, g_hash_table_destroy);
    g_clear_pointer(&g_stream_pending, g_hash_table_destroy);
    g_mutex_unlock(&g_stream_mutex);

    g_clear_pointer(&g_last_working_instance, g_free);
    g_mutex_clear(&g_instance_mutex);
    /* No curl_global_cleanup(): thumbnail workers may still be finishing, and
     * tearing libcurl down under them is undefined behaviour. */
}
