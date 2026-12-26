/* path.c: the game's paths as files of this system.
 *
 * The game believes it is installed in C:\FF7 with its data in C:\FF7\DATA, all of it on the hard
 * disc, and has a CD in D: with the same folders on it. So a path is cut down to what comes after the
 * drive, "ff7" and "data"; what is left is looked for, in any case, in
 *   the made data          the archives native/tools/uncensor.py wrote, when they are not in the data folder
 *                          already (package_app.sh puts them there): FF7_MADE, or build/native/data
 *   the data folder        what was under data
 *   the save folder        everything else (saves, ff7input.cfg), then the install's own folder,
 *                          the one the data folder lies in, so that an existing install's saves show
 * Nothing is ever written to the install: a write goes to the save folder. */
#if defined(__linux__) && !defined(_GNU_SOURCE)
#define _GNU_SOURCE
#endif
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "os.h"
#include "os_int.h"

#define PATH 1100

static char s_cwd[PATH] = "C:\\FF7";

int os_there(const char *path, int *dir)
{
    struct stat st;
    if (stat(path, &st) != 0)
        return 0;
    if (dir)
        *dir = (st.st_mode & S_IFMT) == S_IFDIR;
    return 1;
}

static int same(const char *a, const char *b)
{
    while (*a && tolower((unsigned char)*a) == tolower((unsigned char)*b)) {
        a++;
        b++;
    }
    return !*a && !*b;
}

/* the first part of p is name: what comes after it, or NULL */
static const char *skip(const char *p, const char *name)
{
    size_t n = strlen(name), i;
    for (i = 0; i < n; i++)
        if (tolower((unsigned char)p[i]) != name[i])
            return NULL;
    if (p[n] == '/')
        return p + n + 1;
    return p[n] ? NULL : p + n;
}

/* path without its drive, with one / between parts, "." and ".." worked out, none at the ends.
 * Returns 0 if it does not fit. */
static int plain(const char *path, char *out, size_t cap)
{
    char in[PATH * 2];
    const char *p = path;
    size_t n = 0;
    int whole = 0;
    if (isalpha((unsigned char)p[0]) && p[1] == ':') {
        p += 2;
        whole = 1;
    }
    if (*p == '/' || *p == '\\')
        whole = 1;
    if (!whole) {                         /* from the current folder, but for one that names data itself */
        char start[16];
        size_t i;
        for (i = 0; i < sizeof start - 1 && p[i]; i++)
            start[i] = p[i] == '\\' ? '/' : p[i];
        start[i] = 0;
        whole = skip(start, "data") != NULL;
    }
    if ((size_t)snprintf(in, sizeof in, "%s/%s", whole ? "" : s_cwd + 2, p) >= sizeof in)
        return 0;
    out[0] = 0;
    for (p = in; *p;) {
        const char *e;
        size_t k;
        while (*p == '/' || *p == '\\')
            p++;
        for (e = p; *e && *e != '/' && *e != '\\';)
            e++;
        k = (size_t)(e - p);
        if (k == 2 && p[0] == '.' && p[1] == '.') {
            while (n && out[n - 1] != '/')
                n--;
            if (n)
                n--;
            out[n] = 0;
        } else if (k && !(k == 1 && p[0] == '.')) {
            if (n + k + 2 > cap)
                return 0;
            if (n)
                out[n++] = '/';
            memcpy(out + n, p, k);
            out[n += k] = 0;
        }
        p = e;
    }
    return 1;
}

/* a disc read by its short names has these two under others */
static int short_name(const char *there, const char *asked)
{
    return (same(asked, "high-us.lgp") && same(there, "high_us.lgp")) ||
           (same(asked, "snowboard-us.lgp") && same(there, "snowbo_1.lgp"));
}

