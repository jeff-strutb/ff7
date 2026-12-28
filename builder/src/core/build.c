/* build.c: checking what the player provides and making the build.
 *
 * What the builder ships is the game packed for each system (build.sh), compiled without any of its data. A build
 * is a copy of that with the data put in:
 *
 *   Mac      Final Fantasy VII.app     Contents/Resources/data, the whole sealed anew
 *   iPhone   Final Fantasy VII.ipa     data in the app, which is signed with the player's Xcode signing when this
 *                                      Mac has it (rb_ios_signing), else not
 *   Windows  Final Fantasy VII\        data beside ff7.exe
 *   Linux    Final Fantasy VII/        data beside ff7
 *   Android  Final Fantasy VII.apk     assets/data, signed with the player's own key (apk.c)
 *
 * The data is made here, by the converter in convert/, the same files for every system. From the same discs they are
 * always the same bytes, so their sum is known (data_md5.h, by build.sh) and nothing else is ever put in place.
 *
 * The build is made in a hidden folder at its destination and moved into place when it is whole; an earlier build
 * is replaced only when it carries this builder's marker. The player's saves are in the folder save of a Windows or
 * a Linux build, and go over into the new one; a Mac's are beside the app, which is all that is replaced there. */
#include <stdlib.h>
#include <string.h>
#include "rb_int.h"
#include "fc.h"
#include "data_md5.h"

#ifdef __APPLE__
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>
extern char **environ;
#endif

#define MARKER ".final-fantasy-vii-builder"
#define APK_MARKER "assets/final-fantasy-vii-builder"       /* (Android's tools leave names with a dot out) */
#define IOS_APP "Payload/" RB_GAME ".app"
#define PROGRAM "ff7"
#define SAVES "save"                    /* (native/platform/host) */
#define PC_CONTENT_MD5 "4b62796e70af16b15b3897c9630f457d"   /* fc_pc_md5 of the PC's install disc */

#if defined(__APPLE__)
enum { HERE = RB_MACOS };
#elif defined(_WIN32)
enum { HERE = RB_WINDOWS };
#elif defined(__aarch64__)
enum { HERE = RB_LINUX_ARM };
#else
enum { HERE = RB_LINUX };
#endif

static const struct { const char *name, *title, *md5, *program; } k_file[RB_FILES] = {
    { "Final Fantasy VII for the PC (1998), install disc", "Final Fantasy VII for the PC (1998): install disc",
      "a38f7d7db1579126b6de2a6596a92bbc", NULL },
    { "Final Fantasy VII (USA) (Disc 1)", "Final Fantasy VII for the PlayStation (USA): disc 1",
      "cce4e76d020b47847fe8e2f81ff613db", "SCUS_941.63" },
    { "Final Fantasy VII (USA) (Disc 2)", "Final Fantasy VII for the PlayStation (USA): disc 2",
      "ccf63cd314d3e79878323199eb09d7dd", "SCUS_941.64" },
    { "Final Fantasy VII (USA) (Disc 3)", "Final Fantasy VII for the PlayStation (USA): disc 3",
      "eac916b42d5c24f951c8dec2f13a63de", "SCUS_941.65" },
    { "Final Fantasy VII International (Japan) (Disc 1)", "Final Fantasy VII International (Japan): disc 1",
      "d87de4eaed7710a10774854e34c2e277", "SLPS_010.57" },
};

static const struct { const char *name, *arg, *dir, *ext; } k_target[RB_TARGETS] = {
    { "Mac", "mac", "mac", ".app" },
    { "iPhone and iPad", "ios", "ios", ".ipa" },
    { "Windows", "windows", "windows", "" },
    { "Linux (x86-64)", "linux-x86_64", "linux-x86_64", " (x86-64)" },
    { "Linux (ARM)", "linux-arm64", "linux-aarch64", " (ARM)" },
    { "Android (ARM)", "android-arm64", "android-arm64.apk", ".apk" },
    { "Android (x86-64)", "android-x86_64", "android-x86_64.apk", " (x86-64).apk" },
};

const char *rb_file_name(int f) { return k_file[f].name; }
const char *rb_file_title(int f) { return k_file[f].title; }
const char *rb_file_md5(int f) { return k_file[f].md5; }
int rb_file_needed(int f) { return f != RB_JAPAN; }
const char *rb_target_name(int t) { return k_target[t].name; }
const char *rb_target_arg_of(int t) { return k_target[t].arg; }
int rb_runs_here(int t) { return t == (int)HERE; }
int rb_is_android(int t) { return t == RB_ANDROID || t == RB_ANDROID_X86; }

