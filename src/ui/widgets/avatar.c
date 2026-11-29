/*
 * Initials are derived from the channel name at display time (GLib walks whole
 * code points, so multi-byte names are safe) instead of trusting the catalog's
 * frequently stale "??" field.  The colour is hashed from the same name, so a
 * channel looks identical on cards, its page, and the watch page.
 */

#include <string.h>

#include "ui/widgets/avatar.h"

static const gchar *avatar_palette[] = {
    "ft-av-red", "ft-av-emerald", "ft-av-amber", "ft-av-indigo",
    "ft-av-default",
};

static void
avatar_css(void)
{
    static gboolean installed = FALSE;
    if (installed)
        return;
    installed = TRUE;

    GtkCssProvider *css = gtk_css_provider_new();
    gtk_css_provider_load_from_string(css,
        ".ft-av-red { background-color: #dc2626; }"
        ".ft-av-emerald { background-color: #059669; }"
        ".ft-av-amber { background-color: #d97706; }"
        ".ft-av-indigo { background-color: #4f46e5; }"
        ".ft-av-default { background-color: #0f766e; }");
    gtk_style_context_add_provider_for_display(
        gdk_display_get_default(), GTK_STYLE_PROVIDER(css),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    g_object_unref(css);
}

gchar *
ft_avatar_initials(const gchar *name)
{
    if (!name || !*name)
        return g_strdup("CH");

    gchar **words = g_strsplit_set(name, " _-", -1);
    gchar buf[16] = { 0 };
    gint len = 0;
    gint count = 0;

    for (guint i = 0; words[i] && count < 2; i++) {
        const gchar *p = words[i];
        while (*p) {
            gunichar ch = g_utf8_get_char(p);
            if (ch == 0)
                break;
            if (g_unichar_isalnum(ch)) {
                len += g_unichar_to_utf8(g_unichar_toupper(ch), buf + len);
                count++;
                break;
            }
            p = g_utf8_next_char(p);
        }
    }
    g_strfreev(words);

    if (count == 0)
        return g_strdup("CH");
    buf[len] = '\0';
    return g_strdup(buf);
}

guint
ft_avatar_color_index(const gchar *name)
{
    /* FNV-1a: stable across processes and GLib versions. */
    guint32 hash = 2166136261u;
    if (name) {
        for (const guchar *p = (const guchar *)name; *p; p++) {
            hash ^= *p;
            hash *= 16777619u;
        }
    }
    return hash % G_N_ELEMENTS(avatar_palette);
}

void
ft_avatar_apply(GtkWidget *label, const gchar *name,
                const gchar *initials_hint)
{
    if (!label || !GTK_IS_LABEL(label))
        return;

    avatar_css();

    gchar *computed = ft_avatar_initials(name);
    const gchar *text = computed;
    if ((!name || !*name) && initials_hint && *initials_hint &&
        g_strcmp0(initials_hint, "??") != 0)
        text = initials_hint;

    gtk_label_set_text(GTK_LABEL(label), text);
    g_free(computed);

    for (guint i = 0; i < G_N_ELEMENTS(avatar_palette); i++)
        gtk_widget_remove_css_class(label, avatar_palette[i]);
    gtk_widget_add_css_class(
        label, avatar_palette[ft_avatar_color_index(name)]);
}
