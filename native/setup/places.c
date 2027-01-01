/* places.c: where the saves and the data are, and older ones brought there (setup.h). */
#include "places.h"

#include <stdlib.h>
#include <string.h>

#include "files.h"
#include "setup.h"

#define NOTE "last-played.txt"
#define OLDER "saves-older"             /* and -2, -3: what the saves of the copy played last took the place of */

static char folder[SU_PATH], saves[SU_PATH], data[SU_PATH], beside[SU_PATH], in_system[SU_PATH], noted[SU_PATH];
static char trouble[SU_PATH + 256];

const char *setup_folder(void) { return folder; }
const char *setup_saves(void) { return saves; }
const char *setup_data(void) { return data; }
bool setup_is_beside(void) { return beside[0] != 0 && strcmp(folder, beside) == 0; }
const char *setup_trouble(void) { return trouble[0] ? trouble : NULL; }
void setup_data_path(const char *name, char *out, size_t bytes) { su_join(out, bytes, data, name); }

/* ---- copying ---- */
typedef struct Copy {
    const char *to;
    bool (*leave)(const char *name);
    void (*progress)(void *, double);
    void *ctx;
    volatile int *cancel;
    uint64_t total, done;
    int files;
} Copy;

static int count(void *ctx, const char *path, const char *name)
{
    Copy *c = ctx;

    if (c->leave == NULL || !c->leave(name)) {
        c->total += su_file_size(path);
        c->files++;
    }
    return 1;
}

static void place_of(const char *in, const char *name, char *out, size_t bytes)
{
    char *p;

    su_join(out, bytes, in, name);
    for (p = out + strlen(in); *p; p++) {
        if (*p == '/') {
            *p = SU_SEP;
        }
    }
}

static int copy_one(void *ctx, const char *path, const char *name)
{
    enum { PART = 1 << 20 };
    Copy *c = ctx;
    char to[SU_PATH], *end;
    uint64_t size = su_file_size(path), at = 0;
    FILE *in, *out = NULL;
    uint8_t *buf;
    size_t n;
    int ok;

    if (c->leave != NULL && c->leave(name)) {
        return 1;
    }
    place_of(c->to, name, to, sizeof to);
    end = strrchr(to, SU_SEP);
    *end = 0;
    ok = su_mkdirs(to);
    *end = SU_SEP;
    in = su_fopen(path, "rb");
    buf = malloc(PART);
    if (ok && in != NULL && buf != NULL) {
        out = su_fopen(to, "wb");
    }
    ok = out != NULL;
    while (ok && (n = fread(buf, 1, PART, in)) > 0) {
        ok = fwrite(buf, 1, n, out) == n && (c->cancel == NULL || !*c->cancel);
        at += n;
        c->done += n;
        if (c->progress != NULL && c->total != 0) {
            c->progress(c->ctx, (double)c->done / (double)c->total);
        }
    }
    ok = ok && at == size;
    if (in != NULL) {
        fclose(in);
    }
    if (out != NULL) {
        ok = (fclose(out) == 0) & ok;
    }
    free(buf);
    return ok && su_file_size(to) == size;
}

/* A folder's files into "<to>.new", which is made anew: false if not all of them are there. */
static bool copy_folder(const char *from, const char *to, Copy *c)
{
    bool ok;

    c->to = to;
    su_rmtree(to);
    ok = su_mkdirs(to) && su_each_file(from, "", count, c) && su_each_file(from, "", copy_one, c);
    if (!ok) {
        su_rmtree(to);
    }
    return ok;
}

/* ---- the saves ---- */
static bool begins(const char *name, const char *with) { return strncmp(name, with, strlen(with)) == 0; }

/* What of a folder with saves is no save: the log, the desktop's own files, what was left half written. */
static bool no_save(const char *name)
{
    const char *last = strrchr(name, '/');
    size_t n = strlen(name);

    last = last != NULL ? last + 1 : name;
    return last[0] == '.' || strcmp(name, "log.txt") == 0 || (n > 4 && (strcmp(name + n - 4, ".new") == 0 || strcmp(name + n - 4, ".tmp") == 0));
}

/* The same of the place in the system, where versions up to 1.3 had them, with what this file puts there. */
static bool no_save_in_system(const char *name)
{
    return no_save(name) || begins(name, "saves/") || begins(name, "saves.new/") || begins(name, OLDER) || begins(name, "data/")
        || begins(name, "data.new/") || begins(name, "data.old/") || strcmp(name, NOTE) == 0;
}

