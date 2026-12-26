#include "game.h"

/* WHAT IT DOES: Sets the archive of packed entries that is read next, such as the kernel file.
 * HOW: Keeps the address of its first entry.
 * Entry: the loaded archive.
 * Exit: nothing. */
/* @implements 0x00419DC0 ff7 SetBinArchive */
void SetBinArchive(BinArchiveHeader *archive)
{
    binEntry = archive;
}

/* WHAT IT DOES: Tells the type number of the present packed entry.
 * HOW: Each entry begins with three 16 bit numbers, low byte first: packed size, unpacked size
 *      and type. A packed size of 0 ends the archive.
 * Entry: nothing.
 * Exit: returns the type, or -1 at the end. */
/* @implements 0x00419DCD ff7 GetBinEntryType */
s16 GetBinEntryType(void)
{
    s16 entryType;

    entryType = 0xffff;
    if (binEntry->packedSizeLow | binEntry->packedSizeHigh * 256) {
        entryType = binEntry->typeLow | binEntry->typeHigh * 256;
    }
    return entryType;
}

/* WHAT IT DOES: Tells how many bytes the present entry has when it is unpacked.
 * HOW: Reads the second of the three numbers at the start of the entry.
 * Entry: nothing.
 * Exit: returns the size, or 0 at the end of the archive. */
/* @implements 0x00419E1A ff7 GetBinEntrySize */
u16 GetBinEntrySize(void)
{
    s16 unpackedSize;

    unpackedSize = 0;
    if (binEntry->packedSizeLow | binEntry->packedSizeHigh * 256) {
        unpackedSize = binEntry->unpackedSizeLow | binEntry->unpackedSizeHigh * 256;
    }
    return unpackedSize;
}

/* WHAT IT DOES: Unpacks the present entry and goes on to the next one.
 * HOW: The gzip data starts 6 bytes into the entry. The archive only moves on when the size
 *      that came out is the size the entry names, so after an error the same entry comes again.
 * Entry: where the unpacked bytes go.
 * Exit: returns the number of bytes, or -1 for an error or at the end. */
/* @implements 0x00419E67 ff7 UnpackNextBinEntry */
int UnpackNextBinEntry(u8 *target)
{
    u16 namedSize;
    int unpackedSize;
    u16 packedSize;

    unpackedSize = -1;
    packedSize = binEntry->packedSizeLow | binEntry->packedSizeHigh * 256;
    if (packedSize) {
        unpackedSize = UnpackGzip((u8 *)((int)binEntry + 6), target);
        namedSize = binEntry->unpackedSizeLow | binEntry->unpackedSizeHigh * 256;
        if (unpackedSize == namedSize) {
            binEntry = (BinArchiveHeader *)((int)binEntry + packedSize + 6);
        }
    }
    return unpackedSize;
}

/* WHAT IT DOES: Looks for the first entry of one type in an archive and unpacks it. A new game
 *      takes its starting values from the kernel file this way.
 * HOW: Goes from entry to entry by the packed size, without touching the archive that
 *      SetBinArchive keeps.
 * Entry: the first entry, where the bytes go, the type number.
 * Exit: returns the number of bytes, or -1 when no entry has the type. */
/* @implements 0x00419F01 ff7 UnpackBinEntryOfType */
int UnpackBinEntryOfType(BinArchiveEntry *entry, u8 *target, int wantedType)
{
    int unpackedSize;
    u16 packedSize;

    unpackedSize = -1;
    while (packedSize = entry->packedSizeLow | entry->packedSizeHigh * 256, packedSize) {
        if ((entry->typeLow | entry->typeHigh * 256) == wantedType) {
            unpackedSize = UnpackGzip((u8 *)((int)entry + 6), target);
            break;
        }
        entry = (BinArchiveEntry *)((int)entry + packedSize + 6);
    }
    return unpackedSize;
}

/* WHAT IT DOES: Unpacks a block of data and clears the memory that belongs behind it. No place
 *      in the program calls it.
 * HOW: The block begins with two sizes in bytes, and its gzip data follows. The first size
 *      tells where the cleared part starts, the second how long it is; both are used in whole
 *      words of 4 bytes. The answer of the unpacking is not looked at.
 * Entry: the packed block, where it goes.
 * Exit: nothing. */
/* @implements 0x00419F81 ff7 UnpackBinWithClearedEnd */
void UnpackBinWithClearedEnd(PackedBlockHead *block, u8 *target)
{
    int wordIndex;
    u32 dataSize;
    int thisUnpackedSize;
    int clearedWords;
    int *clearedPart;

    dataSize = block->dataSize;
    clearedWords = block->clearedSize;
    thisUnpackedSize = UnpackGzip((u8 *)((int)block + 8), target);
    clearedWords = (u32)clearedWords >> 2;
    clearedPart = (int *)((int)target + (dataSize >> 2) * 4);
    for (wordIndex = 0; wordIndex < clearedWords; wordIndex++) {
        clearedPart[wordIndex] = 0;
    }
}
