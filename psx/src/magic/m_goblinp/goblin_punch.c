/* The enemy skill Goblin Punch: sparks at the target, then a flash and a burst of bright lines. */
#include "../m_gas/attack_calls.h"

#define SHARDS 222
#define SHARDS_PER_FRAME 18
#define WIDEST 1266

/* One line of the burst. The lines go round in a list. */
typedef struct {
    SVECTOR place;              /* 00 */
    SVECTOR line;               /* 08: from the place to the line's other end */
    SVECTOR step;               /* 10 */
} PunchShard;

/* The course of the punch. */
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04: the target's middle */
    s16 radius;                 /* 0C: round the middle of the target */
    s16 width;                  /* 0E: twice the radius */
    s16 bottom;                 /* 10: how far below the middle the sparks begin */
    s16 height;                 /* 12 */
    s16 lineLength;             /* 14 */
    s16 speed;                  /* 16 */
    u8 unk18[8];                /* 18 */
} PunchTask;

/* What the lines are drawn with, in the fast RAM. */
typedef struct {
    u8 unk00[4];                /* 00 */
    s32 cue;                    /* 04 */
    s32 depth;                  /* 08 */
    s32 flag;                   /* 0C */
    u32 colour;                 /* 10 */
    u32 endColour;              /* 14 */
    u32 shownColour;            /* 18 */
    u32 shownEndColour;         /* 1C */
    SVECTOR end;                /* 20 */
} ShardWork;

extern u8 goblin_punch_textures[];
extern TintedSpriteRequest goblin_punch_spark_sprite;
extern TintedSpriteRequest goblin_punch_flash_sprite;
extern void *goblin_punch_packets;
extern s32 *goblin_punch_packet_task;
extern s32 goblin_punch_target;
extern s32 goblin_punch_next_shard;
extern PunchShard goblin_punch_shards[];

extern void DpqColor(u32 *colour, s32 cue, u32 *result);
extern s32 RotTransPers(SVECTOR *place, u32 *screen, s32 *cue, s32 *flag);
extern s32 VectorNormal(VECTOR *v, VECTOR *unit);

extern void GoblinPunchPacketBufferTask(void);

/*
 * @routine m_goblinp 801B0074 DrawGoblinPunchSpark
 * WHAT IT DOES: Draws one spark at the target.
 * HOW: A sprite that faces the camera, for two frames; it is half as large in the second. The second and the fifth spark make the screen white for
 *      the first of them.
 * Entry: nothing; the running task holds the place, the size in step.vx and the spark's number in valueD. Exit: the packet pointer moves on.
 */
void DrawGoblinPunchSpark(void)
{
    MovingEffectTask *spark;
    s16 size;

    spark = &effect_tasks[current_effect_task];
    if (spark->frame) {
        size = spark->step.vx >> 1;
    } else {
        size = spark->step.vx;
    }
    PlaceScaledBillboard(&spark->place, size, 0);
    DRAW_SPRITE(&goblin_punch_spark_sprite, goblin_punch_packets);
    if (spark->frame >= 1) {
        spark->state = -1;
    }
    if (!battle_paused) {
        if (spark->valueD == 2 || spark->valueD == 5) {
            if (spark->frame) {
                FadeScreenFromWhite(1);
            } else {
                FadeScreenToWhite(1);
            }
        }
        spark->frame++;
    }
}

/*
 * @routine m_goblinp 801B0188 DrawGoblinPunchShards
 * WHAT IT DOES: Draws the 18 lines of one frame's burst and moves them on.
 * HOW: Each line goes from its place to its other end; both ends have their own colour, and both fade to black over 8 frames.
 * Entry: nothing; the running task holds the first line's number in valueD. Exit: the packet pointer moves on.
 */
