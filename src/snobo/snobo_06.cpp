#include "game.h"

/* WHAT IT DOES: Chooses the routines for the moving things of the course and starts them.
 * HOW: The ride of the story and the ride of the Gold Saucer each have three routines of their
 *      own; their addresses are kept, and the notes about pieces already reached are cleared.
 * Entry: nothing.
 * Exit: the three addresses are set. */
/* @implements 0x0072B530 ff7 SetupSlopeActors */
void SetupSlopeActors(void)
{
    if (snowboardInStory == 1) {
        slopeActorRoutine = (int)MoveStoryActors;
        slopeResetRoutine = (int)ClearStoryActors;
        slopePieceRoutine = (int)PlaceStoryPieceThings;
        ClearStoryPieces();
    } else {
        slopeActorRoutine = (int)MoveSlopeActors;
        slopeResetRoutine = (int)ClearSlopeActors;
        slopePieceRoutine = (int)PlaceSlopePieceThings;
        ClearSlopePieces();
    }
}

/* WHAT IT DOES: Moves and draws the moving things of the course.
 * HOW: Calls the routine that was chosen for this course.
 * Entry: the work area.
 * Exit: nothing. */
/* @implements 0x0072B586 ff7 DrawSlopeActors */
void DrawSlopeActors(SlopeWork *work)
{
    ((int (*)(int))slopeActorRoutine)((int)work);
}

/* WHAT IT DOES: Takes all moving things off the course.
 * HOW: Calls the routine that was chosen for this course.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0072B598 ff7 ResetSlopeActors */
void ResetSlopeActors(void)
{
    ((int (*)())slopeResetRoutine)();
}

/* WHAT IT DOES: Puts the things of one piece of the course into the game when the piece is
 *      reached.
 * HOW: Calls the routine that was chosen for this course.
 * Entry: the number of the piece.
 * Exit: nothing. */
/* @implements 0x0072B5A3 ff7 UpdateSlopeActors */
void UpdateSlopeActors(s16 piece)
{
    ((int (*)(s16))slopePieceRoutine)(piece);
}
