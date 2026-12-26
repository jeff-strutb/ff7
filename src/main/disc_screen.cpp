#include "game.h"

/* WHAT IT DOES: Sets the black sheet that fades the game over screen in and out.
 * HOW: Fills one shape over the whole picture with black of the given strength.
 * Entry: how strong the black is, 0 to 255.
 * Exit: nothing. */
/* @implements 0x00404E00 ff7 FillGameOverFadeSheet */
void FillGameOverFadeSheet(u8 blackness)
{
    ScreenVertex *bottomRight;
    ScreenVertex *theTopRight;
    ScreenVertex *bottomLeft;
    ScreenVertex *upperLeft;
    int depth;
    int thisColourBytes[1];

    *(u8 *)thisColourBytes = 0;
    *(u8 *)((char *)thisColourBytes + 1) = thisColourBytes[0];
    *(u8 *)((char *)thisColourBytes + 2) = *(u8 *)((char *)thisColourBytes + 1);
    *(u8 *)((char *)thisColourBytes + 3) = blackness;
    depth = 0;
    if (ReserveSpritePrimitives(1, gameOverFadeSheet)) {
        upperLeft = gameOverFadeSheet->currentVertices;
        upperLeft->x = (float)gameOverLeft;
        upperLeft->y = (float)gameOverTop;
        *(int *)((char *)upperLeft + 8) = depth;
        *(float *)&upperLeft->rhw = 1.0f;
        *(int *)((char *)upperLeft + 16) = thisColourBytes[0];
        *(float *)&upperLeft->specular = -1.7014118e+38f;
        bottomLeft = gameOverFadeSheet->currentVertices + 1;
        bottomLeft->x = (float)gameOverLeft;
        bottomLeft->y = (float)gameOverTop + (float)gameOverHeight;
        bottomLeft->z = depth;
        bottomLeft->rhw = 0x3f800000;
        bottomLeft->colour = thisColourBytes[0];
        bottomLeft->specular = -0x1000000;
        theTopRight = gameOverFadeSheet->currentVertices + 2;
        theTopRight->x = (float)gameOverLeft + (float)gameOverWidth;
        theTopRight->y = (float)gameOverTop;
        theTopRight->z = depth;
        theTopRight->rhw = 0x3f800000;
        theTopRight->colour = thisColourBytes[0];
        theTopRight->specular = -0x1000000;
        bottomRight = gameOverFadeSheet->currentVertices + 3;
        bottomRight->x = (float)gameOverLeft + (float)gameOverWidth;
        bottomRight->y = (float)gameOverTop + (float)gameOverHeight;
        bottomRight->z = depth;
        bottomRight->rhw = 0x3f800000;
        bottomRight->colour = thisColourBytes[0];
        bottomRight->specular = -0x1000000;
    }
}

/* WHAT IT DOES: Places the game over picture on a screen of 320 by 240.
 * HOW: Two textures stand side by side, 256 and 32 wide and 216 high, from 16, 12 on.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00404F83 ff7 FillGameOverSmall */