void DrawGoblinPunchShards(void)
{
    VECTOR spare;               /* never used; the original keeps room for it */
    MovingEffectTask *burst;
    ShardWork *work;
    LINE_G2 *line;
    s32 fade;
    s32 n;
    s32 i;

    burst = &effect_tasks[current_effect_task];
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    line = goblin_punch_packets;
    work = (ShardWork *)0x1F800000;
    fade = burst->frame * 0x200;
    SetFarColor(0, 0, 0);
    work->colour = 0x1C1450;
    work->endColour = 0x6050F0;
    DpqColor(&work->colour, fade, &work->shownColour);
    DpqColor(&work->endColour, fade, &work->shownEndColour);
    ((CVECTOR *)&work->shownColour)->cd = 0x52;
    n = burst->valueD;
    for (i = 0; i < SHARDS_PER_FRAME; i++) {
        work->end.vx = goblin_punch_shards[n].place.vx + goblin_punch_shards[n].line.vx;
        work->end.vy = goblin_punch_shards[n].place.vy + goblin_punch_shards[n].line.vy;
        work->end.vz = goblin_punch_shards[n].place.vz + goblin_punch_shards[n].line.vz;
        work->depth = RotTransPers(&goblin_punch_shards[n].place, (u32 *)&line->x0, &work->cue, &work->flag);
        RotTransPers(&work->end, (u32 *)&line->x1, &work->cue, &work->flag);
        setlen(line, 4);
        setColour0(line, work->shownColour);
        setColour1(line, work->shownEndColour);
        addPrim(&battle_frame->depths[work->depth >> 2], line);
        if (!battle_paused) {
            goblin_punch_shards[n].place.vx += goblin_punch_shards[n].step.vx;
            goblin_punch_shards[n].place.vy += goblin_punch_shards[n].step.vy;
            goblin_punch_shards[n].place.vz += goblin_punch_shards[n].step.vz;
        }
        n++;
        if (n >= SHARDS) {
            n = 0;
        }
        line++;
    }
    goblin_punch_packets = line;
    if (burst->frame >= 8) {
        burst->state = -1;
    }
    if (!battle_paused) {
        burst->frame++;
    }
}

/*
 * @routine m_goblinp 801B0518 DrawGoblinPunchFlash
 * WHAT IT DOES: Draws the flash of the last blow.
 * HOW: An animated sprite that faces the camera and stands a quarter of its size nearer to it. It ends in frame 11.
 * Entry: nothing; the running task holds the place and, in step.vx, the size. Exit: the packet pointer moves on.
 */
void DrawGoblinPunchFlash(void)
{
    MovingEffectTask *flash;

    flash = &effect_tasks[current_effect_task];
    goblin_punch_flash_sprite.frame = flash->frame;
    PlaceScaledBillboard(&flash->place, flash->step.vx, -(flash->step.vx >> 2));
    DRAW_SPRITE(&goblin_punch_flash_sprite, goblin_punch_packets);
    if (flash->frame >= 11) {
        flash->state = -1;
    }
    if (!battle_paused) {
        flash->frame++;
    }
}

/*
 * @routine m_goblinp 801B05E4 RunGoblinPunch
 * WHAT IT DOES: Runs Goblin Punch.
 * HOW: Frames 1 to 7 start one spark each at a random place on the target. Frames 8 to 10 put 18 lines each into the list and start the task that
 *      draws them: their ways are random but lean to one side, and length and speed follow from the way. Frame 9 starts the flash and hits the
 *      target; the screen goes white in frame 9 and comes back from frame 10 on. The task ends in frame 24. It stands still while the battle is
 *      paused.
 * Entry: nothing; the running task holds the target's place and measures. Exit: nothing.
 */
