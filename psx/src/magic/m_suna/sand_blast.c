/* The enemy attack Sand Blast: a cloud with a stream of grains blows from the attacker to the targets. */
#include "../m_gas/attack_calls.h"

#define SAND_GRAINS 200
#define NEW_IN_A_FRAME 8
#define LONGEST_AGE 25

/* One grain of the stream, placed round the stream's middle. */
typedef struct {
    s16 used;                   /* 00 */
    s16 distance;               /* 02 */
    s16 angle;                  /* 04 */
    s16 age;                    /* 06 */
} SandGrain;

extern u8 sand_blast_textures[];
extern u8 sand_blast_more_textures[];
extern SpriteFrameRequest sand_spark_request;
extern SpriteSequence *sand_spark_animations[];
extern s16 sand_cloud_fade;
extern VECTOR sand_cloud_scale;
extern ModelDrawRequest sand_cloud_request;
extern SandGrain sand_grains[];
extern s16 sand_blast_targets;
extern void *sand_blast_packet_pointer;

extern void SetTile1(TILE_1 *tile);
extern s32 SquareRoot0(s32 n);
extern s32 ratan2(s32 y, s32 x);
extern s32 RotTransPers(SVECTOR *place, u32 *screen, s32 *cue, s32 *flag);

extern void SandBlastPacketBufferTask(void);
extern SandGrain *TakeSandGrain(void);

/*
 * @routine m_suna 801B006C DrawSandBlastSpark
 * WHAT IT DOES: Draws one spark where the sand hits a target.
 * HOW: One of four animated sprites that faces the camera, one picture for each frame.
 * Entry: nothing; the running task holds the place and, in stepC, which sprite. Exit: the packet pointer moves on.
 */
void DrawSandBlastSpark(void)
{
    MovingEffectTask *spark;

    spark = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&spark->place, 0x1000, 0);
    sand_spark_request.frame = spark->frame;
    sand_spark_request.animation = (SpriteAnimation *)sand_spark_animations[spark->stepC];
    DRAW_SPRITE(&sand_spark_request, sand_blast_packet_pointer);
    if (!battle_paused) {
        spark->frame++;
        if (spark->frame >= sand_spark_animations[spark->stepC]->frames) {
            spark->state = -1;
        }
    }
}

/*
 * @routine m_suna 801B01E0 DrawSandGrains
 * WHAT IT DOES: Draws all grains of the stream.
 * HOW: A grain gets farther from the middle as it gets older, and with the stream's own width. Its angle and distance give a place that is turned
 *      the way the stream goes; to it comes the stream's start and its step for each frame of the grain's age. Each grain is one half
 *      clear yellow dot that gets darker after frame 16.
 * Entry: the stream's task. Exit: the packet pointer moves on.
 */
void DrawSandGrains(MovingEffectTask *stream)
{
    SVECTOR turn;
    SVECTOR place;
    MATRIX matrix;
    s32 flag;
    s32 cue;
    TILE_1 *dot;
    s32 depth;
    s16 light;
    s16 i;

    turn.vx = turn.vz = 0;
    turn.vy = stream->valueC;
    RotMatrixYXZ(&turn, &matrix);
    matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
    for (i = 0; i < SAND_GRAINS; i++) {
        if (sand_grains[i].used) {
            place.vx = rcos(sand_grains[i].angle) * sand_grains[i].distance * sand_grains[i].age / 20 * (stream->stepD + 0x100) >> 20;
            place.vy = rsin(sand_grains[i].angle) * sand_grains[i].distance * sand_grains[i].age / 20 * (stream->stepD + 0x100) >> 20;
            place.vz = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&place, &place, &flag);
            place.vx += stream->place.vx + stream->step.vx * sand_grains[i].age;
            place.vy += stream->place.vy + stream->step.vy * sand_grains[i].age;
            place.vz += stream->place.vz + stream->step.vz * sand_grains[i].age;
            SetRotMatrix(&battle_camera_matrix);
            SetTransMatrix(&battle_camera_matrix);
            dot = sand_blast_packet_pointer;
            SetTile1(dot);
            dot->code = 0x6A;
            depth = RotTransPers(&place, (u32 *)&dot->x0, &cue, &flag);
            light = sand_grains[i].age < 17 ? 8 : LONGEST_AGE - sand_grains[i].age;
            dot->r0 = light * 128 >> 3;
            dot->g0 = light * 128 >> 3;
            dot->b0 = 0;
            AddPrim(&battle_frame->depths[depth >> 2], dot);
            sand_blast_packet_pointer = dot + 1;
        }
    }
}

/*
 * @routine m_suna 801B052C RunSandGrains
 * WHAT IT DOES: Runs the grains of the stream: draws them, starts new ones and ends old ones.
 * HOW: Eight new ones in each of the frames 1 to 39, at random angles and distances. All turn round the middle by the same angle. When the last one
 *      has ended, so does the task.
 * Entry: nothing; the running task is the stream. Exit: the table of grains is brought up to date.
 */