void FillGameOverSmall(void)
{
    ScreenVertex *rightPartBottomRightPointer;
    ScreenVertex *rightPartTopRightPointer;
    ScreenVertex *rightPartLowerLeft;
    ScreenVertex *rightPartTopLeftUsed;
    SmallGameOverBottomRight *leftPartBottomRightUsed;
    SmallGameOverTopRight *leftPartUpperRight;
    SmallGameOverBottomLeft *leftPartBottomLeftHere;
    SmallGameOverTopLeft *theLeftPartTopLeft;
    float heightInTexture;
    float textureRight;
    float textureTop;
    float textureLeft;
    int depth;

    textureLeft = 0.0f;
    textureTop = 0.0f;
    textureRight = 1.0f;
    heightInTexture = 0.84375f;
    depth = 0x3c23d70a;
    if (ReserveSpritePrimitives(1, (DrawingList *)gameOverSmallLeft[0])) {
        theLeftPartTopLeft = (SmallGameOverTopLeft *)*(int *)((char *)gameOverSmallLeft[0] + 112);
        theLeftPartTopLeft->x = 16.0f;
        theLeftPartTopLeft->y = 12.0f;
        *(int *)((char *)theLeftPartTopLeft + 8) = depth;
        theLeftPartTopLeft->rhw = 1.0f;
        theLeftPartTopLeft->colour = 0x80ffffff;
        theLeftPartTopLeft->specular = -1.7014118e+38f;
        theLeftPartTopLeft->u = textureLeft;
        theLeftPartTopLeft->v = textureTop;
        leftPartBottomLeftHere = (SmallGameOverBottomLeft *)(*(int *)((char *)gameOverSmallLeft[0] + 112) + 32);
        leftPartBottomLeftHere->x = 0x41800000;
        leftPartBottomLeftHere->y = 0x43640000;
        leftPartBottomLeftHere->z = depth;
        leftPartBottomLeftHere->rhw = 0x3f800000;
        leftPartBottomLeftHere->colour = -0x7f000001;
        leftPartBottomLeftHere->specular = -0x1000000;
        leftPartBottomLeftHere->u = *(int *)&textureLeft;
        leftPartBottomLeftHere->v = textureTop + heightInTexture;
        leftPartUpperRight = (SmallGameOverTopRight *)(*(int *)((char *)gameOverSmallLeft[0] + 112) + 64);
        leftPartUpperRight->x = 0x43880000;
        leftPartUpperRight->y = 0x41400000;
        leftPartUpperRight->z = depth;
        leftPartUpperRight->rhw = 0x3f800000;
        leftPartUpperRight->colour = -0x7f000001;
        leftPartUpperRight->specular = -0x1000000;
        leftPartUpperRight->u = textureLeft + textureRight;
        leftPartUpperRight->v = *(int *)&textureTop;
        leftPartBottomRightUsed = (SmallGameOverBottomRight *)(*(int *)((char *)gameOverSmallLeft[0] + 112) + 96);
        leftPartBottomRightUsed->x = 0x43880000;
        leftPartBottomRightUsed->y = 0x43640000;
        leftPartBottomRightUsed->z = depth;
        leftPartBottomRightUsed->rhw = 0x3f800000;
        leftPartBottomRightUsed->colour = -0x7f000001;
        leftPartBottomRightUsed->specular = -0x1000000;
        leftPartBottomRightUsed->u = textureLeft + textureRight;
        leftPartBottomRightUsed->v = textureTop + heightInTexture;
    }
    if (ReserveSpritePrimitives(1, gameOverSmallRight)) {
        rightPartTopLeftUsed = gameOverSmallRight->currentVertices;
        *(int *)&rightPartTopLeftUsed->x = 0x43880000;
        *(int *)&rightPartTopLeftUsed->y = 0x41400000;
        rightPartTopLeftUsed->z = depth;
        rightPartTopLeftUsed->rhw = 0x3f800000;
        rightPartTopLeftUsed->colour = -0x7f000001;
        rightPartTopLeftUsed->specular = -0x1000000;
        rightPartTopLeftUsed->u = *(int *)&textureLeft;
        rightPartTopLeftUsed->v = *(int *)&textureTop;
        rightPartLowerLeft = gameOverSmallRight->currentVertices + 1;
        *(int *)&rightPartLowerLeft->x = 0x43880000;
        *(int *)&rightPartLowerLeft->y = 0x43640000;
        rightPartLowerLeft->z = depth;
        rightPartLowerLeft->rhw = 0x3f800000;
        rightPartLowerLeft->colour = -0x7f000001;
        rightPartLowerLeft->specular = -0x1000000;
        rightPartLowerLeft->u = *(int *)&textureLeft;
        *(float *)&rightPartLowerLeft->v = textureTop + heightInTexture;
        rightPartTopRightPointer = gameOverSmallRight->currentVertices + 2;
        *(int *)&rightPartTopRightPointer->x = 0x43980000;
        *(int *)&rightPartTopRightPointer->y = 0x41400000;
        rightPartTopRightPointer->z = depth;
        rightPartTopRightPointer->rhw = 0x3f800000;
        rightPartTopRightPointer->colour = -0x7f000001;
        rightPartTopRightPointer->specular = -0x1000000;
        *(float *)&rightPartTopRightPointer->u = textureLeft + textureRight;
        rightPartTopRightPointer->v = *(int *)&textureTop;
        rightPartBottomRightPointer = gameOverSmallRight->currentVertices + 3;
        *(int *)&rightPartBottomRightPointer->x = 0x43980000;
        *(int *)&rightPartBottomRightPointer->y = 0x43640000;
        rightPartBottomRightPointer->z = depth;
        rightPartBottomRightPointer->rhw = 0x3f800000;
        rightPartBottomRightPointer->colour = -0x7f000001;
        rightPartBottomRightPointer->specular = -0x1000000;
        *(float *)&rightPartBottomRightPointer->u = textureLeft + textureRight;
        *(float *)&rightPartBottomRightPointer->v = textureTop + heightInTexture;
    }
}

/* WHAT IT DOES: Places the game over picture in the middle of a screen of 640 by 480, at the
 *      small size.
 * HOW: The same shapes as on the small screen, 160 further right and 120 further down.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x004052C8 ff7 FillGameOverCentred */
