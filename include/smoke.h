#ifndef FOCUSTUBE_SMOKE_H
#define FOCUSTUBE_SMOKE_H

#include "app.h"

/* Scripted UI exerciser, started only when FOCUSTUBE_SMOKE is set.  It walks
 * every retained view, performs in-view updates and checks (via
 * ft_app_debug_render_body_count) that they do not rebuild the page:
 *
 *   FOCUSTUBE_SMOKE=1 GDK_BACKEND=broadway BROADWAY_DISPLAY=:0 ./focustube
 */
void ft_smoke_maybe_start(FtApp *app);

#endif /* FOCUSTUBE_SMOKE_H */
