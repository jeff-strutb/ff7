/* What the sources of Beast Flare share: the task of a ball, the working memory of the mesh, and the effect's globals. */
#ifndef BEAST_FLARE_H
#define BEAST_FLARE_H

#include "../m_hado/attack_effects.h"

/* The task of a ball, of a flash, and of the timetables that start them. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04: a ball has its angle on a wave behind it */
    s16 stepX, stepY, stepZ;    /* 0C */
    s16 wait;                   /* 12: frames until it begins */
    s16 spin;                   /* 14 */
    s16 spinStep;               /* 16 */
    s16 size;                   /* 18: 0x1000 is 1; for the timetable how far from the middle the balls stop */
    s16 growth;                 /* 1A: for the timetable how far their heights differ */
    s16 waited;                 /* 1C */
    s16 number;                 /* 1E: of a ball, for its tilt */
} FlareTask;

#define FLARE_TASK(number) ((FlareTask *)&effect_tasks[number])

/* The working memory of the mesh, at the start of the fast RAM. */
typedef struct {
    s32 *model;                 /* 00 */
    u32 *order;                 /* 04 */
    s32 shift;                  /* 08: taken from 14 to make a depth coarser */
    void *packet;               /* 0C */
    s32 texturePage;            /* 10 */
    s32 facing;                 /* 14 */
    s32 unk18;                  /* 18 */
    s32 depth;                  /* 1C */
    s32 flag;                   /* 20 */
    u8 unk24[0x40];             /* 24 */
    SVECTOR corners[3];         /* 64 */
    u8 unk7C[0x50];             /* 7C */
    s32 firstBlend;             /* CC: how far the colour goes to the second one, 0x1000 is all */
    s32 secondBlend;            /* D0: and from there to black */
    CVECTOR blended;            /* D4 */
    u8 unkD8[4];                /* D8 */
    CVECTOR colour;             /* DC */
    CVECTOR secondColour;       /* E0 */
} FlareWork;

extern void *beast_flare_packet_pointer;

extern void *DrawBeastFlareModel(FlareWork *work);

#endif
