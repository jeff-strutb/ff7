/* The same code as magic/m_awa/foam_stream.c, with the addresses of m_kafun (tools/clone.py). */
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
#undef battleModels
typedef struct {
    u8 unk000[8];
    u16 shadowScaleX;           /* 008 */
    u16 shadowScaleZ;           /* 00A */
    s16 shadowOffsetZ;          /* 00C: -1 for a shadow in the actor's middle */
    s16 unk00E;
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0xF];
    u8 displayFlags;            /* 025 */
    u8 unk026[2];
    u8 red, green, blue;        /* 028: the colour it goes to as it fades */
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031: body parts an effect may hang on */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 unk035[0xA];
    u8 partFlags[0x101];        /* 03F: one for each part; how many there can be is not known */
    MATRIX matrix;              /* 140 */
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[0x2C];
    s16 firstPartX;             /* 19C */
    s16 firstPartY;             /* 19E */
    s16 firstPartZ;             /* 1A0 */
    u8 unk1A2[0x9FA];
} ActorBody;
extern ActorBody battleModels[];
#define FOAM_BUBBLES 200
typedef struct {
    s16 used;                   /* 00 */
    s16 distance;               /* 02 */
    s16 angle;                  /* 04 */
    s16 age;                    /* 06 */
} FoamBubble;
extern FoamBubble kahun_grains[];
typedef struct {
    s16 state;                  /* 00: -1 ends the task; before that a value of the effect's own */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    s16 valueC;                 /* 14 */
    s16 stepC;                  /* 16 */
    s16 valueD;                 /* 18: often a size */
    s16 stepD;                  /* 1A */
    s16 target;                 /* 1C */
    s16 otherActor;             /* 1E */
} MovingEffectTask;
typedef struct {
    s32 *model;                 /* 00 */
    s32 flags;                  /* 04 */
    s16 textureScroll;          /* 08 */
    s16 fade;                   /* 0A: how far the model goes to the far colour, 0x1000 is all */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} ModelDrawRequest;
typedef struct {
    u8 screen[0x70];            /* 0000: drawing and display settings */
    u32 depths[0x1000];         /* 0070 */
    u8 layers[0x14];           /* 4070 */
    u32 behind;                 /* 4084: drawn before all else */
} BattleFrame;
extern s16 current_effect_task;
extern BattleFrame *battle_frame;
extern MovingEffectTask effect_tasks[];
extern volatile u8 battle_paused;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
extern s32 StartEffectTask(void (*task)(void));
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern MATRIX battle_camera_matrix;
extern void *kahun_packet_pointer;
extern void DrawKahunCone(void);
extern s16 kahun_cone_light;
extern VECTOR kahun_cone_scale;
extern ModelDrawRequest kahun_cone_request;

/*
 * @routine m_kafun 801B0308 TakeKahunGrain
 * WHAT IT DOES: Finds a free place for a grain and marks it as used.
 * HOW: Goes through the table from the front.
 * Entry: nothing. Exit: the grain with its age set to 0, or NULL when all are used.
 */
FoamBubble *TakeKahunGrain(void)
{
    s16 i;

    for (i = 0; i < FOAM_BUBBLES; i++) {
        if (!kahun_grains[i].used) {
            kahun_grains[i].used = 1;
            kahun_grains[i].age = 0;
            return &kahun_grains[i];
        }
    }
    return NULL;
}

/*
 * @routine m_kafun 801B08B4 DrawKahunCone
 * WHAT IT DOES: Draws the swirl from the one actor to the other.
 * HOW: A model that turns round its own length, is as long as the way between the two and gets wider. It gets lighter in
 *      the first eight frames and darker in the last eight.
 * Entry: nothing; the running task holds place, turn, length and width. Exit: the packet pointer moves on.
 */
void DrawKahunCone(void)
{
    MATRIX world;
    MATRIX screen;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    task->step.vx = -task->frame << 7;
    RotMatrixYXZ(&task->step, &world);
    kahun_cone_scale.vy = task->valueD;
    kahun_cone_scale.vx = kahun_cone_scale.vz = (task->stepD + 0x100) * 0x1A00 >> 8;
    ScaleMatrix(&world, &kahun_cone_scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    kahun_cone_request.fade = kahun_cone_light << 4;
    kahun_packet_pointer = DrawEffectModel(&kahun_cone_request, battle_frame->depths, 12, kahun_packet_pointer);
    if (!battle_paused) {
        task->stepD += 8;
        if (task->frame < 8) {
            kahun_cone_light++;
        }
        if (task->frame > 37) {
            kahun_cone_light--;
        }
        task->frame++;
        if (task->frame == 45) {
            task->state = -1;
        }
    }
}
