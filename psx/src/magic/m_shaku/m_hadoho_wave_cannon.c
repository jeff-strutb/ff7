/* The same code as magic/m_hadoho/wave_cannon.c, with the addresses of m_shaku (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#define PlayEffectSound effectSoundWithThreeSounds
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
extern void SetFarColor(s32 r, s32 g, s32 b);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
extern s32 StartEffectTask(void (*task)(void));
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern MATRIX battle_camera_matrix;
extern MATRIX *MulMatrix0(MATRIX *a, MATRIX *b, MATRIX *result);
extern void PlayEffectSound(s32 kind, s32 pan, ...);
#undef battleModels
#undef PlayEffectSound
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[8];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x17];
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031 */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 attachPart11;            /* 036 */
    u8 attachPart12;            /* 037 */
    u8 unk038[0x12A];
    s16 turnY;                  /* 162 */
    u8 unk164[4];
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorFigure;
extern ActorFigure battleModels[];
extern s32 StartDrawTask(void (*task)(void));
extern SVECTOR wave_artillery_trail_ring_turn;
extern ModelDrawRequest wave_artillery_trail_ring_request;
extern MATRIX wave_artillery_way_matrix;
extern void *wave_artillery_packet_pointer;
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
extern void *DrawEffectSpriteFrame(SpriteFrameRequest *request, u32 *order, s32 shift, void *packet);
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s16 size, s32 nearer);
typedef struct {
    u8 unk00[4];                /* 00 */
    s32 frames;                 /* 04 */
} LongAnimation;
extern MovingEffectTask drawTasks[];
extern s16 currentDrawTask;
extern LongAnimation wave_artillery_explosion_animation;
extern SpriteFrameRequest wave_artillery_explosion_request;
extern s32 rsin(s32 angle);
extern SpriteFrameRequest wave_artillery_muzzle_light_request;
extern s32 rand(void);
extern s32 rcos(s32 angle);
typedef struct {
    SpriteAnimation *animation; /* 00 */
    CVECTOR colour;             /* 04 */
    u16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} TintedSpriteRequest;
extern s32 wave_artillery_ball_model_1[];
extern s32 wave_artillery_ball_model_2[];
extern s32 wave_artillery_ball_model_3[];
extern s16 wave_artillery_ball_brightness;
extern VECTOR wave_artillery_ball_scale;
extern ModelDrawRequest wave_artillery_ball_request;
extern TintedSpriteRequest wave_artillery_ball_light_request;
extern SVECTOR wave_artillery_ball_turn;
extern s16 wave_artillery_fragment_angle;
extern void DrawWaveArtilleryFragment(void);
extern void DrawWaveArtilleryRock(void);
void DrawWaveArtilleryTrailRing(void);

/*
 * @routine m_shaku 801B0B3C DrawWaveArtilleryTrailRing
 * WHAT IT DOES: Draws a ring that the ball of Wave Artillery leaves behind.
 * HOW: Shows from frame 3 on, turned the way the ball goes. Shrinks by 400 a frame and fades. Ends at 20.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawWaveArtilleryTrailRing(void)
{
    MATRIX world;
    MATRIX screen;
    VECTOR scale;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (task->frame > 2) {
        RotMatrixYXZ(&wave_artillery_trail_ring_turn, &world);
        MulMatrix0(&wave_artillery_way_matrix, &world, &world);
        scale.vx = scale.vy = scale.vz = 0x4000 - task->frame * 400;
        ScaleMatrix(&world, &scale);
        world.t[0] = task->place.vx;
        world.t[1] = task->place.vy;
        world.t[2] = task->place.vz;
        CompMatrix(&battle_camera_matrix, &world, &screen);
        SetRotMatrix(&screen);
        SetTransMatrix(&screen);
        SetFarColor(0, 0, 0);
        wave_artillery_trail_ring_request.fade = task->frame * 200;
        wave_artillery_packet_pointer = DrawEffectModel(&wave_artillery_trail_ring_request, battle_frame->depths, 12, wave_artillery_packet_pointer);
    }
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_shaku 801B0CC0 DrawWaveArtilleryExplosion
 * WHAT IT DOES: Moves and draws an explosion at a target.
 * HOW: Runs as a draw task and ends after the last picture of the sprite.
 * Entry: nothing; the running draw task holds place and step. Exit: the battle's packet pointer moves on.
 */
