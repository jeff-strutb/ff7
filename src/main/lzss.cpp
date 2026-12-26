#include "game.h"

/* WHAT IT DOES: Unpacks LZSS data, the way the files of the field and other parts of the game
 *      are packed.
 * HOW: The data begins with its size in 4 bytes. Then each byte of flags speaks for eight
 *      items, lowest bit first. A set bit is one plain byte. A clear bit is a pair of bytes
 *      with a place of 12 bits and a length of 4 bits: 3 to 18 bytes are copied from what was
 *      already unpacked. The place counts in a ring of 4096 bytes that starts at 0xFEE. Places
 *      before the start of the output give zeros. In that case the loop for the zeros has no
 *      check of the length: it goes on until the place reaches the output. The end is taken as
 *      the start plus the size plus 3, one byte before the true end, so data that ends in a
 *      plain byte would lose it.
 * Entry: the packed data, where the unpacked bytes go.
 * Exit: nothing. */
/* @implements 0x0041CE80 ff7 UnpackLzss */
void UnpackLzss(u8 *packed, u8 *target)
{
    u32 runEnd;
    u8 *targetStart;
    int curRingPlace;
    u32 packedEnd;
    int secondByte;
    int flagsLeft;
    int flags;
    u8 *curCopyFrom;

    flagsLeft = 0;
    packedEnd = (int)packed + *(int *)packed + 3;
    packed += 4;
    targetStart = target;
    while (1) {
        if (!flagsLeft) {
            flagsLeft = 8;
            if ((int)packed >= packedEnd) {
                break;
            }
            flags = *packed;
            packed++;
        }
        if (flags & 1) {
            if ((int)packed >= packedEnd) {
                break;
            }
            *target = *packed;
            target++;
            packed++;
        } else {
            if ((int)packed >= packedEnd) {
                break;
            }
            curRingPlace = *packed;
            packed++;
            secondByte = *packed;
            packed++;
            curRingPlace |= (secondByte & 0xf0) * 16;
            runEnd = (int)target + (secondByte & 0xf) + 3;
            curCopyFrom = (u8 *)((int)target - ((int)target - (int)targetStart - (curRingPlace - 0xfee) & 0xfff));
            while ((u32)curCopyFrom < (int)targetStart) {
                *target = 0;
                target++;
                curCopyFrom++;
            }
            while ((int)target < runEnd) {
                *target = *curCopyFrom;
                target++;
                curCopyFrom++;
            }
        }
        flags >>= 1;
        flagsLeft--;
    }
}
