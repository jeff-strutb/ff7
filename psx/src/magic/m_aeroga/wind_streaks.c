/* Aeroga: streaks of wind that turn round the target. Each is a strip between two points; the strips lie in one table,
 * and small tasks that go round in a circle add new ones. */
#include "ff7.h"

#define STREAKS 200
#define HALF_HEIGHT 50

typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    s16 x, y, z, valueA;        /* 04 */
    s16 stepX, stepY, stepZ;    /* 0C */
    s16 valueB;                 /* 12 */
    s16 valueC;                 /* 14 */
    s16 stepC;                  /* 16 */
    s16 valueD;                 /* 18 */
    s16 stepD;                  /* 1A */
    s16 target;                 /* 1C */
    s16 otherActor;             /* 1E */
} MovingEffectTask;

/* The task that goes round and leaves streaks behind it. */
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    s16 x, y, z, valueA;        /* 04: the middle of the circle */
    u8 unk0C[8];                /* 0C */
    s16 angle;                  /* 14 */
    s16 radius;                 /* 16 */
    s16 growth;                 /* 18: added to the radius at each step */
    u8 unk1A[6];                /* 1A */
} CirclingEffectTask;

typedef struct {
    s16 used;                   /* 00 */
    s16 age;                    /* 02 */
    SVECTOR from;               /* 04 */
    SVECTOR to;                 /* 0C */
} WindStreak;

typedef struct { s16 red, green, blue; } StreakColour;

/* A colour of a drawing command and the byte after it, set as one word. */
#define setColour0(p, c) (*(u32 *)&(p)->r0 = (c))
#define setColour1(p, c) (*(u32 *)&(p)->r1 = (c))
#define setColour2(p, c) (*(u32 *)&(p)->r2 = (c))
#define setColour3(p, c) (*(u32 *)&(p)->r3 = (c))

typedef struct {
    u8 screen[0x70];            /* 0000: what the picture is drawn with */
    u32 depths[0x1000];         /* 0070 */
} BattleFrame;

typedef struct {
    u8 unk000[0x2B];
    u8 centerPart;              /* 02B */
    u8 unk02C[0xB70];
} ActorState;

extern s16 current_effect_task;
extern BattleFrame *battle_frame;
extern ActorState battleModels[];
extern MovingEffectTask effect_tasks[];
extern volatile u8 battle_paused;
extern MATRIX battle_camera_matrix;
extern s16 wind_brightness;
extern s16 wind_over;
extern StreakColour wind_colours[];
extern s16 wind_heights[];
extern WindStreak wind_streaks[STREAKS];
extern POLY_G4 *wind_packet_pointer;

extern s32 rand(void);
extern s32 rsin(s32 angle);
extern s32 rcos(s32 angle);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern s32 RotAverage4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, u32 *sa, u32 *sb, u32 *sc, u32 *sd, s32 *depth, s32 *flag);
extern void AddPrim(u32 *order, void *packet);
extern s32 StartEffectTask(void (*task)(void));
extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 volume);
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern void ForEachTarget(s32 targets, s32 arg1, s32 pause, void (*start)(s32 target));
extern void ShowTargetHit(s32 target);
extern void AeroPacketBufferTask(void);

/*
 * @routine m_aeroga 801B008C DrawSpiralBandPiece
 * WHAT IT DOES: Draws one streak of wind and makes it older.
 * HOW: A strip as high as 100 between the streak's two points. Its two ends take neighbouring colours of a table of
 *      seven, so the colours run along the streak; all of them are dimmed together. It goes after 8 frames.
 * Entry: the streak. Exit: the packet pointer moves on; a streak that is over gives its place back.
 */
void DrawSpiralBandPiece(WindStreak *streak)
{
    SVECTOR top0;
    SVECTOR top1;
    SVECTOR bottom0;
    SVECTOR bottom1;
    CVECTOR near;
    CVECTOR far;
    s32 fade;
    s32 flag;
    s32 depth;
    POLY_G4 *packet;
    u32 code;

    code = 0x3A000000;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    top0.vx = streak->from.vx;
    top0.vy = streak->from.vy - HALF_HEIGHT;
    top0.vz = streak->from.vz;
    top1.vx = streak->to.vx;
    top1.vy = streak->to.vy - HALF_HEIGHT;
    top1.vz = streak->to.vz;
    bottom0.vx = streak->from.vx;
    bottom0.vy = streak->from.vy + HALF_HEIGHT;
    bottom0.vz = streak->from.vz;
    bottom1.vx = streak->to.vx;
    bottom1.vy = streak->to.vy + HALF_HEIGHT;
    bottom1.vz = streak->to.vz;
    packet = wind_packet_pointer;
    depth = RotAverage4(&top0, &top1, &bottom0, &bottom1, (u32 *)&packet->x0, (u32 *)&packet->x1, (u32 *)&packet->x2, (u32 *)&packet->x3, &fade, &flag);
    if (depth > 0) {
        near.r = wind_colours[streak->age % 7].red * wind_brightness >> 1;
        near.g = wind_colours[streak->age % 7].green * wind_brightness >> 1;
        near.b = wind_colours[streak->age % 7].blue * wind_brightness >> 1;
        far.r = wind_colours[(streak->age + 1) % 7].red * wind_brightness >> 1;
        far.g = wind_colours[(streak->age + 1) % 7].green * wind_brightness >> 1;
        far.b = wind_colours[(streak->age + 1) % 7].blue * wind_brightness >> 1;
        packet->tag = 0x08000000;
        setColour0(packet, setColour2(packet, code | near.r | near.g << 8 | near.b << 16));
        setColour1(packet, setColour3(packet, code | far.r | far.g << 8 | far.b << 16));
        AddPrim(&battle_frame->depths[depth >> 2], packet);
        wind_packet_pointer = packet + 1;
    }
    if (!battle_paused) {
        streak->age += 2;
        if (streak->age >= 16) {
            streak->used = 0;
        }
    }
}

