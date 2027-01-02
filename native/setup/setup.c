/* setup.c: the player's discs checked, and the game's data made of them (setup.h). */
#include "setup.h"

#include <stdlib.h>
#include <string.h>

#include "convert/fc.h"
#include "files.h"
#include "places.h"
#include "sums.h"

enum { PART = 1 << 20, LIST = 1 << 16 };

#define PC_CONTENT_MD5 "4b62796e70af16b15b3897c9630f457d"       /* fc_pc_md5 of the PC's install disc */
#define STAMP "setup.txt"
#define MARK "unverified.txt"

/* ---- the player's files ---- */

static const struct { const char *name, *title, *adds, *md5, *program; } k_file[SETUP_FILES] = {
    { "Final Fantasy VII for the PC (1998), install disc", "Final Fantasy VII for the PC (1998): install disc",
      "Needed (.iso): the game itself.", "a38f7d7db1579126b6de2a6596a92bbc", NULL },
    { "Final Fantasy VII (USA) (Disc 1)", "Final Fantasy VII for the PlayStation (USA): disc 1",
      "Needed (.bin): the music, the sound, the uncensored script and the first films.", "cce4e76d020b47847fe8e2f81ff613db", "SCUS_941.63" },
    { "Final Fantasy VII (USA) (Disc 2)", "Final Fantasy VII for the PlayStation (USA): disc 2",
      "Needed (.bin): its films.", "ccf63cd314d3e79878323199eb09d7dd", "SCUS_941.64" },
    { "Final Fantasy VII (USA) (Disc 3)", "Final Fantasy VII for the PlayStation (USA): disc 3",
      "Needed (.bin): its films.", "eac916b42d5c24f951c8dec2f13a63de", "SCUS_941.65" },
    { "Final Fantasy VII International (Japan) (Disc 1)", "Final Fantasy VII International (Japan): disc 1",
      "If you have it (.bin): adds Japanese, which the pause menu switches to.", "d87de4eaed7710a10774854e34c2e277", "SLPS_010.57" },
};

const char *setup_file_title(int file) { return k_file[file].title; }
const char *setup_file_adds(int file) { return k_file[file].adds; }
const char *setup_file_md5(int file) { return k_file[file].md5; }
bool setup_file_needed(int file) { return file != SETUP_JAPAN; }

/* The MD5 of a whole file; false: it cannot be read, or this was cancelled. */
static bool md5_of_file(const char *path, char hex[33], void (*progress)(void *, double), void *ctx, volatile int *cancel)
{
    uint64_t size = su_file_size(path), at = 0;
    FILE *f = su_fopen(path, "rb");
    uint8_t *buf = malloc(PART), sum[16];
    su_md5 m;
    size_t n;
    bool ok = f != NULL && buf != NULL && size != 0;

    su_md5_init(&m);
    while (ok && (n = fread(buf, 1, PART, f)) > 0) {
        su_md5_update(&m, buf, n);
        at += n;
        if (progress != NULL) {
            progress(ctx, (double)at / (double)size);
        }
        ok = cancel == NULL || !*cancel;
    }
    ok = ok && at == size;
    if (f != NULL) {
        fclose(f);
    }
    free(buf);
    su_md5_final(&m, sum);
    su_md5_hex(sum, hex);
    return ok;
}

int setup_file_of(const char *path)
{
    char is[64];
    int file;

    if (!fc_psx_program(path, is, sizeof is)) {
        return fc_is_pc(path) ? SETUP_PC : -1;
    }
    for (file = 0; file < SETUP_FILES; file++) {
        if (k_file[file].program != NULL && strcmp(is, k_file[file].program) == 0) {
            return file;
        }
    }
    return -1;
}