static int is_linux(int t) { return t == RB_LINUX || t == RB_LINUX_ARM; }

int rb_targets(int out[RB_TARGETS])
{
    int n = 0;
    out[n++] = HERE;
    if ((int)HERE == RB_MACOS)
        out[n++] = RB_IOS;
    if (is_linux(HERE))
        out[n++] = (int)HERE == RB_LINUX ? RB_LINUX_ARM : RB_LINUX;
    out[n++] = RB_ANDROID;
    out[n++] = RB_ANDROID_X86;
    return n;
}

int rb_target_arg(const char *s)
{
    int t[RB_TARGETS], n = rb_targets(t);
    if (is_linux(HERE) && !strcmp(s, "linux"))
        return HERE;
    if (!strcmp(s, "android"))
        return RB_ANDROID;
    for (int i = 0; i < n; i++)
        if (!strcmp(s, k_target[t[i]].arg))
            return t[i];
    return -1;
}

const char *rb_output_name(int t)
{
    static char buf[RB_TARGETS][64];
    snprintf(buf[t], sizeof buf[t], "%s%s", RB_GAME, is_linux(t) && rb_runs_here(t) ? "" : k_target[t].ext);
    return buf[t];
}

void rb_output_path(const rb_job *job, char *out, size_t n)
{
    char dest[2048];
    rb_abspath(dest, sizeof dest, job->dest_dir);
    rb_join(out, n, dest, rb_output_name(job->target));
}

void rb_program_path(const rb_job *job, char *out, size_t n)
{
    char root[2048];
    rb_output_path(job, root, sizeof root);
    rb_join(out, n, root, job->target == RB_MACOS ? "Contents/MacOS/" PROGRAM : job->target == RB_WINDOWS ? PROGRAM ".exe" : PROGRAM);
}

/* ---- the discs ---- */

/* the MD5 of a whole file; 0: it cannot be read, or this was cancelled */
static int hash_file(const char *path, char hex[33], void (*progress)(void *, double), void *ctx, volatile int *cancel)
{
    enum { PART = 4 << 20 };
    uint64_t size = rb_file_size(path), at = 0;
    FILE *f = rb_fopen(path, "rb");
    uint8_t *buf = malloc(PART), d[16];
    size_t n;
    rb_md5 m;
    int ok = f && buf && size;

    rb_md5_init(&m);
    while (ok && (n = fread(buf, 1, PART, f)) > 0) {
        rb_md5_update(&m, buf, n);
        at += n;
        if (progress)
            progress(ctx, (double)at / (double)size);
        ok = !cancel || !*cancel;
    }
    ok = ok && at == size;
    if (f)
        fclose(f);
    free(buf);
    rb_md5_final(&m, d);
    rb_md5_hex(d, hex);
    return ok;
}

/* what a file that is no plain image of a disc is, when that can be told */
static const char *other_kind(const char *path)
{
    static const struct { const char *is; size_t n; int archive; } kind[] = {
        { "CISO", 4, 0 }, { "ZISO", 4, 0 }, { "MComprHD", 8, 0 }, { "ECM", 4, 0 }, { "\0PBP", 4, 0 },
        { "PK\3\4", 4, 1 }, { "7z\xbc\xaf", 4, 1 }, { "Rar!", 4, 1 } };
    uint8_t head[64] = { 0 };
    FILE *f = rb_fopen(path, "rb");
    size_t n = f ? fread(head, 1, sizeof head - 1, f) : 0;
    if (f)
        fclose(f);
    for (size_t i = 0; i < sizeof kind / sizeof kind[0]; i++)
        if (n > 8 && !memcmp(head, kind[i].is, kind[i].n))
            return kind[i].archive ? "This is an archive. Unpack it and choose the disc image in it."
                                   : "This is a compressed disc image. Expand it to a .bin or .iso with the tool that made it, and "
                                     "choose that.";
    if (rb_file_size(path) < 1 << 20 && strstr((char *)head, "FILE") && strstr((char *)head, "BINARY"))
        return "This only says what is on the disc. Choose the .bin beside it.";
    return NULL;
}

int rb_file_of(const char *path)
{
    char is[64];
    if (fc_psx_program(path, is, sizeof is)) {
        for (int f = 0; f < RB_FILES; f++)
            if (k_file[f].program && !strcmp(is, k_file[f].program))
                return f;
        return -1;
    }
    return fc_is_pc(path) ? RB_PC : -1;
}

