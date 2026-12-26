#include "game.h"

/* WHAT IT DOES: Frees a depth buffer.
 * HOW: Frees the depths when they belong to the record, then the record.
 * Entry: the depth buffer; 0 does nothing.
 * Exit: the memory is given back. */
/* @implements 0x006A4880 ff7 FreeDepthBuffer */
void FreeDepthBuffer(DepthBuffer *depthBuffer)
{
    if (depthBuffer) {
        if (*(int *)((char *)depthBuffer + 24)) {
            FreeMemory(*(int *)((char *)depthBuffer + 28), "C:\\lib\\src\\graphics\\sw\\z.cpp", 18);
        }
        FreeMemory((int)depthBuffer, "C:\\lib\\src\\graphics\\sw\\z.cpp", 21);
    }
}

/* WHAT IT DOES: Makes a depth buffer with memory of its own.
 * HOW: Takes memory for the record and the depths, which start at 0. The buffer is to be
 *      cleared in every frame until somebody sets another interval.
 * Entry: width, height, bytes of one depth, and the value it is cleared with.
 * Exit: returns the depth buffer, or 0 when there was no memory. */
/* @implements 0x006A48BD ff7 CreateDepthBuffer */
DepthBuffer *CreateDepthBuffer(int width, int height, int bytesPerValue, int clearValue)
{
    DepthBuffer *depthBuffer;

    depthBuffer = (DepthBuffer *)AllocateClearedMemory(1, 48, "C:\\lib\\src\\graphics\\sw\\z.cpp", 29);
    if (depthBuffer) {
        depthBuffer->clearInterval = 1;
        *(int *)((char *)depthBuffer + 8) = clearValue;
        *(int *)((char *)depthBuffer + 12) = bytesPerValue;
        *(int *)((char *)depthBuffer + 16) = width * height * bytesPerValue;
        *(int *)((char *)depthBuffer + 20) = width * bytesPerValue;
        depthBuffer->ownsMemory = 1;
        *(int *)((char *)depthBuffer + 28) = (int)AllocateClearedMemory(width * height, bytesPerValue, "C:\\lib\\src\\graphics\\sw\\z.cpp", 40);
        if (!*(int *)((char *)depthBuffer + 28)) {
            FreeDepthBuffer(depthBuffer);
            depthBuffer = 0;
        }
    }
    return depthBuffer;
}

/* WHAT IT DOES: Makes a depth buffer in memory that is there already.
 * HOW: The same as CreateDepthBuffer, but the memory and its row length are handed in, and the
 *      memory is not freed with the record.
 * Entry: width, height, bytes of one depth, the value it is cleared with, bytes from one row to
 *        the next, and the memory.
 * Exit: returns the depth buffer, or 0 when there was no memory. */
/* @implements 0x006A4969 ff7 CreateDepthBufferIn */
DepthBuffer *CreateDepthBufferIn(int width, int height, int bytesPerValue, int clearValue, void *lineLength, int memory)
{
    DepthBuffer *depthBuffer;

    depthBuffer = (DepthBuffer *)AllocateClearedMemory(1, 48, "C:\\lib\\src\\graphics\\sw\\z.cpp", 55);
    if (depthBuffer) {
        depthBuffer->clearInterval = 1;
        *(int *)((char *)depthBuffer + 8) = clearValue;
        *(int *)((char *)depthBuffer + 12) = bytesPerValue;
        *(int *)((char *)depthBuffer + 16) = width * height * bytesPerValue;
        *(int *)((char *)depthBuffer + 20) = (int)lineLength;
        depthBuffer->ownsMemory = 0.0f;
        *(int *)((char *)depthBuffer + 28) = memory;
        if (!*(int *)((char *)depthBuffer + 28)) {
            FreeDepthBuffer(depthBuffer);
            depthBuffer = 0;
        }
    }
    return depthBuffer;
}

/* WHAT IT DOES: Fills a whole depth buffer with its clear value. Nothing is known to use it.
 * HOW: Only a buffer with memory of its own is filled, because its rows follow each other
 *      without a gap. The number handed to FillLongs is that of the bytes.
 * Entry: the depth buffer, which may be 0.
 * Exit: the depths are cleared. */
/* @implements 0x006A49F5 ff7 FillWholeDepthBuffer */
void FillWholeDepthBuffer(FilledDepthBuffer *depthBuffer)
{
    if (depthBuffer && depthBuffer->ownsMemory) {
        FillLongs(depthBuffer->clearValue, depthBuffer->byteTotal, depthBuffer->values);
    }
}

/* WHAT IT DOES: Clears an area of the depth buffer when its countdown has run out.
 * HOW: As long as frames are left only the countdown goes down, because each frame lies nearer
 *      than the one before. When it has run out, the area is filled row by row with the clear
 *      value and the countdown starts again. A size of a depth other than 1, 2 or 4 bytes is
 *      not cleared.
 * Entry: left edge, top edge, width and height of the area, and the depth buffer, which may be
 *        0.
 * Exit: the countdown is set, and the area is cleared when it was time. */
/* @implements 0x006A4A26 ff7 ClearDepthBuffer */
void ClearDepthBuffer(int left, int top, int width, int height, DepthBuffer *depthBuffer)
{
    int canClear;
    int firstValue;
    int theRowBytes;

    if (depthBuffer) {
        if (depthBuffer->clearCountdown <= 0) {
            canClear = 1;
            firstValue = depthBuffer->values;
            switch (depthBuffer->bytesPerValue) {
            case 1:
                theRowBytes = width;
                firstValue += left;
                break;
            case 2:
                theRowBytes = width * 2;
                firstValue += left * 2;
                break;
            case 4:
                theRowBytes = width * 4;
                firstValue += left * 4;
                break;
            default:
                canClear = 0;
            }
            if (canClear) {
                firstValue += top * depthBuffer->lineLength;
                FillRectLongs(depthBuffer->clearValue, theRowBytes, height, depthBuffer->lineLength - theRowBytes, firstValue);
            }
            depthBuffer->clearCountdown = *(int *)&depthBuffer->clearInterval - 1;
        } else {
            depthBuffer->clearCountdown--;
        }
    }
}
