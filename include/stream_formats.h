#ifndef OPENLECTURE_STREAM_FORMATS_H
#define OPENLECTURE_STREAM_FORMATS_H

#include <glib.h>
#include <json-c/json.h>

/* Parsing of the three format lists OpenLecture understands:
 *   - yt-dlp "formats" (vcodec/acodec/ext)
 *   - Invidious "formatStreams" / "adaptiveFormats" (type/videoOnly)
 *   - YouTube InnerTube "streamingData" (mimeType/qualityLabel)
 * The parser lives in its own translation unit so the desktop app and the
 * Android port can share it without pulling in the GTK application shell. */

#define FT_STREAM_QUALITY_COUNT 4

typedef struct {
    gint height;          /* 1080, 720, 480 or 360 */
    gboolean available;
    gboolean muxed;       /* video_url already contains audio */
    gchar *video_url;     /* owned */
    gchar *audio_url;     /* owned; NULL when muxed or no audio-only format */
} FtStreamQuality;

typedef struct {
    gchar *audio_url;     /* owned: shared audio-only URL, may be NULL */
    FtStreamQuality qualities[FT_STREAM_QUALITY_COUNT];
} FtStreamQualitySet;

/* Picks the best direct stream URL from a yt-dlp ("formats") or Invidious
 * ("formatStreams" / "adaptiveFormats") response.  Returns a borrowed pointer
 * into result, or NULL. */
const gchar *ft_api_find_stream_url(json_object *result);

/* Parse a yt-dlp, Invidious, or InnerTube response into the 1080/720/480/360
 * ladder.  Returns NULL when the response contains no playable formats. */
FtStreamQualitySet *ft_api_parse_stream_qualities(json_object *result);

void ft_stream_quality_set_free(FtStreamQualitySet *set);

/* NULL when height is unavailable. */
const FtStreamQuality *ft_stream_quality_set_find(const FtStreamQualitySet *set,
                                                  gint height);

/* Highest available quality, or NULL. */
const FtStreamQuality *ft_stream_quality_set_default(
    const FtStreamQualitySet *set);

#endif /* OPENLECTURE_STREAM_FORMATS_H */