int rb_check_file(const char *path, int file, rb_check *out, void (*progress)(void *, double), void *ctx, volatile int *cancel)
{
    char is[64] = "", pc[33];
    const char *kind;
    int f;

    memset(out, 0, sizeof *out);
    if (!hash_file(path, out->md5, progress, ctx, cancel)) {
        out->md5[0] = 0;
        snprintf(out->note, sizeof out->note, "%s", cancel && *cancel ? "Not checked." : "The file could not be read.");
        return 0;
    }
    if (!strcmp(out->md5, k_file[file].md5))
        return out->ok = 1;
    if ((kind = other_kind(path)) != NULL) {
        snprintf(out->note, sizeof out->note, "%s", kind);
        return 0;
    }
    f = rb_file_of(path);
    if (file == RB_PC && f == RB_PC && fc_pc_md5(path, pc, cancel) && !strcmp(pc, PC_CONTENT_MD5)) {
        snprintf(out->note, sizeof out->note, "It is another image of the same disc, with the same game on it.");
        return out->ok = 1;
    }
    if (f >= 0 && f != file)
        snprintf(out->note, sizeof out->note, "This is %s, which has a place of its own.", k_file[f].name);
    else if (f == RB_PC)
        snprintf(out->note, sizeof out->note, "This is an install disc of the PC game, but another release of it, or damaged.");
    else if (f >= 0)
        snprintf(out->note, sizeof out->note, "This is the right disc, but the image is damaged or was changed.");
    else if (fc_psx_program(path, is, sizeof is))
        snprintf(out->note, sizeof out->note, !strcmp(is, "SLPS_010.58") || !strcmp(is, "SLPS_010.59")
                 ? "This is another disc of Final Fantasy VII International; disc 1 is the one needed."
                 : "This is another PlayStation disc (%s).", is);
    else
        snprintf(out->note, sizeof out->note, "This is not %s.", k_file[file].name);
    return 0;
}

/* ---- the system's programs (a Mac's codesign, the signing script) ---- */

/* a piece of what the builder ships */
static void shipped(const char *name, char *out, size_t n)
{
    char dir[2048];
    rb_host_game(dir, sizeof dir);
    rb_join(out, n, dir, name);
}

#ifdef __APPLE__
/* a program, waited for: its exit status (-1 when it could not start); what it says to out (n bytes) */
static int run(const char *const argv[], char *out, size_t n)
{
    pid_t pid;
    int st = 0, fd[2], started;
    size_t got = 0;
    char rest[512];
    ssize_t r;
    posix_spawn_file_actions_t fa;

    out[0] = 0;
    if (pipe(fd) != 0)
        return -1;
    posix_spawn_file_actions_init(&fa);
    posix_spawn_file_actions_adddup2(&fa, fd[1], 1);
    posix_spawn_file_actions_adddup2(&fa, fd[1], 2);
    posix_spawn_file_actions_addclose(&fa, fd[0]);
    started = posix_spawn(&pid, argv[0], &fa, NULL, (char *const *)argv, environ) == 0;
    posix_spawn_file_actions_destroy(&fa);
    close(fd[1]);
    while (started && (r = got + 1 < n ? read(fd[0], out + got, n - 1 - got) : read(fd[0], rest, sizeof rest)) > 0)
        if (got + 1 < n)
            got += (size_t)r;
    out[got] = 0;
    close(fd[0]);
    if (!started)
        return -1;
    waitpid(pid, &st, 0);
    return WIFEXITED(st) ? WEXITSTATUS(st) : -1;
}

static int ios_sign(const char *verb, const char *app, char *out, size_t n)
{
    char sh[2048];
    const char *argv[] = { "/bin/sh", sh, verb, "finalfantasyvii", app, NULL };
    shipped("ios_sign.sh", sh, sizeof sh);
    return run(argv, out, n) == 0;
}
#endif

int rb_ios_signing(char *desc, size_t n)
{
#ifdef __APPLE__
    char line[2048];
    if (!ios_sign("check", NULL, line, sizeof line) || !line[0])
        return 0;
    line[strcspn(line, "\t\n")] = 0;                    /* the certificate's name */
    snprintf(desc, n, "%s", line);
    return 1;
#else
    (void)desc, (void)n;
    return 0;
#endif
}

