#include "game.h"

/* WHAT IT DOES: Gives the text for an error of DirectSound.
 * HOW: One arm for each known error number.
 * Entry: the error number.
 * Exit: returns the address of the text; an unknown number has a text of its own. */
/* @implements 0x00740D50 ff7 GetDirectSoundErrorText */
int GetDirectSoundErrorText(int errorNumber)
{
    switch (errorNumber) {
    case -0x7787fff6:
        return (int)"The request failed because resources, such as a priority level, were already in use by another caller.";
        break;
    case -0x7787ff7e:
        return (int)"The object is already initialized.";
        break;
    case -0x7787ff9c:
        return (int)"The specified wave format is not supported.";
        break;
    case -0x7787ff6a:
        return (int)"The buffer memory has been lost and must be restored.";
        break;
    case -0x7787ffe2:
        return (int)"The control (volume, pan, and so forth) requested by the caller is not available.";
        break;
    case -0x7fffbffb:
        return (int)"An undetermined error occurred inside the DirectSound subsystem.";
        break;
    case -0x7787ffce:
        return (int)"This function is not valid for the current state of this object.";
        break;
    case -0x7ff8ffa9:
        return (int)"An invalid parameter was passed to the returning function.";
        break;
    case -0x7ffbfef0:
        return (int)"The object does not support aggregation.";
        break;
    case -0x7787ff88:
        return (int)"No sound driver is available for use.";
        break;
    case -0x7fffbffe:
        return (int)"The requested COM interface is not available.";
        break;
    case -0x7787ff60:
        return (int)"Another application has a higher priority level, preventing this call from succeeding";
        break;
    case -0x7ff8fff2:
        return (int)"The DirectSound subsystem could not allocate sufficient memory to complete the caller's request.";
        break;
    case -0x7787ffba:
        return (int)"The caller does not have the priority level required for the function to succeed.";
        break;
    case -0x7787ff56:
        return (int)"The IDirectSound::Initialize method has not been called or has not been called successfully before other methods were called.";
        break;
    case -0x7fffbfff:
        return (int)"The function called is not supported at this time.";
        break;
    default:
        return (int)"Unrecognized error value.";
    }
}

/* WHAT IT DOES: Tells whether a call to DirectSound worked, and reports it if not.
 * HOW: Any answer but 0 is an error, also a harmless one. Its text goes to the debug output
 *      with the source file and line of the call.
 * Entry: the answer of the call, the name of the source file, the line.
 * Exit: returns 1 if it worked, else 0. */
/* @implements 0x00740F2D ff7 CheckDirectSoundResult */
int CheckDirectSoundResult(int answer, char *fileName, int lineNumber)
{
    int reportText[128];
    int worked;

    worked = 1;
    if (answer) {
        OutputDebugStringA((int)"DIRECT SOUND ERROR\n");
        sprintf((int)reportText, (int)"   ERROR: %s in FILE %s LINE %d \n", GetDirectSoundErrorText(answer), (int)fileName, lineNumber);
        OutputDebugStringA((int)reportText);
        worked = 0;
    }
    return worked;
}
