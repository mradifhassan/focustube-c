#ifndef OPENLECTURE_API_H
#define OPENLECTURE_API_H

#include <glib.h>
#include <curl/curl.h>
#include <json-c/json.h>

#include "app.h"
#include "catalog.h"
#include "stream_formats.h"

typedef struct FtApiRequest FtApiRequest;

/* Invoked on the main thread when a request completes.  result is borrowed and
 * only valid for the duration of the callback; do not json_object_put() it.
 * result is NULL on failure, with error_message set. */
typedef void (*FtApiCallback)(json_object *result, const gchar *error_message,
                              gpointer user_data);

/* Safe to call from any thread; callers may share this instead of calling
 * curl_global_init() themselves. */
void ft_api_ensure_curl_init(void);

const gchar *ft_api_get_next_instance(void);   /* prefers last-working instance */
void ft_api_remember_instance(const gchar *instance);

/* Runs on a GTask worker thread; the callback fires on the main thread. */
void ft_api_get_json(const gchar *url, FtApiCallback callback, gpointer user_data,
                     GCancellable *cancellable);

/* Races multiple Invidious instances in parallel; the first success wins and
 * later responses are ignored.  path is e.g. "/api/v1/channels/<id>/videos". */
void ft_api_race_instances(const gchar *path, FtApiCallback callback,
                           gpointer user_data, GCancellable *cancellable);

void ft_api_fetch_channel_videos(FtApp *app, const gchar *channel_id);
void ft_api_fetch_video_meta(FtApp *app, const gchar *video_id);
void ft_api_check_embeddable(FtApp *app, const gchar *video_id);

/* Hybrid resolver: yt-dlp first (most resistant to YouTube player changes),
 * then the public Invidious instances if yt-dlp is missing or blocked. */
void ft_api_extract_stream_url(FtApp *app, const gchar *video_id,
                               FtApiCallback callback, gpointer user_data);

/* yt-dlp only; bypasses Invidious. */
void ft_api_extract_stream_url_ytdlp_only(FtApp *app, const gchar *video_id,
                                          FtApiCallback callback, gpointer user_data);

/* Resolver responses are cached in memory for four hours, keyed by video id.
 * The cached JSON holds the whole quality ladder, so switching quality or
 * revisiting a video does not spawn yt-dlp again, and concurrent requests for
 * the same video share one in-flight process.  These helpers are for the smoke
 * harness; UI code uses ft_api_extract_stream_url(). */
gboolean ft_api_stream_cache_has(const gchar *video_id);
guint ft_api_stream_cache_size(void);
void ft_api_stream_cache_clear(void);

/* Drops one video's memory and disk cache entry.  Used when playback finds
 * that the signed URLs have expired before the normal four-hour TTL. */
void ft_api_stream_cache_remove(const gchar *video_id);

void ft_api_shutdown(void);

#endif /* OPENLECTURE_API_H */
