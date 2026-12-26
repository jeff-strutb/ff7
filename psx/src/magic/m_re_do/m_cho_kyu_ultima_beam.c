/* The same code as magic/m_cho_kyu/ultima_beam.c, with the addresses of m_re_do (tools/clone.py). */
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
extern ActorState battleModels[];
extern MovingEffectTask effect_tasks[];
extern void *battle_packet_pointer;
extern volatile u8 battle_paused;
extern s32 StartEffectTask(void (*task)(void));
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
extern void *AddScreenColour(s32 red, s32 green, s32 blue);
extern s16 blue_energy_screen_glow;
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
extern BattleFrame *battle_frame;
extern void *DrawEffectSpriteFrame(SpriteFrameRequest *request, u32 *order, s32 shift, void *packet);
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s16 size, s32 nearer);
typedef struct {
    u8 unk00[4];                /* 00 */
    s32 frames;                 /* 04 */
} LongAnimation;
extern MovingEffectTask drawTasks[];
extern s16 currentDrawTask;
extern LongAnimation blue_energy_unused_burst_animation;
extern SpriteFrameRequest blue_energy_unused_burst_request;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
typedef struct {
    SpriteAnimation *animation; /* 00 */
    CVECTOR colour;             /* 04 */
    u16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} TintedSpriteRequest;
extern MATRIX battle_camera_matrix;
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern MATRIX *MulMatrix(MATRIX *a, MATRIX *b);
extern TintedSpriteRequest blue_energy_fragment_request;
typedef struct {
    s32 *model;                 /* 00 */
    s32 flags;                  /* 04 */
    s16 textureScroll;          /* 08 */
    s16 fade;                   /* 0A: how far the model goes to the far colour, 0x1000 is all */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} ModelDrawRequest;
extern MATRIX *RotMatrix(SVECTOR *turn, MATRIX *m);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern VECTOR blue_energy_stone_scale;
extern ModelDrawRequest blue_energy_stone_request;
extern s32 *blue_energy_stone_models[4];
extern void *blue_energy_packets;
extern void SetFarColor(s32 r, s32 g, s32 b);
extern MATRIX *MulMatrix0(MATRIX *a, MATRIX *b, MATRIX *result);
extern s32 blue_energy_wave_model_1[];
extern s32 blue_energy_wave_model_2[];
extern s16 blue_energy_wave_brightness;
extern ModelDrawRequest blue_energy_wave_request;
extern SVECTOR blue_energy_wave_turn;
extern MATRIX blue_energy_ball_matrix;

/*
 * @routine m_re_do 801B04C8 RunBlueEnergyScreen
 * WHAT IT DOES: Lets the whole screen glow blue while the ball flies.
 * HOW: The glow gets stronger by 15 a frame for 16 frames, stays, gets weaker again from frame 35 on and ends at 50.
 * Entry: nothing; the running task counts the frames. Exit: the battle's packet pointer moves on.
 */
