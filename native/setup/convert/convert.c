/* convert.c: all of the game's data, one part after the other. */
#include <ctype.h>
#include <stdlib.h>
#include "fc_int.h"
#include "files.h"

/* what the game needs of its own program: .rdata and .data, as one run of bytes at the addresses they have there, up to
 * the last that is not zero (native/tools/datalift.py; ff7_data in native/gen/data.S) */
enum { DATA_AT = 0x7AC000, DATA_SIZE = 1975480 };

static Bytes program_data(Fc *fc, Bytes exe)
{
    size_t pe = fc_u32(fc, exe, 60), n = fc_u16(fc, exe, pe + 6), at = pe + 24 + fc_u16(fc, exe, pe + 20);
    uint8_t *p = fc_new(fc, DATA_SIZE);
    int found = 0;
    for (size_t i = 0; i < n; i++, at += 40) {
        size_t to = (size_t)fc_u32(fc, exe, at + 12) + 0x400000, size = fc_u32(fc, exe, at + 16), from = fc_u32(fc, exe, at + 20);
        int r = fc_starts(exe, at, ".rdata\0", 8), w = fc_starts(exe, at, ".data\0\0", 8);
        if (!r && !w)
            continue;
        if (to < DATA_AT || (r && to != DATA_AT))
            break;
        fc_part(fc, exe, from, size);
        to -= DATA_AT;
        if (to < DATA_SIZE)
            memcpy(p + to, exe.p + from, size < DATA_SIZE - to ? size : DATA_SIZE - to);
        found++;
    }
    if (found != 2)
        fc_die(fc, "ff7.exe is not version 1.00 of the game");
    return bytes(p, DATA_SIZE);
}

/* the name a file of the disc's data folder has in the game's: in small letters; 0: the game does without it */
static int wanted(const char *disc_name, char *out, size_t n)
{
    static const char *const kLeft[] = { "movies/", "midi/", "music/", "sound/" };     /* the PlayStation's take their place */
    static const struct { const char *starts, *name; } kLong[] = { { "minigame/high", "minigame/high-us.lgp" },
                                                                   { "minigame/snow", "minigame/snowboard-us.lgp" } };
    size_t i;
    for (i = 0; disc_name[i] && i + 1 < n; i++)
        out[i] = (char)tolower((unsigned char)disc_name[i]);
    out[i] = 0;
    if (strncmp(out, "data/", 5))
        return 0;
    memmove(out, out + 5, strlen(out + 5) + 1);
    /* An image without the disc's long names has these two cut short, each program in its own way (SNOWBO_1.LGP,
     * SNOWBO~1.LGP): what follows these letters is the same file, and the game wants its whole name. */
    for (i = 0; i < 2; i++)
        if (!strncmp(out, kLong[i].starts, strlen(kLong[i].starts)))
            snprintf(out, n, "%s", kLong[i].name);
    for (i = 0; i < 4; i++)
        if (!strncmp(out, kLeft[i], strlen(kLeft[i])))
            return 0;
    return 1;
}

static int by_name(const void *a, const void *b)
{
    char x[120], y[120];
    const DiscFile *p = *(const DiscFile *const *)a, *q = *(const DiscFile *const *)b;
    wanted(p->name, x, sizeof x);
    wanted(q->name, y, sizeof y);
    return strcmp(x, y);
}

static const DiscFile **files_of(Fc *fc, const Disc *pc, int *n)
{
    const DiscFile **f = fc_new(fc, ((size_t)pc->n + 1) * sizeof *f);
    char name[120];
    *n = 0;
    for (int i = 0; i < pc->n; i++)
        if (wanted(pc->file[i].name, name, sizeof name))
            f[(*n)++] = &pc->file[i];
    qsort(f, (size_t)*n, sizeof *f, by_name);
    return f;
}

static void copy(Fc *fc, Disc *d, const DiscFile *f, const char *name)
{
    enum { PART = 2048 };                               /* sectors at once: 4 MB */
    const FcOut *o = &fc->job->out;
    if (!o->begin(o->ctx, name, f->size))
        fc_stopped(fc);
    for (uint32_t at = 0; at < f->size; at += PART * USER) {
        uint32_t left = f->size - at, n = left < PART * USER ? left : PART * USER;
        int mark = fc_mark(fc);
        Bytes b = fc_disc_sectors(d, f->at + at / USER, (n + USER - 1) / USER);
        if (!o->write(o->ctx, b.p, n))
            fc_stopped(fc);
        fc_release(fc, mark);
        fc_say(fc, 0, NULL);
    }
    if (!o->end(o->ctx))
        fc_stopped(fc);
}

