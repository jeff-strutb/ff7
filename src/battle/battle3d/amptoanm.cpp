#include "game.h"

/* WHAT IT DOES: Unpacks the next frame of a packed battle animation: the place of the model and
 *      the turn of every bone.
 * HOW: The packed data has a header of five bytes: the size in bytes at 2 and the shift of the
 *      angles at 4. The first frame holds whole values: 16 bits for each coordinate of the root
 *      and 12 bits less the shift for each angle. Every later frame holds steps that are added
 *      to the frame before. The place is kept a second time as floats, the angles a second time
 *      as numbers from 0 to 4095, with 4096 added to a negative one.
 * Entry: the state of the bones, the number of bones, the bit to go on from (0 for the first
 *        frame), the packed data.
 * Exit: the bit where the next frame starts, or 0 when the size in the header is reached; the
 *        state holds the frame. */
/* @implements 0x005E75F0 ff7 ReadAnimationFrame */
int ReadAnimationFrame(AnimationBoneState *boneStates, int boneCount, int startBit, PackedAnimation *packed)
{
    float rootX;
    u16 byteSize;
    int bitPosition;
    int boneIndex;
    int turnZ;
    int turnY;
    int turnX;
    int shiftCur;
    int boneTotalHeld;
    PackedAnimation *stream;
    float thePlaceZ;
    float placeY;

    bitPosition = startBit;
    boneTotalHeld = boneCount;
    stream = packed;
    byteSize = stream->streamSize;
    shiftCur = stream->angleShift;
    *(int *)&stream += 5;
    if (!bitPosition) {
        boneStates->packedPlaceX = ReadSignedBits(stream, &bitPosition, 16);
        boneStates->packedPlaceY = ReadSignedBits(stream, &bitPosition, 16);
        boneStates->packedPlaceZ = ReadSignedBits(stream, &bitPosition, 16);
        rootX = (float)boneStates->packedPlaceX / 1.0f;
        placeY = (float)boneStates->packedPlaceY / 1.0f;
        thePlaceZ = (float)boneStates->packedPlaceZ / 1.0f;
        boneStates->placeX = *(int *)&rootX;
        boneStates->placeY = *(int *)&placeY;
        boneStates->placeZ = *(int *)&thePlaceZ;
        for (boneIndex = 0; boneIndex < boneTotalHeld; boneIndex++) {
            boneStates[boneIndex].packedAngleX = ReadSignedBits(stream, &bitPosition, 12 - shiftCur) << shiftCur;
            boneStates[boneIndex].packedAngleY = ReadSignedBits(stream, &bitPosition, 12 - shiftCur) << shiftCur;
            boneStates[boneIndex].packedAngleZ = ReadSignedBits(stream, &bitPosition, 12 - shiftCur) << shiftCur;
            if (boneStates[boneIndex].packedAngleX < 0) {
                turnX = boneStates[boneIndex].packedAngleX + 0x1000;
            } else {
                turnX = boneStates[boneIndex].packedAngleX;
            }
            if (boneStates[boneIndex].packedAngleY < 0) {
                turnY = boneStates[boneIndex].packedAngleY + 0x1000;
            } else {
                turnY = boneStates[boneIndex].packedAngleY;
            }
            if (boneStates[boneIndex].packedAngleZ < 0) {
                turnZ = boneStates[boneIndex].packedAngleZ + 0x1000;
            } else {
                turnZ = boneStates[boneIndex].packedAngleZ;
            }
            boneStates[boneIndex].angleX = turnX;
            boneStates[boneIndex].angleY = turnY;
            boneStates[boneIndex].angleZ = turnZ;
        }
    } else {
        boneStates->packedPlaceX += ReadRootStep((u8 *)stream, &bitPosition);
        boneStates->packedPlaceY += ReadRootStep((u8 *)stream, &bitPosition);
        boneStates->packedPlaceZ += ReadRootStep((u8 *)stream, &bitPosition);
        rootX = (float)boneStates->packedPlaceX / 1.0f;
        placeY = (float)boneStates->packedPlaceY / 1.0f;
        thePlaceZ = (float)boneStates->packedPlaceZ / 1.0f;
        boneStates->placeX = *(int *)&rootX;
        boneStates->placeY = *(int *)&placeY;
        boneStates->placeZ = *(int *)&thePlaceZ;
        for (boneIndex = 0; boneIndex < boneTotalHeld; boneIndex++) {
            boneStates[boneIndex].packedAngleX += ReadAngleStep(stream, &bitPosition, shiftCur);
            boneStates[boneIndex].packedAngleY += ReadAngleStep(stream, &bitPosition, shiftCur);
            boneStates[boneIndex].packedAngleZ += ReadAngleStep(stream, &bitPosition, shiftCur);
            if (boneStates[boneIndex].packedAngleX < 0) {
                turnX = boneStates[boneIndex].packedAngleX + 0x1000;
            } else {
                turnX = boneStates[boneIndex].packedAngleX;
            }
            if (boneStates[boneIndex].packedAngleY < 0) {
                turnY = boneStates[boneIndex].packedAngleY + 0x1000;
            } else {
                turnY = boneStates[boneIndex].packedAngleY;
            }
            if (boneStates[boneIndex].packedAngleZ < 0) {
                turnZ = boneStates[boneIndex].packedAngleZ + 0x1000;
            } else {
                turnZ = boneStates[boneIndex].packedAngleZ;
            }
            boneStates[boneIndex].angleX = turnX;
            boneStates[boneIndex].angleY = turnY;
            boneStates[boneIndex].angleZ = turnZ;
        }
    }
    if ((u16)((bitPosition + 7) / 8) >= byteSize) {
        return 0;
    }
    return bitPosition;
}