/* What a file that is no plain image of a disc is, when that can be told. */
static const char *other_kind(const char *path)
{
    static const struct { const char *is; size_t n; bool archive; } kind[] = {
        { "CISO", 4, false }, { "ZISO", 4, false }, { "MComprHD", 8, false }, { "ECM", 4, false }, { "\0PBP", 4, false },
        { "PK\3\4", 4, true }, { "7z\xbc\xaf", 4, true }, { "Rar!", 4, true }
    };
    uint8_t head[64] = { 0 };
    FILE *f = su_fopen(path, "rb");
    size_t n = f != NULL ? fread(head, 1, sizeof head - 1, f) : 0, i;

    if (f != NULL) {
        fclose(f);
    }
    for (i = 0; i < sizeof kind / sizeof kind[0]; i++) {
        if (n > 8 && memcmp(head, kind[i].is, kind[i].n) == 0) {
            return kind[i].archive ? "This is an archive. Unpack it and choose the disc image in it."
                                   : "This is a compressed disc image. Expand it to a .bin or .iso with the tool that made it, and "
                                     "choose that.";
        }
    }
    if (su_file_size(path) < 1 << 20 && strstr((char *)head, "FILE") != NULL && strstr((char *)head, "BINARY") != NULL) {
        return "This only says what is on the disc. Choose the .bin beside it.";
    }
    return NULL;
}

bool setup_check(const char *path, int file, SetupCheck *out, void (*progress)(void *, double), void *ctx, volatile int *cancel)
{
    char is[64] = "", pc[33];
    const char *kind;
    int other;

    memset(out, 0, sizeof *out);
    if (!md5_of_file(path, out->md5, progress, ctx, cancel)) {
        out->md5[0] = 0;
        snprintf(out->note, sizeof out->note, "%s", cancel != NULL && *cancel ? "Not checked." : "The file could not be read.");
        return false;
    }
    if (strcmp(out->md5, k_file[file].md5) == 0) {
        return out->ok = true;
    }
    if ((kind = other_kind(path)) != NULL) {
        snprintf(out->note, sizeof out->note, "%s", kind);
        return false;
    }
    other = setup_file_of(path);
    if (file == SETUP_PC && other == SETUP_PC && fc_pc_md5(path, pc, cancel) && strcmp(pc, PC_CONTENT_MD5) == 0) {
        snprintf(out->note, sizeof out->note, "It is another image of the same disc, with the same game on it.");
        return out->ok = true;
    }
    if (other >= 0 && other != file) {
        snprintf(out->note, sizeof out->note, "This is %s, which has a place of its own.", k_file[other].name);
    } else if (other == SETUP_PC) {
        snprintf(out->note, sizeof out->note, "This is an install disc of the PC game, but another release of it, or damaged.");
        out->may = true;
    } else if (other >= 0) {
        snprintf(out->note, sizeof out->note, "This is the right disc, but the image is damaged or was changed.");
        out->may = true;
    } else if (fc_psx_program(path, is, sizeof is)) {
        out->may = file != SETUP_PC;
        if (strcmp(is, "SLPS_010.58") == 0 || strcmp(is, "SLPS_010.59") == 0) {
            snprintf(out->note, sizeof out->note, "This is another disc of Final Fantasy VII International; disc 1 is the one needed.");
        } else {
            snprintf(out->note, sizeof out->note, "This is another PlayStation disc (%s).", is);
        }
    } else {
        snprintf(out->note, sizeof out->note, "This is not %s.", k_file[file].name);
    }
    return false;
}

void setup_check_text(int file, const char *name, const SetupCheck *check, char *out, size_t bytes)
{
    snprintf(out, bytes, "Expected MD5     %s\nYour file's MD5  %s\n%s %s %s%s%s%s", k_file[file].md5,
             check->md5[0] ? check->md5 : "unknown", check->ok ? "\xE2\x9C\x93" : "\xE2\x9C\x97", name,
             check->ok ? "matches" : setup_file_needed(file) || check->may ? "does not match" : "does not match and is left out",
             check->note[0] ? ". " : "", check->note, check->may ? " You can try it anyway." : "");
}

/* ---- what is there ----
 * The stamp is written last: which data it is, then a line for each file, its size and its name. The data is a gigabyte and a
 * half, so at a start only the sizes are looked at; its bytes were compared with sums.h as they were written. */

typedef struct Found {
    bool stamped;                       /* there is a stamp, of whatever version */
    bool ready;                         /* it is whole, and this version's */
    bool japanese;                      /* ... with the Japanese texts */
    bool unverified;                    /* ... but not as expected: the player wanted it all the same */
} Found;

static Found own;                       /* setup_look's */
static char other_data[SU_PATH];        /* another copy's data that is to be taken, "" */
static bool wanted, differs;

