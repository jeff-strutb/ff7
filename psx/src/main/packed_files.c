/* Packed files: unpacking one that is in memory, unpacking one in parts while the disc is read, and finding an
 * entry in a file of files. */
#include "packed_files.h"

/*
 * @routine main 80034BB0 FileUnpack
 * WHAT IT DOES: Unpacks a file that is in memory as a whole.
 * HOW: The file begins with its size. A byte of bits says for each of the next eight pieces what it is: 1 a
 *      byte as it is, 0 two bytes with a place in the last 4096 bytes and a length of 3 to 18. What lies
 *      before the start of the file is 0.
 * Entry: the packed file, where it goes to. Exit: the unpacked file.
 */
void FileUnpack(u8 *from, u8 *to)
{
    u8 *start;
    u8 *end;
    u8 *pieceEnd;
    u8 *copy;
    s32 pieces;
    s32 bits;
    s32 place;
    s32 length;
    s32 done;

    pieces = 0;
    bits = 0;
    start = to;
    end = from + *(s32 *)from + 4;
    from += 4;
    while (1) {
        if (pieces == 0) {
            if (from >= end) {
                break;
            }
            pieces = 8;
            bits = *from++;
        }
        if (bits & 1) {
            if (from >= end) {
                break;
            }
            *to++ = *from++;
        } else {
            if (from >= end) {
                break;
            }
            place = *from++;
            length = *from++;
            place |= (length & 0xF0) << 4;
            done = to - start + 0xFEE;
            copy = to - ((done - place) & 0xFFF);
            pieceEnd = to + (length & 0xF) + 3;
            while (copy < start) {
                *to++ = 0;
                copy++;
            }
            while (to < pieceEnd) {
                *to++ = *copy++;
            }
        }
        bits >>= 1;
        pieces--;
    }
}

/*
 * @behaves main 80034D18 FileFindEntry
 * WHAT IT DOES: Finds an entry in a file of files.
 * HOW: The file begins with a table of the places, counted from its start. The original is from an assembly
 *      file, with the routines below: their record unpack_state lies in the code, right in front of it.
 * Entry: the file, the number of the entry. Exit: its address.
 */
void *FileFindEntry(u8 *file, s32 entry)
{
    u32 place;

    place = *(u32 *)(file + entry * 4);
    return (void *)(place + (u32)file);
}

/*
 * @routine main 80034D2C UnpackBegin
 * WHAT IT DOES: Sets up the unpacking of a file that comes in parts.
 * HOW: The first call of UnpackPart after it begins the file.
 * Entry: where the parts will lie, where the unpacked file goes to. Exit: unpack_state.
 */
void UnpackBegin(u8 *from, u8 *to)
{
    unpack_state.from = from;
    unpack_state.to = to;
    unpack_state.start = to;
    unpack_state.begin = UnpackRun;
}

/*
 * @behaves main 80034D5C UnpackPart
 * WHAT IT DOES: Unpacks one part of a file.
 * HOW: The original is written by hand: it loads the registers that the routine below left and jumps into
 *      its middle. Here that routine reads the record itself and is told whether the file begins.
 * Entry: the part, at the place in unpack_state. Exit: 1 when the next part is needed, 0 at the end of the
 *      file.
 */
s32 UnpackPart(void)
{
    return UnpackRun(unpack_state.begin != 0);
}

/*
 * @behaves main 80034DB0 UnpackBreak
 * WHAT IT DOES: Breaks off the unpacking at the end of a part.
 * HOW: Keeps all that the next part needs. The original is written by hand: it stores the registers and
 *      goes back to the caller of UnpackPart.
 * Entry: the state of the unpacking; place is the first half of a piece whose second byte is still to come,
 *      or -1. Exit: 1.
 */
s32 UnpackBreak(u8 *from, u8 *to, s32 left, s32 bits, s32 pieces, s32 place)
{
    unpack_state.begin = 0;
    unpack_state.from = from;
    unpack_state.to = to;
    unpack_state.left = left;
    unpack_state.bits = bits;
    unpack_state.pieces = pieces;
    unpack_state.place = place;
    return 1;
}

/*
 * @behaves main 80034E00 UnpackRun
 * WHAT IT DOES: Unpacks a file up to the end of the part that is there.
 * HOW: As FileUnpack, but it counts the bytes of the part, 18432, and breaks off when they are used up,
 *      also between the two bytes of a piece. The original is written by hand and goes on in its middle;
 *      here the record says where, and the bits move on before the break and not after it.
 * Entry: 1 when the file begins. Exit: 0 at the end of the file, 1 when the next part is needed.
 */
s32 UnpackRun(s32 begins)
{
    u8 *from;
    u8 *to;
    u8 *start;
    u8 *copy;
    u8 *pieceEnd;
    s32 left;
    s32 here;
    s32 bits;
    s32 pieces;
    s32 place;
    s32 length;

    from = unpack_state.from;
    to = unpack_state.to;
    start = unpack_state.start;
    here = PART_SIZE;
    if (begins) {
        left = *(s32 *)from;
        from += 4;
        here -= 4;
        bits = 0;
        pieces = 0;
        place = -1;
    } else {
        left = unpack_state.left;
        bits = unpack_state.bits;
        pieces = unpack_state.pieces;
        place = unpack_state.place;
    }
    while (1) {
        if (pieces == 0) {
            pieces = 8;
            bits = *from++;
            if (--left == 0) {
                return 0;
            }
            if (--here == 0) {
                return UnpackBreak(from, to, left, bits, pieces, -1);
            }
        }
        if (bits & 1) {
            *to++ = *from++;
            left--;
        } else {
            if (place < 0) {
                place = *from++;
                if (--here == 0) {
                    return UnpackBreak(from, to, left, bits, pieces, place);
                }
            }
            length = *from++;
            place |= (length & 0xF0) << 4;
            pieceEnd = to + (length & 0xF) + 3;
            copy = to - ((to - start - (place - 0xFEE)) & 0xFFF);
            place = -1;
            while (copy < start) {
                *to++ = 0;
                copy++;
            }
            while (to < pieceEnd) {
                *to++ = *copy++;
            }
            left -= 2;
        }
        if (left == 0) {
            return 0;
        }
        bits >>= 1;
        pieces--;
        if (--here <= 0) {
            return UnpackBreak(from, to, left, bits, pieces, -1);
        }
    }
}
