/* setup_linux.c: the first launch's window on Linux (GTK 3), on a desktop or a Steam Deck in its desktop mode; the work is
 * setup.c.
 *
 *   1 the images of the player's discs: the PC release's, the three of the PlayStation release and, for those who have it,
 *     a Japanese one; each is checked by MD5
 *   2 the data made of them, with progress
 *   3 ready: the files can be put away; the game can be added to the desktop's applications, where Steam's Add a Non-Steam
 *     Game finds it; Play
 *
 * After an update, or in a new folder, there is only 2, and the game starts by itself. The game's own window comes after
 * this one, in the same run of the program.
 *
 * GTK is the system's, and is loaded only here: the game runs without it. Where there is none the files are taken from the
 * game's own folder, and a text in it says so. FF7_SNAPSHOT=DIR shows no window, but writes each page to DIR as a PNG and
 * goes on by itself. */
#include <dlfcn.h>
#include <gtk/gtk.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "files.h"
#include "setup.h"

/* ---- GTK, by name ---- */
#define GTK_NAMES(F) \
    F(g_free) F(g_idle_add) F(g_markup_printf_escaped) F(g_object_unref) F(g_set_prgname) F(g_signal_connect_data) \
    F(g_slist_free) F(g_timeout_add) F(gdk_display_get_default) F(gdk_display_get_monitor) \
    F(gdk_display_get_primary_monitor) F(gdk_monitor_get_workarea) F(gdk_pixbuf_save) F(gtk_box_new) \
    F(gtk_box_pack_end) F(gtk_box_pack_start) F(gtk_button_new_with_label) F(gtk_button_new_with_mnemonic) \
    F(gtk_container_add) F(gtk_container_set_border_width) F(gtk_dialog_add_button) F(gtk_dialog_run) F(gtk_events_pending) \
    F(gtk_file_chooser_add_filter) F(gtk_file_chooser_get_filenames) F(gtk_file_chooser_native_new) \
    F(gtk_file_chooser_set_select_multiple) F(gtk_file_filter_add_pattern) F(gtk_file_filter_new) \
    F(gtk_file_filter_set_name) F(gtk_init_check) F(gtk_label_new) F(gtk_label_set_line_wrap) \
    F(gtk_label_set_line_wrap_mode) F(gtk_label_set_markup) F(gtk_label_set_max_width_chars) F(gtk_label_set_text) \
    F(gtk_label_set_xalign) F(gtk_main_iteration_do) F(gtk_message_dialog_format_secondary_text) \
    F(gtk_message_dialog_new) F(gtk_native_dialog_run) F(gtk_offscreen_window_get_pixbuf) F(gtk_offscreen_window_new) \
    F(gtk_progress_bar_new) F(gtk_progress_bar_set_fraction) F(gtk_scrolled_window_new) \
    F(gtk_scrolled_window_set_min_content_height) F(gtk_scrolled_window_set_policy) F(gtk_style_context_add_class) \
    F(gtk_widget_destroy) F(gtk_widget_get_preferred_height_for_width) F(gtk_widget_get_style_context) \
    F(gtk_widget_grab_default) F(gtk_widget_set_can_default) F(gtk_widget_set_margin_top) F(gtk_widget_set_sensitive) \
    F(gtk_widget_set_size_request) F(gtk_widget_show_all) F(gtk_window_new) F(gtk_window_present) \
    F(gtk_window_set_icon_from_file) F(gtk_window_set_position) F(gtk_window_set_title)
#define DECLARE(f) static __typeof__(f) *p_##f;
GTK_NAMES(DECLARE)