static const char *stamp_head(bool japanese, char out[160])
{
    snprintf(out, 160, "ff7 1\ndata " SETUP_DATA_MD5 "\njapanese %s\n", japanese ? SETUP_JAPANESE_MD5 : "no");
    return out;
}

/* A file of the data, by its name with '/' between. */
static void file_in(const char *folder, const char *name, char *out, size_t bytes)
{
    size_t at = strlen(folder);

    su_join(out, bytes, folder, name);
    for (; out[at] != 0; at++) {
        if (out[at] == '/') {
            out[at] = SU_SEP;
        }
    }
}

/* Every file that the stamp's lines name is there, as large as they say. */
static bool all_there(const char *folder, char *line)
{
    char *end, *name, path[SU_PATH];
    unsigned long long size;
    int files = 0;

    for (; *line != 0; line = end + 1, files++) {
        end = strchr(line, '\n');
        if (end == NULL) {
            return false;
        }
        *end = 0;
        size = strtoull(line, &name, 10);
        if (*name != ' ' || name[1] == 0 || size == 0) {
            return false;
        }
        file_in(folder, name + 1, path, sizeof path);
        if (su_file_size(path) != size) {
            return false;
        }
    }
    return files != 0;
}

/* The stamp of a folder, with a 0 at its end: free() it. NULL: it has none. */
static char *read_stamp(const char *folder)
{
    char path[SU_PATH], *text, *whole;
    size_t n = 0;

    su_join(path, sizeof path, folder, STAMP);
    text = su_file_size(path) < LIST ? su_read_file(path, &n) : NULL;
    whole = text != NULL ? realloc(text, n + 1) : NULL;
    if (whole == NULL) {
        free(text);
        return NULL;
    }
    whole[n] = 0;
    return whole;
}

static Found examine(const char *folder)
{
    char *stamp = read_stamp(folder), head[160];
    Found f = { .stamped = stamp != NULL };
    int japanese;

    for (japanese = 0; stamp != NULL && japanese < 2; japanese++) {
        size_t n = strlen(stamp_head(japanese, head));

        if (strncmp(stamp, head, n) == 0) {
            f.unverified = strstr(stamp + n, " " MARK "\n") != NULL;
            f.ready = all_there(folder, stamp + n);
            f.japanese = f.ready && japanese;
            break;
        }
    }
    free(stamp);
    return f;
}

static void wanted_path(char path[SU_PATH]) { setup_data_path(PLACES_WANTED, path, SU_PATH); }

int setup_look(void)
{
    char path[SU_PATH];
    const char *other;
    int i;

    if (setup_trouble() != NULL) {
        return SETUP_STUCK;
    }
    places_tidy_data();
    other_data[0] = 0;
    own = examine(setup_data());
    wanted_path(path);
    wanted = own.ready && !setup_has_all() && su_exists(path);
    if (own.ready) {
        return wanted ? SETUP_ASK : SETUP_READY;
    }
    for (i = 0; (other = places_other(i)) != NULL; i++) {
        su_join(path, sizeof path, other, "data");
        if (examine(path).ready) {
            snprintf(other_data, sizeof other_data, "%s", path);
            return SETUP_RENEW;
        }
    }
    return SETUP_ASK;
}

bool setup_has(int file) { return own.ready && !own.unverified && (file != SETUP_JAPAN || own.japanese); }
bool setup_has_all(void) { return setup_has(SETUP_JAPAN); }
bool setup_asked_for(void) { return wanted; }

bool setup_can_go(const SetupChoice *choice)
{
    bool any = false;
    int file;

    for (file = 0; file < SETUP_FILES; file++) {
        bool good = choice->chosen[file] && (choice->check[file].ok || choice->check[file].may);

        if (choice->checking[file] || (setup_file_needed(file) && !good && !setup_has(file))) {
            return false;
        }
        any |= good && !setup_has(file);
    }
    return any;
}

bool setup_takes(const SetupChoice *choice, int file)
{
    return choice->chosen[file] && (choice->check[file].ok || (choice->check[file].may && choice->anyway[file]));
}

bool setup_any_anyway(const SetupChoice *choice)
{
    int file;

    for (file = 0; file < SETUP_FILES; file++) {
        if (setup_takes(choice, file) && !choice->check[file].ok) {
            return true;
        }
    }
    return false;
}

