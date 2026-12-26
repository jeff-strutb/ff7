/* The same code as magic/m_netsu/heat_wave.c, with the addresses of m_reiki (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#define PlayEffectSound effectSoundWithThreeSounds
#include "ff7.h"
#define DRAW_HALF_CLEAR 0x08
#define DRAW_OWN_SHADE 0x80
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
extern s16 current_effect_task;
extern BattleFrame *battle_frame;
extern ActorState battleModels[];
extern MovingEffectTask effect_tasks[];
extern volatile u8 battle_paused;
extern SVECTOR camera_target;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX *RotMatrix(SVECTOR *turn, MATRIX *m);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern void *DrawEffectSpriteFrame(SpriteFrameRequest *request, u32 *order, s32 shift, void *packet);
#define DRAW_BOTH_SIDES 0x20
typedef struct {
    SpriteAnimation *animation; /* 00 */
    CVECTOR colour;             /* 04 */
    u16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} TintedSpriteRequest;
extern MATRIX battle_camera_matrix;
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s16 size, s32 nearer);
extern void PlayEffectSound(s32 kind, s32 pan, ...);
#undef battleModels
#undef PlayEffectSound
typedef struct {
    u8 unk000[0x12];
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0xE];
    u8 pulseTimer;              /* 024 */
    u8 displayFlags;            /* 025 */
    u8 unk026[2];
    u8 red, green, blue;        /* 028 */
    u8 centerPart;              /* 02B */
    u8 unk02C[4];
    u8 attachPart5;             /* 030: a part, where Falling Rock starts */
    u8 unk031[2];
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 unk036[0x12A];
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorLook;
#define DRAW_MODEL(request, packets) \
    packets = DrawEffectModel(request, battle_frame->depths, 12, packets)
#define DRAW_SPRITE(request, packets) \
    packets = DrawEffectSpriteFrame((SpriteFrameRequest *)(request), battle_frame->depths, 12, packets)
extern ActorLook battleModels[];
extern s32 cold_wave_ball_shell_model[];
extern ModelDrawRequest cold_wave_ball_request;
extern s32 *cold_wave_ball_models[];
extern TintedSpriteRequest cold_wave_ball_light_request;
extern s16 cold_wave_ball_light;
extern VECTOR cold_wave_ball_scale;
extern void *cold_wave_packets;
extern TintedSpriteRequest cold_wave_fragment_request;

/*
 * @routine m_reiki 801B016C DrawColdWaveBall
 * WHAT IT DOES: Draws the ball of cold light in the middle of the battle.
 * HOW: It grows by a quarter of its size in each frame. An outer shell with its own shade shows more as the light goes down, the inside is one of
 *      ten models by turns, and a sprite lies over them. The point the camera looks at shakes up and down. The light goes down from frame 15 on;
 *      the ball ends after 30 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; the camera's target is changed.
 */
void DrawColdWaveBall(void)
{
    MATRIX matrix;
    MATRIX view;
    SVECTOR turn;
    MovingEffectTask *ball;

    ball = &effect_tasks[current_effect_task];
    turn.vx = turn.vz = 0;
    turn.vy = 0;
    RotMatrix(&turn, &matrix);
    cold_wave_ball_scale.vx = cold_wave_ball_scale.vy = cold_wave_ball_scale.vz = ball->frame * 0x400;
    ScaleMatrix(&matrix, &cold_wave_ball_scale);
    matrix.t[0] = ball->place.vx;
    matrix.t[1] = ball->place.vy;
    matrix.t[2] = ball->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    cold_wave_ball_request.model = cold_wave_ball_shell_model;
    cold_wave_ball_request.flags = DRAW_OWN_SHADE | DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    cold_wave_ball_request.fade = 0x1000 - cold_wave_ball_light * 128;
    DRAW_MODEL(&cold_wave_ball_request, cold_wave_packets);
    cold_wave_ball_request.model = cold_wave_ball_models[ball->frame % 10];
    cold_wave_ball_request.flags = DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    cold_wave_ball_request.fade = cold_wave_ball_light * 8;
    DRAW_MODEL(&cold_wave_ball_request, cold_wave_packets);
    PlaceScaledBillboard(&ball->place, 0x2000, 0);
    cold_wave_ball_light_request.colour.r = cold_wave_ball_light_request.colour.g = cold_wave_ball_light_request.colour.b = cold_wave_ball_light * 8;
    DRAW_SPRITE(&cold_wave_ball_light_request, cold_wave_packets);
    if (!battle_paused) {
        camera_target.vy += 32 - ball->frame % 2 * 64;
        if (ball->frame > 14) {
            cold_wave_ball_light--;
        }
        ball->frame++;
        if (ball->frame == 30) {
            ball->state = -1;
        }
    }
}

/*
 * @routine m_reiki 801B065C DrawColdWaveFragment
 * WHAT IT DOES: Draws one glowing fragment that flies up from the ground.
 * HOW: One of sixteen pictures that faces the camera. It rises by 300 a frame and gets darker for 15 frames.
 * Entry: nothing; the running task holds the place, and the picture in stepC. Exit: the packet pointer moves on.
 */
void DrawColdWaveFragment(void)
{
    MovingEffectTask *piece;

    piece = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&piece->place, 0x2000, 0);
    cold_wave_fragment_request.frame = piece->stepC;
    cold_wave_fragment_request.colour.r = cold_wave_fragment_request.colour.g = cold_wave_fragment_request.colour.b = 128 - piece->frame * 8;
    DRAW_SPRITE(&cold_wave_fragment_request, cold_wave_packets);
    if (!battle_paused) {
        piece->place.vy -= 300;
        piece->frame++;
        if (piece->frame == 15) {
            piece->state = -1;
        }
    }
}
