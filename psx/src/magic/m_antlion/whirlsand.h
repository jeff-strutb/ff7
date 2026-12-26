/* The effect Whirlsand: a pit of turning sand that draws its targets down. */
#ifndef WHIRLSAND_H
#define WHIRLSAND_H

#include "../m_altema/battle_calls.h"

#define RINGS 16
#define SIDES 16
#define FULL_RADIUS 0x1000

/* The pit opens for 30 frames, stays for 60 and closes for 30. */
#define OPENING 30
#define OPEN 60
#define CLOSING 30

/* One piece of the pit between two rings. */
typedef struct {
    SVECTOR *corners[4];        /* 00 */
    POLY_GT4 ground[2];         /* 10: with the picture of the stage's ground, one for each frame */
    POLY_GT4 sand[4];           /* 78: the turning sand over it, two for each frame */
} PitPiece;

/* The mesh of the pit. */
typedef struct {
    SVECTOR places[RINGS + 1][SIDES];   /* 00000 */
    PitPiece pieces[RINGS][SIDES];      /* 00880 */
    u32 colours[RINGS + 1];             /* 15080: of the rings, with the kind of the packets */
} PitMesh;

/* An order that is drawn before all depths. */
#define UNDER_DEPTHS ((u32 *)&battle_frame->layers[8])

extern s32 whirlsand_radius;
extern MATRIX whirlsand_space;
extern MATRIX whirlsand_view;
extern s16 whirlsand_targets;

extern s32 EaseWhirlsandShare(s32 part, s32 amount);
extern s32 GetWhirlsandDepth(SVECTOR *place);

extern void TakeWhirlsandGround(void);
extern void RunWhirlsandPit(void);
extern void RunWhirlsandGround(void);
extern void RunWhirlsandSand(void);
extern void RunWhirlsandBystander(void);
extern void RunWhirlsandVictim(void);
extern void DrawWhirlsandGrain(void);
extern void StartWhirlsandGrains(void);
extern void StartWhirlsandActor();

#endif
