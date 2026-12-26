/* The breath of snow. */
#include "snow_breath.h"

#define NEW_IN_A_FRAME 8
#define LONGEST_AGE 25
#define SNOW_WAY_FRAMES 20

/*
 * @routine m_cbreath 801B01C8 DrawSnowBreathFlakes
 * WHAT IT DOES: Draws all flakes of the stream.
 * HOW: Each flake is one point of the screen. It gets farther from the middle as it gets older. Its angle and distance give a place that
 *      is turned the way the stream goes; to it comes the stream's start and its step for each frame of the flake's
 *      age. After frame 16 it gets darker.
 * Entry: the stream's task. Exit: the packet pointer moves on.
 */
void DrawSnowBreathFlakes(MovingEffectTask *stream)
{
    SVECTOR turn;
    SVECTOR place;
    MATRIX matrix;
    s32 cue;
    s32 flag;
    s32 depth;
    TILE_1 *packet;
    s16 light;
    s32 shade;
    s16 i;

    turn.vx = turn.vz = 0;
    turn.vy = stream->valueC;
    RotMatrixYXZ(&turn, &matrix);
    for (i = 0; i < FLAKES; i++) {
        if (snow_flakes[i].used) {
            place.vx = rcos(snow_flakes[i].angle) * snow_flakes[i].distance * snow_flakes[i].age / 20 * 0x100 >> 20;
            place.vy = rsin(snow_flakes[i].angle) * snow_flakes[i].distance * snow_flakes[i].age / 20 * 0x100 >> 20;
            place.vz = 0;
            ApplyMatrixSV(&matrix, &place, &place);
            place.vx += stream->place.vx + stream->step.vx * snow_flakes[i].age;
            place.vy += stream->place.vy + stream->step.vy * snow_flakes[i].age;
            place.vz += stream->place.vz + stream->step.vz * snow_flakes[i].age;
            SetRotMatrix(&battle_camera_matrix);
            SetTransMatrix(&battle_camera_matrix);
            packet = snow_breath_packet;
            SetTile1(packet);
            packet->code = 0x6A;
            depth = RotTransPers(&place, (u32 *)&packet->x0, &cue, &flag);
            light = snow_flakes[i].age < 17 ? 8 : LONGEST_AGE - snow_flakes[i].age;
            shade = light << 4;
            packet->r0 = shade;
            packet->g0 = shade;
            packet->b0 = shade;
            AddPrim(&battle_frame->depths[depth >> 2], packet);
            snow_breath_packet = packet + 1;
        }
    }
}

/*
 * @routine m_cbreath 801B04C8 RunSnowBreathStream
 * WHAT IT DOES: Runs the flakes of the stream: draws them, starts new ones and ends old ones.
 * HOW: Eight new ones in each of the frames 1 to 19, at random angles and distances. All turn round the middle by the same angle. When
 *      the last one has ended, so does the task.
 * Entry: nothing; the running task is the stream. Exit: the table of flakes is brought up to date.
 */