static bool gtk_there(void)
{
    void *h = dlopen("libgtk-3.so.0", RTLD_NOW | RTLD_GLOBAL);          /* (it brings GLib, GDK and GdkPixbuf) */

    if (!h)
        return false;
#define FIND(f) if (!(p_##f = (__typeof__(f) *)dlsym(h, #f))) { fprintf(stderr, "setup: GTK has no %s\n", #f); return false; }
    GTK_NAMES(FIND)
    return true;
}
#undef g_free
#define g_free p_g_free
#define g_idle_add p_g_idle_add
#define g_markup_printf_escaped p_g_markup_printf_escaped
#define g_object_unref p_g_object_unref
#define g_set_prgname p_g_set_prgname
#define g_signal_connect_data p_g_signal_connect_data
#define g_slist_free p_g_slist_free
#define g_timeout_add p_g_timeout_add
#define gdk_display_get_default p_gdk_display_get_default
#define gdk_display_get_monitor p_gdk_display_get_monitor
#define gdk_display_get_primary_monitor p_gdk_display_get_primary_monitor
#define gdk_monitor_get_workarea p_gdk_monitor_get_workarea
#define gdk_pixbuf_save p_gdk_pixbuf_save
#define gtk_box_new p_gtk_box_new
#define gtk_box_pack_end p_gtk_box_pack_end
#define gtk_box_pack_start p_gtk_box_pack_start
#define gtk_button_new_with_label p_gtk_button_new_with_label
#define gtk_button_new_with_mnemonic p_gtk_button_new_with_mnemonic
#define gtk_container_add p_gtk_container_add
#define gtk_container_set_border_width p_gtk_container_set_border_width
#define gtk_dialog_add_button p_gtk_dialog_add_button
#define gtk_dialog_run p_gtk_dialog_run
#define gtk_events_pending p_gtk_events_pending
#define gtk_file_chooser_add_filter p_gtk_file_chooser_add_filter
#define gtk_file_chooser_get_filenames p_gtk_file_chooser_get_filenames
#define gtk_file_chooser_native_new p_gtk_file_chooser_native_new
#define gtk_file_chooser_set_select_multiple p_gtk_file_chooser_set_select_multiple
#define gtk_file_filter_add_pattern p_gtk_file_filter_add_pattern
#define gtk_file_filter_new p_gtk_file_filter_new
#define gtk_file_filter_set_name p_gtk_file_filter_set_name
#define gtk_init_check p_gtk_init_check
#define gtk_label_new p_gtk_label_new
#define gtk_label_set_line_wrap p_gtk_label_set_line_wrap
#define gtk_label_set_line_wrap_mode p_gtk_label_set_line_wrap_mode
#define gtk_label_set_markup p_gtk_label_set_markup
#define gtk_label_set_max_width_chars p_gtk_label_set_max_width_chars
#define gtk_label_set_text p_gtk_label_set_text
#define gtk_label_set_xalign p_gtk_label_set_xalign
#define gtk_main_iteration_do p_gtk_main_iteration_do
#define gtk_message_dialog_format_secondary_text p_gtk_message_dialog_format_secondary_text
#define gtk_message_dialog_new p_gtk_message_dialog_new
#define gtk_native_dialog_run p_gtk_native_dialog_run
#define gtk_offscreen_window_get_pixbuf p_gtk_offscreen_window_get_pixbuf
#define gtk_offscreen_window_new p_gtk_offscreen_window_new
#define gtk_progress_bar_new p_gtk_progress_bar_new
#define gtk_progress_bar_set_fraction p_gtk_progress_bar_set_fraction
#define gtk_scrolled_window_new p_gtk_scrolled_window_new
#define gtk_scrolled_window_set_min_content_height p_gtk_scrolled_window_set_min_content_height
#define gtk_scrolled_window_set_policy p_gtk_scrolled_window_set_policy
#define gtk_style_context_add_class p_gtk_style_context_add_class
#define gtk_widget_destroy p_gtk_widget_destroy
#define gtk_widget_get_preferred_height_for_width p_gtk_widget_get_preferred_height_for_width
#define gtk_widget_get_style_context p_gtk_widget_get_style_context
#define gtk_widget_grab_default p_gtk_widget_grab_default
#define gtk_widget_set_can_default p_gtk_widget_set_can_default
#define gtk_widget_set_margin_top p_gtk_widget_set_margin_top
#define gtk_widget_set_sensitive p_gtk_widget_set_sensitive
#define gtk_widget_set_size_request p_gtk_widget_set_size_request
#define gtk_widget_show_all p_gtk_widget_show_all
#define gtk_window_new p_gtk_window_new
#define gtk_window_present p_gtk_window_present
#define gtk_window_set_icon_from_file p_gtk_window_set_icon_from_file
#define gtk_window_set_position p_gtk_window_set_position
#define gtk_window_set_title p_gtk_window_set_title

/* what the casts of GTK's headers would ask it for: the types are what they are here */
#undef G_TYPE_CHECK_INSTANCE_CAST
#define G_TYPE_CHECK_INSTANCE_CAST(instance, type, c) ((c *)(void *)(instance))

enum { P_ASK = 1, P_WORK, P_RESULT };