void FillGameOverCentred(void)
{
    ScreenVertex *rightPartBottomRightPointer;
    ScreenVertex *rightPartTopRightPointer;
    ScreenVertex *rightPartLowerLeft;
    ScreenVertex *rightPartTopLeftUsed;
    CentredGameOverBottomRight *leftPartBottomRightUsed;
    CentredGameOverTopRight *leftPartUpperRight;
    CentredGameOverBottomLeft *leftPartBottomLeftHere;
    CentredGameOverTopLeft *theLeftPartTopLeft;
    float heightInTexture;
    float textureRight;
    float textureTop;
    float textureLeft;
    int depth;

    textureLeft = 0.0f;
    textureTop = 0.0f;
    textureRight = 1.0f;
    heightInTexture = 0.84375f;
    depth = 0x3c23d70a;
    if (ReserveSpritePrimitives(1, (DrawingList *)gameOverSmallLeft[0])) {
        theLeftPartTopLeft = (CentredGameOverTopLeft *)*(int *)((char *)gameOverSmallLeft[0] + 112);
        theLeftPartTopLeft->x = 176.0f;
        theLeftPartTopLeft->y = 132.0f;
        *(int *)((char *)theLeftPartTopLeft + 8) = depth;
        theLeftPartTopLeft->rhw = 1.0f;
        theLeftPartTopLeft->colour = 0x80ffffff;
        theLeftPartTopLeft->specular = -1.7014118e+38f;
        theLeftPartTopLeft->u = textureLeft;
        theLeftPartTopLeft->v = textureTop;
        leftPartBottomLeftHere = (CentredGameOverBottomLeft *)(*(int *)((char *)gameOverSmallLeft[0] + 112) + 32);
        leftPartBottomLeftHere->x = 0x43300000;
        leftPartBottomLeftHere->y = 0x43ae0000;
        leftPartBottomLeftHere->z = depth;
        leftPartBottomLeftHere->rhw = 0x3f800000;
        leftPartBottomLeftHere->colour = -0x7f000001;
        leftPartBottomLeftHere->specular = -0x1000000;
        leftPartBottomLeftHere->u = *(int *)&textureLeft;
        leftPartBottomLeftHere->v = textureTop + heightInTexture;
        leftPartUpperRight = (CentredGameOverTopRight *)(*(int *)((char *)gameOverSmallLeft[0] + 112) + 64);
        leftPartUpperRight->x = 0x43d80000;
        leftPartUpperRight->y = 0x43040000;
        leftPartUpperRight->z = depth;
        leftPartUpperRight->rhw = 0x3f800000;
        leftPartUpperRight->colour = -0x7f000001;
        leftPartUpperRight->specular = -0x1000000;
        leftPartUpperRight->u = textureLeft + textureRight;
        leftPartUpperRight->v = *(int *)&textureTop;
        leftPartBottomRightUsed = (CentredGameOverBottomRight *)(*(int *)((char *)gameOverSmallLeft[0] + 112) + 96);
        leftPartBottomRightUsed->x = 0x43d80000;
        leftPartBottomRightUsed->y = 0x43ae0000;
        leftPartBottomRightUsed->z = depth;
        leftPartBottomRightUsed->rhw = 0x3f800000;
        leftPartBottomRightUsed->colour = -0x7f000001;
        leftPartBottomRightUsed->specular = -0x1000000;
        leftPartBottomRightUsed->u = textureLeft + textureRight;
        leftPartBottomRightUsed->v = textureTop + heightInTexture;
    }
    if (ReserveSpritePrimitives(1, gameOverSmallRight)) {
        rightPartTopLeftUsed = gameOverSmallRight->currentVertices;
        *(int *)&rightPartTopLeftUsed->x = 0x43d80000;
        *(int *)&rightPartTopLeftUsed->y = 0x43040000;
        rightPartTopLeftUsed->z = depth;
        rightPartTopLeftUsed->rhw = 0x3f800000;
        rightPartTopLeftUsed->colour = -0x7f000001;
        rightPartTopLeftUsed->specular = -0x1000000;
        rightPartTopLeftUsed->u = *(int *)&textureLeft;
        rightPartTopLeftUsed->v = *(int *)&textureTop;
        rightPartLowerLeft = gameOverSmallRight->currentVertices + 1;
        *(int *)&rightPartLowerLeft->x = 0x43d80000;
        *(int *)&rightPartLowerLeft->y = 0x43ae0000;
        rightPartLowerLeft->z = depth;
        rightPartLowerLeft->rhw = 0x3f800000;
        rightPartLowerLeft->colour = -0x7f000001;
        rightPartLowerLeft->specular = -0x1000000;
        rightPartLowerLeft->u = *(int *)&textureLeft;
        *(float *)&rightPartLowerLeft->v = textureTop + heightInTexture;
        rightPartTopRightPointer = gameOverSmallRight->currentVertices + 2;
        *(int *)&rightPartTopRightPointer->x = 0x43e80000;
        *(int *)&rightPartTopRightPointer->y = 0x43040000;
        rightPartTopRightPointer->z = depth;
        rightPartTopRightPointer->rhw = 0x3f800000;
        rightPartTopRightPointer->colour = -0x7f000001;
        rightPartTopRightPointer->specular = -0x1000000;
        *(float *)&rightPartTopRightPointer->u = textureLeft + textureRight;
        rightPartTopRightPointer->v = *(int *)&textureTop;
        rightPartBottomRightPointer = gameOverSmallRight->currentVertices + 3;
        *(int *)&rightPartBottomRightPointer->x = 0x43e80000;
        *(int *)&rightPartBottomRightPointer->y = 0x43ae0000;
        rightPartBottomRightPointer->z = depth;
        rightPartBottomRightPointer->rhw = 0x3f800000;
        rightPartBottomRightPointer->colour = -0x7f000001;
        rightPartBottomRightPointer->specular = -0x1000000;
        *(float *)&rightPartBottomRightPointer->u = textureLeft + textureRight;
        *(float *)&rightPartBottomRightPointer->v = textureTop + heightInTexture;
    }
}

/* WHAT IT DOES: Places the game over picture on a screen of 640 by 480.
 * HOW: Six textures in three columns and two rows make the picture, 576 by 432 from 32, 24 on.
 *      The columns are 256, 256 and 64 wide, the rows 256 and 176 high.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0040560D ff7 FillGameOverLarge */