static bool in_doubt(const SetupChoice *choice, int n, int file)
{
    return setup_file_needed(file) == (n == 0) && choice->chosen[file] && !choice->check[file].ok && choice->check[file].may;
}

bool setup_doubt(const SetupChoice *choice, int n, SetupDoubt *out)
{
    char names[600] = "";
    size_t at = 0;
    int file, files = 0;

    for (file = 0; file < SETUP_FILES; file++) {
        if (in_doubt(choice, n, file)) {
            at += (size_t)snprintf(names + at, sizeof names - at, "%s\n", k_file[file].title);
            files++;
        }
    }
    out->title = files > 1 ? "These files do not match" : "This file does not match";
    out->yes = n == 0 ? SETUP_ANYWAY : "Use It Anyway";
    out->no = n == 0 || setup_asked_for() ? "Cancel" : "Leave It Out";
    snprintf(out->text, sizeof out->text, "%s\nThe MD5 is not the expected one. You can try anyway: the setup may stop, or the game may "
             "have faults. If it does, Add files in the pause menu lets you choose other images.", names);
    return files != 0;
}

bool setup_answer(SetupChoice *choice, int n, bool yes)
{
    int file;

    for (file = 0; file < SETUP_FILES; file++) {
        if (in_doubt(choice, n, file)) {
            choice->anyway[file] = yes;
        }
    }
    return yes || (n != 0 && !setup_asked_for());
}

bool setup_want_files(void)
{
    char path[SU_PATH];

    wanted_path(path);
    return su_write_file(path, "The next start asks for more files.\n", 36);
}

void setup_want_no_files(void)
{
    char path[SU_PATH];

    wanted_path(path);
    su_rmtree(path);
    wanted = false;
}

/* ---- the work ---- */
typedef struct Job {
    SetupProgress progress;
    void *ctx;
    volatile int *cancel;
    char *error;
    size_t bytes;
    char into[SU_PATH];                 /* the folder that the files go in */
    char *list;                         /* the stamp's lines */
    size_t listed;
    FILE *f;                            /* the file being written, */
    char path[SU_PATH];                 /* its path, */
    uint64_t left;                      /* and how much of it is to come */
    su_md5 data, japanese, *sum;        /* the sums of both kinds, and the one it counts in */
    bool anyway;                        /* other sums will do */
    char sum_was[33];                   /* the one that was another */
    const char *sum_expected;
} Job;

static void further(void *ctx, double f)
{
    Job *job = ctx;

    if (job->progress != NULL) {
        job->progress(job->ctx, f, NULL);
    }
}

static void said(void *ctx, double f, const char *what)
{
    Job *job = ctx;

    if (job->progress != NULL) {
        job->progress(job->ctx, f, what);
    }
}

static bool cancelled(const Job *job) { return job->cancel != NULL && *job->cancel; }

static int cannot_write(Job *job)
{
    su_err(job->error, job->bytes, "%s cannot be written. Is there room left?", job->path);
    return 0;
}

static int put_begin(void *ctx, const char *name, uint64_t size)
{
    Job *job = ctx;
    char *end;
    int n;

    job->sum = fc_is_japanese(name) ? &job->japanese : &job->data;
    su_md5_update(job->sum, name, strlen(name) + 1);
    n = snprintf(job->list + job->listed, LIST - job->listed, "%llu %s\n", (unsigned long long)size, name);
    if (n < 0 || (size_t)n >= LIST - job->listed) {
        su_err(job->error, job->bytes, "There are too many files.");
        return 0;
    }
    job->listed += (size_t)n;
    job->left = size;
    file_in(job->into, name, job->path, sizeof job->path);
    end = strrchr(job->path, SU_SEP);
    *end = 0;
    n = su_mkdirs(job->path);
    *end = SU_SEP;
    job->f = n ? su_fopen(job->path, "wb") : NULL;
    return job->f != NULL ? 1 : cannot_write(job);
}

static int put_write(void *ctx, const void *p, size_t n)
{
    Job *job = ctx;

    su_md5_update(job->sum, p, n);
    job->left -= n;
    return fwrite(p, 1, n, job->f) == n ? 1 : cannot_write(job);
}

