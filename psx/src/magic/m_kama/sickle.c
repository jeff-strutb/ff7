/* The attack Kama: a sickle that flies in a curve from the attacker to the target. */
#include "../m_jibaku2/attack_calls.h"

#define FLIGHT 35                       /* the frames of a whole circle; half of it lies between the two actors */

extern ModelDrawRequest kama_sickle_request;
extern u8 kama_textures[];
extern s32 kama_puff_animation;
extern SpriteFrameRequest kama_spark_request;
extern SpriteAnimation *kama_spark_animations[];
extern SpriteFrameRequest kama_puff_request;
extern VECTOR kama_sickle_scale;
extern void *kama_packet_pointer;

extern void KamaPacketBufferTask(void);
extern void StartKamaOnTarget();

/*
 * @routine m_kama 801B009C DrawKamaSpark
 * WHAT IT DOES: Draws one spark at the target.
 * HOW: One of five sprites that face the camera, one picture for each frame. It ends after the last picture.
 * Entry: nothing; the running task holds the place, and in valueD which sprite it is. Exit: the packet pointer moves on.
 */
void DrawKamaSpark(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, 0x3000, 0);
    kama_spark_request.frame = task->frame;
    kama_spark_request.animation = kama_spark_animations[task->valueD];
    kama_packet_pointer = DrawEffectSpriteFrame(&kama_spark_request, battle_frame->depths, 12, kama_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= *(s32 *)&kama_spark_animations[task->valueD]->frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kama 801B0190 DrawKamaPuff
 * WHAT IT DOES: Draws one puff at the attacker.
 * HOW: A sprite that faces the camera and rises by 50 a frame, one picture for each frame. It ends after the last picture.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawKamaPuff(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, 0x1600, 0);
    kama_puff_request.frame = task->frame;
    kama_packet_pointer = DrawEffectSpriteFrame(&kama_puff_request, battle_frame->depths, 12, kama_packet_pointer);
    if (!battle_paused) {
        task->place.vy -= 50;
        task->frame++;
        if (task->frame >= kama_puff_animation) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kama 801B0258 DrawKamaSickle
 * WHAT IT DOES: Draws the sickle on its way.
 * HOW: It flies once round a circle through both actors in 35 frames and turns round itself by a quarter each frame. The circle lies tilted by a
 *      random angle. The request starts as a copy of the one at the beginning of the program.
 * Entry: nothing; the running task holds the circle's middle, turn (step) and radius (stepD), how far the sickle is (stepC) and its step (valueD).
 *        Exit: the packet pointer moves on.
 */
void DrawKamaSickle(void)
{
    MATRIX world;
    MATRIX screen;
    ModelDrawRequest request = kama_sickle_request;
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
    ScaleMatrix(&world, &kama_sickle_scale);
    world.t[0] = place.vx;
    world.t[1] = place.vy;
    world.t[2] = place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    SetFarColor(0, 0, 0);
    kama_packet_pointer = DrawEffectModel(&request, battle_frame->depths, 12, kama_packet_pointer);
    if (!battle_paused) {
        task->stepC += task->valueD;
        task->frame++;
        if (task->frame == FLIGHT) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kama 801B049C RunKama
 * WHAT IT DOES: Runs the attack against one target.
 * HOW: Frame 0 starts a puff near the attacker and the sickle, whose circle has its middle halfway between the two. The frames 14 to 16 start two
 *      sparks each round the target. The hit comes in frame 17, when the sickle is there, and frame 40 is the end.
 * Entry: nothing; the running task holds the attacker's middle in place and the target's middle in step. Exit: nothing.
 */
void RunKama(void)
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
            started = &effect_tasks[StartEffectTask(DrawKamaPuff)];
            started->place.vx = task->place.vx + rand() % 800 - 400;
            started->place.vy = task->place.vy + rand() % 800 - 400;
            started->place.vz = task->place.vz + rand() % 800 - 400;
            started = &effect_tasks[StartEffectTask(DrawKamaSickle)];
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
            started->valueD = 1;
        }
        if (task->frame == 17) {
            StartHitMarkScaled(singleTargetActor, 9, 0x1000);
            ShowTargetHit(task->target);
        }
        if (task->frame > 13 && task->frame < 17) {
            for (i = 0; i < 2; i++) {
                started = &effect_tasks[StartEffectTask(DrawKamaSpark)];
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
 * @routine m_kama 801B09C4 StartKamaTargets
 * WHAT IT DOES: Starts the attack.
 * HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, starts one attack for each target with four frames between
 *      them, and plays the sound.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartKamaTargets(s32 targets, s32 attacker)
{
    StartEffectTask(KamaPacketBufferTask);
    EffectTexturesLoad(kama_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartKamaOnTarget);
    PlayBattleSoundAtActor(131, attacker, 64);
}
