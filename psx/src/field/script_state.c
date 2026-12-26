/* Opcodes that change what the field as a whole does: tutorials, locks, the disc, the end of the game. */
#include "ff7.h"
#include "field_script.h"

/* What the main loop is asked for. */
#define COMMAND_MENU 9
#define COMMAND_DISC 13
#define COMMAND_GAME_OVER 26
#define CARRIED_OUT 2

extern u8 musicLocked;
extern u8 closeWindowsPending;
extern s32 fieldTutorialScript;
extern u8 requiredDisc;
extern u8 scriptLocksPlayer;
extern u8 modelAnimState[];

/*
 * @routine field 800C4EE8 RunTutorialOpcode
 * WHAT IT DOES: Opcode 21, tutor: runs a tutorial in the menu.
 * HOW: The tutorial is an extra block of the script file. Closes the windows, asks the main loop for the menu and waits
 *      until it is left.
 * Entry: nothing. Exit: the turn is over until the command is carried out.
 */
s32 RunTutorialOpcode(void)
{
    s16 block;

    TRACE_OPCODE("tutor", 1)
    if (fieldState->command == 0) {
        fieldState->command = COMMAND_MENU;
        closeWindowsPending = 1;
        fieldState->command_map = 1;
        fieldState->load_state = 0;
        block = ARGUMENT(1);
        TRACE_VALUE("data=", block, 2)
        fieldTutorialScript = (s32)fieldScript + GetScriptBlockOffset(block);
        return TURN_OVER;
    }
    if (fieldState->command == COMMAND_MENU) {
        TRACE_VALUE("evt result=", fieldState->load_state, 2)
        if (fieldState->load_state == CARRIED_OUT) {
            fieldState->command = 0;
            fieldState->load_state = 0;
            PLACE += 2;
            return GO_ON;
        }
    }
    return TURN_OVER;
}

/*
 * @routine field 800C506C LockMusicOpcode
 * WHAT IT DOES: Opcode F5, mulck: locks the music, or lets it be changed again.
 * HOW: While it is locked the opcodes for music do nothing.
 * Entry: nothing. Exit: goes on.
 */
s32 LockMusicOpcode(void)
{
    TRACE_OPCODE("mulck", 1)
    musicLocked = ARGUMENT(1);
    PLACE += 2;
    return GO_ON;
}

/*
 * @routine field 800C50EC SetBackgroundMovieOpcode
 * WHAT IT DOES: Opcode 27, bgmovie: says whether a movie is the background.
 * HOW: Puts the argument in the state of the field.
 * Entry: nothing. Exit: goes on.
 */
s32 SetBackgroundMovieOpcode(void)
{
    TRACE_OPCODE("bgmovie", 1)
    fieldState->background_movie = ARGUMENT(1);
    PLACE += 2;
    return GO_ON;
}

/*
 * @routine field 800C5194 SetScriptFlagOpcode
 * WHAT IT DOES: Opcode 61, scrlo: sets a mark in the state of the field.
 * HOW: Puts the argument there. What the mark does is not known.
 * Entry: nothing. Exit: goes on.
 */
s32 SetScriptFlagOpcode(void)
{
    TRACE_OPCODE("scrlo", 1)
    fieldState->script_flag = ARGUMENT(1);
    PLACE += 2;
    return GO_ON;
}

/*
 * @routine field 800C523C AskForDiscOpcode
 * WHAT IT DOES: Opcode 0E, dskcg: asks for another disc.
 * HOW: Asks the main loop for it and waits until the disc is in.
 * Entry: nothing. Exit: the turn is over until the command is carried out.
 */
s32 AskForDiscOpcode(void)
{
    TRACE_OPCODE("dskcg", 1)
    switch (fieldState->command) {
    case 0:
        fieldState->command = COMMAND_DISC;
        requiredDisc = ARGUMENT(1);
        return TURN_OVER;
    case COMMAND_DISC:
        if (fieldState->load_state == CARRIED_OUT) {
            fieldState->command = 0;
            PLACE += 2;
            return GO_ON;
        }
    default:
        return TURN_OVER;
    }
}

/*
 * @routine field 800C532C LockPlayerOpcode
 * WHAT IT DOES: Opcode 33, uc: takes the player's model away from the keys, or gives it back.
 * HOW: Notes the lock twice. When it ends, the model's animation is free again.
 * Entry: nothing. Exit: goes on.
 */
s32 LockPlayerOpcode(void)
{
    TRACE_OPCODE("uc", 1)
    scriptLocksPlayer = fieldState->player_locked = ARGUMENT(1);
    if (scriptLocksPlayer == 0) {
        modelAnimState[fieldState->player_model] = ANIMATION_FREE;
    }
    PLACE += 2;
    return GO_ON;
}

/*
 * @routine field 800C5414 SwitchEncountersOpcode
 * WHAT IT DOES: Opcode 71, btlon: switches the battles of the field off or on.
 * HOW: Puts the argument in the state of the field; 0 is on.
 * Entry: nothing. Exit: goes on.
 */
s32 SwitchEncountersOpcode(void)
{
    TRACE_OPCODE("btlon", 1)
    fieldState->encounters_off = ARGUMENT(1);
    PLACE += 2;
    return GO_ON;
}

/*
 * @routine field 800C54BC HideMapOpcode
 * WHAT IT DOES: Opcode 69, mpdsp: hides the background or shows it.
 * HOW: Puts the argument in the state of the field; 0 shows it.
 * Entry: nothing. Exit: goes on.
 */
s32 HideMapOpcode(void)
{
    TRACE_OPCODE("mpdsp", 1)
    fieldState->map_hidden = ARGUMENT(1);
    PLACE += 2;
    return GO_ON;
}

/*
 * @routine field 800C5564 SwitchMovieCameraOpcode
 * WHAT IT DOES: Opcode FB, mvcam: says whether the view follows a movie's camera.
 * HOW: Puts the argument in the state of the field; 0 lets it follow.
 * Entry: nothing. Exit: goes on.
 */
s32 SwitchMovieCameraOpcode(void)
{
    TRACE_OPCODE("mvcam", 1)
    fieldState->movie_camera_off = ARGUMENT(1);
    PLACE += 2;
    return GO_ON;
}

/*
 * @routine field 800C560C GameOverOpcode
 * WHAT IT DOES: Opcode FF, gmovr: ends the game.
 * HOW: Asks the main loop for it. The script never goes on from here.
 * Entry: nothing. Exit: the turn is over.
 */
s32 GameOverOpcode(void)
{
    TRACE_OPCODE("gmovr", 0)
    fieldState->command = COMMAND_GAME_OVER;
    fieldState->load_state = 0;
    return TURN_OVER;
}
