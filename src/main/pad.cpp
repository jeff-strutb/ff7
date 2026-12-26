#include "game.h"

/* WHAT IT DOES: Makes keyboard, mouse and joystick ready when the program starts.
 * HOW: Clears the buttons, keeps the graphics record for the place of the pointer, starts
 *      DirectInput, ties all buttons to their usual keys and starts the clock of the repeats.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x0041A120 ff7 StartInput */
void StartInput(GraphicsState *graphics)
{
    buttonsPressed ^= buttonsPressed;
    heldButtons ^= heldButtons;
    inputGraphics = graphics;
    StartDirectInput(inputGraphics);
    SetDefaultBindings();
    inputTime = timeGetTime();
    previousInputTime = inputTime;
    repeatTimePassed = 0;
}

/* WHAT IT DOES: Gives keyboard, mouse and joystick back when the program ends.
 * HOW: Stops DirectInput.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0041A184 ff7 StopInput */
void StopInput(void)
{
    StopDirectInput();
}

/* WHAT IT DOES: Reads keyboard, mouse and joystick and works out which buttons of the game are
 *      held and which are new.
 * HOW: Moves the pointer with the mouse and keeps it on the screen. Then goes through the three
 *      sets of 25 buttons; a button counts as held when its code is held in any of the sets.
 *      Codes below 222 are keys, 223 to 225 the left, right and middle mouse button, 227 to 230
 *      the directions of the joystick, 235 to 244 its ten buttons. New buttons are those that
 *      were not held the last time. With a time for repeats set, the clock of the repeats goes
 *      on. Without a graphics record from now or before it stops after reading the devices.
 * Entry: the graphics record, or 0 to take the one it has.
 * Exit: nothing. */