void RunSandGrains(void)
{
    MovingEffectTask *task;
    SandGrain *grain;
    s16 alive;
    s16 i;

    task = &effect_tasks[current_effect_task];
    DrawSandGrains(task);
    if (!battle_paused) {
        task->stepD += 8;
        if (task->frame > 0 && task->frame < 40) {
            for (i = 0; i < NEW_IN_A_FRAME; i++) {
                grain = TakeSandGrain();
                if (grain) {
                    grain->distance = rand() % 512;
                    grain->angle = rand() & 0xFFF;
                }
            }
        }
        i = 0;
        for (alive = 0; i < SAND_GRAINS; i++) {
            if (sand_grains[i].used) {
                alive++;
                sand_grains[i].angle -= 0x80;
                if (++sand_grains[i].age == LONGEST_AGE) {
                    sand_grains[i].used = 0;
                }
            }
        }
        task->frame++;
        if (task->frame > 40 && !alive) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_suna 801B06FC DrawSandCloud
 * WHAT IT DOES: Draws the cloud of sand from the attacker to the targets.
 * HOW: A model that turns round its own length, is as long as the way between the two and gets wider. Its fade goes up in the first 8 frames and
 *      down again after frame 45.
 * Entry: nothing; the running task holds place, turn, length and width. Exit: the packet pointer moves on.
 */
void DrawSandCloud(void)
{
    MATRIX world;
    MATRIX screen;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    task->step.vx = -task->frame << 7;
    RotMatrixYXZ(&task->step, &world);
    sand_cloud_scale.vy = task->valueD;
    sand_cloud_scale.vx = sand_cloud_scale.vz = (task->stepD + 0x100) * 0x1A00 >> 8;
    ScaleMatrix(&world, &sand_cloud_scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    sand_cloud_request.fade = sand_cloud_fade << 4;
    DRAW_MODEL(&sand_cloud_request, sand_blast_packet_pointer);
    if (!battle_paused) {
        task->stepD += 8;
        if (task->frame < 8) {
            sand_cloud_fade++;
        }
        if (task->frame > 45) {
            sand_cloud_fade--;
        }
        task->frame++;
        if (task->frame == 53) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_suna 801B08AC RunSandBlast
 * WHAT IT DOES: Runs Sand Blast.
 * HOW: The first frame starts the stream of grains and the cloud, both turned to the targets' middle, the cloud as long as the way there. Frames 32
 *      to 38 start two sparks each near every target, and all targets are hit in frame 35. The task ends after 50 frames.
 * Entry: nothing; the running task holds the start in place and the targets' middle in step. Exit: nothing.
 */
void RunSandBlast(void)
{
    SVECTOR way;
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 length;
    s16 turn;
    s16 i;
    s16 j;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            turn = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
            started = &effect_tasks[StartEffectTask(RunSandGrains)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            started->step.vx = (task->step.vx - task->place.vx) / 20;
            started->step.vy = 0;
            started->step.vz = (task->step.vz - task->place.vz) / 20;
            started->valueC = turn;
            started->stepD = 0;
            started = &effect_tasks[StartEffectTask(DrawSandCloud)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            started->step.vz = 0x400;
            started->step.vy = turn - 0x400;
            way.vx = task->step.vx - task->place.vx;
            way.vz = task->step.vz - task->place.vz;
            length = SquareRoot0(way.vx * way.vx + way.vz * way.vz);
            started->valueD = length * 0x1500 / 0xAF0;
            started->stepD = 0;
        }
        if (task->frame == 35) {
            for (i = 0; i < ACTORS; i++) {
                if (sand_blast_targets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame > 31 && task->frame < 39) {
            for (i = 0; i < ACTORS; i++) {
                if (sand_blast_targets & 1 << i) {
                    for (j = 0; j < 2; j++) {
                        started = &effect_tasks[StartEffectTask(DrawSandBlastSpark)];
                        GetActorBonePosition(i, battleModels[i].centerPart, &started->place);
                        started->place.vx += rand() % 1000 - 500;
                        started->place.vy += rand() % 1000 - 500;
                        started->place.vz += rand() % 1000 - 500;
                        started->stepC = rand() & 3;
                    }
                }
            }
        }
        task->frame++;
        if (task->frame == 50) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_suna 801B0CD4 DoNothingForSandBlast
 * WHAT IT DOES: Nothing.
 * HOW: It returns at once. Nothing known in the program calls it.
 * Entry: nothing. Exit: nothing.
 */
void DoNothingForSandBlast(void)
{
}

/*
 * @routine m_suna 801B0CDC StartSandBlastEffect
 * WHAT IT DOES: Starts the attack Sand Blast.
 * HOW: Starts the task for the packet buffers, sends two sets of pictures to the texture memory and frees all grains. The task that runs the attack
 *      gets the part of the attacker's body the sand comes from and the middle of all targets. Nothing known in the program calls this
 *      routine.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartSandBlastEffect(s32 targets, s32 attacker)
{
    MovingEffectTask *task;
    s16 i;

    StartEffectTask(SandBlastPacketBufferTask);
    EffectTexturesLoad(sand_blast_textures, 0, 0, 0);
    EffectTexturesLoad(sand_blast_more_textures, 0, 0, 0);
    for (i = 0; i < SAND_GRAINS; i++) {
        sand_grains[i].used = 0;
    }
    sand_blast_targets = targets;
    task = &effect_tasks[StartEffectTask(RunSandBlast)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart8, &task->place);
    GetTargetsCentre(targets, &task->step);
    PlayBattleSoundAtActor(105, attacker, 64);
}