/* WHAT IT DOES: Reads how far the root of a model moves along one axis from one frame of a
 *      packed animation to the next.
 * HOW: One bit gives the form. A clear bit is followed by a signed number of 7 bits, a set bit
 *      by one of 16 bits. The step takes 8 or 17 bits in all.
 * Entry: the bit stream, the place of the next bit.
 * Exit: the step; the place is moved behind it. */
/* @implements 0x005E7AEB ff7 ReadRootStep */
s16 ReadRootStep(u8 *stream, int *bitPosition)
{
    int bits;
    int bitsAfter;
    s16 value;
    int ownSkip;
    int byteIndex;

    byteIndex = *bitPosition / 8;
    ownSkip = *bitPosition & 7;
    bitsAfter = 7 - ownSkip;
    bits = stream[byteIndex] * 256 | stream[byteIndex + 1];
    if (!(bits & 1 << bitsAfter + 8)) {
        value = (s16)(bits << ownSkip + 1) >> 9;
        *bitPosition += 8;
        return value;
    }
    bits = bits * 256 | stream[byteIndex + 2];
    value = (u32)(bits << ownSkip + 1) >> 8;
    *bitPosition += 17;
    return value;
}

/* WHAT IT DOES: Reads a signed number of a given width from a bit stream.
 * HOW: Takes one bit after the other, the highest bit of a byte first. Two shifts by 32 less
 *      the width carry the sign up.
 * Entry: the bit stream, the place of the next bit, the number of bits.
 * Exit: the number; the place is moved behind it. */
/* @implements 0x005E7BB0 ff7 ReadSignedBits */
int ReadSignedBits(PackedAnimation *stream, int *bitPosition, int width)
{
    int count;
    int value;

    value = 0;
    for (count = 0; count < width; count++) {
        value *= 2;
        if (*(u8 *)((char *)stream + *bitPosition / 8) & 1 << 7 - (*bitPosition & 7)) {
            value++;
        }
        (*bitPosition)++;
    }
    value <<= 32 - width;
    value >>= 32 - width;
    return value;
}

/* WHAT IT DOES: Reads how far a bone turns about one axis from one frame of a packed animation
 *      to the next.
 * HOW: Reads one bit; a clear bit means the value is 0. Otherwise three bits give the form: 0
 *      is minus one, 1 to 6 are values of that many bits moved away from zero by a power of
 *      two, 7 is a value of 12 bits less the shift. Every form is shifted left by the shift.
 * Entry: the bit stream, the place of the next bit, the shift.
 * Exit: the step, 16 bits; the place is moved behind it. */
/* @implements 0x005E7C54 ff7 ReadAngleStep */
s16 ReadAngleStep(PackedAnimation *stream, int *bitPosition, int shift)
{
    int form;
    int value;

    if (!ReadSignedBits(stream, bitPosition, 1)) {
        return 0;
    }
    form = ReadSignedBits(stream, bitPosition, 3) & 7;
    switch ((u32)form) {
    case 0:
        return -1 << shift;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        value = ReadSignedBits(stream, bitPosition, form);
        if (value >= 0) {
            value += 1 << form - 1;
        } else {
            value -= 1 << form - 1;
        }
        return value << shift;
        break;
    case 7:
        value = ReadSignedBits(stream, bitPosition, 12 - shift);
        return value << shift;
        break;
    default:
        return 0;
    }
}

