/* The same code as magic/m_death/scythe_trail.c, with the addresses of m_tifa (tools/clone.py). */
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
extern SVECTOR *ApplyMatrixSV(MATRIX *m, SVECTOR *v, SVECTOR *result);
extern MATRIX battle_camera_matrix;
extern MATRIX *MulMatrix0(MATRIX *a, MATRIX *b, MATRIX *result);
extern void PlayEffectSound(s32 kind, s32 pan, ...);
#undef battleModels
#undef PlayEffectSound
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
extern MATRIX *TransposeMatrix(MATRIX *m, MATRIX *result);

/*
 * @routine m_tifa 801B1258 GetTifaBonePoint
 * WHAT IT DOES: Gives the place in the battle of a point on a part of an actor.
 * HOW: The part's matrix already has the camera in it. The camera's place is taken off and its turn is undone.
 * Entry: the part's matrix, the point on the part, where the place goes. Exit: the place.
 */
void GetTifaBonePoint(MATRIX *matrix, SVECTOR *point, SVECTOR *place)
{
    SVECTOR way;
    MATRIX back;
    MATRIX turned;

    way.vx = matrix->t[0] - battle_camera_matrix.t[0];
    way.vy = matrix->t[1] - battle_camera_matrix.t[1];
    way.vz = matrix->t[2] - battle_camera_matrix.t[2];
    TransposeMatrix(&battle_camera_matrix, &back);
    ApplyMatrixSV(&back, &way, &way);
    MulMatrix0(&back, matrix, &turned);
    ApplyMatrixSV(&turned, point, place);
    place->vx += way.vx;
    place->vy += way.vy;
    place->vz += way.vz;
}
