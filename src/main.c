#include <gtk/gtk.h>

#include "app.h"
#include "platform.h"
#include "smoke.h"

FtApp *g_app = NULL;

static void
add_icon_search_paths(void)
{
    GtkIconTheme *theme =
        gtk_icon_theme_get_for_display(gdk_display_get_default());
    if (!theme)
        return;

    /* The icon set is compiled into the executable, so a copied or portable
     * binary still shows the Open Lecture icon in the launcher/taskbar. */
    gtk_icon_theme_add_resource_path(theme, "/org/openlecture/icons");

    g_autofree gchar *bindir = ft_executable_dir();
    if (!bindir)
        return;

    const gchar *relative[] = {
        "../data/icons",
        "../share/icons",
    };

    for (guint i = 0; i < G_N_ELEMENTS(relative); i++) {
        g_autofree gchar *path = g_build_filename(bindir, relative[i], NULL);
        if (g_file_test(path, G_FILE_TEST_IS_DIR))
            gtk_icon_theme_add_search_path(theme, path);
    }
}

static gboolean
on_command_line(GApplication *app, GApplicationCommandLine *cmdline,
                gpointer user_data)
{
    (void)cmdline; (void)user_data;
    g_application_activate(app);
    return TRUE;
}

static void
on_activate(GtkApplication *app, gpointer user_data)
{
    (void)user_data;

    if (g_app && g_app->window) {
        gtk_window_present(GTK_WINDOW(g_app->window));
        return;
    }

    g_app = g_new0(FtApp, 1);
    g_app->app = app;

    add_icon_search_paths();
    gtk_window_set_default_icon_name("openlecture");
    ft_app_init(g_app);

    GtkWidget *window = gtk_application_window_new(app);
    g_app->window = GTK_APPLICATION_WINDOW(window);
    g_object_add_weak_pointer(G_OBJECT(window), (gpointer *)&g_app->window);

    gtk_window_set_title(GTK_WINDOW(window), "Open Lecture");
    gtk_window_set_icon_name(GTK_WINDOW(window), "openlecture");
    gtk_window_set_default_size(GTK_WINDOW(window), WINDOW_DEFAULT_WIDTH,
                                WINDOW_DEFAULT_HEIGHT);
    gtk_window_set_resizable(GTK_WINDOW(window), TRUE);

    ft_app_render(g_app);

    gtk_window_present(GTK_WINDOW(window));

    ft_smoke_maybe_start(g_app);
}

static void
on_shutdown(GApplication *app, gpointer user_data)
{
    (void)app; (void)user_data;
    if (g_app) {
        if (g_app->window) {
            /* The weak pointer writes into this FtApp when the window is
             * finalized.  GtkApplication can keep the window alive past
             * shutdown, so detach it before freeing the struct that owns the
             * pointer. */
            g_object_remove_weak_pointer(G_OBJECT(g_app->window),
                                         (gpointer *)&g_app->window);
            gtk_window_destroy(GTK_WINDOW(g_app->window));
        }
        ft_app_free(g_app);
        g_free(g_app);
        g_app = NULL;
    }
}

int
main(int argc, char **argv)
{
    g_autoptr(GtkApplication) app = NULL;

    g_set_prgname("openlecture");
    g_set_application_name("Open Lecture");
    /* Must run before GTK starts so bundled Windows/macOS data directories
     * and gdk-pixbuf loaders are visible. */
    ft_platform_prepare_runtime();
    app = gtk_application_new(OPENLECTURE_APP_ID, G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "command-line", G_CALLBACK(on_command_line), NULL);
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);
    g_signal_connect(app, "shutdown", G_CALLBACK(on_shutdown), NULL);

    int status = g_application_run(G_APPLICATION(app), argc, argv);
    return status;
}
