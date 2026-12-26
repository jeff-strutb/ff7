/* The records and globals the parts of the summon Knights of the Round share. */
#ifndef KNIGHTS_H
#define KNIGHTS_H

#include "../effect.h"

#define MOST_BONES 50
#define TARGET_COUNT 10                 /* places among the actors */
#define FIRST_ENEMY 4                   /* the first of them that is an enemy */

/* The value that lies so far between two others, 0x1000 is all the way. */
#define BETWEEN(from, to, part) ((((to) - (from)) * (part) >> 12) + (from))

/* Adds to the three parts of a place. */
#define ADD_PLACE(place, x, y, z) ((place).vx += (x), (place).vy += (y), (place).vz += (z))

/* The order list for what lies under the ground, and the one drawn before all else. */
#define UNDER_GROUND ((u32 *)&battle_frame->layers[8])
#define BEHIND_ALL (&battle_frame->behind)

/* Knight.flags */
#define IN_CAMERA_SPACE 1               /* its place is measured from the camera, not from the summon */

/* Knight.turnMode */
#define TURN_AS_GIVEN 0                 /* turn is three angles */
#define LOOK_FROM_CENTER 1              /* turn is a point; the knight faces away from it */
#define LOOK_ALONG 2                    /* turn is a direction; the knight faces the other way */

/* One bone of a knight. */
typedef struct {
    MATRIX matrix;              /* 00 */
    SVECTOR turn;               /* 20 */
    SVECTOR place;              /* 28: from its parent's origin */
    MATRIX *parent;             /* 30 */
} KnightBone;

typedef struct {
    s16 flags;                  /* 000 */
    u8 unk002[0x22];
    SVECTOR turn;               /* 024: what turnMode says */
    SVECTOR place;              /* 02C: in the knight's own space */
    u8 unk034[4];
    SVECTOR worldPlace;         /* 038 */
    KnightBone bones[MOST_BONES];   /* 040 */
    SVECTOR tilt;               /* A68: turned by this as well */
    s16 lengths[MOST_BONES];    /* A70: how long each bone is */
    s32 *models[MOST_BONES];    /* AD4: what is drawn at each bone, or 0 */
    s32 *motion;                /* B9C */
    s32 motionPlace;            /* BA0: how far the motion is, -1 when it has ended */
    s16 boneCount;              /* BA4 */
    s16 size;                   /* BA6: 0x1000 is 1 */
    s16 turnMode;               /* BA8 */
    s16 fade;                   /* BAA: how far the knight goes to white */
    s32 tableColour;                 /* BAC */
    s16 weaponBone;             /* BB0 */
    s16 unkBB2;
    MATRIX space;               /* BB4 */
} Knight;

/* The task that moves a knight. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    u8 unk0C[8];
    Knight *knight;             /* 14 */
    u8 unk18[8];
} KnightTask;

/* What is worked out while something is placed. */
typedef struct {
    SVECTOR turn;               /* 00: also a point that is moved about */
    VECTOR scale;               /* 08 */
    MATRIX matrix;              /* 18 */
    MATRIX second;              /* 38 */
} EffectWork;

typedef struct {
    SVECTOR place;              /* 00 */
    MATRIX matrix;              /* 08 */
} PlaceWork;

typedef struct {
    VECTOR scale;               /* 00 */
    MATRIX matrix;              /* 10 */
} ScaleWork;

/* The two edges of the trail a weapon leaves, from its bone, and the trail's colour. */
typedef struct {
    SVECTOR corner0;            /* 00 */
    SVECTOR corner1;            /* 08 */
    CVECTOR colour;             /* 10 */
} WeaponTrail;

/* A model that appears where a knight hits. */
typedef struct {
    s32 *model;                 /* 00 */
    s16 frames;                 /* 04 */
    s16 firstSize;              /* 06 */
    s16 lastSize;               /* 08 */
    s16 sizeCurve;              /* 0A */
    s16 unk0C;                  /* 0C */
    s16 fadeCurve;              /* 0E */
    s16 turn;                   /* 10: how far it turns about its own y in all */
    s16 turnCurve;              /* 12 */
    SVECTOR tilt;               /* 14 */
    u8 unk1C[4];
} HitModel;

/* An actor of the battle with the bones of its model. */
typedef struct {
    u8 unk000[8];
    u16 shadowWidth;            /* 008 */
    u16 shadowLength;           /* 00A */
    s16 shadowOffset;           /* 00C: how far the shadow lies before the first bone, or -1 */
    u8 unk00E[2];
    s16 boneCount;              /* 010 */
    u8 unk012[4];
    s16 palette;                /* 016 */
    u8 unk018[0xD];
    u8 flags;                   /* 025 */
    u8 unk026[5];
    u8 centerPart;              /* 02B */
    u8 unk02C[0x13];
    u8 modelFlags[MOST_BONES];  /* 03F */
    u8 unk071[7];
    s32 *models[MOST_BONES];    /* 078: what is drawn at each bone, or 0 */
    MATRIX matrix;              /* 140 */
    u8 unk160[8];
    SVECTOR place;              /* 168 */
    u8 unk170[4];
    KnightBone bones[MOST_BONES];   /* 174 */
} ShownActor;

