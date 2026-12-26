#include "game.h"

/* WHAT IT DOES: Gives the text that explains an error of DirectDraw or Direct3D.
 * HOW: Compares the code with a long list; most errors of Direct3D have only their name.
 * Entry: the code that a DirectX call answered.
 * Exit: the address of the text; an unknown code has a text of its own. */
/* @implements 0x00663C20 ff7 GetDirectXErrorText */
int GetDirectXErrorText(int errorCode)
{
    switch (errorCode) {
    case 0:
        return (int)"No error.";
        break;
    case -0x7789fffb:
        return (int)"This object is already initialized.";
        break;
    case -0x7789fdc2:
        return (int)"Return if a clipper object is attached to the source surface passed into a BltFast call.";
        break;
    case -0x7789fff6:
        return (int)"This surface can not be attached to the requested surface.";
        break;
    case -0x7789ffec:
        return (int)"This surface can not be detached from the requested surface.";
        break;
    case -0x7789fdb7:
        return (int)"Windows can not create any more DCs.";
        break;
    case -0x7789fdb9:
        return (int)"Can't duplicate primary & 3D surfaces, or surfaces that are implicitly created.";
        break;
    case -0x7789fdc9:
        return (int)"An attempt was made to set a cliplist for a clipper object that is already monitoring an hwnd.";
        break;
    case -0x7789fe70:
        return (int)"No src color key specified for this operation.";
        break;
    case -0x7789ffd8:
        return (int)"Support is currently not available.";
        break;
    case -0x7789fdce:
        return (int)"A DirectDraw object representing this driver has already been created for this process.";
        break;
    case -0x7789ffc9:
        return (int)"An exception was encountered while performing the requested operation.";
        break;
    case -0x7789fdbb:
        return (int)"An attempt was made to set the cooperative level when it was already set to exclusive.";
        break;
    case -0x7fffbffb:
        return (int)"Generic failure.";
        break;
    case -0x7789ffa6:
        return (int)"Height of rectangle provided is not a multiple of reqd alignment.";
        break;
    case -0x7789fdc5:
        return (int)"The CooperativeLevel HWND has already been set. It can not be reset while the process has surfaces or palettes created.";
        break;
    case -0x7789fdc6:
        return (int)"HWND used by DirectDraw CooperativeLevel has been subclassed, this prevents DirectDraw from restoring state.";
        break;
    case -0x7789fdb4:
        return (int)"This surface can not be restored because it is an implicitly created surface.";
        break;
    case -0x7789ffa1:
        return (int)"Unable to match primary surface creation request with existing primary surface.";
        break;
    case -0x7789ff9c:
        return (int)"One or more of the caps bits passed to the callback are incorrect.";
        break;
    case -0x7789ff92:
        return (int)"DirectDraw does not support the provided cliplist.";
        break;
    case -0x7789fdcf:
        return (int)"The GUID passed to DirectDrawCreate is not a valid DirectDraw driver identifier.";
        break;
    case -0x7789ff88:
        return (int)"DirectDraw does not support the requested mode.";
        break;
    case -0x7789ff7e:
        return (int)"DirectDraw received a pointer that was an invalid DIRECTDRAW object.";
        break;
    case -0x7ff8ffa9:
        return (int)"One or more of the parameters passed to the function are incorrect.";
        break;
    case -0x7789ff6f:
        return (int)"The pixel format was invalid as specified.";
        break;
    case -0x7789fdbd:
        return (int)"Returned when the position of the overlay on the destination is no longer legal for that destination.";
        break;
    case -0x7789ff6a:
        return (int)"Rectangle provided was invalid.";
        break;
    case -0x7789ff60:
        return (int)"Operation could not be carried out because one or more surfaces are locked.";
        break;
    case -0x7789ff56:
        return (int)"There is no 3D present.";
        break;
    case -0x7789ff4c:
        return (int)"Operation could not be carried out because there is no alpha accleration hardware present or available.";
        break;
    case -0x7789fdc1:
        return (int)"No blitter hardware present.";
        break;
    case -0x7789ff33:
        return (int)"No cliplist available.";
        break;
    case -0x7789fdc8:
        return (int)"No clipper object attached to surface object.";
        break;
    case -0x7789ff2e:
        return (int)"Operation could not be carried out because there is no color conversion hardware present or available.";
        break;
    case -0x7789ff29:
        return (int)"Surface doesn't currently have a color key";
        break;
    case -0x7789ff24:
        return (int)"Operation could not be carried out because there is no hardware support of the destination color key.";
        break;
    case -0x7789ff2c:
        return (int)"Create function called without DirectDraw object method SetCooperativeLevel being called.";
        break;
    case -0x7789fdb6:
        return (int)"No DC was ever created for this surface.";
        break;
    case -0x7789fdc0:
        return (int)"No DirectDraw ROP hardware.";
        break;
    case -0x7789fdcd:
        return (int)"A hardware-only DirectDraw object creation was attempted but the driver did not support any hardware.";
        break;
    case -0x7789fdcb:
        return (int)"Software emulation not available.";
        break;
    case -0x7789ff1f:
        return (int)"Operation requires the application to have exclusive mode but the application does not have exclusive mode.";
        break;
    case -0x7789ff1a:
        return (int)"Flipping visible surfaces is not supported.";
        break;
    case -0x7789ff10:
        return (int)"There is no GDI present.";
        break;
    case -0x7789fdc7:
        return (int)"Clipper notification requires an HWND or no HWND has previously been set as the CooperativeLevel HWND.";
        break;
    case -0x7789ff06:
        return (int)"Operation could not be carried out because there is no hardware present or available.";
        break;
    case -0x7789fdbe:
        return (int)"Returned when GetOverlayPosition is called on an overlay that UpdateOverlay has never been called on to establish a destination.";
        break;
    case -0x7789fefc:
        return (int)"Operation could not be carried out because there is no overlay hardware present or available.";
        break;
    case -0x7789fdc4:
        return (int)"No palette object attached to this surface.";
        break;
    case -0x7789fdc3:
        return (int)"No hardware support for 16 or 256 color palettes.";
        break;
    case -0x7789fee8:
        return (int)"Operation could not be carried out because there is no appropriate raster op hardware present or available.";
        break;
    case -0x7789fede:
        return (int)"Operation could not be carried out because there is no rotation hardware present or available.";
        break;
    case -0x7789feca:
        return (int)"Operation could not be carried out because there is no hardware support for stretching.";
        break;
    case -0x7789fec4:
        return (int)"DirectDrawSurface is not in 4 bit color palette and the requested operation requires 4 bit color palette.";
        break;
    case -0x7789fec3:
        return (int)"DirectDrawSurface is not in 4 bit color index palette and the requested operation requires 4 bit color index palette.";
        break;
    case -0x7789fec0:
        return (int)"DirectDrawSurface is not in 8 bit color mode and the requested operation requires 8 bit color.";
        break;
    case -0x7789fdbc:
        return (int)"Returned when an overlay member is called for a non-overlay surface.";
        break;
    case -0x7789feb6:
        return (int)"Operation could not be carried out because there is no texture mapping hardware present or available.";
        break;
    case -0x7789fdba:
        return (int)"An attempt has been made to flip a surface that is not flippable.";
        break;
    case -0x7789ff01:
        return (int)"Requested item was not found.";
        break;
    case -0x7789fdb8:
        return (int)"Surface was not locked.  An attempt to unlock a surface that was not locked at all, or by this process, has been attempted.";
        break;
    case -0x7789fdb3:
        return (int)"The surface being used is not a palette-based surface.";
        break;
    case -0x7789feb1:
        return (int)"Operation could not be carried out because there is no hardware support for vertical blank synchronized operations.";
        break;
    case -0x7789feac:
        return (int)"Operation could not be carried out because there is no hardware support for zbuffer blitting.";
        break;
    case -0x7789fea2:
        return (int)"Overlay surfaces could not be z layered based on their BltOrder because the hardware does not support z layering of overlays.";
        break;
    case -0x7789fe98:
        return (int)"The hardware needed for the requested operation has already been allocated.";
        break;
    case -0x7ff8fff2:
        return (int)"DirectDraw does not have enough memory to perform the operation.";
        break;
    case -0x7789fe84:
        return (int)"DirectDraw does not have enough memory to perform the operation.";
        break;
    case -0x7789fe82:
        return (int)"The hardware does not support clipped overlays.";
        break;
    case -0x7789fe80:
        return (int)"Can only have ony color key active at one time for overlays.";
        break;
    case -0x7789fdbf:
        return (int)"Returned when GetOverlayPosition is called on a hidden overlay.";
        break;
    case -0x7789fe7d:
        return (int)"Access to this palette is being refused because the palette is already locked by another thread.";
        break;
    case -0x7789fdcc:
        return (int)"This process already has created a primary surface.";
        break;
    case -0x7789fdca:
        return (int)"Region passed to Clipper::GetClipList is too small.";
        break;
    case -0x7789fe66:
        return (int)"This surface is already attached to the surface it is being attached to.";
        break;
    case -0x7789fe5c:
        return (int)"This surface is already a dependency of the surface it is being made a dependency of.";
        break;
    case -0x7789fe52:
        return (int)"Access to this surface is being refused because the surface is already locked by another thread.";
        break;
    case -0x7789fe48:
        return (int)"Access to surface refused because the surface is obscured.";
        break;
    case -0x7789fe3e:
        return (int)"Access to this surface is being refused because the surface memory is gone.";
        break;
    case -0x7789fe34:
        return (int)"The requested surface is not attached.";
        break;
    case -0x7789fe2a:
        return (int)"Height requested by DirectDraw is too large.";
        break;
    case -0x7789fe20:
        return (int)"Size requested by DirectDraw is too large, but the individual height and width are OK.";
        break;
    case -0x7789fe16:
        return (int)"Width requested by DirectDraw is too large.";
        break;
    case -0x7fffbfff:
        return (int)"Action not supported.";
        break;
    case -0x7789fe02:
        return (int)"FOURCC format requested is unsupported by DirectDraw.";
        break;
    case -0x7789fdf8:
        return (int)"Bitmask in the pixel format requested is unsupported by DirectDraw.";
        break;
    case -0x7789fde7:
        return (int)"Vertical blank is in progress.";
        break;
    case -0x7789fde4:
        return (int)"Informs DirectDraw that the previous Blt which is transfering information to or from this Surface is incomplete.";
        break;
    case -0x7789fdb5:
        return (int)"This surface can not be restored because it was created in a different mode.";
        break;
    case -0x7789fdd0:
        return (int)"Rectangle provided was not horizontally aligned on required boundary.";
        break;
    case -0x7789fd44:
        return (int)"D3DERR_BADMAJORVERSION";
        break;
    case -0x7789fd43:
        return (int)"D3DERR_BADMINORVERSION";
        break;
    case -0x7789fd36:
        return (int)"D3DERR_EXECUTE_LOCKED";
        break;
    case -0x7789fd35:
        return (int)"D3DERR_EXECUTE_NOT_LOCKED";
        break;
    case -0x7789fd3a:
        return (int)"D3DERR_EXECUTE_CREATE_FAILED";
        break;
    case -0x7789fd39:
        return (int)"D3DERR_EXECUTE_DESTROY_FAILED";
        break;
    case -0x7789fd38:
        return (int)"D3DERR_EXECUTE_LOCK_FAILED";
        break;
    case -0x7789fd37:
        return (int)"D3DERR_EXECUTE_UNLOCK_FAILED";
        break;
    case -0x7789fd34:
        return (int)"D3DERR_EXECUTE_FAILED";
        break;
    case -0x7789fd33:
        return (int)"D3DERR_EXECUTE_CLIPPED_FAILED";
        break;
    case -0x7789fd30:
        return (int)"D3DERR_TEXTURE_NO_SUPPORT";
        break;
    case -0x7789fd28:
        return (int)"D3DERR_TEXTURE_NOT_LOCKED";
        break;
    case -0x7789fd29:
        return (int)"D3DERR_TEXTURELOCKED";
        break;
    case -0x7789fd2f:
        return (int)"D3DERR_TEXTURE_CREATE_FAILED";
        break;
    case -0x7789fd2e:
        return (int)"D3DERR_TEXTURE_DESTROY_FAILED";
        break;
    case -0x7789fd2d:
        return (int)"D3DERR_TEXTURE_LOCK_FAILED";
        break;
    case -0x7789fd2c:
        return (int)"D3DERR_TEXTURE_UNLOCK_FAILED";
        break;
    case -0x7789fd2b:
        return (int)"D3DERR_TEXTURE_LOAD_FAILED";
        break;
    case -0x7789fd26:
        return (int)"D3DERR_MATRIX_CREATE_FAILED";
        break;
    case -0x7789fd25:
        return (int)"D3DERR_MATRIX_DESTROY_FAILED";
        break;
    case -0x7789fd24:
        return (int)"D3DERR_MATRIX_SETDATA_FAILED";
        break;
    case -0x7789fd22:
        return (int)"D3DERR_SETVIEWPORTDATA_FAILED";
        break;
    case -0x7789fd1c:
        return (int)"D3DERR_MATERIAL_CREATE_FAILED";
        break;
    case -0x7789fd1b:
        return (int)"D3DERR_MATERIAL_DESTROY_FAILED";
        break;
    case -0x7789fd1a:
        return (int)"D3DERR_MATERIAL_SETDATA_FAILED";
        break;
    case -0x7789fd12:
        return (int)"D3DERR_LIGHT_SET_FAILED";
        break;
    default:
        return (int)"Unrecognized error value.";
    }
}

