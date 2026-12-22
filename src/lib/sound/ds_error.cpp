#include "game.h"

/* @draft 0x00740D50 ff7 func_00740D50 */
int func_00740D50(int arg0)
{
    switch (arg0) {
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

/* @draft 0x00740F2D ff7 func_00740F2D */
int func_00740F2D(int arg0, char *arg1, int arg2)
{
    int local_204h[128];
    int local_4i;

    local_4i = 1;
    if (arg0) {
        OutputDebugStringA((int)"DIRECT SOUND ERROR\n");
        sprintf((int)local_204h, (int)"   ERROR: %s in FILE %s LINE %d \n", func_00740D50(arg0), (int)arg1, arg2);
        OutputDebugStringA((int)local_204h);
        local_4i = 0;
    }
    return local_4i;
}