static GtkWidget *s_win, *s_box, *s_scroll, *s_content, *s_bar, *s_status, *s_go, *s_cancel_btn, *s_line[SETUP_FILES];
static int s_page, s_todo, s_leaving, s_answer;             /* s_answer: -1 while it is open */
static char s_file[SETUP_FILES][SU_PATH];                   /* empty: not chosen */
static SetupChoice s_choice;
static volatile gint s_read[SETUP_FILES];                   /* of the one being read, in hundredths */
static volatile int s_cancel;
static char s_error[1024];
static bool s_ok, s_anyway;                                 /* s_anyway: data that is not as expected will do */
static const char *s_snapshots;

/* ---- the folders ---- */
bool setup_host_beside(char *out, size_t bytes)
{
    ssize_t n = readlink("/proc/self/exe", out, bytes - 1);
    char *s;

    if (n <= 0 || (size_t)n >= bytes - 1)
        return false;
    out[n] = 0;
    s = strrchr(out, '/');
    if (s == NULL || s == out)
        return false;
    *s = 0;
    return true;
}

/* where a program's own files go: "" if there is no home folder */
static void data_home(char *out, size_t bytes)
{
    const char *test = getenv("FF7_HOMEDIR"), *data = getenv("XDG_DATA_HOME"), *home = getenv("HOME");     /* (a test's own) */

    out[0] = 0;
    if (test && test[0])
        su_join(out, bytes, test, ".local/share");
    else if (data && data[0] == '/')
        snprintf(out, bytes, "%s", data);
    else if (home && home[0])
        su_join(out, bytes, home, ".local/share");
}

bool setup_host_system(char *out, size_t bytes)
{
    char in[SU_PATH];

    data_home(in, sizeof in);
    su_join(out, bytes, in, SETUP_ID);
    return in[0] != 0;
}

void setup_host_playing(void) {}

static const char *base(const char *p) { return strrchr(p, '/') ? strrchr(p, '/') + 1 : p; }

/* ---- layout ---- */
static void clear_page(int page)
{
    if (s_box)
        gtk_widget_destroy(s_box);
    s_page = page;
    s_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(s_box), 24);
    gtk_container_add(GTK_CONTAINER(s_win), s_box);
    s_content = gtk_box_new(GTK_ORIENTATION_VERTICAL, page == P_ASK ? 4 : 10);
    s_scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(s_scroll), GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
    gtk_container_add(GTK_CONTAINER(s_scroll), s_content);
    gtk_box_pack_start(GTK_BOX(s_box), s_scroll, TRUE, TRUE, 0);
    s_bar = s_status = s_go = s_cancel_btn = NULL;
    memset(s_line, 0, sizeof s_line);
}

/* The window grows with the page, up to what the screen has room for: a Steam Deck's is 800 high. Past that the page
 * scrolls, and the buttons stay in sight. */
static void fit_page(void)
{
    enum { WIDTH = 640 - 2 * 24, AROUND = 140 };            /* AROUND: our borders and buttons, and the window's title */
    GdkDisplay *d = gdk_display_get_default();
    GdkMonitor *m = gdk_display_get_primary_monitor(d);
    GdkRectangle room = { 0, 0, 0, 720 };
    int height;

    if (m || (m = gdk_display_get_monitor(d, 0)) != NULL)
        gdk_monitor_get_workarea(m, &room);
    gtk_widget_get_preferred_height_for_width(s_content, WIDTH, NULL, &height);
    gtk_scrolled_window_set_min_content_height(GTK_SCROLLED_WINDOW(s_scroll), MAX(200, MIN(height, room.height - AROUND)));
}

static GtkWidget *label(const char *markup, int wrap)
{
    GtkWidget *l = gtk_label_new(NULL);

    gtk_label_set_markup(GTK_LABEL(l), markup);
    gtk_label_set_xalign(GTK_LABEL(l), 0);
    gtk_label_set_line_wrap(GTK_LABEL(l), wrap);
    gtk_label_set_line_wrap_mode(GTK_LABEL(l), PANGO_WRAP_WORD_CHAR);
    gtk_label_set_max_width_chars(GTK_LABEL(l), 70);
    return l;
}

static GtkWidget *put(GtkWidget *w)
{
    gtk_box_pack_start(GTK_BOX(s_content), w, FALSE, FALSE, 0);
    return w;
}

