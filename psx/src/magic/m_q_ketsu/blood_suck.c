/* What is seen of an attack that sucks blood: a thing that flies from the attacker to its target, whirls there, and sends balls of light back. */
#include "../m_altema/battle_calls.h"

extern u8 blood_suck_textures[];
extern s32 blood_suck_whirl_pictures;
extern s32 blood_suck_ball_pictures;
extern SpriteFrameRequest blood_suck_drop_request;
extern SpriteAnimation *blood_suck_drop_animations[];
extern SpriteFrameRequest blood_suck_whirl_request;
extern SpriteFrameRequest blood_suck_ball_request;
extern s16 blood_suck_brightness;
extern VECTOR blood_suck_model_scale;
extern s32 blood_suck_model[];
extern void *blood_suck_packet;

extern void BloodSuckPacketBufferTask(void);
extern void DrawBloodSuckAttackerSpark(void);
extern void DrawBloodSuckBallSpark(void);
extern void StartBloodSuckOnTarget(s32 target, s32 attacker);

/*
 * @routine m_q_ketsu 801B0138 DrawBloodSuckDrop
 * WHAT IT DOES: Draws one drop that falls from a ball of light.
 * HOW: One of two animated sprites, played over and over. It sinks by 100 a frame for ten frames.
 * Entry: nothing; the running task holds the place, and in valueC which sprite it is. Exit: the packet pointer moves on.
 */
