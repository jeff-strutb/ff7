/* Aerith's limit Great Gospel: the summon's own place and view, the drops of its rain, and the working memory of its parts. */
#ifndef GOSPEL_H
#define GOSPEL_H

#include "../m_hado/attack_effects.h"

#define DROPS 300

/* A value times a part of one, where 0x1000 is one. */
#define PART_OF(value, part) ((value) * (part) >> 12)

/* A drop of the rain, or the splash it leaves. */
typedef struct {
    s16 state;                  /* 00: -1 ends it */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
} RainDrop;

/* Working memory of a model with a size of its own, in the fast RAM. */
typedef struct {
    VECTOR scale;               /* 00 */
    MATRIX matrix;              /* 10 */
} ScaledModelWork;

/* All places are measured from the caster, whose turn the whole scene has. */
extern MATRIX gospel_scene_matrix;
extern MATRIX gospel_view_matrix;       /* the same, seen from the camera */
extern void *gospel_packet_pointer;        /* where the next packet goes */

extern void ChangeTexturePage(u32 *order, s32 texturePage);

#endif
