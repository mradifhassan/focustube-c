#ifndef OPENLECTURE_SMOKE_H
#define OPENLECTURE_SMOKE_H

#include "app.h"

/* Scripted UI exerciser, started only when OPENLECTURE_SMOKE is set.  It walks
 * every retained view and checks, via ft_app_debug_render_body_count(), that
 * in-view updates never rebuild the page. */
void ft_smoke_maybe_start(FtApp *app);

#endif /* OPENLECTURE_SMOKE_H */
