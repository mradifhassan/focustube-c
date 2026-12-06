#ifndef OPENLECTURE_PLATFORM_H
#define OPENLECTURE_PLATFORM_H

#include <glib.h>

/* Absolute path of the running executable, or NULL when it cannot be
 * determined.  The caller owns the returned string. */
gchar *ft_executable_path(void);

/* Absolute directory containing the running executable, or NULL. */
gchar *ft_executable_dir(void);

/* Prepares environment variables for a self-contained Windows or macOS
 * bundle (GTK data directories, gdk-pixbuf loaders, DLL search path).  This
 * is a no-op on Linux, where the normal system installation is used. */
void ft_platform_prepare_runtime(void);

#endif /* OPENLECTURE_PLATFORM_H */
