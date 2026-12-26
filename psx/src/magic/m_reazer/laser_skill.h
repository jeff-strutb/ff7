/* What the files of the enemy skill Laser share: the working memory of a beam's trail and the globals of the effect. */
#ifndef LASER_SKILL_H
#define LASER_SKILL_H

#include "../m_raise/spell_calls.h"

/* The working memory in the fast RAM. A trail is a square tube; a section is one cut through it. */
typedef struct {
    u8 unk00[4];                /* 00 */
    s32 cue;                    /* 04 */
    s32 depth;                  /* 08: of the section, for the order of drawing */
    s32 flag;                   /* 0C */
    SVECTOR corners[4];         /* 10 */
    SVECTOR start;              /* 30: the piece of the trail being drawn */
    SVECTOR end;                /* 38 */
    u32 screen[4];              /* 40: the corners of the section */
    u32 previousScreen[4];      /* 50: those of the one before it */
    s32 previousDepth;          /* 60 */
    u32 colour;                 /* 64 */
    u32 sectionColour;          /* 68 */
    u32 previousColour;         /* 6C */
    MATRIX turn;                /* 70 */
    MATRIX view;                /* 90 */
    VECTOR way;                 /* B0 */
    u8 unkC0[0xC];              /* C0 */
    s32 lengthSquared;          /* CC */
    VECTOR axis;                /* D0 */
} LaserTrailWork;

/* A corner of a shaded quad as one word. */
#define SCREEN_POINT(x) (*(u32 *)&(x))

/* The colour of a corner of a shaded quad as one word. The first one also sets the code. */
#define setColour0(quad, colour) (*(u32 *)&(quad)->r0 = (colour))
#define setColour1(quad, colour) (*(u32 *)&(quad)->r1 = (colour))
#define setColour2(quad, colour) (*(u32 *)&(quad)->r2 = (colour))
#define setColour3(quad, colour) (*(u32 *)&(quad)->r3 = (colour))

/* The code of a shaded quad that is half clear. */
#define SHADED_QUAD_HALF_CLEAR 0x3A

extern VECTOR laser_skill_forward;
extern POLY_G4 *laser_skill_packets;

extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);
extern void BuildAxisAngleMatrix(s32 angle, MATRIX *m, VECTOR *axis);

#endif
