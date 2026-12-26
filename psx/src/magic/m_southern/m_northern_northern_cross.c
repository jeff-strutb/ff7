/* The same code as magic/m_northern/northern_cross.c, with the addresses of m_southern (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#define PlayEffectSound effectSoundWithThreeSounds
#include "ff7.h"
#define DRAW_HALF_CLEAR 0x08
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
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
#define DRAW_BOTH_SIDES 0x20
extern MATRIX battle_camera_matrix;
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
extern ActorLook battleModels[];
extern s32 southern_cross_burst_second_model[];
extern s32 southern_cross_burst_first_model[];
extern ModelDrawRequest southern_cross_burst_request;
extern VECTOR southern_cross_burst_scale;
extern void *southern_cross_packet_pointer;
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
extern void *battle_packet_pointer;
extern s32 rsin(s32 angle);
extern s32 rcos(s32 angle);
extern void *DrawEffectSpriteFrame(SpriteFrameRequest *request, u32 *order, s32 shift, void *packet);
typedef struct {
    SpriteAnimation *animation; /* 00 */
    CVECTOR colour;             /* 04 */
    u16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} TintedSpriteRequest;
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s16 size, s32 nearer);
#define DRAW_SPRITE(request, packets) \
    packets = DrawEffectSpriteFrame((SpriteFrameRequest *)(request), battle_frame->depths, 12, packets)
#define FALL_FRAMES 30
extern TintedSpriteRequest southern_cross_star_request;
extern void SetFarColor(s32 r, s32 g, s32 b);
extern ModelDrawRequest southern_cross_big_star_request;
void DrawSouthernCrossBurst(void);
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern u8 stage_colour_red;
extern u8 stage_colour_green;
extern u8 stage_colour_blue;
extern void EffectTexturesLoad(u8 *textures, s32 slot, s32 x, s32 y);
extern void FadeStageBrightness(s32 level, s32 frames);
extern void GetTargetsCentre(s32 targets, SVECTOR *center);
extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 volume);
extern u8 southern_cross_textures[];
extern SVECTOR southern_cross_centre;
extern s16 southern_cross_targets;
extern void SouthernCrossPacketBufferTask(void);
void RunSouthernCross(void);

/*
 * @routine m_southern 801B018C DrawSouthernCrossBurst
 * WHAT IT DOES: Draws the burst of a big star that has come down.
 * HOW: Two models at the same place. They turn, grow and get darker for 20 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawSouthernCrossBurst(void)
{
    SVECTOR turn;
    MATRIX view;
    MATRIX matrix;
    MovingEffectTask *burst;

    burst = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = burst->frame << 8;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &matrix);
    southern_cross_burst_scale.vx = southern_cross_burst_scale.vy = southern_cross_burst_scale.vz = burst->frame * 512 + 0x1000;
    ScaleMatrix(&matrix, &southern_cross_burst_scale);
    matrix.t[0] = burst->place.vx;
    matrix.t[1] = burst->place.vy;
    matrix.t[2] = burst->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    southern_cross_burst_request.fade = 128 - burst->frame * 6;
    southern_cross_burst_request.flags = DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    southern_cross_burst_request.model = southern_cross_burst_first_model;
    DRAW_MODEL(&southern_cross_burst_request, southern_cross_packet_pointer);
    southern_cross_burst_request.model = southern_cross_burst_second_model;
    DRAW_MODEL(&southern_cross_burst_request, southern_cross_packet_pointer);
    if (!battle_paused) {
        burst->frame++;
        if (burst->frame == 20) {
            burst->state = -1;
        }
    }
}

/*
 * @routine m_southern 801B0334 DrawSouthernCrossStar
 * WHAT IT DOES: Draws one falling star.
 * HOW: A picture that faces the camera. It falls by 133 a frame and goes round the middle, one half of the stars each way. Its size goes up and
 *      down. It gets darker in the last 8 of its 30 frames.
 * Entry: nothing; the running task holds the middle of the circle, the angle in valueC, the way round in stepC and the radius in valueD. Exit: the
 *        packet pointer moves on.
 */
