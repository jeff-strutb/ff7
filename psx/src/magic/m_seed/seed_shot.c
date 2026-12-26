/* The enemy attack that shoots seeds at a target: a stream of them flies over, bounces off and falls to the ground, with sparks where it hits. */
#include "../m_raise/spell_calls.h"

#define FRAME_HIT 15
#define FRAME_END 40
#define SHOT_FRAMES 8                   /* a seed reaches the target after so many */
#define SEED_FRAMES 30

extern u8 seed_shot_textures_first[];
extern u8 seed_shot_textures_second[];
extern u8 seed_shot_textures_third[];
extern VECTOR seed_shot_seed_scale;
extern ModelDrawRequest seed_shot_seed_request_second;
extern ModelDrawRequest seed_shot_seed_request_first;
extern void *seed_shot_packet_pointer;
extern u8 singleTargetActor;

extern s32 ratan2(s32 y, s32 x);
extern void SeedShotPacketBufferTask(void);
extern void DrawSeedShotHitMark(void);
extern void StartSeedShotOnTarget(s32 target, s32 attacker);

/*
 * @routine m_seed 801B0128 RunShotSeed
 * WHAT IT DOES: Draws one seed and moves it on.
 * HOW: One of two models. After 8 frames it has reached the target and flies off a random way with random turns, falling faster and faster. When it
 *      reaches the ground it jumps back with half its speed. It ends after 30 frames.
 * Entry: nothing; the running task holds place, step, which model in valueC, the turn about y in valueD and about x in stepD. Exit: the packet
 *        pointer moves on.
 */
void RunShotSeed(void)
{
    MATRIX matrix;
    MATRIX seen;
    SVECTOR turn;
    MovingEffectTask *seed;
    s16 angle;
    s16 speed;

    seed = &effect_tasks[current_effect_task];
    turn.vx = seed->stepD;
    turn.vy = seed->valueD;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &matrix);
    ScaleMatrix(&matrix, &seed_shot_seed_scale);
    matrix.t[0] = seed->place.vx;
    matrix.t[1] = seed->place.vy;
    matrix.t[2] = seed->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &seen);
    SetRotMatrix(&seen);
    SetTransMatrix(&seen);
    seed_shot_seed_request_second.palette = 0;
    seed_shot_seed_request_second.fade = 128;
    if (seed->valueC) {
        DRAW_MODEL(&seed_shot_seed_request_second, seed_shot_packet_pointer);
    } else {
        DRAW_MODEL(&seed_shot_seed_request_first, seed_shot_packet_pointer);
    }
    if (!battle_paused) {
        if (seed->frame == SHOT_FRAMES) {
            angle = rand() & 0xFFF;
            speed = rand() % 6;
            seed->step.vx = rcos(angle) * speed >> 8;
            seed->step.vz = rsin(angle) * speed >> 8;
            seed->step.vy = -256;
            seed->stepD = rand() & 0xFFF;
            seed->valueD = rand() & 0xFFF;
        }
        if (seed->frame > SHOT_FRAMES) {
            seed->stepD += 128;
            seed->step.vy += 52;
        }
        seed->place.vx += seed->step.vx;
        seed->place.vy += seed->step.vy;
        seed->place.vz += seed->step.vz;
        if (seed->place.vy > 0) {
            seed->step.vy = -(seed->step.vy >> 1);
            seed->place.vy = 0;
        }
        seed->frame++;
        if (seed->frame == SEED_FRAMES) {
            seed->state = -1;
        }
    }
}

/*
 * @routine m_seed 801B038C RunSeedShot
 * WHAT IT DOES: Runs the shot at one target frame by frame.
 * HOW: For 15 frames two seeds leave in each, from random places round the attacker's part, and all fly the same way. From frame 9 to 27 a spark a
 *      frame flies at a random place near the target. Frame 15 lets the target react, frame 40 ends it.
 * Entry: nothing; the running task holds the place the seeds come from, the target's middle in step and the target. Exit: nothing.
 */
void RunSeedShot(void)
{
    SVECTOR turn;
    SVECTOR offset;
    SVECTOR step;
    MATRIX matrix;
    s32 flag;
    MovingEffectTask *task;
    MovingEffectTask *made;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame < FRAME_HIT) {
            turn.vy = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
            turn.vx = turn.vz = 0;
            RotMatrixYXZ(&turn, &matrix);
            matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            step.vx = (task->step.vx - task->place.vx) / SHOT_FRAMES;
            step.vy = (task->step.vy - task->place.vy) / SHOT_FRAMES;
            step.vz = (task->step.vz - task->place.vz) / SHOT_FRAMES;
            for (i = 0; i < 2; i++) {
                made = &effect_tasks[StartEffectTask(RunShotSeed)];
                offset.vx = rand() % 300 - 150;
                offset.vy = rand() % 300 - 150;
                offset.vz = rand() % 100 - 50;
                RotTransSV(&offset, &offset, &flag);
                made->place.vx = task->place.vx + offset.vx;
                made->place.vy = task->place.vy + offset.vy;
                made->place.vz = task->place.vz + offset.vz;
                made->step.vx = step.vx;
                made->step.vy = step.vy;
                made->step.vz = step.vz;
                made->valueD = turn.vy;
                made->stepD = -0x400;
                made->valueC = rand() % 2;
            }
        }
        if (task->frame == FRAME_HIT) {
            ShowTargetHit(task->target);
        }
        if (task->frame > SHOT_FRAMES && task->frame < 28) {
            made = &effect_tasks[StartEffectTask(DrawSeedShotHitMark)];
            GetActorBonePosition(task->target, battleModels[singleTargetActor].centerPart, &made->place);
            made->place.vx += rand() % 800 - 400;
            made->place.vy += rand() % 800 - 400;
            made->place.vz += rand() % 800 - 400;
            made->valueC = 0x3000;
            made->stepC = -battleModels[singleTargetActor].bodyRadius;
        }
        task->frame++;
        if (task->frame == FRAME_END) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_seed 801B0810 StartSeedShotOnTarget
 * WHAT IT DOES: Starts the shot at one target.
 * HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartSeedShotOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunSeedShot)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart8, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
}

/*
 * @routine m_seed 801B08D0 StartSeedShotEffect
 * WHAT IT DOES: Starts the whole effect. Nothing in this program calls it.
 * HOW: The buffer for drawing commands, three sets of textures, the shot at each target 4 frames after the last, and the sound.
 * Entry: the targets as bits, the attacker. Exit: nothing.
 */
void StartSeedShotEffect(s32 targets, s32 attacker)
{
    StartEffectTask(SeedShotPacketBufferTask);
    EffectTexturesLoad(seed_shot_textures_first, 0, 0, 0);
    EffectTexturesLoad(seed_shot_textures_second, 0, 0, 0);
    EffectTexturesLoad(seed_shot_textures_third, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartSeedShotOnTarget);
    PlayBattleSoundAtActor(100, attacker, 64);
}
