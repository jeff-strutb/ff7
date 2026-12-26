/* What the sources of Sled Fang and Blood Fang share: the records of their tasks, shards and trails, and their globals. */
#ifndef FANG_LIMITS_H
#define FANG_LIMITS_H

#include "../m_hado/attack_effects.h"

#define SHARDS 222
#define TRAILS 6
#define TRAIL_POINTS 24
#define TRAIL_HEIGHT -380              /* the trails run at this height */
#define TRAIL_ANGLE 0x550               /* between two of the three trails that start together */

/* The task of a trail, of a group of shards, of a cloud of smoke, and of the timetables. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C: of a cloud; a trail has its first angle in x and its radius in z, a group of shards their number in x */
    s16 number;                 /* 14: of the trail, the first shard, or the next free trail; for a cloud its size */
    u8 unk16[10];               /* 16 */
} FangTask;

/* How far a trail runs ahead of the fangs, in the pad behind the step. */
#define TRAIL_AHEAD(task) ((task)->step.pad)

#define FANG_TASK(number) ((FangTask *)&effect_tasks[number])

/* A splinter that flies off a target. */
typedef struct {
    s16 hidden;                 /* 00: 1 once it was out of the view; only the dots look at it */
    u8 unk02[2];                /* 02 */
    SVECTOR place;              /* 04 */
    s16 stepX, stepY, stepZ;    /* 0C */
    u8 unk12[4];                /* 12 */
    s16 size;                   /* 16 */
} FangShard;

/* The last points of a trail; they go round in a list. */
typedef struct {
    s32 next;                   /* 00: where the next one goes */
    s32 first;                  /* 04: the oldest */
    s32 count;                  /* 08 */
    SVECTOR *points[TRAIL_POINTS]; /* 0C */
} FangTrail;

/* The colours of one kind of trail and how it turns. */
typedef struct {
    CVECTOR farColour;          /* 00: at the front */
    CVECTOR endColour;          /* 04: at the end */
    s32 spin;                   /* 08: how far the whole trail turns in a frame */
    s32 winding;                /* 0C: how far each step stands beyond the one before */
} FangTrailLook;

extern VECTOR fang_back_axis;
extern VECTOR fang_look_axis;
extern void *fang_packet_pointer;
extern s32 fang_attacker;
extern s32 fang_next_shard;
extern FangShard fang_shards[SHARDS];
extern FangTrail fang_trails[TRAILS];
extern SVECTOR fang_trail_points[TRAILS][TRAIL_POINTS];
extern FangTrailLook fang_trail_look;
extern FangTrailLook blood_fang_trail_look;

extern s32 RotTransPers(SVECTOR *place, u32 *screen, s32 *cue, s32 *flag);

void ClearFangTrails(void);
void AddFangTrailPoint(FangTrail *trail, SVECTOR *point);
void DrawFangTrailTask(void);
void DrawBloodFangTrailTask(void);
void StartSledFangShardsTask(void);
void StartBloodFangBurstTask(void);

#endif
