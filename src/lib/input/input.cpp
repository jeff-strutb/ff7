#include "game.h"

/* WHAT IT DOES: Starts DirectInput and sets up keyboard, mouse and joystick.
 * HOW: Makes the DirectInput object for the program. Each of the two set-up routines that
 *      succeeds is followed by its acquire routine. The joystick is not read by DirectInput;
 *      the system is asked whether there is one.
 * Entry: the main record, which holds the program instance.
 * Exit: returns 1, or 0 if DirectInput could not be made. */
/* @implements 0x0041EE10 ff7 StartDirectInput */
int StartDirectInput(GraphicsState *state)
{
    if (CheckDirectXResult(DirectInputCreateA(state->programInstance, 0x300, (int)&directInput, 0), "C:\\lib\\src\\input\\input.cpp", 15)) {
        if (SetUpKeyboard(state)) {
            AcquireKeyboard();
        }
        if (SetUpMouse(state)) {
            AcquireMouse();
        }
        joystickPresent = SetUpJoystick();
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Lets go of keyboard, mouse and DirectInput.
 * HOW: Gives both devices back first, then releases the three objects.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0041EE7E ff7 StopDirectInput */
void StopDirectInput(void)
{
    ReleaseKeyboard();
    ReleaseMouse();
    if (directInput) {
        ((Com2_0 *)directInput)->m2();
        directInput = 0;
    }
    if (mouseDevice) {
        ((Com2_0 *)mouseDevice)->m2();
        mouseDevice = 0;
    }
    if (keyboardDevice) {
        ((Com2_0 *)keyboardDevice)->m2();
        keyboardDevice = 0;
    }
}

/* WHAT IT DOES: Makes the DirectInput device of the mouse and sets it up.
 * HOW: Sets the data format, takes the mouse for this program alone while its window is in
 *      front, asks for a buffer of 64 events and reads the abilities.
 * Entry: the main record, which holds the window.
 * Exit: returns 1, or 0 at the first step that fails. */
/* @implements 0x0041EEF9 ff7 SetUpMouse */
int SetUpMouse(GraphicsState *state)
{
    if (!CheckDirectXResult(((Com3_3 *)directInput)->m3((int)systemMouseId, (int)&mouseDevice, 0), "C:\\lib\\src\\input\\input.cpp", 58)) {
        return 0;
    }
    if (!CheckDirectXResult(((Com11_1 *)mouseDevice)->m11((int)mouseDataFormat), "C:\\lib\\src\\input\\input.cpp", 60)) {
        return 0;
    }
    if (!CheckDirectXResult(((Com13_2 *)mouseDevice)->m13(state->window, 5), "C:\\lib\\src\\input\\input.cpp", 62)) {
        return 0;
    }
    mouseBufferProperty = 20;
    mousePropertyHeaderSize = 16;
    mousePropertyObject = 0;
    mousePropertyMeaning = 0;
    mouseBufferLength = 64;
    if (!CheckDirectXResult(((Com6_2 *)mouseDevice)->m6(1, (int)&mouseBufferProperty), "C:\\lib\\src\\input\\input.cpp", 71)) {
        return 0;
    }
    mouseCaps = 44;
    if (!CheckDirectXResult(((Com3_1 *)mouseDevice)->m3((int)&mouseCaps), "C:\\lib\\src\\input\\input.cpp", 75)) {
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Takes the mouse for the program if it does not have it.
 * HOW: Asks the device and notes the result.
 * Entry: nothing.
 * Exit: returns 1 when the program has the mouse, else 0. */
/* @implements 0x0041F03E ff7 AcquireMouse */
int AcquireMouse(void)
{
    if (mouseDevice && !mouseAcquired) {
        mouseAcquired = CheckDirectXResult(((Com7_0 *)mouseDevice)->m7(), "C:\\lib\\src\\input\\input.cpp", 84);
    }
    return mouseAcquired;
}

/* WHAT IT DOES: Gives the mouse back to the system.
 * HOW: Tells the device and clears the mark.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0041F080 ff7 ReleaseMouse */
void ReleaseMouse(void)
{
    if (mouseDevice) {
        ((Com8_0 *)mouseDevice)->m8();
    }
    mouseAcquired = 0;
}

/* WHAT IT DOES: Reads the mouse's movement and buttons.
 * HOW: Asks the device for its state, 16 bytes. If the device was lost, it is acquired again
 *      and asked once more.
 * Entry: nothing.
 * Exit: returns the state buffer, or 0 if there is no device or it could not be read. */
/* @implements 0x0041F0A9 ff7 ReadMouseState */
MouseState *ReadMouseState(void)
{
    int result;

    if (mouseDevice) {
        result = ((Com9_2 *)mouseDevice)->m9(16, (int)mouseStateBuffer);
        if (!result) {
            return (MouseState *)mouseStateBuffer;
        }
        if (result == -0x7ff8ffe2) {
            mouseAcquired = 0;
            if (AcquireMouse() && CheckDirectXResult(((Com9_2 *)mouseDevice)->m9(16, (int)mouseStateBuffer), "C:\\lib\\src\\input\\input.cpp", 114)) {
                return (MouseState *)mouseStateBuffer;
            }
        }
    }
    return 0;
}

/* WHAT IT DOES: Takes the next stored mouse event.
 * HOW: Asks the device for one event and takes it out of the buffer. If the device was lost, it
 *      is acquired again, but nothing is read this time.
 * Entry: nothing.
 * Exit: returns the event, or 0 when there is none. */
/* @implements 0x0041F133 ff7 ReadMouseEvent */
MouseInputEvent *ReadMouseEvent(void)
{
    int curResult;
    int eventTotal;

    eventTotal = 1;
    if (mouseDevice) {
        curResult = ((Com10_4 *)mouseDevice)->m10(16, (int)mouseEvent, (int)&eventTotal, 0);
        if (!curResult || curResult == 1) {
            mouseEventsLost = 0;
            return eventTotal ? (MouseInputEvent *)mouseEvent : 0;
        }
        if (curResult == -0x7ff8ffe2) {
            mouseAcquired = 0;
            AcquireMouse();
        }
    }
    return 0;
}

/* WHAT IT DOES: Throws away the waiting mouse events and returns their number.
 * HOW: Asks the device for all events without giving it room for them, which empties the
 *      buffer. Nothing in the program calls it.
 * Entry: nothing.
 * Exit: returns the number of events, 0 on an error. */
/* @implements 0x0041F1AC ff7 ClearMouseEvents */
int ClearMouseEvents(void)
{
    int curResult;
    int eventTotal;

    eventTotal = -1;
    if (mouseDevice) {
        curResult = ((Com10_4 *)mouseDevice)->m10(16, 0, (int)&eventTotal, 0);
        mouseEventsLost = 0;
        if (!curResult || curResult == 1) {
            return eventTotal;
        }
        if (curResult == -0x7ff8ffe2) {
            mouseAcquired = 0;
            AcquireMouse();
        }
    }
    return 0;
}

/* WHAT IT DOES: Tells whether mouse events were lost because the buffer was full.
 * HOW: Returns 1 at once when this is known already; otherwise it asks the device for no events
 *      and looks for its warning. Nothing in the program calls it.
 * Entry: nothing.
 * Exit: returns 1 when events were lost, else 0. */
/* @implements 0x0041F219 ff7 WereMouseEventsLost */
int WereMouseEventsLost(void)
{
    int curResult;
    int eventTotal;

    eventTotal = 0;
    if (mouseDevice) {
        if (mouseEventsLost) {
            return 1;
        }
        curResult = ((Com10_4 *)mouseDevice)->m10(16, 0, (int)&eventTotal, 0);
        mouseEventsLost = curResult == 1;
        if (mouseEventsLost) {
            return 1;
        }
        if (curResult == -0x7ff8ffe2) {
            mouseAcquired = 0;
            AcquireMouse();
        }
    }
    return 0;
}

/* WHAT IT DOES: Returns how many mouse events are waiting.
 * HOW: Asks the device for all events without taking them out of the buffer. The warning that
 *      events were lost is noted.
 * Entry: nothing.
 * Exit: returns the number, 0 on an error. */
/* @implements 0x0041F29A ff7 CountMouseEvents */
int CountMouseEvents(void)
{
    int curResult;
    int eventTotal;

    eventTotal = -1;
    if (mouseDevice) {
        curResult = ((Com10_4 *)mouseDevice)->m10(16, 0, (int)&eventTotal, 1);
        if (!curResult) {
            return eventTotal;
        }
        if (curResult == 1) {
            mouseEventsLost = 1;
            return eventTotal;
        }
        if (curResult == -0x7ff8ffe2) {
            mouseAcquired = 0;
            AcquireMouse();
        }
    }
    return 0;
}

/* WHAT IT DOES: Makes the DirectInput device of the keyboard and sets it up.
 * HOW: Sets the data format, shares the keyboard with other programs but reads it only while
 *      the window is in front, asks for a buffer of 32 events and reads the abilities.
 * Entry: the main record, which holds the window.
 * Exit: returns 1, or 0 at the first step that fails. */
/* @implements 0x0041F30C ff7 SetUpKeyboard */
int SetUpKeyboard(GraphicsState *state)
{
    if (!CheckDirectXResult(((Com3_3 *)directInput)->m3((int)systemKeyboardId, (int)&keyboardDevice, 0), "C:\\lib\\src\\input\\input.cpp", 230)) {
        return 0;
    }
    if (!CheckDirectXResult(((Com11_1 *)keyboardDevice)->m11((int)keyboardDataFormat), "C:\\lib\\src\\input\\input.cpp", 232)) {
        return 0;
    }
    if (!CheckDirectXResult(((Com13_2 *)keyboardDevice)->m13(state->window, 6), "C:\\lib\\src\\input\\input.cpp", 234)) {
        return 0;
    }
    keyboardBufferProperty = 20;
    keyboardPropertyHeaderSize = 16;
    keyboardPropertyObject = 0;
    keyboardPropertyMeaning = 0;
    keyboardBufferLength = 32;
    if (!CheckDirectXResult(((Com6_2 *)keyboardDevice)->m6(1, (int)&keyboardBufferProperty), "C:\\lib\\src\\input\\input.cpp", 243)) {
        return 0;
    }
    keyboardCaps = 44;
    if (!CheckDirectXResult(((Com3_1 *)keyboardDevice)->m3((int)&keyboardCaps), "C:\\lib\\src\\input\\input.cpp", 247)) {
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Takes the keyboard for the program if it does not have it.
 * HOW: Asks the device and notes the result.
 * Entry: nothing.
 * Exit: returns 1 when the program has the keyboard, else 0. */
/* @implements 0x0041F460 ff7 AcquireKeyboard */
int AcquireKeyboard(void)
{
    if (keyboardDevice && !keyboardAcquired) {
        keyboardAcquired = CheckDirectXResult(((Com7_0 *)keyboardDevice)->m7(), "C:\\lib\\src\\input\\input.cpp", 256);
    }
    return keyboardAcquired;
}

/* WHAT IT DOES: Gives the keyboard back to the system.
 * HOW: Tells the device and clears the mark.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0041F4A5 ff7 ReleaseKeyboard */
void ReleaseKeyboard(void)
{
    if (keyboardDevice) {
        ((Com8_0 *)keyboardDevice)->m8();
    }
    keyboardAcquired = 0;
}

/* WHAT IT DOES: Reads the state of all 256 keys.
 * HOW: Asks the keyboard for its state. If the device was lost, it is acquired again and asked
 *      once more.
 * Entry: nothing.
 * Exit: returns the state buffer, or 0 if there is no device or it could not be read. */
/* @implements 0x0041F4CE ff7 ReadKeyboardState */
u8 *ReadKeyboardState(void)
{
    int result;

    if (keyboardDevice) {
        result = ((Com9_2 *)keyboardDevice)->m9(256, (int)keyboardStates);
        if (!result) {
            return (u8 *)keyboardStates;
        }
        if (result == -0x7ff8ffe2) {
            keyboardAcquired = 0;
            if (AcquireKeyboard() && CheckDirectXResult(((Com9_2 *)keyboardDevice)->m9(256, (int)keyboardStates), "C:\\lib\\src\\input\\input.cpp", 297)) {
                return (u8 *)keyboardStates;
            }
        }
    }
    return 0;
}

/* WHAT IT DOES: Takes the next stored key event.
 * HOW: Asks the device for one event and takes it out of the buffer. If the device was lost, it
 *      is acquired again, but nothing is read this time.
 * Entry: nothing.
 * Exit: returns the event, or 0 when there is none. */
/* @implements 0x0041F565 ff7 ReadKeyboardEvent */
InputEvent *ReadKeyboardEvent(void)
{
    int curResult;
    int eventTotal;

    eventTotal = 1;
    if (keyboardDevice) {
        curResult = ((Com10_4 *)keyboardDevice)->m10(16, (int)keyboardEvent, (int)&eventTotal, 0);
        if (!curResult || curResult == 1) {
            if (!eventTotal) {
                return 0;
            }
            keyboardEventsLost = 0;
            return eventTotal ? (InputEvent *)keyboardEvent : 0;
        }
        if (curResult == -0x7ff8ffe2) {
            keyboardAcquired = 0;
            AcquireKeyboard();
        }
    }
    return 0;
}

/* WHAT IT DOES: Throws away the waiting key events and returns their number.
 * HOW: Asks the device for all events without giving it room for them, which empties the
 *      buffer.
 * Entry: nothing.
 * Exit: returns the number of events, 0 on an error. */
/* @implements 0x0041F5E8 ff7 ClearKeyboardEvents */
int ClearKeyboardEvents(void)
{
    int curResult;
    int eventTotal;

    eventTotal = -1;
    if (keyboardDevice) {
        curResult = ((Com10_4 *)keyboardDevice)->m10(16, 0, (int)&eventTotal, 0);
        keyboardEventsLost = 0;
        if (!curResult || curResult == 1) {
            return eventTotal;
        }
        if (curResult == -0x7ff8ffe2) {
            keyboardAcquired = 0;
            AcquireKeyboard();
        }
    }
    return 0;
}

/* WHAT IT DOES: Tells whether key events were lost because the buffer was full.
 * HOW: Returns 1 at once when this is known already; otherwise it asks the device for no events
 *      and looks for its warning. Nothing in the program calls it.
 * Entry: nothing.
 * Exit: returns 1 when events were lost, else 0. */
/* @implements 0x0041F655 ff7 WereKeyboardEventsLost */
int WereKeyboardEventsLost(void)
{
    int curResult;
    int eventTotal;

    eventTotal = 0;
    if (keyboardDevice) {
        if (keyboardEventsLost) {
            return 1;
        }
        curResult = ((Com10_4 *)keyboardDevice)->m10(16, 0, (int)&eventTotal, 0);
        keyboardEventsLost = curResult == 1;
        if (keyboardEventsLost) {
            return 1;
        }
        if (curResult == -0x7ff8ffe2) {
            keyboardAcquired = 0;
            AcquireKeyboard();
        }
    }
    return 0;
}

/* WHAT IT DOES: Returns how many key events are waiting.
 * HOW: Asks the device for all events without taking them out of the buffer. The warning that
 *      events were lost is noted.
 * Entry: nothing.
 * Exit: returns the number, 0 on an error. */
/* @implements 0x0041F6D6 ff7 CountKeyboardEvents */
int CountKeyboardEvents(void)
{
    int curResult;
    int eventTotal;

    eventTotal = -1;
    if (keyboardDevice) {
        curResult = ((Com10_4 *)keyboardDevice)->m10(16, 0, (int)&eventTotal, 1);
        if (!curResult) {
            return eventTotal;
        }
        if (curResult == 1) {
            keyboardEventsLost = 1;
            return eventTotal;
        }
        if (curResult == -0x7ff8ffe2) {
            keyboardAcquired = 0;
            AcquireKeyboard();
        }
    }
    return 0;
}

/* WHAT IT DOES: Reads the joystick's directions and buttons.
 * HOW: Asks the system for the place of the stick and the buttons of the first joystick. Each
 *      of 16 buttons gets a value of its own. The stick counts as pushed when it is in the
 *      outer 35 per cent of its way. For the direction to the right the limit for down is used
 *      by mistake.
 * Entry: nothing.
 * Exit: returns the state, or 0 when there is no joystick or it could not be read. */
/* @implements 0x0041F748 ff7 ReadJoystickState */
JoystickState *ReadJoystickState(void)
{
    JoystickReport *report;
    int result;

    if (joystickPresent && (report = (JoystickReport *)joystickReportBuffer, report->recordSize = 52, report->wantedParts = 131, (result = joyGetPosEx(0, (int)report)) == 0)) {
        joystickButton1 = report->buttonBits & 1;
        joystickButton2 = report->buttonBits & 2;
        joystickButton3 = report->buttonBits & 4;
        joystickButton4 = report->buttonBits & 8;
        joystickButton5 = report->buttonBits & 0x10;
        joystickButton6 = report->buttonBits & 0x20;
        joystickButton7 = report->buttonBits & 0x40;
        joystickButton8 = report->buttonBits & 0x80;
        joystickButton9 = report->buttonBits & 0x100;
        joystickButton10 = report->buttonBits & 0x200;
        joystickButton11 = report->buttonBits & 0x400;
        joystickButton12 = report->buttonBits & 0x800;
        joystickButton13 = report->buttonBits & 0x1000;
        joystickButton14 = report->buttonBits & 0x2000;
        joystickButton15 = report->buttonBits & 0x4000;
        joystickButton16 = report->buttonBits & 0x8000;
        joystickX = report->stickX;
        joystickY = report->stickY;
        joystickIsUp = joystickY < joystickUpLimit;
        joystickIsDown = joystickY > joystickDownLimit;
        joystickIsLeft = joystickX < joystickLeftLimit;
        joystickIsRight = joystickX > joystickDownLimit;
        return (JoystickState *)&joystickX;
    }
    return 0;
}

/* WHAT IT DOES: Looks for a joystick and works out from where on its stick counts as pushed.
 * HOW: Asks the system for the abilities of the first joystick. The limits are 35 and 65 per
 *      cent of the greatest value of each direction.
 * Entry: nothing.
 * Exit: returns 1 when there is a joystick, else 0. */
/* @implements 0x0041F90E ff7 SetUpJoystick */
int SetUpJoystick(void)
{
    int result;

    result = joyGetDevCapsA(0, (int)joystickCaps, 404);
    if (!result) {
        joystickLeftLimit = (int)((float)(u32)joystickMaxX * 0.35);
        joystickRightLimit = (int)((float)(u32)joystickMaxX * 0.65);
        joystickUpLimit = (int)((float)(u32)joystickMaxY * 0.35);
        joystickDownLimit = (int)((float)(u32)joystickMaxY * 0.65);
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Gives a value that nothing in the battle sets.
 * HOW: Reads one word. Nothing calls it; the purpose of the word is not known.
 * Entry: nothing.
 * Exit: the value. */
/* @implements 0x0041F9CA ff7 GetUnreadBattleValue */
int GetUnreadBattleValue(void)
{
    return unreadBattleValue;
}