/* rest under dir, whatever case its parts are in there */
static int look(const char *dir, const char *rest, char *out, size_t cap)
{
    size_t n = (size_t)snprintf(out, cap, "%s", dir);
    if (!dir[0] || n >= cap)
        return 0;
    if (!*rest)
        return os_there(out, NULL);
    if (n + 1 + strlen(rest) + 1 > cap)
        return 0;
    snprintf(out + n, cap - n, "/%s", rest);
    if (os_there(out, NULL))
        return 1;
    while (*rest) {
        size_t k = strcspn(rest, "/");
        char part[300];
        const char *e;
        host_dir *d;
        int found = 0;
        if (k >= sizeof part)
            return 0;
        memcpy(part, rest, k);
        part[k] = 0;
        out[n] = 0;
        d = host_dir_open(out);
        if (!d)
            return 0;
        while (!found && (e = host_dir_next(d, NULL, NULL)) != NULL)
            if ((same(e, part) || short_name(e, part)) && n + 1 + strlen(e) + 1 <= cap) {
                n += (size_t)snprintf(out + n, cap - n, "/%s", e);
                found = 1;
            }
        host_dir_close(d);
        if (!found)
            return 0;
        rest += k;
        if (*rest == '/')
            rest++;
    }
    return 1;
}

/* the folder the data folder lies in: an install's own, or the disc */
static const char *install_dir(void)
{
    static char s[PATH];
    if (!s[0]) {
        const char *d = host_game_dir();
        size_t n = strlen(d);
        if (!d[0])
            return "";
        while (n && d[n - 1] != '/' && d[n - 1] != '\\')
            n--;
        if (!n)
            snprintf(s, sizeof s, ".");
        else
            snprintf(s, sizeof s, "%.*s", (int)(n > 1 ? n - 1 : n), d);
    }
    return s;
}

/* p (plain) as one of ours: what is left of it in *rest; 1 for what was under data */
static int kind(const char *p, const char **rest)
{
    const char *r = skip(p, "ff7");
    if (r)
        p = r;
    if ((r = skip(p, "data")) != NULL) {
        *rest = r;
        return 1;
    }
    if ((r = skip(p, "save")) != NULL)
        p = r;                            /* the save folder is the game's "save" */
    *rest = p;
    return 0;
}

static int already(const char *path)      /* a path this file made, given back to it */
{
    const char *d[2];
    int i;
    d[0] = host_game_dir();
    d[1] = host_save_dir();
    for (i = 0; i < 2; i++) {
        size_t n = strlen(d[i]);
        if (n > 1 && !strncmp(path, d[i], n) && (path[n] == '/' || path[n] == '\\' || !path[n]))
            return 1;
    }
    return 0;
}

static const char *made_dir(void)
{
    const char *e = getenv("FF7_MADE");
    return e ? e : "build/native/data";
}

static int read_path(const char *game_path, char *out, size_t cap)
{
    char p[PATH], in[PATH];
    const char *rest, *film;
    int dir;
    if (already(game_path) && os_there(game_path, NULL))
        return (size_t)snprintf(out, cap, "%s", game_path) < cap;
    if (!plain(game_path, p, sizeof p))
        return 0;
    if (kind(p, &rest)) {
        if (*rest && look(made_dir(), rest, out, cap) && os_there(out, &dir) && !dir)
            return 1;
        if (look(host_game_dir(), rest, out, cap))
            return 1;
        film = skip(rest, "movies");
        snprintf(in, sizeof in, "%s/data", host_save_dir());
        if (look(in, rest, out, cap))
            return 1;
    } else {
        const char *save = skip(p, "ff7");
        if (look(host_save_dir(), rest, out, cap))
            return 1;
        if (look(install_dir(), save ? save : p, out, cap))
            return 1;
        /* the disc keeps some folders beside data as well as in it */
        if (look(host_game_dir(), rest, out, cap))
            return 1;
        film = skip(rest, "movies");
    }
    if (film) {                           /* the films stay on the discs in an install */
        snprintf(in, sizeof in, "%s/movies", install_dir());
        if (look(in, film, out, cap))
            return 1;
        snprintf(in, sizeof in, "%s/ff7/movies", install_dir());
        if (look(in, film, out, cap))
            return 1;
    }
    return 0;
}