void FillGameOverLarge(void)
{
    ScreenVertex *bottomThreeBottomRightHere;
    ScreenVertex *bottomThreeTopRight;
    ScreenVertex *bottomThreeBottomLeft;
    ScreenVertex *bottomThreeTopLeft;
    ScreenVertex *bottomTwoLowerRight;
    ScreenVertex *bottomTwoUpperRight;
    ScreenVertex *bottomTwoBottomLeftNow;
    ScreenVertex *bottomTwoTopLeftUsed;
    ScreenVertex *theBottomOneBottomRight;
    ScreenVertex *bottomOneTopRight;
    ScreenVertex *thisBottomOneBottomLeft;
    ScreenVertex *bottomOneUpperLeft;
    ScreenVertex *topThreeBottomRightUsed;
    ScreenVertex *topThreeUpperRight;
    ScreenVertex *topThreeBottomLeft;
    ScreenVertex *topThreeTopLeftKept;
    ScreenVertex *topTwoBottomRight;
    ScreenVertex *myTopTwoTopRight;
    ScreenVertex *curTopTwoLowerLeft;
    ScreenVertex *topTwoUpperLeft;
    ScreenVertex *top_one_bottom_right;
    ScreenVertex *topOneTopRight;
    ScreenVertex *thisTopOneBottomLeft;
    LargeGameOverTopLeft *theTopOneUpperLeft;
    float textureBottomValue;
    float widthInTextureKept;
    float topV;
    float leftUCur;
    int depthValue;
    int curPictureTop;
    int leftEdgeNow;

    curPictureTop = 24;
    leftEdgeNow = 32;
    leftUCur = 0.0f;
    topV = 0.0f;
    widthInTextureKept = 1.0f;
    textureBottomValue = 1.0f;
    depthValue = 0x3c23d70a;
    if (ReserveSpritePrimitives(1, (DrawingList *)gameOverTopLeft[0])) {
        theTopOneUpperLeft = (LargeGameOverTopLeft *)*(int *)((char *)gameOverTopLeft[0] + 112);
        theTopOneUpperLeft->x = (float)leftEdgeNow;
        theTopOneUpperLeft->y = (float)curPictureTop;
        *(int *)((char *)theTopOneUpperLeft + 8) = depthValue;
        theTopOneUpperLeft->rhw = 1.0f;
        theTopOneUpperLeft->colour = 0x80ffffff;
        theTopOneUpperLeft->specular = -1.7014118e+38f;
        theTopOneUpperLeft->u = leftUCur;
        theTopOneUpperLeft->v = topV;
        thisTopOneBottomLeft = (ScreenVertex *)(*(int *)((char *)gameOverTopLeft[0] + 112) + 32);
        thisTopOneBottomLeft->x = (float)leftEdgeNow;
        thisTopOneBottomLeft->y = (float)curPictureTop + 256.0f;
        thisTopOneBottomLeft->z = depthValue;
        thisTopOneBottomLeft->rhw = 0x3f800000;
        thisTopOneBottomLeft->colour = -0x7f000001;
        thisTopOneBottomLeft->specular = -0x1000000;
        thisTopOneBottomLeft->u = *(int *)&leftUCur;
        *(float *)&thisTopOneBottomLeft->v = topV + textureBottomValue;
        topOneTopRight = (ScreenVertex *)(*(int *)((char *)gameOverTopLeft[0] + 112) + 64);
        topOneTopRight->x = (float)leftEdgeNow + 256.0f;
        topOneTopRight->y = (float)curPictureTop;
        topOneTopRight->z = depthValue;
        topOneTopRight->rhw = 0x3f800000;
        topOneTopRight->colour = -0x7f000001;
        topOneTopRight->specular = -0x1000000;
        *(float *)&topOneTopRight->u = leftUCur + widthInTextureKept;
        topOneTopRight->v = *(int *)&topV;
        top_one_bottom_right = (ScreenVertex *)(*(int *)((char *)gameOverTopLeft[0] + 112) + 96);
        top_one_bottom_right->x = (float)leftEdgeNow + 256.0f;
        top_one_bottom_right->y = (float)curPictureTop + 256.0f;
        top_one_bottom_right->z = depthValue;
        top_one_bottom_right->rhw = 0x3f800000;
        top_one_bottom_right->colour = -0x7f000001;
        top_one_bottom_right->specular = -0x1000000;
        *(float *)&top_one_bottom_right->u = leftUCur + widthInTextureKept;
        *(float *)&top_one_bottom_right->v = topV + textureBottomValue;
    }
    if (ReserveSpritePrimitives(1, gameOverTopMiddle)) {
        topTwoUpperLeft = gameOverTopMiddle->currentVertices;
        topTwoUpperLeft->x = (float)leftEdgeNow + 256.0f;
        topTwoUpperLeft->y = (float)curPictureTop;
        topTwoUpperLeft->z = depthValue;
        topTwoUpperLeft->rhw = 0x3f800000;
        topTwoUpperLeft->colour = -0x7f000001;
        topTwoUpperLeft->specular = -0x1000000;
        topTwoUpperLeft->u = *(int *)&leftUCur;
        topTwoUpperLeft->v = *(int *)&topV;
        curTopTwoLowerLeft = gameOverTopMiddle->currentVertices + 1;
        curTopTwoLowerLeft->x = (float)leftEdgeNow + 256.0f;
        curTopTwoLowerLeft->y = (float)curPictureTop + 256.0f;
        curTopTwoLowerLeft->z = depthValue;
        curTopTwoLowerLeft->rhw = 0x3f800000;
        curTopTwoLowerLeft->colour = -0x7f000001;
        curTopTwoLowerLeft->specular = -0x1000000;
        curTopTwoLowerLeft->u = *(int *)&leftUCur;
        *(float *)&curTopTwoLowerLeft->v = topV + textureBottomValue;
        myTopTwoTopRight = gameOverTopMiddle->currentVertices + 2;
        myTopTwoTopRight->x = (float)leftEdgeNow + 256.0f + 256.0f;
        myTopTwoTopRight->y = (float)curPictureTop;
        myTopTwoTopRight->z = depthValue;
        myTopTwoTopRight->rhw = 0x3f800000;
        myTopTwoTopRight->colour = -0x7f000001;
        myTopTwoTopRight->specular = -0x1000000;
        *(float *)&myTopTwoTopRight->u = leftUCur + widthInTextureKept;
        myTopTwoTopRight->v = *(int *)&topV;
        topTwoBottomRight = gameOverTopMiddle->currentVertices + 3;
        topTwoBottomRight->x = (float)leftEdgeNow + 256.0f + 256.0f;
        topTwoBottomRight->y = (float)curPictureTop + 256.0f;
        topTwoBottomRight->z = depthValue;
        topTwoBottomRight->rhw = 0x3f800000;
        topTwoBottomRight->colour = -0x7f000001;
        topTwoBottomRight->specular = -0x1000000;
        *(float *)&topTwoBottomRight->u = leftUCur + widthInTextureKept;
        *(float *)&topTwoBottomRight->v = topV + textureBottomValue;
    }
    if (ReserveSpritePrimitives(1, gameOverTopRight)) {
        topThreeTopLeftKept = gameOverTopRight->currentVertices;
        topThreeTopLeftKept->x = (float)leftEdgeNow + 256.0f + 256.0f;
        topThreeTopLeftKept->y = (float)curPictureTop;
        topThreeTopLeftKept->z = depthValue;
        topThreeTopLeftKept->rhw = 0x3f800000;
        topThreeTopLeftKept->colour = -0x7f000001;
        topThreeTopLeftKept->specular = -0x1000000;
        topThreeTopLeftKept->u = *(int *)&leftUCur;
        topThreeTopLeftKept->v = *(int *)&topV;
        topThreeBottomLeft = gameOverTopRight->currentVertices + 1;
        topThreeBottomLeft->x = (float)leftEdgeNow + 256.0f + 256.0f;
        topThreeBottomLeft->y = (float)curPictureTop + 256.0f;
        topThreeBottomLeft->z = depthValue;
        topThreeBottomLeft->rhw = 0x3f800000;
        topThreeBottomLeft->colour = -0x7f000001;
        topThreeBottomLeft->specular = -0x1000000;
        topThreeBottomLeft->u = *(int *)&leftUCur;
        *(float *)&topThreeBottomLeft->v = topV + textureBottomValue;
        topThreeUpperRight = gameOverTopRight->currentVertices + 2;
        topThreeUpperRight->x = (float)leftEdgeNow + 256.0f + 256.0f + 64.0f;
        topThreeUpperRight->y = (float)curPictureTop;
        topThreeUpperRight->z = depthValue;
        topThreeUpperRight->rhw = 0x3f800000;
        topThreeUpperRight->colour = -0x7f000001;
        topThreeUpperRight->specular = -0x1000000;
        *(float *)&topThreeUpperRight->u = leftUCur + widthInTextureKept;
        topThreeUpperRight->v = *(int *)&topV;
        topThreeBottomRightUsed = gameOverTopRight->currentVertices + 3;
        topThreeBottomRightUsed->x = (float)leftEdgeNow + 256.0f + 256.0f + 64.0f;
        topThreeBottomRightUsed->y = (float)curPictureTop + 256.0f;
        topThreeBottomRightUsed->z = depthValue;
        topThreeBottomRightUsed->rhw = 0x3f800000;
        topThreeBottomRightUsed->colour = -0x7f000001;
        topThreeBottomRightUsed->specular = -0x1000000;
        *(float *)&topThreeBottomRightUsed->u = leftUCur + widthInTextureKept;
        *(float *)&topThreeBottomRightUsed->v = topV + textureBottomValue;
    }
    textureBottomValue = 0.6875f;
    if (ReserveSpritePrimitives(1, gameOverBottomLeft)) {
        bottomOneUpperLeft = gameOverBottomLeft->currentVertices;
        bottomOneUpperLeft->x = (float)leftEdgeNow;
        bottomOneUpperLeft->y = (float)curPictureTop + 256.0f;
        bottomOneUpperLeft->z = depthValue;
        bottomOneUpperLeft->rhw = 0x3f800000;
        bottomOneUpperLeft->colour = -0x7f000001;
        bottomOneUpperLeft->specular = -0x1000000;
        bottomOneUpperLeft->u = *(int *)&leftUCur;
        bottomOneUpperLeft->v = *(int *)&topV;
        thisBottomOneBottomLeft = gameOverBottomLeft->currentVertices + 1;
        thisBottomOneBottomLeft->x = (float)leftEdgeNow;
        thisBottomOneBottomLeft->y = (float)curPictureTop + 256.0f + 176.0f;
        thisBottomOneBottomLeft->z = depthValue;
        thisBottomOneBottomLeft->rhw = 0x3f800000;
        thisBottomOneBottomLeft->colour = -0x7f000001;
        thisBottomOneBottomLeft->specular = -0x1000000;
        thisBottomOneBottomLeft->u = *(int *)&leftUCur;
        *(float *)&thisBottomOneBottomLeft->v = topV + textureBottomValue;
        bottomOneTopRight = gameOverBottomLeft->currentVertices + 2;
        bottomOneTopRight->x = (float)leftEdgeNow + 256.0f;
        bottomOneTopRight->y = (float)curPictureTop + 256.0f;
        bottomOneTopRight->z = depthValue;
        bottomOneTopRight->rhw = 0x3f800000;
        bottomOneTopRight->colour = -0x7f000001;
        bottomOneTopRight->specular = -0x1000000;
        *(float *)&bottomOneTopRight->u = leftUCur + widthInTextureKept;
        bottomOneTopRight->v = *(int *)&topV;
        theBottomOneBottomRight = gameOverBottomLeft->currentVertices + 3;
        theBottomOneBottomRight->x = (float)leftEdgeNow + 256.0f;
        theBottomOneBottomRight->y = (float)curPictureTop + 256.0f + 176.0f;
        theBottomOneBottomRight->z = depthValue;
        theBottomOneBottomRight->rhw = 0x3f800000;
        theBottomOneBottomRight->colour = -0x7f000001;
        theBottomOneBottomRight->specular = -0x1000000;
        *(float *)&theBottomOneBottomRight->u = leftUCur + widthInTextureKept;
        *(float *)&theBottomOneBottomRight->v = topV + textureBottomValue;
    }
    if (ReserveSpritePrimitives(1, gameOverBottomMiddle)) {
        bottomTwoTopLeftUsed = gameOverBottomMiddle->currentVertices;
        bottomTwoTopLeftUsed->x = (float)leftEdgeNow + 256.0f;
        bottomTwoTopLeftUsed->y = (float)curPictureTop + 256.0f;
        bottomTwoTopLeftUsed->z = depthValue;
        bottomTwoTopLeftUsed->rhw = 0x3f800000;
        bottomTwoTopLeftUsed->colour = -0x7f000001;
        bottomTwoTopLeftUsed->specular = -0x1000000;
        bottomTwoTopLeftUsed->u = *(int *)&leftUCur;
        bottomTwoTopLeftUsed->v = *(int *)&topV;
        bottomTwoBottomLeftNow = gameOverBottomMiddle->currentVertices + 1;
        bottomTwoBottomLeftNow->x = (float)leftEdgeNow + 256.0f;
        bottomTwoBottomLeftNow->y = (float)curPictureTop + 256.0f + 176.0f;
        bottomTwoBottomLeftNow->z = depthValue;
        bottomTwoBottomLeftNow->rhw = 0x3f800000;
        bottomTwoBottomLeftNow->colour = -0x7f000001;
        bottomTwoBottomLeftNow->specular = -0x1000000;
        bottomTwoBottomLeftNow->u = *(int *)&leftUCur;
        *(float *)&bottomTwoBottomLeftNow->v = topV + textureBottomValue;
        bottomTwoUpperRight = gameOverBottomMiddle->currentVertices + 2;
        bottomTwoUpperRight->x = (float)leftEdgeNow + 256.0f + 256.0f;
        bottomTwoUpperRight->y = (float)curPictureTop + 256.0f;
        bottomTwoUpperRight->z = depthValue;
        bottomTwoUpperRight->rhw = 0x3f800000;
        bottomTwoUpperRight->colour = -0x7f000001;
        bottomTwoUpperRight->specular = -0x1000000;
        *(float *)&bottomTwoUpperRight->u = leftUCur + widthInTextureKept;
        bottomTwoUpperRight->v = *(int *)&topV;
        bottomTwoLowerRight = gameOverBottomMiddle->currentVertices + 3;
        bottomTwoLowerRight->x = (float)leftEdgeNow + 256.0f + 256.0f;
        bottomTwoLowerRight->y = (float)curPictureTop + 256.0f + 176.0f;
        bottomTwoLowerRight->z = depthValue;
        bottomTwoLowerRight->rhw = 0x3f800000;
        bottomTwoLowerRight->colour = -0x7f000001;
        bottomTwoLowerRight->specular = -0x1000000;
        *(float *)&bottomTwoLowerRight->u = leftUCur + widthInTextureKept;
        *(float *)&bottomTwoLowerRight->v = topV + textureBottomValue;
    }
    if (ReserveSpritePrimitives(1, gameOverBottomRight)) {
        bottomThreeTopLeft = gameOverBottomRight->currentVertices;
        bottomThreeTopLeft->x = (float)leftEdgeNow + 256.0f + 256.0f;
        bottomThreeTopLeft->y = (float)curPictureTop + 256.0f;
        bottomThreeTopLeft->z = depthValue;
        bottomThreeTopLeft->rhw = 0x3f800000;
        bottomThreeTopLeft->colour = -0x7f000001;
        bottomThreeTopLeft->specular = -0x1000000;
        bottomThreeTopLeft->u = *(int *)&leftUCur;
        bottomThreeTopLeft->v = *(int *)&topV;
        bottomThreeBottomLeft = gameOverBottomRight->currentVertices + 1;
        bottomThreeBottomLeft->x = (float)leftEdgeNow + 256.0f + 256.0f;
        bottomThreeBottomLeft->y = (float)curPictureTop + 256.0f + 176.0f;
        bottomThreeBottomLeft->z = depthValue;
        bottomThreeBottomLeft->rhw = 0x3f800000;
        bottomThreeBottomLeft->colour = -0x7f000001;
        bottomThreeBottomLeft->specular = -0x1000000;
        bottomThreeBottomLeft->u = *(int *)&leftUCur;
        *(float *)&bottomThreeBottomLeft->v = topV + textureBottomValue;
        bottomThreeTopRight = gameOverBottomRight->currentVertices + 2;
        bottomThreeTopRight->x = (float)leftEdgeNow + 256.0f + 256.0f + 64.0f;
        bottomThreeTopRight->y = (float)curPictureTop + 256.0f;
        bottomThreeTopRight->z = depthValue;
        bottomThreeTopRight->rhw = 0x3f800000;
        bottomThreeTopRight->colour = -0x7f000001;
        bottomThreeTopRight->specular = -0x1000000;
        *(float *)&bottomThreeTopRight->u = leftUCur + widthInTextureKept;
        bottomThreeTopRight->v = *(int *)&topV;
        bottomThreeBottomRightHere = gameOverBottomRight->currentVertices + 3;
        bottomThreeBottomRightHere->x = (float)leftEdgeNow + 256.0f + 256.0f + 64.0f;
        bottomThreeBottomRightHere->y = (float)curPictureTop + 256.0f + 176.0f;
        bottomThreeBottomRightHere->z = depthValue;
        bottomThreeBottomRightHere->rhw = 0x3f800000;
        bottomThreeBottomRightHere->colour = -0x7f000001;
        bottomThreeBottomRightHere->specular = -0x1000000;
        *(float *)&bottomThreeBottomRightHere->u = leftUCur + widthInTextureKept;
        *(float *)&bottomThreeBottomRightHere->v = topV + textureBottomValue;
    }
}

