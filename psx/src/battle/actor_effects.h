/* The records behind the small effects that hang on a unit: barriers, the light of a limit, gun fire, the trail of a
 * weapon. Each runs as a task in the list of the drawing. */
#ifndef ACTOR_EFFECTS_H
#define ACTOR_EFFECTS_H

#include "ff7.h"

/* ModelDrawRequest.flags */
#define DRAW_MIRROR_X 0x01
#define DRAW_MIRROR_Y 0x02
#define DRAW_MIRROR_Z 0x04
#define DRAW_HALF_CLEAR 0x08
#define DRAW_NO_FADE 0x10
#define DRAW_BOTH_SIDES 0x20
#define DRAW_OWN_PAGES 0x40
#define DRAW_OWN_SHADE 0x80
#define DRAW_COLOUR_BITS 0x100
#define DRAW_FLIPPED 0x200

typedef void (*Task)(void);

/* A place that turns and that other places may hang on. */
typedef struct Node {
    MATRIX m;                           /* 0x00 */
    SVECTOR turn;                       /* 0x20 */
    SVECTOR place;                      /* 0x28 */
    struct Node *parent;                /* 0x30 */
} Node;                                 /* 0x34 bytes */

/* Everything that shows one unit. */
typedef struct {
    s16 modelId;                        /* 0x000 */
    s16 actionScript;                   /* 0x002 */
    s16 hurtScript;                     /* 0x004 */
    s16 scale;                          /* 0x006  0x1000 is 1 */
    u8 unk008[0xA];                     /* 0x008 */
    s16 bodyRadius;                     /* 0x012 */
    u8 unk014[6];                       /* 0x014 */
    s16 scriptSteps[4];                 /* 0x01A  distances a script works with; of a gunner, how long its guns are */
    u8 unk022[9];                       /* 0x022 */
    u8 bones[0x10];                     /* 0x02B  parts that effects aim at; the first is the middle, 6 and 7 hold guns */
    u8 unk03B[0x3D];                    /* 0x03B */
    s32 *partModels[50];                /* 0x078 */
    Node root;                          /* 0x140 */
    Node parts[50];                     /* 0x174 */
} ActorState;                           /* 0xB9C bytes */

/* The tasks of the drawing, each as its own routine sees it. All are 0x20 bytes and end when state is -1. */
typedef struct {
    s16 state;                          /* 0x00  the top byte of the colour asked for */
    s16 frame;                          /* 0x02 */
    Node *bone;                         /* 0x04 */
    s32 lastPiece;                      /* 0x08 */
    s32 colour;                         /* 0x0C */
    s32 colourStep;                     /* 0x10 */
    s16 length;                         /* 0x14  how far the trail's other edge is along the bone */
    s16 frames;                         /* 0x16 */
    u8 unk18[8];                        /* 0x18 */
} TrailTask;

typedef struct {
    s16 state;                          /* 0x00 */
    s16 frame;                          /* 0x02 */
    s32 *model;                         /* 0x04 */
    s16 actor;                          /* 0x08 */
    u8 unk0A[0x16];                     /* 0x0A */
} BarrierTask;

typedef struct {
    s16 state;                          /* 0x00  of a spark: its palette */
    s16 frame;                          /* 0x02 */
    SVECTOR place;                      /* 0x04 */
    s16 outX, outY;                     /* 0x0C  a spark's way straight from the middle */
    u8 unk10[4];                        /* 0x10 */
    s16 besideX, besideY;               /* 0x14  and its swing across that way */
    u8 unk18[4];                        /* 0x18 */
    Task draw;                          /* 0x1C  what is started again and again */
} AuraTask;

typedef struct {
    s16 state;                          /* 0x00 */
    s16 frame;                          /* 0x02 */
    s16 target;                         /* 0x04 */
    s16 actor;                          /* 0x06 */
    s16 startDelay;                     /* 0x08 */
    s16 frames;                         /* 0x0A  0x80 is set when no cartridges fly */
    u8 unk0C[0xE];                      /* 0x0C */
    s16 gunLength;                      /* 0x1A */
    Node *bone;                         /* 0x1C */
} GunTask;