/*
 * @routine m_aeroga 801B04E8 DrawSpiralBandPieces
 * WHAT IT DOES: Draws all streaks of wind there are.
 * HOW: Goes through the table and passes over the free places.
 * Entry: nothing. Exit: nothing.
 */
void DrawSpiralBandPieces(void)
{
    s32 i;

    for (i = 0; i < STREAKS; i++) {
        if (wind_streaks[i].used) {
            DrawSpiralBandPiece(&wind_streaks[i]);
        }
    }
}

/*
 * @routine m_aeroga 801B055C NewSpiralBandPiece
 * WHAT IT DOES: Finds a place for a new streak.
 * HOW: Takes the first free one of the table and marks it.
 * Entry: nothing. Exit: the streak, or 0 when all are in use.
 */
WindStreak *NewSpiralBandPiece(void)
{
    s32 i;

    for (i = 0; i < STREAKS; i++) {
        if (!wind_streaks[i].used) {
            wind_streaks[i].used = 1;
            return &wind_streaks[i];
        }
    }
    return 0;
}

/*
 * @routine m_aeroga 801B05A8 WindSpiralBand
 * WHAT IT DOES: Goes round the target and leaves two streaks behind it in every frame.
 * HOW: Each step turns by a sixteenth of the circle and widens it. The older of the two streaks starts one step further on in
 *      its colours. It ends when the effect says that no more streaks are wanted.
 * Entry: nothing; the running task holds its circle. Exit: nothing.
 */
void WindSpiralBand(void)
{
    SVECTOR here;
    SVECTOR before;
    CirclingEffectTask *task;
    WindStreak *streak;
    s16 i;

    task = (CirclingEffectTask *)&effect_tasks[current_effect_task];
    if (!battle_paused) {
        for (i = 0; i < 2; i++) {
            before.vx = rcos(task->angle) * task->radius >> 12;
            before.vz = rsin(task->angle) * task->radius >> 12;
            task->angle += 0x100;
            task->radius += task->growth;
            here.vx = rcos(task->angle) * task->radius >> 12;
            here.vz = rsin(task->angle) * task->radius >> 12;
            streak = NewSpiralBandPiece();
            if (streak) {
                streak->from.vx = here.vx + task->x;
                streak->from.vy = task->y;
                streak->from.vz = here.vz + task->z;
                streak->to.vx = before.vx + task->x;
                streak->to.vy = task->y;
                streak->to.vz = before.vz + task->z;
                streak->age = 1 - i;
            }
        }
        if (wind_over) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_aeroga 801B0754 RunSpiralBands
 * WHAT IT DOES: Runs the wind at one target.
 * HOW: Draws the streaks. In the first 16 frames it starts a circling task in every second frame, each at another height
 *      and widest in the middle. The target is hit in frame 50; from frame 45 on the colours dim, and
 *      frame 60 ends everything.
 * Entry: nothing; the running task holds the place and the target. Exit: nothing.
 */
void RunSpiralBands(void)
{
    MovingEffectTask *task;
    CirclingEffectTask *circle;
    s16 height;
    s32 chance;

    task = &effect_tasks[current_effect_task];
    DrawSpiralBandPieces();
    if (!battle_paused) {
        if (task->frame >= 0 && task->frame < 16 && !(task->frame % 2)) {
            circle = (CirclingEffectTask *)&effect_tasks[StartEffectTask(WindSpiralBand)];
            height = wind_heights[task->frame >> 1] * 128;
            circle->x = task->stepX;
            chance = rand();
            circle->y = task->stepY + height;
            circle->y = chance % 100 + circle->y - 562;
            circle->z = task->stepZ;
            circle->radius = (rsin(height * 2) * 600 >> 12) + 200;
            circle->growth = (rsin(height * 2) * 5 >> 12) + 5;
            circle->angle = rand() % 4096;
        }
        if (task->frame == 50) {
            ShowTargetHit(task->target);
        }
        if (task->frame >= 45) {
            wind_brightness--;
        }
        task->frame++;
        if (task->frame == 60) {
            wind_over = 1;
            task->state = -1;
        }
    }
}

/*
 * @routine m_aeroga 801B095C StartSpiralBandsOnTarget
 * WHAT IT DOES: Starts the wind at one target.
 * HOW: The task takes the place of the target's middle bone; the spell's sound plays on the target's side.
 * Entry: the target. Exit: nothing.
 */
void StartSpiralBandsOnTarget(s32 target)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunSpiralBands)];
    GetActorBonePosition(target, battleModels[target].centerPart, (SVECTOR *)&task->stepX);
    task->target = target;
    PlayBattleSoundAtActor(163, target, 64);
}

/*
 * @routine m_aeroga 801B09F0 AerogaStart
 * WHAT IT DOES: Starts Aeroga.
 * HOW: Starts the task for the drawing memory, starts the wind at each target four frames apart, and empties the
 *      table of streaks.
 * Entry: the targets as bits, the action's number for the battle. Exit: nothing.
 */
void AerogaStart(s32 targets, s32 action)
{
    s32 i;

    StartEffectTask(AeroPacketBufferTask);
    ForEachTarget(targets, action, 4, StartSpiralBandsOnTarget);
    for (i = 0; i < STREAKS; i++) {
        wind_streaks[i].used = 0;
    }
}