/* WHAT IT DOES: Loads the picture of the game over screen.
 * HOW: At the full size it has six parts, else two. They come from the archive cd/disc_us.lgp.
 *      A plain shape without a texture is made for the fade.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x004060D1 ff7 LoadGameOverPictures */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void LoadGameOverPictures(void)
{
    int screenMode;
    int textureName;
    int loadOptions[9];
    int textureFolderWord;
    int theUnused[7];
    int isFromArchive;
    int thisArchive;
    int changesNameHeld;
    int textureFlags;
    int shapeColour;
    int unused[6];
    int pictureFlagsUsed;
    u32 indexValue;
    GraphicsState *graphicsState;
    int messageUsed[64];
    int path[64];

    graphicsState = GetGraphicsState();
    screenMode = ReadScreenSizeMode();
    strcpy((char *)path, (const char *)GetDataPath());
    strcat((char *)path, (const char *)"cd/disc_us.lgp");
    if (!OpenArchive((char *)path, 16)) {
        sprintf((int)messageUsed, (int)"Failed to load: %s\n", (int)path);
        LogText((char *)messageUsed);
    }
    SetSourceConversion(0);
    InitBlendLoadOptions(4, (GraphicsLoadOptions *)loadOptions);
    isFromArchive = 1;
    thisArchive = 16;
    changesNameHeld = 0;
    textureFolderWord = (int)gameOverTextureFolder;
    if (screenMode == 2) {
        textureFlags |= 1;
        shapeColour = -0xebebec;
        SetLoadBlendMode(4, (GraphicsLoadOptions *)loadOptions);
        for (indexValue = 0; indexValue < 6; indexValue++) {
            textureName = gameOverPictureNames[indexValue];
            gameOverTopLeft[indexValue] = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)loadOptions, (char *)textureName, (SoftwareRenderer *)graphicsState->spriteKit);
        }
    } else {
        textureFlags |= 1;
        shapeColour = -0xebebec;
        SetLoadBlendMode(4, (GraphicsLoadOptions *)loadOptions);
        for (indexValue = 0; indexValue < 2; indexValue++) {
            textureName = gameOverPictureNamesSmall[indexValue];
            gameOverSmallLeft[indexValue] = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)loadOptions, (char *)textureName, (SoftwareRenderer *)graphicsState->spriteKit);
        }
    }
    pictureFlagsUsed |= 0x4000;
    SetLoadBlendMode(0, (GraphicsLoadOptions *)loadOptions);
    gameOverFadeSheet = CreateSprite(0, 8, (GraphicsLoadOptions *)loadOptions, 0, (SoftwareRenderer *)graphicsState->spriteKit);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Begins the game over screen.
 * HOW: Sets the edges of the picture for its size, asks for a fade in and a later fade out and
 *      loads the pictures.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00406367 ff7 EnterGameOver */