static GtkWidget *styled(const char *format, const char *s, int wrap)
{
    char *m = g_markup_printf_escaped(format, s);
    GtkWidget *l = label(m, wrap);

    g_free(m);
    return l;
}

static GtkWidget *text(const char *s) { return put(styled("%s", s, 1)); }
static void title(const char *s) { put(styled("<span size='x-large' weight='bold'>%s</span>", s, 0)); }

/* the buttons' row, at the bottom right; its buttons are added from the right */
static GtkWidget *buttons(void)
{
    GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);

    gtk_box_pack_end(GTK_BOX(s_box), row, FALSE, FALSE, 0);
    return row;
}

static GtkWidget *button(GtkWidget *row, const char *s, GCallback cb, int def)
{
    GtkWidget *b = gtk_button_new_with_mnemonic(s);

    g_signal_connect(b, "clicked", cb, NULL);
    gtk_box_pack_end(GTK_BOX(row), b, FALSE, FALSE, 0);
    if (def) {
        gtk_widget_set_can_default(b, TRUE);
        gtk_style_context_add_class(gtk_widget_get_style_context(b), "suggested-action");
        gtk_widget_grab_default(b);
    }
    return b;
}

static void work(int todo);
static void on_go(void);

static bool reading_any(void)
{
    int f;

    for (f = 0; f < SETUP_FILES; f++)
        if (s_choice.checking[f])
            return true;
    return false;
}

/* FF7_SNAPSHOT: the page to a file, then on as its default button goes */
static gboolean snapshot(gpointer p)
{
    static int n;
    char path[SU_PATH];
    GdkPixbuf *pb;

    (void)p;
    if (reading_any())
        return G_SOURCE_CONTINUE;               /* (a file's line is to come) */
    if ((pb = gtk_offscreen_window_get_pixbuf(GTK_OFFSCREEN_WINDOW(s_win))) != NULL) {
        snprintf(path, sizeof path, "%s/page%02d.png", s_snapshots, ++n);
        gdk_pixbuf_save(pb, path, "png", NULL, NULL);
        g_object_unref(pb);
    }
    if (s_page == P_ASK && setup_can_go(&s_choice))
        on_go();
    else if (s_page != P_WORK)
        s_answer = 0;
    return G_SOURCE_REMOVE;
}

static void show_page(void)
{
    gtk_widget_show_all(s_box);
    fit_page();
    gtk_widget_show_all(s_win);
    if (s_snapshots)
        g_timeout_add(400, snapshot, NULL);
}

/* ---- 1: the files ---- */
static void start_check(int f);

/* a file goes to its own place, wherever it was chosen; one that is none of them to where it was chosen */
static void on_file(GtkButton *b, gpointer chosen)
{
    static const char *const pats[] = { "*.iso", "*.bin", "*.img", "*.ISO", "*.BIN", "*.IMG" };
    GtkFileChooserNative *d = gtk_file_chooser_native_new("Choose your files", GTK_WINDOW(s_win), GTK_FILE_CHOOSER_ACTION_OPEN,
                                                          "_Choose", "_Cancel");
    GtkFileFilter *some = gtk_file_filter_new(), *any = gtk_file_filter_new();
    size_t i;

    (void)b;
    gtk_file_filter_set_name(some, "Disc images (.iso, .bin, .img)");
    for (i = 0; i < G_N_ELEMENTS(pats); i++)
        gtk_file_filter_add_pattern(some, pats[i]);
    gtk_file_chooser_add_filter(GTK_FILE_CHOOSER(d), some);
    gtk_file_filter_set_name(any, "All files");
    gtk_file_filter_add_pattern(any, "*");
    gtk_file_chooser_add_filter(GTK_FILE_CHOOSER(d), any);
    gtk_file_chooser_set_select_multiple(GTK_FILE_CHOOSER(d), TRUE);    /* (all at once, if they lie together) */
    if (gtk_native_dialog_run((GtkNativeDialog *)d) == GTK_RESPONSE_ACCEPT) {
        GSList *all = gtk_file_chooser_get_filenames(GTK_FILE_CHOOSER(d)), *l;

        for (l = all; l; l = l->next) {
            int f = setup_file_of(l->data);

            f = f < 0 ? GPOINTER_TO_INT(chosen) : f;
            if (strlen(l->data) < sizeof s_file[f]) {
                strcpy(s_file[f], l->data);
                start_check(f);
            }
            g_free(l->data);
        }
        g_slist_free(all);
    }
    g_object_unref(d);
}

