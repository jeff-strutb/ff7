#include "game.h"

/* WHAT IT DOES: Loads a file or a part of it and can call a routine afterwards.
 * HOW: Always reads the whole file. Without a size the memory of the whole file is handed out;
 *      otherwise the part is copied to new memory and the file is freed.
 * Entry: name of the file, first byte of the part, its size or 0 for everything, where to put
 *        the address, the routine or 0.
 * Exit: returns the number of bytes, 0 when the file or the memory was not there; then the
 *        address is 0 too. */
/* @implements 0x00414E90 ff7 LoadFilePart */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int LoadFilePart(void *path, int partStart, int partSize, int *target, int afterLoad)
{
    MemoryBlock *fileData;
    int size;

    fileData = LoadWholeFile(&size, (char *)path);
    if (fileData) {
        if (!partSize) {
            partSize = size;
            *target = (int)fileData;
            if (afterLoad) {
                ((int (*)())afterLoad)();
            }
        } else {
            *target = (int)AllocateMemory(partSize, "C:\\lib\\src\\file\\smcdfile.cpp", 68);
            if (*target) {
                memcpy((void *)*target, (const void *)((int)fileData + partStart), partSize);
                if (afterLoad) {
                    ((int (*)())afterLoad)();
                }
            } else {
                partSize = 0;
                *target = 0;
            }
            FreeMemory((int)fileData, "C:\\lib\\src\\file\\smcdfile.cpp", 81);
        }
    } else {
        partSize = 0;
        *target = 0;
    }
    return partSize;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Loads a packed file and unpacks it into new memory.
 * HOW: Reads the file, takes memory for the unpacked data, unpacks it and frees the packed one.
 *      The memory for the unpacked data is not checked.
 * Entry: name of the file, size of the unpacked data, where to put its address, a routine to
 *        call afterwards or 0.
 * Exit: returns the size of the packed file; the address is 0 when it could not be loaded. */
/* @implements 0x00414F59 ff7 LoadLzssFile */
int LoadLzssFile(void *path, int unpackedSize, int *target, int afterLoad)
{
    MemoryBlock *packedData;
    int size;

    packedData = LoadWholeFile(&size, (char *)path);
    if (packedData) {
        *target = (int)AllocateMemory(unpackedSize, "C:\\lib\\src\\file\\smcdfile.cpp", 128);
        UnpackLzss((u8 *)packedData, (u8 *)*target);
        if (afterLoad) {
            ((int (*)())afterLoad)();
        }
        FreeMemory((int)packedData, "C:\\lib\\src\\file\\smcdfile.cpp", 136);
    } else {
        *target = 0;
    }
    return size;
}