static int put_end(void *ctx)
{
    Job *job = ctx;
    FILE *f = job->f;

    job->f = NULL;
    return fclose(f) == 0 && job->left == 0 ? 1 : cannot_write(job);
}

static bool sum_is(Job *job, su_md5 *sum, const char *md5)
{
    uint8_t d[16];
    char hex[33];

    su_md5_final(sum, d);
    su_md5_hex(d, hex);
    if (strcmp(hex, md5) != 0) {
        memcpy(job->sum_was, hex, sizeof hex);
        job->sum_expected = md5;
        su_err(job->error, job->bytes, "The data is not as expected (MD5 %s, not %s). Please report this if all of your files matched. You can "
               "also continue with the data as it is.", hex, md5);
        return false;
    }
    return true;
}

/* The mark of data with another sum: a file of the data like the others, so that a copy of it has it too. */
static bool mark(Job *job)
{
    char text[200];

    snprintf(text, sizeof text, "The player chose to continue although the data is not as expected.\nMD5       %s\nExpected  %s\n",
             job->sum_was, job->sum_expected);
    job->error[0] = 0;
    return put_begin(job, MARK, strlen(text)) && put_write(job, text, strlen(text)) && put_end(job);
}

static bool room_for(Job *job, uint64_t bytes)
{
    uint64_t there = su_free_space(job->into);

    if (there == 0 || there >= bytes) {
        return true;
    }
    su_err(job->error, job->bytes, "There is not enough room: %lu MB are needed, and %lu MB are free.",
           (unsigned long)(bytes >> 20), (unsigned long)(there >> 20));
    return false;
}

/* The files are written into job->into, and their sums compared. */
static bool convert(Job *job, FcJob *fc, bool data, bool japanese)
{
    bool ok;

    fc->out = (FcOut){ job, put_begin, put_write, put_end };
    fc->progress = said;
    fc->ctx = job;
    fc->cancel = job->cancel;
    su_md5_init(&job->data);
    su_md5_init(&job->japanese);
    ok = fc_convert(fc);
    if (job->f != NULL) {
        fclose(job->f);
        job->f = NULL;
    }
    if (!ok) {
        if (job->error[0] == 0) {
            su_err(job->error, job->bytes, "%s", fc->error);
        }
        return false;
    }
    if (cancelled(job)) {
        return false;
    }
    if ((!data || sum_is(job, &job->data, SETUP_DATA_MD5)) && (!japanese || sum_is(job, &job->japanese, SETUP_JAPANESE_MD5))) {
        return true;
    }
    differs = !job->anyway;
    return job->anyway && mark(job);
}

static bool write_stamp(Job *job, const char *folder, bool japanese)
{
    char head[160], made[SU_PATH];
    size_t n = strlen(stamp_head(japanese, head));

    su_join(made, sizeof made, folder, STAMP ".new");
    su_join(job->path, sizeof job->path, folder, STAMP);
    memmove(job->list + n, job->list, job->listed);
    memcpy(job->list, head, n);
    return su_write_file(made, job->list, job->listed + n) && su_rename(made, job->path) ? true : cannot_write(job);
}

/* All of it, in a folder beside the data's, which it takes the place of when it is whole. */
static bool make_all(Job *job, const char *const *files)
{
    bool japanese = files[SETUP_JAPAN] != NULL && files[SETUP_JAPAN][0];
    FcJob fc = { .data = NULL };
    int file;

    for (file = 0; file < SETUP_FILES; file++) {
        fc.file[file] = files[file];
        if (setup_file_needed(file) && (files[file] == NULL || !files[file][0])) {
            su_err(job->error, job->bytes, "%s has to be chosen.", k_file[file].name);
            return false;
        }
    }
    places_new_data(job->into);
    su_rmtree(job->into);
    if (!su_mkdirs(job->into)) {
        su_err(job->error, job->bytes, "The folder %s cannot be made.", job->into);
        return false;
    }
    return room_for(job, fc_size(japanese) + (50u << 20)) && convert(job, &fc, true, japanese)
        && write_stamp(job, job->into, japanese) && places_put_data(job->error, job->bytes);
}

/* The Japanese texts to the data that is there. Until the new stamp is in its place the old one holds, which knows nothing of
 * them. */
