/* The same code as magic/m_tornado/dots_and_streaks.c, with the addresses of m_whirl (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#define PlayEffectSound effectSoundWithThreeSounds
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
extern ActorLook battleModels[];
#define TRAIL_POINTS 8                  /* a power of two */
#define MOST_WHIRLING 100
typedef struct {
    s16 state;                  /* 00: 0 in use, -1 free */
    s16 age;                    /* 02 */
    s16 radius;                 /* 04 */
    s16 height;                 /* 06: negative is up */
    s16 angle;                  /* 08 */
    s16 trailIndex;             /* 0A: which place is written next */
    SVECTOR trail[TRAIL_POINTS];    /* 0C */
} WhirlingThing;
extern WhirlingThing water_spout_drops[MOST_WHIRLING];
extern WhirlingThing *WaterSpoutDropTake(void);
extern WhirlingThing water_spout_streaks[MOST_WHIRLING];
extern WhirlingThing *WaterSpoutStreakTake(void);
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
extern s16 current_effect_task;
extern MovingEffectTask effect_tasks[];
extern s32 StartEffectTask(void (*task)(void));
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
extern s32 StartDrawTask(void (*task)(void));
extern void RunWaterSpoutDrop(WhirlingThing *dot);
extern void RunWaterSpoutDrops(void);
void RunWaterSpoutDrop(WhirlingThing *dot);
extern volatile u8 battle_paused;
extern s32 water_spout_streak_frames;
extern void RunWaterSpoutStreak(WhirlingThing *streak);
extern void RunWaterSpoutStreaks(void);
void RunWaterSpoutStreak(WhirlingThing *streak);

/*
 * @routine m_whirl 801B0020 WaterSpoutDropTake
 * WHAT IT DOES: Finds a free entry for a new drop.
 * HOW: Takes the first one that is free and sets its state, its age and the place in its tail to 0.
 * Entry: nothing. Exit: the entry, or 0 when all 100 are in use.
 */
WhirlingThing *WaterSpoutDropTake(void)
{
    s32 i;

    for (i = 0; i < MOST_WHIRLING; i++) {
        if (water_spout_drops[i].state == -1) {
            water_spout_drops[i].state = 0;
            water_spout_drops[i].age = 0;
            water_spout_drops[i].trailIndex = 0;
            return &water_spout_drops[i];
        }
    }
    return NULL;
}

/*
 * @routine m_whirl 801B07CC WaterSpoutStreakTake
 * WHAT IT DOES: Finds a free entry for a new streak.
 * HOW: Takes the first one that is free and sets its state, its age and the place in its band to 0.
 * Entry: nothing. Exit: the entry, or 0 when all 100 are in use.
 */
WhirlingThing *WaterSpoutStreakTake(void)
{
    s32 i;

    for (i = 0; i < MOST_WHIRLING; i++) {
        if (water_spout_streaks[i].state == -1) {
            water_spout_streaks[i].state = 0;
            water_spout_streaks[i].age = 0;
            water_spout_streaks[i].trailIndex = 0;
            return &water_spout_streaks[i];
        }
    }
    return NULL;
}

/*
 * @routine m_whirl 801B0844 RunWaterSpoutDrops
 * WHAT IT DOES: Runs all the drops.
 * HOW: Moves and draws each one in use. With 1 in its state the task ends when no drop is left.
 * Entry: nothing. Exit: nothing.
 */
void RunWaterSpoutDrops(void)
{
    ShownEffectTask *task;
    s32 used;
    s32 i;

    task = RUNNING_TASK;
    used = 0;
    for (i = 0; i < MOST_WHIRLING; i++) {
        if (water_spout_drops[i].state != -1) {
            RunWaterSpoutDrop(&water_spout_drops[i]);
            used++;
        }
    }
    if (task->state == 1 && !used) {
        task->state = -1;
    }
}

/*
 * @routine m_whirl 801B0910 RunWaterSpoutStreaks
 * WHAT IT DOES: Runs all the streaks, and counts the frames.
 * HOW: Moves and draws each one in use. With 1 in its state the task ends when no streak is left.
 * Entry: nothing. Exit: the count goes on; nothing is known to read it.
 */
void RunWaterSpoutStreaks(void)
{
    ShownEffectTask *task;
    s32 used;
    s32 i;

    task = RUNNING_TASK;
    used = 0;
    for (i = 0; i < MOST_WHIRLING; i++) {
        if (water_spout_streaks[i].state != -1) {
            RunWaterSpoutStreak(&water_spout_streaks[i]);
            used++;
        }
    }
    if (task->state == 1 && !used) {
        task->state = -1;
    }
    if (!battle_paused) {
        water_spout_streak_frames++;
    }
}
