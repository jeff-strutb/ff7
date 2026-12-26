/* The attack Kaen in its second form: three balls of fire, one after the other. */
#include "../m_jibaku2/attack_calls.h"

extern SpriteFrameRequest kaen2_flame_request;
extern SpriteAnimation *kaen2_flame_animations[];
extern SVECTOR kaen2_tail_turn;
extern VECTOR kaen2_tail_scale;
extern ModelDrawRequest kaen2_tail_request;
extern SpriteFrameRequest kaen2_ball_request;
extern s32 *kaen2_tail_models[];
extern void *kaen2_packet_pointer;

extern void RandomPointOnSphere(s32 upwards, s32 speed, SVECTOR *step);
extern void DrawKaen2Stone(void);

/*
 * @routine m_kaen2 801B04C8 DrawKaen2Flame
 * WHAT IT DOES: Draws one burst of fire.
 * HOW: One of three sprites, one picture for each frame. The second flies away and loses an eighth of its speed each frame; the third is smaller.
 *      It ends after the last picture.
 * Entry: nothing; the running drawing task holds place and step, and in stepC which sprite it is. Exit: the packet pointer moves on.
 */
void DrawKaen2Flame(void)
{
    MovingEffectTask *task;

    task = &drawTasks[currentDrawTask];
    PlaceScaledBillboard(&task->place, task->stepC == 2 ? 0x2000 : 0x3000, 0);
    kaen2_flame_request.animation = kaen2_flame_animations[task->stepC];
    kaen2_flame_request.frame = task->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&kaen2_flame_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        if (task->stepC == 1) {
            task->place.vx += task->step.vx;
            task->place.vy += task->step.vy;
            task->place.vz += task->step.vz;
            task->step.vx -= task->step.vx / 8;
            task->step.vy -= task->step.vy / 8;
            task->step.vz -= task->step.vz / 8;
        }
        task->frame++;
        if (task->frame == *(s32 *)&kaen2_flame_animations[task->stepC]->frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kaen2 801B0888 DrawKaen2Ball
 * WHAT IT DOES: Draws one ball of fire on its way.
 * HOW: A tail that points along the way, one of eight models by turns, and a sprite in its front. In frame 8 the ball starts a burst near its place
 *      and ends.
 * Entry: nothing; the running task holds place and step. Exit: both packet pointers move on.
 */
void DrawKaen2Ball(void)
{
    MATRIX facing;
    MATRIX world;
    MATRIX screen;
    SVECTOR unused;
    MovingEffectTask *task;
    MovingEffectTask *burst;

    task = &effect_tasks[current_effect_task];
    BuildDirectionMatrix(&task->step, &facing);
    RotMatrixYXZ(&kaen2_tail_turn, &world);
    MulMatrix0(&facing, &world, &world);
    ScaleMatrix(&world, &kaen2_tail_scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    kaen2_tail_request.model = kaen2_tail_models[task->frame % 8];
    kaen2_packet_pointer = DrawEffectModel(&kaen2_tail_request, battle_frame->depths, 12, kaen2_packet_pointer);
    PlaceScaledBillboard(&task->place, 0x1000, 0);
    battle_packet_pointer = DrawEffectSpriteFrame(&kaen2_ball_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->frame++;
        if (task->frame == 8) {
            burst = &drawTasks[StartDrawTask(DrawKaen2Flame)];
            burst->place.vx = task->place.vx + rand() % 800 - 400;
            burst->place.vy = task->place.vy + rand() % 800 - 400;
            burst->place.vz = task->place.vz + rand() % 800 - 400;
            burst->stepC = 0;
            task->state = -1;
        }
    }
}

/*
 * @routine m_kaen2 801B0B40 RunKaen2
 * WHAT IT DOES: Runs the attack against one target.
 * HOW: The frames 0, 4 and 8 each start a burst at the attacker and a ball, which is at the target in eight frames, with a sound. Frame 14 throws
 *      eight pieces up. The frames 12 to 18 start two bursts each round the target; they fly in a random direction. The hit comes in frame 15, and
 *      frame 40 is the end.
 * Entry: nothing; the running task holds the start in place and the target's middle in step. Exit: nothing.
 */
void RunKaen2(void)
{
    SVECTOR way;
    SVECTOR turn;
    MATRIX matrix;
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame < 12 && task->frame % 4 == 0) {
            started = &drawTasks[StartDrawTask(DrawKaen2Flame)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            started->stepC = 2;
            started = &effect_tasks[StartEffectTask(DrawKaen2Ball)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            started->step.vx = (task->step.vx - task->place.vx) / 8;
            started->step.vy = (task->step.vy - task->place.vy) / 8;
            started->step.vz = (task->step.vz - task->place.vz) / 8;
            PlayBattleSoundAtActor(355, task->otherActor, 0);
        }
        if (task->frame == 14) {
            for (i = 0; i < 8; i++) {
                started = &effect_tasks[StartEffectTask(DrawKaen2Stone)];
                started->place.vx = task->step.vx + rand() % 400 - 200;
                started->place.vz = task->step.vz + rand() % 400 - 200;
                started->place.vy = 0;
                RandomPointOnSphere(-250, 100, &started->step);
                started->stepC = rand() % 20;
            }
            PlayBattleSoundAtActor(124, task->target, 0);
        }
        if (task->frame > 11 && task->frame < 19) {
            for (i = 0; i < 2; i++) {
                started = &drawTasks[StartDrawTask(DrawKaen2Flame)];
                started->place.vx = task->step.vx + rand() % 1200 - 600;
                started->place.vy = task->step.vy + rand() % 1200 - 600;
                started->place.vz = task->step.vz + rand() % 1200 - 600;
                turn.vx = rand() % 1200 - 600;
                turn.vy = 0;
                turn.vz = rand() % 1200 - 600;
                way.vx = 0;
                way.vy = -160;
                way.vz = 0;
                RotMatrixYXZ(&turn, &matrix);
                ApplyMatrixSV(&matrix, &way, &started->step);
                started->stepC = 1;
            }
        }
        if (task->frame == 15) {
            ShowTargetHit(task->target);
        }
        task->frame++;
        if (task->frame == 40) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kaen2 801B0FF0 StartKaen2OnTarget
 * WHAT IT DOES: Starts the three fireballs at one target.
 * HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number, and the
 *      attacker's.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartKaen2OnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunKaen2)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart8, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
    task->otherActor = attacker;
}
