#include "game.h"

/* WHAT IT DOES: Forgets all buttons at the end of a frame of the race.
 * HOW: Clears the fourteen marks.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00763FA0 ff7 ClearRaceButtons */
void ClearRaceButtons(void)
{
    raceButtonLeft = 0;
    raceButtonUp = 0;
    raceButtonDown = 0;
    raceButtonRight = 0;
    raceButtonSquare = 0;
    raceButtonCircle = 0;
    raceButtonTriangle = 0;
    raceButtonCross = 0;
    raceButtonR1 = 0;
    raceButtonR2 = 0;
    raceButtonL1 = 0;
    raceButtonL2 = 0;
    raceButtonStart = 0;
    raceButtonSelect = 0;
}

/* WHAT IT DOES: Ties the fourteen buttons of the race to keys of the keyboard.
 * HOW: Takes the key codes from a table, for the first of the three sets.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00764031 ff7 BindRaceKeys */
void BindRaceKeys(void)
{
    int button;
    int action;

    for (action = 0; action < 14; action++) {
        button = GetRaceButtonBit(action);
        SetInputBinding(0, button, raceKeyBindings[action].keyCode);
    }
}

/* WHAT IT DOES: Gives the bit of a button in the order of the PSX pad.
 * HOW: 0 to 3 are left, down, right and up, 4 start, 5 select, then the four buttons at the
 *      right and the four shoulder buttons.
 * Entry: the number of the button from 0 to 13.
 * Exit: the bit, or 200 for any other number. */
/* @implements 0x0076407F ff7 GetRaceButtonBit */
int GetRaceButtonBit(int action)
{
    switch (action) {
    case 0:
        return 0x8000;
        break;
    case 1:
        return 0x4000;
        break;
    case 2:
        return 0x2000;
        break;
    case 3:
        return 0x1000;
        break;
    case 4:
        return 0x800;
        break;
    case 5:
        return 256;
        break;
    case 6:
        return 128;
        break;
    case 7:
        return 64;
        break;
    case 8:
        return 32;
        break;
    case 9:
        return 16;
        break;
    case 10:
        return 8;
        break;
    case 11:
        return 2;
        break;
    case 12:
        return 4;
        break;
    case 13:
        return 1;
        break;
    default:
        return 200;
    }
}

/* WHAT IT DOES: Reads the buttons for the race.
 * HOW: Reads keyboard, mouse and joystick, and sets a mark for each button. The buttons at the
 *      place of start, select, the triangle and L2 count only when they are newly pressed, all
 *      others as long as they are held.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0076413C ff7 ReadRaceButtons */
void ReadRaceButtons(void)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    ReadInputDevices(graphics);
    if (IsRaceButtonHeld(0x1000)) {
        raceButtonUp = 1;
    }
    if (IsRaceButtonHeld(0x4000)) {
        raceButtonDown = 1;
    }
    if (IsRaceButtonHeld(0x8000)) {
        raceButtonLeft = 1;
    }
    if (IsRaceButtonHeld(0x2000)) {
        raceButtonRight = 1;
    }
    if (IsRaceButtonHeld(128)) {
        raceButtonSquare = 1;
    }
    if (IsRaceButtonHeld(32)) {
        raceButtonCircle = 1;
    }
    if (IsRaceButtonPressed(16)) {
        raceButtonTriangle = 1;
    }
    if (IsRaceButtonPressed(256)) {
        raceButtonSelect = 1;
    }
    if (IsRaceButtonHeld(8)) {
        raceButtonR1 = 1;
    }
    if (IsRaceButtonHeld(2)) {
        raceButtonR2 = 1;
    }
    if (IsRaceButtonHeld(4)) {
        raceButtonL1 = 1;
    }
    if (IsRaceButtonPressed(1)) {
        raceButtonL2 = 1;
    }
    if (IsRaceButtonHeld(64)) {
        raceButtonCross = 1;
    }
    if (IsRaceButtonPressed(0x800)) {
        raceButtonStart = 1;
    }
}

/* WHAT IT DOES: Tells whether one of the given buttons is newly pressed.
 * HOW: Turns the answer into 1 or 0.
 * Entry: the buttons as bits.
 * Exit: 1 or 0. */
/* @implements 0x007642BD ff7 IsRaceButtonPressed */
int IsRaceButtonPressed(int buttons)
{
    if (AreButtonsPressed(buttons)) {
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Tells whether one of the given buttons is held.
 * HOW: Turns the answer into 1 or 0.
 * Entry: the buttons as bits.
 * Exit: 1 or 0. */
/* @implements 0x007642DB ff7 IsRaceButtonHeld */
int IsRaceButtonHeld(int buttons)
{
    if (AreButtonsHeld(buttons)) {
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Joins the marks of the buttons into one number.
 * HOW: Puts each mark at its place in the order of the PSX pad.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007642F9 ff7 JoinRaceButtons */
void JoinRaceButtons(void)
{
    raceButtons = raceButtonLeft << 15 | raceButtonDown << 14 | raceButtonRight << 13 | raceButtonUp << 12 | raceButtonStart * 0x800 | raceButtonSelect * 256 | raceButtonSquare * 128 | raceButtonCross * 64 | raceButtonCircle * 32 | raceButtonTriangle * 16 | raceButtonR1 * 8 | raceButtonR2 * 2 | raceButtonL1 * 4 | raceButtonL2;
}
