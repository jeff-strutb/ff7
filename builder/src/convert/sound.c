/* sound.c: the sound of the USA PlayStation release, byte for byte: native/tools/psxsound.py. */
#include <stdlib.h>
#include "fc_int.h"
#include "rb_int.h"

enum { SONGS = 99 };
#define BASE (0x80010000u - 0x800u)      /* where the start of the file SCUS_941.63 would be */

typedef struct Songs { struct { uint8_t made[6]; Bytes block; } song[SONGS + 1]; uint8_t (*seen)[16]; int n; } Songs;

/* numbers no USA disc has a song for */
static int none(int n) { return n == 16 || n == 18 || n == 98; }

static void songs(Fc *fc, Bytes d, Songs *s)
{
    for (long i = fc_find(d, "AKAO", 4, 0); i >= 0; i = fc_find(d, "AKAO", 4, (size_t)i + 4)) {
        const uint8_t *h = d.p + i, *made = h + 10;
        unsigned number, size;
        uint8_t *own;
        if ((size_t)i + 32 > d.n)
            continue;
        number = fc_u16(fc, d, (size_t)i + 4);
        size = fc_u16(fc, d, (size_t)i + 6);
        if (!number || number > SONGS || !size || (size_t)i + 16 + size > d.n || fc_u16(fc, d, (size_t)i + 8) >= 10
            || (made[0] != 0x96 && made[0] != 0x97))
            continue;
        if (s->song[number].block.p && memcmp(made, s->song[number].made, 6) <= 0)
            continue;
        memcpy(s->song[number].made, made, 6);
        own = malloc(16 + size);                    /* (it outlives the file it is in) */
        if (!own)
            fc_die(fc, "out of memory");
        memcpy(own, h, 16 + size);
        free((void *)(uintptr_t)s->song[number].block.p);
        s->song[number].block = bytes(own, 16 + size);
    }
}

/* a field's first part, with 28 bytes before it: the places of the parts */
static Bytes field_start(Fc *fc, Bytes b)
{
    Bytes head = fc_lzs(fc, fc_part(fc, b, 4, b.n < 200 ? b.n - 4 : 196), 28);
    uint32_t first = fc_u32(fc, head, 0), second = fc_u32(fc, head, 4);
    return fc_lzs(fc, fc_from(b, 4), (size_t)(second - first) + 28);
}

Bytes fc_psx_script(Fc *fc, Bytes b)
{
    Bytes d = field_start(fc, b);
    return fc_part(fc, d, 28, fc_u32(fc, d, 4) - fc_u32(fc, d, 0));
}

/* a file, and all that lies packed in it at the start of a sector */
static void parts(Fc *fc, Bytes d, Songs *s)
{
    songs(fc, d, s);
    for (size_t at = 0; at + 8 < d.n; at += 2048) {
        uint32_t size = fc_u32(fc, d, at);
        if (size > 32 && size <= d.n - at - 4 && size < 700000
            && (!at || fc_starts(fc_lzs(fc, bytes(d.p + at + 4, d.n - at - 4 < 40 ? d.n - at - 4 : 40), ALL), 0, "AKAO", 4)))
            songs(fc, fc_lzs(fc, bytes(d.p + at + 4, size), ALL), s);
    }
    for (long at = fc_find(d, "\x1f\x8b\x08", 3, 0); at >= 0; at = fc_find(d, "\x1f\x8b\x08", 3, (size_t)at + 3)) {
        Bytes out;
        if (fc_gunzip_try(fc, fc_from(d, (size_t)at), &out))
            songs(fc, out, s);
    }
}

static int by_name(const void *a, const void *b)
{
    return strcmp((*(const DiscFile *const *)a)->name, (*(const DiscFile *const *)b)->name);
}

static void collect(Fc *fc, Disc *disc, Songs *s, double from, double to)
{
    const DiscFile **f = fc_new(fc, (size_t)disc->n * sizeof *f);
    for (int i = 0; i < disc->n; i++)
        f[i] = &disc->file[i];
    qsort(f, (size_t)disc->n, sizeof *f, by_name);
    for (int i = 0; i < disc->n; i++) {
        const char *name = f[i]->name, *dot = strrchr(name, '.');
        int film = !strncmp(name, "MOVIE/STAFF", 11), field = !strncmp(name, "FIELD/", 6) && dot && !strcmp(dot, ".DAT"), mark, k;
        rb_md5 m;
        uint8_t sum[16];
        Bytes d;
        if (!film && !field && strncmp(name, "WORLD/", 6) && strncmp(name, "MINI/", 5) && strncmp(name, "ENEMY6/", 7))
            continue;
        mark = fc_mark(fc);
        d = fc_disc_read(disc, name);
        rb_md5_init(&m);
        rb_md5_update(&m, d.p, d.n);
        rb_md5_final(&m, sum);
        for (k = 0; k < s->n && memcmp(s->seen[k], sum, 16); k++)
            ;
        if (k == s->n && s->n < 8192) {
            memcpy(s->seen[s->n++], sum, 16);
            if (film) {
                songs(fc, d, s);
            } else if (field) {
                songs(fc, field_start(fc, d), s);
            } else {
                parts(fc, d, s);
            }
        }
        fc_release(fc, mark);
        fc_say(fc, from + (to - from) * i / disc->n, NULL);
    }
}

static int missing(const Songs *s)
{
    int n = 0;
    for (int i = 1; i <= SONGS; i++)
        n += !s->song[i].block.p && !none(i);
    return n;
}

void fc_sound(Fc *fc, Disc *usa[3])
{
    static const char *const kFiles[] = { "INSTR.ALL", "INSTR.DAT", "INSTR2.ALL", "INSTR2.DAT", "EFFECT.ALL" };
    static const struct { const char *name; uint32_t from, to; } kTables[] = {
        { "psx/DRIVER.TAB", 0x800498A8, 0x8004A62C }, { "psx/REVERB.TAB", 0x8004AB5C, 0x8004ABAC + 10 * 68 } };
    static Songs s;                                 /* (one conversion runs at a time) */
    char from[64], to[64];
    Bytes exe = fc_disc_read(usa[0], "SCUS_941.63");

    if (!fc_starts(exe, 0, "PS-X EXE", 8) || fc_u32(fc, exe, 24) != 0x80010000 || fc_u8(fc, exe, 0x80049C40 - BASE) != 0xA0)
        fc_die(fc, "the program on disc 1 is not the one expected");
    for (size_t i = 0; i < sizeof kFiles / sizeof *kFiles; i++) {
        snprintf(from, sizeof from, "SOUND/%s", kFiles[i]);
        snprintf(to, sizeof to, "psx/%s", kFiles[i]);
        fc_put_file(fc, to, fc_disc_read(usa[0], from));
    }
    for (size_t i = 0; i < 2; i++)
        fc_put_file(fc, kTables[i].name, fc_part(fc, exe, kTables[i].from - BASE, kTables[i].to - kTables[i].from));
    for (int i = 1; i <= SONGS; i++)
        free((void *)(uintptr_t)s.song[i].block.p);
    memset(&s, 0, sizeof s);
    s.seen = fc_new(fc, 8192 * 16);
    for (int k = 0; k < 3 && (!k || missing(&s)); k++)
        collect(fc, usa[k], &s, k / 3.0, (k + 1) / 3.0);
    if (missing(&s))
        fc_die(fc, "songs are missing on the discs");
    for (int i = 1; i <= SONGS; i++)
        if (s.song[i].block.p) {
            snprintf(to, sizeof to, "psx/AKAO%03d.SND", i);
            fc_put_file(fc, to, s.song[i].block);
        }
}
