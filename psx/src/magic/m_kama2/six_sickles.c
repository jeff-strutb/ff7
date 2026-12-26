/* The attack Kama in its second form: six sickles that fly in curves from the attacker to the target. */
#include "../m_jibaku2/attack_calls.h"

#define SICKLES 6
#define FLIGHT 35                       /* the frames of a whole circle; half of it lies between the two actors */

typedef struct { u8 bytes[0xC000]; } PacketBuffer;

extern s16 effect_task_count;
extern ModelDrawRequest kama2_sickle_request;
extern VECTOR kama2_sickle_scale;
extern PacketBuffer kama2_packet_buffers[];
extern PacketBuffer *kama2_packet_pointer;

extern void DrawKama2Spark(void);
extern void DrawKama2Puff(void);

/*
 * @routine m_kama2 801B0010 Kama2PacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: A task that changes between two buffers, as the other one is still being drawn. It ends itself when fewer than two effects' tasks are left.
 *      Nothing is known to call it directly. The request that DrawKama2Sickle starts from lies in front of it.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void Kama2PacketBufferTask(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    kama2_packet_pointer = &kama2_packet_buffers[task->frame];
    task->frame ^= 1;
    if (effect_task_count < 2) {
        task->state = -1;
    }
}

/*
 * @routine m_kama2 801B0238 DrawKama2Sickle
 * WHAT IT DOES: Draws one sickle on its way.
 * HOW: It flies once round a circle through both actors in 35 frames, one way round or the other, and turns round itself by a quarter each frame.
 *      The circle lies tilted by a random angle. The request starts as a copy of the one at the beginning of the program.
 * Entry: nothing; the running task holds the circle's middle, turn (step) and radius (stepD), how far the sickle is (stepC) and its step (valueD).
 *        Exit: the packet pointer moves on.
 */
void DrawKama2Sickle(void)
{
    MATRIX world;
    MATRIX screen;
    ModelDrawRequest request = kama2_sickle_request;
    SVECTOR turn;
    SVECTOR place;
    s32 flag;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    place.vx = rsin((task->stepC << 12) / FLIGHT + 0x800) * task->stepD >> 12;
    place.vz = rcos((task->stepC << 12) / FLIGHT + 0x800) * task->stepD >> 12;
    place.vy = 0;
    RotMatrixYXZ(&task->step, &world);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    RotTransSV(&place, &place, &flag);
    turn.vx = 0;
    turn.vy = task->frame << 10;
    turn.vz = task->step.vz;
    RotMatrixZYX(&turn, &world);
    RotMatrixY(task->step.vy, &world);
    ScaleMatrix(&world, &kama2_sickle_scale);
    world.t[0] = place.vx;
    world.t[1] = place.vy;
    world.t[2] = place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    kama2_packet_pointer = DrawEffectModel(&request, battle_frame->depths, 12, kama2_packet_pointer);
    if (!battle_paused) {
        task->stepC += task->valueD;
        task->frame++;
        if (task->frame == FLIGHT) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kama2 801B046C RunKama2
 * WHAT IT DOES: Runs the attack against one target.
 * HOW: Frame 0 starts six puffs near the attacker and six sickles, whose circles have their middle halfway between the two; every other one flies
 *      the other way round. The frames 14 to 16 start two sparks each round the target. The hit comes in frame 17, when the sickles are there, and
 *      frame 40 is the end.
 * Entry: nothing; the running task holds the attacker's middle in place and the target's middle in step. Exit: nothing.
 */
void RunKama2(void)
{
    SVECTOR unusedPlaces[3];
    SVECTOR way;
    MATRIX unusedMatrix;
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            for (i = 0; i < SICKLES; i++) {
                started = &effect_tasks[StartEffectTask(DrawKama2Puff)];
                started->place.vx = task->place.vx + rand() % 800 - 400;
                started->place.vy = task->place.vy + rand() % 800 - 400;
                started->place.vz = task->place.vz + rand() % 800 - 400;
                started = &effect_tasks[StartEffectTask(DrawKama2Sickle)];
                started->place.vx = (task->place.vx + task->step.vx) / 2;
                started->place.vy = (task->place.vy + task->step.vy) / 2;
                started->place.vz = (task->place.vz + task->step.vz) / 2;
                started->step.vx = 0;
                started->step.vy = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
                started->step.vz = rand() % 0x400;
                way.vx = task->step.vx - task->place.vx;
                way.vy = task->step.vy - task->place.vy;
                way.vz = task->step.vz - task->place.vz;
                started->stepD = SquareRoot0(way.vx * way.vx + way.vy * way.vy + way.vz * way.vz) >> 1;
                started->stepC = 0;
                started->valueD = i % 2 == 0 ? 1 : -1;
            }
        }
        if (task->frame == 17) {
            StartHitMarkScaled(singleTargetActor, 9, 0x1800);
            ShowTargetHit(task->target);
        }
        if (task->frame > 13 && task->frame < 17) {
            for (i = 0; i < 2; i++) {
                started = &effect_tasks[StartEffectTask(DrawKama2Spark)];
                GetActorBonePosition(task->target, battleModels[singleTargetActor].centerPart, &started->place);
                started->place.vx += rand() % 1000 - 500;
                started->place.vy += rand() % 1000 - 500;
                started->place.vz += rand() % 1000 - 500;
                started->valueD = rand() % 5;
            }
        }
        task->frame++;
        if (task->frame == 40) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kama2 801B0914 StartKama2OnTarget
 * WHAT IT DOES: Starts the six sickles at one target.
 * HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartKama2OnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunKama2)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart6, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
}