/* each file's lines, from its check; one that adds to the game and does not match is left out */
static void show_checks(void)
{
    static const char good[] = "#2e9e4f", bad[] = "#e0443e";
    int f;

    if (s_go)
        gtk_widget_set_sensitive(s_go, setup_can_go(&s_choice));
    for (f = 0; f < SETUP_FILES; f++) {
        char t[2048], *m;

        if (!s_line[f])
            continue;
        if (s_choice.checking[f]) {
            m = g_markup_printf_escaped("<tt>%s: checking, %d%%</tt>", base(s_file[f]), (int)s_read[f]);
        } else if (s_choice.chosen[f]) {
            setup_check_text(f, base(s_file[f]), &s_choice.check[f], t, sizeof t);
            m = g_markup_printf_escaped("<span foreground='%s'><tt>%s</tt></span>", s_choice.check[f].ok ? good : bad, t);
        } else if (setup_has(f)) {
            m = g_markup_printf_escaped("<span foreground='%s'><tt>%s</tt></span>", good, SETUP_HERE_TEXT);
        } else {
            m = g_markup_printf_escaped("<tt>Expected MD5     %s</tt>", setup_file_md5(f));
        }
        gtk_label_set_markup(GTK_LABEL(s_line[f]), m);
        g_free(m);
    }
    fit_page();
}

static void leave(void);

/* a question about files that do not match */
static bool agreed(const SetupDoubt *d)
{
    GtkWidget *m;
    int answer;

    if (s_snapshots || setup_told_anyway())
        return setup_told_anyway();
    m = gtk_message_dialog_new(GTK_WINDOW(s_win), GTK_DIALOG_MODAL, GTK_MESSAGE_WARNING, GTK_BUTTONS_NONE, "%s", d->title);
    gtk_message_dialog_format_secondary_text(GTK_MESSAGE_DIALOG(m), "%s", d->text);
    gtk_dialog_add_button(GTK_DIALOG(m), d->no, GTK_RESPONSE_NO);
    gtk_dialog_add_button(GTK_DIALOG(m), d->yes, GTK_RESPONSE_YES);
    answer = gtk_dialog_run(GTK_DIALOG(m));
    gtk_widget_destroy(m);
    return answer == GTK_RESPONSE_YES;
}

static void on_go(void)
{
    SetupDoubt d;
    int n;

    for (n = 0; n < SETUP_DOUBTS; n++)
        if (setup_doubt(&s_choice, n, &d) && !setup_answer(&s_choice, n, agreed(&d))) {
            if (s_snapshots)
                s_answer = 0;
            return;
        }
    s_anyway = setup_any_anyway(&s_choice);
    work(SETUP_ASK);
}

static void on_anyway(void) { s_anyway = true; work(s_todo); }
static void on_play(void) { s_answer = 1; }
static void on_not_now(void) { setup_want_no_files(); s_answer = 1; }

static void page_ask(void)
{
    GtkWidget *r;
    int f;

    clear_page(P_ASK);
    title(setup_ask_title());
    text(setup_ask_text());
    for (f = 0; f < SETUP_FILES; f++) {
        GtkWidget *h = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8), *b;

        gtk_box_pack_start(GTK_BOX(h), styled("<b>%s</b>", setup_file_title(f), 0), TRUE, TRUE, 0);
        if (!setup_has(f)) {
            b = gtk_button_new_with_label("Choose...");
            g_signal_connect(b, "clicked", G_CALLBACK(on_file), GINT_TO_POINTER(f));
            gtk_box_pack_end(GTK_BOX(h), b, FALSE, FALSE, 0);
        }
        gtk_widget_set_margin_top(h, 8);
        put(h);
        text(setup_file_adds(f));
        s_line[f] = put(label("", 1));
    }
    r = buttons();
    s_go = button(r, setup_asked_for() ? "_Add" : "_Set Up", G_CALLBACK(on_go), 1);
    if (setup_asked_for())
        button(r, "_Not Now", G_CALLBACK(on_not_now), 0);
    else
        button(r, "_Quit", G_CALLBACK(leave), 0);
    for (f = 0; f < SETUP_FILES; f++)
        if (s_file[f][0] && !s_choice.chosen[f] && !s_choice.checking[f])       /* (named on the command line) */
            start_check(f);
    show_checks();
    show_page();
}

