/* The same code as magic/m_cho_kyu/effect_places.c, with the addresses of m_kakusan (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#define PlayEffectSound effectSoundWithThreeSounds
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
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern void PlayEffectSound(s32 kind, s32 pan, ...);
#undef battleModels
#undef PlayEffectSound
#define ACTORS 10
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[8];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x17];
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031 */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 attachPart11;            /* 036 */
    u8 attachPart12;            /* 037 */
    u8 unk038[0x12A];
    s16 turnY;                  /* 162 */
    u8 unk164[4];
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorFigure;
extern ActorFigure battleModels[];
extern s32 rand(void);
extern MATRIX *RotMatrix(SVECTOR *turn, MATRIX *m);
extern SVECTOR *ApplyMatrixSV(MATRIX *m, SVECTOR *v, SVECTOR *result);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern s32 VectorNormal(VECTOR *v, VECTOR *unit);
extern MATRIX battle_camera_matrix;
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern MATRIX *MulMatrix(MATRIX *a, MATRIX *b);

/*
 * @routine m_kakusan 801B0020 GetTargetsAimCentre
 * WHAT IT DOES: Gives the middle of all targets.
 * HOW: Adds up the places of the centre parts of the targets and divides by how many there are.
 * Entry: the targets as bits, where the result goes. Exit: center is set. There must be at least one target.
 */
void GetTargetsAimCentre(s16 targets, SVECTOR *center)
{
    VECTOR sum;
    SVECTOR place;
    s16 count;
    s16 i;

    count = 0;
    sum.vx = sum.vy = sum.vz = 0;
    for (i = 0; i < ACTORS; i++) {
        if (targets & 1 << i) {
            GetActorBonePosition(i, battleModels[i].centerPart, &place);
            count++;
            sum.vx += place.vx;
            sum.vy += place.vy;
            sum.vz += place.vz;
        }
    }
    center->vx = sum.vx / count;
    center->vy = sum.vy / count;
    center->vz = sum.vz / count;
}

/*
 * @routine m_kakusan 801B01CC RandomPointOnSphere
 * WHAT IT DOES: Gives a random point on a shell above the origin. Nothing here is known to call it.
 * HOW: Takes a point straight along the y axis, at the given distance with a random part added or taken away, and tilts it by up to 400 of 4096
 *      about x and z.
 * Entry: the distance, how far it may differ, where the result goes. Exit: point is set.
 */
void RandomPointOnSphere(s32 distance, s16 spread, SVECTOR *point)
{
    SVECTOR offset;
    SVECTOR turn;
    MATRIX tilt;

    offset.vx = offset.vz = 0;
    offset.vy = distance + (rand() % spread * 2 - spread);
    turn.vy = 0;
    turn.vx = rand() % 800 - 400;
    turn.vz = rand() % 800 - 400;
    RotMatrix(&turn, &tilt);
    ApplyMatrixSV(&tilt, &offset, point);
}

/*
 * @routine m_kakusan 801B02FC PlaceTurnedSprite
 * WHAT IT DOES: Sets the geometry processor to draw something at a place, facing the camera, with a turn and a size of its own.
 *      Nothing here is known to call it.
 * HOW: Only the place goes through the camera's matrix. It can be moved along the line of sight. The size and the turn then make the new matrix.
 * Entry: the place, the turn, the size (0x1000 is 1), how far to move the place away from the camera. Exit: the matrix is set for drawing.
 */
void PlaceTurnedSprite(SVECTOR *place, SVECTOR *turn, s16 size, s32 farther)
{
    MATRIX screen;
    MATRIX turned;
    VECTOR unit;
    s32 flag;
    s16 i;

    for (i = 0; i < 3; i++) {
        screen.m[0][i] = screen.m[1][i] = screen.m[2][i] = 0;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(place, (VECTOR *)screen.t, &flag);
    if (farther) {
        VectorNormal((VECTOR *)screen.t, &unit);
        screen.t[0] += farther * unit.vx >> 12;
        screen.t[1] += farther * unit.vy >> 12;
        screen.t[2] += farther * unit.vz >> 12;
    }
    screen.m[2][2] = size;
    screen.m[1][1] = size;
    screen.m[0][0] = size;
    RotMatrixYXZ(turn, &turned);
    MulMatrix(&screen, &turned);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
}