void DrawWaveArtilleryExplosion(void)
{
    MovingEffectTask *task;

    task = &drawTasks[currentDrawTask];
    PlaceScaledBillboard(&task->place, 0x4000, 0);
    wave_artillery_explosion_request.frame = task->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&wave_artillery_explosion_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->frame++;
        if (task->frame >= wave_artillery_explosion_animation.frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_shaku 801B0DAC DrawWaveArtilleryMuzzleLight
 * WHAT IT DOES: Draws the light where the power gathers.
 * HOW: Its size swells and sinks with half a sine wave; it flickers between two pictures. Ends at 40.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawWaveArtilleryMuzzleLight(void)
{
    MovingEffectTask *task;
    s16 swell;

    task = &effect_tasks[current_effect_task];
    swell = rsin(task->frame * 51) * 128 >> 12;
    PlaceScaledBillboard(&task->place, swell * 128 + 0x1000, 0);
    wave_artillery_muzzle_light_request.frame = task->frame % 2;
    wave_artillery_packet_pointer = DrawEffectSpriteFrame(&wave_artillery_muzzle_light_request, battle_frame->depths, 12, wave_artillery_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 40) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_shaku 801B10A0 RunWaveArtilleryBall
 * WHAT IT DOES: Moves and draws the ball of Wave Artillery and tears up the ground on its way.
 * HOW: Three models and a light that flickers. It leaves a ring behind every other frame. As long as it is over the ground it throws up a
 *      fragment each frame and a rock every third. Fades from frame 13 on and ends at 20.
 * Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
 */
void RunWaveArtilleryBall(void)
{
    MATRIX world;
    MATRIX screen;
    MovingEffectTask *task;
    MovingEffectTask *piece;

    task = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&wave_artillery_ball_turn, &world);
    MulMatrix0(&wave_artillery_way_matrix, &world, &world);
    ScaleMatrix(&world, &wave_artillery_ball_scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    wave_artillery_ball_request.fade = wave_artillery_ball_brightness << 4;
    wave_artillery_ball_request.model = wave_artillery_ball_model_1;
    wave_artillery_packet_pointer = DrawEffectModel(&wave_artillery_ball_request, battle_frame->depths, 12, wave_artillery_packet_pointer);
    wave_artillery_ball_request.model = wave_artillery_ball_model_2;
    wave_artillery_packet_pointer = DrawEffectModel(&wave_artillery_ball_request, battle_frame->depths, 12, wave_artillery_packet_pointer);
    wave_artillery_ball_request.model = wave_artillery_ball_model_3;
    wave_artillery_packet_pointer = DrawEffectModel(&wave_artillery_ball_request, battle_frame->depths, 12, wave_artillery_packet_pointer);
    PlaceScaledBillboard(&task->place, 0x4000, 0);
    wave_artillery_ball_light_request.colour.r = wave_artillery_ball_light_request.colour.g = wave_artillery_ball_light_request.colour.b = wave_artillery_ball_brightness * 20;
    wave_artillery_ball_light_request.frame = task->frame % 2;
    wave_artillery_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&wave_artillery_ball_light_request, battle_frame->depths, 12, wave_artillery_packet_pointer);
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        if (!(task->frame % 2)) {
            piece = &effect_tasks[StartEffectTask(DrawWaveArtilleryTrailRing)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
        }
        if (task->place.vy < 0) {
            piece = &effect_tasks[StartEffectTask(DrawWaveArtilleryFragment)];
            piece->place.vx = task->place.vx;
            piece->place.vz = task->place.vz;
            piece->place.vy = 0;
            wave_artillery_fragment_angle = rand() % 0x1000;
            piece->step.vx = rcos(wave_artillery_fragment_angle) * 120 >> 12;
            piece->step.vz = rsin(wave_artillery_fragment_angle) * 120 >> 12;
            piece->step.vy = -rand() % 300 - 50;
            piece->stepC = rand() % 7;
            if (!(task->frame % 3)) {
                piece = &effect_tasks[StartEffectTask(DrawWaveArtilleryRock)];
                piece->place.vx = task->place.vx + rand() % 4000 - 2000;
                piece->place.vz = task->place.vz + rand() % 4000 - 2000;
                piece->place.vy = 0;
                piece->stepC = rand() % 4;
            }
        }
        if (task->frame > 12) {
            wave_artillery_ball_brightness--;
        }
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}
