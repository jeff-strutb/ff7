#include "game.h"

/* WHAT IT DOES: Works out where a TIM image lies in its texture page of the PlayStation, and
 *      the size of a texture that holds it.
 * HOW: The place in video memory and the bits of a pixel give the page number and the place in
 *      the page; pages are counted 16, 8 or 4 in a row for 4, 8 and 16 bits. The place in the
 *      page is set to 0 again at the end, so only the page number is kept. Width and height go
 *      up to the next power of two.
 * Entry: the image, with its pixel block and bits of a pixel, or 0.
 * Exit: the page number and the two padded sizes are set. */
/* @implements 0x00695400 ff7 WorkOutTimSize */
void WorkOutTimSize(TimImage *tim)
{
    int pixelHeight;
    int textureWidth;
    PsxShortVector *frame;
    int width;
    int textureHeight;

    if (tim) {
        frame = (PsxShortVector *)((int)tim->pixelBlock + 4);
        width = frame->z;
        pixelHeight = frame->height;
        tim->leastU = 0;
        tim->leastV = 0;
        tim->texturePage = 0;
        switch (tim->bitsPerPixel) {
        case 4:
            width *= 4;
            tim->leastU = frame->x % 64;
            tim->leastU *= 4;
            tim->leastV = frame->y % 256;
            tim->texturePage = frame->x / 64;
            tim->texturePage += frame->y / 256 * 16;
            break;
        case 8:
            width *= 2;
            tim->leastU = frame->x % 128;
            tim->leastU *= 2;
            tim->leastV = frame->y % 256;
            tim->texturePage = frame->x / 128;
            tim->texturePage += frame->y / 256 * 8;
            break;
        case 16:
            width = width;
            tim->leastU = frame->x % 256;
            tim->leastU = tim->leastU;
            tim->leastV = frame->y % 256;
            tim->texturePage = frame->x / 256;
            tim->texturePage += frame->y / 256 * 4;
            break;
        case 24:
            width = width * 2 / 3;
        }
        tim->leastU = 0;
        tim->leastV = 0;
        textureWidth = width;
        if (!IsPowerOfTwo(width)) {
            textureWidth = NextPowerOfTwo(width);
        }
        textureHeight = pixelHeight;
        if (!IsPowerOfTwo(pixelHeight)) {
            textureHeight = NextPowerOfTwo(pixelHeight);
        }
        tim->textureWidth = textureWidth;
        tim->textureHeight = textureHeight;
    }
}

/* WHAT IT DOES: Frees a TIM image.
 * HOW: Frees the pixel block, the palette block, the file head and the record.
 * Entry: the image or 0.
 * Exit: nothing. */
/* @implements 0x006956BA ff7 FreeTimImage */
void FreeTimImage(TimImage *timImage)
{
    if (timImage) {
        if (timImage->pixelBlock) {
            FreeMemory(timImage->pixelBlock->pixels, "C:\\lib\\src\\polygon\\tim.cpp", 94);
            FreeMemory((int)timImage->pixelBlock, "C:\\lib\\src\\polygon\\tim.cpp", 95);
        }
        if (timImage->paletteBlock) {
            FreeMemory(timImage->paletteBlock->colours, "C:\\lib\\src\\polygon\\tim.cpp", 100);
            FreeMemory((int)timImage->paletteBlock, "C:\\lib\\src\\polygon\\tim.cpp", 101);
        }
        FreeMemory((int)timImage->header, "C:\\lib\\src\\polygon\\tim.cpp", 104);
        FreeMemory((int)timImage, "C:\\lib\\src\\polygon\\tim.cpp", 105);
    }
}

/* WHAT IT DOES: Reads a TIM image, the picture format of the PlayStation, from a file.
 * HOW: The file must start with 16 and have version 0; anything else is reported. If the flags
 *      say so, the palette block comes first and its length gives the number of palettes, 32
 *      bytes each for 16 colours or 512 for 256. Then the pixel block is read, and width and
 *      height follow from its frame and the bits of a pixel: 4, 8, 16 or 24.
 * Entry: the file settings, the path.
 * Exit: returns the image, or 0 if the file could not be read. */
