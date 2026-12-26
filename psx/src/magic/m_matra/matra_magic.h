/* What the files of the enemy skill Matra Magic share: the working memory of a missile's trail and the globals of the effect. */
#ifndef MATRA_MAGIC_H
#define MATRA_MAGIC_H

#include "../m_raise/spell_calls.h"

/* The working memory in the fast RAM. A trail is a square tube; a section is one cut through it. */
typedef struct {
    u8 unk00[8];                /* 00 */
    s32 depth;                  /* 08: of the section, for the order of drawing */
    u8 unk0C[4];                /* 0C */
    SVECTOR corners[4];         /* 10 */
    SVECTOR start;              /* 30: the piece of the trail being drawn */
    SVECTOR end;                /* 38 */
    u32 screen[4];              /* 40: the corners of the section */
    u32 previousScreen[4];      /* 50: those of the one before it */
    s32 previousDepth;          /* 60 */
    u32 colour;                 /* 64 */
    u32 sectionColour;          /* 68 */
    u32 previousColour;         /* 6C */
    u8 unk70[0x10];             /* 70 */
    MATRIX turn;                /* 80 */
    MATRIX view;                /* A0 */
    VECTOR way;                 /* C0 */
    u8 unkD0[0xC];              /* D0 */
    s32 lengthSquared;          /* DC */
    VECTOR axis;                /* E0 */
} MissileTrailWork;

extern VECTOR matra_magic_missile_way;
extern void *matra_magic_packet_pointer;
extern s16 matra_magic_missile_scale;

extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);
extern void BuildAxisAngleMatrix(s32 angle, MATRIX *m, VECTOR *axis);

extern void DrawMatraMagicTrailPiece(MissileTrailWork *work, s32 section, s32 sections, s32 tip);
extern void PlaceMatraMagicTrailSection(MissileTrailWork *work, s32 size, s32 tip);
extern void DrawMatraMagicMissile(MissileTrailWork *work);

#endif