typedef struct Check { int file; char path[SU_PATH]; SetupCheck c; } Check;

static gboolean checked(gpointer p)
{
    Check *j = p;

    if (!strcmp(j->path, s_file[j->file])) {    /* (else another was chosen since) */
        s_choice.check[j->file] = j->c;
        s_choice.chosen[j->file] = true;
        s_choice.checking[j->file] = false;
        show_checks();
    }
    free(j);
    return G_SOURCE_REMOVE;
}

static gboolean read_on(gpointer p)
{
    (void)p;
    show_checks();
    return G_SOURCE_REMOVE;
}

static void reading(void *ctx, double done)
{
    int f = ((Check *)ctx)->file, now = (int)(done * 100);

    if (now != s_read[f]) {
        s_read[f] = now;
        g_idle_add(read_on, NULL);
    }
}

static void check_main(void *p)
{
    Check *j = p;

    setup_check(j->path, j->file, &j->c, reading, j, NULL);
    g_idle_add(checked, j);
}

static void start_check(int f)
{
    Check *j = calloc(1, sizeof *j);

    if (!j)
        return;
    j->file = f;
    strcpy(j->path, s_file[f]);
    s_choice.chosen[f] = false;
    s_choice.checking[f] = true;
    s_read[f] = 0;
    show_checks();
    if (!setup_thread(check_main, j, false))
        g_idle_add(checked, j);
}

/* ---- 2: the data ---- */
typedef struct Said { double f; char status[256]; bool has; } Said;

static gboolean progressed(gpointer p)
{
    Said *s = p;

    if (s_bar)
        gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(s_bar), s->f);
    if (s_status && s->has && !s_cancel)
        gtk_label_set_text(GTK_LABEL(s_status), s->status);
    free(s);
    return G_SOURCE_REMOVE;
}

static void progress(void *ctx, double f, const char *status)
{
    static int last = -1;                       /* (one step in 500 is seen: not every one is told) */
    Said *s;

    (void)ctx;
    if ((status == NULL && (int)(f * 500) == last) || (s = calloc(1, sizeof *s)) == NULL)
        return;
    last = (int)(f * 500);
    s->f = f;
    s->has = status != NULL;
    snprintf(s->status, sizeof s->status, "%s", status ? status : "");
    g_idle_add(progressed, s);
}

static gboolean done(gpointer p);

static void work_main(void *ctx)
{
    const char *files[SETUP_FILES];
    int f;

    (void)ctx;
    for (f = 0; f < SETUP_FILES; f++)
        files[f] = setup_takes(&s_choice, f) ? s_file[f] : NULL;
    s_ok = setup_work(s_todo == SETUP_ASK ? files : NULL, s_anyway, progress, NULL, &s_cancel, s_error, sizeof s_error);
    g_idle_add(done, NULL);
}

static void on_cancel(void)
{
    s_cancel = 1;
    if (s_cancel_btn)
        gtk_widget_set_sensitive(s_cancel_btn, FALSE);
    if (s_status)
        gtk_label_set_text(GTK_LABEL(s_status), "Stopping...");
}

static void work(int todo)
{
    s_todo = todo;
    s_cancel = 0;
    clear_page(P_WORK);
    title(todo == SETUP_ASK ? SETUP_WORK_TITLE : SETUP_AGAIN_TITLE);
    s_bar = put(gtk_progress_bar_new());
    gtk_widget_set_margin_top(s_bar, 20);
    s_status = text("Starting");
    if (todo == SETUP_ASK)
        s_cancel_btn = button(buttons(), "_Cancel", G_CALLBACK(on_cancel), 0);
    show_page();
    if (!setup_thread(work_main, NULL, false)) {
        s_ok = false;
        snprintf(s_error, sizeof s_error, "The system started no thread for it.");
        g_idle_add(done, NULL);
    }
}

/* ---- 3: the result ---- */
static void message(GtkMessageType type, const char *head, const char *body)
{
    GtkWidget *m = gtk_message_dialog_new(GTK_WINDOW(s_win), GTK_DIALOG_MODAL, type, GTK_BUTTONS_OK, "%s", head);

    gtk_message_dialog_format_secondary_text(GTK_MESSAGE_DIALOG(m), "%s", body);
    gtk_dialog_run(GTK_DIALOG(m));
    gtk_widget_destroy(m);
}

