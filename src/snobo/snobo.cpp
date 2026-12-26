#include "game.h"

/* WHAT IT DOES: Sets up the snowboard game when the program goes into it.
 * HOW: In game mode 8 the game is a part of the story, in any other mode it is the one of the
 *      Gold Saucer. The PlayStation library is told not to work by columns, then everything is
 *      loaded.
 * Entry: the graphics record.
 * Exit: snowboardInStory and snowboardReady are set. */
/* @implements 0x00718DD0 ff7 EnterSnowboard */
void EnterSnowboard(int graphics)
{
    if (currentGameMode == 8) {
        snowboardInStory = 1;
    } else {
        snowboardInStory = 0;
    }
    PsxSetColumnOrder(0);
    snowboardReady = StartSnowboard(graphics);
}

/* WHAT IT DOES: Ends the snowboard game and frees it.
 * HOW: Clears the picture, shows it, clears the second one too, and then frees all parts.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x00718E12 ff7 LeaveSnowboard */
void LeaveSnowboard(GraphicsState *graphics)
{
    ClearScreen(graphics);
    FlipScreen(graphics);
    ClearScreen(graphics);
    EndSnowboard();
}

/* WHAT IT DOES: Asks for the main mode, so that the game goes back to the field.
 * HOW: Notes module 11 as the one that ran before and mode 1, the field, as the one to come,
 *      fills in the five handlers of the main mode and requests it.
 * Entry: the graphics record.
 * Exit: the change of mode is asked for. */
/* @implements 0x00718E40 ff7 ReturnFromSnowboard */
void ReturnFromSnowboard(GraphicsState *graphics)
{
    int request[2];
    int enterHandler;
    int leaveHandlerUsed;
    int runHandler;
    int theMouseHandler;
    int curKeyHandler;

    previousModule = 11;
    currentGameMode = 1;
    runHandler = (int)RunMainMode;
    theMouseHandler = (int)OnMainMouseMove;
    curKeyHandler = (int)OnMainKey;
    enterHandler = (int)EnterMainMode;
    leaveHandlerUsed = (int)LeaveMainMode;
    RequestGameMode((int)request, graphics);
}

/* WHAT IT DOES: Runs one frame of the snowboard game.
 * HOW: Clears the picture to white, reads the buttons, starts a new round of the drawing pools,
 *      sets the switches of the renderer and lets the game move and draw. When the game says
 *      that it has ended, or could not be loaded, the main mode is asked for.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x00718E8F ff7 RunSnowboard */
void RunSnowboard(GraphicsState *graphics)
{
    if (snowboardReady) {
        ClearSnowboardScreen(0x3f800000, 0x3f800000, 0x3f800000, 0);
        ReadInputDevices(graphics);
        if (BeginScene(0, graphics)) {
            ResetInstancePool(graphics);
            ResetSpritePools(graphics);
            ResetSnowboardRender(graphics);
            SetSnowboardTexturing(graphics, 1);
            if (UpdateSnowboard(graphics)) {
                ReturnFromSnowboard(graphics);
            }
            EndScene(graphics);
        }
    } else {
        ReturnFromSnowboard(graphics);
    }
}

/* WHAT IT DOES: Puts the switches of the renderer into the state in which the snowboard game
 *      starts a frame.
 * HOW: Turns off switches 0 to 21 and turns on 15 and 16.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x00718F40 ff7 ResetSnowboardRender */
void ResetSnowboardRender(GraphicsState *graphics)
{
    int feature;

    for (feature = 0; feature < 22; feature++) {
        SetRenderFeature(feature, 0, graphics);
    }
    SetRenderFeature(15, 1, graphics);
    SetRenderFeature(16, 1, graphics);
}

/* WHAT IT DOES: Turns three switches of the renderer that belong together on or off.
 * HOW: Sets switches 3, 2 and 9 to the value given.
 * Entry: the graphics record; 1 for on, 0 for off.
 * Exit: nothing. */
/* @implements 0x00718F94 ff7 SetSnowboardTexturing */
void SetSnowboardTexturing(GraphicsState *graphics, int isOn)
{
    SetRenderFeature(3, isOn, graphics);
    SetRenderFeature(2, isOn, graphics);
    SetRenderFeature(9, isOn, graphics);
}

/* WHAT IT DOES: Clears the picture to a colour.
 * HOW: Puts the four parts of the colour into the order the renderer takes and clears with it.
 *      The parts are floats handed over as whole numbers.
 * Entry: red, green, blue and transparency.
 * Exit: nothing. */
/* @implements 0x00718FCF ff7 ClearSnowboardScreen */
void ClearSnowboardScreen(int redPart, int greenPart, int bluePart, int alphaPart)
{
    int blue;
    int green;
    int red;
    int opacity;
    GraphicsState *state;

    state = GetGraphicsState();
    red = redPart;
    green = greenPart;
    blue = bluePart;
    opacity = alphaPart;
    SetBackgroundColour((int)&blue, state);
    ClearScreen(state);
}

/* WHAT IT DOES: Does nothing with the mouse.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00719015 ff7 OnSnowboardMouse */
void OnSnowboardMouse(void)
{
}

/* WHAT IT DOES: Does nothing with the keys.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0071901A ff7 OnSnowboardKey */
void OnSnowboardKey(void)
{
}
