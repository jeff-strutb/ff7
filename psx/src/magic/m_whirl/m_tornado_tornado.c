/* The same code as magic/m_tornado/tornado.c, with the addresses of m_whirl (tools/clone.py). */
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
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
extern s32 StartEffectTask(void (*task)(void));
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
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
extern s32 StartDrawTask(void (*task)(void));
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    u8 unk04[4];                /* 04 */
    SVECTOR place;              /* 08 */
    u8 unk10[0x10];             /* 10 */
} FunnelTask;
extern s32 water_spout_whirl_model[];
extern s32 water_spout_second_whirl_model[];
extern ModelDrawRequest water_spout_whirl_request;
extern SVECTOR water_spout_whirl_turn;
extern void *water_spout_packet_pointer;
extern void DrawWaterSpoutWhirl(void);
#define FUNNEL_SIZE 0x1500
extern s32 rand(void);
extern u8 stage_colour_red;
extern u8 stage_colour_green;
extern u8 stage_colour_blue;
extern void FadeStageBrightness(s32 level, s32 frames);
extern void ShowTargetHit(s32 target);
#define TRAIL_POINTS 8                  /* a power of two */
typedef struct {
    s16 state;                  /* 00: 0 in use, -1 free */
    s16 age;                    /* 02 */
    s16 radius;                 /* 04 */
    s16 height;                 /* 06: negative is up */
    s16 angle;                  /* 08 */
    s16 trailIndex;             /* 0A: which place is written next */
    SVECTOR trail[TRAIL_POINTS];    /* 0C */
} WhirlingThing;
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    s16 target;                 /* 04 */
    s16 attacker;               /* 06 */
    u8 unk08[0x18];             /* 08 */
} TornadoTask;
extern MovingEffectTask *water_spout_drops_task;
extern MovingEffectTask *water_spout_streaks_task;
extern FunnelTask *water_spout_whirl_task;
extern SVECTOR water_spout_centre;
extern s32 water_spout_brightness;
extern WhirlingThing *WaterSpoutDropTake(void);
extern WhirlingThing *WaterSpoutStreakTake(void);
extern void RunWaterSpoutDrops(void);
extern void RunWaterSpoutStreaks(void);
extern void RunWaterSpout(void);
#define WHIRL_FRAME 4                   /* the funnel and all that whirls begin */
#define WHIRL_FRAMES 30
#define FADE_FRAMES 15
void DrawWaterSpoutWhirl(void);
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern s32 GetSoundPan(SVECTOR *place);
#define MOST_WHIRLING 100
extern WhirlingThing water_spout_drops[MOST_WHIRLING];
extern WhirlingThing water_spout_streaks[MOST_WHIRLING];
extern void StartWaterSpoutAtTarget(s32 target, s32 attacker);
void RunWaterSpout(void);
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 stepX;                  /* 0C */
    s16 stepY;                  /* 0E: often an angle */
    s16 stepZ;                  /* 10 */
    s16 valueB;                 /* 12: often how fast that angle grows */
    s16 valueC;                 /* 14 */
    s16 stepC;                  /* 16 */
    s16 valueD;                 /* 18 */
    s16 stepD;                  /* 1A */
    s16 valueE;                 /* 1C: often which one of several it is */
    s16 valueF;                 /* 1E */
} ShownEffectTask;
#define RUNNING_TASK ((ShownEffectTask *)&effect_tasks[current_effect_task])
extern s16 effect_task_count;
extern u8 water_spout_packet_buffers[2][0x10000];
extern void WaterSpoutPacketBufferTask(void);
extern void EffectTexturesLoad(u8 *textures, s32 slot, s32 x, s32 y);
extern u8 water_spout_textures[];
void StartWaterSpoutAtTarget(s32 target, s32 attacker);
void WaterSpoutPacketBufferTask(void);

/*
 * @routine m_whirl 801B0A08 DrawWaterSpoutWhirl
 * WHAT IT DOES: Draws the whirl of water, two models one in the other.
 * HOW: It opens in 15 frames and then gets wider and higher for 30 while its fade goes back. It turns by a 32nd of a turn in each frame.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawWaterSpoutWhirl(void)
{
    FunnelTask *task;
    MATRIX *matrix;
    VECTOR *scale;
    s32 time;

    matrix = (MATRIX *)0x1F800000;
    scale = (VECTOR *)0x1F800020;
    task = (FunnelTask *)&effect_tasks[current_effect_task];
    time = task->frame;
    if (time < 15) {
        water_spout_whirl_request.fade = time * 128 / 15;
        scale->vx = scale->vz = time * FUNNEL_SIZE / 15;
        scale->vy = FUNNEL_SIZE;
    } else {
        time -= 15;
        if (time < 0) {
            water_spout_whirl_request.fade = 128;
            scale->vx = scale->vz = FUNNEL_SIZE;
            scale->vy = FUNNEL_SIZE;
        } else if (time < 30) {
            water_spout_whirl_request.fade = time * -128 / 30 + 128;
            scale->vx = scale->vz = (time << 12) / 30 + FUNNEL_SIZE;
            scale->vy = (time << 12) / 30 + FUNNEL_SIZE;
        } else {
            task->state = -1;
            return;
        }
    }
    RotMatrixYXZ(&water_spout_whirl_turn, matrix);
    ScaleMatrix(matrix, scale);
    matrix->t[0] = task->place.vx;
    matrix->t[1] = 0;
    matrix->t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    water_spout_whirl_request.model = water_spout_whirl_model;
    DRAW_MODEL(&water_spout_whirl_request, water_spout_packet_pointer);
    water_spout_whirl_request.model = water_spout_second_whirl_model;
    DRAW_MODEL(&water_spout_whirl_request, water_spout_packet_pointer);
    if (!battle_paused) {
        water_spout_whirl_turn.vy += 128;
        task->frame++;
    }
}

/*
 * @routine m_whirl 801B0C78 RunWaterSpout
 * WHAT IT DOES: Leads the attack on one target.
 * HOW: The stage goes dark at once. In frame 4 the whirl and the tasks for the drops and the streaks begin. For 30 frames there is a new drop in each
 *      and a new streak in every fifth, far out at a random angle. The target is shown as hit in frame 34, and in the 15 frames from there all that
 *      whirls gets darker.
 * Entry: nothing; the running task holds the target. Exit: nothing.
 */