typedef struct Compare { const char *with; int files; bool same; } Compare;

static int compare_one(void *ctx, const char *path, const char *name)
{
    Compare *c = ctx;
    char other[SU_PATH];
    size_t n = 0, m = 0;
    void *p, *q;

    if (no_save(name)) {
        return 1;
    }
    c->files++;
    if (c->with != NULL) {
        place_of(c->with, name, other, sizeof other);
        p = su_read_file(path, &n);
        q = su_read_file(other, &m);
        c->same = (p == NULL && q == NULL && su_exists(other)) || (p != NULL && q != NULL && n == m && memcmp(p, q, n) == 0);
        free(p);
        free(q);
    }
    return c->same;
}

static bool same_saves(const char *a, const char *b)
{
    Compare one = { b, 0, true }, other = { NULL, 0, true };

    su_each_file(a, "", compare_one, &one);
    su_each_file(b, "", compare_one, &other);
    return one.same && one.files == other.files;
}

static bool has_saves(const char *from, bool (*leave)(const char *))
{
    Copy c = { .leave = leave };

    return su_is_dir(from) && su_each_file(from, "", count, &c) && c.files != 0;
}

/* From a folder, if it has any: true if that is settled, one way or the other. */
static bool bring_from(const char *from, bool (*leave)(const char *))
{
    char made[SU_PATH], older[SU_PATH];
    Copy c = { .leave = leave };
    int n;

    if (su_same_place(from, saves) || !has_saves(from, leave)) {
        return false;
    }
    if (su_is_dir(saves) && same_saves(from, saves)) {
        return true;
    }
    snprintf(made, sizeof made, "%s.new", saves);
    if (!copy_folder(from, made, &c)) {
        snprintf(trouble, sizeof trouble, "Your saved games could not be copied from %s to %s. Is there room left?", from, saves);
        return true;
    }
    if (su_exists(saves)) {
        su_join(older, sizeof older, folder, OLDER);
        for (n = 2; su_exists(older); n++) {
            char name[32];

            snprintf(name, sizeof name, OLDER "-%d", n);
            su_join(older, sizeof older, folder, name);
        }
        if (!su_rename(saves, older)) {
            su_rmtree(made);
            snprintf(trouble, sizeof trouble, "The folder %s could not be renamed.", saves);
            return true;
        }
    }
    if (!su_rename(made, saves)) {
        snprintf(trouble, sizeof trouble, "Your saved games could not be put into %s. They are in %s.", saves, from);
    }
    return true;
}

static void bring_saves(void)
{
    char from[SU_PATH];
    bool there = su_is_dir(saves), played_other = noted[0] && !su_same_place(noted, folder);

    /* Saves that are here stay, unless this same game was played last in the place in the system, or this is that place. */
    if (there && !(played_other && (su_same_place(noted, in_system) || su_same_place(folder, in_system)))) {
        return;
    }
    if (played_other) {
        su_join(from, sizeof from, noted, "saves");
        if (bring_from(from, no_save)) {
            return;
        }
    }
    if (!there) {
        /* (where they were for a while before the setup was in the game) */
        if (beside[0]) {
#ifdef __APPLE__
            size_t n = strlen(beside) - strlen("Data");

            snprintf(from, sizeof from, "%.*sSaves", (int)n, beside);
#else
            su_join(from, sizeof from, beside, "save");
#endif
            if (bring_from(from, no_save)) {
                return;
            }
        }
        su_join(from, sizeof from, in_system, "saves");
        if (bring_from(from, no_save) || bring_from(in_system, no_save_in_system)) {
            return;
        }
        su_mkdirs(saves);
    }
}

/* ---- the folders ---- */
static bool can_write_in(const char *in)
{
    char path[SU_PATH];
    bool ok;

    su_join(path, sizeof path, in, ".ff7-try");
    ok = su_write_file(path, "x", 1);
    su_rmtree(path);
    return ok;
}

/* The game's folder, and those in it that are there. */
static bool can_write(const char *in)
{
    char path[SU_PATH];

    if (!su_mkdirs(in) || !can_write_in(in)) {
        return false;
    }
    su_join(path, sizeof path, in, "saves");
    if (su_is_dir(path) && !can_write_in(path)) {
        return false;
    }
    su_join(path, sizeof path, in, "data");
    return !su_is_dir(path) || can_write_in(path);
}

