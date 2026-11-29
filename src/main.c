#include <gtk/gtk.h>

#include "app.h"
#include "smoke.h"

FtApp *g_app = NULL;

static gboolean
on_command_line(GApplication *app, GApplicationCommandLine *cmdline,
                gpointer user_data)
{
    (void)cmdline; (void)user_data;
    /* A second launch reaches the primary instance; on_activate is
     * idempotent and just raises the existing window. */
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

    ft_app_init(g_app);

    GtkWidget *window = gtk_application_window_new(app);
    g_app->window = GTK_APPLICATION_WINDOW(window);

    gtk_window_set_title(GTK_WINDOW(window), "FocusTube");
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
        ft_app_free(g_app);
        g_free(g_app);
        g_app = NULL;
    }
}

int
main(int argc, char **argv)
{
    g_autoptr(GtkApplication) app = NULL;

    app = gtk_application_new(FOCUSTUBE_APP_ID, G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "command-line", G_CALLBACK(on_command_line), NULL);
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);
    g_signal_connect(app, "shutdown", G_CALLBACK(on_shutdown), NULL);

    int status = g_application_run(G_APPLICATION(app), argc, argv);
    return status;
}
