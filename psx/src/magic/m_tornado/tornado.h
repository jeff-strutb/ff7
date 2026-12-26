/* The spell Tornado: a funnel over the target, and dots and streaks that whirl into it. */
#ifndef TORNADO_H
#define TORNADO_H

#include "../m_raise/spell_calls.h"

#define TRAIL_POINTS 8                  /* a power of two */
#define MOST_WHIRLING 100

/* A dot or a streak, with its last places behind it. */
typedef struct {
    s16 state;                  /* 00: 0 in use, -1 free */
    s16 age;                    /* 02 */
    s16 radius;                 /* 04 */
    s16 height;                 /* 06: negative is up */
    s16 angle;                  /* 08 */
    s16 trailIndex;             /* 0A: which place is written next */
    SVECTOR trail[TRAIL_POINTS];    /* 0C */
} WhirlingThing;

/* The task that leads the spell. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    s16 target;                 /* 04 */
    s16 attacker;               /* 06 */
    u8 unk08[0x18];             /* 08 */
} TornadoTask;

/* The task that draws the funnel. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    u8 unk04[4];                /* 04 */
    SVECTOR place;              /* 08 */
    u8 unk10[0x10];             /* 10 */
} FunnelTask;

extern s16 effect_task_count;

extern u8 tornado_textures[];
extern s32 tornado_funnel_model[];
extern s32 tornado_second_funnel_model[];
extern s32 tornado_streak_frames;
extern SpriteRectRequest tornado_dot_request;
extern ModelDrawRequest tornado_funnel_request;
extern SVECTOR tornado_funnel_turn;
extern MovingEffectTask *tornado_dots_task;
extern MovingEffectTask *tornado_streaks_task;
extern FunnelTask *tornado_funnel_task;
extern SVECTOR tornado_centre;
extern s32 tornado_brightness;
extern WhirlingThing tornado_dots[MOST_WHIRLING];
extern WhirlingThing tornado_streaks[MOST_WHIRLING];
extern u8 tornado_packets[2][0x10000];
extern void *tornado_packet;

extern s32 RotAverage4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, s16 *sa, s16 *sb, s16 *sc, s16 *sd, s32 *cue, s32 *flag);

extern WhirlingThing *NewTornadoDot(void);
extern void DrawTornadoDot(WhirlingThing *dot);
extern void DrawTornadoStreak(WhirlingThing *streak);
extern WhirlingThing *NewTornadoStreak(void);
extern void RunTornadoDots(void);
extern void RunTornadoStreaks(void);
extern void DrawTornadoFunnel(void);
extern void RunTornado(void);
extern void StartTornadoOnTarget(s32 target, s32 attacker);
extern void TornadoPacketBufferTask(void);

#endif
