/* fc.h: makes the native game's data from the player's own discs.
 *
 * What it writes is what the Python programs in native/tools write for a build from the source tree, byte for byte
 * (native/setup/tools/compare.sh), laid out as native/platform/host/appdata.sh lays it out: the PC game's data folder
 * without its films, songs and effects; under psx/ the PlayStation's; the uncensored script in the place of the
 * PC's; under ja/ the Japanese texts, when there is that disc; and program.bin, the data of ff7.exe. */
#ifndef FC_H
#define FC_H

#include <stddef.h>
#include <stdint.h>

enum { FC_PC, FC_USA1, FC_USA2, FC_USA3, FC_JAPAN, FC_FILES };      /* the discs; the last may be missing */

/* where the files go: one after the other, each with its size first. 0 stops the work; the writer has said why */
typedef struct FcOut {
    void *ctx;
    int (*begin)(void *ctx, const char *name, uint64_t size);       /* "battle/battle.lgp" */
    int (*write)(void *ctx, const void *p, size_t n);
    int (*end)(void *ctx);
} FcOut;

typedef struct FcJob {
    const char *file[FC_FILES];
    const char *data;           /* the folder of data made before without the Japanese disc: only what that disc
                                 * gives is made, and it is what it would be if all were made at once. Else NULL */
    FcOut out;
    void (*progress)(void *ctx, double fraction, const char *what);
    void *ctx;
    volatile int *cancel;
    char error[600];            /* empty when out or cancel stopped it */
} FcJob;

int fc_convert(FcJob *job);                                         /* 1: done */
uint64_t fc_size(int with_japanese);                                /* about what it writes, in bytes */
#define FC_JAPANESE_SIZE 3000000u                                   /* ... of which the Japanese disc gives */
int fc_is_japanese(const char *name);                               /* whether a file is of those: ja/, and psx/snow/ */
/* The MD5 of all that is taken from an image of the PC's disc, which is the same for every dump of that disc.
 * 0: there is no such game on it, or it was cancelled */
int fc_pc_md5(const char *path, char hex[33], volatile int *cancel);
/* whether an image is of an install disc of the PC game, which one ever */
int fc_is_pc(const char *path);
/* the program a PlayStation disc starts ("SCUS_941.63"); 0: the file is no such image */
int fc_psx_program(const char *path, char *out, size_t n);

#endif
