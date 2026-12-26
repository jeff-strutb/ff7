/* Packed files, and the record of one that is unpacked in parts. */
#ifndef PACKED_FILES_H
#define PACKED_FILES_H

#include "ff7.h"

#define PART_SIZE 0x4800                /* nine sectors */

typedef struct {
    /* 0x00 */ u8 *from;
    /* 0x04 */ u8 *to;
    /* 0x08 */ s32 left;                /* bytes of the packed file that are still to come */
    /* 0x0C */ u8 *start;               /* of the unpacked file */
    /* 0x10 */ s32 bits;
    /* 0x14 */ s32 pieces;              /* for which bits are left */
    /* 0x18 */ s32 place;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 returnAddress;       /* of the caller, in the original */
    /* 0x24 */ s32 (*begin)(s32 begins);            /* not 0 before the first part */
} UnpackState;                                      /* 0x28 bytes */

extern UnpackState unpack_state;

void FileUnpack(u8 *from, u8 *to);
void *FileFindEntry(u8 *file, s32 entry);
void UnpackBegin(u8 *from, u8 *to);
s32 UnpackPart(void);
s32 UnpackBreak(u8 *from, u8 *to, s32 left, s32 bits, s32 pieces, s32 place);
s32 UnpackRun(s32 begins);

#endif
