/* Archives of packed files, such as KERNEL.BIN. In front of each file stand three half words: its
 * packed size, its size, and its kind. A packed size of 0 ends the archive. */
#include "ff7.h"

typedef struct {
    /* 0x00 */ u8 packedLow;
    /* 0x01 */ u8 packedHigh;
    /* 0x02 */ u8 sizeLow;
    /* 0x03 */ u8 sizeHigh;
    /* 0x04 */ u8 kindLow;
    /* 0x05 */ u8 kindHigh;
    /* 0x06 */ u8 data[1];
} ArchiveEntry;

#define HEADER_SIZE 6
#define PACKED_SIZE(e) ((e)->packedLow | ((e)->packedHigh << 8))
#define FULL_SIZE(e) ((e)->sizeLow | ((e)->sizeHigh << 8))
#define KIND(e) ((e)->kindLow | ((e)->kindHigh << 8))

/* A packed program: how long it is, and how much memory after it must be 0. */
typedef struct {
    u32 size;
    u32 empty;
    u8 data[1];
} PackedProgram;

extern ArchiveEntry *archive_next;

extern s32 UnpackGzip(u8 *source, u8 *dest);

/*
 * @routine main 80015B44 SetBinArchive
 * WHAT IT DOES: Opens an archive.
 * HOW: The first file is the next one to read.
 * Entry: the archive. Exit: archive_next.
 */
void SetBinArchive(ArchiveEntry *archive)
{
    archive_next = archive;
}

/*
 * @routine main 80015B50 GetBinEntryType
 * WHAT IT DOES: Tells the kind of the next file.
 * HOW: Reads it from the file's header.
 * Entry: nothing. Exit: the kind, or 65535 at the end of the archive.
 */
u16 GetBinEntryType(void)
{
    u16 kind = 0xFFFF;

    if (PACKED_SIZE(archive_next) != 0) {
        kind = KIND(archive_next);
    }
    return kind;
}

/*
 * @routine main 80015B88 GetBinEntrySize
 * WHAT IT DOES: Tells how long the next file is when it is unpacked.
 * HOW: Reads it from the file's header.
 * Entry: nothing. Exit: the size, or 0 at the end of the archive.
 */
u16 GetBinEntrySize(void)
{
    u16 size = 0;

    if (PACKED_SIZE(archive_next) != 0) {
        size = FULL_SIZE(archive_next);
    }
    return size;
}

/*
 * @routine main 80015BC0 UnpackNextBinEntry
 * WHAT IT DOES: Unpacks the next file and goes on to the one after it.
 * HOW: Goes on only when the unpacked size is the one the header gives.
 * Entry: where to. Exit: the unpacked size, or -1 at the end or when unpacking failed.
 */
s32 UnpackNextBinEntry(u8 *dest)
{
    s32 result = -1;
    u16 packed;
    u16 size;

    if ((packed = PACKED_SIZE(archive_next)) != 0) {
        result = UnpackGzip(archive_next->data, dest);
        size = FULL_SIZE(archive_next);
        if (result == size) {
            archive_next = (ArchiveEntry *)((u8 *)archive_next + (packed + HEADER_SIZE));
        }
    }
    return result;
}

/*
 * @routine main 80015C3C UnpackBinEntryOfType
 * WHAT IT DOES: Unpacks the first file of a kind.
 * HOW: Goes through the headers until the kind is right.
 * Entry: the archive, where to, the kind. Exit: the unpacked size, or -1 when there is none.
 */
s32 UnpackBinEntryOfType(ArchiveEntry *archive, u8 *dest, s32 kind)
{
    s32 result = -1;
    u16 packed;

    while ((packed = PACKED_SIZE(archive)) != 0) {
        if (KIND(archive) == kind) {
            result = UnpackGzip(archive->data, dest);
            break;
        }
        archive = (ArchiveEntry *)((u8 *)archive + (packed + HEADER_SIZE));
    }
    return result;
}

/*
 * @routine main 80015CA0 UnpackBinWithClearedEnd
 * WHAT IT DOES: Unpacks a program to where it runs.
 * HOW: The program's size and the size of its empty memory stand in front. The empty memory follows
 *      the program and is set to 0.
 * Entry: the packed program, where to. Exit: nothing.
 */
void UnpackBinWithClearedEnd(PackedProgram *program, u8 *dest)
{
    s32 i;
    u32 size = program->size;
    s32 words = program->empty;
    s32 *empty;

    UnpackGzip(program->data, dest);
    words = (u32)words >> 2;
    empty = (s32 *)dest + (size >> 2);
    for (i = 0; i < words; i++) {
        empty[i] = 0;
    }
}
