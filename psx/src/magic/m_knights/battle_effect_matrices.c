/* The same code as battle/effect_matrices.c, with the addresses of m_knights (tools/clone.py). */
#include "ff7.h"
typedef struct Node {
    MATRIX m;                           /* 0x00 */
    SVECTOR turn;                       /* 0x20 */
    SVECTOR place;                      /* 0x28 */
    struct Node *parent;                /* 0x30 */
} Node;
extern Node knights_view;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern s32 VectorNormal(VECTOR *v, VECTOR *result);
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern MATRIX knights_place_matrix;
typedef struct {
    s16 modelId;                        /* 0x000 */
    s16 actionScript;                   /* 0x002  the animation script that plays */
    s16 hurtScript;                     /* 0x004 */
    s16 scale;                          /* 0x006  0x1000 is 1 */
    s16 shadowScaleX;                   /* 0x008 */
    s16 shadowScaleZ;                   /* 0x00A */
    s16 shadowOffsetZ;                  /* 0x00C */
    s16 animation;                      /* 0x00E  the movement of the parts that plays */
    s16 partCount;                      /* 0x010 */
    s16 bodyRadius;                     /* 0x012 */
    s16 transparency;                   /* 0x014 */
    s16 slotOffset;                     /* 0x016 */
    s16 homeFacing;                     /* 0x018  which way it stands when nothing happens */
    u16 scriptSteps[4];                 /* 0x01A */
    u8 actionIndex;                     /* 0x022  which spell, item or blow */
    u8 actionKind;                      /* 0x023  the command it belongs to */
    u8 pulseTimer;                      /* 0x024 */
    u8 displayFlags;                    /* 0x025 */
    u8 scriptIdle;                      /* 0x026  1 when no action script plays */
    u8 modelFlags;                      /* 0x027 */
    u8 red, green, blue;                /* 0x028 */
    u8 bones[0x10];                     /* 0x02B  parts that effects aim at; 0 is the middle, 11 and 12 the feet */
    u8 scriptActive;                    /* 0x03B */
    u8 scriptPlace;                     /* 0x03C  the next byte of its script */
    u8 scriptWait;                      /* 0x03D */
    u8 requestFlags;                    /* 0x03E */
    u8 partFlags[0x35];                 /* 0x03F */
    s32 animationPlace;                 /* 0x074 */
    s32 *partModels[50];                /* 0x078 */
    Node root;                          /* 0x140 */
    Node parts[50];                     /* 0x174 */
} ActorState;
extern ActorState battleModels[];
extern MATRIX *TransposeMatrix(MATRIX *from, MATRIX *to);
extern SVECTOR *ApplyMatrixSV(MATRIX *m, SVECTOR *v, SVECTOR *result);
extern void GetKnightsTargetPartPlace(s32 unit, s32 bone, SVECTOR *place);

/*
 * @routine m_knights 801B0070 SetKnightsSpriteMatrix
 * WHAT IT DOES: Makes everything ready to draw a scaled picture that faces the camera at a point.
 * HOW: As PlaceBillboard, with a matrix of its own that holds only the scale, and hands it to the geometry processor.
 * Entry: the point, the scale, how far to move it. Exit: the matrix, which the next call writes over.
 */
MATRIX *SetKnightsSpriteMatrix(SVECTOR *place, s32 scale, s32 nearer)
{
    VECTOR way;
    s32 flag;

    knights_place_matrix.m[0][0] = knights_place_matrix.m[1][1] = knights_place_matrix.m[2][2] = scale;
    SetRotMatrix(&knights_view.m);
    SetTransMatrix(&knights_view.m);
    RotTrans(place, (VECTOR *)knights_place_matrix.t, &flag);
    if (nearer != 0) {
        VectorNormal((VECTOR *)knights_place_matrix.t, &way);
        knights_place_matrix.t[0] += nearer * way.vx >> 12;
        knights_place_matrix.t[1] += nearer * way.vy >> 12;
        knights_place_matrix.t[2] += nearer * way.vz >> 12;
    }
    SetRotMatrix(&knights_place_matrix);
    SetTransMatrix(&knights_place_matrix);
    return &knights_place_matrix;
}

/*
 * @routine m_knights 801B018C GetKnightsTargetPartPlace
 * WHAT IT DOES: Gives the place in the battle of a part of a unit.
 * HOW: The parts are kept as the camera sees them, so the camera's place and turn are taken off again.
 * Entry: the unit, the part, where the place goes. Exit: nothing.
 */
void GetKnightsTargetPartPlace(s32 unit, s32 part, SVECTOR *place)
{
    MATRIX back;

    place->vx = battleModels[unit].parts[part].m.t[0] - knights_view.m.t[0];
    place->vy = battleModels[unit].parts[part].m.t[1] - knights_view.m.t[1];
    place->vz = battleModels[unit].parts[part].m.t[2] - knights_view.m.t[2];
    TransposeMatrix(&knights_view.m, &back);
    ApplyMatrixSV(&back, place, place);
}

/*
 * @routine m_knights 801B0264 GetKnightPartPlace
 * WHAT IT DOES: Gives the place in the battle that a matrix as seen by the camera stands for.
 * HOW: As GetActorBonePosition, for any matrix.
 * Entry: the matrix, where the place goes. Exit: nothing.
 */
void GetKnightPartPlace(MATRIX *m, SVECTOR *place)
{
    MATRIX back;

    place->vx = m->t[0] - knights_view.m.t[0];
    place->vy = m->t[1] - knights_view.m.t[1];
    place->vz = m->t[2] - knights_view.m.t[2];
    TransposeMatrix(&knights_view.m, &back);
    ApplyMatrixSV(&back, place, place);
}
