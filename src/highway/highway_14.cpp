#include "game.h"

/* WHAT IT DOES: Loads the pictures of the display.
 * HOW: Counts the names up to the first zero, makes a sprite for each and notes the width and
 *      height of its picture. Takes the place of the viewport and its size against a screen 320
 *      wide from the camera.
 * Entry: the file names.
 * Exit: returns this. */
/* @implements 0x0065E030 ff7 Object::MakeHighwayDisplayPictures */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
HighwayPictureLoad *Object::MakeHighwayDisplayPictures(int *names)
{
    int loadOptions[2];
    int converts;
    int spare[6];
    s8 *curFolder;
    int unused[7];
    int inArchive;
    int archive;
    int renames;
    int unused_kept[8];
    int flags;
    int indexKept;
    GraphicsState *stateRef;

    stateRef = GetGraphicsState();
    for (indexKept = 0; names[indexKept]; indexKept++) {
    }
    ((HighwayPictureLoad *)this)->pictureCount = indexKept;
    ((HighwayPictureLoad *)this)->sprites = (int *)AllocSnowboardMemory(((HighwayPictureLoad *)this)->pictureCount * 4);
    ((HighwayPictureLoad *)this)->sizes = (int)AllocSnowboardMemory(((HighwayPictureLoad *)this)->pictureCount * 8);
    for (indexKept = 0; indexKept < ((HighwayPictureLoad *)this)->pictureCount; indexKept++) {
        memset(loadOptions, 0, 116);
        InitBlendLoadOptions(4, (GraphicsLoadOptions *)loadOptions);
        converts = highwayConvertsSource;
        curFolder = highwayDirectory;
        if (highwayUsesArchive) {
            inArchive = 1;
            archive = 8;
            renames = 0;
        }
        flags |= 0x80;
        flags |= 0x800;
        ((HighwayPictureLoad *)this)->sprites[indexKept] = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)loadOptions, (char *)names[indexKept], (SoftwareRenderer *)stateRef->spriteKit);
        if (((HighwayPictureLoad *)this)->sprites[indexKept]) {
            ((HighwayLoadedSize *)((HighwayPictureLoad *)this)->sizes)[indexKept].width = 1.0f / *(float *)((char *)((HighwayPictureLoad *)this)->sprites[indexKept] + 36);
            ((HighwayLoadedSize *)((HighwayPictureLoad *)this)->sizes)[indexKept].height = 1.0f / *(float *)((char *)((HighwayPictureLoad *)this)->sprites[indexKept] + 40);
        }
    }
    ((HighwayPictureLoad *)this)->viewLeft = highwayCamera->viewLeft;
    ((HighwayPictureLoad *)this)->viewTop = highwayCamera->viewTop;
    ((HighwayPictureLoad *)this)->screenScale = highwayCamera->viewWidth / 320.0f;
    return (HighwayPictureLoad *)this;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Frees the pictures of the display.
 * HOW: Frees every sprite, then the two lists.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0065E1E5 ff7 Object::FreeHighwayDisplayPictures */
void Object::FreeHighwayDisplayPictures(void)
{
    int *theSpriteList;
    int sizeList;
    int i;

    for (i = 0; i < ((HighwayPictureFree *)this)->pictureCount; i++) {
        if (((HighwayPictureFree *)this)->sprites[i]) {
            FreeSprite((DrawingList *)((HighwayPictureFree *)this)->sprites[i]);
        }
    }
    sizeList = ((HighwayPictureFree *)this)->sizes;
    FreeSnowboardMemory(sizeList);
    theSpriteList = ((HighwayPictureFree *)this)->sprites;
    FreeSnowboardMemory((int)theSpriteList);
}

/* WHAT IT DOES: Draws a part of a picture of the display.
 * HOW: Adds the corner of the viewport to the place, turns the pixels of the picture into parts
 *      of the whole, writes one shape with four corners and sends it off at once.
 * Entry: the number of the picture; the place and the size on the screen; the place and the
 *        size in the picture; the colour; the depth.
 * Exit: nothing. */
/* @implements 0x0065E25E ff7 Object::DrawHighwayPicturePart */
void Object::DrawHighwayPicturePart(int pictureNumber, float left, float top, float width, float height, float pictureLeft, float pictureTop, float pictureWidth, float pictureHeight, int colourArg, float depth)
{
    ScreenVertex *bottomRight;
    ScreenVertex *theTopRight;
    ScreenVertex *bottomLeft;
    ScreenVertex *topLeftUsed;
    DrawingList *picture;

    picture = (DrawingList *)((HighwayPartPictures *)this)->sprites[pictureNumber];
    left += ((HighwayPartPictures *)this)->viewLeft;
    top += ((HighwayPartPictures *)this)->viewTop;
    pictureLeft *= picture->texelWidth;
    pictureTop *= picture->texelHeight;
    pictureWidth *= picture->texelWidth;
    pictureHeight *= picture->texelHeight;
    if (ReserveSpritePrimitives(1, picture)) {
        topLeftUsed = picture->currentVertices;
        *(int *)&topLeftUsed->x = *(int *)&left;
        *(int *)&topLeftUsed->y = *(int *)&top;
        topLeftUsed->z = *(int *)&depth;
        topLeftUsed->rhw = 0x3f800000;
        topLeftUsed->colour = colourArg;
        topLeftUsed->specular = -0x1000000;
        topLeftUsed->u = *(int *)&pictureLeft;
        topLeftUsed->v = *(int *)&pictureTop;
        bottomLeft = picture->currentVertices + 1;
        *(int *)&bottomLeft->x = *(int *)&left;
        bottomLeft->y = top + height;
        bottomLeft->z = *(int *)&depth;
        bottomLeft->rhw = 0x3f800000;
        bottomLeft->colour = colourArg;
        bottomLeft->specular = -0x1000000;
        bottomLeft->u = *(int *)&pictureLeft;
        *(float *)&bottomLeft->v = pictureTop + pictureHeight;
        theTopRight = picture->currentVertices + 2;
        theTopRight->x = left + width;
        *(int *)&theTopRight->y = *(int *)&top;
        theTopRight->z = *(int *)&depth;
        theTopRight->rhw = 0x3f800000;
        theTopRight->colour = colourArg;
        theTopRight->specular = -0x1000000;
        *(float *)&theTopRight->u = pictureLeft + pictureWidth;
        theTopRight->v = *(int *)&pictureTop;
        bottomRight = picture->currentVertices + 3;
        bottomRight->x = left + width;
        bottomRight->y = top + height;
        bottomRight->z = *(int *)&depth;
        bottomRight->rhw = 0x3f800000;
        bottomRight->colour = colourArg;
        bottomRight->specular = -0x1000000;
        *(float *)&bottomRight->u = pictureLeft + pictureWidth;
        *(float *)&bottomRight->v = pictureTop + pictureHeight;
        DrawSpriteBlocks(picture, GetGraphicsState());
        ForgetSpriteBlocks(picture);
    }
}

