/* What the files of the enemy skill Level 4 Suicide share: the burning fuse that runs from the attacker to a target. */
#ifndef SUICIDE_FUSE_H
#define SUICIDE_FUSE_H

#include "../m_raise/spell_calls.h"

#define FUSE_SECTIONS 48
#define FUSE_SECTIONS_USED 32

/* A cut through the fuse, which is a square tube. */
typedef struct {
    SVECTOR place;              /* 00 */
    VECTOR axis;                /* 08: the section is turned around it */
    s32 angle;                  /* 18 */
} FuseSection;

typedef struct {
    s32 unk000;                 /* 000 */
    s32 last;                   /* 004: the number of the last section */
    s32 burnt;                  /* 008: the section where the fuse burns now */
    u8 unk00C[8];               /* 00C */
    VECTOR way;                 /* 014: from the attacker to the target */
    VECTOR side;                /* 024: across that way */
    u8 unk034[8];               /* 034 */
    FuseSection sections[FUSE_SECTIONS]; /* 03C */
} Fuse;

/* The working memory in the fast RAM while a fuse is drawn. */
typedef struct {
    u8 unk00[4];                /* 00 */
    s32 cue;                    /* 04 */
    s32 depth;                  /* 08: of the section, for the order of drawing */
    s32 flag;                   /* 0C */
    SVECTOR corners[4];         /* 10 */
    u8 unk30[0x10];             /* 30 */
    u32 screen[4];              /* 40: the corners of the section */
    u32 previousScreen[4];      /* 50: those of the one before it */
    s32 previousDepth;          /* 60 */
    u8 unk64[0x1C];             /* 64 */
    MATRIX turn;                /* 80 */
    MATRIX view;                /* A0 */
    VECTOR way;                 /* C0: of a spark */
    VECTOR side;                /* D0: across that way */
} FuseWork;

extern void *level4_suicide_packet_pointer;

extern void DrawLevel4SuicideSparks(FuseWork *work, Fuse *fuse);
extern void DrawLevel4SuicideFuse(FuseWork *work, Fuse *fuse, s32 colour);

#endif