static void step(Fc *fc, double to, const char *what)
{
    fc->from = fc->to;
    fc->to = to;
    fc_say(fc, 0, what);
}

/* the files of the PC's data that the Japanese texts are put to; the fields are those with the uncensored script: a place's
 * name is known by the text that the game has. Of the world map the names of the regions are taken, which that leaves alone */
static void japanese(Fc *fc, Disc *disc, Bytes scene, Bytes kernel, Bytes menu_us, Bytes condor_us, Bytes flevel, Bytes world_us)
{
    Lgp menu = fc_lgp(fc, menu_us), condor = fc_lgp(fc, condor_us), fields, world;
    int mark;
    fc_stamp(fc, disc);
    mark = fc_mark(fc);
    fc_japanese(fc, disc, scene, kernel, &menu, &condor);
    fc_release(fc, mark);
    fields = fc_lgp(fc, flevel);
    world = fc_lgp(fc, world_us);
    fc_japanese_fields(fc, disc, &fields, &world);
}

static Bytes made_before(Fc *fc, const char *name)
{
    char path[2048];
    uint64_t size;
    uint8_t *p;
    FILE *f;
    su_join(path, sizeof path, fc->job->data, name);
    size = su_file_size(path);
    if (!size || size > 1u << 30)
        fc_die(fc, "%s cannot be read", path);
    f = fc_open(fc, path);
    p = fc_new(fc, (size_t)size);
    if (fread(p, 1, (size_t)size, f) != size)
        fc_die(fc, "%s cannot be read", path);
    return bytes(p, (size_t)size);
}

static void japanese_alone(Fc *fc, const char *path)
{
    Disc *disc = fc_disc(fc, path);
    if (!disc)
        fc_die(fc, "the Japanese disc is no image of a disc: %s", path);
    step(fc, 1, "Converting the Japanese texts");
    japanese(fc, disc, made_before(fc, "battle/scene.bin"), made_before(fc, "kernel/kernel.bin"),
             made_before(fc, "menu/menu_us.lgp"), made_before(fc, "minigame/condor.lgp"), made_before(fc, "field/flevel.lgp"),
             made_before(fc, "wm/world_us.lgp"));
}

static void all(Fc *fc, const char *const *path)
{
    static const char *const kNames[] = { "PC disc", "PlayStation disc 1", "PlayStation disc 2", "PlayStation disc 3", "Japanese disc" };
    Disc *disc[FC_FILES] = { NULL }, *pc;
    const DiscFile **file;
    int files, mark, japan = path[FC_JAPAN] && path[FC_JAPAN][0];
    Bytes flevel;
    English *english;

    for (int i = 0; i < (japan ? FC_FILES : FC_JAPAN); i++)
        if (!(disc[i] = fc_disc(fc, path[i])))
            fc_die(fc, "the %s is no image of a disc: %s", kNames[i], path[i]);
    pc = disc[FC_PC];

    step(fc, 0.12, "Copying the game's data");
    mark = fc_mark(fc);
    fc_put_file(fc, "program.bin", program_data(fc, fc_disc_read(pc, "ff7.exe")));
    file = files_of(fc, pc, &files);
    for (int i = 0; i < files; i++) {
        char name[120];
        wanted(file[i]->name, name, sizeof name);
        fc_say(fc, (double)i / files, NULL);
        if (strcmp(name, "field/flevel.lgp") && strcmp(name, "wm/world_us.lgp"))
            copy(fc, pc, file[i], name);
    }
    fc_release(fc, mark);

    step(fc, 0.30, "Making the two English scripts");
    english = fc_english(fc);
    fc_put_file(fc, "wm/world_us.lgp", fc_uncensor_world(fc, fc_disc_read(pc, "data/wm/world_us.lgp"), english));
    flevel = fc_uncensor_fields(fc, fc_disc_read(pc, "data/field/flevel.lgp"), disc[FC_USA1], english);
    fc_put_file(fc, "field/flevel.lgp", flevel);
    fc_put_file(fc, "field/english.bin", fc_english_file(fc, english));
    fc_release_but(fc, mark, (void *)(uintptr_t)flevel.p);
    mark = fc_mark(fc);

    step(fc, 0.46, "Converting the music and the sound");
    fc_sound(fc, &disc[FC_USA1]);
    fc_release(fc, mark);

    step(fc, 0.48, "Converting the pictures");
    {
        Lgp chars = fc_lgp(fc, fc_disc_read(pc, "data/field/char.lgp"));
        fc_faces(fc, disc[FC_USA1], &chars);
    }
    fc_release(fc, mark);

    if (japan) {
        step(fc, 0.58, "Converting the Japanese texts");
        japanese(fc, disc[FC_JAPAN], fc_disc_read(pc, "data/battle/scene.bin"), fc_disc_read(pc, "data/kernel/kernel.bin"),
                 fc_disc_read(pc, "data/menu/menu_us.lgp"), fc_disc_read(pc, "data/minigame/condor.lgp"), flevel,
                 fc_disc_read(pc, "data/wm/world_us.lgp"));
        fc_release(fc, mark);
    }

    step(fc, 1, "Copying the films");
    fc_movies(fc, &disc[FC_USA1]);
}

