/* The same code as magic/m_deadsef/camera_script.c, with the addresses of m_vahamut0 (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#include "ff7.h"
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[0xC];
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0x12];
    u8 red, green, blue;        /* 028 */
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031: body parts an effect may hang on */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 unk035[0x133];
    s16 x, y, z;                /* 168 */
    u8 unk16E[0xA2E];
} ActorState;
extern ActorState battleModels[];
extern SVECTOR *ApplyMatrixSV(MATRIX *m, SVECTOR *v, SVECTOR *result);
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
#undef battleModels
#define ACTOR_PARTS 50
typedef struct {
    MATRIX matrix;              /* 00 */
    u8 unk20[0x14];             /* 20 */
} SephirothPart;
typedef struct {
    u8 unk000[0x10];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012 */
    s16 transparency;           /* 014: also how far the actor has gone to its colour, 0x1000 is all */
    u8 unk016[0xF];
    u8 displayFlags;            /* 025 */
    u8 unk026[2];
    u8 red, green, blue;        /* 028: the colour it goes to */
    u8 centerPart;              /* 02B */
    u8 unk02C[0x4C];
    s32 *models[ACTOR_PARTS];   /* 078: one for each part, or 0 */
    MATRIX matrix;              /* 140 */
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[4];
    SephirothPart parts[ACTOR_PARTS]; /* 174 */
} SephirothActor;
extern SephirothActor battleModels[];
extern MATRIX *TransposeMatrix(MATRIX *m, MATRIX *result);
extern void GetBahamutZeroScenePlace(s32 actor, s32 part, MATRIX *matrix, SVECTOR *place);

/*
 * @routine m_vahamut0 801B02D8 GetBahamutZeroScenePlace
 * WHAT IT DOES: Gives the place of an actor or of one of its parts, as a matrix sees it.
 * HOW: Takes the matrix's own place off and turns the rest back.
 * Entry: the actor, its part or -1 for the actor itself, the matrix, where the place goes. Exit: the place.
 */
void GetBahamutZeroScenePlace(s32 actor, s32 part, MATRIX *matrix, SVECTOR *place)
{
    MATRIX back;

    if (part != -1) {
        GetActorBonePosition(actor, part, place);
    } else {
        place->vx = battleModels[actor].place.vx;
        place->vy = battleModels[actor].place.vy;
        place->vz = battleModels[actor].place.vz;
    }
    place->vx -= matrix->t[0];
    place->vy -= matrix->t[1];
    place->vz -= matrix->t[2];
    TransposeMatrix(matrix, &back);
    ApplyMatrixSV(&back, place, place);
}
