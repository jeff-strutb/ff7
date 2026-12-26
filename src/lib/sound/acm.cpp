#include "game.h"

/* WHAT IT DOES: Does nothing with a message of the sound converter.
 * HOW: Copies the second value into a local and leaves. Nothing in the program calls it.
 * Entry: converter, message, user, value1, value2.
 * Exit: nothing. */
/* @implements 0x00740AC0 ff7 IgnoreSoundConverterMessage */
void __stdcall IgnoreSoundConverterMessage(int converter, int message, int user, int value1, int value2)
{
    int lastMessage;

    lastMessage = message;
}

/* WHAT IT DOES: Makes the format of the unpacked sound from the format of the packed one.
 * HOW: Copies the 18 bytes, then sets plain samples of 16 bits and works out the size of a
 *      block and of a second. The number of channels and the sample rate stay.
 * Entry: size of the data, which is not used, the packed format, where to put the plain one.
 * Exit: nothing. */
/* @implements 0x00740AD0 ff7 MakePlainSoundFormat */
void MakePlainSoundFormat(int dataSize, int packedFormat, PlainSoundFormat *plainFormat)
{
    *(Block18 *)plainFormat = *(Block18 *)packedFormat;
    plainFormat->formatTag = 1;
    plainFormat->bitsPerSample = 16;
    plainFormat->blockSize = plainFormat->channelCount * plainFormat->bitsPerSample / 8;
    plainFormat->bytesPerSecond = plainFormat->samplesPerSecond * plainFormat->blockSize;
    plainFormat->extraSize = 0;
}

/* WHAT IT DOES: Asks how many bytes of sound come out for a number of packed bytes.
 * HOW: Calls the system's sound converter with the size of the source.
 * Entry: the converter stream, the size in bytes.
 * Exit: returns the size of the result, or 0 on an error. */
/* @implements 0x00740B52 ff7 GetPlainSoundSize */
int GetPlainSoundSize(int converter, int packedSize)
{
    int plainSize;

    if (CheckMultimediaResult(acmStreamSize(converter, packedSize, (int)&plainSize, 0), "C:\\lib\\src\\sound\\acm.cpp", 78)) {
        return plainSize;
    }
    return 0;
}

/* WHAT IT DOES: Asks how many packed bytes are needed for a number of bytes of sound.
 * HOW: Calls the system's sound converter with the size of the result.
 * Entry: the converter stream, the size in bytes.
 * Exit: returns the size of the source, or 0 on an error. */
/* @implements 0x00740B88 ff7 GetPackedSoundSize */
int GetPackedSoundSize(int converter, int plainSize)
{
    int packedSize;

    if (CheckMultimediaResult(acmStreamSize(converter, plainSize, (int)&packedSize, 1), "C:\\lib\\src\\sound\\acm.cpp", 91)) {
        return packedSize;
    }
    return 0;
}

/* WHAT IT DOES: Opens a stream that converts sound from one format to another.
 * HOW: Kind 0 opens it without flags, kind 1 asks for conversion in the background.
 * Entry: address of the stream, the source format, the result format, the kind.
 * Exit: returns 1 if it worked, else 0. Any other kind gives 0. */
/* @implements 0x00740BBE ff7 OpenSoundConverter */
int OpenSoundConverter(int converterResult, int sourceFormat, int resultFormat, int openKind)
{
    switch (openKind) {
    case 0:
        return CheckMultimediaResult(acmStreamOpen(converterResult, 0, sourceFormat, resultFormat, 0, 0, 0, 0), "C:\\lib\\src\\sound\\acm.cpp", 0x6a);
        break;
    case 1:
        return CheckMultimediaResult(acmStreamOpen(converterResult, 0, sourceFormat, resultFormat, 0, 0, 0, 2), "C:\\lib\\src\\sound\\acm.cpp", 0x6d);
        break;
    default:
        return 0;
    }
}

/* WHAT IT DOES: Converts one buffer of sound.
 * HOW: Kind 0 converts without flags. Kind 1 asks for whole blocks only.
 * Entry: the converter stream, the buffers' header, the kind.
 * Exit: the result is in the header's second buffer. */
/* @implements 0x00740C36 ff7 ConvertSoundPart */
void ConvertSoundPart(int converter, int header, int convertKind)
{
    switch (convertKind) {
    case 0:
        CheckMultimediaResult(acmStreamConvert(converter, header, 0), "C:\\lib\\src\\sound\\acm.cpp", 0x93);
        break;
    case 1:
        CheckMultimediaResult(acmStreamConvert(converter, header, 4), "C:\\lib\\src\\sound\\acm.cpp", 0x96);
    }
}

/* WHAT IT DOES: Makes the header for a pair of sound buffers ready.
 * HOW: Clears the 84 bytes of the header, writes its size and the addresses and sizes of both
 *      buffers and hands it to the converter. The header is reached through the record of a
 *      sound stream, so the names of the fields do not fit here.
 * Entry: the converter stream, the header, the source and its size, the result buffer and its
 *        size.
 * Exit: the header can be used to convert. */
/* @implements 0x00740C98 ff7 PrepareSoundConversion */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void PrepareSoundConversion(int converter, SoundStream *header, MemoryBlock *source, int sourceSize, MemoryBlock *result, int resultSize)
{
    memset(header, 0, 84);
    header->soundBuffer = (int *)84;
    header->bufferSize = (int)source;
    header->partSize = sourceSize;
    header->hasDataEnded = (int)result;
    header->bytesLeft = resultSize;
    CheckMultimediaResult(acmStreamPrepareHeader(converter, (int)header, 0), "C:\\lib\\src\\sound\\acm.cpp", 0xa5);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Gives back the header of a pair of sound buffers.
 * HOW: One call to the system's sound converter.
 * Entry: the converter stream, the header.
 * Exit: the header is no longer in use. */
/* @implements 0x00740CFA ff7 ReleaseSoundConversion */
void ReleaseSoundConversion(int converter, int header)
{
    CheckMultimediaResult(acmStreamUnprepareHeader(converter, header, 0), "C:\\lib\\src\\sound\\acm.cpp", 0xaa);
}

/* WHAT IT DOES: Closes a stream that converts sound.
 * HOW: One call to the system's sound converter.
 * Entry: the converter stream.
 * Exit: the stream is closed. */
/* @implements 0x00740D21 ff7 CloseSoundConverter */
void CloseSoundConverter(int converter)
{
    CheckMultimediaResult(acmStreamClose(converter, 0), "C:\\lib\\src\\sound\\acm.cpp", 0xaf);
}
