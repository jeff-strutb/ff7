/* The spell Freeze: the snow that gathers at the target. */
#include "freeze.h"

extern TintedSpriteRequest freeze_snowflake_request;

/*
 * @routine m_freeze 801B0020 DrawFreezeSnowflake
 * WHAT IT DOES: Draws one snowflake and moves it on.
 * HOW: It appears over five frames. Up to frame 25 of the snow it sinks and rises by a sine; then it flies to the target in five frames and ends.
 * Entry: nothing; the running task has the place, the size and the frame of the snow it began in. Exit: the packet pointer moves on.
 */
void DrawFreezeSnowflake(void)
{
    FreezeTask *task;
    s32 age;

    task = THIS_TASK(FreezeTask);
    if (task->frame < 5) {
        freeze_snowflake_request.colour.r = freeze_snowflake_request.colour.g = freeze_snowflake_request.colour.b = task->frame * MIDDLE_BRIGHTNESS / 5;
    } else {
        freeze_snowflake_request.colour.r = freeze_snowflake_request.colour.g = freeze_snowflake_request.colour.b = MIDDLE_BRIGHTNESS;
    }
    age = task->frame + task->state;
    if (age < 25) {
        if (!battle_paused) {
            task->place.vy += rsin((task->frame << 12) / 40) * 70 >> 12;
        }
    } else {
        age -= 25;
        if (age < 5) {
            if (!age) {
                task->step.vx = (freeze_target_place.vx - task->place.vx) / 5;
                task->step.vy = (freeze_target_place.vy - task->place.vy) / 5;
                task->step.vz = (freeze_target_place.vz - task->place.vz) / 5;
            }
            if (!battle_paused) {
                task->place.vx += task->step.vx;
                task->place.vy += task->step.vy;
                task->place.vz += task->step.vz;
            }
        } else {
            task->state = -1;
            return;
        }
    }
    PlaceScaledBillboard(&task->place, task->size, 0);
    DRAW_SPRITE(&freeze_snowflake_request, freeze_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_freeze 801B026C StartFreezeSnow
 * WHAT IT DOES: Starts the snow round the target.
 * HOW: Three flakes in each of 20 frames, 2000 to 4999 from the target in a random direction, most of them above it. Their size is random.
 * Entry: nothing. Exit: nothing.
 */
void StartFreezeSnow(void)
{
    FreezeTask *task;
    FreezeTask *flake;
    MATRIX *matrix;
    SVECTOR *turn;
    VECTOR *place;
    s32 *flag;
    s32 distance;
    s32 i;

    task = THIS_TASK(FreezeTask);
    if (!battle_paused) {
        matrix = FAST_MATRIX;
        turn = (SVECTOR *)(matrix + 1);
        place = (VECTOR *)(turn + 1);
        flag = (s32 *)(place + 1);
        for (i = 0; i < 3; i++) {
            flake = NEW_TASK(FreezeTask, DrawFreezeSnowflake);
            flake->state = task->frame;
            distance = rand() % 3000 + 2000;
            turn->vx = 0;
            turn->vy = rand() & 0xFFF;
            turn->vz = -(rand() % 0xA00 - 0x100);
            RotMatrixYXZ(turn, matrix);
            matrix->t[0] = freeze_target_place.vx;
            matrix->t[1] = freeze_target_place.vy;
            matrix->t[2] = freeze_target_place.vz;
            SetRotMatrix(matrix);
            SetTransMatrix(matrix);
            turn->vx = distance;
            turn->vy = 0;
            turn->vz = 0;
            RotTrans(turn, place, flag);
            flake->place.vx = place->vx;
            flake->place.vy = place->vy;
            flake->place.vz = place->vz;
            flake->size = rand() % 0xD00 + 0x500;
        }
        task->frame++;
        if (task->frame >= 20) {
            task->state = -1;
        }
    }
}
