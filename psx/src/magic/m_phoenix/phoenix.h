/* What the parts of the summon Phoenix share: its records, and the globals and routines more than one part uses. */
#ifndef PHOENIX_H
#define PHOENIX_H

#include "../effect_more.h"

#define SUMMON_ACTOR 3                  /* the summon's place among the actors */
#define FAST_RAM 0x1F800000
#define BURST_LIGHTS 100

/* The colour of a sprite at its full light, and the kind of its packets. */
#define FULL_LIGHT 0x2E808080

/* A place that is put through a matrix, in the fast RAM. */
typedef struct {
    SVECTOR place;              /* 00 */
    VECTOR moved;               /* 08: the place after a matrix */
    MATRIX matrix;              /* 18 */
    s32 flag;                   /* 38 */
} PlaceWork;

/* One light of the burst that goes off round Phoenix. */
typedef struct {
    SVECTOR place;              /* 00 */
    SVECTOR step;               /* 08 */
    s32 size;                   /* 10 */
} BurstLight;

/* The parts of an actor's body in its record. */
typedef struct {
    MATRIX matrix;              /* 00 */
    SVECTOR turn;               /* 20 */
    SVECTOR place;              /* 28 */
    u8 unk30[4];                /* 30 */
} ActorPart;

typedef struct {
    u8 unk000[0x140];
    ActorPart parts[51];        /* 140: the first one is the root */
} ActorParts;

#define ACTOR_PARTS(actor) ((ActorParts *)battleModels)[actor].parts

extern u8 phoenix_textures[];
extern MATRIX phoenix_scene_matrix;
extern SVECTOR phoenix_scene_turn;
extern SVECTOR phoenix_place;
extern BurstLight *phoenix_burst_lights;
extern MATRIX phoenix_view_matrix;

extern s32 RotAverage4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, u32 *sa, u32 *sb, u32 *sc, u32 *sd, s32 *cue, s32 *flag);
extern s32 RotTransPers(SVECTOR *place, u32 *screen, s32 *cue, s32 *flag);
extern VECTOR *ApplyRotMatrix(SVECTOR *v, VECTOR *result);
extern void ReadGeomOffset(s32 *x, s32 *y);
extern void SetGeomOffset(s32 x, s32 y);
extern s32 ReadGeomScreen(void);

extern void StartPhoenixCamera(s16 *script, MATRIX *parentMatrix, s32 actor);
extern void *DrawPhoenixTexturedMesh(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern MATRIX *SetPhoenixSpriteMatrix(SVECTOR *place, s16 size, s32 nearer);
extern void RunPhoenixFallingLight(void);
extern void RunPhoenixFireRing(void);
extern void StartPhoenixRisingLights(void);
extern void StartPhoenixBeams(void);
extern void RunPhoenixRainbow(void);
extern void RunPhoenixFlameStream(void);
extern void StartPhoenixRays(void);
extern void StartPhoenixFlyingLights(void);
extern void TakePhoenixGroundPicture(SVECTOR *eye, RECT *area);
extern void BuildPhoenixGround(void);
extern void RunPhoenixGround(void);
extern void RaisePhoenix(void);
extern void DrawPhoenixShine(void);
extern void RunPhoenixBurst(void);

#endif