/* WHAT IT DOES: Tells whether a DirectX call went well and logs the error when it did not.
 * HOW: Any code but 0 is an error. The code, its text and the place in the source go to the
 *      log, and to a message box when the game runs in a window.
 * Entry: what the call answered, and the file and line it stands in.
 * Exit: 1 when it went well, 0 otherwise. */
/* @implements 0x006646C9 ff7 CheckDirectXResult */
int CheckDirectXResult(int result, char *sourceFile, int sourceLine)
{
    int succeeded;
    GraphicsState *graphics;
    int message[128];

    succeeded = 1;
    if (result) {
        graphics = GetGraphicsState();
        sprintf((int)message, (int)"ERROR: %X %s in FILE %s LINE %d \n", result, GetDirectXErrorText(result), (int)sourceFile, sourceLine);
        ShowGraphicsMessage(graphics, (char *)message, "DD ERROR", 0);
        succeeded = 0;
    }
    return succeeded;
}

/* WHAT IT DOES: Closes a log file and frees its record.
 * HOW: A file that is opened anew for each text is closed already; only one that stays open is
 *      closed here.
 * Entry: the record; it may be 0.
 * Exit: nothing. */
/* @implements 0x0066474B ff7 CloseLogFile */
void CloseLogFile(LogFile *logFile)
{
    if (logFile) {
        if (*(int *)((char *)logFile + 8)) {
        } else if (*(int *)((char *)logFile + 16)) {
            fclose(*(int *)((char *)logFile + 16));
        }
        FreeMemory((int)logFile, "C:\\lib\\src\\graphics\\dx_dbg.cpp", 320);
    }
}