void DrawBloodSuckDrop(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, 0x2000, 0);
    blood_suck_drop_request.frame = task->frame % *(s32 *)&blood_suck_drop_animations[task->valueC]->frames;
    blood_suck_drop_request.animation = blood_suck_drop_animations[task->valueC];
    blood_suck_packet = DrawEffectSpriteFrame(&blood_suck_drop_request, battle_frame->depths, 12, blood_suck_packet);
    if (!battle_paused) {
        task->place.vy += 100;
        task->frame++;
        if (task->frame == 10) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_q_ketsu 801B0264 DrawBloodSuckWhirl
 * WHAT IT DOES: Draws one light of the whirl round the target.
 * HOW: It runs round the place on a circle that gets a tenth narrower in each of its 20 frames, and rises by 50.
 * Entry: nothing; the running task holds the place, the angle in valueC, the circle's radius in valueD and the height in stepD. Exit: the packet
 *      pointer moves on.
 */
void DrawBloodSuckWhirl(void)
{
    SVECTOR place;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    place.vx = task->place.vx + (rsin(task->valueC) * task->valueD >> 12);
    place.vz = task->place.vz + (rcos(task->valueC) * task->valueD >> 12);
    place.vy = task->place.vy + task->stepD;
    PlaceScaledBillboard(&place, 0x2000, 0);
    blood_suck_whirl_request.frame = task->frame % blood_suck_whirl_pictures;
    blood_suck_packet = DrawEffectSpriteFrame(&blood_suck_whirl_request, battle_frame->depths, 12, blood_suck_packet);
    if (!battle_paused) {
        task->valueD -= task->valueD / 10;
        task->stepD -= 50;
        task->valueC += 0x80;
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_q_ketsu 801B04B4 DrawBloodSuckBall
 * WHAT IT DOES: Draws one ball of light that flies back to the attacker.
 * HOW: It grows for 30 frames at the target. For ten frames it flies, on a circle round its path that opens and closes, and leaves a spark behind
 *      in each. Then it gets smaller again and lets drops fall. It ends at frame 60.
 * Entry: nothing; the running task holds place and step, the size in stepC and what the size is divided by in target; the circle is in valueC and
 *      valueD, and stepD opens it. Exit: the packet pointer moves on.
 */
void DrawBloodSuckBall(void)
{
    SVECTOR place;
    MovingEffectTask *task;
    MovingEffectTask *piece;

    task = &effect_tasks[current_effect_task];
    place.vx = task->place.vx + (rsin(task->valueC) * task->valueD >> 12);
    place.vy = task->place.vy + (rcos(task->valueC) * task->valueD >> 12);
    place.vz = task->place.vz;
    PlaceScaledBillboard(&place, task->stepC * 5 / task->target, 0);
    blood_suck_ball_request.frame = task->frame % blood_suck_ball_pictures;
    blood_suck_packet = DrawEffectSpriteFrame(&blood_suck_ball_request, battle_frame->depths, 12, blood_suck_packet);
    if (!battle_paused) {
        if (task->frame < 30) {
            task->stepC += 0xC0;
        }
        if (task->frame >= 30 && task->frame < 40) {
            task->place.vx += task->step.vx;
            task->place.vy += task->step.vy;
            task->place.vz += task->step.vz;
            task->stepD += 204;
            task->valueD = rsin(task->stepD) * 400 >> 12;
            task->valueC += 0x200;
            piece = &effect_tasks[StartEffectTask(DrawBloodSuckBallSpark)];
            piece->place.vx = task->place.vx + rand() % 800 - 400;
            piece->place.vy = task->place.vy + rand() % 800 - 400;
            piece->place.vz = task->place.vz + rand() % 800 - 400;
        }
        if (task->frame > 40) {
            task->stepC -= 0x100;
            piece = &effect_tasks[StartEffectTask(DrawBloodSuckDrop)];
            piece->place.vx = task->place.vx + rand() % 600 - 300;
            piece->place.vy = task->place.vy + rand() % 600 - 300;
            piece->place.vz = task->place.vz + rand() % 600 - 300;
            piece->valueC = rand() & 1;
        }
        task->frame++;
        if (task->frame == 60) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_q_ketsu 801B08E0 DrawBloodSuckModel
 * WHAT IT DOES: Draws the thing that flies to the target and sucks there.
 * HOW: A half clear model that turns, with five textures in turn, three times its size. It comes in and gets brighter for 20 frames. For 30 more it
 *      stays and is surrounded by the lights of a whirl; three balls of light leave it between frames 38 and 43. Then it fades and ends.
 * Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
 */
void DrawBloodSuckModel(void)
{
    MATRIX world;
    MATRIX screen;
    ModelDrawRequest model = { blood_suck_model, DRAW_HALF_CLEAR, 0, 0, 32, 0 };
    SVECTOR turn;
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s16 texture;
    s16 i;

    task = &effect_tasks[current_effect_task];
    turn.vx = turn.vz = 0;
    turn.vy = task->frame << 7;
    RotMatrixYXZ(&turn, &world);
    ScaleMatrix(&world, &blood_suck_model_scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    model.fade = blood_suck_brightness;
    texture = task->frame % 5;
    model.palette = texture * 192;
    blood_suck_packet = DrawEffectModel(&model, battle_frame->depths, 12, blood_suck_packet);
    if (!battle_paused) {
        if (task->frame < 20) {
            task->place.vx += task->step.vx;
            task->place.vy += task->step.vy;
            task->place.vz += task->step.vz;
            blood_suck_brightness += 6;
        }
        if (task->frame >= 20 && task->frame < 50) {
            for (i = 0; i < 1; i++) {
                piece = &effect_tasks[StartEffectTask(DrawBloodSuckWhirl)];
                piece->place.vx = task->place.vx;
                piece->place.vy = task->place.vy;
                piece->place.vz = task->place.vz;
                piece->valueC = rand() & 0xFFF;
                piece->valueD = 1000;
                piece->stepD = 1000;
            }
        }
        if (task->frame >= 38 && task->frame < 44 && task->frame % 2 == 0) {
            piece = &effect_tasks[StartEffectTask(DrawBloodSuckBall)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy - 500;
            piece->place.vz = task->place.vz;
            piece->step.vx = -task->step.vx << 1;
            piece->step.vy = -task->step.vy << 1;
            piece->step.vz = -task->step.vz << 1;
            piece->stepC = 0x100;
            piece->valueD = piece->stepD = 0;
            piece->target = (task->frame - 38) / 2 + 5;
        }
        if (task->frame > 50) {
            blood_suck_brightness -= 6;
            if (blood_suck_brightness == 0) {
                task->state = -1;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_q_ketsu 801B0C5C RunBloodSuck
 * WHAT IT DOES: Runs the attack on one target.
 * HOW: It sends the thing off at once, from above the attacker to a place above the target, in 20 steps. At frame 90 the target is hit and the
 *      attacker sounds. Round that time four sparks a frame appear near random parts of the attacker. It ends at frame 110.
 * Entry: nothing; the running task holds the attacker's middle in place, the target's in step, and both numbers. Exit: nothing.
 */
void RunBloodSuck(void)
{
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s32 height;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            piece = &effect_tasks[StartEffectTask(DrawBloodSuckModel)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy - 400;
            piece->place.vz = task->place.vz;
            piece->step.vx = (task->step.vx - piece->place.vx) / 20;
            height = piece->place.vy + 800;
            piece->step.vy = (task->step.vy - height) / 20;
            piece->step.vz = (task->step.vz - piece->place.vz) / 20;
        }
        if (task->frame == 90) {
            ShowTargetHit(task->target);
            PlayBattleSoundAtActor(7, task->otherActor, 64);
        }
        if (task->frame >= 87 && task->frame < 102) {
            for (i = 0; i < 4; i++) {
                piece = &effect_tasks[StartEffectTask(DrawBloodSuckAttackerSpark)];
                GetActorBonePosition(task->otherActor, rand() % battleModels[task->otherActor].partCount, &piece->place);
                piece->place.vx += rand() % 600 - 300;
                piece->place.vy += rand() % 600 - 300;
                piece->place.vz += rand() % 600 - 300;
            }
        }
        task->frame++;
        if (task->frame == 110) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_q_ketsu 801B1028 StartBloodSuck
 * WHAT IT DOES: Starts the attack.
 * HOW: Starts the task that changes the packet buffers, sends the textures to video RAM, starts a run for each target, four frames apart, and plays
 *      the attacker's sound.
 * Entry: the targets as bits, the attacker. Exit: nothing.
 */
void StartBloodSuck(s32 targets, s32 attacker)
{
    StartEffectTask(BloodSuckPacketBufferTask);
    EffectTexturesLoad(blood_suck_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartBloodSuckOnTarget);
    PlayBattleSoundAtActor(126, attacker, 64);
}
