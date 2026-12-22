#include "game.h"

/* @draft 0x007400A0 ff7 func_007400A0 */
int func_007400A0(int arg0)
{
    switch (arg0) {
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

/* @draft 0x00740231 ff7 func_00740231 */
int func_00740231(int arg0, char *arg1, int arg2)
{
    int local_204h[128];
    int local_4i;

    local_4i = 1;
    if (arg0) {
        sprintf((int)local_204h, (int)"MULTIMEDIA ERROR: %s in FILE %s LINE %d \n", func_007400A0(arg0), (int)arg1, arg2);
        func_006648F0((char *)(int)local_204h);
        local_4i = 0;
    }
    return local_4i;
}
