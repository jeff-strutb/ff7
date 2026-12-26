/* Opcodes that make movies ready, play them and tell which picture they are at. */
#include "ff7.h"
#include "script_opcodes.h"

/* What the main loop is asked for. */
#define REQUEST_NONE 0
#define REQUEST_MOVIE_READY 3
#define REQUEST_MOVIE_PLAY 4
#define REQUEST_DURING_MOVIE 20     /* a script can put it in the place of the movie's */

/* How far that is. */
enum { REQUEST_NEW, REQUEST_RUNS, REQUEST_DONE };

extern u8 moviesLocked;
extern u8 pointerHidden;
extern s16 unplayed_movie_frame;

/*
 * @routine field 800CCD54 PrepareMovieOpcode
 * WHAT IT DOES: Opcode F8, pmvie: makes a movie ready to be played.
 * HOW: Asks the main loop for it with the movie's number and waits. When movies are off it is skipped.
 * Entry: nothing. Exit: goes on when the movie is ready, else the turn is over.
 */
s32 PrepareMovieOpcode(void)
{
    TRACE_OPCODE("pmvie", 1)
    if (moviesLocked) {
        PLACE += 2;
        return GO_ON;
    }
    switch (fieldState->request) {
    case REQUEST_MOVIE_READY:
        switch (fieldState->requestState) {
        case REQUEST_DONE:
            fieldState->request = REQUEST_NONE;
            fieldState->requestState = REQUEST_NEW;
            PLACE += 2;
            return GO_ON;
        case REQUEST_RUNS:
            return TURN_OVER;
        }
        break;
    case REQUEST_NONE:
        fieldState->request = REQUEST_MOVIE_READY;
        fieldState->requestValue = ARGUMENT(1);
        fieldState->requestState = REQUEST_NEW;
        break;
    }
    return TURN_OVER;
}

/*
 * @routine field 800CCE94 PlayMovieOpcode
 * WHAT IT DOES: Opcode F9, movie: plays the movie that is ready.
 * HOW: The pointing hand is hidden. Asks the main loop for the movie and waits for its end, or until another
 *      script has put request 20 in its place. When movies are off the count that stands for the picture begins at
 *      0 and the script goes on.
 * Entry: nothing. Exit: goes on when the movie is over, else the turn is over.
 */
s32 PlayMovieOpcode(void)
{
    TRACE_OPCODE("movie", 0)
    pointerHidden = 1;
    if (moviesLocked) {
        unplayed_movie_frame = 0;
        PLACE++;
        return GO_ON;
    }
    switch (fieldState->request) {
    case REQUEST_MOVIE_PLAY:
        switch (fieldState->requestState) {
        case REQUEST_DONE:
            fieldState->request = REQUEST_NONE;
            fieldState->requestState = REQUEST_NEW;
            PLACE++;
            return GO_ON;
        case REQUEST_RUNS:
            return TURN_OVER;
        }
        break;
    case REQUEST_DURING_MOVIE:
        PLACE++;
        return GO_ON;
    case REQUEST_NONE:
        fieldState->request = REQUEST_MOVIE_PLAY;
        fieldState->requestState = REQUEST_NEW;
        break;
    }
    return TURN_OVER;
}

/*
 * @routine field 800CCFE8 GetMovieFrameOpcode
 * WHAT IT DOES: Opcode FA, mvief: gives a variable the number of the movie's picture.
 * HOW: When movies are off a count takes its place and grows by one each time, so scripts that wait for a picture go on.
 * Entry: nothing. Exit: goes on.
 */
s32 GetMovieFrameOpcode(void)
{
    TRACE_OPCODE("mvief", 2)
    if (moviesLocked) {
        WriteFieldVariableWord(2, 2, unplayed_movie_frame);
        unplayed_movie_frame++;
        PLACE += 3;
        return GO_ON;
    }
    WriteFieldVariableWord(2, 2, fieldState->movieFrame);
    PLACE += 3;
    return GO_ON;
}
