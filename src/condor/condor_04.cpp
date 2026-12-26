#include "game.h"

/* WHAT IT DOES: Clears the notes of the buttons of the fort battle.
 * HOW: Sets the 14 values to 0, once a frame.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FAAE0 ff7 ClearFortButtons */
void ClearFortButtons(void)
{
    fortLeftHeld = 0;
    fortUpHeld = 0;
    fortDownHeld = 0;
    fortRightHeld = 0;
    fortFastPressed = 0;
    fortOkPressed = 0;
    fortTrianglePressed = 0;
    fortCancelHeld = 0;
    fortR1Held = 0;
    fortR2Pressed = 0;
    fortL1Held = 0;
    fortL2Pressed = 0;
    fortStartPressed = 0;
    fortHelpPressed = 0;
}

/* WHAT IT DOES: Ties the buttons of the fort battle to keys.
 * HOW: Takes the bit of each of the 14 buttons and the code of its key from a table. Nothing
 *      calls it, so the settings of the game hold.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FAB71 ff7 BindFortButtons */
void BindFortButtons(void)
{
    int bit;
    int button;

    for (button = 0; button < 14; button++) {
        bit = GetFortButtonBit(button);
        SetInputBinding(0, bit, fortKeyTable[button].keyCode);
    }
}

/* WHAT IT DOES: Gives the bit of a button by its place in the table of keys.
 * HOW: The order is left, down, right, up, start, select, square, cross, circle, triangle, R1,
 *      R2, L1 and L2, with the bits of the PSX pad.
 * Entry: the place, 0 to 13.
 * Exit: the bit; 200 for any other place. */