int fc_convert(FcJob *job)
{
    Fc *fc = calloc(1, sizeof *fc);
    volatile int ok = 0;
    if (!fc)
        return 0;
    job->error[0] = 0;
    fc->job = job;
    fc->error = job->error;
    fc->error_size = sizeof job->error;
    if (!setjmp(fc->stop)) {
        if (job->data)
            japanese_alone(fc, job->file[FC_JAPAN]);
        else
            all(fc, job->file);
        ok = 1;
    }
    fc_free_all(fc);
    free(fc);
    return ok;
}

int fc_is_japanese(const char *name) { return !strncmp(name, "ja/", 3) || !strncmp(name, "psx/snow/", 9); }

uint64_t fc_size(int with_japanese) { return 1465000000u + (with_japanese ? FC_JAPANESE_SIZE : 0); }

int fc_is_pc(const char *path)
{
    Fc *fc = calloc(1, sizeof *fc);
    volatile int is = 0;
    if (!fc)
        return 0;
    if (!setjmp(fc->stop)) {
        Disc *d = fc_disc(fc, path);
        is = d && fc_disc_find(d, "ff7.exe") && fc_disc_find(d, "data/field/flevel.lgp");
    }
    fc_free_all(fc);
    free(fc);
    return is;
}

int fc_pc_md5(const char *path, char hex[33], volatile int *cancel)
{
    Fc *fc = calloc(1, sizeof *fc);
    volatile int ok = 0;
    if (!fc)
        return 0;
    if (!setjmp(fc->stop)) {
        Disc *d = fc_disc(fc, path);
        const DiscFile **file, *exe;
        uint8_t sum[16];
        su_md5 m;
        int n;
        if (!d || !(exe = fc_disc_find(d, "ff7.exe")))
            fc_stopped(fc);
        file = files_of(fc, d, &n);
        file[n++] = exe;
        su_md5_init(&m);
        for (int i = 0; i < n; i++)
            for (uint32_t at = 0; at < file[i]->size; at += 1 << 22) {
                uint32_t left = file[i]->size - at, k = left < 1 << 22 ? left : 1 << 22;
                int mark = fc_mark(fc);
                if (cancel && *cancel)
                    fc_stopped(fc);
                su_md5_update(&m, fc_disc_sectors(d, file[i]->at + at / USER, (k + USER - 1) / USER).p, k);
                fc_release(fc, mark);
            }
        su_md5_final(&m, sum);
        su_md5_hex(sum, hex);
        ok = 1;
    }
    fc_free_all(fc);
    free(fc);
    return ok;
}

int fc_psx_program(const char *path, char *out, size_t n)
{
    Fc *fc = calloc(1, sizeof *fc);
    volatile int ok = 0;
    if (!fc)
        return 0;
    if (!setjmp(fc->stop)) {
        Disc *d = fc_disc(fc, path);
        Bytes b;
        long at;
        size_t k = 0;
        if (d && fc_disc_find(d, "SYSTEM.CNF")) {
            b = fc_disc_read(d, "SYSTEM.CNF");
            if ((at = fc_find(b, "cdrom:", 6, 0)) >= 0) {
                for (at += 6; (size_t)at < b.n && b.p[at] == '\\'; at++)
                    ;
                for (; (size_t)at < b.n && b.p[at] > ' ' && b.p[at] != ';' && k + 1 < n; at++)
                    out[k++] = (char)b.p[at];
                out[k] = 0;
                ok = k != 0;
            }
        }
    }
    fc_free_all(fc);
    free(fc);
    return ok;
}