void EnterGameOver(void)
{
    int screenMode;

    screenMode = ReadScreenSizeMode();
    gameOverFadeInRunning = 1;
    gameOverFadeOutPending = 1;
    gameOverButtonPressed = 0;
    gameOverFadeOutBlackness = 0;
    gameOverFadeInBlackness = 255;
    if (!screenMode) {
        gameOverLeft = 0;
        gameOverTop = 0;
        gameOverWidth = 320;
        gameOverHeight = 240;
    } else if (screenMode == 1) {
        gameOverLeft = 160;
        gameOverTop = 120;
        gameOverWidth = 320;
        gameOverHeight = 240;
    } else {
        gameOverLeft = 0;
        gameOverTop = 0;
        gameOverWidth = 640;
        gameOverHeight = 480;
    }
    LoadGameOverPictures();
}

/* WHAT IT DOES: Ends the game over screen; the opening pictures come next.
 * HOW: Fades the music out, frees the pictures of the menu and of this screen and chooses mode
 *      27.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00406436 ff7 LeaveGameOver */
void LeaveGameOver(void)
{
    int partIndex;

    RunSoundCommand(193, 60, 0, 0, 0, 0, 0, 0, 0);
    FreeMenuGraphics();
    for (partIndex = 0; partIndex < 6; partIndex++) {
        FreeSpriteAt((int *)((int)&gameOverTopLeft[0] + partIndex * 4));
    }
    FreeSpriteAt(&gameOverSmallLeft[0]);
    FreeSpriteAt((int *)&gameOverSmallRight);
    FreeSpriteAt((int *)&gameOverFadeSheet);
    fieldRequest = 0;
    currentGameMode = 27;
    previousModule = 26;
    CloseArchive(16);
}