/* WHAT IT DOES: Makes the record of a log file and empties the file on the disk.
 * HOW: Opens the file for writing, which empties it. When it is to be opened anew for each text
 *      it is closed at once, otherwise it stays open.
 * Entry: 1 to open the file anew for each text, 0 to keep it open; and its name, of which only
 *        the address is kept.
 * Exit: the record, or 0 when the file could not be opened. */
/* @implements 0x0066478F ff7 MakeLogFile */
LogFile *MakeLogFile(int reopens, void *fileName)
{
    void *openFile;
    LogFile *record;

    record = (LogFile *)AllocateClearedMemory(1, 20, "C:\\lib\\src\\graphics\\dx_dbg.cpp", 329);
    if (record) {
        record->writesFile = 1;
        record->debugOutput = 1;
        *(int *)((char *)record + 8) = reopens;
        *(int *)((char *)record + 12) = (int)fileName;
        openFile = (void *)fopen(*(int *)((char *)record + 12), (int)"w+");
        if (openFile) {
            if (*(int *)((char *)record + 8)) {
                fclose((int)openFile);
            } else {
                *(int *)((char *)record + 16) = (int)openFile;
            }
        } else {
            FreeMemory((int)record, "C:\\lib\\src\\graphics\\dx_dbg.cpp", 351);
            record = 0;
        }
    }
    return record;
}