void DrawSouthernCrossStar(void)
{
    SVECTOR place;
    s16 light;
    MovingEffectTask *star;

    star = &effect_tasks[current_effect_task];
    light = star->frame < 22 ? 8 : 30 - star->frame;
    place.vx = rsin(star->valueC) * star->valueD >> 12;
    place.vz = rcos(star->valueC) * star->valueD >> 12;
    place.vx += star->place.vx;
    place.vz += star->place.vz;
    place.vy = star->place.vy;
    PlaceScaledBillboard(&place, (rsin(star->frame * 768) * 0x800 >> 12) + 0x1000, 0);
    southern_cross_star_request.colour.r = southern_cross_star_request.colour.g = southern_cross_star_request.colour.b = light * 16;
    DRAW_SPRITE(&southern_cross_star_request, battle_packet_pointer);
    if (!battle_paused) {
        star->place.vy += 133;
        star->valueC += 64 - star->stepC * 128;
        star->frame++;
        if (star->frame == FALL_FRAMES) {
            star->state = -1;
        }
    }
}

/*
 * @routine m_southern 801B04E8 DrawSouthernCrossBigStar
 * WHAT IT DOES: Draws one big falling star.
 * HOW: A model that tumbles and falls on the same way as the small ones. After 30 frames a burst takes its place.
 * Entry: nothing; the running task holds the middle of the circle, the angle in valueC, the way round in stepC and the radius in valueD. Exit: the
 *        packet pointer moves on.
 */
void DrawSouthernCrossBigStar(void)
{
    VECTOR scale;
    MATRIX view;
    MATRIX matrix;
    SVECTOR place;
    SVECTOR turn;
    MovingEffectTask *star;
    MovingEffectTask *burst;

    star = &effect_tasks[current_effect_task];
    place.vx = rsin(star->valueC) * star->valueD >> 12;
    place.vz = rcos(star->valueC) * star->valueD >> 12;
    place.vx += star->place.vx;
    place.vz += star->place.vz;
    place.vy = star->place.vy;
    turn.vx = star->frame << 8;
    turn.vy = star->frame << 9;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &matrix);
    scale.vx = scale.vy = scale.vz = 0x1000;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = place.vx;
    matrix.t[1] = place.vy;
    matrix.t[2] = place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(&southern_cross_big_star_request, southern_cross_packet_pointer);
    if (!battle_paused) {
        star->place.vy += 133;
        star->valueC += 64 - star->stepC * 128;
        star->frame++;
        if (star->frame == FALL_FRAMES) {
            burst = &effect_tasks[StartEffectTask(DrawSouthernCrossBurst)];
            burst->place.vx = place.vx;
            burst->place.vy = place.vy;
            burst->place.vz = place.vz;
            star->state = -1;
        }
    }
}

/*
 * @routine m_southern 801B0E30 StartSouthernCrossTask
 * WHAT IT DOES: Starts Southern Cross.
 * HOW: Loads the textures and starts the task that runs it and the one that changes the packet buffers. The stage gets dark in 20 frames and a sound
 *      plays. The stars come down about the middle of the targets.
 * Entry: targets, attacker. Exit: targets and their middle are kept; two tasks more.
 */
void StartSouthernCrossTask(s32 targets, s32 attacker)
{
    EffectTexturesLoad(southern_cross_textures, 0, 0, 0);
    southern_cross_targets = targets;
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &effect_tasks[StartEffectTask(RunSouthernCross)].place);
    GetTargetsCentre(targets, &southern_cross_centre);
    PlayBattleSoundAtActor(291, attacker, 64);
    stage_colour_red = stage_colour_green = stage_colour_blue = 0;
    FadeStageBrightness(0x1000, 20);
    StartEffectTask(SouthernCrossPacketBufferTask);
}