/* the game among the player's applications: a desktop entry for where this folder is */
static bool add_apps(void)
{
    char dir[SU_PATH], here[SU_PATH], file[SU_PATH], entry[SU_PATH * 4], *q = entry;
    const char *p;

    data_home(file, sizeof file);
    if (!file[0] || !setup_host_beside(here, sizeof here))
        return false;
    su_join(dir, sizeof dir, file, "applications");
    su_join(file, sizeof file, dir, "final-fantasy-vii.desktop");
    q += sprintf(q, "[Desktop Entry]\nType=Application\nName=" SETUP_GAME "\nExec=\"");
    for (p = here; *p; p++) {                   /* (as the entry's rules have it) */
        if (*p == '\n')
            return false;
        if (strchr("\"`$\\", *p))
            q += sprintf(q, "%s", *p == '\\' ? "\\\\\\" : "\\\\");
        if (*p == '%')
            *q++ = '%';
        *q++ = *p;
    }
    q += sprintf(q, "/ff7\"\nIcon=%s/icon.png\nStartupWMClass=final-fantasy-vii\nCategories=Game;RolePlaying;\nTerminal=false\n", here);
    return su_mkdirs(dir) && su_write_file(file, entry, (size_t)(q - entry));
}

static void on_add_apps(GtkButton *b)
{
    if (add_apps()) {
        message(GTK_MESSAGE_INFO, SETUP_GAME " is in your applications",
                "Find it in your desktop's menu. In Steam: Games, Add a Non-Steam Game to My Library, then tick it.");
        gtk_widget_set_sensitive(GTK_WIDGET(b), FALSE);
    } else {
        message(GTK_MESSAGE_ERROR, "It could not be added to your applications", "Can your home folder be written?");
    }
}

static void page_failed(const char *head, const char *why, const char *back)
{
    GtkWidget *r;

    clear_page(P_RESULT);
    title(head);
    put(styled("<span foreground='#e0443e'>%s</span>", why, 1));
    r = buttons();
    if (back)
        button(r, back, G_CALLBACK(page_ask), 1);
    if (back && setup_differs())
        button(r, SETUP_ANYWAY, G_CALLBACK(on_anyway), 0);
    button(r, "_Quit", G_CALLBACK(leave), 0);
    show_page();
}

static gboolean done(gpointer p)
{
    (void)p;
    s_page = P_RESULT;
    if (s_leaving) {
        s_answer = 0;
    } else if (s_ok && s_todo != SETUP_ASK) {
        s_answer = 1;
    } else if (s_ok) {
        char saves[SU_PATH + 512];
        GtkWidget *r;

        clear_page(P_RESULT);
        title(SETUP_DONE_TITLE);
        put(styled("<b>%s</b>", SETUP_DONE_TEXT, 1));
        setup_saves_text(saves, sizeof saves);
        text(saves);
        text(SETUP_KEYS_TEXT " F11 or Alt+Enter switches to full screen and back.");
        if (setup_more_text()[0])
            text(setup_more_text());
        text("Add to Applications puts it in your desktop's menu, where Steam's Add a Non-Steam Game finds it. On a Steam Deck it then "
             "plays in Gaming Mode.");
        r = buttons();
        button(r, "_Play", G_CALLBACK(on_play), 1);
        button(r, "_Add to Applications", G_CALLBACK(on_add_apps), 0);
        button(r, "_Quit", G_CALLBACK(leave), 0);
        show_page();
    } else if (s_cancel) {
        page_ask();
    } else {
        page_failed(SETUP_FAIL_TITLE, s_error, s_todo == SETUP_ASK ? "_Back" : "_Choose Files");
    }
    return G_SOURCE_REMOVE;
}

/* the window closed: a setup under way is stopped first, and clears up after itself */
static void leave(void)
{
    if (s_page == P_WORK) {
        s_leaving = 1;
        on_cancel();
    } else {
        s_answer = 0;
    }
}

static gboolean on_close(void) { leave(); return TRUE; }

/* ---- without GTK ---- */
#define NO_GTK "How to set up.txt"

static int beside_the_game(void *ctx, const char *path, const char *name)
{
    int f = strchr(name, '/') == NULL && su_file_size(path) >= 1 << 20 ? setup_file_of(path) : -1;

    (void)ctx;
    if (f >= 0) {
        setup_check(path, f, &s_choice.check[f], NULL, NULL, NULL);
        s_choice.chosen[f] = true;
        s_choice.anyway[f] = setup_told_anyway();
        snprintf(s_file[f], sizeof s_file[f], "%s", path);
    }
    return 1;
}