/* @implements 0x00695761 ff7 ReadTimFile */
TimImage *ReadTimFile(GraphicsLoadOptions *settings, int path)
{
    int thePixelLength;
    int myPaletteBytes;
    GameFile *file;
    int hasFailed;
    TimImage *timRef;
    int message[50];
    TimFileHead *header;

    hasFailed = 1;
    timRef = (TimImage *)AllocateClearedMemory(1, 68, "C:\\lib\\src\\polygon\\tim.cpp", 119);
    if (timRef) {
        timRef->header = (TimFileHead *)AllocateClearedMemory(1, 8, "C:\\lib\\src\\polygon\\tim.cpp", 122);
        header = timRef->header;
        if (header) {
            file = (GameFile *)OpenGameFileWithSettings(settings, (void *)path);
            if (file) {
                if (ReadGameFile(8, (int)timRef->header, file)) {
                    if ((header->idAndVersion & 0xff) == 16) {
                        if (!(header->idAndVersion & 0xff00)) {
                            if (header->formatFlags & 8) {
                                timRef->paletteBlock = (TimPaletteBlock *)AllocateClearedMemory(1, 16, "C:\\lib\\src\\polygon\\tim.cpp", 141);
                                if (timRef->paletteBlock && (ReadGameFile(4, (int)timRef->paletteBlock, file) && ReadGameFile(8, (int)timRef->paletteBlock + 4, file))) {
                                    myPaletteBytes = timRef->paletteBlock->blockLength - 12;
                                    if (myPaletteBytes > 0) {
                                        timRef->paletteBlock->colours = (int)ReadGameFileToNewMemory(myPaletteBytes, 1, file);
                                        if (timRef->paletteBlock->colours) {
                                            switch (*(int *)((char *)timRef->header + 4) & 7) {
                                            case 0:
                                                timRef->paletteCount = myPaletteBytes / 32;
                                                break;
                                            case 1:
                                                timRef->paletteCount = myPaletteBytes / 512;
                                            }
                                            hasFailed = 0;
                                        }
                                    }
                                }
                            } else {
                                hasFailed = 0;
                            }
                            if (!hasFailed) {
                                hasFailed = 1;
                                timRef->pixelBlock = (TimPixelBlock *)AllocateClearedMemory(1, 16, "C:\\lib\\src\\polygon\\tim.cpp", 183);
                                if (timRef->pixelBlock && (ReadGameFile(4, (int)timRef->pixelBlock, file) && ReadGameFile(8, (int)timRef->pixelBlock + 4, file))) {
                                    thePixelLength = timRef->pixelBlock->blockLength - 12;
                                    if (thePixelLength > 0) {
                                        timRef->pixelBlock->pixels = (int)ReadGameFileToNewMemory(thePixelLength, 1, file);
                                        if (timRef->pixelBlock->pixels) {
                                            switch (*(int *)((char *)timRef->header + 4) & 7) {
                                            case 0:
                                                timRef->bitsPerPixel = 4;
                                                timRef->imageWidth = timRef->pixelBlock->frameWidth * 4;
                                                timRef->imageHeight = timRef->pixelBlock->frameHeight;
                                                break;
                                            case 1:
                                                timRef->bitsPerPixel = 8;
                                                timRef->imageWidth = timRef->pixelBlock->frameWidth * 2;
                                                timRef->imageHeight = timRef->pixelBlock->frameHeight;
                                                break;
                                            case 2:
                                                timRef->bitsPerPixel = 16;
                                                timRef->imageWidth = timRef->pixelBlock->frameWidth;
                                                timRef->imageHeight = timRef->pixelBlock->frameHeight;
                                                break;
                                            case 3:
                                                timRef->bitsPerPixel = 24;
                                                timRef->imageWidth = timRef->pixelBlock->frameWidth * 2 / 3;
                                                timRef->imageHeight = timRef->pixelBlock->frameHeight;
                                            }
                                            WorkOutTimSize(timRef);
                                            hasFailed = 0;
                                        }
                                    } else {
                                        hasFailed = 0;
                                    }
                                }
                            }
                        } else {
                            sprintf((int)message, (int)"ERROR: INCORRECT TIM VERSION FOR FILE %s \n", path);
                            LogText((char *)message);
                        }
                    } else {
                        sprintf((int)message, (int)"ERROR: FILE %s IS NOT A TIM FILE \n", path);
                        LogText((char *)message);
                    }
                }
                CloseGameFile(file);
            }
        }
    }
    if (hasFailed) {
        FreeTimImage(timRef);
        timRef = 0;
    }
    return timRef;
}

/* WHAT IT DOES: Loads a TIM image from the default place.
 * HOW: Reads it with cleared file settings.
 * Entry: the path.
 * Exit: returns the image, or 0. */
/* @implements 0x00695C58 ff7 LoadTimImage */
TimImage *LoadTimImage(MemoryBlock *path)
{
    int settings[4];

    InitFileSettings(0, settings);
    return ReadTimFile((GraphicsLoadOptions *)settings, (int)path);
}

/* WHAT IT DOES: Turns the width of a TIM image in words of 16 bits into pixels.
 * HOW: Four pixels a word at 4 bits, two at 8, one at 16, two thirds at 24.
 * Entry: the kind of pixels, 0 to 3; the width in words.
 * Exit: returns the width in pixels, or 0 for another kind. */
/* @implements 0x00695C80 ff7 GetTimPixelWidth */
int GetTimPixelWidth(int pixelKind, int wordWidth)
{
    int width;

    width = 0;
    switch (pixelKind) {
    case 0:
        width = wordWidth * 4;
        break;
    case 1:
        width = wordWidth * 2;
        break;
    case 2:
        width = wordWidth;
        break;
    case 3:
        width = wordWidth * 2 / 3;
    }
    return width;
}

/* WHAT IT DOES: Spreads the four 4 bit pixels of one word over four bytes.
 * HOW: Shifts each group of four bits to a byte of its own, the lowest first.
 * Entry: the word.
 * Exit: returns the four bytes. */
/* @implements 0x00695CE7 ff7 SpreadPixelNibbles */
int SpreadPixelNibbles(int word)
{
    int pixelBytes;

    pixelBytes = word & 0xf | (word & 0xf0) * 16 | (word & 0xf00) * 256 | (word & 0xf000) << 12;
    return pixelBytes;
}

/* WHAT IT DOES: Joins two pixels that stand in a byte each to one byte with 4 bits for each.
 * HOW: Takes the low four bits of both bytes. No place in the program calls it.
 * Entry: the two bytes in one word.
 * Exit: returns the joined byte. */
