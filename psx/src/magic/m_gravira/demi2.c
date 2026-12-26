/* The spell Demi2: the trail of its ball, and the ball that closes over the target. */
#include "../m_graviga1/demi.h"

extern TintedSpriteRequest demi_2_trail_request;
extern SpriteRectRequest demi_2_ball_request;
extern void *demi_2_packet_pointer;

/*
 * @routine m_gravira 801B0020 DrawDemi2Trail
 * WHAT IT DOES: Draws one ball of the trail that Demi2 leaves on its way.
 * HOW: A sprite of five pictures, one for each frame. Behind it the texture page is changed, so that later packets add their light again.
 * Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
 */
void DrawDemi2Trail(void)
{
    DemiEffectTask *task;
    MATRIX *matrix;

    task = RUNNING_DEMI_TASK;
    matrix = PlaceScaledBillboard(&task->place, 0xD00, 0);
    if (matrix->t[2] > 0) {
        ChangeTexturePage(&battle_frame->depths[matrix->t[2] >> 4], PAGE_ADDS);
        demi_2_trail_request.frame = task->frame;
        DRAW_SPRITE(&demi_2_trail_request, demi_2_packet_pointer);
    }
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 5) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_gravira 801B01E0 DrawDemi2Ball
 * WHAT IT DOES: Draws the ball that closes over the target.
 * HOW: It shrinks from three times its size to nothing in 40 frames and gets bright in the first 20.
 * Entry: nothing; the running task has the place and how much nearer to the camera the ball is drawn. Exit: the packet pointer moves on.
 */
void DrawDemi2Ball(void)
{
    DemiEffectTask *task;
    MATRIX *matrix;
    s32 frame;
    s32 size;

    task = RUNNING_DEMI_TASK;
    size = task->frame * -0x3000 / 40 + 0x3000;
    frame = task->frame;
    if (frame < 20) {
        demi_2_ball_request.colour.r = demi_2_ball_request.colour.g = demi_2_ball_request.colour.b = frame * 128 / 20;
    } else {
        frame -= 20;
        if (frame < 20) {
            demi_2_ball_request.colour.r = demi_2_ball_request.colour.g = demi_2_ball_request.colour.b = 128;
        } else {
            task->state = -1;
            return;
        }
    }
    matrix = PlaceScaledBillboard(&task->place, size, task->nearer);
    if (matrix->t[2] > 0) {
        ChangeTexturePage(&battle_frame->depths[matrix->t[2] >> 4], PAGE_ADDS);
        DRAW_RECT(&demi_2_ball_request, demi_2_packet_pointer);
    }
    if (!battle_paused) {
        task->frame++;
    }
}
