/* movies.c: the films of the USA PlayStation release, their sectors as they lie on the discs:
 * native/tools/psxmovies.py. */
#include "fc_int.h"

enum { ROW = 20, MOST = 256, PART = 512 };          /* PART: sectors read at once */

typedef struct Film { const char *name; Disc *disc; uint32_t at, sectors; } Film;

static const uint8_t kMark[12] = { 0, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 0 };

static void sectors(Disc *d, uint32_t at, uint32_t n, uint8_t *to)
{
    fc_disc_seek(d, at);
    if (fread(to, RAW, n, d->f) != n)
        fc_die(d->fc, "%s ends too early, or cannot be read", d->path);
    for (uint32_t i = 0; i < n; i++)
        if (memcmp(to + (size_t)i * RAW, kMark, 12))
            fc_die(d->fc, "%s is damaged at sector %u", d->path, at + i);
}

/* whether two discs have the same film: all but the 4 bytes of each sector that say where it lies */
static int same(Fc *fc, const Film *a, const Film *b, uint8_t *x, uint8_t *y)
{
    if (a->sectors != b->sectors)
        return 0;
    for (uint32_t i = 0; i < a->sectors; i += PART) {
        uint32_t n = a->sectors - i < PART ? a->sectors - i : PART;
        fc_say(fc, 0, NULL);
        sectors(a->disc, a->at + i, n, x);
        sectors(b->disc, b->at + i, n, y);
        for (uint32_t k = 0; k < n; k++)
            if (memcmp(x + (size_t)k * RAW + 16, y + (size_t)k * RAW + 16, RAW - 16))
                return 0;
    }
    return 1;
}

void fc_movies(Fc *fc, Disc *usa[3])
{
    static const char kHead[] = "# disc number file x y left/width right/height pictures kind\n";
    Film film[MOST], twice[MOST * 2];
    int films = 0, twices = 0, first[MOST * 2];
    uint64_t total = 0, done = 0;
    uint8_t *x = fc_new(fc, PART * RAW), *y = fc_new(fc, PART * RAW);
    Grow text = { fc };
    const FcOut *o = &fc->job->out;

    put(&text, kHead, sizeof kHead - 1);
    for (int k = 0; k < 3; k++) {
        Bytes table = fc_disc_read(usa[k], "MINT/MOVIE_ID.BIN");
        if (usa[k]->sector != RAW)
            fc_die(fc, "%s is no raw image: the films' sound is not in it", usa[k]->path);
        for (size_t n = 0; n < table.n / ROW; n++) {
            uint32_t at = fc_u32(fc, table, n * ROW);
            const DiscFile *f = NULL;
            const char *name;
            char row[200];
            int i, len, real;
            Film one;
            for (i = 0; i < usa[k]->n; i++)
                if (usa[k]->file[i].at == at)
                    f = &usa[k]->file[i];
            if (!f) {
                if ((int32_t)fc_u32(fc, table, n * ROW + 4) > 0)
                    fc_die(fc, "film %d of disc %d is no file of the disc", (int)n, k + 1);
                continue;
            }
            one = (Film){ strrchr(f->name, '/') ? strrchr(f->name, '/') + 1 : f->name, usa[k], at,
                          (uint32_t)(((uint64_t)f->size + USER - 1) / USER) };
            real = one.sectors > 1;                 /* (the short ones stand for a film left out) */
            name = real ? one.name : "-";
            len = snprintf(row, sizeof row, "%d %d %s", k + 1, (int)n, name);
            for (i = 0; i < 6; i++)
                len += snprintf(row + len, sizeof row - (size_t)len, " %u", fc_u16(fc, table, n * ROW + 8 + (size_t)i * 2));
            put(&text, row, (size_t)len);
            put8(&text, '\n');
            if (!real)
                continue;
            for (i = 0; i < films && strcmp(film[i].name, one.name); i++)
                ;
            if (i < films) {
                if ((film[i].disc != one.disc || film[i].at != one.at) && twices < MOST * 2) {
                    twice[twices] = one;
                    first[twices++] = i;
                }
                continue;
            }
            if (films == MOST)
                fc_die(fc, "the discs have too many films");
            film[films++] = one;
            total += one.sectors;
        }
    }
    for (int i = 0; i < twices; i++)
        if (!same(fc, &film[first[i]], &twice[i], x, y))
            fc_die(fc, "%s is another film on %s", twice[i].name, twice[i].disc->path);
    for (int i = 0; i < films; i++) {
        char to[160];
        snprintf(to, sizeof to, "psx/movies/%s", film[i].name);
        if (!o->begin(o->ctx, to, (uint64_t)film[i].sectors * RAW))
            fc_stopped(fc);
        for (uint32_t at = 0; at < film[i].sectors; at += PART) {
            uint32_t n = film[i].sectors - at < PART ? film[i].sectors - at : PART;
            sectors(film[i].disc, film[i].at + at, n, x);
            if (!o->write(o->ctx, x, (size_t)n * RAW))
                fc_stopped(fc);
            done += n;
            fc_say(fc, (double)done / (double)total, NULL);
        }
        if (!o->end(o->ctx))
            fc_stopped(fc);
    }
    fc_put_file(fc, "psx/movies/films.txt", grown(&text));
}