/* @implements 0x00695D25 ff7 JoinPixelNibbles */
u8 JoinPixelNibbles(u16 pixelPair)
{
    u8 joined;

    joined = pixelPair & 0xf | (pixelPair & 0xf00) >> 4;
    return joined;
}

/* WHAT IT DOES: Makes a texture from a TIM image or from one part of it.
 * HOW: A paletted image gets its colours turned into 32 bits, with alpha set by the colour
 *      word: 0 is clear, a set top bit gives 254, all else 255; black with the top bit set
 *      becomes an almost black that is not clear. If asked for, a clear colour that is not the
 *      first of its palette is swapped to the front and the pixels follow; with several
 *      palettes the pixels follow the last one. Dark colours can be made black. The pixels are
 *      copied by their depth of 4, 8, 16 or 24 bits; with 16 bits only the first pixel of each
 *      row is looked at when clear and see-through pixels are searched. A size that is not a
 *      power of two is padded, and the last pixels and the last row are repeated if the image
 *      asks for it. The debug messages are switched off, but for the list of colours, which a
 *      flag of the image turns on.
 * Entry: left, top, width and height of the part, or sizes of 0 for the whole image; the TIM
 *        image; its name for messages.
 * Exit: returns the texture, or 0. */
/* @implements 0x00695D52 ff7 MakeTextureFromTim */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
TextureImage *MakeTextureFromTim(int left, int top, int width, int height, TimPicture *timPicture, MemoryBlock *imageName)
{
    int curSolidColour;
    int oneSeeThroughColour;
    int flagIndexUsed;
    int ownBiggerPixels;
    int sourceRowHere;
    int thisToRow;
    int paddedWidth;
    int sizeText[50];
    int onePaddedHeight;
    int oneExtraRows;
    int addedColumnsCur;
    u16 rowColourHere;
    int pixelCount;
    u8 *bytePixels;
    int pixelIndexNow;
    s16 *pixelPairsHeld;
    u8 *fourPixelsCur;
    int theGroupIndex;
    int theHeightLeft;
    int widthLeft;
    int oneColourMessage[50];
    DarkenedPaletteColour *paletteEntry;
    int clearMoved;
    int oneHasClear;
    int lastPaletteValue;
    int myPaletteStart;
    MovedPaletteColour *theEntry;
    int oneFirstColour;
    int *thisFrontEntry;
    int paletteLocal;
    int paletteMessageHeld[50];
    u16 timColour;
    int countText[50];
    int firstEntry;
    int *newIndicesUsed;
    int theEntryIndexCur;
    int thisLastEntry;
    int blueBits;
    TextureImage *colourFormatHere;
    int ownHasFailed;
    int wholeImage;
    int at;
    int hasClearColour;
    TimPicturePixels *thePixelBlock;
    TextureImage *newTexture;
    int rowIndex;
    int wordsPerRow;
    int column;
    int wordIndexHere;
    int greenMaskHeld;
    int imageWidth;
    TextureImage *surfacePtr;
    int curImageHeight;
    int hasSeeThroughUsed;
    int *pixel_longs_pointer;
    int redBits;
    int alphaBits;
    int thisRowStart;
    int bitCount;
    int formatBlock[32];

    colourFormatHere = (TextureImage *)formatBlock;
    memset(colourFormatHere, 0, 128);
    if (width > 0 && height > 0) {
        wholeImage = 0;
    } else {
        wholeImage = 1;
    }
    ownHasFailed = 1;
    newTexture = 0;
    if (timPicture) {
        newTexture = NewTextureImage();
        if (newTexture) {
            newIndicesUsed = 0;
            surfacePtr = (TextureImage *)((int)newTexture + 60);
            thePixelBlock = timPicture->pixelBlock;
            bitCount = 16;
            redBits = 31;
            greenMaskHeld = 992;
            blueBits = 0x7c00;
            alphaBits = 0x8000;
            SetPixelFormatMasks(bitCount, redBits, greenMaskHeld, blueBits, alphaBits, colourFormatHere);
            hasClearColour = 0;
            hasSeeThroughUsed = 0;
            *(float *)&newTexture->unknownOrHeight = 0.0f;
            newTexture->hasClearColour = 0.0f;
            *(float *)&newTexture->hasSeeThroughColour = 0.0f;
            newTexture->bitsPerIndex = 4;
            newTexture->paletteIsIndexed = 8;
            newTexture->paletteSize = 0.0f;
            newTexture->coloursPerPalette = 8;
            *(int *)&newTexture->paletteColours = 8;
            *(int *)&newTexture->bitsPerPixel = 32;
            newTexture->frameX = timPicture->pixelBlock->frameX;
            newTexture->frameY = timPicture->pixelBlock->frameY;
            switch (timPicture->header->formatFlags & 7) {
            case 0:
            case 1:
                *(int *)&surfacePtr->bitsPerPixel = 8;
                surfacePtr->bytesPerPixel = 1;
                switch (timPicture->header->formatFlags & 7) {
                case 0:
                    newTexture->paletteLength = 16;
                    newTexture->sourceBits = 4;
                    break;
                case 1:
                    newTexture->paletteLength = 256;
                    newTexture->sourceBits = 8;
                }
                if (newTexture->paletteLength > 0) {
                    newTexture->paletteCount = (int)timPicture->paletteCount;
                }
                surfacePtr->isPaletted = 1;
                surfacePtr->bitsPerIndex = 8;
                surfacePtr->paletteIsIndexed = 0;
                if (timPicture->onePaletteOnly) {
                    *(void **)&surfacePtr->paletteSize = (void *)newTexture->paletteLength;
                } else {
                    *(void **)&surfacePtr->paletteSize = (void *)(newTexture->paletteLength * newTexture->paletteCount);
                }
                surfacePtr->coloursPerPalette = newTexture->paletteLength;
                surfacePtr->paletteColours = (PaletteColour *)AllocateClearedMemory(*(int *)&surfacePtr->paletteSize, 4, "C:\\lib\\src\\polygon\\tim.cpp", 468);
                if (0) {
                    sprintf((int)countText, (int)"%s TOTAL PALETTES %d ENTRIES PER PALETTE %d \n", (int)imageName, newTexture->paletteCount, newTexture->paletteLength);
                    LogText((char *)countText);
                }
                newTexture->paletteX = (void *)timPicture->paletteBlock->x;
                newTexture->paletteY = (void *)timPicture->paletteBlock->y;
                if (timPicture->onePaletteOnly) {
                    firstEntry = timPicture->paletteNumber * surfacePtr->coloursPerPalette;
                    thisLastEntry = firstEntry + surfacePtr->coloursPerPalette;
                } else {
                    firstEntry = 0;
                    thisLastEntry = *(int *)&surfacePtr->paletteSize;
                }
                at = 0;
                for (theEntryIndexCur = firstEntry; theEntryIndexCur < thisLastEntry; theEntryIndexCur++) {
                    timColour = timPicture->paletteBlock->colours[theEntryIndexCur];
                    if (!timColour) {
                        *(int *)((char *)surfacePtr->paletteColours + at * 4) = 0;
                        hasClearColour = 1;
                    } else if (timColour & 0x8000) {
                        if (timColour & ~0x8000) {
                            oneSeeThroughColour = UnpackColour(timColour, colourFormatHere);
                            *(int *)((char *)surfacePtr->paletteColours + at * 4) = oneSeeThroughColour;
                            surfacePtr->paletteColours[at].alpha = 254;
                            if (surfacePtr->paletteColours[at].red < 1 && (surfacePtr->paletteColours[at].green < 1 && surfacePtr->paletteColours[at].blue < 1)) {
                                if (0) {
                                    surfacePtr->paletteColours[at].red = 255;
                                    surfacePtr->paletteColours[at].green = 0;
                                    surfacePtr->paletteColours[at].blue = 0;
                                    surfacePtr->paletteColours[at].alpha = 255;
                                }
                            } else {
                                hasSeeThroughUsed = 1;
                            }
                        } else {
                            surfacePtr->paletteColours[at].red = 1;
                            surfacePtr->paletteColours[at].green = 1;
                            surfacePtr->paletteColours[at].blue = 1;
                            surfacePtr->paletteColours[at].alpha = 255;
                            if (0) {
                                surfacePtr->paletteColours[at].red = 255;
                                surfacePtr->paletteColours[at].green = 0;
                                surfacePtr->paletteColours[at].blue = 0;
                                surfacePtr->paletteColours[at].alpha = 255;
                            }
                        }
                    } else {
                        curSolidColour = UnpackColour(timColour, colourFormatHere);
                        *(int *)((char *)surfacePtr->paletteColours + at * 4) = curSolidColour;
                        surfacePtr->paletteColours[at].alpha = 255;
                        if (0) {
                            if (surfacePtr->paletteColours[at].red < 1 && (surfacePtr->paletteColours[at].green < 1 && surfacePtr->paletteColours[at].blue < 1)) {
                                *(int *)((char *)surfacePtr->paletteColours + at * 4) = 0;
                            }
                        }
                    }
                    if (0) {
                        surfacePtr->paletteColours[at].red = 255;
                        surfacePtr->paletteColours[at].green = 0;
                        surfacePtr->paletteColours[at].blue = 0;
                        surfacePtr->paletteColours[at].alpha = 255;
                    }
                    if (0) {
                        if (!at) {
                            sprintf((int)paletteMessageHeld, (int)"TIM FILE %s \n", (int)imageName);
                            LogText((char *)paletteMessageHeld);
                        }
                        sprintf((int)paletteMessageHeld, (int)"PALETTE INDEX %d RGBA %2X %2X %2X %2X \n", at, surfacePtr->paletteColours[at].red, surfacePtr->paletteColours[at].green, surfacePtr->paletteColours[at].blue, surfacePtr->paletteColours[at].alpha);
                        LogText((char *)paletteMessageHeld);
                    }
                    at++;
                }
            }
            if (hasClearColour && (int)*(void **)&surfacePtr->paletteSize > 0) {
                newIndicesUsed = (int *)AllocateClearedMemory(*(int *)&surfacePtr->paletteSize, 4, "C:\\lib\\src\\polygon\\tim.cpp", 612);
                for (at = 0; at < newTexture->paletteLength; at++) {
                    newIndicesUsed[at] = at;
                }
                if (timPicture->movesClearColour) {
                    if (timPicture->onePaletteOnly) {
                        myPaletteStart = timPicture->paletteNumber;
                        lastPaletteValue = myPaletteStart + 1;
                    } else {
                        myPaletteStart = 0;
                        lastPaletteValue = newTexture->paletteCount;
                    }
                    theEntry = (MovedPaletteColour *)surfacePtr->paletteColours;
                    for (paletteLocal = myPaletteStart; paletteLocal < lastPaletteValue; paletteLocal++) {
                        oneHasClear = 0;
                        clearMoved = 0;
                        thisFrontEntry = (int *)theEntry;
                        oneFirstColour = *thisFrontEntry;
                        for (at = 0; at < newTexture->paletteLength; at++) {
                            newIndicesUsed[at] = at;
                            if (!theEntry->colour) {
                                if (!at) {
                                    if (0) {
                                        *(u8 *)((char *)theEntry + 2) = 255;
                                        *(u8 *)((char *)theEntry + 1) = 0;
                                        *(u8 *)theEntry = 0;
                                        *(u8 *)((char *)theEntry + 3) = 255;
                                    }
                                    oneHasClear = 1;
                                } else {
                                    if (oneHasClear) {
                                        oneHasClear = 1;
                                    } else {
                                        *thisFrontEntry = 0;
                                        theEntry->colour = oneFirstColour;
                                        *newIndicesUsed = at;
                                        if (0) {
                                            LogText("COLOR SWAP \n");
                                        }
                                        oneHasClear = 1;
                                    }
                                    newIndicesUsed[at] = 0;
                                    clearMoved = 1;
                                }
                            }
                            theEntry++;
                        }
                    }
                }
            }
            if ((int)*(void **)&surfacePtr->paletteSize > 0) {
                paletteEntry = (DarkenedPaletteColour *)surfacePtr->paletteColours;
                for (at = 0; at < (int)*(void **)&surfacePtr->paletteSize; at++) {
                    if (timPicture->makeFlags & 0x10000) {
                        if (!at) {
                            sprintf((int)oneColourMessage, (int)"TIM FILE %s \n", (int)imageName);
                            LogText((char *)oneColourMessage);
                        }
                        sprintf((int)oneColourMessage, (int)"P %03d RGBA %2X %2X %2X %2X \n", at, *(u8 *)((char *)paletteEntry + 2), *(u8 *)((char *)paletteEntry + 1), *(u8 *)paletteEntry, *(u8 *)((char *)paletteEntry + 3));
                        LogText((char *)oneColourMessage);
                    }
                    if (timPicture->makeFlags & 1 && (*(u8 *)((char *)paletteEntry + 2) <= timPicture->darkLimitRed && (*(u8 *)((char *)paletteEntry + 1) <= timPicture->darkLimitGreen && *(u8 *)paletteEntry <= timPicture->darkLimitBlue))) {
                        paletteEntry->colour &= ~0xffffff;
                    }
                    paletteEntry++;
                }
            }
            imageWidth = GetTimPixelWidth(timPicture->header->formatFlags & 7, thePixelBlock->frameWidth);
            curImageHeight = thePixelBlock->frameHeight;
            if (wholeImage) {
                surfacePtr->versionOrWidth = imageWidth;
                surfacePtr->unknownOrHeight = curImageHeight;
            } else {
                surfacePtr->versionOrWidth = width;
                surfacePtr->unknownOrHeight = height;
                widthLeft = imageWidth - left;
                theHeightLeft = curImageHeight - top;
                if (width > widthLeft) {
                    surfacePtr->versionOrWidth = widthLeft;
                }
                if (height > theHeightLeft) {
                    surfacePtr->unknownOrHeight = theHeightLeft;
                }
            }
            switch ((u32)(timPicture->header->formatFlags & 7)) {
            case 0:
                newTexture->pixels = (u8 *)AllocateClearedMemory(surfacePtr->versionOrWidth * surfacePtr->unknownOrHeight, 1, "C:\\lib\\src\\polygon\\tim.cpp", 780);
                pixel_longs_pointer = (int *)newTexture->pixels;
                if (pixel_longs_pointer) {
                    wordsPerRow = imageWidth / 4;
                    thisRowStart = top * wordsPerRow + left / 4;
                    at = 0;
                    for (rowIndex = 0; rowIndex < surfacePtr->unknownOrHeight; rowIndex++) {
                        wordIndexHere = thisRowStart;
                        for (column = 0; column < surfacePtr->versionOrWidth; column += 4) {
                            pixel_longs_pointer[at] = SpreadPixelNibbles(thePixelBlock->pixels[wordIndexHere]);
                            if (newIndicesUsed) {
                                fourPixelsCur = (u8 *)(at * 4 + (int)pixel_longs_pointer);
                                for (theGroupIndex = 0; theGroupIndex < 4; theGroupIndex++) {
                                    timNibblePixel = fourPixelsCur[theGroupIndex];
                                    fourPixelsCur[theGroupIndex] = newIndicesUsed[timNibblePixel];
                                }
                            }
                            wordIndexHere++;
                            at++;
                        }
                        thisRowStart += wordsPerRow;
                    }
                }
                break;
            case 1:
                newTexture->pixels = (u8 *)AllocateClearedMemory(surfacePtr->versionOrWidth * surfacePtr->unknownOrHeight, 1, "C:\\lib\\src\\polygon\\tim.cpp", 836);
                pixelPairsHeld = (s16 *)newTexture->pixels;
                if (pixelPairsHeld) {
                    wordsPerRow = imageWidth / 2;
                    thisRowStart = top * wordsPerRow + left / 2;
                    at = 0;
                    for (rowIndex = 0; rowIndex < surfacePtr->unknownOrHeight; rowIndex++) {
                        wordIndexHere = thisRowStart;
                        for (column = 0; column < surfacePtr->versionOrWidth; column += 2) {
                            pixelPairsHeld[at] = thePixelBlock->pixels[wordIndexHere];
                            wordIndexHere++;
                            at++;
                        }
                        thisRowStart += wordsPerRow;
                    }
                }
                if (newIndicesUsed) {
                    bytePixels = newTexture->pixels;
                    pixelCount = surfacePtr->versionOrWidth * surfacePtr->unknownOrHeight;
                    for (pixelIndexNow = 0; pixelIndexNow < pixelCount; pixelIndexNow++) {
                        timBytePixel = bytePixels[pixelIndexNow];
                        bytePixels[pixelIndexNow] = newIndicesUsed[timBytePixel];
                    }
                }
                break;
            case 2:
                newTexture->sourceBits = 16;
                bitCount = 16;
                redBits = 31;
                greenMaskHeld = 992;
                blueBits = 0x7c00;
                alphaBits = 0x8000;
                SetPixelFormatMasks(bitCount, redBits, greenMaskHeld, blueBits, alphaBits, surfacePtr);
                at = 0;
                for (rowIndex = 0; rowIndex < thePixelBlock->frameHeight; rowIndex++) {
                    rowColourHere = thePixelBlock->pixels[at];
                    for (column = 0; column < thePixelBlock->frameWidth; column++) {
                        if (!rowColourHere) {
                            hasClearColour = 1;
                        } else if (rowColourHere & 0x8000) {
                            hasSeeThroughUsed = 1;
                        }
                        at++;
                    }
                }
                newTexture->pixels = (u8 *)DuplicateMemory(surfacePtr->versionOrWidth * surfacePtr->unknownOrHeight * surfacePtr->bytesPerPixel, (int)thePixelBlock->pixels);
                break;
            case 3:
                newTexture->sourceBits = 24;
                bitCount = 24;
                redBits = 255;
                greenMaskHeld = 0xff00;
                blueBits = 0xff0000;
                alphaBits = 0;
                SetPixelFormatMasks(bitCount, redBits, greenMaskHeld, blueBits, alphaBits, surfacePtr);
                newTexture->pixels = (u8 *)DuplicateMemory(surfacePtr->versionOrWidth * surfacePtr->unknownOrHeight * surfacePtr->bytesPerPixel, (int)thePixelBlock->pixels);
            }
            if (newTexture->pixels) {
                if (IsPowerOfTwo(surfacePtr->versionOrWidth) && IsPowerOfTwo(surfacePtr->unknownOrHeight)) {
                    ownHasFailed = 0;
                } else {
                    paddedWidth = surfacePtr->versionOrWidth;
                    if (!IsPowerOfTwo(surfacePtr->versionOrWidth)) {
                        paddedWidth = NextPowerOfTwo(surfacePtr->versionOrWidth);
                        if (0) {
                            sprintf((int)sizeText, (int)"TIM FILE %s: WIDTH %d IS NOT A POWER OF TWO \n", (int)imageName, surfacePtr->versionOrWidth);
                            LogText((char *)sizeText);
                        }
                    }
                    onePaddedHeight = surfacePtr->unknownOrHeight;
                    if (!IsPowerOfTwo(surfacePtr->unknownOrHeight)) {
                        onePaddedHeight = NextPowerOfTwo(surfacePtr->unknownOrHeight);
                        if (0) {
                            sprintf((int)sizeText, (int)"TIM FILE %s: HEIGHT %d IS NOT A POWER OF TWO \n", (int)imageName, surfacePtr->unknownOrHeight);
                            LogText((char *)sizeText);
                        }
                    }
                    addedColumnsCur = paddedWidth - surfacePtr->versionOrWidth;
                    oneExtraRows = onePaddedHeight - surfacePtr->unknownOrHeight;
                    ownBiggerPixels = (int)AllocateClearedMemory(1, paddedWidth * onePaddedHeight * surfacePtr->bytesPerPixel, "C:\\lib\\src\\polygon\\tim.cpp", 994);
                    if (ownBiggerPixels) {
                        thisToRow = ownBiggerPixels;
                        sourceRowHere = (int)newTexture->pixels;
                        for (rowIndex = 0; rowIndex < surfacePtr->unknownOrHeight; rowIndex++) {
                            memcpy((void *)thisToRow, (const void *)sourceRowHere, surfacePtr->versionOrWidth * surfacePtr->bytesPerPixel);
                            *(&sourceRowHere) += surfacePtr->versionOrWidth * surfacePtr->bytesPerPixel;
                            *(&thisToRow) += paddedWidth * surfacePtr->bytesPerPixel;
                        }
                        FreeMemory((int)newTexture->pixels, "C:\\lib\\src\\polygon\\tim.cpp", 0x3f1);
                        if (surfacePtr->bytesPerPixel == 1) {
                            if (timPicture->makeFlags & 2 && addedColumnsCur > 0) {
                                thisToRow = ownBiggerPixels;
                                for (rowIndex = 0; rowIndex < surfacePtr->unknownOrHeight; rowIndex++) {
                                    FillBytes(*(u8 *)((char *)thisToRow + surfacePtr->versionOrWidth - 1), addedColumnsCur * surfacePtr->bytesPerPixel, thisToRow + surfacePtr->versionOrWidth);
                                    *(&thisToRow) += paddedWidth * surfacePtr->bytesPerPixel;
                                }
                            }
                            if (timPicture->makeFlags & 4) {
                                thisToRow = ownBiggerPixels + surfacePtr->unknownOrHeight * paddedWidth * surfacePtr->bytesPerPixel;
                                for (rowIndex = surfacePtr->unknownOrHeight; rowIndex < onePaddedHeight; rowIndex++) {
                                    CopyBytes(surfacePtr->versionOrWidth * surfacePtr->bytesPerPixel, thisToRow, ownBiggerPixels + (surfacePtr->unknownOrHeight - 1) * paddedWidth * surfacePtr->bytesPerPixel);
                                    *(&thisToRow) += paddedWidth * surfacePtr->bytesPerPixel;
                                }
                            }
                        }
                        surfacePtr->versionOrWidth = paddedWidth;
                        surfacePtr->unknownOrHeight = onePaddedHeight;
                        newTexture->pixels = (u8 *)ownBiggerPixels;
                        ownHasFailed = 0;
                    }
                }
                if (hasSeeThroughUsed) {
                    *(int *)&newTexture->paletteSize = 4;
                }
                *(int *)((char *)newTexture + 8) = hasClearColour;
                *(int *)((char *)newTexture + 12) = hasSeeThroughUsed;
                *(int *)((char *)newTexture + 16) = (int)timPicture->texturePage;
                if (0) {
                    if (newTexture->paletteCount > 0) {
                        newTexture->hasPaletteFlags = 1;
                        newTexture->paletteFlags = (int)AllocateClearedMemory(newTexture->paletteCount, 1, "C:\\lib\\src\\polygon\\tim.cpp", 0x433);
                        for (flagIndexUsed = 0; flagIndexUsed < newTexture->paletteCount; flagIndexUsed++) {
                            if (flagIndexUsed & 1) {
                                *(u8 *)((char *)newTexture->paletteFlags + flagIndexUsed) = 1;
                            }
                        }
                    }
                }
            }
            FreeMemory((int)newIndicesUsed, "C:\\lib\\src\\polygon\\tim.cpp", 0x443);
        }
    }
    if (ownHasFailed) {
        ReleaseTextureImage((int)newTexture);
        newTexture = 0;
    }
    return newTexture;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Makes a texture from a whole TIM image.
 * HOW: A test that would take only a part of an image wider than 256 pixels is switched off, so
 *      the whole image is always taken.
 * Entry: the TIM image, its name for messages.
 * Exit: returns the texture, or 0. */
/* @implements 0x00697580 ff7 MakeWholeTimTexture */
TextureImage *MakeWholeTimTexture(TimPicture *tim, int imageName)
{
    int texture;

    if (0) {
        if ((tim->header->formatFlags & 8 && (!(tim->header->formatFlags & 7) && tim->pixelBlock->frameWidth * 4 > 256)) || ((tim->header->formatFlags & 7) == 1 && tim->pixelBlock->frameWidth * 2 > 256)) {
            texture = (int)MakeTextureFromTim(256, 0, 64, 64, tim, (MemoryBlock *)imageName);
            return (TextureImage *)texture;
        }
    }
    texture = (int)MakeTextureFromTim(0, 0, 0, 0, tim, (MemoryBlock *)imageName);
    return (TextureImage *)texture;
}

/* WHAT IT DOES: Frees a set of textures that one image was cut into.
 * HOW: Frees the table and the record, and gives the textures back if asked.
 * Entry: 1 to give the textures back too, the set or 0.
 * Exit: nothing. */
/* @implements 0x00697624 ff7 FreeTextureTiles */
void FreeTextureTiles(int freesTextures, FreedTextureTiles *tiles)
{
    int i;

    if (tiles) {
        if (tiles->textures) {
            if (freesTextures) {
                for (i = 0; i < tiles->textureCount; i++) {
                    ReleaseTextureImage(tiles->textures[i]);
                }
            }
            FreeMemory((int)tiles->textures, "C:\\lib\\src\\polygon\\tim.cpp", 0x477);
        }
        FreeMemory((int)tiles, "C:\\lib\\src\\polygon\\tim.cpp", 0x47a);
    }
}

/* WHAT IT DOES: Makes an empty set for a number of textures.
 * HOW: Allocates the record and a cleared table. The table is not checked.
 * Entry: number of textures.
 * Exit: returns the set, or 0 if the number is not above 0 or there is no memory. */
/* @implements 0x006976A3 ff7 CreateTextureTiles */
TextureTiles *CreateTextureTiles(int tileCount)
{
    TextureTiles *tiles;

    tiles = 0;
    if (tileCount > 0) {
        tiles = (TextureTiles *)AllocateClearedMemory(1, 8, "C:\\lib\\src\\polygon\\tim.cpp", 0x485);
        if (tiles) {
            tiles->textureCount = tileCount;
            tiles->textures = AllocateClearedMemory(tileCount, 4, "C:\\lib\\src\\polygon\\tim.cpp", 0x489);
        }
    }
    return tiles;
}

/* WHAT IT DOES: Cuts a TIM image into tiles of one size and makes a texture of each.
 * HOW: Counts the tiles that cover the image, then makes them row by row. A tile that fails is
 *      left out and the next one takes its place. The count in the set is not lowered then.
 * Entry: width and height of a tile, the TIM image, its name for messages.
 * Exit: returns the set of textures, or 0. */
/* @implements 0x00697700 ff7 CutTimIntoTextures */
TextureTiles *CutTimIntoTextures(int tileWidth, int tileHeight, TimPicture *tim, int imageName)
{
    int theTileIndex;
    int imageHeight;
    int count;
    TimPicturePixels *thisPixelBlock;
    int oneTexture;
    TextureTiles *tileSet;
    int curTop;
    int thisLeft;
    int fullWidth;

    thisPixelBlock = tim->pixelBlock;
    fullWidth = GetTimPixelWidth(tim->header->formatFlags & 7, thisPixelBlock->frameWidth);
    imageHeight = thisPixelBlock->frameHeight;
    count = 0;
    for (curTop = 0; curTop < imageHeight + tileHeight + (-1); curTop += tileHeight) {
        for (thisLeft = 0; thisLeft < fullWidth + tileWidth + (-1); thisLeft += tileWidth) {
            count++;
        }
    }
    tileSet = CreateTextureTiles(count);
    if (tileSet) {
        theTileIndex = 0;
        for (curTop = 0; curTop < imageHeight + tileHeight + (-1); curTop += tileHeight) {
            for (thisLeft = 0; thisLeft < fullWidth + tileWidth + (-1); thisLeft += tileWidth) {
                oneTexture = (int)MakeTextureFromTim(thisLeft, curTop, tileWidth, tileHeight, tim, (MemoryBlock *)imageName);
                if (oneTexture) {
                    *(int *)((char *)tileSet->textures + theTileIndex * 4) = oneTexture;
                    theTileIndex++;
                }
            }
        }
    }
    return tileSet;
}

/* WHAT IT DOES: Writes a TIM image, or one part of it, to a file.
 * HOW: Writes the head and the palette block as they are. The length and frame of the pixel
 *      block are worked out for the part by the bits of a pixel, the place in video memory
 *      stays the same, and the rows are written one by one.
 * Entry: 1 to write only a part; left, top, width and height of the part; the image; the path.
 * Exit: returns 1 if all was written, else 0. */
/* @implements 0x0069783C ff7 SaveTimImage */
int SaveTimImage(int savesPart, int left, int top, int width, int height, SavedTimImage *tim, void *path)
{
    int rowHeld;
    int rowPixelsKept;
    int leftWordsWord;
    int rowBytes;
    int blockPlace;
    s16 myFrameSize[2];
    int pixelBytes;
    int fullRowWordsNow;
    int rowWords;
    int blockLength;
    int paletteBytes;
    WrittenGameFile *fileAt;
    int failed;

    failed = 1;
    if (tim) {
        fileAt = (WrittenGameFile *)OpenGameFile(3, path);
        if (fileAt) {
            if (WriteGameFile(8, (int)tim->header, fileAt)) {
                if (tim->header->formatFlags & 8) {
                    if (tim->paletteBlock && (WriteGameFile(4, (int)tim->paletteBlock, fileAt) && WriteGameFile(8, (int)tim->paletteBlock + 4, fileAt))) {
                        paletteBytes = tim->paletteBlock->blockLength - 12;
                        if (paletteBytes > 0 && WriteGameFile(paletteBytes, tim->paletteBlock->colours, fileAt)) {
                            failed = 0;
                        }
                    }
                } else {
                    failed = 0;
                }
                if (!failed && (failed = 1, tim->pixelBlock)) {
                    *(Block8 *)&blockPlace = *(Block8 *)((char *)tim->pixelBlock + 4);
                    fullRowWordsNow = myFrameSize[0];
                    if (savesPart) {
                        width = width;
                        height = height;
                    } else {
                        left = 0;
                        top = 0;
                        width = tim->imageWidth;
                        height = tim->imageHeight;
                    }
                    switch (tim->header->formatFlags & 7) {
                    case 0:
                        myFrameSize[0] = width / 4;
                        myFrameSize[1] = height;
                        pixelBytes = myFrameSize[0] * myFrameSize[1] * 2;
                        leftWordsWord = left / 4;
                        break;
                    case 1:
                        myFrameSize[0] = width / 2;
                        myFrameSize[1] = height;
                        pixelBytes = myFrameSize[0] * myFrameSize[1] * 2;
                        leftWordsWord = left / 2;
                        break;
                    case 2:
                        myFrameSize[0] = width;
                        myFrameSize[1] = height;
                        pixelBytes = myFrameSize[0] * myFrameSize[1] * 2;
                        leftWordsWord = left;
                        break;
                    case 3:
                        myFrameSize[0] = width * 3 / 2;
                        myFrameSize[1] = height;
                        pixelBytes = myFrameSize[0] * myFrameSize[1] * 2;
                        leftWordsWord = left * 3 / 2;
                    }
                    rowWords = myFrameSize[0];
                    rowBytes = rowWords * 2;
                    blockLength = pixelBytes + 12;
                    if (WriteGameFile(4, (int)&blockLength, fileAt) && (WriteGameFile(8, (int)&blockPlace, fileAt) && tim->pixelBlock->pixels)) {
                        failed = 0;
                        rowPixelsKept = tim->pixelBlock->pixels;
                        rowPixelsKept += top * fullRowWordsNow * 2;
                        rowPixelsKept += leftWordsWord * 2;
                        for (rowHeld = 0; rowHeld < height; rowHeld++) {
                            if (WriteGameFile(rowBytes, rowPixelsKept, fileAt)) {
                            } else {
                                failed = 1;
                                break;
                            }
                            rowPixelsKept += fullRowWordsNow * 2;
                        }
                    }
                }
            }
            CloseGameFile(fileAt);
        }
    }
    return !failed;
}