/* ---- the output ---- */

int rb_output_exists(const rb_job *job, int *ours)
{
    char out[2048], mark[2048];
    rb_output_path(job, out, sizeof out);
    if (ours) {
        rb_join(mark, sizeof mark, out, job->target == RB_MACOS ? "Contents/Resources/" MARKER : MARKER);
        *ours = job->target == RB_IOS ? rb_zip_has(out, IOS_APP "/" MARKER)
              : rb_is_android(job->target) ? rb_zip_has(out, APK_MARKER) : rb_exists(mark);
    }
    return rb_exists(out);
}

typedef struct Build {
    const rb_job *job;
    rb_run run;
    char root[2048];            /* the hidden folder; everything half made is in it */
    char made[2048];            /* the build in it */
    char inside[2048];          /* the folder in that which gets the data and the marker */
    int japanese;
    rb_zip *zip;                /* Android's package: the data goes straight into it */
    FILE *f;                    /* else the file being written, */
    char path[2048], dir[2048]; /* its name, and the folder of the one before it */
    rb_md5 sum;                 /* of all the data, with its names */
} Build;

static void step(Build *b, double from, double to, const char *status)
{
    b->run.from = from;
    b->run.to = to;
    rb_say(&b->run, 0, status);
}

#define FAIL(b, ...) (rb_err((b)->run.err, (b)->run.errlen, __VA_ARGS__), 0)

static int has_saves(int t) { return t == RB_WINDOWS || is_linux(t); }

/* the saves of the earlier build, which has stepped aside into the hidden folder, into the one in its place */
static int saves_over(Build *b)
{
    char out[2048], from[2048], to[2048];
    if (!has_saves(b->job->target))
        return 1;
    rb_output_path(b->job, out, sizeof out);
    rb_join(from, sizeof from, b->root, "earlier/" SAVES);
    rb_join(to, sizeof to, out, SAVES);
    return !rb_exists(from) || (!rb_exists(to) && rb_rename(from, to));
}

/* the hidden folder goes, but never with saves in it */
static int clear(Build *b)
{
    char saves[2048];
    rb_join(saves, sizeof saves, b->root, "earlier/" SAVES);
    return !(has_saves(b->job->target) && rb_exists(saves)) && rb_rmtree(b->root);
}

/* a builder that was stopped while it put a build in place: the earlier build, or its saves, back where they were */
static int put_back(Build *b)
{
    char out[2048], old[2048];
    rb_output_path(b->job, out, sizeof out);
    rb_join(old, sizeof old, b->root, "earlier");
    if (rb_exists(old) && !rb_exists(out))
        return rb_rename(old, out);
    return saves_over(b);
}

/* the hidden folder, and the game without its data in it */
static int stage(Build *b)
{
    char dest[2048], name[256], from[2048];
    int t = b->job->target;
    uint64_t have, size = fc_size(b->japanese) + (100u << 20), need = t == RB_IOS ? 2 * size : size;

    rb_abspath(dest, sizeof dest, b->job->dest_dir);
    snprintf(name, sizeof name, ".%s.building", rb_output_name(t));
    rb_join(b->root, sizeof b->root, dest, name);
    if (rb_exists(b->root) && !(put_back(b) && clear(b)))       /* a build that was stopped partway */
        return FAIL(b, "cannot clear %s; if there is a folder earlier/" SAVES " in it, those are your saved games", b->root);
    have = rb_free_space(dest);
    if (have && have < need)
        return FAIL(b, "there is not enough room in %s: the build needs %.1f GB, and %.1f GB are free", dest,
                    (double)need / 1e9, (double)have / 1e9);
    if (!rb_mkdirs(b->root))
        return FAIL(b, "cannot make a folder in %s: may you write there?", dest);
    rb_join(b->made, sizeof b->made, b->root, rb_output_name(t));
    shipped(k_target[t].dir, from, sizeof from);
    if (!rb_exists(from))
        return FAIL(b, "the builder is missing a part of itself; download it again, and unpack all of it. Missing: %s", from);
    if (rb_is_android(t)) {
        b->zip = rb_zip_new(b->made, &b->run);
        return b->zip && rb_zip_add_zip(b->zip, from);
    }
    if (t == RB_IOS) {
        rb_join(b->inside, sizeof b->inside, b->root, "Payload");
        rb_mkdirs(b->inside);
        rb_join(b->inside, sizeof b->inside, b->root, IOS_APP);
        if (!rb_copy_tree(from, b->inside))
            return FAIL(b, "cannot copy the game to %s", b->inside);
        return 1;
    }
    if (!rb_copy_tree(from, b->made))
        return FAIL(b, "cannot copy the game to %s", b->made);
    if (t == RB_MACOS)
        rb_join(b->inside, sizeof b->inside, b->made, "Contents/Resources");
    else
        snprintf(b->inside, sizeof b->inside, "%s", b->made);
    return 1;
}