void RunGoblinPunch(void)
{
    VECTOR way;
    VECTOR lean;
    PunchTask *task;
    MovingEffectTask *started;
    s32 sum;
    s32 speed;
    s32 n;
    s32 i;

    if (!battle_paused) {
        task = (PunchTask *)&effect_tasks[current_effect_task];
        if (task->frame >= 1 && task->frame <= 7) {
            started = &effect_tasks[StartEffectTask(DrawGoblinPunchSpark)];
            started->place.vx = task->place.vx + rand() % task->width - task->radius;
            started->place.vy = task->place.vy - rand() % task->height + task->bottom;
            started->place.vz = task->place.vz + rand() % task->width - task->radius;
            i = (task->radius << 12) / 400;
            n = rand() % 0x1000 + 0x800;
            started->step.vx = i * n >> 12;
            started->valueD = task->frame;
        }
        if (task->frame >= 8 && task->frame <= 10) {
            if (task->frame == 9) {
                FadeScreenToWhite(1);
            }
            if (task->frame == 10) {
                FadeScreenFromWhite(4);
            }
            n = goblin_punch_next_shard;
            effect_tasks[StartEffectTask(DrawGoblinPunchShards)].valueD = n;
            lean.vx = rand() % task->width - task->radius;
            lean.vy = rand() % task->width - task->radius;
            lean.vz = rand() % task->width - task->radius;
            for (i = 0; i < SHARDS_PER_FRAME; i++) {
                goblin_punch_shards[n].place = task->place;
                way.vx = rand() % task->width - task->radius + lean.vx;
                way.vy = rand() % task->width - task->radius + lean.vy;
                way.vz = rand() % task->width - task->radius + lean.vz;
                VectorNormal(&way, &way);
                sum = way.vx + way.vy + way.vz;
                speed = task->lineLength + (sum & 0x1F);
                goblin_punch_shards[n].line.vx = speed * way.vx >> 12;
                goblin_punch_shards[n].line.vy = speed * way.vy >> 12;
                goblin_punch_shards[n].line.vz = speed * way.vz >> 12;
                speed = sum < 0 ? task->speed >> 1 : 0;
                speed += task->speed + (sum & 0xF) + (way.vx & 0xF);
                goblin_punch_shards[n].step.vx = speed * way.vx >> 12;
                goblin_punch_shards[n].step.vy = speed * way.vy >> 12;
                goblin_punch_shards[n].step.vz = speed * way.vz >> 12;
                goblin_punch_shards[n].place.vx += goblin_punch_shards[n].line.vy;
                goblin_punch_shards[n].place.vy += goblin_punch_shards[n].step.vz;
                goblin_punch_shards[n].place.vz += goblin_punch_shards[n].line.vx;
                n++;
                if (n >= SHARDS) {
                    n = 0;
                }
            }
            goblin_punch_next_shard = n;
        }
        if (task->frame == 9) {
            started = &effect_tasks[StartEffectTask(DrawGoblinPunchFlash)];
            started->place = task->place;
            started->step.vx = (task->radius << 12) / 350;
        }
        if (task->frame == 9) {
            ShowTargetHit(goblin_punch_target);
        }
        if (task->frame >= 24) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_goblinp 801B0D14 SetUpGoblinPunch
 * WHAT IT DOES: Sets up Goblin Punch and ends its own task.
 * HOW: Starts the task that runs the punch and works out all measures from the size of the target's body, which is limited to 1266.
 * Entry: nothing; the target's number is in a global. Exit: nothing.
 */
void SetUpGoblinPunch(void)
{
    PunchTask *task;
    s32 radius;

    task = (PunchTask *)&effect_tasks[current_effect_task];
    task->state = -1;
    task = (PunchTask *)&effect_tasks[StartEffectTask(RunGoblinPunch)];
    GetActorBonePosition(goblin_punch_target, battleModels[goblin_punch_target].centerPart, &task->place);
    radius = battleModels[goblin_punch_target].bodyRadius + 224;
    if (radius > WIDEST) {
        radius = WIDEST;
    }
    task->radius = radius;
    task->width = radius * 2;
    task->bottom = -(task->place.vy >> 1);
    task->height = task->bottom * 3;
    task->lineLength = radius / 10 + 140;
    task->speed = radius / 8 + 55;
}

/*
 * @routine m_goblinp 801B0E64 BeginGoblinPunch
 * WHAT IT DOES: Starts the enemy skill Goblin Punch.
 * HOW: Starts the task for the packet buffers, sends the textures to video RAM, takes the first of the targets, starts the task that sets the punch
 *      up, and plays the sound.
 * Entry: targets as bits. Exit: the target's number is in a global.
 */
void BeginGoblinPunch(s32 targets)
{
    s32 count;
    s32 i;

    goblin_punch_packet_task = (s32 *)&effect_tasks[StartEffectTask(GoblinPunchPacketBufferTask)];
    EffectTexturesLoad(goblin_punch_textures, 0, 0, 0);
    for (i = 0, count = 0; i < ACTORS; i++) {
        if (targets >> i & 1) {
            count++;
            if (count == 1) {
                goblin_punch_target = i;
            }
        }
    }
    StartEffectTask(SetUpGoblinPunch);
    goblin_punch_next_shard = 0;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 158);
}
