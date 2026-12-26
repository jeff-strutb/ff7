#include "game.h"

/* WHAT IT DOES: Clears a record that asks for a driver and sets the kind of the driver.
 * HOW: The start routine of a DLL gets the default name new_dll_graphics_driver; the name of
 *      the DLL stays empty.
 * Entry: the kind of the driver and the record.
 * Exit: the record is ready to be used. */
/* @implements 0x00666570 ff7 InitDriverChoice */
void InitDriverChoice(int kind, GraphicsDriverChoice *choice)
{
    ClearMemory(36, (int)choice);
    choice->kind = kind;
    choice->startRoutineName = (int)"new_dll_graphics_driver";
}

/* WHAT IT DOES: Notes the kind of the driver and loads its DLL when the kind is 2.
 * HOW: Copies the whole record to the graphics record. For a DLL the start routine is looked up
 *      by its name; when it is missing the DLL stays loaded.
 * Entry: the record that asks for the driver, and the graphics record.
 * Exit: 1 when the driver can be used, 0 otherwise. */
/* @implements 0x00666595 ff7 ChooseGraphicsDriver */
int ChooseGraphicsDriver(GraphicsDriverChoice *choice, GraphicsState *state)
{
    int startRoutine;
    int dll;
    int ready;

    ready = 0;
    if (state) {
        state->driverKind = choice->kind;
        *(Block36 *)((char *)state + 0xa68) = *(Block36 *)choice;
        if (choice->kind == 2) {
            dll = LoadLibraryA(choice->dllName);
            if (dll) {
                startRoutine = GetProcAddress(dll, choice->startRoutineName);
                if (startRoutine) {
                    state->driverDllLoaded = 1;
                    state->driverDll = dll;
                    state->driverStartRoutine = startRoutine;
                    ready = 1;
                }
            }
        } else {
            ready = 1;
        }
    }
    return ready;
}

/* WHAT IT DOES: Sets the record of the software renderer.
 * HOW: Stores the address in the graphics record.
 * Entry: the record and the graphics record.
 * Exit: nothing. */
/* @implements 0x00666645 ff7 SetSoftwareRenderer */
void SetSoftwareRenderer(SoftwareRendererData *renderer, GraphicsState *state)
{
    state->softwareRenderer = renderer;
}

/* WHAT IT DOES: Gives the record of the software renderer.
 * HOW: Reads the address from the graphics record.
 * Entry: the graphics record.
 * Exit: the record, or 0 when the software renderer is not in use. */
/* @implements 0x00666656 ff7 GetSoftwareRenderer */
SoftwareRendererData *GetSoftwareRenderer(GraphicsState *state)
{
    void *renderer;

    renderer = state->softwareRenderer;
    return (SoftwareRendererData *)renderer;
}

/* WHAT IT DOES: Sets the table of the functions of the graphics driver.
 * HOW: Stores the address in the graphics record. Nothing in the program calls it.
 * Entry: the table and the graphics record.
 * Exit: nothing. */
/* @implements 0x0066666D ff7 SetDriverTable */
void SetDriverTable(int driver, DriverTableOwner *state)
{
    state->driverTable = driver;
}

/* WHAT IT DOES: Gives the table of the functions of the graphics driver.
 * HOW: Reads the address from the graphics record.
 * Entry: the graphics record.
 * Exit: the table. */
/* @implements 0x0066667E ff7 GetDriverTable */
DriverTable *GetDriverTable(GraphicsState *state)
{
    return (DriverTable *)state->driverTable;
}

/* WHAT IT DOES: Tells whether log lines are written.
 * HOW: Reads the mark of the graphics record.
 * Entry: the graphics record; it may be 0.
 * Exit: the mark, or 0 without a graphics record. */
/* @implements 0x0066668C ff7 GetLogEnabled */
int GetLogEnabled(GraphicsState *state)
{
    int enabled;

    enabled = 0;
    if (state) {
        enabled = state->logEnabled;
    }
    return enabled;
}