void RunBlueEnergyScreen(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    battle_packet_pointer = AddScreenColour(0, 0, blue_energy_screen_glow);
    if (!battle_paused) {
        if (task->frame < 16) {
            blue_energy_screen_glow += 15;
        }
        if (task->frame > 34) {
            blue_energy_screen_glow -= 15;
        }
        task->frame++;
        if (task->frame == 50) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_re_do 801B05A8 DrawBlueEnergyUnusedBurst
 * WHAT IT DOES: Draws a burst that stays in its place.
 * HOW: Runs as a draw task and ends after the last picture of the sprite. Nothing in this program starts it.
 * Entry: nothing; the running draw task holds the place. Exit: the battle's packet pointer moves on.
 */
void DrawBlueEnergyUnusedBurst(void)
{
    MovingEffectTask *task;
    s32 frames;

    task = &drawTasks[currentDrawTask];
    PlaceScaledBillboard(&task->place, 0x2800, 0);
    blue_energy_unused_burst_request.frame = task->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&blue_energy_unused_burst_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        frames = blue_energy_unused_burst_animation.frames;
        task->frame++;
        if (task->frame >= frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_re_do 801B0664 DrawBlueEnergyFragment
 * WHAT IT DOES: Draws one glowing piece that the ball throws up from the ground and moves it on.
 * HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight and made twice as large. It falls,
 *      bounces off the ground and gets darker in its last 8 frames. It ends after 20 frames.
 * Entry: nothing; the running task holds the place, the way, the turn in valueC and the picture in stepC. Exit: the battle's packet pointer
 *        moves on.
 */
void DrawBlueEnergyFragment(void)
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
    size.m[0][0] = size.m[1][1] = size.m[2][2] = 0x2000;
    RotMatrixYXZ(&turn, &turned);
    MulMatrix(&size, &turned);
    SetRotMatrix(&size);
    SetTransMatrix(&size);
    blue_energy_fragment_request.frame = piece->stepC;
    blue_energy_fragment_request.colour.cd = light == 8 ? 0x2C : 0x2E;
    blue_energy_fragment_request.colour.r = blue_energy_fragment_request.colour.g = blue_energy_fragment_request.colour.b = light << 4;
    battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&blue_energy_fragment_request, battle_frame->depths, 12, battle_packet_pointer);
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
 * @routine m_re_do 801B0880 DrawBlueEnergyStone
 * WHAT IT DOES: Draws one rock that the ball tears out of the ground.
 * HOW: One of four models. It rises by 200 a frame and turns, and ends at 20.
 * Entry: nothing; the running task holds the place, the turn in valueC and the model in stepC. Exit: the packet pointer moves on.
 */
void DrawBlueEnergyStone(void)
{
    MATRIX world;
    MATRIX screen;
    SVECTOR turn;
    MovingEffectTask *rock;

    turn.vx = turn.vy = 0;
    rock = &effect_tasks[current_effect_task];
    turn.vz = rock->valueC;
    RotMatrix(&turn, &world);
    ScaleMatrix(&world, &blue_energy_stone_scale);
    world.t[0] = rock->place.vx;
    world.t[1] = rock->place.vy;
    world.t[2] = rock->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    blue_energy_stone_request.fade = 128 - rock->frame * 6;
    blue_energy_stone_request.model = blue_energy_stone_models[rock->stepC];
    blue_energy_packets = DrawEffectModel(&blue_energy_stone_request, battle_frame->depths, 12, blue_energy_packets);
    if (!battle_paused) {
        rock->place.vy -= 200;
        rock->valueC += 0x100;
        rock->frame++;
        if (rock->frame == 20) {
            rock->state = -1;
        }
    }
}

/*
 * @routine m_re_do 801B0EAC DrawBlueEnergyShockWave
 * WHAT IT DOES: Draws the wave that shoots out from the attacker when the ball is fired.
 * HOW: Two models, turned the way the ball goes. They get longer by 900 a frame and thinner by 300. They fade from frame 13 on and end at 20.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawBlueEnergyShockWave(void)
{
    MATRIX world;
    MATRIX screen;
    VECTOR scale;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&blue_energy_wave_turn, &world);
    MulMatrix0(&blue_energy_ball_matrix, &world, &world);
    scale.vx = scale.vz = 0x4000 - task->frame * 300;
    scale.vy = task->frame * 900;
    ScaleMatrix(&world, &scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    SetFarColor(0, 0, 0);
    blue_energy_wave_request.fade = 0x1000 - blue_energy_wave_brightness * 256;
    blue_energy_wave_request.model = blue_energy_wave_model_1;
    blue_energy_packets = DrawEffectModel(&blue_energy_wave_request, battle_frame->depths, 12, blue_energy_packets);
    blue_energy_wave_request.model = blue_energy_wave_model_2;
    blue_energy_packets = DrawEffectModel(&blue_energy_wave_request, battle_frame->depths, 12, blue_energy_packets);
    if (!battle_paused) {
        if (task->frame > 12) {
            blue_energy_wave_brightness--;
        }
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}
