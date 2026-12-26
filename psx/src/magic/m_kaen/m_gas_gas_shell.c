/* The same code as magic/m_gas/gas_shell.c, with the addresses of m_kaen (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#include "ff7.h"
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
    u8 unk00[4];                /* 00 */
    u8 frames;                  /* 04: how many it has */
    u8 unk05[3];                /* 05 */
} SpriteAnimation;
typedef struct {
    SpriteAnimation *animation;              /* 00 */
    u32 colour;                 /* 04: and the kind of the packets */
    s16 frame;                  /* 08: 0x8000 takes the palette given here */
    s16 palette;                /* 0A */
} SpriteFrameRequest;
typedef struct {
    u8 screen[0x70];            /* 0000: drawing and display settings */
    u32 depths[0x1000];         /* 0070 */
    u8 layers[0x14];           /* 4070 */
    u32 behind;                 /* 4084: drawn before all else */
} BattleFrame;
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
extern BattleFrame *battle_frame;
extern ActorState battleModels[];
extern void *battle_packet_pointer;
extern volatile u8 battle_paused;
extern void *DrawEffectSpriteFrame(SpriteFrameRequest *request, u32 *order, s32 shift, void *packet);
#undef battleModels
typedef struct {
    u8 unk000[0x12];
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x11];
    u8 displayFlags;            /* 025 */
    u8 unk026[5];
    u8 centerPart;              /* 02B */
    u8 unk02C[7];
    u8 attachPart8;             /* 033: body parts an effect may hang on */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 unk036[8];
    u8 requestFlags;            /* 03E */
    u8 unk03F[0x121];
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} AttackActor;
typedef struct {
    u8 unk00[4];                /* 00 */
    s32 frames;                 /* 04 */
} SpriteSequence;
typedef struct {
    SpriteSequence *animation;  /* 00 */
    u8 red, green, blue;        /* 04 */
    u8 code;                    /* 07: the kind of the packets */
    s16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} TintedSpriteRequest;
#define DRAW_SPRITE(request, packets) \
    packets = DrawEffectSpriteFrame((SpriteFrameRequest *)(request), battle_frame->depths, 12, packets)
extern AttackActor battleModels[];
extern s16 currentDrawTask;
extern MovingEffectTask drawTasks[];
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s32 size, s32 nearer);
#define CLOUD_OF_SHOT 2
extern TintedSpriteRequest kaen_flame_request;
extern SpriteSequence *kaen_flame_animations[];
extern s16 current_effect_task;
extern MovingEffectTask effect_tasks[];
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern MATRIX battle_camera_matrix;
extern MATRIX *MulMatrix(MATRIX *a, MATRIX *b);
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern TintedSpriteRequest kaen_stone_request;
typedef struct {
    s32 *model;                 /* 00 */
    s32 flags;                  /* 04 */
    s16 textureScroll;          /* 08 */
    s16 fade;                   /* 0A: how far the model goes to the far colour, 0x1000 is all */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} ModelDrawRequest;
extern s32 rand(void);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
#define DRAW_MODEL(request, packets) \
    packets = DrawEffectModel(request, battle_frame->depths, 12, packets)
extern MATRIX *MulMatrix0(MATRIX *a, MATRIX *b, MATRIX *result);
extern void BuildDirectionMatrix(SVECTOR *way, MATRIX *matrix);
#define FLIGHT_FRAMES 8
#define CLOUD_OF_BURST 0
extern SVECTOR kaen_ball_turn;
extern ModelDrawRequest kaen_ball_model_request;
extern TintedSpriteRequest kaen_ball_glow_request;
extern s32 *kaen_ball_models[];
extern void *kaen_packet_pointer;
void DrawKaenFlame(void);

/*
 * @routine m_kaen 801B04D8 DrawKaenFlame
 * WHAT IT DOES: Draws one burst of fire.
 * HOW: One of three animated sprites that faces the camera, one picture for each frame. The burst at the attacker is smaller than the others.
 * Entry: nothing; the running drawing task holds the place and, in stepC, which sprite. Exit: the packet pointer moves on.
 */
void DrawKaenFlame(void)
{
    MovingEffectTask *cloud;

    cloud = &drawTasks[currentDrawTask];
    PlaceScaledBillboard(&cloud->place, cloud->stepC == CLOUD_OF_SHOT ? 0x2000 : 0x3000, 0);
    kaen_flame_request.animation = kaen_flame_animations[cloud->stepC];
    kaen_flame_request.frame = cloud->frame;
    DRAW_SPRITE(&kaen_flame_request, battle_packet_pointer);
    if (!battle_paused) {
        cloud->frame++;
        if (cloud->frame == kaen_flame_animations[cloud->stepC]->frames) {
            cloud->state = -1;
        }
    }
}