static void make_dirs(char *path, size_t from)
{
    size_t i;
    for (i = from; path[i]; i++)
        if (path[i] == '/') {
            path[i] = 0;
            host_mkdir(path);
            path[i] = '/';
        }
}

int os_path_save(const char *game_path, char *out, size_t cap)
{
    char p[PATH];
    const char *rest, *save = host_save_dir();
    size_t n;
    if (!strncmp(game_path, save, strlen(save)) && already(game_path))
        return (size_t)snprintf(out, cap, "%s", game_path) < cap;
    if (!plain(game_path, p, sizeof p))
        return 0;
    if (kind(p, &rest))
        n = (size_t)snprintf(out, cap, "%s/data/%s", save, rest);
    else {
        if (look(save, rest, out, cap))   /* the file that is there, in the case it is there in */
            return 1;
        n = (size_t)snprintf(out, cap, "%s/%s", save, rest);
    }
    return n < cap;
}

int ff7_path(const char *game_path, int write, char *out, size_t cap)
{
    if (!cap)
        return 0;
    out[0] = 0;
    if (!game_path || !game_path[0])
        return 0;
    if (write ? os_path_save(game_path, out, cap) : read_path(game_path, out, cap)) {
        if (write)
            make_dirs(out, strlen(host_save_dir()) + 1);
        return 1;
    }
    out[0] = 0;
    return 0;
}

int os_path_out(const char *game_path, int keep, char *out, size_t cap)
{
    char from[PATH], part[65536];
    FILE *in, *to;
    size_t n;
    int dir;
    if (!ff7_path(game_path, 1, out, cap))
        return 0;
    if (!keep || os_there(out, NULL))
        return 1;
    if (!ff7_path(game_path, 0, from, sizeof from) || (os_there(from, &dir) && dir))
        return 1;
    in = fopen(from, "rb");
    to = in ? fopen(out, "wb") : NULL;
    while (to && (n = fread(part, 1, sizeof part, in)) > 0)
        fwrite(part, 1, n, to);
    if (to)
        fclose(to);
    if (in)
        fclose(in);
    return 1;
}

const char *ff7_data_dir(void)
{
    static char s[PATH];
    if (!s[0] && host_game_dir()[0])
        snprintf(s, sizeof s, "%s/", host_game_dir());
    return s;
}

void os_split(const char *game_path, char *dir, size_t cap, const char **last)
{
    const char *p, *cut = game_path;
    size_t n;
    for (p = game_path; *p; p++)
        if (*p == '/' || *p == '\\' || (p == game_path + 1 && *p == ':'))
            cut = p + 1;
    n = (size_t)(cut - game_path);
    if (n >= cap)
        n = cap - 1;
    memcpy(dir, game_path, n);
    dir[n] = 0;
    *last = cut;
}

/* ---- the current folder ---------------------------------------------------------------------- */
int os_chdir(const char *game_path)
{
    char p[PATH], real[PATH];
    int dir = 0;
    size_t i;
    if (!plain(game_path, p, sizeof p))
        return 0;
    if (p[0] && !same(p, "ff7") && !(ff7_path(game_path, 0, real, sizeof real) && os_there(real, &dir) && dir))
        return 0;
    /* the game compares this with the folders its archives name, in any case, with either slash */
    if ((size_t)snprintf(s_cwd, sizeof s_cwd, "C:\\%s", p) >= sizeof s_cwd)
        return 0;
    for (i = 0; s_cwd[i]; i++)
        s_cwd[i] = (char)(s_cwd[i] == '/' ? '\\' : toupper((unsigned char)s_cwd[i]));
    return 1;
}

const char *os_cwd(void) { return s_cwd; }
