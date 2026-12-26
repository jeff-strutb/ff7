/* @flags /Od /Ob1 */
#include "game.h"

/* A colour made from the number a model holds. */
struct ModelColour {
    int value;

    ModelColour(int colour);
};

/* The part of the drawer that fades a colour with its depth. */
struct Fader {
    int FadeWithDepth(ModelColour colour, float depth, int mode);
};

/* A model's colour with red and blue changed over, as the screen wants it. */
inline u32 SwapColour(u32 c)
{
    return (c & 0xff0000) >> 16 | 0xff000000 | c & 0xff00 | (c & 0xff) << 16;
}

/* WHAT IT DOES: Loads the models of the snowboard game and their pictures.
 * HOW: Reads the model file, then the pictures, and keeps how large the picture on the screen
 *      is, measured against 640 by 480.
 * Entry: the name of the model file and a value that is handed on and not used.
 * Exit: returns 1, or 0 when something is missing. */
/* @implements 0x00727C60 ff7 Object::LoadSlopeModels */
u8 Object::LoadSlopeModels(void *fileName, int choice)
{
    GraphicsState *graphics;

    if (!this->ReadTmdFile(fileName)) {
        return 0;
    }
    if (!this->LoadTmdPictures(choice)) {
        return 0;
    }
    graphics = GetGraphicsState();
    ((ModelsScale *)this)->scaleX = (float)graphics->viewportWidth / 640.0f;
    ((ModelsScale *)this)->scaleY = (float)graphics->viewportHeight / 480.0f;
    return 1;
}

/* WHAT IT DOES: Frees the pictures and the models of the snowboard game.
 * HOW: First the pictures, then the file.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00727CD5 ff7 Object::FreeSlopeModels */
void Object::FreeSlopeModels(void)
{
    this->FreeTmdPictures();
    this->FreeTmdFile();
}

/* WHAT IT DOES: Clears up when the object with the models of the snowboard game is thrown away.
 * HOW: Only calls FreeSlopeModels.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00727CF0 ff7 Object::EndSlopeModels */
void Object::EndSlopeModels(void)
{
    this->FreeSlopeModels();
}

/* WHAT IT DOES: Reads a model file in the PSX format TMD from the archive of the snowboard
 *      game.
 * HOW: Offsets in the file count from the end of its head of 12 bytes; they are turned into
 *      addresses, and the top bit of the flags marks that this is done. A file with that bit
 *      set already is refused. When reading fails the memory is given back with free itself,
 *      without the check that the rest of the game uses.
 * Entry: the name of the file.
 * Exit: returns 1, or 0 when it fails. */
