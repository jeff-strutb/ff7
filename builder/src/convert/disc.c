/* disc.c: images of discs, with sectors of 2048 bytes (.iso) or as they lie on the disc, 2352 (.bin), and the PC
 * game's archives, .lgp. */
#include <ctype.h>
#include <stdlib.h>
#include "fc_int.h"
#include "rb_int.h"

void fc_disc_seek(Disc *d, uint32_t sector)
{
    if (!rb_seek(d->f, (uint64_t)sector * (uint64_t)d->sector))
        fc_die(d->fc, "%s cannot be read", d->path);
}

static void damaged(Disc *d) { fc_die(d->fc, "%s ends too early, or cannot be read", d->path); }

Bytes fc_disc_sectors(Disc *d, uint32_t at, uint32_t count)
{
    uint8_t *p = fc_new(d->fc, (size_t)count * (size_t)d->sector);
    fc_disc_seek(d, at);
    if (fread(p, (size_t)d->sector, count, d->f) != count)
        damaged(d);
    if (d->sector != USER)
        for (uint32_t i = 0; i < count; i++)
            memmove(p + (size_t)i * USER, p + (size_t)i * (size_t)d->sector + d->head, USER);
    return bytes(p, (size_t)count * USER);
}

static void walk(Disc *d, uint32_t at, uint32_t size, const char *folder, int depth)
{
    Bytes b;
    if (depth > 8 || size > 1 << 24)
        fc_die(d->fc, "the folders of %s are damaged", d->path);
    b = fc_disc_sectors(d, at, (size + USER - 1) / USER);
    for (size_t i = 0; i < size;) {
        unsigned n = b.p[i], len;
        const uint8_t *r = b.p + i;
        char own[128];
        DiscFile f;
        if (!n) {
            i = (i / USER + 1) * USER;
            continue;
        }
        if (n < 34 || i + n > b.n || (len = r[32]) + 33u > n)
            fc_die(d->fc, "the folders of %s are damaged", d->path);
        i += n;
        if (len == 1 && r[33] < 2)                  /* the folder itself, and the one it is in */
            continue;
        if (d->wide)                                /* two bytes a letter */
            len /= 2;
        for (unsigned k = 0; k < len && k < sizeof own; k++) {
            own[k] = (char)(!d->wide ? r[33 + k] : r[33 + 2 * k] ? '?' : r[34 + 2 * k]);
            if (own[k] == ';')
                len = k;
        }
        if (len > sizeof own || strlen(folder) + len + 2 > sizeof f.name)
            continue;
        f.at = fc_u32(d->fc, b, (size_t)(r - b.p) + 2);
        f.size = fc_u32(d->fc, b, (size_t)(r - b.p) + 10);
        snprintf(f.name, sizeof f.name, "%s%.*s", folder, (int)len, own);
        if (r[25] & 2) {
            strcat(f.name, "/");
            walk(d, f.at, f.size, f.name, depth + 1);
            continue;
        }
        if (d->n == d->cap) {
            d->cap = d->cap * 2 + 256;
            d->file = fc_more(d->fc, d->file, (size_t)d->cap * sizeof *d->file);
        }
        d->file[d->n++] = f;
    }
}

Disc *fc_disc(Fc *fc, const char *path)
{
    static const uint8_t kMark[12] = { 0, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 0 };
    Disc *d = fc_new(fc, sizeof *d);
    uint8_t head[16];
    Bytes b;
    uint64_t size = rb_file_size(path);
    d->fc = fc;
    d->path = path;
    d->f = fc_open(fc, path);
    if (fread(head, 1, 16, d->f) != 16)
        return NULL;
    d->sector = memcmp(head, kMark, 12) ? USER : RAW;
    d->head = d->sector == USER ? 0 : head[15] == 2 ? 24 : 16;
    if (size < (uint64_t)17 * (uint64_t)d->sector)
        return NULL;
    b = fc_disc_sectors(d, 16, 1);
    if (memcmp(b.p, "\1CD001", 6))
        return NULL;
    if (size >= (uint64_t)18 * (uint64_t)d->sector) {   /* the long names, where the disc has them (Joliet) */
        Bytes more = fc_disc_sectors(d, 17, 1);
        if (!memcmp(more.p, "\2CD001", 6) && more.p[88] == '%' && more.p[89] == '/') {
            d->wide = 1;
            b = more;
        }
    }
    walk(d, fc_u32(fc, b, 158), fc_u32(fc, b, 166), "", 0);
    return d;
}

const DiscFile *fc_disc_find(const Disc *d, const char *name)
{
    for (int i = 0; i < d->n; i++) {
        const char *a = d->file[i].name, *b = name;
        while (*a && toupper((unsigned char)*a) == toupper((unsigned char)*b))
            a++, b++;
        if (!*a && !*b)
            return &d->file[i];
    }
    return NULL;
}

Bytes fc_disc_read(Disc *d, const char *name)
{
    const DiscFile *f = fc_disc_find(d, name);
    if (!f)
        fc_die(d->fc, "%s has no %s", d->path, name);
    return bytes(fc_disc_sectors(d, f->at, (uint32_t)(((uint64_t)f->size + USER - 1) / USER)).p, f->size);
}

/* ---- archives ---- */

static int by_name(const void *a, const void *b)
{
    const LgpFile *x = a, *y = b;
    int c = strcmp(x->name, y->name);
    return c ? c : x->data.p < y->data.p ? -1 : x->data.p > y->data.p;
}

Lgp fc_lgp(Fc *fc, Bytes b)
{
    uint32_t n = fc_u32(fc, b, 12);
    Lgp l = { NULL, (int)n };
    fc_part(fc, b, 16, (size_t)n * 27);
    l.file = fc_new(fc, (size_t)n * sizeof *l.file);
    for (uint32_t i = 0; i < n; i++) {
        uint32_t at = fc_u32(fc, b, 36 + 27 * (size_t)i);
        for (int k = 0; k < 20; k++)
            l.file[i].name[k] = (char)tolower(b.p[16 + 27 * (size_t)i + (size_t)k]);
        l.file[i].data = fc_part(fc, b, (size_t)at + 24, fc_u32(fc, b, (size_t)at + 20));
    }
    qsort(l.file, n, sizeof *l.file, by_name);
    return l;
}

Bytes fc_lgp_find(const Lgp *l, const char *name)
{
    int a = 0, z = l->n;
    while (a < z) {
        int m = (a + z) / 2, c = strcmp(l->file[m].name, name);
        if (!c)
            return l->file[m].data;
        if (c < 0)
            a = m + 1;
        else
            z = m;
    }
    return (Bytes){ 0 };
}
