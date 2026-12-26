/* How the view turns once round the Earth before the summon Bahamut ZERO comes. */
#include "bahamut_zero.h"

#define QUARTER_FRAMES 45

extern TurnedWork *view_turn_work;

/*
 * @routine m_vahamut0 801B68E4 RollBahamutZeroView
 * WHAT IT DOES: Turns the view of space once round in 180 frames.
 * HOW: Four quarters of 45 frames, each with its own softness. Tilts round the other two axes are worked out as well, but set back to 0
 *      before the matrix is made.
 * Entry: the frame. Exit: the view bahamut_zero_view is turned.
 */
void RollBahamutZeroView(s32 frame)
{
    s32 done;

    if (frame < QUARTER_FRAMES) {
        done = (frame << 12) / QUARTER_FRAMES;
        done = EaseBahamutZeroProgress(done, -511);
        view_turn_work->turn.vx = 0;
        view_turn_work->turn.vy = done * 0x400 >> 12;
        view_turn_work->turn.vz = 0;
    } else {
        frame -= QUARTER_FRAMES;
        if (frame < QUARTER_FRAMES) {
            done = (frame << 12) / QUARTER_FRAMES;
            done = EaseBahamutZeroProgress(done, 767);
            view_turn_work->turn.vx = 0;
            view_turn_work->turn.vy = (done * 0x400 >> 12) + 0x400;
            view_turn_work->turn.vz = done * 0x200 >> 12;
        } else {
            frame -= QUARTER_FRAMES;
            if (frame < QUARTER_FRAMES) {
                done = (frame << 12) / QUARTER_FRAMES;
                done = EaseBahamutZeroProgress(done, -1023);
                view_turn_work->turn.vx = done * 0x600 >> 12;
                view_turn_work->turn.vy = (done * 0x400 >> 12) + 0x800;
                view_turn_work->turn.vz = (done * -0x300 >> 12) + 0x200;
            } else {
                frame -= QUARTER_FRAMES;
                done = (frame << 12) / QUARTER_FRAMES;
                done = EaseBahamutZeroProgress(done, 767);
                view_turn_work->turn.vx = (done * -0x600 >> 12) + 0x600;
                view_turn_work->turn.vy = (done * 0x400 >> 12) + 0xC00;
                view_turn_work->turn.vz = (done * 0x100 >> 12) - 0x100;
            }
        }
    }
    view_turn_work->turn.vx = view_turn_work->turn.vz = 0;
    RotMatrixYXZ(&view_turn_work->turn, &view_turn_work->matrix);
    view_turn_work->matrix.t[0] = view_turn_work->matrix.t[1] = view_turn_work->matrix.t[2] = 0;
    CompMatrix(&view_turn_work->matrix, &bahamut_zero_view, &bahamut_zero_view);
}