/* WHAT IT DOES: Shows the game over screen for one frame and waits for a button.
 * HOW: Clears the screen and draws the picture for its size. Any button makes it fade out in
 *      six frames; then it asks for the main mode. The fade in takes four frames.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x004064D7 ff7 RunGameOver */
void RunGameOver(GraphicsState *graphics)
{
    int backgroundRed;
    int green;
    int theBackgroundBlue;
    int backgroundAlpha;
    int sizeMode;
    int myDrawPass;
    int thisRoutines[2];
    int enterRoutine;
    int leaveRoutine;
    int theFrameRoutine;
    int mouseRoutine;
    int keyRoutineHere;

    sizeMode = ReadScreenSizeMode();
    ResetInstancePool(graphics);
    ResetSpritePools(graphics);
    theBackgroundBlue = 0;
    green = 0;
    backgroundRed = 0;
    backgroundAlpha = 0x3f800000;
    SetBackgroundColour((int)&backgroundRed, graphics);
    ClearScreen(graphics);
    myDrawPass = 0;
    SetRenderFeature(2, 0, graphics);
    if (BeginScene(myDrawPass, graphics)) {
        if (sizeMode == 2) {
            FillGameOverLarge();
            DrawSpriteBlocks((DrawingList *)gameOverTopLeft[0], graphics);
            DrawSpriteBlocks(gameOverTopMiddle, graphics);
            DrawSpriteBlocks(gameOverTopRight, graphics);
            DrawSpriteBlocks(gameOverBottomLeft, graphics);
            DrawSpriteBlocks(gameOverBottomMiddle, graphics);
            DrawSpriteBlocks(gameOverBottomRight, graphics);
        } else if (!sizeMode) {
            FillGameOverSmall();
            DrawSpriteBlocks((DrawingList *)gameOverSmallLeft[0], graphics);
            DrawSpriteBlocks(gameOverSmallRight, graphics);
        } else if (sizeMode == 1) {
            FillGameOverCentred();
            DrawSpriteBlocks((DrawingList *)gameOverSmallLeft[0], graphics);
            DrawSpriteBlocks(gameOverSmallRight, graphics);
        }
        ReadInputDevices(0);
        if (AreButtonsPressed(-1)) {
            gameOverButtonPressed = 1;
        }
        if (gameOverButtonPressed && gameOverFadeOutPending) {
            FillGameOverFadeSheet(gameOverFadeOutBlackness);
            StartDrawPass(1, graphics);
            DrawSpriteBlocks(gameOverFadeSheet, graphics);
            gameOverFadeOutBlackness += 51;
            if (gameOverFadeOutBlackness > 255) {
                gameOverFadeOutPending = 0;
                enterRoutine = (int)EnterMainMode;
                theFrameRoutine = (int)RunMainMode;
                mouseRoutine = (int)OnMainMouseMove;
                keyRoutineHere = (int)OnMainKey;
                leaveRoutine = (int)LeaveMainMode;
                RequestGameMode((int)thisRoutines, graphics);
            }
        }
        if (gameOverFadeInRunning) {
            FillGameOverFadeSheet(gameOverFadeInBlackness);
            StartDrawPass(1, graphics);
            DrawSpriteBlocks(gameOverFadeSheet, graphics);
            gameOverFadeInBlackness -= 51;
            if (gameOverFadeInBlackness <= 51) {
                gameOverFadeInRunning = 0;
            }
        }
        EndScene(graphics);
    }
}

/* WHAT IT DOES: Takes a typed character while the game over screen is up, and does nothing with
 *      it.
 * HOW: Only message 258 (a character) is looked at. The byte goes through a switch that has a
 *      label but no code. That it has one shows in the code, as the switch keeps the byte as a
 *      byte. The value of the label does not show: 27 stands in for it.
 * Entry: the message number, the byte.
 * Exit: nothing. */
/* @implements 0x00406770 ff7 OnGameOverKey */
void OnGameOverKey(int windowMessage, u8 keyCode)
{
    u8 character;

    switch (windowMessage) {
    case 258:
        character = keyCode;
        switch (character) {
        case 27:
            break;
        }
    }
}

/* WHAT IT DOES: Does nothing with the mouse while the game over screen is up.
 * HOW: It is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00406797 ff7 OnGameOverMouse */
void OnGameOverMouse(void)
{
}