/* WHAT IT DOES: Draws a whole picture of the display in the middle of the screen.
 * HOW: The pictures have twice as many pixels as a screen 320 wide, so the scale is halved. The
 *      picture is moved from the middle by the step given and stops one pixel short of its
 *      edges.
 * Entry: the number of the picture; the depth; the step to the right and down, in pixels of the
 *        picture.
 * Exit: nothing. */
/* @implements 0x0065E461 ff7 Object::DrawHighwayCentredPicture */
void Object::DrawHighwayCentredPicture(int pictureNumber, int depth, float stepRight, float stepDown)
{
    ScreenVertex *myBottomRight;
    ScreenVertex *thisTopRight;
    ScreenVertex *bottomLeftUsed;
    ScreenVertex *firstCorner;
    DrawingList *spriteNow;
    float halfHeight;
    int firstU;
    int firstV;
    float rightU;
    float bottomV;
    float halfWidth;
    float curTop;
    float thisLeft;
    float heightNow;
    float width;
    HighwayDrawnSize *pictureSizeHeld;
    int white;
    float scale;

    spriteNow = (DrawingList *)((HighwayCentredPictures *)this)->sprites[pictureNumber];
    pictureSizeHeld = (HighwayDrawnSize *)(((HighwayCentredPictures *)this)->sizes + pictureNumber * 8);
    scale = ((HighwayCentredPictures *)this)->screenScale / 2.0f;
    halfWidth = highwayCamera->viewWidth / 2.0f;
    halfHeight = highwayCamera->viewHeight / 2.0f;
    width = pictureSizeHeld->width * scale;
    heightNow = pictureSizeHeld->height * scale;
    thisLeft = ((HighwayCentredPictures *)this)->viewLeft + halfWidth - width / 2.0f + stepRight * scale;
    curTop = ((HighwayCentredPictures *)this)->viewTop + halfHeight - heightNow / 2.0f + stepDown * scale;
    firstU = *(int *)((char *)spriteNow + 36);
    firstV = *(int *)((char *)spriteNow + 40);
    rightU = 1.0f - spriteNow->texelWidth;
    bottomV = 1.0f - spriteNow->texelHeight;
    white = -1;
    if (ReserveSpritePrimitives(1, spriteNow)) {
        firstCorner = spriteNow->currentVertices;
        firstCorner->x = thisLeft;
        firstCorner->y = curTop;
        firstCorner->z = depth;
        firstCorner->rhw = 0x3f800000;
        firstCorner->colour = white;
        firstCorner->specular = -0x1000000;
        firstCorner->u = firstU;
        firstCorner->v = firstV;
        bottomLeftUsed = spriteNow->currentVertices + 1;
        *(int *)&bottomLeftUsed->x = *(int *)&thisLeft;
        bottomLeftUsed->y = curTop + heightNow;
        bottomLeftUsed->z = depth;
        bottomLeftUsed->rhw = 0x3f800000;
        bottomLeftUsed->colour = white;
        bottomLeftUsed->specular = -0x1000000;
        bottomLeftUsed->u = firstU;
        bottomLeftUsed->v = *(int *)&bottomV;
        thisTopRight = spriteNow->currentVertices + 2;
        thisTopRight->x = thisLeft + width;
        *(int *)&thisTopRight->y = *(int *)&curTop;
        thisTopRight->z = depth;
        thisTopRight->rhw = 0x3f800000;
        thisTopRight->colour = white;
        thisTopRight->specular = -0x1000000;
        thisTopRight->u = *(int *)&rightU;
        thisTopRight->v = firstV;
        myBottomRight = spriteNow->currentVertices + 3;
        myBottomRight->x = thisLeft + width;
        myBottomRight->y = curTop + heightNow;
        myBottomRight->z = depth;
        myBottomRight->rhw = 0x3f800000;
        myBottomRight->colour = white;
        myBottomRight->specular = -0x1000000;
        myBottomRight->u = *(int *)&rightU;
        myBottomRight->v = *(int *)&bottomV;
        DrawSpriteBlocks(spriteNow, GetGraphicsState());
        ForgetSpriteBlocks(spriteNow);
    }
}
