/* Ruby's Tentacle: how the two tentacles of Ruby Weapon come out of the ground and go back. What the parts share. */
#ifndef RUBY_TENTACLE_H
#define RUBY_TENTACLE_H

/* effect.h knows fewer fields of an actor than are used here. Its declaration is kept out of the way of the one below. */
#define battleModels actorsAsInEffectHeader
#include "../effect.h"
#undef battleModels

/* A bit of TentacleActor.displayFlags. */
#define ACTOR_HIDDEN 0x04

/* The amounts of smoke add up from frame to frame. Each full unit is one puff. */
#define SMOKE_UNIT 0x100

/* One part of an actor's body. */
typedef struct {
    MATRIX matrix;              /* 00 */
    u8 unk20[0x14];             /* 20 */
} ActorPart;

/* Everything that shows one actor in the battle, with the fields this effect uses. */
typedef struct {
    u8 unk000[0x10];
    s16 partCount;              /* 010 */
    u8 unk012[4];
    s16 palette;                /* 016: goes into the palette of every request for the body */
    u8 unk018[0xD];
    u8 displayFlags;            /* 025 */
    u8 unk026[0x52];
    s32 *models[50];            /* 078: one for each part, NULL for none */
    u8 unk140[0x28];
    SVECTOR place;              /* 168 */
    u8 unk170[4];
    ActorPart parts[50];        /* 174 */
} TentacleActor;

extern MATRIX battle_camera_matrix;
extern TentacleActor battleModels[];

extern MATRIX *RotMatrix(SVECTOR *turn, MATRIX *m);
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);

extern void MakeMatrixRelative(MATRIX *base, MATRIX *matrix, MATRIX *result);

/* The mesh of the ground, the shapes it takes, and the way of each point to the next shape. */
#define GROUND_POINTS 341
extern s32 ruby_tentacle_ground_mesh[];
extern SVECTOR ruby_tentacle_ground_ways[];
extern MATRIX ruby_tentacle_view;

extern void *DrawMirroredMesh(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern void SmokeRubyTentacleGround(void);
extern s32 SmokeRoundRubyTentacle(SVECTOR *middle, s32 amount);
extern void SmokeRubyTentacleRiseTask(void);
extern void SmokeRubyTentacleSinkTask(void);
extern void TentacleRiseStart();
extern void TentacleSinkStart();

#endif