void RunSnowBreathStream(void)
{
    MovingEffectTask *task;
    SnowFlake *flake;
    s16 alive;
    s16 i;

    task = &effect_tasks[current_effect_task];
    DrawSnowBreathFlakes(task);
    if (!battle_paused) {
        if (task->stepD) {
            task->stepD += 8;
        }
        if (task->frame > 0 && task->frame < SNOW_WAY_FRAMES) {
            for (i = 0; i < NEW_IN_A_FRAME; i++) {
                flake = NewSnowBreathFlake();
                if (flake) {
                    flake->distance = rand() % 512;
                    flake->angle = rand() & 0xFFF;
                }
            }
        }
        i = 0;
        for (alive = 0; i < FLAKES; i++) {
            if (snow_flakes[i].used) {
                alive++;
                snow_flakes[i].angle -= 0x80;
                if (++snow_flakes[i].age == LONGEST_AGE) {
                    snow_flakes[i].used = 0;
                }
            }
        }
        task->frame++;
        if (task->frame > SNOW_WAY_FRAMES && !alive) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_cbreath 801B06A8 DrawSnowBreathSwirl
 * WHAT IT DOES: Draws the swirl from the one actor to the other.
 * HOW: A model that turns round its own length and is as long as the way between the two. It gets lighter in the first eight frames and
 *      darker from frame 26 on.
 * Entry: nothing; the running task holds place, turn and length. Exit: the packet pointer moves on.
 */
void DrawSnowBreathSwirl(void)
{
    MATRIX world;
    MATRIX screen;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    task->step.vx = -task->frame << 7;
    RotMatrixYXZ(&task->step, &world);
    snow_swirl_scale.vy = task->valueD;
    snow_swirl_scale.vx = snow_swirl_scale.vz = 0x1A00;
    ScaleMatrix(&world, &snow_swirl_scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    snow_swirl_request.fade = snow_swirl_light << 4;
    snow_breath_packet = DrawEffectModel(&snow_swirl_request, battle_frame->depths, 12, snow_breath_packet);
    if (!battle_paused) {
        if (task->frame < 8) {
            snow_swirl_light++;
        }
        if (task->frame > 25) {
            snow_swirl_light--;
        }
        task->frame++;
        if (task->frame == 33) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_cbreath 801B083C DrawSnowBreathIce
 * WHAT IT DOES: Draws the ice that grows round the target.
 * HOW: A model that gets larger in every frame and moves on with the task's step while it sinks. From frame 13 on it fades to black.
 * Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
 */
void DrawSnowBreathIce(void)
{
    MATRIX screen;
    VECTOR scale;
    MATRIX world = {{{0x1000, 0, 0}, {0, 0x1000, 0}, {0, 0, 0x1000}}, {0, 0, 0}};
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    scale.vx = scale.vy = scale.vz = task->frame * 480;
    ScaleMatrix(&world, &scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    snow_ice_request.fade = snow_ice_fade_steps * 0x200;
    SetFarColor(0, 0, 0);
    snow_breath_packet = DrawEffectModel(&snow_ice_request, battle_frame->depths, 12, snow_breath_packet);
    if (!battle_paused) {
        task->place.vy += 40;
        task->place.vx += task->step.vx;
        task->place.vz += task->step.vz;
        if (task->frame > 12) {
            snow_ice_fade_steps++;
        }
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_cbreath 801B0A00 RunSnowBreath
 * WHAT IT DOES: Runs the breath of snow against one target.
 * HOW: The first frame starts the stream and its swirl, turned to the target and as long as the way there. Frame 20 starts the ice, which
 *      comes from the attacker's side. From frame 37 to 43 splashes start round the target; the hit comes in frame 40.
 * Entry: nothing; the running task holds the start in place and the target's middle in step. Exit: nothing.
 */
void RunSnowBreath(void)
{
    SVECTOR way;
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 length;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            snow_breath_turn = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
            started = &effect_tasks[StartEffectTask(RunSnowBreathStream)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            started->step.vx = (task->step.vx - task->place.vx) / SNOW_WAY_FRAMES;
            started->step.vy = 0;
            started->step.vz = (task->step.vz - task->place.vz) / SNOW_WAY_FRAMES;
            started->valueC = snow_breath_turn;
            started = &effect_tasks[StartEffectTask(DrawSnowBreathSwirl)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            started->step.vz = 0x400;
            started->step.vy = snow_breath_turn - 0x400;
            way.vx = task->step.vx - task->place.vx;
            way.vz = task->step.vz - task->place.vz;
            length = SquareRoot0(way.vx * way.vx + way.vz * way.vz);
            started->stepD = started->valueD = length * 0x1500 / 0xAF0;
        }
        if (task->frame == 20) {
            started = &effect_tasks[StartEffectTask(DrawSnowBreathIce)];
            started->step.vx = rsin(snow_breath_turn + 0x800) * 120 >> 14;
            started->step.vz = rcos(snow_breath_turn + 0x800) * 120 >> 14;
            started->place.vx = task->step.vx - started->step.vx * 10;
            started->place.vy = task->step.vy + 400;
            started->place.vz = task->step.vz - started->step.vz * 10;
        }
        if (task->frame == 40) {
            ShowTargetHit(task->target);
            PlayBattleSoundAtActor(149, task->target, 64);
        }
        if (task->frame > 36 && task->frame < 44) {
            for (i = 0; i < 2; i++) {
                started = &effect_tasks[StartEffectTask(DrawSnowBreathHit)];
                GetActorBonePosition(task->target, battleModels[task->target].centerPart, &started->place);
                started->place.vx += rand() % 1000 - 500;
                started->place.vy += rand() % 1000 - 500;
                started->place.vz += rand() % 1000 - 500;
            }
        }
        task->frame++;
        if (task->frame == 50) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_cbreath 801B0E54 StartSnowBreathOnTarget
 * WHAT IT DOES: Starts the breath of snow at one target.
 * HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartSnowBreathOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunSnowBreath)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart8, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
}

/*
 * @routine m_cbreath 801B0F14 PlaySnowBreath
 * WHAT IT DOES: Starts the breath of snow.
 * HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, starts one attack for each target with four
 *      frames between them, plays the sound and frees all flakes.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void PlaySnowBreath(s32 targets, s32 attacker)
{
    s16 i;

    StartEffectTask(SnowBreathPacketBufferTask);
    EffectTexturesLoad(snow_breath_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartSnowBreathOnTarget);
    PlayBattleSoundAtActor(176, attacker, 64);
    for (i = 0; i < FLAKES; i++) {
        snow_flakes[i].used = 0;
    }
}
