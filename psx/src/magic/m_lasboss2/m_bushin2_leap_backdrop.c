/* The same code as magic/m_bushin2/leap_backdrop.c, with the addresses of m_lasboss2 (tools/clone.py). */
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
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);
#undef battleModels
typedef struct {
    u8 unk000[0x12];
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x17];
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031 */
    u8 unk032[4];
    u8 attachPart11;            /* 036 */
    u8 unk037[0x109];
    MATRIX matrix;              /* 140: a BodyPart begins here */
    s16 turnX, turnY, turnZ;    /* 160 */
    s16 unk166;                 /* 166 */
    s16 x, y, z;                /* 168 */
    u8 unk16E[0xA2E];
} OmnislashActor;
extern OmnislashActor battleModels[];
extern MATRIX super_nova_picture_matrix;

/*
 * @routine m_lasboss2 801B008C SetSuperNovaPictureMatrix
 * WHAT IT DOES: Sets the matrix for one of the pictures and shells in the sky from a place, a turn and a size.
 * HOW: The place is in front of the camera, so the matrix of the camera is not used. All three axes get the same size.
 * Entry: the place, the turn, the size (0x1000 is 1). Exit: the address of the matrix; it is the present matrix as well.
 */
MATRIX *SetSuperNovaPictureMatrix(SVECTOR *place, SVECTOR *turn, s16 size)
{
    VECTOR scale;

    RotMatrixYXZ(turn, &super_nova_picture_matrix);
    scale.vx = scale.vy = scale.vz = size;
    ScaleMatrix(&super_nova_picture_matrix, &scale);
    super_nova_picture_matrix.t[0] = place->vx;
    super_nova_picture_matrix.t[1] = place->vy;
    super_nova_picture_matrix.t[2] = place->vz;
    SetRotMatrix(&super_nova_picture_matrix);
    SetTransMatrix(&super_nova_picture_matrix);
    return &super_nova_picture_matrix;
}
