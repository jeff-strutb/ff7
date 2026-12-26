/* The summon Typhon: a list of its own for pieces of ground and smoke, beside the battle's effect tasks. */
#include "typhon.h"

extern s16 effect_task_count;
extern TyphonPiece typhon_pieces[PIECES];
extern PieceRoutine typhon_piece_routines[PIECES];

/*
 * @routine m_tupon 801B1E40 TakeTyphonPiece
 * WHAT IT DOES: Starts a piece.
 * HOW: Takes the first free place, gives it the routine and sets its state and frame to 0.
 * Entry: the routine that runs it. Exit: its record, or 0 when the list is full.
 */
TyphonPiece *TakeTyphonPiece(PieceRoutine run)
{
    s32 i;

    for (i = 0; i < PIECES; i++) {
        if (!typhon_piece_routines[i]) {
            typhon_piece_routines[i] = run;
            typhon_pieces[i].state = 0;
            typhon_pieces[i].frame = 0;
            return &typhon_pieces[i];
        }
    }
    return 0;
}

/*
 * @routine m_tupon 801B1EB8 RunTyphonPieces
 * WHAT IT DOES: Runs all pieces, once in each frame.
 * HOW: A piece whose state has become -1 is taken out. The task ends when no piece is left and no other task runs.
 * Entry: nothing. Exit: nothing.
 */
void RunTyphonPieces(void)
{
    MovingEffectTask *task;
    s32 running;
    s32 i;

    task = &effect_tasks[current_effect_task];
    running = 0;
    for (i = 0; i < PIECES; i++) {
        if (typhon_piece_routines[i]) {
            typhon_piece_routines[i](&typhon_pieces[i]);
            if (typhon_pieces[i].state == -1) {
                typhon_piece_routines[i] = 0;
            } else {
                running++;
            }
        }
    }
    if (!running && effect_task_count < 2) {
        task->state = -1;
    }
}