/* WHAT IT DOES: Opens a log file.
 * HOW: The file is opened anew for each text, so that nothing is lost when the program breaks
 *      off.
 * Entry: the name of the file.
 * Exit: the record of the log file, or 0. */
/* @implements 0x00664840 ff7 OpenLogFile */
LogFile *OpenLogFile(void *fileName)
{
    return MakeLogFile(1, fileName);
}

/* WHAT IT DOES: Writes a text to a log file and to the debugger.
 * HOW: The text is used as a format, so a percent sign in it does harm. The debugger gets it
 *      when both the log file and the graphics record ask for that, or when there is no log
 *      file.
 * Entry: the text and the log file, which may be 0.
 * Exit: the text is written. */
/* @implements 0x00664853 ff7 WriteLogFile */
void WriteLogFile(int text, LogFile *logFile)
{
    void *stream;

    if (logFile) {
        if (*(int *)&logFile->writesFile) {
            if (logFile->reopens) {
                stream = (void *)fopen(logFile->fileName, (int)"a+");
            } else {
                stream = logFile->openStream;
            }
            if (stream) {
                fprintf((int)stream, text);
                if (logFile->reopens) {
                    fclose((int)stream);
                }
            }
        }
        if (*(int *)&logFile->debugOutput && GetGraphicsState()->debugOutput) {
            OutputDebugStringA(text);
        }
    } else {
        OutputDebugStringA(text);
    }
}

/* WHAT IT DOES: Writes a text to the log of the program.
 * HOW: Goes to the log file when the log is on, and only to the debugger when that alone is
 *      asked for.
 * Entry: the text.
 * Exit: nothing is written without a graphics record. */
/* @implements 0x006648F0 ff7 LogText */
void LogText(char *text)
{
    GraphicsState *state;

    state = GetGraphicsState();
    if (state) {
        if (state->logEnabled) {
            WriteLogFile((int)text, state->logFile);
        } else if (state->debugOutput) {
            WriteLogFile((int)text, 0);
        }
    }
}