typedef struct {
    s16 state;                          /* 0x00  of a cartridge: how often it hit the ground; of a light: 1 is dim */
    s16 frame;                          /* 0x02 */
    s16 target;                         /* 0x04 */
    s16 actor;                          /* 0x06 */
    SVECTOR place;                      /* 0x08 */
    SVECTOR step;                       /* 0x10 */
    s16 turn;                           /* 0x18 */
    s16 gunLength;                      /* 0x1A */
    Node *bone;                         /* 0x1C */
} ShotTask;

#define TRAIL_TASKS ((TrailTask *)drawTasks)
#define BARRIER_TASKS ((BarrierTask *)drawTasks)
#define GUN_TASKS ((GunTask *)drawTasks)
#define SHOT_TASKS ((ShotTask *)drawTasks)

/* A model and what it is drawn with. */
typedef struct {
    s32 *model;                         /* 0x00 */
    s32 flags;                          /* 0x04 */
    s16 textureScroll;                  /* 0x08 */
    s16 fade;                           /* 0x0A  how far it goes to the far colour, 0x1000 is all */
    u16 texturePage;                    /* 0x0C */
    u16 palette;                        /* 0x0E */
} ModelDrawRequest;

/* A frame of an animated sprite. */
typedef struct {
    s32 *animation;                     /* 0x0 */
    u32 colour;                         /* 0x4 */
    s16 frame;                          /* 0x8 */
    s16 palette;                        /* 0xA */
} SpriteFrameRequest;

/* A part of a texture that is drawn at a place in the battle. */
typedef struct {
    u32 place;                          /* 0x0  x and y in eighths, 13 bits each */
    u32 picture;                        /* 0x4  u, v, width, height, a byte each */
    u32 colour;                         /* 0x8 */
    u32 page;                           /* 0xC  the texture page, and above it the palette */
} SpriteRectRequest;

/* What one picture of the battle is drawn with. */
typedef struct {
    DRAWENV drawing;                    /* 0x0000 */
    DISPENV display;                    /* 0x005C */
    u32 depths[0x1000];                 /* 0x0070 */
    u32 layers[0x21];                   /* 0x4070  drawn before and after what has a depth */
} BattleFrame;                          /* 0x40F4 bytes */

/* The drawing commands, with colours and points as words. */
typedef struct {
    u32 tag, colour;
    u32 point0;
    u16 uv0, palette;
    u32 point1;
    u16 uv1, texturePage;
    u32 point2;
    u16 uv2, pad2;
} PsxTexturedTriangle;                  /* 0x20 bytes */

typedef struct {
    u32 tag, colour;
    u32 point0;
    s16 uv0, palette;
    u32 point1;
    s16 uv1, texturePage;
    u32 point2;
    s16 uv2, pad2;
    u32 point3;
    s16 uv3, pad3;
} PsxTexturedQuad;                      /* 0x28 bytes */

extern u8 battle_paused;
extern s16 currentDrawTask;
extern void *battle_packet_pointer;
extern BattleFrame *battle_frame;
extern Node battle_camera_matrix;
extern ActorState battleModels[];
extern AuraTask drawTasks[];

/* Sony's library. */
extern s32 rand(void);
extern s32 rsin(s32 angle);
extern s32 rcos(s32 angle);
extern void PushMatrix(void);
extern void PopMatrix(void);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern void SetFarColor(s32 r, s32 g, s32 b);
extern MATRIX *RotMatrix(SVECTOR *turn, MATRIX *m);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
extern MATRIX *TransposeMatrix(MATRIX *m, MATRIX *result);
extern SVECTOR *ApplyMatrixSV(MATRIX *m, SVECTOR *v, SVECTOR *result);
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern s32 RotAverage4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, u32 *screenA, u32 *screenB, u32 *screenC,
                       u32 *screenD, s32 *cue, s32 *flag);
extern s32 VectorNormal(VECTOR *v, VECTOR *result);
extern void AddPrim(u32 *order, void *packet);

/* The rest of the battle. */
extern s32 StartDrawTask(Task task);
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern void GetActorBonePosition(s32 actor, s32 bone, SVECTOR *place);
extern void ViewMatrixToWorldPos(MATRIX *m, SVECTOR *place);
extern void StartDustPuff(SVECTOR *place, s32 width, s32 height);
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s16 size, s32 nearer);
extern void *DrawEffectSpriteFrame(SpriteFrameRequest *request, u32 *order, s32 shift, void *packet);
extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);
extern s32 DivideColourChannels(s32 colour, s32 divisor);
extern void LeaveWeaponTrailTask(void);

#endif