static bool add_japanese(Job *job, const char *disc)
{
    FcJob fc = { .data = setup_data() };
    char head[160], *stamp = read_stamp(setup_data());
    size_t n = strlen(stamp_head(false, head));

    fc.file[FC_JAPAN] = disc;
    snprintf(job->into, sizeof job->into, "%s", setup_data());
    if (stamp == NULL || strlen(stamp) < n) {
        free(stamp);
        su_err(job->error, job->bytes, "%s cannot be read.", setup_data());
        return false;
    }
    job->listed = strlen(stamp + n);
    memcpy(job->list, stamp + n, job->listed);
    free(stamp);
    if (room_for(job, FC_JAPANESE_SIZE + (10u << 20)) && convert(job, &fc, false, true) && write_stamp(job, setup_data(), true)) {
        setup_want_no_files();
        return true;
    }
    for (n = 0; n < 3; n++) {
        file_in(setup_data(), n == 0 ? "ja" : n == 1 ? "psx/snow" : MARK, job->path, sizeof job->path);
        su_rmtree(job->path);
    }
    return false;
}

bool setup_differs(void) { return differs; }

bool setup_work(const char *const files[SETUP_FILES], bool anyway, SetupProgress progress, void *ctx, volatile int *cancel,
                char *error, size_t bytes)
{
    Job *job = calloc(1, sizeof *job);
    bool ok = job != NULL && (job->list = calloc(1, LIST + 160)) != NULL;

    error[0] = 0;
    differs = false;
    if (!ok) {
        su_err(error, bytes, "There is not enough memory.");
        free(job);
        return false;
    }
    job->anyway = anyway;
    job->progress = progress;
    job->ctx = ctx;
    job->cancel = cancel;
    job->error = error;
    job->bytes = bytes;
    if (files == NULL) {
        said(job, 0, "Copying the game's data from the version played last");
        ok = other_data[0] && places_take_data(other_data, further, job, cancel, error, bytes);
    } else if (own.ready && !own.unverified) {
        ok = files[SETUP_JAPAN] != NULL && files[SETUP_JAPAN][0] && add_japanese(job, files[SETUP_JAPAN]);
    } else {
        ok = make_all(job, files);
    }
    if (ok) {
        own = examine(setup_data());
        ok = own.ready;
        if (!ok) {
            su_err(error, bytes, "The data in %s is not as it was written. Is the disk in order?", setup_data());
        }
    }
    if (!ok) {
        bool stopped = cancelled(job);

        places_tidy_data();
        if (stopped) {
            error[0] = 0;
        } else if (error[0] == 0) {
            su_err(error, bytes, "It could not be done.");
        }
    } else if (progress != NULL) {
        progress(ctx, 1, NULL);
    }
    free(job->list);
    free(job);
    return ok;
}

/* ---- what the screens say ---- */
const char *setup_ask_title(void) { return setup_asked_for() ? SETUP_ADD_TITLE : SETUP_ASK_TITLE; }

const char *setup_ask_text(void)
{
    return setup_asked_for() ? own.unverified ? SETUP_ANEW_TEXT : SETUP_ADD_TEXT : own.stamped && !own.ready ? SETUP_LOST_TEXT : SETUP_ASK_TEXT;
}

const char *setup_more_text(void)
{
    return own.unverified ? "The game's data is not as expected. If something is wrong in the game, Add files in the pause menu lets you choose "
                            "other images."
         : !setup_has_all() ? "Add files in the pause menu asks for the Japanese disc, if you want to add it later." : "";
}

void setup_saves_text(char *out, size_t bytes)
{
    if (setup_folder()[0] == 0) {
        snprintf(out, bytes, "Your saved games and the game's data are inside the app: deleting the app deletes them. Updates keep them.");
    } else if (setup_is_beside()) {
        snprintf(out, bytes, "Your saved games are in %s. Deleting the game's folder deletes them and the game's data, so keep a copy "
#ifdef __APPLE__
                 "of \"" SETUP_GAME " Data\" if you do.", setup_saves());
#else
                 "of \"saves\" if you do.", setup_saves());
#endif
    } else {
        snprintf(out, bytes, "The game's own folder cannot be written, so your saved games are in %s. Once the game is in a folder that can "
                 "be, they are copied there.", setup_saves());
    }
}