void RunWaterSpout(void)
{
    TornadoTask *task;
    WhirlingThing *streak;
    WhirlingThing *dot;
    s32 time;

    task = (TornadoTask *)&effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == WHIRL_FRAME) {
            water_spout_drops_task = &effect_tasks[StartEffectTask(RunWaterSpoutDrops)];
            water_spout_drops_task->state = 0;
            water_spout_streaks_task = &effect_tasks[StartEffectTask(RunWaterSpoutStreaks)];
            water_spout_streaks_task->state = 0;
            water_spout_whirl_task = (FunnelTask *)&effect_tasks[StartEffectTask(DrawWaterSpoutWhirl)];
            water_spout_whirl_task->place = water_spout_centre;
        }
        if (task->frame == WHIRL_FRAME + WHIRL_FRAMES) {
            ShowTargetHit(task->target);
        }
        if (!task->frame) {
            FadeStageBrightness(0x400, 4);
            stage_colour_red = 0;
            stage_colour_green = 0;
            stage_colour_blue = 0;
        }
        time = task->frame - WHIRL_FRAME;
        if (time >= 0) {
            if (time < WHIRL_FRAMES) {
                if (!(time % 5)) {
                    streak = WaterSpoutStreakTake();
                    if (streak) {
                        streak->radius = rand() % 1000 + 5000;
                        streak->height = 0;
                        streak->angle = rand() & 0xFFF;
                    }
                }
                dot = WaterSpoutDropTake();
                if (dot) {
                    dot->radius = rand() % 1000 + 5000;
                    dot->height = 0;
                    dot->angle = rand() & 0xFFF;
                    dot->state = 0;
                }
            } else {
                time -= WHIRL_FRAMES;
                if (time < FADE_FRAMES) {
                    water_spout_brightness = time * -0x1000 / FADE_FRAMES + 0x1000;
                } else {
                    water_spout_drops_task->state = -1;
                    water_spout_streaks_task->state = -1;
                }
            }
        }
        if (task->frame == WHIRL_FRAME + WHIRL_FRAMES + FADE_FRAMES) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_whirl 801B0F4C StartWaterSpoutAtTarget
 * WHAT IT DOES: Starts the attack on one target.
 * HOW: All drops and streaks are free at first. The whirl stands on the ground below the middle of the target's body.
 * Entry: the target, the attacker. Exit: nothing.
 */
void StartWaterSpoutAtTarget(s32 target, s32 attacker)
{
    TornadoTask *task;
    s32 i;

    for (i = 0; i < MOST_WHIRLING; i++) {
        water_spout_drops[i].state = -1;
    }
    for (i = 0; i < MOST_WHIRLING; i++) {
        water_spout_streaks[i].state = -1;
    }
    GetActorBonePosition(target, battleModels[target].centerPart, &water_spout_centre);
    water_spout_centre.vy = 0;
    water_spout_brightness = 0x1000;
    task = (TornadoTask *)&effect_tasks[StartEffectTask(RunWaterSpout)];
    task->target = target;
    task->attacker = attacker;
    PlayEffectSound(32, GetSoundPan(&water_spout_centre), 78);
}

/*
 * @routine m_whirl 801B105C WaterSpoutPacketBufferTask
 * WHAT IT DOES: Gives the attack the buffer it may fill with packets in this frame, while anything else of it runs.
 * HOW: Changes between two buffers, as the other one is still being drawn. When it is the only task left the stage gets its light back and the
 *      task ends.
 * Entry: nothing. Exit: the packet pointer.
 */
void WaterSpoutPacketBufferTask(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    water_spout_packet_pointer = water_spout_packet_buffers[task->frame];
    task->frame ^= 1;
    if (effect_task_count < 2) {
        FadeStageBrightness(0, 4);
        task->state = -1;
    }
}

/*
 * @routine m_whirl 801B10E0 WaterSpoutTargetsStart
 * WHAT IT DOES: Starts the attack.
 * HOW: Loads the textures, starts the task that gives the attack its packets, and lets it start on each target, 90 frames apart.
 * Entry: the targets as bits, the attacker. Exit: nothing.
 */
void WaterSpoutTargetsStart(s32 targets, s32 attacker)
{
    EffectTexturesLoad(water_spout_textures, 0, 0, 0);
    StartEffectTask(WaterSpoutPacketBufferTask);
    ForEachTarget(targets, attacker, 90, StartWaterSpoutAtTarget);
}
