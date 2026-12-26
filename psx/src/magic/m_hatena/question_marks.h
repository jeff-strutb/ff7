/* The enemy skill ???? and what its files share. */
#ifndef QUESTION_MARKS_H
#define QUESTION_MARKS_H

#include "../m_hado/attack_effects.h"

/* What the routines that draw the model work with. It lies in the fast RAM. */
typedef struct {
    s32 *model;                 /* 00 */
    u32 *order;                 /* 04 */
    s32 depthShift;             /* 08 */
    void *packet;               /* 0C: where the next packet goes */
    u32 textureBits;            /* 10: the texture page, in the upper half */
    s32 facing;                 /* 14: over 0 when the face shows its front */
    s32 unk18;                  /* 18 */
    s32 depth;                  /* 1C */
    s32 unk20;                  /* 20 */
    s32 faceIndex;              /* 24: faces gone through so far */
    SVECTOR corner0;            /* 28 */
    SVECTOR corner1;            /* 30 */
    SVECTOR corner2;            /* 38 */
    SVECTOR corner3;            /* 40 */
} ModelDrawWork;

extern void *DrawQuestionMarksModel(ModelDrawWork *work);

#endif