/* @implements 0x0041A18E ff7 ReadInputDevices */
void ReadInputDevices(GraphicsState *graphics)
{
    int buttonIndex;
    int bindingSet;

    mouseState = ReadMouseState();
    keyboardState = ReadKeyboardState();
    joystickState = ReadJoystickState();
    if (graphics) {
        inputGraphics = graphics;
    } else if (!inputGraphics) {
        return;
    }
    if (mouseState) {
        inputGraphics->cursorX += mouseState->movedX;
        if (inputGraphics->cursorX < 0) {
            inputGraphics->cursorX = 0;
        }
        if (inputGraphics->cursorX >= inputGraphics->screenWidth) {
            inputGraphics->cursorX = inputGraphics->screenWidth - 1;
        }
        inputGraphics->cursorY += mouseState->movedY;
        if (inputGraphics->cursorY < 0) {
            inputGraphics->cursorY = 0;
        }
        if (inputGraphics->cursorY >= inputGraphics->screenHeight) {
            inputGraphics->cursorY = inputGraphics->screenHeight - 1;
        }
        mousePointX = inputGraphics->cursorX;
        mousePointY = inputGraphics->cursorY;
    }
    previousHeldButtons = heldButtons;
    heldButtons ^= heldButtons;
    for (bindingSet = 0; bindingSet < 3; bindingSet++) {
        for (buttonIndex = 0; buttonIndex < 25; buttonIndex++) {
            if ((u32)*(int *)((char *)inputBindings + bindingSet * 100 + buttonIndex * 4 + 4) < 222) {
                if (keyboardState && keyboardState[*(int *)((char *)inputBindings + bindingSet * 100 + buttonIndex * 4 + 4)] & 0x80) {
                    heldButtons |= 1 << buttonIndex;
                }
            } else {
                if (mouseState) {
                    switch (*(int *)((char *)inputBindings + bindingSet * 100 + buttonIndex * 4 + 4)) {
                    case 223:
                        if (mouseState->leftButton & 0x80) {
                            heldButtons |= 1 << buttonIndex;
                        }
                        break;
                    case 224:
                        if (mouseState->rightButton & 0x80) {
                            heldButtons |= 1 << buttonIndex;
                        }
                        break;
                    case 225:
                        if (mouseState->middleButton & 0x80) {
                            heldButtons |= 1 << buttonIndex;
                        }
                    }
                }
                if (joystickState) {
                    switch (*(int *)((char *)inputBindings + bindingSet * 100 + buttonIndex * 4 + 4)) {
                    case 227:
                        if (joystickState->isUp) {
                            heldButtons |= 1 << buttonIndex;
                        }
                        break;
                    case 228:
                        if (joystickState->isDown) {
                            heldButtons |= 1 << buttonIndex;
                        }
                        break;
                    case 229:
                        if (joystickState->isLeft) {
                            heldButtons |= 1 << buttonIndex;
                        }
                        break;
                    case 230:
                        if (joystickState->isRight) {
                            heldButtons |= 1 << buttonIndex;
                        }
                        break;
                    case 235:
                        if (joystickState->button1) {
                            heldButtons |= 1 << buttonIndex;
                        }
                        break;
                    case 236:
                        if (joystickState->button2) {
                            heldButtons |= 1 << buttonIndex;
                        }
                        break;
                    case 237:
                        if (joystickState->button3) {
                            heldButtons |= 1 << buttonIndex;
                        }
                        break;
                    case 238:
                        if (joystickState->button4) {
                            heldButtons |= 1 << buttonIndex;
                        }
                        break;
                    case 239:
                        if (joystickState->button5) {
                            heldButtons |= 1 << buttonIndex;
                        }
                        break;
                    case 240:
                        if (joystickState->button6) {
                            heldButtons |= 1 << buttonIndex;
                        }
                        break;
                    case 241:
                        if (joystickState->button7) {
                            heldButtons |= 1 << buttonIndex;
                        }
                        break;
                    case 242:
                        if (joystickState->button8) {
                            heldButtons |= 1 << buttonIndex;
                        }
                        break;
                    case 243:
                        if (joystickState->button9) {
                            heldButtons |= 1 << buttonIndex;
                        }
                        break;
                    case 244:
                        if (joystickState->button10) {
                            heldButtons |= 1 << buttonIndex;
                        }
                    }
                }
            }
        }
    }
    buttonsPressed = (heldButtons & previousHeldButtons ^ ~0x0) & heldButtons;
    if (inputBindings[0].repeatTime) {
        inputTime = timeGetTime();
        repeatTimePassed += inputTime - previousInputTime;
        previousInputTime = inputTime;
        UpdateInputRepeat();
    }
}

/* WHAT IT DOES: Ties a button of the game to a key, a mouse button or a joystick button.
 * HOW: The number of the highest bit gives the place in the set. Counting starts at 1, as the
 *      first word of the table is the time between repeats.
 * Entry: the set, 0 to 2; the bit of the button; the code of the key.
 * Exit: nothing. */
/* @implements 0x0041A75F ff7 SetInputBinding */
void SetInputBinding(int bindingSet, u32 buttonBit, int inputCode)
{
    int buttonPlace;

    buttonPlace = 1;
    while (buttonBit >> buttonPlace) {
        buttonPlace++;
    }
    *(int *)((char *)inputBindings + bindingSet * 100 + buttonPlace * 4) = inputCode;
}