#define SHOWN_ACTORS ((ShownActor *)battleModels)
#define SHOWN_ACTOR_FLAGS(number) battleModels[number].unk016[15]     /* ShownActor.flags */

/* ShownActor.flags */
#define ACTOR_OUT_OF_SIGHT 0x04
#define ACTOR_WITHOUT_SHADOW 0x10
#define ACTOR_PRESENT 0x80

/* What a section of the tunnel is drawn with: the request, and the points that give its distance. */
typedef struct {
    ModelDrawRequest model;     /* 00 */
    SVECTOR *places;            /* 10 */
} TunnelDrawRequest;

/* A face of a mesh with a texture. It names its points by their distance in bytes from the first one. */
typedef struct {
    s16 points[3];              /* 00 */
    u8 shade;                   /* 06 */
    u8 unk07;                   /* 07 */
    u32 uv0;                    /* 08 */
    u16 uv1, uv2;               /* 0C */
} TexturedTriangle;

/* Something an effect asks the battle to do. */
typedef struct {
    s16 value;                  /* 00 */
    u8 unk02[10];
    s32 *data;                  /* 0C */
    s16 number;                 /* 10 */
} EffectMessage;

/* The summon's own globals. */
extern MATRIX knights_space;
extern Knight knights[2];
extern MATRIX knights_view;
extern s16 knights_targets;
extern s16 knights_moved_targets;
extern s16 knights_sharing_targets;
extern SVECTOR knights_hit_places[TARGET_COUNT];
extern u8 knights_actor_flags[TARGET_COUNT];
extern u8 knights_shared_with[TARGET_COUNT];

extern MATRIX *MulMatrix(MATRIX *a, MATRIX *b);
extern MATRIX *MulMatrix0(MATRIX *a, MATRIX *b, MATRIX *result);
extern MATRIX *MulMatrix2(MATRIX *a, MATRIX *b);
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern void DpqColor(CVECTOR *colour, s32 fade, CVECTOR *result);
extern s32 SquareRoot0(s32 n);
extern s32 VectorNormalS(VECTOR *v, SVECTOR *unit);
extern s32 VectorNormal(VECTOR *v, VECTOR *unit);
extern s32 RotAverage4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, u32 *sa, u32 *sb, u32 *sc, u32 *sd, s32 *cue, s32 *flag);

extern void *DrawScatteredModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern void WaitForEffectLoad(void);
extern MATRIX *MakeMatrixRelative(MATRIX *a, MATRIX *b, MATRIX *result);
extern void BuildDirectionMatrix(SVECTOR *way, MATRIX *matrix);
extern void ChangeTexturePage(u32 *order, s32 mode);
extern EffectMessage *NewEffectMessage(s32 kind);
extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);
extern void ForEachTarget(s32 targets, s32 unused, s32 pause, void (*run)(s32 target));

extern MATRIX *SetKnightsSpriteMatrix(SVECTOR *place, s16 size, s32 nearer);
extern void GetKnightsTargetPartPlace(s32 actor, s32 part, SVECTOR *place);
extern void GetKnightPartPlace(MATRIX *bone, SVECTOR *place);
extern void *DrawKnightsTube(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, s32 sink, s32 flip);
extern void *DrawKnightsShellPieces(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, MATRIX *matrices, u32 *colours);
extern void *DrawKnightsTunnelSection(TunnelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern s32 EaseKnightsShare(s32 part, s32 curve);
extern void StartKnightsCamera(s16 *script, MATRIX *parentMatrix, s32 variant);
extern void StartKnightsShake(s32 height, s32 framesIn, s32 framesFull, s32 framesOut);
extern void PhotographKnightsGround(void);
extern void RunKnightsCrater(void);
extern void RunKnightsTube(void);
extern s32 GetKnightsCraterDepth(s32 distance);
extern void StartKnightsGroundBits(void);
extern void StartKnightsTargetTask(s32 actor);
extern void StartKnightTrail(Knight *knight, s32 frames, WeaponTrail *trail);
extern void DrawKnight(Knight *knight);
extern void AdvanceKnight(Knight *knight);
extern void StartKnight(s32 *file, Knight *knight, void (*run)(void));
extern void ShowKnightDamage(void);
extern void FlashKnightHit(void);
extern void StartKnightSparks(Knight *knight);
extern void StartKnightHitModel(HitModel *settings, SVECTOR *place);
extern void RunKnight1(void);
extern void RunKnight2(void);
extern void StartKnightsFlight1(void);
extern void StartKnightsFlight2(void);
extern void StartKnightsFlight3(void);
extern void StartKnightsFlight4(void);
extern void StartKnightsFlight5(void);
extern void StartKnightsFlight6(void);
extern void StartKnightsFlight7(void);
extern void RunKnightsShell(void);

/* These move a knight as well. They are declared to give a value, but give none. */
extern s32 RunKnight3(void);
extern s32 RunKnight4(void);
extern s32 RunKnight5(void);
extern s32 RunKnight6(void);
extern s32 RunKnight7(void);
extern s32 RunKnight8(void);
extern s32 RunKnight9(void);
extern s32 RunKnight10(void);
extern s32 RunKnight11(void);
extern s32 RunKnight12(void);
extern s32 RunKnight13(void);

#endif