/* WHAT IT DOES: Turns the log lines on or off.
 * HOW: Sets the marks for the file and for the debugger alike.
 * Entry: 1 for on or 0 for off, and the graphics record, which may be 0.
 * Exit: nothing. */
/* @implements 0x006666B0 ff7 SetLogEnabled */
void SetLogEnabled(int enabled, GraphicsState *state)
{
    if (state) {
        state->logEnabled = enabled;
        state->debugOutput = enabled;
    }
}

/* WHAT IT DOES: Makes the handlers of the requested game mode the present ones.
 * HOW: Copies the handlers that enter, leave and run the mode and those of mouse and keyboard.
 * Entry: the graphics record; it may be 0.
 * Exit: the present handlers are those of the new mode. */
/* @implements 0x006666D3 ff7 TakeRequestedModeHandlers */
void TakeRequestedModeHandlers(GraphicsState *state)
{
    if (state) {
        state->enterMode = state->nextEnterMode;
        state->leaveMode = state->nextLeaveMode;
        state->runMode = state->nextRunMode;
        state->mouseHandler = state->nextMouseHandler;
        state->keyboardHandler = state->nextKeyboardHandler;
    }
}

/* WHAT IT DOES: Goes over to the game mode that was requested.
 * HOW: Leaves the present mode, takes the handlers of the new one, empties the sprite kit and
 *      enters the new mode. Nothing happens without a request.
 * Entry: the graphics record; it may be 0.
 * Exit: the new mode runs and the request is taken back. */
/* @implements 0x00666738 ff7 SwitchGameMode */
void SwitchGameMode(GraphicsState *state)
{
    if (state && state->modeRequested) {
        if (state->leaveMode) {
            ((int (*)(int))state->leaveMode)((int)state);
        }
        TakeRequestedModeHandlers(state);
        EmptySpriteKit(state->spriteKit);
        if (state->enterMode) {
            ((int (*)(int))state->enterMode)((int)state);
        }
        state->modeRequested = 0;
    }
}

/* WHAT IT DOES: Notes the handlers of the game mode that is to come next.
 * HOW: Copies the 28 bytes of the record. A request that is still waiting is not replaced.
 * Entry: the routines of the mode and the graphics record.
 * Exit: 1 when the request was noted, 0 otherwise. */
/* @implements 0x006667B2 ff7 RequestGameMode */
int RequestGameMode(int routines, GraphicsState *state)
{
    int noted;

    noted = 0;
    if (routines && (state && !state->modeRequested)) {
        *(Block28 *)((char *)state + 0xa0c) = *(Block28 *)routines;
        state->modeRequested = 1;
        noted = 1;
    }
    return noted;
}

/* WHAT IT DOES: Copies the handlers of the present game mode.
 * HOW: Copies five handlers; the first two words of the record are left as they are.
 * Entry: the record to fill and the graphics record; either may be 0.
 * Exit: the record holds the handlers. */
/* @implements 0x00666807 ff7 ReadGameModeHandlers */
void ReadGameModeHandlers(GameModeRoutines *routines, GraphicsState *state)
{
    if (routines && state) {
        routines->enterMode = state->enterMode;
        routines->leaveMode = state->leaveMode;
        routines->runMode = state->runMode;
        routines->mouseHandler = state->mouseHandler;
        routines->keyboardHandler = state->keyboardHandler;
    }
}

/* WHAT IT DOES: Starts a new round of the pool of drawing instances of the graphics record.
 * HOW: Raises the number of the round, which makes the instances of the last frame old.
 * Entry: the graphics record; it may be 0.
 * Exit: nothing. */
/* @implements 0x00666863 ff7 ResetInstancePool */
void ResetInstancePool(GraphicsState *state)
{
    if (state) {
        AdvanceInstancePool((InstanceRound *)state->instancePool);
    }
}

/* WHAT IT DOES: Starts the pools of the sprite kit of the graphics record anew.
 * HOW: Hands the sprite kit on.
 * Entry: the graphics record; it may be 0.
 * Exit: nothing. */
