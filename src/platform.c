#include "platform.h"

#include <glib/gstdio.h>

#if defined(G_OS_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#elif defined(__APPLE__)
#include <mach-o/dyld.h>
#endif

gchar *
ft_executable_path(void)
{
#ifdef G_OS_WIN32
    wchar_t buffer[32768];
    DWORD len = GetModuleFileNameW(NULL, buffer, G_N_ELEMENTS(buffer));
    if (len == 0 || len >= G_N_ELEMENTS(buffer))
        return NULL;
    return g_utf16_to_utf8((const gunichar2 *)buffer, (glong)len,
                           NULL, NULL, NULL);
#elif defined(__APPLE__)
    uint32_t size = 0;
    _NSGetExecutablePath(NULL, &size);
    if (size == 0)
        return NULL;
    gchar *raw = g_malloc(size + 1);
    if (_NSGetExecutablePath(raw, &size) != 0) {
        g_free(raw);
        return NULL;
    }
    gchar *canonical = g_canonicalize_filename(raw, NULL);
    g_free(raw);
    return canonical;
#else
    gchar *path = g_file_read_link("/proc/self/exe", NULL);
    if (path)
        return path;

    /* Fallback for systems without /proc: resolve the program name through
     * PATH.  This is only used for the icon search path. */
    const gchar *name = g_get_prgname();
    return name && *name ? g_find_program_in_path(name) : NULL;
#endif
}

gchar *
ft_executable_dir(void)
{
    gchar *path = ft_executable_path();
    if (!path)
        return NULL;
    gchar *dir = g_path_get_dirname(path);
    g_free(path);
    return dir;
}

#if defined(G_OS_WIN32) || defined(__APPLE__)

static void
prepend_env_path(const gchar *name, const gchar *value, const gchar *sep)
{
    const gchar *old = g_getenv(name);
    if (old && *old) {
        gchar *combined = g_strdup_printf("%s%s%s", value, sep, old);
        g_setenv(name, combined, TRUE);
        g_free(combined);
    } else {
        g_setenv(name, value, TRUE);
    }
}

/* gdk-pixbuf refuses to load PNG/JPEG thumbnails without a loader cache.
 * Generate one for this installation on every start so a moved or updated
 * bundle never points at stale paths. */
static void
prepare_pixbuf_loaders(const gchar *root, const gchar *bindir)
{
    gchar *modules = g_build_filename(root, "lib", "gdk-pixbuf-2.0",
                                      "2.10.0", "loaders", NULL);
    if (!g_file_test(modules, G_FILE_TEST_IS_DIR)) {
        g_free(modules);
        return;
    }
    g_setenv("GDK_PIXBUF_MODULEDIR", modules, TRUE);

#ifdef G_OS_WIN32
    const gchar *query_name = "gdk-pixbuf-query-loaders.exe";
#else
    const gchar *query_name = "gdk-pixbuf-query-loaders";
#endif
    gchar *query = g_build_filename(bindir, query_name, NULL);
#ifdef G_OS_WIN32
    gboolean have_query = g_file_test(query, G_FILE_TEST_EXISTS);
#else
    gboolean have_query = g_file_test(query, G_FILE_TEST_IS_EXECUTABLE);
#endif
    if (!have_query) {
        g_free(query);
        g_free(modules);
        return;
    }

    gchar *cache_dir = g_build_filename(g_get_user_cache_dir(),
                                        "openlecture", NULL);
    g_mkdir_with_parents(cache_dir, 0700);
    gchar *cache = g_build_filename(cache_dir, "loaders.cache", NULL);

    gchar *argv[] = { query, NULL };
    gchar **envp = g_get_environ();
    envp = g_environ_setenv(envp, "GDK_PIXBUF_MODULEDIR", modules, TRUE);
    gchar *out = NULL;
    gchar *err = NULL;
    gint status = 0;
    GError *error = NULL;
    gboolean ok = g_spawn_sync(NULL, argv, envp, G_SPAWN_SEARCH_PATH,
                               NULL, NULL, &out, &err, &status, &error);
    (void)status;
    if (ok && out && *out &&
        g_file_set_contents(cache, out, -1, &error)) {
        g_setenv("GDK_PIXBUF_MODULE_FILE", cache, TRUE);
    } else {
        g_unsetenv("GDK_PIXBUF_MODULE_FILE");
        if (error)
            g_message("cannot prepare thumbnail loaders: %s", error->message);
    }

    g_clear_error(&error);
    g_free(out);
    g_free(err);
    g_strfreev(envp);
    g_free(cache);
    g_free(cache_dir);
    g_free(query);
    g_free(modules);
}

#endif /* G_OS_WIN32 || __APPLE__ */

void
ft_platform_prepare_runtime(void)
{
#if defined(G_OS_WIN32) || defined(__APPLE__)
    gchar *bindir = ft_executable_dir();
    if (!bindir)
        return;

#ifdef G_OS_WIN32
    gchar *root = g_path_get_dirname(bindir);
#else
    /* OpenLecture.app/Contents/MacOS -> Contents/Resources */
    gchar *contents = g_path_get_dirname(bindir);
    gchar *root = g_build_filename(contents, "Resources", NULL);
    g_free(contents);
#endif

    gchar *share = g_build_filename(root, "share", NULL);
    if (g_file_test(share, G_FILE_TEST_IS_DIR)) {
        g_setenv("GTK_DATA_PREFIX", root, TRUE);
        g_setenv("GTK_EXE_PREFIX", root, TRUE);
        prepend_env_path("XDG_DATA_DIRS", share,
#ifdef G_OS_WIN32
                         ";"
#else
                         ":"
#endif
        );
        gchar *schemas = g_build_filename(share, "glib-2.0", "schemas", NULL);
        g_setenv("GSETTINGS_SCHEMA_DIR", schemas, TRUE);
        g_free(schemas);
    }

    gchar *gio_modules = g_build_filename(root, "lib", "gio", "modules", NULL);
    if (g_file_test(gio_modules, G_FILE_TEST_IS_DIR))
        g_setenv("GIO_MODULE_DIR", gio_modules, TRUE);
    g_free(gio_modules);

    gchar *fonts = g_build_filename(root, "etc", "fonts", NULL);
    if (g_file_test(fonts, G_FILE_TEST_IS_DIR))
        g_setenv("FONTCONFIG_PATH", fonts, TRUE);
    g_free(fonts);

#ifdef G_OS_WIN32
    /* DLLs and the yt-dlp helper live next to openlecture.exe. */
    prepend_env_path("PATH", bindir, ";");
#endif
    prepare_pixbuf_loaders(root, bindir);

    g_free(share);
    g_free(root);
    g_free(bindir);
#endif /* G_OS_WIN32 || __APPLE__ */
}