/* ---- the data, as the converter hands it over ---- */

static int put_begin(void *ctx, const char *name, uint64_t size)
{
    Build *b = ctx;
    char rel[1024], dir[2048], *s;
    if (rb_cancelled(&b->run))
        return 0;
    rb_md5_update(&b->sum, name, strlen(name) + 1);
    if (b->zip) {
        snprintf(rel, sizeof rel, "assets/data/%s", name);
        return rb_zip_begin(b->zip, rel, size, 0, 4);
    }
    snprintf(rel, sizeof rel, "data/%s", name);
    rb_join(b->path, sizeof b->path, b->inside, rel);
    snprintf(dir, sizeof dir, "%s", b->path);
    if ((s = strrchr(dir, '/')) != NULL)
        *s = 0;
    if (strcmp(dir, b->dir)) {
        if (!rb_mkdirs(dir))
            return FAIL(b, "cannot make the folder %s", dir);
        snprintf(b->dir, sizeof b->dir, "%s", dir);
    }
    if (!(b->f = rb_fopen(b->path, "wb")))
        return FAIL(b, "cannot write %s", b->path);
    return 1;
}

static int put_write(void *ctx, const void *p, size_t n)
{
    Build *b = ctx;
    rb_md5_update(&b->sum, p, n);
    if (b->zip)
        return rb_zip_write(b->zip, p, n);
    if (rb_cancelled(&b->run))
        return 0;
    return fwrite(p, 1, n, b->f) == n ? 1 : FAIL(b, "cannot write %s: is the disk full?", b->path);
}

static int put_end(void *ctx)
{
    Build *b = ctx;
    int ok;
    if (b->zip)
        return rb_zip_end(b->zip);
    ok = fclose(b->f) == 0;
    b->f = NULL;
    return ok ? 1 : FAIL(b, "cannot write %s: is the disk full?", b->path);
}

static void told(void *ctx, double f, const char *what) { rb_say(&((Build *)ctx)->run, f, what); }

static int convert(Build *b)
{
    FcJob job = { .out = { b, put_begin, put_write, put_end }, .progress = told, .ctx = b, .cancel = b->run.cancel };
    uint8_t sum[16];
    char hex[33];
    int ok;

    for (int f = 0; f < RB_FILES; f++)
        job.file[f] = b->job->file[f] && b->job->file[f][0] ? b->job->file[f] : NULL;
    rb_md5_init(&b->sum);
    ok = fc_convert(&job);
    if (b->f)
        fclose(b->f);
    b->f = NULL;
    if (rb_cancelled(&b->run))
        return 0;
    if (!ok)
        return b->run.err[0] ? 0 : FAIL(b, "converting the game's data failed: %s", job.error);
    rb_md5_final(&b->sum, sum);
    rb_md5_hex(sum, hex);
    if (strcmp(hex, b->japanese ? RB_DATA_JAPANESE_MD5 : RB_DATA_MD5))
        return FAIL(b, "the converted data is not what it should be (MD5 %s): was a disc image changed after its check?", hex);
    return 1;
}

/* ---- each system's own ---- */

static int write_marker(Build *b)
{
    char path[2048];
    rb_join(path, sizeof path, b->inside, MARKER);
    return rb_write_file(path, RB_VERSION "\n", sizeof RB_VERSION) ? 1 : FAIL(b, "cannot write in %s", b->inside);
}

static int finish_mac(Build *b)
{
#ifdef __APPLE__
    char said[1024];
    const char *argv[] = { "/usr/bin/codesign", "--force", "--sign", "-", b->made, NULL };
    step(b, 0.94, 0.99, "Sealing the app");             /* (a signature without a name, so that its parts hold together) */
    if (run(argv, said, sizeof said) != 0)
        return FAIL(b, "sealing the app failed: %s", said);
#endif
    (void)b;
    return 1;
}

static int pack_file(void *ctx, const char *path, const char *name)
{
    return rb_zip_add(ctx, name, path, rb_is_exec(path), 0);
}