/* WHAT IT DOES: Makes an animation out of a packed one, with all its frames in degrees.
 * HOW: Creates an animation with room for the frames and unpacks frame after frame into it. A
 *      full turn is 4096 in the packed form and 360 here. The first entry of the state is the
 *      root, the others are the bones, so there is one bone less than entries. The turns are
 *      done in the order given by the bytes 1, 0, 2. The height of the root changes its sign
 *      when asked for. The state on the stack has room for fifty entries.
 * Entry: 1 to change the sign of the height, the number of entries (bones and root), the number
 *        of frames, the packed data.
 * Exit: the animation, or 0 when there is no memory. */
/* @implements 0x005E7D54 ff7 UnpackBattleAnimation */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int UnpackBattleAnimation(int flipHeight, int entryCount, int frameCount, PackedAnimation *packed)
{
    float boneTurnX;
    float boneTurnY;
    float boneTurnZ;
    int index;
    float packedAngle;
    float rootX;
    float rootAngleY;
    float oneRootTurnZ;
    int x;
    float thisPlaceY;
    int placeZ;
    int ownFrame;
    int turnOrderKept[1];
    int boneStates[4];
    int stateAngleX;
    int stateAngleY;
    int stateAngleZ;
    int firstPlaceX;
    float stateY;
    int statePlaceZKept;
    int unusedKept[490];
    float theFullTurn;
    int ownFrameTotal;
    int bitPositionHeld;
    int result;

    turnOrderKept[0] = 0;
    *(u8 *)turnOrderKept = 1;
    *(u8 *)((char *)turnOrderKept + 1) = 0;
    *(u8 *)((char *)turnOrderKept + 2) = 2;
    theFullTurn = 4096.0f;
    memset(boneStates, 0, 0x7d0);
    ownFrameTotal = frameCount;
    result = (int)CreateAnimation(ownFrameTotal, entryCount - 1, turnOrderKept[0]);
    if (result) {
        ownFrame = 0;
        bitPositionHeld = 0;
        frameCount = 0;
        do {
            bitPositionHeld = ReadAnimationFrame((AnimationBoneState *)boneStates, entryCount, bitPositionHeld, packed);
            x = firstPlaceX;
            if (flipHeight) {
                thisPlaceY = -stateY;
            } else {
                thisPlaceY = stateY;
            }
            placeZ = statePlaceZKept;
            packedAngle = (float)stateAngleX;
            rootX = packedAngle / theFullTurn * 360.0f;
            packedAngle = (float)stateAngleY;
            rootAngleY = packedAngle / theFullTurn * 360.0f;
            packedAngle = (float)stateAngleZ;
            oneRootTurnZ = packedAngle / theFullTurn * 360.0f;
            SetAnimationRoot(6, ownFrame, (AnimationRoot *)&rootX, result);
            for (index = 0; index < entryCount - 1; index++) {
                packedAngle = (float)*(int *)((char *)&stateAngleX + (index + 1) * 40);
                boneTurnX = packedAngle / theFullTurn * 360.0f;
                packedAngle = (float)*(int *)((char *)&stateAngleY + (index + 1) * 40);
                boneTurnY = packedAngle / theFullTurn * 360.0f;
                packedAngle = (float)*(int *)((char *)&stateAngleZ + (index + 1) * 40);
                boneTurnZ = packedAngle / theFullTurn * 360.0f;
                SetAnimationBone(0, ownFrame, index, (AnimationVector *)&boneTurnX, result);
                SetAnimationBone(1, ownFrame, index, (AnimationVector *)&boneTurnX, result);
                SetAnimationBone(2, ownFrame, index, (AnimationVector *)&boneTurnX, result);
            }
            (*(&frameCount))++;
            ownFrame++;
        } while (bitPositionHeld);
    }
    return result;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Turns one packed animation of a battle file into an animation, by way of a
 *      converted file if asked.
 * HOW: Runs through the packed data once just to count the frames, because the number in the
 *      header is read but not used. Then it unpacks the animation, or writes it to a file of
 *      its own and loads that file. All callers ask for the direct way.
 * Entry: where the number of frames goes, 1 to change the sign of the height, the number of
 *        bones and root, the size of the data, the data, 1 to go by way of a file, the number
 *        of the animation, the name of the battle file.
 * Exit: the animation, or 0; the number of frames is set. */
/* @implements 0x005E7FDA ff7 ConvertPackedAnimation */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int ConvertPackedAnimation(int *frameCount, int flipHeight, int entryCount, int dataSize, u16 *packed, int throughFile, int animationNumber, MemoryBlock *fileName)
{
    int fileSettingsHeld[4];
    int states[500];
    int headerFrames;
    int bitPosition;
    int frames;
    int result;

    result = 0;
    headerFrames = *packed;
    memset(states, 0, 0x7d0);
    bitPosition = 0;
    frames = 0;
    do {
        bitPosition = ReadAnimationFrame((AnimationBoneState *)states, entryCount, bitPosition, (PackedAnimation *)packed);
        (*(&frames))++;
    } while (bitPosition);
    *frameCount = frames;
    if (throughFile) {
        SaveSingleAnimationFile(entryCount, frames, dataSize, packed, animationNumber, (int)fileName);
        InitFileSettings(0, fileSettingsHeld);
        result = LoadSingleAnimationFile(flipHeight, animationNumber, (GraphicsLoadOptions *)fileSettingsHeld, (int)fileName);
    } else {
        result = UnpackBattleAnimation(flipHeight, entryCount, frames, (PackedAnimation *)packed);
    }
    return result;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Test routine that converts the animation in KNIGHT07.AMP and saves it as
 *      KNIGHT12/ANM/IDLE.A. Nothing calls it.
 * HOW: Reads the file, converts it for 42 bones and root, switches the conversion of source
 *      files on while the result is saved and puts the switch back as it was.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005E80C2 ff7 TestAnimationConversion */
void TestAnimationConversion(void)
{
    int oneSavedConversion;
    int theAnimation;
    int entryCount;
    int name;
    int fileSize;
    int frameCount;
    MemoryBlock *fileData;

    name = (int)"KNIGHT07.AMP";
    entryCount = 42;
    fileData = LoadWholeFile(&fileSize, (char *)name);
    if (fileData) {
        theAnimation = ConvertPackedAnimation(&frameCount, 0, entryCount, fileSize, (u16 *)fileData, 0, 0, (MemoryBlock *)name);
        if (theAnimation) {
            oneSavedConversion = GetSourceConversion();
            SetSourceConversion(1);
            SaveAnimation((SkeletonAnimation *)theAnimation, "KNIGHT12/ANM/IDLE.A");
            SetSourceConversion(oneSavedConversion);
            FreeAnimation(theAnimation);
        }
        FreeMemory((int)fileData, "C:\\FF7\\src\\battle\\battle3d\\amptoanm.cpp", 509);
    }
}

/* WHAT IT DOES: Creates the converted file that takes all animations of one model and writes
 *      their number into it.
 * HOW: The file has the name of the model with the extension A and two digits. It starts with
 *      the number of animations.
 * Entry: the number for the extension, the number of animations, the name of the model file.
 * Exit: the open file, or 0. */
/* @implements 0x005E816F ff7 CreateAnimationFile */
int CreateAnimationFile(int fileNumber, int animationCount, MemoryBlock *modelName)
{
    WrittenGameFile *file;
    int countToWrite;
    int path[50];

    MakeAnimationFileName(fileNumber, (int)modelName, (int)path);
    file = (WrittenGameFile *)OpenGameFile(3, path);
    if (file) {
        countToWrite = animationCount;
        WriteGameFile(4, (int)&countToWrite, file);
    }
    return (int)file;
}

/* WHAT IT DOES: Makes the name of a converted animation file.
 * HOW: Gives the name of the model file an extension of the letter A and two digits.
 * Entry: the number, the name of the model file, the place for the result.
 * Exit: the name is written. */
/* @implements 0x005E81DA ff7 MakeAnimationFileName */
void MakeAnimationFileName(int fileNumber, int modelName, int result)
{
    MakeNumberedFileName(65, fileNumber, (void *)modelName, result);
}

/* WHAT IT DOES: Closes a converted animation file.
 * HOW: Hands the file on to the routine that closes files.
 * Entry: the open file.
 * Exit: nothing. */
/* @implements 0x005E81F5 ff7 CloseAnimationFile */
void CloseAnimationFile(int file)
{
    CloseGameFile((void *)file);
}

/* WHAT IT DOES: Adds one packed animation to a converted animation file.
 * HOW: Writes a header of three numbers (bones and root, frames, size of the data) and the data
 *      as it is.
 * Entry: the number of frames, the number of bones and root, the size of the data, the data,
 *        the open file; nothing happens without a file.
 * Exit: nothing. */
/* @implements 0x005E8206 ff7 WritePackedAnimation */
void WritePackedAnimation(int frameCount, int entryCount, int dataSize, u16 *packed, WrittenGameFile *file)
{
    int headerBones;
    int headerFrames;
    int size;

    if (file) {
        headerBones = entryCount;
        headerFrames = frameCount;
        size = dataSize;
        WriteGameFile(12, (int)&headerBones, file);
        WriteGameFile(dataSize, (int)packed, file);
    }
}

/* WHAT IT DOES: Loads all animations of a model from its converted animation file.
 * HOW: Reads the whole file and goes through it: the number of animations, then for each one a
 *      header of three numbers and the packed data, which is unpacked into the table.
 * Entry: 1 to change the sign of the height, the number for the extension, the table for the
 *        animations, the settings for opening files, the name of the model file.
 * Exit: the table holds the animations; it is left alone when there is no file. The table must
 *        be long enough for the number in the file. */
/* @implements 0x005E824E ff7 LoadAnimationFile */
void LoadAnimationFile(int flipHeight, int fileNumber, int *animations, GraphicsLoadOptions *settings, MemoryBlock *modelName)
{
    int index;
    void *reader;
    void *record;
    void *packedNow;
    int length;
    void *fileDataHeld;
    void *count;
    int path[50];

    MakeAnimationFileName(fileNumber, (int)modelName, (int)path);
    fileDataHeld = LoadWholeFileWithSettings(settings, &length, path);
    if (fileDataHeld) {
        reader = fileDataHeld;
        count = reader;
        *(int *)&reader += 4;
        for (index = 0; index < *(int *)count; index++) {
            record = reader;
            *(int *)&reader += 12;
            packedNow = reader;
            animations[index] = UnpackBattleAnimation(flipHeight, *(int *)record, *(int *)((char *)record + 4), (PackedAnimation *)packedNow);
            *(int *)&reader += *(int *)((char *)record + 8);
        }
        FreeMemory((int)fileDataHeld, "C:\\FF7\\src\\battle\\battle3d\\amptoanm.cpp", 595);
    }
}

/* WHAT IT DOES: Loads one animation from a converted file that holds nothing else.
 * HOW: Reads the whole file; behind a header of three numbers (bones and root, frames, size) is
 *      the packed data, which is unpacked.
 * Entry: 1 to change the sign of the height, the number of the animation, the settings for
 *        opening files, the name of the model file.
 * Exit: the animation, or 0. */
/* @implements 0x005E837D ff7 LoadSingleAnimationFile */
int LoadSingleAnimationFile(int flipHeight, int animationNumber, GraphicsLoadOptions *settings, int modelName)
{
    void *thisHeader;
    void *packed;
    int fileSize;
    int animation;
    void *fileData;
    int thisPath[50];

    MakeAnimationFileName(animationNumber, modelName, (int)thisPath);
    animation = 0;
    fileData = LoadWholeFileWithSettings(settings, &fileSize, thisPath);
    if (fileData) {
        thisHeader = fileData;
        packed = fileData;
        *(int *)&packed += 12;
        animation = UnpackBattleAnimation(flipHeight, *(int *)thisHeader, *(int *)((char *)thisHeader + 4), (PackedAnimation *)packed);
        FreeMemory((int)fileData, "C:\\FF7\\src\\battle\\battle3d\\amptoanm.cpp", 624);
    }
    return animation;
}

/* WHAT IT DOES: Writes one packed animation to a converted file of its own.
 * HOW: Makes the name out of the model file and the number of the animation, creates the file
 *      and writes header and data.
 * Entry: the number of bones and root, the number of frames, the size of the data, the data,
 *        the number of the animation, the name of the model file.
 * Exit: the file is written. */
/* @implements 0x005E8446 ff7 SaveSingleAnimationFile */
void SaveSingleAnimationFile(int entryCount, int frameCount, int dataSize, u16 *packed, int animationNumber, int modelName)
{
    int file;
    int path[50];

    MakeAnimationFileName(animationNumber, modelName, (int)path);
    file = (int)OpenGameFile(3, path);
    if (file) {
        WritePackedAnimation(frameCount, entryCount, dataSize, packed, (WrittenGameFile *)file);
        CloseGameFile((void *)file);
    }
}