/* @implements 0x00666880 ff7 ResetSpritePools */
void ResetSpritePools(GraphicsState *state)
{
    if (state) {
        ResetSpriteKit((SoftwareRenderer *)state->spriteKit);
    }
}

/* WHAT IT DOES: Empties the list of drawings that wait for the later pass.
 * HOW: Hands on the list of the graphics record.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x0066689D ff7 ResetDeferredDrawings */
void ResetDeferredDrawings(GraphicsState *state)
{
    EmptyDeferredList(state->deferredDrawings);
}

/* WHAT IT DOES: Draws the drawings that waited for the later pass.
 * HOW: Hands on the list of the graphics record.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x006668B4 ff7 DrawDeferredDrawings */
void DrawDeferredDrawings(GraphicsState *state)
{
    DrawDeferredList(state->deferredDrawings, state);
}

/* WHAT IT DOES: Makes all blended drawings use one of the five blend states.
 * HOW: Takes the state from the row in the graphics record. Another number than 0 to 4 changes
 *      nothing.
 * Entry: the number of the blend state and the graphics record.
 * Exit: the state is noted and switched on. */
/* @implements 0x006668CF ff7 ForceBlendState */
void ForceBlendState(int blendMode, GraphicsState *state)
{
    if (blendMode >= 0 && blendMode < 5) {
        state->blendStateForced = 1;
        state->forcedBlendState = (RenderStateForm *)*(int *)((char *)state + blendMode * 4 + 0x820);
    }
}

/* WHAT IT DOES: Lets each blended drawing use its own blend state again.
 * HOW: Clears the mark that ForceBlendState has set.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x00666903 ff7 StopForcedBlendState */
void StopForcedBlendState(GraphicsState *state)
{
    state->blendStateForced = 0;
}

/* WHAT IT DOES: Chooses which part of a finished picture of the software renderer is copied to
 *      the screen.
 * HOW: Stores the choice in the graphics record. Nothing in the program calls this function.
 * Entry: not 0 to copy only the two rectangles of the graphics record, 0 to copy the viewport;
 *        and the graphics record.
 * Exit: nothing. */
/* @implements 0x00666915 ff7 SetCopyByRectangles */
void SetCopyByRectangles(int byRectangles, CopyChoiceOwner *state)
{
    state->copyByRectangles = byRectangles;
}

/* WHAT IT DOES: Sets the place and size of one of the two rectangles that are copied to the
 *      screen.
 * HOW: Stores the four numbers in the entry of the rectangle. Another number than 0 or 1
 *      changes nothing.
 * Entry: the number of the rectangle, four numbers for its place and size, and the graphics
 *        record.
 * Exit: nothing. */
/* @implements 0x00666926 ff7 SetCopyRectangle */
void SetCopyRectangle(int number, int left, int top, int width, int height, GraphicsState *state)
{
    CopyRectangle *rectangle;

    if (number >= 0 && number < 2) {
        rectangle = (CopyRectangle *)((int)state + number * 20 + 0x868);
        rectangle->left = left;
        rectangle->top = top;
        rectangle->width = width;
        rectangle->height = height;
    }
}

/* WHAT IT DOES: Sets the counter of the software renderer to 0.
 * HOW: Does nothing when the software renderer is not in use.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x00666971 ff7 ResetSoftwareDrawCount */
void ResetSoftwareDrawCount(GraphicsState *state)
{
    if (state->softwareRenderer) {
        state->softwareRenderer->rasterState->drawCount = 0;
    }
}

/* WHAT IT DOES: Gives the counter of the software renderer.
 * HOW: Reads it from the work space of the renderer.
 * Entry: the graphics record.
 * Exit: the counter, or 0 when the software renderer is not in use. */
/* @implements 0x00666997 ff7 GetSoftwareDrawCount */
int GetSoftwareDrawCount(GraphicsState *state)
{
    int count;

    count = 0;
    if (state->softwareRenderer) {
        count = state->softwareRenderer->rasterState->drawCount;
    }
    return count;
}