static void read_note(void)
{
    char path[SU_PATH], *text;
    size_t n = 0;

    noted[0] = 0;
    su_join(path, sizeof path, in_system, NOTE);
    text = su_read_file(path, &n);
    if (text != NULL) {
        while (n != 0 && (text[n - 1] == '\n' || text[n - 1] == '\r')) {
            n--;
        }
        if (n < sizeof noted - 256) {
            memcpy(noted, text, n);
            noted[n] = 0;
        }
        free(text);
    }
}

static void use(const char *in)
{
    if (in != folder) {
        snprintf(folder, sizeof folder, "%s", in);
    }
    su_join(saves, sizeof saves, folder, "saves");
    su_join(data, sizeof data, folder, "data");
}

/* No path that is made in one is ever cut short. */
static bool is_short(const char *path) { return strlen(path) < SU_PATH - 256; }

void setup_begin(const char *beside_, const char *system)
{
    trouble[0] = 0;
    snprintf(beside, sizeof beside, "%s", beside_ != NULL && is_short(beside_) ? beside_ : "");
    snprintf(in_system, sizeof in_system, "%s", system);
    use(beside[0] && can_write(beside) ? beside : in_system);
    if (!setup_is_beside()) {
        su_mkdirs(folder);
    }
    read_note();
    bring_saves();
}

void setup_begin_phone(const char *in)
{
    trouble[0] = beside[0] = in_system[0] = noted[0] = 0;
    use(in);
    folder[0] = saves[0] = 0;           /* the host knows where the saves are */
}

void setup_playing(void)
{
    char path[SU_PATH], text[SU_PATH + 2];

    if (folder[0] == 0 || su_same_place(noted, folder) || !su_mkdirs(in_system)) {
        return;
    }
    snprintf(text, sizeof text, "%s\n", folder);
    su_join(path, sizeof path, in_system, NOTE);
    if (su_write_file(path, text, strlen(text))) {
        snprintf(noted, sizeof noted, "%s", folder);
    }
}

/* ---- the data ---- */
const char *places_other(int n)
{
    const char *all[3] = { noted, in_system, beside };
    int i, k;

    for (i = 0; folder[0] && i < 3; i++) {
        bool again = !all[i][0] || su_same_place(all[i], folder);

        for (k = 0; k < i; k++) {
            again |= all[k][0] && strcmp(all[k], all[i]) == 0;
        }
        if (!again && n-- == 0) {
            return all[i];
        }
    }
    return NULL;
}

static bool no_data(const char *name)
{
    size_t n = strlen(name);

    return name[0] == '.' || strcmp(name, PLACES_WANTED) == 0 || (n > 4 && strcmp(name + n - 4, ".new") == 0);
}

static void beside_data(const char *with, char out[SU_PATH]) { snprintf(out, SU_PATH, "%s%s", data, with); }

void places_tidy_data(void)
{
    char path[SU_PATH + 8];

    beside_data(".new", path);
    su_rmtree(path);
    beside_data(".old", path);
    if (su_exists(data)) {
        su_rmtree(path);
    } else if (su_exists(path)) {
        su_rename(path, data);          /* it was cut off between the two */
    }
}

void places_new_data(char out[SU_PATH]) { beside_data(".new", out); }

bool places_put_data(char *error, size_t bytes)
{
    char made[SU_PATH], old[SU_PATH];

    beside_data(".new", made);
    beside_data(".old", old);
    su_rmtree(old);
    if ((su_exists(data) && !su_rename(data, old)) || !su_rename(made, data)) {
        su_err(error, bytes, "The game's data could not be put into %s.", data);
        places_tidy_data();
        return false;
    }
    su_rmtree(old);
    return true;
}

bool places_take_data(const char *from, void (*progress)(void *, double), void *ctx, volatile int *cancel, char *error, size_t bytes)
{
    char made[SU_PATH];
    Copy c = { .leave = no_data, .progress = progress, .ctx = ctx, .cancel = cancel };

    beside_data(".new", made);
    if (!copy_folder(from, made, &c)) {
        su_err(error, bytes, "The game's data could not be copied from %s. Is there room left?", from);
        return false;
    }
    return places_put_data(error, bytes);
}
