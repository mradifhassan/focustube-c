#ifndef OPENLECTURE_VIDEO_CARD_H
#define OPENLECTURE_VIDEO_CARD_H

#include <gtk/gtk.h>

#include "catalog.h"

/*
 * 16:9 thumbnail with a duration badge, a circular channel avatar, a two-line
 * title and a single-line channel name.  Implemented as a GtkBox so the card
 * grows with its content at any window width; a fixed-size Cairo card clipped
 * its labels when maximized.
 */

#define FT_TYPE_VIDEO_CARD ft_video_card_get_type()
G_DECLARE_FINAL_TYPE (FtVideoCard, ft_video_card, FT, VIDEO_CARD, GtkBox)

GtkWidget *ft_video_card_new(FtVideo *video);

/* Update the video data shown by the card. */
void ft_video_card_set_video(FtVideoCard *card, FtVideo *video);

/* Borrowed; the card retains ownership. */
FtVideo *ft_video_card_get_video(FtVideoCard *card);

/* Show a small remove button in the metadata row.  Clicking it emits
 * "video-remove-requested" with the video id.  Used by Continue Watching. */
void ft_video_card_set_removable(FtVideoCard *card, gboolean removable);

/* Build a synthetic FtVideo that renders a playlist in an FtVideoCard: the
 * playlist title and channel, its artwork (or the first video's thumbnail) and
 * an "N videos" badge in the duration slot.  Caller frees with ft_video_free. */
FtVideo *ft_video_card_item_from_playlist(const FtPlaylist *playlist);

/* Emitted with the video id when the card is clicked. */
#define FT_VIDEO_CARD_SIGNAL_ACTIVATED "video-activated"
/* Emitted with the video id when the remove button is clicked. */
#define FT_VIDEO_CARD_SIGNAL_REMOVE "video-remove-requested"

#endif /* OPENLECTURE_VIDEO_CARD_H */