/* WHAT IT DOES: Ties all buttons to their usual keys, mouse and joystick buttons.
 * HOW: Clears the three sets, sets the keyboard and the joystick, and then the buttons above
 *      bit 15 that the player cannot change: Escape or joystick button 2 for bit 16, the four
 *      arrow keys or the stick for bits 17 to 20, Enter for bit 21, the left or right mouse
 *      button for bit 22 and joystick buttons 1 and 3 for bits 23 and 24. The third set stays
 *      empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0041A798 ff7 SetDefaultBindings */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void SetDefaultBindings(void)
{
    memset(&inputBindings[0].buttonCodes, 0, 300);
    SetDefaultKeyBindings();
    SetDefaultJoystickBindings();
    SetInputBinding(0, 0x10000, 1);
    SetInputBinding(1, 0x10000, 236);
    SetInputBinding(0, 0x200000, 28);
    SetInputBinding(0, 0x20000, 200);
    SetInputBinding(0, 0x40000, 208);
    SetInputBinding(0, 0x80000, 203);
    SetInputBinding(0, 0x100000, 205);
    SetInputBinding(1, 0x20000, 227);
    SetInputBinding(1, 0x40000, 228);
    SetInputBinding(1, 0x80000, 229);
    SetInputBinding(1, 0x100000, 230);
    SetInputBinding(0, 0x400000, 223);
    SetInputBinding(1, 0x400000, 224);
    SetInputBinding(0, 0x800000, 235);
    SetInputBinding(0, 0x1000000, 237);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Ties the buttons of the game to their usual keys.
 * HOW: Fills the first set, mostly with the keys of the number pad and with the right Ctrl key
 *      for the button of bit 5. The button of bit 8 is set twice to the same key.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0041A8DD ff7 SetDefaultKeyBindings */
void SetDefaultKeyBindings(void)
{
    SetInputBinding(0, 32, 156);
    SetInputBinding(0, 64, 82);
    SetInputBinding(0, 16, 78);
    SetInputBinding(0, 256, 74);
    SetInputBinding(0, 128, 83);
    SetInputBinding(0, 0x1000, 72);
    SetInputBinding(0, 0x2000, 77);
    SetInputBinding(0, 0x4000, 80);
    SetInputBinding(0, 0x8000, 75);
    SetInputBinding(0, 1, 71);
    SetInputBinding(0, 4, 73);
    SetInputBinding(0, 2, 79);
    SetInputBinding(0, 8, 81);
    SetInputBinding(0, 256, 74);
    SetInputBinding(0, 0x800, 76);
}

/* WHAT IT DOES: Ties the buttons of the game to the usual buttons of the joystick.
 * HOW: Fills the second set: the ten buttons of the joystick for the buttons and its stick for
 *      the four directions.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0041A9CF ff7 SetDefaultJoystickBindings */
void SetDefaultJoystickBindings(void)
{
    SetInputBinding(1, 1, 241);
    SetInputBinding(1, 2, 242);
    SetInputBinding(1, 4, 239);
    SetInputBinding(1, 8, 240);
    SetInputBinding(1, 16, 238);
    SetInputBinding(1, 32, 237);
    SetInputBinding(1, 64, 236);
    SetInputBinding(1, 128, 235);
    SetInputBinding(1, 256, 243);
    SetInputBinding(1, 0x800, 244);
    SetInputBinding(1, 0x1000, 227);
    SetInputBinding(1, 0x2000, 230);
    SetInputBinding(1, 0x4000, 228);
    SetInputBinding(1, 0x8000, 229);
}

/* WHAT IT DOES: Tells which of the given buttons are held.
 * HOW: Compares the bits with those of the last reading.
 * Entry: the bits of the buttons.
 * Exit: returns the bits that are held. */
/* @implements 0x0041AAD7 ff7 AreButtonsHeld */
int AreButtonsHeld(int buttons)
{
    return heldButtons & buttons;
}

/* WHAT IT DOES: Tells which of the given buttons are newly pressed.
 * HOW: Compares the bits with the new ones of the last reading.
 * Entry: the bits of the buttons.
 * Exit: returns the bits that are new. */
/* @implements 0x0041AAE4 ff7 AreButtonsPressed */
int AreButtonsPressed(int buttons)
{
    return buttonsPressed & buttons;
}

/* WHAT IT DOES: Finds any key, mouse button or joystick button that was pressed, as for
 *      choosing a new key for a button. No place in the program calls it.
 * HOW: Looks at the stored key events first, then at the mouse clicks, at the directions and
 *      joystick buttons 1 and 3 by the fixed buttons of the game, and at the other joystick
 *      buttons directly. The number of waiting events is asked again in each round of the loop
 *      while events are taken away.
 * Entry: nothing.
 * Exit: returns the code of the key or button, or 0 for none. */
/* @implements 0x0041AAF1 ff7 FindPressedInput */
int FindPressedInput(void)
{
    JoystickState *joystick;
    InputEvent *keyEvent;
    int eventIndex;

    for (eventIndex = 0; eventIndex < CountKeyboardEvents(); eventIndex++) {
        keyEvent = ReadKeyboardEvent();
        if (keyEvent && keyEvent->inputValue & 0x80) {
            return keyEvent->inputCode;
        }
    }
    if (mouseActions & 0x10) {
        return 223;
    }
    if (mouseActions & 0x20) {
        return 224;
    }
    if (mouseActions & 0x40) {
        return 225;
    }
    if (AreButtonsPressed(0x20000)) {
        return 227;
    }
    if (AreButtonsPressed(0x40000)) {
        return 228;
    }
    if (AreButtonsPressed(0x80000)) {
        return 229;
    }
    if (AreButtonsPressed(0x100000)) {
        return 230;
    }
    if (AreButtonsPressed(0x800000)) {
        return 235;
    }
    if (AreButtonsPressed(0x1000000)) {
        return 237;
    }
    joystick = ReadJoystickState();
    if (joystick) {
        if (joystick->button2) {
            return 236;
        }
        if (joystick->button4) {
            return 238;
        }
        if (joystick->button5) {
            return 239;
        }
        if (joystick->button6) {
            return 240;
        }
        if (joystick->button7) {
            return 241;
        }
        if (joystick->button8) {
            return 242;
        }
        if (joystick->button9) {
            return 243;
        }
        if (joystick->button10) {
            return 244;
        }
    }
    return 0;
}

/* WHAT IT DOES: Turns the movement and the clicks of the mouse into bits. No place in the
 *      program calls it, so the bits stay 0.
 * HOW: Adds up the waiting mouse events. A movement of more than 15 gives a bit: 1 up, 2 down,
 *      4 right, 8 left. Pressed buttons give 16, 32 and 64 for left, right and middle. A second
 *      set of bits repeats for the four directions; the wait should be shorter for a faster
 *      movement, but the division by 200 is one of whole numbers, so only a movement of 200 or
 *      more has no wait. Without a time for repeats, the sums start at 0 at each call.
 * Entry: nothing.
 * Exit: returns the bits. */
/* @implements 0x0041ACBB ff7 ReadMouseActions */
int ReadMouseActions(void)
{
    MouseInputEvent *event;
    int leastMovement;
    u32 theRepeatWait;
    int eventIndex;
    int fullMovement;

    leastMovement = 15;
    fullMovement = 200;
    mouseActions ^= mouseActions;
    repeatingMouseMoves ^= repeatingMouseMoves;
    if (!inputBindings[0].repeatTime) {
        mouseTravelX = 0;
        mouseTravelY = 0;
    }
    for (eventIndex = 0; eventIndex < CountMouseEvents(); eventIndex++) {
        event = ReadMouseEvent();
        if (event) {
            switch (event->eventCode) {
            case 0:
                mouseTravelX += event->eventValue;
                break;
            case 4:
                mouseTravelY += event->eventValue;
                break;
            case 12:
                if (event->eventValue & 0x80) {
                    mouseActions |= 0x10;
                }
                break;
            case 13:
                if (event->eventValue & 0x80) {
                    mouseActions |= 0x20;
                }
                break;
            case 14:
                if (event->eventValue & 0x80) {
                    mouseActions |= 0x40;
                }
            }
        }
    }
    if (mouseTravelX < -leastMovement) {
        mouseActions |= 8;
        if (inputBindings[0].repeatTime) {
            if (mouseTravelX < -fullMovement) {
                mouseTravelX = -fullMovement;
            }
            theRepeatWait = inputBindings[0].repeatTime - inputBindings[0].repeatTime * (-mouseTravelX / fullMovement);
            if (repeatTimePassed >= theRepeatWait) {
                repeatingMouseMoves |= 8;
            }
        }
        mouseTravelX = 0;
    }
    if (mouseTravelX > leastMovement) {
        mouseActions |= 4;
        if (inputBindings[0].repeatTime) {
            if (mouseTravelX > fullMovement) {
                mouseTravelX = fullMovement;
            }
            theRepeatWait = inputBindings[0].repeatTime - inputBindings[0].repeatTime * (mouseTravelX / fullMovement);
            if (repeatTimePassed >= theRepeatWait) {
                repeatingMouseMoves |= 4;
            }
        }
        mouseTravelX = 0;
    }
    if (mouseTravelY < -leastMovement) {
        mouseActions |= 1;
        if (inputBindings[0].repeatTime) {
            if (mouseTravelY < -fullMovement) {
                mouseTravelY = -fullMovement;
            }
            theRepeatWait = inputBindings[0].repeatTime - inputBindings[0].repeatTime * (-mouseTravelY / fullMovement);
            if (repeatTimePassed >= theRepeatWait) {
                repeatingMouseMoves |= 1;
            }
        }
        mouseTravelY = 0;
    }
    if (mouseTravelY > leastMovement) {
        mouseActions |= 2;
        if (inputBindings[0].repeatTime) {
            if (mouseTravelY > fullMovement) {
                mouseTravelY = fullMovement;
            }
            theRepeatWait = inputBindings[0].repeatTime - inputBindings[0].repeatTime * (mouseTravelY / fullMovement);
            if (repeatTimePassed >= theRepeatWait) {
                repeatingMouseMoves |= 2;
            }
        }
        mouseTravelY = 0;
    }
    return mouseActions;
}

/* WHAT IT DOES: Tells the movement and the new clicks of the mouse as bits.
 * HOW: Returns the bits that ReadMouseActions made.
 * Entry: nothing.
 * Exit: returns the bits: 1 up, 2 down, 4 right, 8 left, 16, 32 and 64 the three buttons. */
/* @implements 0x0041AFFF ff7 GetMouseActions */
int GetMouseActions(void)
{
    return mouseActions;
}

/* WHAT IT DOES: Tells whether one of the given buttons is held at a time when held buttons
 *      count again, as for moving through a menu.
 * HOW: Without a time for repeats every held button counts at once. Else it gives the mark that
 *      is set when a button is new or its time is up.
 * Entry: the bits of the buttons.
 * Exit: returns the held bits or 1, or 0. */
/* @implements 0x0041B009 ff7 AreButtonsRepeating */
int AreButtonsRepeating(int buttons)
{
    if (!inputBindings[0].repeatTime) {
        return AreButtonsHeld(buttons);
    }
    if (AreButtonsHeld(buttons)) {
        return isRepeatDue;
    }
    return 0;
}

/* WHAT IT DOES: Tells the movement of the mouse as bits that come again while it goes on.
 * HOW: Returns the bits that ReadMouseActions made.
 * Entry: nothing.
 * Exit: returns the bits: 1 up, 2 down, 4 right, 8 left. */
/* @implements 0x0041B03E ff7 GetRepeatingMouseMoves */
int GetRepeatingMouseMoves(void)
{
    return repeatingMouseMoves;
}

/* WHAT IT DOES: Sets how fast a held button repeats.
 * HOW: Keeps both times.
 * Entry: the wait before the first repeat and the time between two repeats, in milliseconds.
 * Exit: nothing. */
/* @implements 0x0041B048 ff7 SetInputRepeat */
void SetInputRepeat(int firstWait, int repeatTime)
{
    firstRepeatWait = firstWait;
    inputBindings[0].repeatTime = repeatTime;
}

/* WHAT IT DOES: Tells how fast a held button repeats. No place in the program calls it.
 * HOW: Gives both times back.
 * Entry: where the two times go.
 * Exit: nothing. */
/* @implements 0x0041B05E ff7 GetInputRepeat */
void GetInputRepeat(int *firstWait, int *repeatTime)
{
    *firstWait = firstRepeatWait;
    *repeatTime = inputBindings[0].repeatTime;
}

/* WHAT IT DOES: Works out whether the held buttons count again in this frame.
 * HOW: A new button counts at once and starts the first wait. When a button is still held after
 *      the wait, it counts again and the shorter time between repeats takes the place of the
 *      wait. All buttons share one clock.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0041B078 ff7 UpdateInputRepeat */
void UpdateInputRepeat(void)
{
    isRepeatDue = 0;
    if (buttonsPressed) {
        isInputRepeating = 0;
        repeatWait = firstRepeatWait;
        isRepeatDue = 1;
        repeatTimePassed = 0;
    } else if (heldButtons && repeatTimePassed >= repeatWait) {
        repeatWait = inputBindings[0].repeatTime;
        isInputRepeating = 1;
        isRepeatDue = 1;
        repeatTimePassed = 0;
    }
}

/* WHAT IT DOES: Switches the repeating of held buttons off. No place in the program calls it.
 * HOW: Clears both times and the clock.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0041B0FB ff7 StopInputRepeat */
void StopInputRepeat(void)
{
    repeatTimePassed = 0;
    firstRepeatWait = 0;
    inputBindings[0].repeatTime = firstRepeatWait;
    isInputRepeating = 0;
}

/* WHAT IT DOES: Tells whether a button of the mouse is held.
 * HOW: Looks at the last reading of the mouse.
 * Entry: the code of the button: 223 left, 224 right, 225 middle.
 * Exit: returns 128 when it is held, else 0. */
/* @implements 0x0041B128 ff7 IsMouseButtonDown */
int IsMouseButtonDown(int buttonCode)
{
    if (mouseState) {
        switch (buttonCode) {
        case 223:
            return mouseState->leftButton & 0x80;
        case 224:
            return mouseState->rightButton & 0x80;
        case 225:
            return mouseState->middleButton & 0x80;
        }
        return 0;
    }
    return 0;
}

/* WHAT IT DOES: Tells whether a key is held.
 * HOW: Looks at the last reading of the keyboard. Codes above 255 are no keys.
 * Entry: the DirectInput code of the key.
 * Exit: returns 128 when it is held, else 0. */
/* @implements 0x0041B19B ff7 IsKeyDown */
int IsKeyDown(u32 keyCode)
{
    if (keyCode > 255) {
        return 0;
    }
    if (keyboardState) {
        return keyboardState[keyCode] & 0x80;
    }
    return 0;
}

/* WHAT IT DOES: Gives the place of the mouse pointer. No place in the program calls it.
 * HOW: Returns the address of the two numbers, x and y.
 * Entry: nothing.
 * Exit: returns the address. */
/* @implements 0x0041B1CD ff7 GetMousePoint */
int GetMousePoint(void)
{
    return (int)&mousePointX;
}

/* WHAT IT DOES: Puts the mouse pointer somewhere else on the screen. No place in the program
 *      calls it.
 * HOW: Numbers below 0 are refused. Each number counts only when it is not larger than the
 *      screen, and goes to the graphics record as well.
 * Entry: the place across and down.
 * Exit: nothing. */
/* @implements 0x0041B1D7 ff7 SetMousePoint */
void SetMousePoint(int pointX, int pointY)
{
    if (pointX < 0 || pointY < 0) {
    } else if (inputGraphics) {
        if (inputGraphics->screenWidth >= pointX) {
            mousePointX = pointX;
            inputGraphics->cursorX = mousePointX;
        }
        if (inputGraphics->screenHeight >= pointY) {
            mousePointY = pointY;
            inputGraphics->cursorY = mousePointY;
        }
    }
}

/* WHAT IT DOES: Starts the clock for repeating held buttons anew. No place in the program calls
 *      it.
 * HOW: Clears the time that has passed and the mark for a running repeat.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0041B248 ff7 RestartInputRepeat */
void RestartInputRepeat(void)
{
    repeatTimePassed = 0;
    isInputRepeating = 0;
}