/* @implements 0x00727D03 ff7 Object::ReadTmdFile */
u8 Object::ReadTmdFile(void *fileName)
{
    TmdPartOffsets *part;
    int count;
    TmdHead *head;
    MemoryBlock *fileData;
    int size;
    void *fileAt;
    u32 address;

    fileAt = (void *)FindArchiveFile((char *)fileName, 10);
    if (!fileAt) {
        return 0;
    }
    size = GetArchiveFileSize(fileAt, 10);
    fileData = AllocateMemory(size, "C:\\FF7\\snobo\\tmd.cpp", 266);
    if (!fileData) {
        return 0;
    }
    if (!ReadArchiveFile(fileAt, 10, (int)fileData, size)) {
        free((int)fileData);
        return 0;
    }
    ((ModelsFileState *)this)->modelFile = (int)fileData;
    address = ((ModelsFileState *)this)->modelFile;
    if (((ModelsFileState *)this)->modelFile) {
        head = (TmdHead *)address;
        ((ModelsFileState *)this)->partCount = head->partCount;
        if (head->flags & ~0x7fffffff) {
            return 0;
        }
        address += 12;
        part = (TmdPartOffsets *)address;
        address >>= 2;
        for (count = head->partCount; count--; *(int *)&part += 28) {
            part->cornerAddress += address * 4;
            part->normalAddress += address * 4;
            part->faceAddress += address * 4;
        }
        head->flags |= ~0x7fffffff;
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Frees the memory of the model file.
 * HOW: Clears the pointer afterwards.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00727E64 ff7 Object::FreeTmdFile */
void Object::FreeTmdFile(void)
{
    FreeMemory(((ModelsFileOwner *)this)->modelFile, "C:\\FF7\\snobo\\tmd.cpp", 322);
    ((ModelsFileOwner *)this)->modelFile = 0;
}

/* WHAT IT DOES: Unpacks data that was packed by leaving out what is repeated.
 * HOW: The first word is the packed size. A byte of flags stands before each eight pieces: a
 *      set bit is one plain byte, a clear one is two bytes that give a place in the last 4096
 *      bytes and a length from 3 to 18. Places before the beginning count as 0. This is the
 *      format of the game's LZS files.
 * Entry: the packed data and where the unpacked data goes.
 * Exit: nothing. */
/* @implements 0x00727E92 ff7 Object::UnpackSlopeData */
void Object::UnpackSlopeData(u8 *packed, u8 *unpacked)
{
    u32 copyEnd;
    u8 *begin;
    int place;
    u32 thisSourceEnd;
    int length;
    int bits;
    int flags;
    u8 *curCopyFrom;

    bits = 0;
    flags = bits;
    thisSourceEnd = (int)packed + *(int *)packed + 4;
    packed += 4;
    begin = unpacked;
    while (1) {
        if (!bits) {
            bits = 8;
            if ((int)packed >= thisSourceEnd) {
                break;
            }
            flags = *packed;
            packed++;
        }
        if (flags & 1) {
            if ((int)packed >= thisSourceEnd) {
                break;
            }
            *unpacked = *packed;
            unpacked++;
            packed++;
        } else {
            if ((int)packed >= thisSourceEnd) {
                break;
            }
            place = *packed;
            packed++;
            length = *packed;
            packed++;
            place |= (length & 0xf0) * 16;
            copyEnd = (int)unpacked + (length & 0xf) + 3;
            curCopyFrom = (u8 *)((int)unpacked - ((int)unpacked - (int)begin - (place - 0xfee) & 0xfff));
            while ((u32)curCopyFrom < (int)begin) {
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
        flags >>= 1;
        bits--;
    }
}

/* WHAT IT DOES: Loads the sixteen pictures of the models and makes their drawing lists.
 * HOW: The table of pictures still says where each one lay in the memory of the PSX; from that
 *      the page and the place on the page are worked out, so that the faces can find their
 *      picture. Widths are given in words of that memory and are turned into pixels. The four
 *      pictures of balloons, 12 to 15, get one bit more. At last a list without a picture is
 *      made for the parts one can see through.
 * Entry: a value that is not used.
 * Exit: returns 1, or 0 when a picture is missing. */
/* @implements 0x00728012 ff7 Object::LoadTmdPictures */
u8 Object::LoadTmdPictures(int choice)
{
    int theWidthShift;
    int myExtraFlags;
    int index;
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    for (index = 0; index < 16; index++) {
        theWidthShift = 2 - slopePictures[index].depthMode;
        slopePictures[index].number = index;
        slopePictures[index].pageColumn = slopePictures[index].memoryX >> 6 & 0xf;
        slopePictures[index].pageRow = slopePictures[index].memoryY >> 8 & 1;
        slopePictures[index].inPageX = slopePictures[index].memoryX - slopePictures[index].pageColumn * 64;
        slopePictures[index].inPageY = slopePictures[index].memoryY - slopePictures[index].pageRow * 256;
        *(int *)((char *)slopePictures + index * 76 + 60) = slopePictures[index].inPageX << theWidthShift;
        *(int *)((char *)slopePictures + index * 76 + 64) = slopePictures[index].inPageY;
        *(int *)((char *)slopePictures + index * 76 + 68) = slopePictures[index].memoryWidth << theWidthShift;
        *(int *)((char *)slopePictures + index * 76 + 72) = slopePictures[index].memoryHeight;
        if (index >= 12 && index <= 15) {
            myExtraFlags = 0x1000000;
        } else {
            myExtraFlags = 0;
        }
        slopePictures[index].list = this->LoadTmdPicture(slopePictures[index].kind, slopePictures[index].blendMode, slopePictures[index].fileName, myExtraFlags);
        if (!slopePictures[index].list) {
            return 0;
        }
    }
    ((ModelsListMaker *)this)->translucentList = this->LoadTmdPicture(2, 0, 0, 0x4000);
    return 1;
}

/* WHAT IT DOES: Makes a drawing list for the models, with a picture when a name is given.
 * HOW: Takes the picture from the open archive number 10. Mode 4 mixes nothing with what lies
 *      behind; any other mode is set in the options once more. With bit 0x1000000 two more bits
 *      are set in the options.
 * Entry: the kind of primitive, the way of mixing, the name of the picture or 0, and bits for
 *        loading.
 * Exit: returns the list, or 0. */
/* @implements 0x007281EE ff7 Object::LoadTmdPicture */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int Object::LoadTmdPicture(int kind, int blendMode, int fileName, int extraFlags)
{
    int optionsUsed[2];
    int convertsWord;
    int curUnused[6];
    void *folder;
    int ownNotUsed[7];
    int thisFromArchive;
    int archiveNumberKept;
    int thisNameRoutine;
    int spareUsed[2];
    int picture_bits;
    int notUsed[5];
    int imageFlagsWord;
    GraphicsState *graphics;
    int list;

    graphics = GetGraphicsState();
    list = 0;
    memset(optionsUsed, 0, 116);
    InitBlendLoadOptions(blendMode, (GraphicsLoadOptions *)optionsUsed);
    folder = GetSnowboardPath();
    if (blendMode != 4) {
        SetLoadBlendMode(blendMode, (GraphicsLoadOptions *)optionsUsed);
    }
    convertsWord = 0;
    thisFromArchive = 1;
    archiveNumberKept = 10;
    thisNameRoutine = 0;
    imageFlagsWord |= extraFlags;
    if (extraFlags & 0x1000000) {
        picture_bits |= 1;
        picture_bits |= 2;
    }
    list = (int)CreateSprite(1, kind, (GraphicsLoadOptions *)optionsUsed, (char *)fileName, (SoftwareRenderer *)graphics->spriteKit);
    return list;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Frees the drawing lists of the models and their pictures.
 * HOW: Clears each pointer after its list is freed.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007282B4 ff7 Object::FreeTmdPictures */
void Object::FreeTmdPictures(void)
{
    int index;

    FreeSprite((DrawingList *)((ModelsListOwner *)this)->translucentList);
    ((ModelsListOwner *)this)->translucentList = 0;
    for (index = 0; index < 16; index++) {
        FreeSprite((DrawingList *)slopePictures[index].list);
        slopePictures[index].list = 0;
    }
}

/* WHAT IT DOES: Draws one part of a model file with one of four ways of colouring.
 * HOW: Projects the corners of the part, at most 84 of them, into the scratch memory and hands
 *      the faces on. Way 0 draws plain faces, way 1 plain faces that grow dark in the distance,
 *      way 2 faces with pictures and way 3 faces one can see through. A number that is not in
 *      the file is left out.
 * Entry: the matrix, the number of the part, the way of colouring and a value for that way.
 * Exit: nothing. */
/* @implements 0x00728319 ff7 Object::DrawTmdPart */
void Object::DrawTmdPart(int matrix, int partNumber, int drawWay, int shade)
{
    float ownPointX;
    float pointY;
    float z;
    int cornerCount;
    TmdCorner *curCorners;
    int i;
    EffectScratchWork *work;
    TmdPart *thePart;

    if (partNumber < 0 || partNumber >= ((ModelsPartSource *)this)->partCount) {
    } else {
        work = (EffectScratchWork *)GetScratchpad(0);
        thePart = (TmdPart *)(((ModelsPartSource *)this)->modelFile + partNumber * 28 + 12);
        curCorners = thePart->corners;
        cornerCount = thePart->cornerCount;
        ((Object *)snowboard->slopeDrawer)->SetSlopeMatrix(matrix);
        for (i = 0; i < cornerCount && i < 84; i++) {
            ownPointX = (float)curCorners[i].x;
            pointY = (float)curCorners[i].y;
            z = (float)curCorners[i].z;
            ((Object *)snowboard->slopeDrawer)->ProjectSlopePoint((int)&ownPointX, (int)work + i * 16 + 16);
        }
        switch (drawWay) {
        case 0:
            this->DrawPlainFaces(thePart->faces, thePart->faceCount, shade);
            break;
        case 1:
            this->DrawFadedFaces(thePart->faces, thePart->faceCount, shade);
            break;
        case 2:
            this->DrawPictureFaces((TmdPictureFace *)thePart->faces, thePart->faceCount, shade);
            break;
        case 3:
            this->DrawTranslucentFaces(thePart->faces, thePart->faceCount, shade);
        }
    }
}

/* WHAT IT DOES: Draws the plain faces of a model, each corner with a colour of its own.
 * HOW: Changes red and blue over and hands the three corners and colours to the drawer.
 * Entry: this = the model; faces = the faces; faceCount = how many; shade = not used
 * Exit: nothing. */
/* @implements 0x00728496 ff7 Object::DrawPlainFaces */
void Object::DrawPlainFaces(TmdPlainFace *faces, int faceCount, int shade)
{
    int index;
    int curCornerA;
    int curCornerC;
    int curCornerB;
    int colourA;
    int theColourC;
    int theColourB;
    EffectScratchWork *work;

    work = (EffectScratchWork *)GetScratchpad(0);
    for (index = 0; index < faceCount; index++, faces++) {
        curCornerA = faces->firstCorner;
        curCornerC = faces->thirdCorner;
        curCornerB = faces->secondCorner;
        colourA = SwapColour(faces->firstColour);
        theColourC = SwapColour(faces->thirdColour);
        theColourB = SwapColour(faces->secondColour);
        ((Object *)snowboard->slopeDrawer)->DrawSlopeTriangleFrom((int)work + curCornerA * 16 + 16, (int)work + curCornerC * 16 + 16, (int)work + curCornerB * 16 + 16, colourA, theColourC, theColourB);
    }
}

/* WHAT IT DOES: Draws the plain faces of a model, darker the further away they are.
 * HOW: FadeWithDepth works out the colour of each corner from its depth.
 * Entry: this = the model; faces = the faces; faceCount = how many; shade = handed on to
 *        FadeWithDepth
 * Exit: nothing. */
/* @implements 0x007285E9 ff7 Object::DrawFadedFaces */
void Object::DrawFadedFaces(TmdPlainFace *faces, int faceCount, int shade)
{
    int j;
    int colours[3];
    int i;
    int cornerNumbers[3];
    int curFaded[3];
    EffectScratchWork *work;

    work = (EffectScratchWork *)GetScratchpad(0);
    for (i = 0; i < faceCount; i++, faces++) {
        cornerNumbers[0] = faces->firstCorner;
        cornerNumbers[1] = faces->thirdCorner;
        cornerNumbers[2] = faces->secondCorner;
        colours[0] = faces->firstColour;
        colours[1] = faces->thirdColour;
        colours[2] = faces->secondColour;
        for (j = 0; j < 3; j++) {
            curFaded[j] = ((Fader *)this)->FadeWithDepth(colours[j], *(float *)((int)work + cornerNumbers[j] * 16 + 24), shade);
        }
        ((Object *)snowboard->slopeDrawer)->DrawSlopeTriangleFrom((int)work + cornerNumbers[0] * 16 + 16, (int)work + cornerNumbers[1] * 16 + 16, (int)work + cornerNumbers[2] * 16 + 16, curFaded[0], curFaded[1], curFaded[2]);
    }
}

/* WHAT IT DOES: Draws the faces of a model so that one can see through them.
 * HOW: Changes red and blue over and lowers the fourth part of the colour: to 14 of 255 when
 *      isFaint is set, else to 95. The corners are divided by their depth and written into the
 *      list for parts one can see through.
 * Entry: this = the model; faces = the faces; faceCount = how many; isFaint = 1 to make them
 *        faint and put them right at the front
 * Exit: three corners are written for each face when there is room */
/* @implements 0x00728706 ff7 Object::DrawTranslucentFaces */
void Object::DrawTranslucentFaces(TmdPlainFace *faces, int faceCount, int isFaint)
{
    TranslucentVertex *vertexNow;
    int screenX;
    int screenYValue;
    int myScreenZ;
    int reciprocal;
    int curJ;
    int index;
    int curCornerA;
    int numberC;
    int curCornerB;
    int colourA;
    int theColourC;
    int theColourB;
    EffectScratchWork *work;

    work = (EffectScratchWork *)GetScratchpad(0);
    for (index = 0; index < faceCount; index++, faces++) {
        curCornerA = faces->firstCorner;
        numberC = faces->thirdCorner;
        curCornerB = faces->secondCorner;
        if (isFaint) {
            colourA = SwapColour(faces->firstColour) & 0xeffffff;
            theColourC = SwapColour(faces->thirdColour) & 0xeffffff;
            theColourB = SwapColour(faces->secondColour) & 0xeffffff;
        } else {
            colourA = SwapColour(faces->firstColour) & 0x5fffffff;
            theColourC = SwapColour(faces->thirdColour) & 0x5fffffff;
            theColourB = SwapColour(faces->secondColour) & 0x5fffffff;
        }
        if (ReserveSpritePrimitives(1, ((ModelsTranslucentSource *)this)->translucentList)) {
            for (curJ = 0; curJ < 3; curJ++) {
                ((Object *)snowboard->slopeDrawer)->DivideByDepth((int)work + *(int *)((char *)&curCornerA + curJ * 4) * 16 + 16, (int)&screenX);
                if (isFaint) {
                    myScreenZ = 0;
                }
                vertexNow = (TranslucentVertex *)((int)((ModelsTranslucentSource *)this)->translucentList->currentVertices + curJ * 32);
                vertexNow->x = screenX;
                vertexNow->y = screenYValue;
                vertexNow->z = myScreenZ;
                vertexNow->rhw = reciprocal;
                vertexNow->colour = *(int *)((char *)&colourA + curJ * 4);
            }
        }
    }
}

/* WHAT IT DOES: Makes a colour darker the further away it is.
 * HOW: The full colour stands at depth 0 and black at 4096. Red and blue change places on the
 *      way. The colour is read byte by byte from its place on the stack; the strength is kept
 *      behind the three finished bytes.
 * Entry: the colour, the depth and a value that is not used.
 * Exit: returns the colour, with its upper byte at 255. */
/* @implements 0x00728993 ff7 Object::FadeWithDepth */
int Object::FadeWithDepth(u8 colour, float depth, int shade)
{
    u8 faded[8];

    if (depth < 0.0f) {
        *(int *)((char *)faded + 4) = 0x3f800000;
    } else if (depth > 4096.0f) {
        *(int *)((char *)faded + 4) = 0;
    } else {
        *(float *)((char *)faded + 4) = 1.0f - (depth - 0.0f) * 0.00024414062f;
    }
    faded[0] = (int)((float)colour * *(float *)((char *)faded + 4));
    faded[1] = (int)((float)(*(int *)((char *)&colour + 1) & 0xff) * *(float *)((char *)faded + 4));
    faded[2] = (int)((float)(*(int *)((char *)&colour + 2) & 0xff) * *(float *)((char *)faded + 4));
    return faded[0] << 16 | ~0xffffff | faded[1] * 256 | faded[2];
}

/* WHAT IT DOES: Finds the picture page that a face with a picture belongs to.
 * HOW: The answer is kept in the face with bit 0x8000 set, so the search is done once. The
 *      three fields of the page word must agree and the place in the picture must be inside the
 *      window of the page.
 * Entry: this = the model; face = the face
 * Exit: returns the entry of the table of pictures, or 0 */
/* @implements 0x00728A62 ff7 Object::FindFacePicture */
FoundPicture *Object::FindFacePicture(TmdPictureFace *face)
{
    u16 pageWidth;
    u16 textureY;
    u16 textureX;
    u16 pageLeft;
    u16 pageHeightNow;
    u16 pageTopNow;
    int thePageRow;
    int pageColumnUsed;
    int colourModeHere;
    int theI;
    u16 pageWord;

    pageWord = face->pageWord;
    if ((pageWord & 0x8000) == 0x8000) {
        return (FoundPicture *)&slopePictures[pageWord & 0x7fff];
    }
    for (theI = 0; theI < 16; theI++) {
        colourModeHere = pageWord >> 7 & 3;
        pageColumnUsed = pageWord & 0xf;
        thePageRow = pageWord >> 4 & 1;
        if (colourModeHere == slopePictures[theI].depthMode && pageColumnUsed == slopePictures[theI].pageColumn && thePageRow == slopePictures[theI].pageRow) {
            textureX = face->firstTexture & 0xff;
            textureY = face->firstTexture >> 8 & 0xff;
            pageLeft = slopePictures[theI].left;
            pageTopNow = slopePictures[theI].top;
            pageWidth = slopePictures[theI].width;
            pageHeightNow = slopePictures[theI].height;
            if (textureX >= pageLeft && textureX < pageLeft + pageWidth && textureY >= pageTopNow && textureY < pageTopNow + pageHeightNow) {
                face->pageWord = theI | 0x8000;
                return (FoundPicture *)&slopePictures[theI];
            }
        }
    }
    return 0;
}

/* WHAT IT DOES: Turns a place in the memory of the PSX into a place in a picture, from 0 to 1.
 * HOW: For the balloons only the corners of the picture count: a place at the left or upper
 *      edge of a frame gives 0, any other 1. For all others it is the place inside the page
 *      divided by its size. At the Gold Saucer picture 10 is turned over from left to right.
 * Entry: where the answer goes, the place with x in the lower byte, and the picture.
 * Exit: returns answer. */
/* @implements 0x00728C33 ff7 Object::GetTexturePlace */
int Object::GetTexturePlace(int answer, u16 place, FoundPicture *picture)
{
    int thisCornerNumber;
    u8 y;
    u8 x;
    float u;
    float resultV;

    x = place & 0xff;
    y = place >> 8 & 0xff;
    if (picture->number >= 12 && picture->number <= 15) {
        thisCornerNumber = 0;
        if (x && (x == 159 || (x + 1) % 40)) {
            thisCornerNumber += 2;
        }
        if (y % 128) {
            thisCornerNumber++;
        }
        *(Block8 *)&u = *(Block8 *)((char *)balloonCorners + thisCornerNumber * 8);
        *(Block8 *)answer = *(Block8 *)&u;
        return answer;
    }
    u = (float)(x - picture->left) / (float)picture->width;
    resultV = (float)(y - picture->top) / (float)picture->height;
    if (!snowboardInStory && picture->number == 10) {
        u = 1.0f - u;
    }
    *(Block8 *)answer = *(Block8 *)&u;
    return answer;
}

/* WHAT IT DOES: Draws the faces of a model that have a picture.
 * HOW: Finds the picture of each face and the place of its corners in it, divides the corners
 *      by their depth and writes them into the list of the picture. For the balloons the value
 *      handed in chooses one of the four pictures in its upper four bits and one of five
 *      colours in its lower ones. The colour stays for the faces after it.
 * Entry: this = the model; faces = the faces; faceCount = how many; balloonLook = picture and
 *        colour of a balloon
 * Exit: three corners are written for each face, and the picture is marked as used */
/* @implements 0x00728D79 ff7 Object::DrawPictureFaces */
void Object::DrawPictureFaces(TmdPictureFace *faces, int faceCount, int balloonLook)
{
    int curAnswerB[2];
    int answerC[2];
    int answerA[2];
    PictureVertex *vertex;
    int screenXHeld;
    int screenYKept;
    int ownScreenZ;
    int rhw;
    int cornerValue;
    FoundPicture *pictureCur;
    DrawingList *list;
    int thisIndex;
    int numberA;
    int thisCornerC;
    int cornerB;
    int colour_kept;
    int theTextureUA;
    int textureVAHere;
    int textureUCHere;
    int textureVC;
    int thisTextureUB;
    int textureVBValue;
    EffectScratchWork *ownWork;
    int specularUsed;

    specularUsed = -1;
    colour_kept = -1;
    ownWork = (EffectScratchWork *)GetScratchpad(0);
    for (thisIndex = 0; thisIndex < faceCount; thisIndex++, faces++) {
        pictureCur = this->FindFacePicture(faces);
        if (pictureCur) {
            list = pictureCur->list;
            numberA = faces->firstCorner;
            thisCornerC = faces->thirdCorner;
            cornerB = faces->secondCorner;
            *(Block8 *)&theTextureUA = *(Block8 *)this->GetTexturePlace((int)answerA, faces->firstTexture, pictureCur);
            *(Block8 *)&textureUCHere = *(Block8 *)this->GetTexturePlace((int)answerC, faces->thirdTexture, pictureCur);
            *(Block8 *)&thisTextureUB = *(Block8 *)this->GetTexturePlace((int)curAnswerB, faces->secondTexture, pictureCur);
            if (!pictureCur->blendMode) {
                *(int *)&pictureCur += (balloonLook >> 4 & 0xf) * 76;
                list = pictureCur->list;
                colour_kept = balloonColours[balloonLook & 0xf];
            }
            pictureCur->isUsed = 1;
            if (ReserveSpritePrimitives(1, list)) {
                for (cornerValue = 0; cornerValue < 3; cornerValue++) {
                    ((Object *)snowboard->slopeDrawer)->DivideByDepth((int)ownWork + *(int *)((char *)&numberA + cornerValue * 4) * 16 + 16, (int)&screenXHeld);
                    vertex = (PictureVertex *)((int)list->currentVertices + cornerValue * 32);
                    vertex->x = screenXHeld;
                    vertex->y = screenYKept;
                    vertex->z = ownScreenZ;
                    vertex->rhw = rhw;
                    vertex->colour = colour_kept;
                    vertex->specular = specularUsed;
                    vertex->u = *(int *)((char *)&theTextureUA + cornerValue * 8);
                    vertex->v = *(int *)((char *)&textureVAHere + cornerValue * 8);
                }
            }
        }
    }
}

/* WHAT IT DOES: Sends the triangles of the models gathered so far to the screen.
 * HOW: First what the drawer of the slope has gathered, then each of the sixteen pictures that
 *      was used. Pictures that are mixed with what lies behind are drawn in pass 1 with render
 *      feature 2 off. The parts one can see through come last.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00728F7B ff7 Object::FlushTmdLists */
void Object::FlushTmdLists(void)
{
    int index;
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    ((Object *)snowboard->slopeDrawer)->FlushSlopeLists();
    for (index = 0; index < 16; index++) {
        if (slopePictures[index].isUsed) {
            if (slopePictures[index].blendMode != 4) {
                StartDrawPass(1, graphics);
                SetRenderFeature(2, 0, graphics);
                DrawSpriteBlocks((DrawingList *)slopePictures[index].list, graphics);
                ForgetSpriteBlocks((DrawingList *)slopePictures[index].list);
                StartDrawPass(0, graphics);
                SetRenderFeature(2, 1, graphics);
            } else {
                DrawSpriteBlocks((DrawingList *)slopePictures[index].list, graphics);
                ForgetSpriteBlocks((DrawingList *)slopePictures[index].list);
            }
            slopePictures[index].isUsed = 0;
        }
    }
    StartDrawPass(1, graphics);
    DrawSpriteBlocks(((ModelsFlushSource *)this)->translucentList, graphics);
    ForgetSpriteBlocks(((ModelsFlushSource *)this)->translucentList);
    StartDrawPass(0, graphics);
}

/* WHAT IT DOES: Draws the snow the rider throws up behind him.
 * HOW: Shows only when he touches the ground, or has left it for at most two frames, and is
 *      faster than 127; pieces marked with 0x10, or in the story ground with bit 4 in its kind,
 *      have none. A square of 128 by 128, measured on 640 by 480, stands 36 above his place on
 *      the screen and goes through four pictures. Its brightness is meant to follow the speed,
 *      but an or with 255 keeps it at the full value.
 * Entry: the movement of the rider, and 1 to let the picture go on.
 * Exit: nothing. */
/* @implements 0x007290CB ff7 Object::DrawSnowSpray */
void Object::DrawSnowSpray(SprayRider *rider, int moves)
{
    ScreenVertex *theCornerD;
    ScreenVertex *topRightHere;
    ScreenVertex *bottomLeftHere;
    ScreenVertex *cornerANow;
    SprayFrame *texture;
    float halfHeight;
    int pointX;
    int pointYHeld;
    int pointZKept;
    float halfWidthKept;
    SprayFrame *firstFrameHeld;
    int secondFrame;
    int oneThirdFrame;
    int oneFourthFrame;
    int curPlaceX;
    int placeYWord;
    int placeZ;
    s16 brightness;
    int ownColour;
    int matrixRoom[12];
    int theShiftX;
    int thisShiftY;
    int curShiftZ;
    int unused;
    u8 greyValue;
    float thisScreenX;
    float screenY;
    int unusedNow;
    int ownReciprocal;
    int specularUsed;

    specularUsed = -1;
    ownColour = -1;
    firstFrameHeld = (SprayFrame *)firstSprayFrame;
    secondFrame = (int)secondSprayFrame;
    oneThirdFrame = (int)thirdSprayFrame;
    oneFourthFrame = (int)fourthSprayFrame;
    if (!snowboard->drawsFrame || (rider->airFrames > 2 || rider->speed < 128)) {
    } else {
        if (!snowboardInStory) {
            if (snowboard->coursePart->pieceFlags[snowboard->pieceInPart] & 0x10) {
                return;
            }
        } else if (snowboard->groundKind & 4) {
            return;
        }
        pointX = 0;
        pointYHeld = 0;
        pointZKept = 0;
        MakeIdentityMatrix((Matrix4 *)matrixRoom);
        GetRiderPlace((FloatVector *)&curPlaceX);
        theShiftX = curPlaceX;
        thisShiftY = placeYWord;
        curShiftZ = placeZ;
        ((Object *)snowboard->slopeDrawer)->SetSlopeMatrix((int)matrixRoom);
        ((Object *)snowboard->slopeDrawer)->ProjectSlopePointToScreen((int)&pointX, (int)&thisScreenX);
        brightness = rider->speed >> 3 | 0xff;
        greyValue = brightness * 255 / 255;
        ownColour = greyValue << 16 | ~0xffffff | greyValue * 256 | greyValue;
        if (moves) {
            sprayFrameCount++;
        }
        texture = (SprayFrame *)*(int *)((char *)&firstFrameHeld + (sprayFrameCount >> 1 & 3) * 4);
        screenY -= 36.0f * ((SprayScale *)this)->scaleY;
        halfWidthKept = 64.0f * ((SprayScale *)this)->scaleX;
        halfHeight = 64.0f * ((SprayScale *)this)->scaleY;
        if (ReserveSpritePrimitives(1, smokePictureList)) {
            cornerANow = smokePictureList->currentVertices;
            cornerANow->x = thisScreenX - halfWidthKept;
            cornerANow->y = screenY - halfHeight;
            cornerANow->z = 0;
            cornerANow->rhw = ownReciprocal;
            cornerANow->colour = ownColour;
            cornerANow->specular = specularUsed;
            cornerANow->u = texture->topLeftU;
            cornerANow->v = texture->topLeftV;
            bottomLeftHere = smokePictureList->currentVertices + 1;
            bottomLeftHere->x = thisScreenX - halfWidthKept;
            bottomLeftHere->y = screenY + halfHeight;
            bottomLeftHere->z = 0;
            bottomLeftHere->rhw = ownReciprocal;
            bottomLeftHere->colour = ownColour;
            bottomLeftHere->specular = specularUsed;
            bottomLeftHere->u = texture->bottomLeftU;
            bottomLeftHere->v = texture->bottomLeftV;
            topRightHere = smokePictureList->currentVertices + 2;
            topRightHere->x = thisScreenX + halfWidthKept;
            topRightHere->y = screenY - halfHeight;
            topRightHere->z = 0;
            topRightHere->rhw = ownReciprocal;
            topRightHere->colour = ownColour;
            topRightHere->specular = specularUsed;
            topRightHere->u = texture->topRightU;
            topRightHere->v = texture->topRightV;
            theCornerD = smokePictureList->currentVertices + 3;
            theCornerD->x = thisScreenX + halfWidthKept;
            theCornerD->y = screenY + halfHeight;
            theCornerD->z = 0;
            theCornerD->rhw = ownReciprocal;
            theCornerD->colour = ownColour;
            theCornerD->specular = specularUsed;
            theCornerD->u = texture->bottomRightU;
            theCornerD->v = texture->bottomRightV;
            smokePictureUsed = 1;
        }
    }
}