/*
 * @routine m_kaen 801B05DC DrawKaenStone
 * WHAT IT DOES: Draws one glowing piece of the burst ball of fire and moves it on.
 * HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight and made larger. The first four pictures are
 *      smaller. It falls, bounces off the ground and gets darker in its last 8 frames. It ends after 20 frames.
 * Entry: nothing; the running task holds the place, the way, the turn in valueC and the picture in stepC. Exit: the packet pointer moves on.
 */
void DrawKaenStone(void)
{
    MATRIX turned;
    MATRIX size;
    SVECTOR turn;
    s32 flag;
    MovingEffectTask *piece;
    s16 light;
    s16 i;

    piece = &effect_tasks[current_effect_task];
    for (i = 0; i < 3; i++) {
        size.m[0][i] = size.m[1][i] = size.m[2][i] = 0;
    }
    light = piece->frame < 12 ? 8 : 20 - piece->frame;
    turn.vx = turn.vy = 0;
    turn.vz = piece->valueC;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&piece->place, (VECTOR *)size.t, &flag);
    size.m[0][0] = size.m[1][1] = size.m[2][2] = piece->stepC < 4 ? 0x1400 : 0x2000;
    RotMatrixYXZ(&turn, &turned);
    MulMatrix(&size, &turned);
    SetRotMatrix(&size);
    SetTransMatrix(&size);
    kaen_stone_request.frame = piece->stepC;
    kaen_stone_request.code = light == 8 ? 0x2C : 0x2E;
    kaen_stone_request.red = kaen_stone_request.green = kaen_stone_request.blue = light << 4;
    DRAW_SPRITE(&kaen_stone_request, battle_packet_pointer);
    if (!battle_paused) {
        piece->place.vx += piece->step.vx;
        piece->place.vy += piece->step.vy;
        piece->place.vz += piece->step.vz;
        if (piece->place.vy > 0) {
            piece->place.vy = 0;
            piece->step.vy *= -1;
        }
        piece->step.vy += 20;
        piece->valueC += 0x200;
        piece->frame++;
        if (piece->frame == 20) {
            piece->state = -1;
        }
    }
}

/*
 * @routine m_kaen 801B080C DrawKaenBall
 * WHAT IT DOES: Draws the ball of fire on its flight and moves it on.
 * HOW: The model points the way the ball flies; eight models follow each other. A sprite lies over it. After 8 frames the ball ends and starts a
 *      burst near its place.
 * Entry: nothing; the running task holds the place and the step. Exit: both packet pointers move on.
 */
void DrawKaenBall(void)
{
    MATRIX direction;
    MATRIX matrix;
    MATRIX view;
    SVECTOR spare;              /* never used; the original keeps room for it */
    VECTOR scale = { 0x800, 0xC00, 0x800 };
    MovingEffectTask *shell;
    MovingEffectTask *cloud;

    shell = &effect_tasks[current_effect_task];
    BuildDirectionMatrix(&shell->step, &direction);
    RotMatrixYXZ(&kaen_ball_turn, &matrix);
    MulMatrix0(&direction, &matrix, &matrix);
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = shell->place.vx;
    matrix.t[1] = shell->place.vy;
    matrix.t[2] = shell->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    kaen_ball_model_request.model = kaen_ball_models[shell->frame % 8];
    DRAW_MODEL(&kaen_ball_model_request, kaen_packet_pointer);
    PlaceScaledBillboard(&shell->place, 0x1000, 0);
    DRAW_SPRITE(&kaen_ball_glow_request, battle_packet_pointer);
    if (!battle_paused) {
        shell->place.vx += shell->step.vx;
        shell->place.vy += shell->step.vy;
        shell->place.vz += shell->step.vz;
        shell->frame++;
        if (shell->frame == FLIGHT_FRAMES) {
            cloud = &drawTasks[StartDrawTask(DrawKaenFlame)];
            cloud->place.vx = shell->place.vx + rand() % 800 - 400;
            cloud->place.vy = shell->place.vy + rand() % 800 - 400;
            cloud->place.vz = shell->place.vz + rand() % 800 - 400;
            cloud->stepC = CLOUD_OF_BURST;
            shell->state = -1;
        }
    }
}
