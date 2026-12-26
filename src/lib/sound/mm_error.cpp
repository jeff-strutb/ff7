#include "game.h"

/* WHAT IT DOES: Gives the text for an error of the system's sound, MIDI and conversion calls.
 * HOW: One arm for each known error number.
 * Entry: the error number.
 * Exit: returns the address of the text; an unknown number has a text of its own. */
/* @implements 0x007400A0 ff7 GetMultimediaErrorText */
int GetMultimediaErrorText(int errorNumber)
{
    switch (errorNumber) {
    case 0:
        return (int)"No error.";
        break;
    case 10:
        return (int)"At least one flag is invalid.";
        break;
    case 5:
        return (int)"The specified handle is invalid.";
        break;
    case 11:
        return (int)"At least one parameter is invalid.";
        break;
    case 7:
        return (int)"The system is unable to allocate resources.";
        break;
    case 2:
        return (int)"The specified device identifier is out of range.";
        break;
    case 8:
        return (int)"The function is not supported.";
        break;
    case 513:
        return (int)"The conversion stream cannot be closed because an asynchronous conversion is still in progress.";
        break;
    case 512:
        return (int)"The requested operation cannot be performed.";
        break;
    case 514:
        return (int)"The stream header specified in pash is currently not prepared by the acmStreamPrepareHeader function.";
        break;
    case 65:
        return (int)"The buffer pointed to by lpMidiOutHdr is still in the queue.";
        break;
    case 68:
        return (int)"No MIDI port was found. This error occurs only when the mapper is opened.";
        break;
    case 4:
        return (int)"The specified resource is already allocated.";
        break;
    case 1:
        return (int)"unspecified error";
        break;
    case 3:
        return (int)"driver failed enable";
        break;
    case 6:
        return (int)"no device driver present";
        break;
    case 9:
        return (int)"error value out of range";
        break;
    case 12:
        return (int)"handle being used simultaneously on another thread (eg callback)";
        break;
    case 13:
        return (int)"specified alias not found";
        break;
    case 14:
        return (int)"bad registry database";
        break;
    case 15:
        return (int)"registry key not found";
        break;
    case 16:
        return (int)"registry read error";
        break;
    case 17:
        return (int)"registry write error";
        break;
    case 18:
        return (int)"registry delete error";
        break;
    case 19:
        return (int)"registry value not found";
        break;
    case 20:
        return (int)"driver does not call DriverCallback";
        break;
    default:
        return (int)"Unrecognized error value.";
    }
}

/* WHAT IT DOES: Tells whether a call to the system's sound, MIDI or conversion routines worked,
 *      and reports it if not.
 * HOW: Any answer but 0 is an error. Its text goes to the log with the source file and line of
 *      the call.
 * Entry: the answer of the call, the name of the source file, the line.
 * Exit: returns 1 if it worked, else 0. */
/* @implements 0x00740231 ff7 CheckMultimediaResult */
int CheckMultimediaResult(int answer, char *fileName, int lineNumber)
{
    int reportText[128];
    int worked;

    worked = 1;
    if (answer) {
        sprintf((int)reportText, (int)"MULTIMEDIA ERROR: %s in FILE %s LINE %d \n", GetMultimediaErrorText(answer), (int)fileName, lineNumber);
        LogText((char *)reportText);
        worked = 0;
    }
    return worked;
}
