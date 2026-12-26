#include "game.h"

/* WHAT IT DOES: Goes into the motorcycle chase.
 * HOW: Sets the frame number to 0, changes to the folder of the chase and keeps the old folder,
 *      then starts the chase. The answer of the start is not looked at.
 * Entry: nothing.
 * Exit: the chase is set up; highwayOldDirectory holds the folder to go back to. */
/* @implements 0x0064FDE0 ff7 EnterHighway */
void EnterHighway(void)
{
    void *folder;

    highwayFrameNumber = 0;
    folder = GetHighwayPath();
    ChangeDiskDirectory((s8 *)folder, (u8 *)highwayOldDirectory);
    StartHighwayGame();
}

/* WHAT IT DOES: Leaves the motorcycle chase.
 * HOW: Clears both pictures of the screen, frees the chase with its results stored, and goes
 *      back to the folder that was open before.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x0064FE10 ff7 LeaveHighway */
void LeaveHighway(GraphicsState *graphics)
{
    ClearScreen(graphics);
    FlipScreen(graphics);
    ClearScreen(graphics);
    EndHighwayGame();
    ChangeDiskDirectory((s8 *)highwayOldDirectory, 0);
}

/* WHAT IT DOES: Asks for the field as the next game mode.
 * HOW: Writes the previous module as 6 and the mode as 1, then hands on the five routines of
 *      the main mode. The two words at the start of the request are not filled.
 * Entry: the graphics record.
 * Exit: the change is asked for; it comes about after this frame. */
/* @implements 0x0064FE4D ff7 ReturnFromHighwayToField */
void ReturnFromHighwayToField(GraphicsState *graphics)
{
    int request[2];
    int enterRoutine;
    int leaveRoutine;
    int run;
    int mouseRoutine;
    int keyRoutineHere;

    previousModule = 6;
    currentGameMode = 1;
    run = (int)RunMainMode;
    mouseRoutine = (int)OnMainMouseMove;
    keyRoutineHere = (int)OnMainKey;
    enterRoutine = (int)EnterMainMode;
    leaveRoutine = (int)LeaveMainMode;
    RequestGameMode((int)request, graphics);
}

/* WHAT IT DOES: Clears the picture with a colour.
 * HOW: Sets the background colour from the four parts and clears the screen.
 * Entry: red, green, blue and alpha, floats handed on as whole words.
 * Exit: nothing. */
/* @implements 0x0064FE9C ff7 ClearHighwayScreen */
void ClearHighwayScreen(int red, int green, int blue, int alpha)
{
    int backgroundUsed;
    int myGreenPart;
    int redPart;
    int alphaPart;
    GraphicsState *oneGraphics;

    oneGraphics = GetGraphicsState();
    redPart = red;
    myGreenPart = green;
    backgroundUsed = blue;
    alphaPart = alpha;
    SetBackgroundColour((int)&backgroundUsed, oneGraphics);
    ClearScreen(oneGraphics);
}

/* WHAT IT DOES: Runs one frame of the motorcycle chase.
 * HOW: When the chase did not start, or is no longer running, it goes straight back to the
 *      field. Otherwise it clears the screen to black, reads the buttons, moves and draws
 *      everything, and forgets the buttons. When the chase is over it asks for the field.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x0064FEE2 ff7 RunHighway */
void RunHighway(GraphicsState *graphics)
{
    if (!highwayRunning) {
        ReturnFromHighwayToField(graphics);
    } else {
        highwayFrameNumber++;
        ClearHighwayScreen(0, 0, 0, 0x3f800000);
        ReadInputDevices(graphics);
        ReadHighwayButtons();
        DrawHighwayFrame(graphics);
        highwayButtons = 0;
        highwayDirection = highwayButtons;
        highwaySwing = highwayDirection;
        if (highwayIsOver) {
            ReturnFromHighwayToField(graphics);
        }
    }
}

/* WHAT IT DOES: Would take the mouse during the chase.
 * HOW: Does nothing.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0064FF77 ff7 OnHighwayMouse */
void OnHighwayMouse(void)
{
}

/* WHAT IT DOES: Would take the keys during the chase.
 * HOW: Does nothing.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0064FF7C ff7 OnHighwayKey */
void OnHighwayKey(void)
{
}
