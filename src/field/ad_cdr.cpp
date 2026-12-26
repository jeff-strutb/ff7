#include "game.h"

/* WHAT IT DOES: Unpacks the data of a field file.
 * HOW: The first four bytes give the packed length. A byte of eight marks comes before each
 *      eight items, lowest bit first: 1 is a plain byte, 0 a copy of 3 to 18 bytes out of the
 *      last 4096 unpacked ones, given as 12 bits of place and 4 bits of length. A copy that
 *      starts before the beginning gives zeros there. The end is set one byte short of the
 *      packed data.
 * Entry: the packed data and the room for the unpacked data.
 * Exit: the unpacked data is written. */
/* @implements 0x00630530 ff7 UnpackFieldData */
void UnpackFieldData(u8 *packed, u8 *unpacked)
{
    u32 copyEnd;
    u8 *unpackedStart;
    int place;
    u32 packedEnd;
    int secondByte;
    int marksLeft;
    int markBits;
    u8 *curCopyFrom;

    marksLeft = 0;
    packedEnd = (int)packed + *(int *)packed + 3;
    packed += 4;
    unpackedStart = unpacked;
    while (1) {
        if (!marksLeft) {
            marksLeft = 8;
            if ((int)packed >= packedEnd) {
                break;
            }
            markBits = *packed;
            packed++;
        }
        if (markBits & 1) {
            if ((int)packed >= packedEnd) {
                break;
            }
            *unpacked = *packed;
            unpacked++;
            packed++;
        } else {
            if ((int)packed >= packedEnd) {
                break;
            }
            place = *packed;
            packed++;
            secondByte = *packed;
            packed++;
            place |= (secondByte & 0xf0) * 16;
            copyEnd = (int)unpacked + (secondByte & 0xf) + 3;
            curCopyFrom = (u8 *)((int)unpacked - ((int)unpacked - (int)unpackedStart - (place - 0xfee) & 0xfff));
            while ((u32)curCopyFrom < (int)unpackedStart) {
                *unpacked = 0;
                unpacked++;
                curCopyFrom++;
            }
            while ((int)unpacked < copyEnd) {
                *unpacked = *curCopyFrom;
                unpacked++;
                curCopyFrom++;
            }
        }
        markBits >>= 1;
        marksLeft--;
    }
}

/* WHAT IT DOES: Reads and unpacks a field file and finds its sections.
 * HOW: Does nothing when the file was kept in memory during a battle. Takes only the name out
 *      of the path, reads the file of that name from archive 1, unpacks it into memory of the
 *      size the table of fields gives, and copies the places of the sections, which stand after
 *      two empty bytes and the number of sections.
 * Entry: the path of the field.
 * Exit: 1, or 0 when the file or the memory is missing. */
/* @implements 0x006306A4 ff7 LoadFieldFile */
int LoadFieldFile(int path)
{
    int drive;
    int folderText[64];
    int extensionNow[64];
    int index;
    int spareNow;
    void *archiveFileNow;
    MemoryBlock *packedData;
    int sectionCount;
    int *thisFileHead;
    int packedSize;
    int myNameText[64];

    if (fieldFileKept) {
        return 1;
    }
    _splitpath(path, (int)&drive, (int)folderText, (int)myNameText, (int)extensionNow);
    archiveFileNow = (void *)FindArchiveFile((char *)myNameText, 1);
    if (archiveFileNow) {
        packedSize = GetArchiveFileSize(archiveFileNow, 1);
        packedData = AllocateMemory(packedSize, "C:\\FF7\\field\\src\\ad_cdr.cpp", 104);
        fieldFileData = AllocateMemory(fieldFileRoom, "C:\\FF7\\field\\src\\ad_cdr.cpp", 107);
        if (!fieldFileData) {
            return 0;
        }
        ReadArchiveFile(archiveFileNow, 1, (int)packedData, packedSize);
        UnpackFieldData((u8 *)packedData, (u8 *)fieldFileData);
        if (packedData) {
            FreeMemory((int)packedData, "C:\\FF7\\field\\src\\ad_cdr.cpp", 117);
            packedData = 0;
        }
    } else {
        return 0;
    }
    thisFileHead = (int *)((int)fieldFileData + 2);
    sectionCount = *thisFileHead;
    for (index = 0; index < sectionCount; index++) {
        fieldSectionPlaces[index] = thisFileHead[index + 1];
    }
    return 1;
}

/* WHAT IT DOES: Gives the address of one section of the loaded field file.
 * HOW: Adds the place of the section to the start of the file and steps over the four bytes
 *      with its length.
 * Entry: the number of the section: 0 script, 1 camera, 3 palette, 4 walkmesh, 5 tiles, 6
 *        battles, 7 triggers, 8 background.
 * Exit: the section, or 0 when no file is loaded. */
/* @implements 0x0063083A ff7 GetFieldSection */
FieldSection *GetFieldSection(int section)
{
    if (!fieldFileData) {
        return 0;
    }
    return (FieldSection *)((int)fieldFileData + fieldSectionPlaces[section] + 4);
}

/* WHAT IT DOES: Gives back the unpacked field file.
 * HOW: Frees the memory when there is one and forgets it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00630860 ff7 FreeFieldFile */
void FreeFieldFile(void)
{
    if (fieldFileData) {
        FreeMemory((int)fieldFileData, "C:\\FF7\\field\\src\\ad_cdr.cpp", 149);
        fieldFileData = 0;
    }
}

/* WHAT IT DOES: Does nothing.
 * HOW: The body is empty. Nothing is known to call it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00630890 ff7 FieldFileStubFirst */
void FieldFileStubFirst(void)
{
}

/* WHAT IT DOES: Does nothing.
 * HOW: The body is empty. Nothing is known to call it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00630895 ff7 FieldFileStubSecond */
void FieldFileStubSecond(void)
{
}

/* WHAT IT DOES: Does nothing.
 * HOW: The body is empty. It is called after the events are set up.
 * Entry: two values that are not used.
 * Exit: nothing. */
/* @implements 0x0063089A ff7 FieldSectionStub */
void FieldSectionStub(int unusedFirst, int unusedSecond)
{
}

/* WHAT IT DOES: Does nothing.
 * HOW: The body is empty. Nothing is known to call it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0063089F ff7 FieldFileStubThird */
void FieldFileStubThird(void)
{
}
