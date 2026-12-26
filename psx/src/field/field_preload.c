/* Reading the next field's file while the player still walks. */
#include "ff7.h"
#include "field_models.h"

extern FieldState field_state;
extern s16 preloadState;
extern volatile s16 moviePlaying;
extern s16 movieInUse;
extern s16 movieJustEnded;
extern u8 *free_memory;

s32 DiscStep(void);
s32 MovieStart(void *to, s32 map);
void MovieStop(void);
void MoviePlay(void);

/*
 * @routine field 800AB310 NextFieldPreload
 * WHAT IT DOES: Keeps the reading of the next field's file going, one step a picture.
 * HOW: When the disc is free and the main loop is about to change to a field, the file is asked for; it goes behind
 *      the models of this field, but not above 801B0000. When the disc says the file is there, or the change is asked
 *      for, the state of the reading goes on.
 * Entry: nothing. Exit: the state in field_state.load_state, 2 when the main loop may change.
 */
void NextFieldPreload(void)
{
    if (preloadState == 1) {
        if (DiscStep() == 0) {
            preloadState = 2;
        }
    } else if (field_state.command == 20) {
        MovieStop();
        moviePlaying = 0;
        movieInUse = 0;
        field_state.load_state = 2;
    } else {
        switch (DiscStep()) {
        case 0:
            if (field_state.command == 3 && field_state.load_state == 0) {
                if (free_memory < (u8 *)0x801B0000) {
                    MovieStart(free_memory, field_state.command_map);
                } else {
                    MovieStart((void *)0x801B0000, field_state.command_map);
                }
                field_state.load_state = 1;
                movieInUse = 1;
            }
            if (moviePlaying == 1) {
                movieJustEnded = 1;
                moviePlaying = 0;
                movieInUse = 0;
                field_state.load_state = 2;
            }
            break;
        case 10:
            if (field_state.command == 3) {
                field_state.load_state = 2;
            }
            if (field_state.command == 4) {
                field_state.load_state = 1;
                MoviePlay();
                moviePlaying = 1;
            }
            break;
        }
    }
}
