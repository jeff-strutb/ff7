/* base.c: the converter's memory, its errors, and bytes. */
#include <stdarg.h>
#include <stdlib.h>
#include "fc_int.h"
#include "rb_int.h"

typedef struct FcBlock { int slot; _Alignas(16) uint8_t data[]; } FcBlock;

_Noreturn void fc_die(Fc *fc, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    if (fc->error && fc->error_size)
        vsnprintf(fc->error, fc->error_size, fmt, ap);
    va_end(ap);
    longjmp(fc->stop, 1);
}

_Noreturn void fc_stopped(Fc *fc) { longjmp(fc->stop, 1); }

static FcBlock *block_of(void *p) { return (FcBlock *)((uint8_t *)p - offsetof(FcBlock, data)); }

void *fc_new(Fc *fc, size_t n)
{
    FcBlock *b;
    if (fc->blocks == fc->block_cap) {
        int cap = fc->block_cap * 2 + 256;
        FcBlock **l = realloc(fc->block, (size_t)cap * sizeof *l);
        if (!l)
            fc_die(fc, "out of memory");
        fc->block = l;
        fc->block_cap = cap;
    }
    if (n > SIZE_MAX / 2 || !(b = calloc(1, sizeof *b + n + 1)))
        fc_die(fc, "out of memory");
    b->slot = fc->blocks;
    fc->block[fc->blocks++] = b;
    return b->data;
}

void *fc_more(Fc *fc, void *p, size_t n)
{
    FcBlock *b;
    int slot;
    if (!p)
        return fc_new(fc, n);
    slot = block_of(p)->slot;
    if (n > SIZE_MAX / 2 || !(b = realloc(block_of(p), sizeof *b + n + 1)))
        fc_die(fc, "out of memory");
    fc->block[slot] = b;
    return b->data;
}

int fc_mark(Fc *fc) { return fc->blocks; }

void fc_release(Fc *fc, int mark)
{
    while (fc->blocks > mark)
        free(fc->block[--fc->blocks]);
}

void fc_release_but(Fc *fc, int mark, void *p)
{
    FcBlock *keep = block_of(p);
    fc->block[keep->slot] = NULL;
    fc_release(fc, mark);
    keep->slot = mark;
    fc->block[fc->blocks++] = keep;
}

void fc_free_all(Fc *fc)
{
    fc_release(fc, 0);
    free(fc->block);
    fc->block = NULL;
    fc->block_cap = 0;
    for (size_t i = 0; i < sizeof fc->open / sizeof *fc->open; i++) {
        if (fc->open[i])
            fclose(fc->open[i]);
        fc->open[i] = NULL;
    }
}

FILE *fc_open(Fc *fc, const char *path)
{
    for (size_t i = 0; i < sizeof fc->open / sizeof *fc->open; i++)
        if (!fc->open[i]) {
            if (!(fc->open[i] = rb_fopen(path, "rb")))
                fc_die(fc, "%s cannot be read", path);
            return fc->open[i];
        }
    fc_die(fc, "too many files are open");
}

void fc_say(Fc *fc, double f, const char *what)
{
    if (!fc->job)
        return;
    if (fc->job->cancel && *fc->job->cancel)
        fc_stopped(fc);
    if (fc->job->progress)
        fc->job->progress(fc->job->ctx, fc->from + (fc->to - fc->from) * f, what);
}

/* ---- numbers and parts ---- */

static void inside(Fc *fc, Bytes b, size_t at, size_t n)
{
    if (at > b.n || n > b.n - at)
        fc_die(fc, "a file on the disc is not as expected: it ends too early");
}

unsigned fc_u8(Fc *fc, Bytes b, size_t at) { inside(fc, b, at, 1); return b.p[at]; }
unsigned fc_u16(Fc *fc, Bytes b, size_t at) { inside(fc, b, at, 2); return b.p[at] | (unsigned)b.p[at + 1] << 8; }
uint32_t fc_u32(Fc *fc, Bytes b, size_t at)
{
    inside(fc, b, at, 4);
    return b.p[at] | (uint32_t)b.p[at + 1] << 8 | (uint32_t)b.p[at + 2] << 16 | (uint32_t)b.p[at + 3] << 24;
}
Bytes fc_part(Fc *fc, Bytes b, size_t at, size_t n) { inside(fc, b, at, n); return bytes(b.p + at, n); }
Bytes fc_from(Bytes b, size_t at) { return at < b.n ? bytes(b.p + at, b.n - at) : bytes(b.p + b.n, 0); }
int fc_same(Bytes a, Bytes b) { return a.n == b.n && !memcmp(a.p, b.p, a.n); }
int fc_starts(Bytes b, size_t at, const char *s, size_t n) { return at <= b.n && n <= b.n - at && !memcmp(b.p + at, s, n); }

long fc_find(Bytes b, const void *s, size_t n, size_t from)
{
    const uint8_t *first = s;
    while (from + n <= b.n) {
        const uint8_t *q = memchr(b.p + from, first[0], b.n - from - n + 1);
        if (!q)
            break;
        if (!memcmp(q, s, n))
            return (long)(q - b.p);
        from = (size_t)(q - b.p) + 1;
    }
    return -1;
}

void put(Grow *g, const void *p, size_t n)
{
    if (g->n + n > g->cap) {
        g->cap = (g->n + n) * 2 + 64;
        g->p = fc_more(g->fc, g->p, g->cap);
    }
    if (n)
        memcpy(g->p + g->n, p, n);
    g->n += n;
}

void put8(Grow *g, unsigned v) { uint8_t b = (uint8_t)v; put(g, &b, 1); }
void put16(Grow *g, unsigned v) { uint8_t b[2]; fc_set16(b, v); put(g, b, 2); }
void put32(Grow *g, uint32_t v) { uint8_t b[4]; fc_set32(b, v); put(g, b, 4); }

/* ---- texts, each once ---- */

Pool *fc_pool(Fc *fc, uint32_t at)
{
    Pool *p = fc_new(fc, sizeof *p);
    p->body.fc = fc;
    p->at = at;
    p->slots = 1 << 16;
    p->slot = fc_new(fc, (size_t)p->slots * sizeof *p->slot);
    p->text = fc_new(fc, (size_t)p->slots * sizeof *p->text);
    return p;
}

uint32_t fc_pooled(Pool *p, Bytes t)
{
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < t.n; i++)
        h = (h ^ t.p[i]) * 16777619u;
    for (h ^= h >> 16;; h++) {
        int *s = &p->slot[h & (uint32_t)(p->slots - 1)];
        if (!*s) {
            if (p->n + 1 >= p->slots / 2)
                fc_die(p->body.fc, "there are too many texts");
            p->text[p->n] = (struct PoolText){ (uint32_t)p->body.n, (uint32_t)t.n };
            *s = ++p->n;
            put_bytes(&p->body, t);
            return p->at + p->text[*s - 1].from;
        }
        if (fc_same(t, bytes(p->body.p + p->text[*s - 1].from, p->text[*s - 1].size)))
            return p->at + p->text[*s - 1].from;
    }
}

/* ---- what is written ---- */

void fc_put_file(Fc *fc, const char *name, Bytes b)
{
    const FcOut *o = &fc->job->out;
    fc_say(fc, 0, NULL);
    if (!o->begin(o->ctx, name, b.n) || !o->write(o->ctx, b.p, b.n) || !o->end(o->ctx))
        fc_stopped(fc);
}