static void plain_main(void *ctx)
{
    const char *files[SETUP_FILES];
    int f;

    (void)ctx;
    for (f = 0; f < SETUP_FILES; f++)
        files[f] = setup_takes(&s_choice, f) ? s_file[f] : NULL;
    s_ok = setup_work(s_todo == SETUP_ASK ? files : NULL, setup_told_anyway(), NULL, NULL, NULL, s_error, sizeof s_error);
}

static bool without_gtk(int todo)
{
    static const char how[] =
        "The first start of " SETUP_GAME " asks for your files in a window that needs GTK 3, which this system does not have.\n"
        "Either install it (the package is libgtk-3-0, or gtk3), or put the images of your discs into this folder, beside ff7:\n"
        "the PC release's install disc (.iso), the three PlayStation discs (.bin) and, if you have it, the Japanese one (.bin).\n"
        "Then start the game again. The images can go once it plays.\n"
        "Images that do not match the expected ones are left out. To try them all the same, start the game with --anyway.\n";
    char here[SU_PATH], text[SU_PATH];

    s_todo = todo;
    snprintf(s_error, sizeof s_error, "GTK 3 and a display are needed to choose the files");
    if (!setup_host_beside(here, sizeof here))
        return false;
    su_join(text, sizeof text, here, NO_GTK);
    if (todo == SETUP_ASK && !setup_asked_for())
        su_each_file(here, "", beside_the_game, NULL);
    if (todo == SETUP_ASK && setup_asked_for())
        s_ok = true;                            /* (nothing that it needs) */
    else if (todo == SETUP_RENEW || (todo == SETUP_ASK && setup_can_go(&s_choice)))
        setup_thread(plain_main, NULL, true);
    if (s_ok) {
        su_rmtree(text);
        return true;
    }
    fprintf(stderr, "setup: %s\n", todo == SETUP_STUCK ? setup_trouble() : s_error);
    if (todo == SETUP_ASK)
        su_write_file(text, how, sizeof how - 1);
    return false;
}

/* ---- the window ---- */
bool setup_host_screens(int todo)
{
    char icon[SU_PATH], here[SU_PATH], arg[4096];
    FILE *line;

    if (!gtk_there() || !gtk_init_check(NULL, NULL))
        return without_gtk(todo);
    s_snapshots = getenv("FF7_SNAPSHOT");
    g_set_prgname("final-fantasy-vii");
    s_win = s_snapshots ? gtk_offscreen_window_new() : gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_widget_set_size_request(s_win, 640, 560);
    if (!s_snapshots) {
        gtk_window_set_title(GTK_WINDOW(s_win), SETUP_GAME);
        gtk_window_set_position(GTK_WINDOW(s_win), GTK_WIN_POS_CENTER);
        if (setup_host_beside(here, sizeof here)) {
            su_join(icon, sizeof icon, here, "icon.png");
            gtk_window_set_icon_from_file(GTK_WINDOW(s_win), icon, NULL);
        }
    }
    g_signal_connect(s_win, "delete-event", G_CALLBACK(on_close), NULL);
    s_answer = -1;
    line = fopen("/proc/self/cmdline", "rb");   /* --file FILE, for each: what a test chooses */
    if (line) {
        bool file = false;
        size_t n = 0;
        int c;

        while ((c = fgetc(line)) != EOF) {
            if (n < sizeof arg)
                arg[n++] = (char)c;
            if (c != 0)
                continue;
            if (file && n < SU_PATH && setup_file_of(arg) >= 0)
                strcpy(s_file[setup_file_of(arg)], arg);
            file = n < sizeof arg && strcmp(arg, "--file") == 0;
            n = 0;
        }
        fclose(line);
    }
    if (todo == SETUP_STUCK)
        page_failed(SETUP_STUCK_TITLE, setup_trouble(), NULL);
    else if (todo == SETUP_ASK)
        page_ask();
    else
        work(todo);
    if (!s_snapshots)
        gtk_window_present(GTK_WINDOW(s_win));
    while (s_answer < 0)
        gtk_main_iteration_do(TRUE);
    gtk_widget_destroy(s_win);
    while (gtk_events_pending())                /* (it goes from the screen before the game's comes) */
        gtk_main_iteration_do(FALSE);
    return s_answer == 1;
}