/* @implements 0x005FABBF ff7 GetFortButtonBit */
int GetFortButtonBit(int button)
{
    switch (button) {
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

/* WHAT IT DOES: Tells whether the button that confirms was pressed.
 * HOW: Gives the noted value. Nothing calls it.
 * Entry: nothing.
 * Exit: 1 when it was pressed, else 0. */
/* @implements 0x005FAC7C ff7 IsFortOkPressed */
int IsFortOkPressed(void)
{
    return fortOkPressed;
}

/* WHAT IT DOES: Tells whether the button that confirms was pressed.
 * HOW: Gives the same noted value as the function before it. Nothing calls it.
 * Entry: nothing.
 * Exit: 1 when it was pressed, else 0. */
/* @implements 0x005FAC86 ff7 IsFortOkPressedToo */
int IsFortOkPressedToo(void)
{
    return fortOkPressed;
}

/* WHAT IT DOES: Tells whether the button that makes the cursor faster was pressed.
 * HOW: Gives the noted value. Nothing calls it.
 * Entry: nothing.
 * Exit: 1 when it was pressed, else 0. */
/* @implements 0x005FAC90 ff7 IsFortFastPressed */
int IsFortFastPressed(void)
{
    return fortFastPressed;
}

/* WHAT IT DOES: Tells whether the triangle button was pressed.
 * HOW: Gives the noted value. Nothing calls it.
 * Entry: nothing.
 * Exit: 1 when it was pressed, else 0. */
/* @implements 0x005FAC9A ff7 IsFortTrianglePressed */
int IsFortTrianglePressed(void)
{
    return fortTrianglePressed;
}

/* WHAT IT DOES: Tells whether the button that cancels was held.
 * HOW: Gives the noted value. Nothing calls it.
 * Entry: nothing.
 * Exit: 1 when it was held, else 0. */
/* @implements 0x005FACA4 ff7 IsFortCancelHeld */
int IsFortCancelHeld(void)
{
    return fortCancelHeld;
}

/* WHAT IT DOES: Asks for the up key and drops the answer.
 * HOW: Passes 38, the code Windows has for that key, where the bits of the buttons are wanted.
 *      Nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FACAE ff7 TestFortUpKey */
void TestFortUpKey(void)
{
    IsFortButtonHeld(38);
}

/* WHAT IT DOES: Asks for the down key and drops the answer.
 * HOW: Passes 40, the code Windows has for that key, where the bits of the buttons are wanted.
 *      Nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FACBD ff7 TestFortDownKey */
void TestFortDownKey(void)
{
    IsFortButtonHeld(40);
}

/* WHAT IT DOES: Asks for the left key and drops the answer.
 * HOW: Passes 37, the code Windows has for that key, where the bits of the buttons are wanted.
 *      Nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FACCC ff7 TestFortLeftKey */
void TestFortLeftKey(void)
{
    IsFortButtonHeld(37);
}

/* WHAT IT DOES: Asks for the right key and drops the answer.
 * HOW: Passes 39, the code Windows has for that key, where the bits of the buttons are wanted.
 *      Nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FACDB ff7 TestFortRightKey */
void TestFortRightKey(void)
{
    IsFortButtonHeld(39);
}

/* WHAT IT DOES: Tells whether the button for the help picture was pressed.
 * HOW: Gives the noted value.
 * Entry: nothing.
 * Exit: 1 when it was pressed, else 0. */
/* @implements 0x005FACEA ff7 IsFortHelpPressed */
int IsFortHelpPressed(void)
{
    return fortHelpPressed;
}

/* WHAT IT DOES: Tells whether the start button was pressed.
 * HOW: Gives the noted value. Nothing calls it.
 * Entry: nothing.
 * Exit: 1 when it was pressed, else 0. */
/* @implements 0x005FACF4 ff7 IsFortStartPressed */
int IsFortStartPressed(void)
{
    return fortStartPressed;
}

/* WHAT IT DOES: Tells whether the R2 button, which makes the battle faster, was pressed.
 * HOW: Gives the noted value. Nothing calls it.
 * Entry: nothing.
 * Exit: 1 when it was pressed, else 0. */
/* @implements 0x005FACFE ff7 IsFortR2Pressed */
int IsFortR2Pressed(void)
{
    return fortR2Pressed;
}

/* WHAT IT DOES: Tells whether the R1 button, which makes the battle faster, was held.
 * HOW: Gives the noted value. Nothing calls it.
 * Entry: nothing.
 * Exit: 1 when it was held, else 0. */
/* @implements 0x005FAD08 ff7 IsFortR1Held */
int IsFortR1Held(void)
{
    return fortR1Held;
}

/* WHAT IT DOES: Tells whether the L2 button, which makes the battle slower, was pressed.
 * HOW: Gives the noted value. Nothing calls it.
 * Entry: nothing.
 * Exit: 1 when it was pressed, else 0. */
/* @implements 0x005FAD12 ff7 IsFortL2Pressed */
int IsFortL2Pressed(void)
{
    return fortL2Pressed;
}

/* WHAT IT DOES: Tells whether the L1 button, which makes the battle slower, was held.
 * HOW: Gives the noted value. Nothing calls it.
 * Entry: nothing.
 * Exit: 1 when it was held, else 0. */
/* @implements 0x005FAD1C ff7 IsFortL1Held */
int IsFortL1Held(void)
{
    return fortL1Held;
}

/* WHAT IT DOES: Tells whether a button is held.
 * HOW: Turns the answer of the input into 1 or 0.
 * Entry: the bit of the button.
 * Exit: 1 when it is held, else 0. */
/* @implements 0x005FAD26 ff7 IsFortButtonHeld */
int IsFortButtonHeld(int buttonBit)
{
    if (AreButtonsHeld(buttonBit)) {
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Reads the buttons, and the mouse when it is in use, for this frame.
 * HOW: The directions, cancel, R1 and L1 count while they are held, the others only when they
 *      are newly pressed. The first mouse button confirms and the second cancels. The movement
 *      of the mouse counts as directions, but only while units are placed.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FAD44 ff7 ReadFortButtons */
void ReadFortButtons(void)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    ReadInputDevices(graphics);
    if (IsFortButtonHeld(0x1000)) {
        fortUpHeld = 1;
    }
    if (IsFortButtonHeld(0x4000)) {
        fortDownHeld = 1;
    }
    if (IsFortButtonHeld(0x8000)) {
        fortLeftHeld = 1;
    }
    if (IsFortButtonHeld(0x2000)) {
        fortRightHeld = 1;
    }
    if (IsFortButtonPressed(128)) {
        fortFastPressed = 1;
    }
    if (IsFortButtonPressed(32)) {
        fortOkPressed = 1;
    }
    if (IsFortButtonPressed(16)) {
        fortTrianglePressed = 1;
    }
    if (IsFortButtonPressed(256)) {
        fortHelpPressed = 1;
    }
    if (IsFortButtonHeld(8)) {
        fortR1Held = 1;
    }
    if (IsFortButtonPressed(2)) {
        fortR2Pressed = 1;
    }
    if (IsFortButtonHeld(4)) {
        fortL1Held = 1;
    }
    if (IsFortButtonPressed(1)) {
        fortL2Pressed = 1;
    }
    if (IsFortButtonHeld(64)) {
        fortCancelHeld = 1;
    }
    if (IsFortButtonPressed(0x800)) {
        fortStartPressed = 1;
    }
    if (fortMouseOn) {
        if (IsMouseButtonDown(223)) {
            fortOkPressed = 1;
        }
        if (IsMouseButtonDown(224)) {
            fortCancelHeld = 1;
        }
        if (fortPhase == 1 || fortPhase == 2) {
            if (fortMouseNeedsStart) {
                CentreFortMouse();
            } else {
                ReadFortMouseMove();
            }
        }
    }
}

/* WHAT IT DOES: Tells whether a button is newly pressed.
 * HOW: Turns the answer of the input into 1 or 0.
 * Entry: the bit of the button.
 * Exit: 1 when it is newly pressed, else 0. */
/* @implements 0x005FAF2B ff7 IsFortButtonPressed */
int IsFortButtonPressed(int buttonBit)
{
    if (AreButtonsPressed(buttonBit)) {
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Gives the place of the mouse pointer.
 * HOW: Copies it from the graphics record.
 * Entry: the record for the place.
 * Exit: nothing; the record is filled. */
/* @implements 0x005FAF49 ff7 GetFortMousePlace */
void GetFortMousePlace(FortMousePlace *placeOut)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    placeOut->x = graphics->cursorX;
    placeOut->y = graphics->cursorY;
}

/* WHAT IT DOES: Sets the place of the mouse pointer in the graphics record.
 * HOW: Writes both numbers; the pointer of Windows is not moved here.
 * Entry: the place.
 * Exit: nothing. */
/* @implements 0x005FAF76 ff7 SetFortMousePlace */
void SetFortMousePlace(int mouseX, int mouseY)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    graphics->cursorX = mouseX;
    graphics->cursorY = mouseY;
}

/* WHAT IT DOES: Puts the mouse pointer to a place and notes it as the last one.
 * HOW: Keeps the place that was noted before as well. Nothing calls it.
 * Entry: the new place.
 * Exit: nothing. */
/* @implements 0x005FAF9E ff7 MoveFortMouse */
void MoveFortMouse(int mouseX, int mouseY)
{
    fortMouseLastX = fortMouseX;
    fortMouseLastY = fortMouseY;
    SetFortMousePlace(mouseX, mouseY);
    fortMouseX = mouseX;
    fortMouseY = mouseY;
}

/* WHAT IT DOES: Gives the place of the mouse pointer, held inside a range.
 * HOW: The range is 0 to 496 from the left and -256 to 240 from above.
 * Entry: the record for the place.
 * Exit: nothing; the record is filled. */
/* @implements 0x005FAFDB ff7 GetFortMouseInRange */
void GetFortMouseInRange(FortMousePlace *placeOut)
{
    int unused[2];

    GetFortMousePlace(placeOut);
    if (placeOut->x < 0) {
        placeOut->x = 0;
    }
    if (placeOut->x > 496) {
        placeOut->x = 496;
    }
    if (placeOut->y < -256) {
        placeOut->y = -256;
    }
    if (placeOut->y > 240) {
        placeOut->y = 240;
    }
}

/* WHAT IT DOES: Switches control by mouse off and clears all its values.
 * HOW: Asks for a new starting place the next time the mouse is read.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FB042 ff7 InitFortMouse */
void InitFortMouse(void)
{
    fortMouseOn = 0;
    fortMouseStartX = 0;
    fortMouseStartY = 0;
    fortMouseX = 0;
    fortMouseY = 0;
    fortMouseSpeedX = 0;
    fortMouseSpeedY = 0;
    fortMouseLastX = 0;
    fortMouseLastY = 0;
    fortMouseNeedsStart = 1;
}

/* WHAT IT DOES: Clears the values of the mouse when control by mouse is switched on.
 * HOW: Asks for a new starting place the next time the mouse is read.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FB0AB ff7 RestartFortMouse */
void RestartFortMouse(void)
{
    fortMouseStartX = 0;
    fortMouseStartY = 0;
    fortMouseX = 0;
    fortMouseY = 0;
    fortMouseSpeedX = 0;
    fortMouseSpeedY = 0;
    fortMouseLastX = 0;
    fortMouseLastY = 0;
    fortMouseNeedsStart = 1;
}

/* WHAT IT DOES: Puts the mouse pointer to its resting place and notes that as the place
 *      movement is measured from.
 * HOW: The resting place is 128 by 128. All noted places become this one.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FB10A ff7 CentreFortMouse */
void CentreFortMouse(void)
{
    int mouseX;
    int placeY;

    SetFortMousePlace(128, 128);
    GetFortMousePlace((FortMousePlace *)&mouseX);
    fortMouseStartX = mouseX;
    fortMouseStartY = placeY;
    fortMouseNeedsStart = 0;
    fortMouseLastX = fortMouseStartX;
    fortMouseX = fortMouseLastX;
    fortMouseLastY = fortMouseStartY;
    fortMouseY = fortMouseLastY;
}

/* WHAT IT DOES: Turns the movement of the mouse into directions and speeds for the cursor.
 * HOW: The speed is half the way the pointer has moved from its resting place, and 1 in a
 *      direction in which it has not moved. A direction is set only for a speed above 0. After
 *      a movement the pointer goes back to the resting place.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FB17A ff7 ReadFortMouseMove */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void ReadFortMouseMove(void)
{
    int theMouseX;
    int mouseY;
    int hasMoved;

    hasMoved = 0;
    fortMouseSpeedX = 1;
    fortMouseSpeedY = 1;
    GetFortMouseInRange((FortMousePlace *)&theMouseX);
    if (theMouseX != fortMouseX) {
        fortMouseSpeedX = abs(theMouseX - fortMouseX) / 2;
        if (fortMouseSpeedX > 0) {
            if (theMouseX < fortMouseX) {
                fortLeftHeld = 1;
            } else {
                fortRightHeld = 1;
            }
        }
        hasMoved = 1;
    }
    if (mouseY != fortMouseY) {
        fortMouseSpeedY = abs(mouseY - fortMouseY) / 2;
        if (fortMouseSpeedY > 0) {
            if (mouseY < fortMouseY) {
                fortUpHeld = 1;
            } else {
                fortDownHeld = 1;
            }
        }
        hasMoved = 1;
    }
    if (hasMoved) {
        SetFortMousePlace(128, 128);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