static int finish_ios(Build *b)
{
    char payload[2048];
#ifdef __APPLE__
    char who[256], said[1024];
    if (rb_ios_signing(who, sizeof who)) {
        step(b, 0.70, 0.76, "Signing the app with your Xcode signing");
        if (!ios_sign("sign", b->inside, said, sizeof said))
            return FAIL(b, "signing the app with \"%s\" failed; check your certificate in Xcode. %s", who, said);
    }
#endif
    step(b, 0.76, 0.99, "Packing the .ipa");
    rb_join(payload, sizeof payload, b->root, "Payload");
    if (!(b->zip = rb_zip_new(b->made, &b->run)))
        return 0;
    rb_zip_total(b->zip, fc_size(b->japanese));
    return rb_each_file(payload, "Payload/", pack_file, b->zip);
}

static int finish_android(Build *b, rb_key *key)
{
    if (!rb_zip_add_mem(b->zip, APK_MARKER, RB_VERSION "\n", sizeof RB_VERSION, 4) || !rb_android_key(key, b->run.err, b->run.errlen))
        return 0;
    step(b, 0.80, 0.99, "Signing the .apk");
    return 1;
}

static int finish(Build *b)
{
    int t = b->job->target, ok;
    rb_key key;
    rb_zip *z;
    if (rb_is_android(t))
        ok = finish_android(b, &key);
    else
        ok = write_marker(b) && (t == RB_MACOS ? finish_mac(b) : t == RB_IOS ? finish_ios(b) : 1);
    if (!ok || !b->zip)
        return ok;
    z = b->zip;
    b->zip = NULL;                                      /* (it is gone either way) */
    return rb_zip_finish(z, rb_is_android(t) ? &key : NULL);
}

/* into place; an earlier build steps aside until the new one is there */
static int put_in_place(Build *b)
{
    char out[2048], old[2048];
    int ours = 0, had;

    rb_output_path(b->job, out, sizeof out);
    rb_join(old, sizeof old, b->root, "earlier");
    had = rb_output_exists(b->job, &ours);
    if (had && !ours)
        return FAIL(b, "%s is already there and was not made by this builder; move it away or choose another folder", out);
    if (had && !rb_rename(out, old))
        return FAIL(b, "cannot replace the earlier build at %s: is the game running?", out);
    if (!rb_rename(b->made, out)) {
        if (had)
            rb_rename(old, out);
        return FAIL(b, "cannot move the build into place at %s", out);
    }
    if (had && !saves_over(b)) {
        if (rb_rename(out, b->made))
            rb_rename(old, out);
        return FAIL(b, "cannot move your saved games into the new build at %s: is the game running?", out);
    }
    return 1;
}

int rb_build(const rb_job *job, rb_progress cb, void *ctx, volatile int *cancel, char *err, size_t errlen)
{
    Build *b = calloc(1, sizeof *b);
    int t = job->target, ok, ours = 0;

    err[0] = 0;
    if (!b) {
        rb_err(err, errlen, "out of memory");
        return 0;
    }
    b->job = job;
    b->run = (rb_run){ cb, ctx, cancel, err, errlen, 0, 1 };
    b->japanese = job->file[RB_JAPAN] && job->file[RB_JAPAN][0];
    ok = rb_is_dir(job->dest_dir) || rb_mkdirs(job->dest_dir) || FAIL(b, "cannot make the folder %s", job->dest_dir);
    if (ok && rb_output_exists(job, &ours) && !ours) {  /* (said now, not after the work) */
        char out[2048];
        rb_output_path(job, out, sizeof out);
        ok = FAIL(b, "%s is already there and was not made by this builder; move it away or choose another folder", out);
    }
    if (ok) {
        step(b, 0, 0.02, "Copying the game");
        ok = stage(b);
    }
    if (ok) {
        step(b, 0.02, t == RB_IOS ? 0.70 : rb_is_android(t) ? 0.80 : t == RB_MACOS ? 0.94 : 0.99, NULL);
        ok = convert(b);
    }
    ok = ok && finish(b) && !rb_cancelled(&b->run) && put_in_place(b);
    rb_zip_drop(b->zip);
    if (b->root[0])
        clear(b);
    if (ok) {
        step(b, 0, 1, NULL);
        rb_say(&b->run, 1, "Done");
    } else if (!err[0]) {
        rb_err(err, errlen, "the build failed");
    }
    free(b);
    return ok;
}
