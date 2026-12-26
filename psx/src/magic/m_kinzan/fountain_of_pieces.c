/* The attack Kinzan: a fountain of turning pieces that rise from the attacker, bounce off the ground and fade. */
#include "../m_jibaku2/attack_calls.h"

extern u8 kinzan_textures[];
extern TintedSpriteRequest kinzan_piece_request;
extern s16 kinzan_light;
extern SVECTOR kinzan_attacker_place;
extern void *kinzan_packet_pointer;

extern void KinzanPacketBufferTask(void);
extern void StartKinzanOnTarget();

/*
 * @routine m_kinzan 801B008C DrawKinzanPiece
 * WHAT IT DOES: Draws one piece.
 * HOW: A sprite with a place in the battle and a turn that does not follow the camera. Its step downwards grows by 20 a frame and turns round at
 *      the ground. In the last eight of its 30 frames it is half clear and gets darker.
 * Entry: nothing; the running task holds place, step and angle (valueC), and in stepC which picture it is. Exit: the packet pointer moves on.
 */
void DrawKinzanPiece(void)
{
    MATRIX own;
    MATRIX screen;
    SVECTOR turn;
    s32 flag;
    MovingEffectTask *task;
    s16 light;
    s16 i;

    task = &effect_tasks[current_effect_task];
    for (i = 0; i < 3; i++) {
        screen.m[0][i] = screen.m[1][i] = screen.m[2][i] = 0;
    }
    light = task->frame < 22 ? 8 : 30 - task->frame;
    turn.vx = task->valueC;
    turn.vy = task->valueC >> 1;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&task->place, (VECTOR *)screen.t, &flag);
    screen.m[0][0] = screen.m[1][1] = screen.m[2][2] = 0x1000;
    RotMatrixYXZ(&turn, &own);
    MulMatrix(&screen, &own);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    kinzan_piece_request.frame = task->stepC;
    kinzan_piece_request.colour.r = kinzan_piece_request.colour.g = kinzan_piece_request.colour.b = light << 4;
    kinzan_piece_request.colour.cd = light == 8 ? FACE_SOLID : FACE_HALF_CLEAR;
    kinzan_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kinzan_piece_request, battle_frame->depths, 12, kinzan_packet_pointer);
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        if (task->place.vy > 0) {
            task->place.vy = 0;
            task->step.vy *= -1;
        }
        task->step.vy += 20;
        task->valueC += 0x100;
        task->frame++;
        if (task->frame == 30) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kinzan 801B02B0 RunKinzan
 * WHAT IT DOES: Runs the attack against one target.
 * HOW: Yellow light that flickers comes over the picture in the first 16 frames and goes again from frame 55 on. Each of the first 38 frames throws
 *      three pieces up from the attacker in random directions. The hit comes in frame 60, and frame 70 is the end.
 * Entry: nothing; the running task holds the target's number in valueD. Exit: the packet pointer moves on.
 */
void RunKinzan(void)
{
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s16 light;
    s16 angle;
    s16 speed;
    s16 i;

    task = &effect_tasks[current_effect_task];
    light = kinzan_light * (task->frame % 2 + 3) >> 2;
    battle_packet_pointer = AddScreenColour(light, light, light >> 1);
    if (!battle_paused) {
        if (task->frame < 16) {
            kinzan_light += 4;
        }
        if (task->frame > 54) {
            kinzan_light -= 4;
        }
        if (task->frame < 38) {
            for (i = 0; i < 3; i++) {
                piece = &effect_tasks[StartEffectTask(DrawKinzanPiece)];
                piece->place.vx = kinzan_attacker_place.vx;
                piece->place.vy = kinzan_attacker_place.vy;
                piece->place.vz = kinzan_attacker_place.vz;
                angle = rand() % 0x1000;
                speed = rand() % 200;
                piece->step.vx = rsin(angle) * speed >> 12;
                piece->step.vz = rcos(angle) * speed >> 12;
                piece->step.vy = -200 - rand() % 200;
                piece->stepC = rand() % 4;
                piece->valueC = rand() % 0x1000;
            }
        }
        if (task->frame == 60) {
            ShowTargetHit(task->valueD);
        }
        task->frame++;
        if (task->frame == 70) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kinzan 801B0678 StartKinzanTargets
 * WHAT IT DOES: Starts the attack.
 * HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, starts one attack for each target with four frames between
 *      them, and plays the sound.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartKinzanTargets(s32 targets, s32 attacker)
{
    StartEffectTask(KinzanPacketBufferTask);
    EffectTexturesLoad(kinzan_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartKinzanOnTarget);
    PlayBattleSoundAtActor(286, attacker, 64);
}
