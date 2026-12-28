/* fc_int.h: what the converter's files share. Any of them may stop the work with fc_die, which goes back to
 * fc_convert; all memory is the work's own and is freed there. */
#ifndef FC_INT_H
#define FC_INT_H

#include <setjmp.h>
#include <stdio.h>
#include <string.h>
#include "fc.h"

typedef struct Bytes { const uint8_t *p; size_t n; } Bytes;

typedef struct Fc {
    FcJob *job;
    jmp_buf stop;
    char *error;
    size_t error_size;
    struct FcBlock **block;     /* all that is allocated */
    int blocks, block_cap;
    FILE *open[8];
    double from, to;            /* the part of the whole that the step now running has */
} Fc;

/* ---- memory and errors (base.c) ---- */
_Noreturn void fc_die(Fc *fc, const char *fmt, ...) __attribute__((format(printf, 2, 3)));
_Noreturn void fc_stopped(Fc *fc);                  /* out or cancel stopped it: no error of ours */
void *fc_new(Fc *fc, size_t n);                     /* cleared */
void *fc_more(Fc *fc, void *p, size_t n);           /* as realloc */
int   fc_mark(Fc *fc);
void  fc_release(Fc *fc, int mark);                 /* frees what was allocated since the mark */
void  fc_release_but(Fc *fc, int mark, void *p);    /* all but this */
void  fc_free_all(Fc *fc);
void  fc_say(Fc *fc, double f, const char *what);   /* f of the running step; stops when cancelled */
FILE *fc_open(Fc *fc, const char *path);            /* closed by fc_free_all */

/* numbers in a file, the low byte first; one outside of it stops the work */
unsigned fc_u8(Fc *fc, Bytes b, size_t at);
unsigned fc_u16(Fc *fc, Bytes b, size_t at);
uint32_t fc_u32(Fc *fc, Bytes b, size_t at);
Bytes fc_part(Fc *fc, Bytes b, size_t at, size_t n);        /* all n of it, or the work stops */
Bytes fc_from(Bytes b, size_t at);                          /* the rest; empty when at is past it */
int   fc_same(Bytes a, Bytes b);
int   fc_starts(Bytes b, size_t at, const char *s, size_t n);
long  fc_find(Bytes b, const void *s, size_t n, size_t from);   /* -1: nowhere */
static inline Bytes bytes(const void *p, size_t n) { return (Bytes){ (const uint8_t *)p, n }; }
static inline void fc_set16(uint8_t *p, unsigned v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); }
static inline void fc_set32(uint8_t *p, uint32_t v) { fc_set16(p, v & 0xffff); fc_set16(p + 2, v >> 16); }

/* bytes that grow */
typedef struct Grow { Fc *fc; uint8_t *p; size_t n, cap; } Grow;
void put(Grow *g, const void *p, size_t n);
void put8(Grow *g, unsigned v);
void put16(Grow *g, unsigned v);
void put32(Grow *g, uint32_t v);
static inline void put_bytes(Grow *g, Bytes b) { put(g, b.p, b.n); }
static inline Bytes grown(const Grow *g) { return bytes(g->p, g->n); }

/* texts behind a table, each once */
typedef struct Pool { Grow body; uint32_t at; int *slot, slots, n; struct PoolText { uint32_t from, size; } *text; } Pool;
Pool *fc_pool(Fc *fc, uint32_t at);                 /* at: where the first will be in the file */
uint32_t fc_pooled(Pool *p, Bytes text);            /* where it is */

/* ---- what is written (base.c) ---- */
void fc_put_file(Fc *fc, const char *name, Bytes b);

/* ---- packed data (unpack.c) ---- */
#define ALL ((size_t)-1)
Bytes fc_lzs(Fc *fc, Bytes b, size_t most);         /* the game's own packing; stops soon after most bytes */
Bytes fc_lzs_file(Fc *fc, Bytes b);                 /* the same behind its size */
Bytes fc_lzs_pack(Fc *fc, Bytes b);                 /* behind its size */
int   fc_gunzip_try(Fc *fc, Bytes b, Bytes *out);   /* 0: it is no gzip data */
Bytes fc_gunzip(Fc *fc, Bytes b);

/* ---- discs and archives (disc.c) ---- */
typedef struct DiscFile { char name[120]; uint32_t at, size; } DiscFile;
typedef struct Disc { Fc *fc; FILE *f; const char *path; int sector, head, wide, n, cap; DiscFile *file; } Disc;
enum { RAW = 2352, USER = 2048 };
Disc *fc_disc(Fc *fc, const char *path);            /* NULL: no image of a disc */
const DiscFile *fc_disc_find(const Disc *d, const char *name);      /* whatever its capitals; NULL: none */
Bytes fc_disc_read(Disc *d, const char *name);
Bytes fc_disc_sectors(Disc *d, uint32_t at, uint32_t count);
void  fc_disc_seek(Disc *d, uint32_t sector);

typedef struct LgpFile { char name[21]; Bytes data; } LgpFile;
typedef struct Lgp { LgpFile *file; int n; } Lgp;   /* by name, in small letters */
Lgp fc_lgp(Fc *fc, Bytes b);
Bytes fc_lgp_find(const Lgp *l, const char *name);  /* .p NULL: none */

/* ---- the parts ---- */
void fc_sound(Fc *fc, Disc *usa[3]);
void fc_movies(Fc *fc, Disc *usa[3]);
void fc_faces(Fc *fc, Disc *usa1, const Lgp *chars);
void fc_stamp(Fc *fc, Disc *japan);
typedef struct English English;                     /* what the script "English" says otherwise than "Restored" */
English *fc_english(Fc *fc);
Bytes fc_uncensor_fields(Fc *fc, Bytes flevel, Disc *usa1, English *e);
Bytes fc_uncensor_world(Fc *fc, Bytes world, English *e);
Bytes fc_english_file(Fc *fc, English *e);          /* after both */
void fc_japanese(Fc *fc, Disc *japan, Bytes scene, Bytes kernel, const Lgp *menu, const Lgp *condor);
void fc_japanese_pictures(Fc *fc, Disc *japan, const Lgp *condor, const uint8_t *font, const uint8_t *widths);
void fc_japanese_fields(Fc *fc, Disc *japan, const Lgp *fields, const Lgp *world);

/* a texture file of the PC release with 16 colours; 4 bits a dot to a byte each */
Bytes fc_tex(Fc *fc, int width, int height, const uint8_t *dots, const uint16_t colours[16]);
Bytes fc_four_bits(Fc *fc, Bytes b);
/* a field's script section: of the PC, of the PlayStation */
Bytes fc_psx_script(Fc *fc, Bytes b);
extern const uint8_t kSizes[256];                   /* bytes of each script instruction, its own included (tables.c) */
int fc_special_size(unsigned op);                   /* what the second byte of 0x0F adds */

/* ---- the common runs of two lists of numbers, as Python's difflib finds them (match.c) ---- */
typedef struct Run { int a, b, n; } Run;            /* a and b: where in each; the last has n 0 and both ends */
Run *fc_match(Fc *fc, const int *a, int na, const int *b, int nb, int *runs);

#endif
