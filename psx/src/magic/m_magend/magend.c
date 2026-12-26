/* The end of an enemy's magic: for two seconds pieces fly out of the attacker's middle, fall, and are gone when the target is hit. */
#include "../m_raise/spell_calls.h"

#define FRAMES 56

extern s16 magend_piece_landed;
extern SpriteFrameRequest magend_piece_request;
extern SVECTOR magend_piece_step;
extern void *magend_packet_pointer;

/*
 * @routine m_magend 801B0080 DrawMagendPiece
 * WHAT IT DOES: Draws one piece and moves it.
 * HOW: It falls faster and faster. It ends on the ground, or when the effect is over. While the battle is paused it is drawn but does not move.
 * Entry: nothing; the running task holds the place and the step. Exit: the packet pointer moves on.
 */
void DrawMagendPiece(void)
{
    MovingEffectTask *piece;

    piece = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&piece->place, 512, 0);
    DRAW_SPRITE(&magend_piece_request, magend_packet_pointer);
    if (!battle_paused) {
        piece->step.vy += 3;
        piece->place.vx += piece->step.vx;
        piece->place.vy += piece->step.vy;
        piece->place.vz += piece->step.vz;
        if (piece->place.vy > 0 || magend_piece_landed == 1) {
            piece->state = -1;
        }
        piece->frame++;
    }
}

/*
 * @routine m_magend 801B0174 RunMagend
 * WHAT IT DOES: Starts the pieces and hits the target.
 * HOW: One piece starts in each of 56 frames, near the attacker's middle. Its step is a fixed one turned at random, upwards and to both sides. Then
 *      the target is hit, all pieces are told to end, and the task ends. Nothing happens while the battle is paused.
 * Entry: nothing; the running task holds the target and the attacker. Exit: the sign for the end in a global.
 */
void RunMagend(void)
{
    SVECTOR turn;
    MATRIX matrix;
    s32 flag[2];
    MovingEffectTask *task;
    MovingEffectTask *piece;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame < FRAMES) {
            piece = &effect_tasks[StartEffectTask(DrawMagendPiece)];
            GetActorBonePosition(task->otherActor, battleModels[task->otherActor].centerPart, &piece->place);
            piece->place.vx += rand() % 200 - 100;
            piece->place.vy += rand() % 200 - 100;
            piece->place.vz += rand() % 200 - 100;
            turn.vx = rand() % 500 + 350;
            turn.vy = rand() % 500 - 250;
            turn.vz = 0;
            RotMatrixYXZ(&turn, &matrix);
            matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&magend_piece_step, &piece->step, flag);
        }
        task->frame++;
        if (task->frame == FRAMES) {
            ShowTargetHit(task->target);
            magend_piece_landed = 1;
            task->state = -1;
        }
    }
}
