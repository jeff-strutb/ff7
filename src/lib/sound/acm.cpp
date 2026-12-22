#include "game.h"

/* @draft 0x00740AC0 ff7 func_00740AC0 */
void __stdcall func_00740AC0(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    int local_4i;

    local_4i = arg1;
}

/* @draft 0x00740AD0 ff7 func_00740AD0 */
void func_00740AD0(int arg0, int arg1, S_00740AD0_10 *arg2)
{
    *(Block18 *)arg2 = *(Block18 *)arg1;
    arg2->f00 = 1;
    arg2->f0E = 16;
    arg2->f0C = arg2->f02 * arg2->f0E / 8;
    arg2->f08 = arg2->f04 * arg2->f0C;
    arg2->f10 = 0;
}

/* WHAT IT DOES: Asks how many bytes of sound come out for a number of packed bytes.
 * HOW: Calls the system's sound converter with the size of the source.
 * Entry: the converter stream, the size in bytes.
 * Exit: returns the size of the result, or 0 on an error. */
/* @implements 0x00740B52 ff7 func_00740B52 */
int func_00740B52(int arg0, int arg1)
{
    int local_4i;

    if (func_00740231(acmStreamSize(arg0, arg1, (int)&local_4i, 0), "C:\\lib\\src\\sound\\acm.cpp", 78)) {
        return local_4i;
    }
    return 0;
}

/* WHAT IT DOES: Asks how many packed bytes are needed for a number of bytes of sound.
 * HOW: Calls the system's sound converter with the size of the result.
 * Entry: the converter stream, the size in bytes.
 * Exit: returns the size of the source, or 0 on an error. */
/* @implements 0x00740B88 ff7 func_00740B88 */
int func_00740B88(int arg0, int arg1)
{
    int local_4i;

    if (func_00740231(acmStreamSize(arg0, arg1, (int)&local_4i, 1), "C:\\lib\\src\\sound\\acm.cpp", 91)) {
        return local_4i;
    }
    return 0;
}

/* WHAT IT DOES: Opens a stream that converts sound from one format to another.
 * HOW: Kind 0 opens it without flags, kind 1 asks for conversion in the background.
 * Entry: address of the stream, the source format, the result format, the kind.
 * Exit: returns 1 if it worked, else 0. Any other kind gives 0. */
/* @implements 0x00740BBE ff7 func_00740BBE */
int func_00740BBE(int arg0, int arg1, int arg2, int arg3)
{
    switch (arg3) {
    case 0:
        return func_00740231(acmStreamOpen(arg0, 0, arg1, arg2, 0, 0, 0, 0), "C:\\lib\\src\\sound\\acm.cpp", 0x6a);
        break;
    case 1:
        return func_00740231(acmStreamOpen(arg0, 0, arg1, arg2, 0, 0, 0, 2), "C:\\lib\\src\\sound\\acm.cpp", 0x6d);
        break;
    default:
        return 0;
    }
}

/* WHAT IT DOES: Converts one buffer of sound.
 * HOW: Kind 0 converts without flags. Kind 1 asks for whole blocks only.
 * Entry: the converter stream, the buffers' header, the kind.
 * Exit: the result is in the header's second buffer. */
/* @implements 0x00740C36 ff7 func_00740C36 */
void func_00740C36(int arg0, int arg1, int arg2)
{
    switch (arg2) {
    case 0:
        func_00740231(acmStreamConvert(arg0, arg1, 0), "C:\\lib\\src\\sound\\acm.cpp", 0x93);
        break;
    case 1:
        func_00740231(acmStreamConvert(arg0, arg1, 4), "C:\\lib\\src\\sound\\acm.cpp", 0x96);
    }
}

/* WHAT IT DOES: Makes the header for a pair of sound buffers ready.
 * HOW: Clears the header, writes the addresses and sizes of both buffers and hands it to the
 * converter.
 * Entry: the converter stream, the header, the source and its size, the result buffer and its
 * size.
 * Exit: the header can be used to convert. */
/* @implements 0x00740C98 ff7 func_00740C98 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00740C98(int arg0, S_00740C98_C *arg1, S_005F42BB_m4 *arg2, int arg3, S_005F42BB_m4 *arg4, int arg5)
{
    memset((char *)arg1, 0, 84);
    arg1->f00 = 84;
    arg1->f0C = arg2;
    arg1->f10 = arg3;
    arg1->f1C = arg4;
    arg1->f20 = arg5;
    func_00740231(acmStreamPrepareHeader(arg0, (int)arg1, 0), "C:\\lib\\src\\sound\\acm.cpp", 0xa5);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Gives back the header of a pair of sound buffers.
 * HOW: One call to the system's sound converter.
 * Entry: the converter stream, the header.
 * Exit: the header is no longer in use. */
/* @implements 0x00740CFA ff7 func_00740CFA */
void func_00740CFA(int arg0, int arg1)
{
    func_00740231(acmStreamUnprepareHeader(arg0, arg1, 0), "C:\\lib\\src\\sound\\acm.cpp", 0xaa);
}

/* WHAT IT DOES: Closes a stream that converts sound.
 * HOW: One call to the system's sound converter.
 * Entry: the converter stream.
 * Exit: the stream is closed. */
/* @implements 0x00740D21 ff7 func_00740D21 */
void func_00740D21(int arg0)
{
    func_00740231(acmStreamClose(arg0, 0), "C:\\lib\\src\\sound\\acm.cpp", 0xaf);
}
