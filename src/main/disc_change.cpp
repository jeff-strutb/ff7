#include "game.h"

/* WHAT IT DOES: Sets the black sheet that fades the screen for a change of disc in and out.
 * HOW: Fills one shape over the whole picture with black of the given strength.
 * Entry: how strong the black is, 0 to 255.
 * Exit: nothing. */
/* @implements 0x00402EF0 ff7 FillDiscFadeSheet */
void FillDiscFadeSheet(u8 blackness)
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
    if (ReserveSpritePrimitives(1, discFadeSheet)) {
        upperLeft = discFadeSheet->currentVertices;
        upperLeft->x = (float)discScreenLeft;
        upperLeft->y = (float)discScreenTop;
        *(int *)((char *)upperLeft + 8) = depth;
        *(float *)&upperLeft->rhw = 1.0f;
        *(int *)((char *)upperLeft + 16) = thisColourBytes[0];
        *(float *)&upperLeft->specular = -1.7014118e+38f;
        bottomLeft = discFadeSheet->currentVertices + 1;
        bottomLeft->x = (float)discScreenLeft;
        bottomLeft->y = (float)discScreenTop + (float)discScreenHeight;
        bottomLeft->z = depth;
        bottomLeft->rhw = 0x3f800000;
        bottomLeft->colour = thisColourBytes[0];
        bottomLeft->specular = -0x1000000;
        theTopRight = discFadeSheet->currentVertices + 2;
        theTopRight->x = (float)discScreenLeft + (float)discScreenWidth;
        theTopRight->y = (float)discScreenTop;
        theTopRight->z = depth;
        theTopRight->rhw = 0x3f800000;
        theTopRight->colour = thisColourBytes[0];
        theTopRight->specular = -0x1000000;
        bottomRight = discFadeSheet->currentVertices + 3;
        bottomRight->x = (float)discScreenLeft + (float)discScreenWidth;
        bottomRight->y = (float)discScreenTop + (float)discScreenHeight;
        bottomRight->z = depth;
        bottomRight->rhw = 0x3f800000;
        bottomRight->colour = thisColourBytes[0];
        bottomRight->specular = -0x1000000;
    }
}

/* WHAT IT DOES: Places the picture and the message for a change of disc on a screen of 320 by
 *      240.
 * HOW: The picture of a character is 200 by 150 and starts at 60, 8; the message with the
 *      number of the disc is 200 by 74 and lies right below it. Only part of each texture is
 *      shown.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00403073 ff7 FillDiscPictureSmall */
void FillDiscPictureSmall(void)
{
    ScreenVertex *messageLowerRight;
    ScreenVertex *messageUpperRight;
    ScreenVertex *messageLowerLeft;
    ScreenVertex *messageTopLeft;
    ScreenVertex *pictureBottomRight;
    ScreenVertex *thisPictureTopRight;
    ScreenVertex *myPictureBottomLeft;
    ScreenVertex *pictureUpperLeft;
    float heightInTextureValue;
    float widthInTexture;
    float textureTopUsed;
    float textureLeftNow;
    int depth;

    textureLeftNow = 0.0f;
    textureTopUsed = 0.0f;
    widthInTexture = 0.78125f;
    heightInTextureValue = 0.5859375f;
    depth = 0x3c23d70a;
    if (ReserveSpritePrimitives(1, discPictureSmall)) {
        pictureUpperLeft = discPictureSmall->currentVertices;
        pictureUpperLeft->x = 60.0f;
        pictureUpperLeft->y = 8.0f;
        *(int *)((char *)pictureUpperLeft + 8) = depth;
        *(float *)&pictureUpperLeft->rhw = 1.0f;
        pictureUpperLeft->colour = 0x80ffffff;
        *(float *)&pictureUpperLeft->specular = -1.7014118e+38f;
        *(float *)&pictureUpperLeft->u = textureLeftNow;
        *(float *)&pictureUpperLeft->v = textureTopUsed;
        myPictureBottomLeft = discPictureSmall->currentVertices + 1;
        *(int *)&myPictureBottomLeft->x = 0x42700000;
        *(int *)&myPictureBottomLeft->y = 0x431e0000;
        myPictureBottomLeft->z = depth;
        myPictureBottomLeft->rhw = 0x3f800000;
        myPictureBottomLeft->colour = -0x7f000001;
        myPictureBottomLeft->specular = -0x1000000;
        myPictureBottomLeft->u = *(int *)&textureLeftNow;
        *(float *)&myPictureBottomLeft->v = textureTopUsed + heightInTextureValue;
        thisPictureTopRight = discPictureSmall->currentVertices + 2;
        *(int *)&thisPictureTopRight->x = 0x43820000;
        *(int *)&thisPictureTopRight->y = 0x41000000;
        thisPictureTopRight->z = depth;
        thisPictureTopRight->rhw = 0x3f800000;
        thisPictureTopRight->colour = -0x7f000001;
        thisPictureTopRight->specular = -0x1000000;
        *(float *)&thisPictureTopRight->u = textureLeftNow + widthInTexture;
        thisPictureTopRight->v = *(int *)&textureTopUsed;
        pictureBottomRight = discPictureSmall->currentVertices + 3;
        *(int *)&pictureBottomRight->x = 0x43820000;
        *(int *)&pictureBottomRight->y = 0x431e0000;
        pictureBottomRight->z = depth;
        pictureBottomRight->rhw = 0x3f800000;
        pictureBottomRight->colour = -0x7f000001;
        pictureBottomRight->specular = -0x1000000;
        *(float *)&pictureBottomRight->u = textureLeftNow + widthInTexture;
        *(float *)&pictureBottomRight->v = textureTopUsed + heightInTextureValue;
    }
    heightInTextureValue = 0.578125f;
    if (ReserveSpritePrimitives(1, discMessageSmall)) {
        messageTopLeft = discMessageSmall->currentVertices;
        messageTopLeft->x = 60.0f;
        messageTopLeft->y = 158.0f;
        *(int *)((char *)messageTopLeft + 8) = depth;
        *(float *)&messageTopLeft->rhw = 1.0f;
        messageTopLeft->colour = 0x80ffffff;
        *(float *)&messageTopLeft->specular = -1.7014118e+38f;
        *(float *)&messageTopLeft->u = textureLeftNow;
        *(float *)&messageTopLeft->v = textureTopUsed;
        messageLowerLeft = discMessageSmall->currentVertices + 1;
        *(int *)&messageLowerLeft->x = 0x42700000;
        *(int *)&messageLowerLeft->y = 0x43680000;
        messageLowerLeft->z = depth;
        messageLowerLeft->rhw = 0x3f800000;
        messageLowerLeft->colour = -0x7f000001;
        messageLowerLeft->specular = -0x1000000;
        messageLowerLeft->u = *(int *)&textureLeftNow;
        *(float *)&messageLowerLeft->v = textureTopUsed + heightInTextureValue;
        messageUpperRight = discMessageSmall->currentVertices + 2;
        *(int *)&messageUpperRight->x = 0x43820000;
        *(int *)&messageUpperRight->y = 0x431e0000;
        messageUpperRight->z = depth;
        messageUpperRight->rhw = 0x3f800000;
        messageUpperRight->colour = -0x7f000001;
        messageUpperRight->specular = -0x1000000;
        *(float *)&messageUpperRight->u = textureLeftNow + widthInTexture;
        messageUpperRight->v = *(int *)&textureTopUsed;
        messageLowerRight = discMessageSmall->currentVertices + 3;
        *(int *)&messageLowerRight->x = 0x43820000;
        *(int *)&messageLowerRight->y = 0x43680000;
        messageLowerRight->z = depth;
        messageLowerRight->rhw = 0x3f800000;
        messageLowerRight->colour = -0x7f000001;
        messageLowerRight->specular = -0x1000000;
        *(float *)&messageLowerRight->u = textureLeftNow + widthInTexture;
        *(float *)&messageLowerRight->v = textureTopUsed + heightInTextureValue;
    }
}

/* WHAT IT DOES: Places the picture and the message for a change of disc in the middle of a
 *      screen of 640 by 480, at the small size.
 * HOW: The same shapes as on the small screen, 160 further right and 120 further down.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x004033BF ff7 FillDiscPictureCentred */
void FillDiscPictureCentred(void)
{
    ScreenVertex *messageLowerRight;
    ScreenVertex *messageUpperRight;
    ScreenVertex *messageLowerLeft;
    ScreenVertex *messageTopLeft;
    ScreenVertex *pictureBottomRight;
    ScreenVertex *thisPictureTopRight;
    ScreenVertex *myPictureBottomLeft;
    ScreenVertex *pictureUpperLeft;
    float heightInTextureValue;
    float widthInTexture;
    float textureTopUsed;
    float textureLeftNow;
    int depth;

    textureLeftNow = 0.0f;
    textureTopUsed = 0.0f;
    widthInTexture = 0.78125f;
    heightInTextureValue = 0.5859375f;
    depth = 0x3c23d70a;
    if (ReserveSpritePrimitives(1, discPictureSmall)) {
        pictureUpperLeft = discPictureSmall->currentVertices;
        pictureUpperLeft->x = 220.0f;
        pictureUpperLeft->y = 128.0f;
        *(int *)((char *)pictureUpperLeft + 8) = depth;
        *(float *)&pictureUpperLeft->rhw = 1.0f;
        pictureUpperLeft->colour = 0x80ffffff;
        *(float *)&pictureUpperLeft->specular = -1.7014118e+38f;
        *(float *)&pictureUpperLeft->u = textureLeftNow;
        *(float *)&pictureUpperLeft->v = textureTopUsed;
        myPictureBottomLeft = discPictureSmall->currentVertices + 1;
        *(int *)&myPictureBottomLeft->x = 0x435c0000;
        *(int *)&myPictureBottomLeft->y = 0x438b0000;
        myPictureBottomLeft->z = depth;
        myPictureBottomLeft->rhw = 0x3f800000;
        myPictureBottomLeft->colour = -0x7f000001;
        myPictureBottomLeft->specular = -0x1000000;
        myPictureBottomLeft->u = *(int *)&textureLeftNow;
        *(float *)&myPictureBottomLeft->v = textureTopUsed + heightInTextureValue;
        thisPictureTopRight = discPictureSmall->currentVertices + 2;
        *(int *)&thisPictureTopRight->x = 0x43d20000;
        *(int *)&thisPictureTopRight->y = 0x43000000;
        thisPictureTopRight->z = depth;
        thisPictureTopRight->rhw = 0x3f800000;
        thisPictureTopRight->colour = -0x7f000001;
        thisPictureTopRight->specular = -0x1000000;
        *(float *)&thisPictureTopRight->u = textureLeftNow + widthInTexture;
        thisPictureTopRight->v = *(int *)&textureTopUsed;
        pictureBottomRight = discPictureSmall->currentVertices + 3;
        *(int *)&pictureBottomRight->x = 0x43d20000;
        *(int *)&pictureBottomRight->y = 0x438b0000;
        pictureBottomRight->z = depth;
        pictureBottomRight->rhw = 0x3f800000;
        pictureBottomRight->colour = -0x7f000001;
        pictureBottomRight->specular = -0x1000000;
        *(float *)&pictureBottomRight->u = textureLeftNow + widthInTexture;
        *(float *)&pictureBottomRight->v = textureTopUsed + heightInTextureValue;
    }
    heightInTextureValue = 0.578125f;
    if (ReserveSpritePrimitives(1, discMessageSmall)) {
        messageTopLeft = discMessageSmall->currentVertices;
        messageTopLeft->x = 220.0f;
        messageTopLeft->y = 278.0f;
        *(int *)((char *)messageTopLeft + 8) = depth;
        *(float *)&messageTopLeft->rhw = 1.0f;
        messageTopLeft->colour = 0x80ffffff;
        *(float *)&messageTopLeft->specular = -1.7014118e+38f;
        *(float *)&messageTopLeft->u = textureLeftNow;
        *(float *)&messageTopLeft->v = textureTopUsed;
        messageLowerLeft = discMessageSmall->currentVertices + 1;
        *(int *)&messageLowerLeft->x = 0x435c0000;
        *(int *)&messageLowerLeft->y = 0x43b00000;
        messageLowerLeft->z = depth;
        messageLowerLeft->rhw = 0x3f800000;
        messageLowerLeft->colour = -0x7f000001;
        messageLowerLeft->specular = -0x1000000;
        messageLowerLeft->u = *(int *)&textureLeftNow;
        *(float *)&messageLowerLeft->v = textureTopUsed + heightInTextureValue;
        messageUpperRight = discMessageSmall->currentVertices + 2;
        *(int *)&messageUpperRight->x = 0x43d20000;
        *(int *)&messageUpperRight->y = 0x438b0000;
        messageUpperRight->z = depth;
        messageUpperRight->rhw = 0x3f800000;
        messageUpperRight->colour = -0x7f000001;
        messageUpperRight->specular = -0x1000000;
        *(float *)&messageUpperRight->u = textureLeftNow + widthInTexture;
        messageUpperRight->v = *(int *)&textureTopUsed;
        messageLowerRight = discMessageSmall->currentVertices + 3;
        *(int *)&messageLowerRight->x = 0x43d20000;
        *(int *)&messageLowerRight->y = 0x43b00000;
        messageLowerRight->z = depth;
        messageLowerRight->rhw = 0x3f800000;
        messageLowerRight->colour = -0x7f000001;
        messageLowerRight->specular = -0x1000000;
        *(float *)&messageLowerRight->u = textureLeftNow + widthInTexture;
        *(float *)&messageLowerRight->v = textureTopUsed + heightInTextureValue;
    }
}

/* WHAT IT DOES: Places the picture and the message for a change of disc on a screen of 640 by
 *      480.
 * HOW: Six textures in two columns make the picture, 400 wide from 120 on. The four upper ones
 *      show the character, 300 high; the two lower ones the message with the number of the
 *      disc, 148 high.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0040370B ff7 FillDiscPictureLarge */
void FillDiscPictureLarge(void)
{
    ScreenVertex *bottomTwoBottomRightUsed;
    ScreenVertex *thisBottomTwoTopRight;
    ScreenVertex *bottomTwoBottomLeft;
    ScreenVertex *theBottomTwoTopLeft;
    ScreenVertex *bottomOneLowerRight;
    ScreenVertex *thisBottomOneTopRight;
    ScreenVertex *bottomOneBottomLeft;
    ScreenVertex *thisBottomOneTopLeft;
    ScreenVertex *middleTwoLowerRight;
    ScreenVertex *middleTwoTopRight;
    ScreenVertex *middleTwoBottomLeft;
    ScreenVertex *curMiddleTwoTopLeft;
    ScreenVertex *middleOneBottomRight;
    ScreenVertex *middleOneTopRight;
    ScreenVertex *middleOneBottomLeftNow;
    ScreenVertex *middleOneUpperLeft;
    ScreenVertex *topTwoBottomRight;
    ScreenVertex *myTopTwoTopRight;
    ScreenVertex *curTopTwoLowerLeft;
    ScreenVertex *topTwoUpperLeft;
    ScreenVertex *top_one_bottom_right;
    ScreenVertex *topOneTopRight;
    ScreenVertex *thisTopOneBottomLeft;
    ScreenVertex *theTopOneUpperLeft;
    float textureBottomValue;
    float widthInTextureKept;
    float topV;
    float leftUCur;
    int depthValue;
    int curPictureTop;

    curPictureTop = 24;
    leftUCur = 0.0f;
    topV = 0.0f;
    widthInTextureKept = 1.0f;
    textureBottomValue = 1.0f;
    depthValue = 0x3c23d70a;
    if (ReserveSpritePrimitives(1, discPictureTopLeft)) {
        theTopOneUpperLeft = discPictureTopLeft->currentVertices;
        theTopOneUpperLeft->x = 120.0f;
        theTopOneUpperLeft->y = (float)curPictureTop;
        *(int *)((char *)theTopOneUpperLeft + 8) = depthValue;
        *(float *)&theTopOneUpperLeft->rhw = 1.0f;
        theTopOneUpperLeft->colour = 0x80ffffff;
        *(float *)&theTopOneUpperLeft->specular = -1.7014118e+38f;
        *(float *)&theTopOneUpperLeft->u = leftUCur;
        *(float *)&theTopOneUpperLeft->v = topV;
        thisTopOneBottomLeft = discPictureTopLeft->currentVertices + 1;
        *(int *)&thisTopOneBottomLeft->x = 0x42f00000;
        thisTopOneBottomLeft->y = (float)curPictureTop + 256.0f;
        thisTopOneBottomLeft->z = depthValue;
        thisTopOneBottomLeft->rhw = 0x3f800000;
        thisTopOneBottomLeft->colour = -0x7f000001;
        thisTopOneBottomLeft->specular = -0x1000000;
        thisTopOneBottomLeft->u = *(int *)&leftUCur;
        *(float *)&thisTopOneBottomLeft->v = topV + textureBottomValue;
        topOneTopRight = discPictureTopLeft->currentVertices + 2;
        *(int *)&topOneTopRight->x = 0x43bc0000;
        topOneTopRight->y = (float)curPictureTop;
        topOneTopRight->z = depthValue;
        topOneTopRight->rhw = 0x3f800000;
        topOneTopRight->colour = -0x7f000001;
        topOneTopRight->specular = -0x1000000;
        *(float *)&topOneTopRight->u = leftUCur + widthInTextureKept;
        topOneTopRight->v = *(int *)&topV;
        top_one_bottom_right = discPictureTopLeft->currentVertices + 3;
        *(int *)&top_one_bottom_right->x = 0x43bc0000;
        top_one_bottom_right->y = (float)curPictureTop + 256.0f;
        top_one_bottom_right->z = depthValue;
        top_one_bottom_right->rhw = 0x3f800000;
        top_one_bottom_right->colour = -0x7f000001;
        top_one_bottom_right->specular = -0x1000000;
        *(float *)&top_one_bottom_right->u = leftUCur + widthInTextureKept;
        *(float *)&top_one_bottom_right->v = topV + textureBottomValue;
    }
    widthInTextureKept = 0.5625f;
    if (ReserveSpritePrimitives(1, discPictureTopRight)) {
        topTwoUpperLeft = discPictureTopRight->currentVertices;
        topTwoUpperLeft->x = 376.0f;
        topTwoUpperLeft->y = (float)curPictureTop;
        *(int *)((char *)topTwoUpperLeft + 8) = depthValue;
        *(float *)&topTwoUpperLeft->rhw = 1.0f;
        topTwoUpperLeft->colour = 0x80ffffff;
        *(float *)&topTwoUpperLeft->specular = -1.7014118e+38f;
        *(float *)&topTwoUpperLeft->u = leftUCur;
        *(float *)&topTwoUpperLeft->v = topV;
        curTopTwoLowerLeft = discPictureTopRight->currentVertices + 1;
        *(int *)&curTopTwoLowerLeft->x = 0x43bc0000;
        curTopTwoLowerLeft->y = (float)curPictureTop + 256.0f;
        curTopTwoLowerLeft->z = depthValue;
        curTopTwoLowerLeft->rhw = 0x3f800000;
        curTopTwoLowerLeft->colour = -0x7f000001;
        curTopTwoLowerLeft->specular = -0x1000000;
        curTopTwoLowerLeft->u = *(int *)&leftUCur;
        *(float *)&curTopTwoLowerLeft->v = topV + textureBottomValue;
        myTopTwoTopRight = discPictureTopRight->currentVertices + 2;
        *(int *)&myTopTwoTopRight->x = 0x44020000;
        myTopTwoTopRight->y = (float)curPictureTop;
        myTopTwoTopRight->z = depthValue;
        myTopTwoTopRight->rhw = 0x3f800000;
        myTopTwoTopRight->colour = -0x7f000001;
        myTopTwoTopRight->specular = -0x1000000;
        *(float *)&myTopTwoTopRight->u = leftUCur + widthInTextureKept;
        myTopTwoTopRight->v = *(int *)&topV;
        topTwoBottomRight = discPictureTopRight->currentVertices + 3;
        *(int *)&topTwoBottomRight->x = 0x44020000;
        topTwoBottomRight->y = (float)curPictureTop + 256.0f;
        topTwoBottomRight->z = depthValue;
        topTwoBottomRight->rhw = 0x3f800000;
        topTwoBottomRight->colour = -0x7f000001;
        topTwoBottomRight->specular = -0x1000000;
        *(float *)&topTwoBottomRight->u = leftUCur + widthInTextureKept;
        *(float *)&topTwoBottomRight->v = topV + textureBottomValue;
    }
    textureBottomValue = 0.6875f;
    widthInTextureKept = 1.0f;
    if (ReserveSpritePrimitives(1, discPictureBottomLeft)) {
        middleOneUpperLeft = discPictureBottomLeft->currentVertices;
        middleOneUpperLeft->x = 120.0f;
        middleOneUpperLeft->y = (float)curPictureTop + 256.0f;
        *(int *)((char *)middleOneUpperLeft + 8) = depthValue;
        *(float *)&middleOneUpperLeft->rhw = 1.0f;
        middleOneUpperLeft->colour = 0x80ffffff;
        *(float *)&middleOneUpperLeft->specular = -1.7014118e+38f;
        *(float *)&middleOneUpperLeft->u = leftUCur;
        *(float *)&middleOneUpperLeft->v = topV;
        middleOneBottomLeftNow = discPictureBottomLeft->currentVertices + 1;
        *(int *)&middleOneBottomLeftNow->x = 0x42f00000;
        middleOneBottomLeftNow->y = (float)curPictureTop + 256.0f + 44.0f;
        middleOneBottomLeftNow->z = depthValue;
        middleOneBottomLeftNow->rhw = 0x3f800000;
        middleOneBottomLeftNow->colour = -0x7f000001;
        middleOneBottomLeftNow->specular = -0x1000000;
        middleOneBottomLeftNow->u = *(int *)&leftUCur;
        *(float *)&middleOneBottomLeftNow->v = topV + textureBottomValue;
        middleOneTopRight = discPictureBottomLeft->currentVertices + 2;
        *(int *)&middleOneTopRight->x = 0x43bc0000;
        middleOneTopRight->y = (float)curPictureTop + 256.0f;
        middleOneTopRight->z = depthValue;
        middleOneTopRight->rhw = 0x3f800000;
        middleOneTopRight->colour = -0x7f000001;
        middleOneTopRight->specular = -0x1000000;
        *(float *)&middleOneTopRight->u = leftUCur + widthInTextureKept;
        middleOneTopRight->v = *(int *)&topV;
        middleOneBottomRight = discPictureBottomLeft->currentVertices + 3;
        *(int *)&middleOneBottomRight->x = 0x43bc0000;
        middleOneBottomRight->y = (float)curPictureTop + 256.0f + 44.0f;
        middleOneBottomRight->z = depthValue;
        middleOneBottomRight->rhw = 0x3f800000;
        middleOneBottomRight->colour = -0x7f000001;
        middleOneBottomRight->specular = -0x1000000;
        *(float *)&middleOneBottomRight->u = leftUCur + widthInTextureKept;
        *(float *)&middleOneBottomRight->v = topV + textureBottomValue;
    }
    widthInTextureKept = 0.5625f;
    if (ReserveSpritePrimitives(1, discPictureBottomRight)) {
        curMiddleTwoTopLeft = discPictureBottomRight->currentVertices;
        curMiddleTwoTopLeft->x = 376.0f;
        curMiddleTwoTopLeft->y = (float)curPictureTop + 256.0f;
        *(int *)((char *)curMiddleTwoTopLeft + 8) = depthValue;
        *(float *)&curMiddleTwoTopLeft->rhw = 1.0f;
        curMiddleTwoTopLeft->colour = 0x80ffffff;
        *(float *)&curMiddleTwoTopLeft->specular = -1.7014118e+38f;
        *(float *)&curMiddleTwoTopLeft->u = leftUCur;
        *(float *)&curMiddleTwoTopLeft->v = topV;
        middleTwoBottomLeft = discPictureBottomRight->currentVertices + 1;
        *(int *)&middleTwoBottomLeft->x = 0x43bc0000;
        middleTwoBottomLeft->y = (float)curPictureTop + 256.0f + 44.0f;
        middleTwoBottomLeft->z = depthValue;
        middleTwoBottomLeft->rhw = 0x3f800000;
        middleTwoBottomLeft->colour = -0x7f000001;
        middleTwoBottomLeft->specular = -0x1000000;
        middleTwoBottomLeft->u = *(int *)&leftUCur;
        *(float *)&middleTwoBottomLeft->v = topV + textureBottomValue;
        middleTwoTopRight = discPictureBottomRight->currentVertices + 2;
        *(int *)&middleTwoTopRight->x = 0x44020000;
        middleTwoTopRight->y = (float)curPictureTop + 256.0f;
        middleTwoTopRight->z = depthValue;
        middleTwoTopRight->rhw = 0x3f800000;
        middleTwoTopRight->colour = -0x7f000001;
        middleTwoTopRight->specular = -0x1000000;
        *(float *)&middleTwoTopRight->u = leftUCur + widthInTextureKept;
        middleTwoTopRight->v = *(int *)&topV;
        middleTwoLowerRight = discPictureBottomRight->currentVertices + 3;
        *(int *)&middleTwoLowerRight->x = 0x44020000;
        middleTwoLowerRight->y = (float)curPictureTop + 256.0f + 44.0f;
        middleTwoLowerRight->z = depthValue;
        middleTwoLowerRight->rhw = 0x3f800000;
        middleTwoLowerRight->colour = -0x7f000001;
        middleTwoLowerRight->specular = -0x1000000;
        *(float *)&middleTwoLowerRight->u = leftUCur + widthInTextureKept;
        *(float *)&middleTwoLowerRight->v = topV + textureBottomValue;
    }
    textureBottomValue = 0.578125f;
    widthInTextureKept = 1.0f;
    if (ReserveSpritePrimitives(1, discMessageLeft)) {
        thisBottomOneTopLeft = discMessageLeft->currentVertices;
        thisBottomOneTopLeft->x = 120.0f;
        thisBottomOneTopLeft->y = (float)curPictureTop + 300.0f;
        *(int *)((char *)thisBottomOneTopLeft + 8) = depthValue;
        *(float *)&thisBottomOneTopLeft->rhw = 1.0f;
        thisBottomOneTopLeft->colour = 0x80ffffff;
        *(float *)&thisBottomOneTopLeft->specular = -1.7014118e+38f;
        *(float *)&thisBottomOneTopLeft->u = leftUCur;
        *(float *)&thisBottomOneTopLeft->v = topV;
        bottomOneBottomLeft = discMessageLeft->currentVertices + 1;
        *(int *)&bottomOneBottomLeft->x = 0x42f00000;
        bottomOneBottomLeft->y = (float)curPictureTop + 300.0f + 148.0f;
        bottomOneBottomLeft->z = depthValue;
        bottomOneBottomLeft->rhw = 0x3f800000;
        bottomOneBottomLeft->colour = -0x7f000001;
        bottomOneBottomLeft->specular = -0x1000000;
        bottomOneBottomLeft->u = *(int *)&leftUCur;
        *(float *)&bottomOneBottomLeft->v = topV + textureBottomValue;
        thisBottomOneTopRight = discMessageLeft->currentVertices + 2;
        *(int *)&thisBottomOneTopRight->x = 0x43bc0000;
        thisBottomOneTopRight->y = (float)curPictureTop + 300.0f;
        thisBottomOneTopRight->z = depthValue;
        thisBottomOneTopRight->rhw = 0x3f800000;
        thisBottomOneTopRight->colour = -0x7f000001;
        thisBottomOneTopRight->specular = -0x1000000;
        *(float *)&thisBottomOneTopRight->u = leftUCur + widthInTextureKept;
        thisBottomOneTopRight->v = *(int *)&topV;
        bottomOneLowerRight = discMessageLeft->currentVertices + 3;
        *(int *)&bottomOneLowerRight->x = 0x43bc0000;
        bottomOneLowerRight->y = (float)curPictureTop + 300.0f + 148.0f;
        bottomOneLowerRight->z = depthValue;
        bottomOneLowerRight->rhw = 0x3f800000;
        bottomOneLowerRight->colour = -0x7f000001;
        bottomOneLowerRight->specular = -0x1000000;
        *(float *)&bottomOneLowerRight->u = leftUCur + widthInTextureKept;
        *(float *)&bottomOneLowerRight->v = topV + textureBottomValue;
    }
    widthInTextureKept = 0.5625f;
    if (ReserveSpritePrimitives(1, discMessageRight)) {
        theBottomTwoTopLeft = discMessageRight->currentVertices;
        theBottomTwoTopLeft->x = 376.0f;
        theBottomTwoTopLeft->y = (float)curPictureTop + 300.0f;
        *(int *)((char *)theBottomTwoTopLeft + 8) = depthValue;
        *(float *)&theBottomTwoTopLeft->rhw = 1.0f;
        theBottomTwoTopLeft->colour = 0x80ffffff;
        *(float *)&theBottomTwoTopLeft->specular = -1.7014118e+38f;
        *(float *)&theBottomTwoTopLeft->u = leftUCur;
        *(float *)&theBottomTwoTopLeft->v = topV;
        bottomTwoBottomLeft = discMessageRight->currentVertices + 1;
        *(int *)&bottomTwoBottomLeft->x = 0x43bc0000;
        bottomTwoBottomLeft->y = (float)curPictureTop + 300.0f + 148.0f;
        bottomTwoBottomLeft->z = depthValue;
        bottomTwoBottomLeft->rhw = 0x3f800000;
        bottomTwoBottomLeft->colour = -0x7f000001;
        bottomTwoBottomLeft->specular = -0x1000000;
        bottomTwoBottomLeft->u = *(int *)&leftUCur;
        *(float *)&bottomTwoBottomLeft->v = topV + textureBottomValue;
        thisBottomTwoTopRight = discMessageRight->currentVertices + 2;
        *(int *)&thisBottomTwoTopRight->x = 0x44020000;
        thisBottomTwoTopRight->y = (float)curPictureTop + 300.0f;
        thisBottomTwoTopRight->z = depthValue;
        thisBottomTwoTopRight->rhw = 0x3f800000;
        thisBottomTwoTopRight->colour = -0x7f000001;
        thisBottomTwoTopRight->specular = -0x1000000;
        *(float *)&thisBottomTwoTopRight->u = leftUCur + widthInTextureKept;
        thisBottomTwoTopRight->v = *(int *)&topV;
        bottomTwoBottomRightUsed = discMessageRight->currentVertices + 3;
        *(int *)&bottomTwoBottomRightUsed->x = 0x44020000;
        bottomTwoBottomRightUsed->y = (float)curPictureTop + 300.0f + 148.0f;
        bottomTwoBottomRightUsed->z = depthValue;
        bottomTwoBottomRightUsed->rhw = 0x3f800000;
        bottomTwoBottomRightUsed->colour = -0x7f000001;
        bottomTwoBottomRightUsed->specular = -0x1000000;
        *(float *)&bottomTwoBottomRightUsed->u = leftUCur + widthInTextureKept;
        *(float *)&bottomTwoBottomRightUsed->v = topV + textureBottomValue;
    }
}

/* WHAT IT DOES: Loads the picture and the message that ask for another disc.
 * HOW: Chooses one of nine characters by the timer of the game. At the full size the picture
 *      has four parts and the message for the wanted disc two; else one each. They come from
 *      the archive cd/disc_us.lgp. A plain shape without a texture is made for the fade.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0040414A ff7 LoadDiscPictures */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void LoadDiscPictures(void)
{
    int screenMode;
    int thisTextureName;
    u32 timerTicks;
    int myOptions[9];
    int textureFolder;
    int notUsed[7];
    int isFromArchive;
    int thisArchive;
    int changesNameHeld;
    int textureFlags;
    int shapeColour;
    int unused[6];
    int pictureFlagsUsed;
    int curCharacterIndex;
    GraphicsState *graphicsState;
    int messageUsed[64];
    int path[64];

    graphicsState = GetGraphicsState();
    screenMode = ReadScreenSizeMode();
    timerTicks = GetGameTimerTicks();
    curCharacterIndex = timerTicks % 9;
    strcpy((char *)path, (const char *)GetDataPath());
    strcat((char *)path, (const char *)"cd/disc_us.lgp");
    if (!OpenArchive((char *)path, 16)) {
        sprintf((int)messageUsed, (int)"Failed to load: %s\n", (int)path);
        LogText((char *)messageUsed);
    }
    SetSourceConversion(0);
    InitBlendLoadOptions(4, (GraphicsLoadOptions *)myOptions);
    isFromArchive = 1;
    thisArchive = 16;
    changesNameHeld = 0;
    textureFolder = (int)discTextureFolder;
    if (screenMode == 2) {
        curCharacterIndex *= 4;
        SetLoadBlendMode(4, (GraphicsLoadOptions *)myOptions);
        thisTextureName = discPictureNames[curCharacterIndex];
        curCharacterIndex++;
        discPictureTopLeft = CreateSprite(1, 12, (GraphicsLoadOptions *)myOptions, (char *)thisTextureName, (SoftwareRenderer *)graphicsState->spriteKit);
        thisTextureName = discPictureNames[curCharacterIndex];
        curCharacterIndex++;
        discPictureTopRight = CreateSprite(1, 12, (GraphicsLoadOptions *)myOptions, (char *)thisTextureName, (SoftwareRenderer *)graphicsState->spriteKit);
        thisTextureName = discPictureNames[curCharacterIndex];
        curCharacterIndex++;
        discPictureBottomLeft = CreateSprite(1, 12, (GraphicsLoadOptions *)myOptions, (char *)thisTextureName, (SoftwareRenderer *)graphicsState->spriteKit);
        thisTextureName = discPictureNames[curCharacterIndex];
        curCharacterIndex++;
        discPictureBottomRight = CreateSprite(1, 12, (GraphicsLoadOptions *)myOptions, (char *)thisTextureName, (SoftwareRenderer *)graphicsState->spriteKit);
        textureFlags |= 1;
        shapeColour = -0xebebec;
        if (requiredDisc == 1) {
            thisTextureName = discOneMessageLeft;
            discMessageLeft = CreateSprite(1, 12, (GraphicsLoadOptions *)myOptions, (char *)thisTextureName, (SoftwareRenderer *)graphicsState->spriteKit);
            thisTextureName = discOneMessageRight;
            discMessageRight = CreateSprite(1, 12, (GraphicsLoadOptions *)myOptions, (char *)thisTextureName, (SoftwareRenderer *)graphicsState->spriteKit);
        } else if (requiredDisc == 2) {
            thisTextureName = discTwoMessageLeft;
            discMessageLeft = CreateSprite(1, 12, (GraphicsLoadOptions *)myOptions, (char *)thisTextureName, (SoftwareRenderer *)graphicsState->spriteKit);
            thisTextureName = discTwoMessageRight;
            discMessageRight = CreateSprite(1, 12, (GraphicsLoadOptions *)myOptions, (char *)thisTextureName, (SoftwareRenderer *)graphicsState->spriteKit);
        } else if (requiredDisc == 3) {
            thisTextureName = discThreeMessageLeft;
            discMessageLeft = CreateSprite(1, 12, (GraphicsLoadOptions *)myOptions, (char *)thisTextureName, (SoftwareRenderer *)graphicsState->spriteKit);
            thisTextureName = discThreeMessageRight;
            discMessageRight = CreateSprite(1, 12, (GraphicsLoadOptions *)myOptions, (char *)thisTextureName, (SoftwareRenderer *)graphicsState->spriteKit);
        }
    } else {
        SetLoadBlendMode(4, (GraphicsLoadOptions *)myOptions);
        thisTextureName = discPictureNamesSmall[curCharacterIndex];
        discPictureSmall = CreateSprite(1, 12, (GraphicsLoadOptions *)myOptions, (char *)thisTextureName, (SoftwareRenderer *)graphicsState->spriteKit);
        if (requiredDisc == 1) {
            thisTextureName = discOneMessageSmall;
        } else if (requiredDisc == 2) {
            thisTextureName = discTwoMessageSmall;
        } else if (requiredDisc == 3) {
            thisTextureName = discThreeMessageSmall;
        }
        discMessageSmall = CreateSprite(1, 12, (GraphicsLoadOptions *)myOptions, (char *)thisTextureName, (SoftwareRenderer *)graphicsState->spriteKit);
    }
    pictureFlagsUsed |= 0x4000;
    SetLoadBlendMode(0, (GraphicsLoadOptions *)myOptions);
    discFadeSheet = CreateSprite(0, 8, (GraphicsLoadOptions *)myOptions, 0, (SoftwareRenderer *)graphicsState->spriteKit);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Begins the screen that asks for another disc.
 * HOW: Sets the edges of the picture for its size, asks for a fade in and a later fade out and
 *      loads the pictures. While this screen is there, the message box for a removed disc stays
 *      away.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00404688 ff7 EnterDiscChange */
void EnterDiscChange(void)
{
    int screenMode;

    screenMode = ReadScreenSizeMode();
    strncpy((int)discDriveLetter, discDrive, 2);
    discFadeInRunning = 1;
    discFadeOutPending = 1;
    isDiscChangeOpen = 1;
    discFadeOutBlackness = 0;
    discFadeInBlackness = 255;
    if (!screenMode) {
        discScreenLeft = 0;
        discScreenTop = 0;
        discScreenWidth = 320;
        discScreenHeight = 240;
    } else if (screenMode == 1) {
        discScreenLeft = 160;
        discScreenTop = 120;
        discScreenWidth = 320;
        discScreenHeight = 240;
    } else {
        discScreenLeft = 0;
        discScreenTop = 0;
        discScreenWidth = 640;
        discScreenHeight = 480;
    }
    LoadDiscPictures();
}

/* WHAT IT DOES: Ends the screen that asks for another disc.
 * HOW: Opens the archives on the new disc again, frees the pictures and goes back to the mode
 *      that was interrupted.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0040476C ff7 LeaveDiscChange */
void LeaveDiscChange(void)
{
    int partIndex;

    OpenGameArchives();
    for (partIndex = 0; partIndex < 6; partIndex++) {
        FreeSpriteAt((int *)((int)&discPictureTopLeft + partIndex * 4));
    }
    FreeSpriteAt((int *)&discPictureSmall);
    FreeSpriteAt((int *)&discMessageSmall);
    FreeSpriteAt((int *)&discFadeSheet);
    currentGameMode = previousModule;
    previousModule = 12;
    CloseArchive(16);
    isDiscChangeOpen = 0;
}

/* WHAT IT DOES: Shows the request for another disc for one frame and looks whether the disc is
 *      there.
 * HOW: Clears the screen and draws the picture for its size. The fade in takes five frames. As
 *      soon as the right disc is found, the screen fades out in six frames and then asks for
 *      the main mode.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x004047F6 ff7 RunDiscChange */
void RunDiscChange(GraphicsState *graphics)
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
            FillDiscPictureLarge();
            DrawSpriteBlocks(discPictureTopLeft, graphics);
            DrawSpriteBlocks(discPictureTopRight, graphics);
            DrawSpriteBlocks(discPictureBottomLeft, graphics);
            DrawSpriteBlocks(discPictureBottomRight, graphics);
            DrawSpriteBlocks(discMessageLeft, graphics);
            DrawSpriteBlocks(discMessageRight, graphics);
        } else if (!sizeMode) {
            FillDiscPictureSmall();
            DrawSpriteBlocks(discPictureSmall, graphics);
            DrawSpriteBlocks(discMessageSmall, graphics);
        } else if (sizeMode == 1) {
            FillDiscPictureCentred();
            DrawSpriteBlocks(discPictureSmall, graphics);
            DrawSpriteBlocks(discMessageSmall, graphics);
        }
        if (GetInsertedDisc() == requiredDisc && discFadeOutPending) {
            FillDiscFadeSheet(discFadeOutBlackness);
            StartDrawPass(1, graphics);
            DrawSpriteBlocks(discFadeSheet, graphics);
            discFadeOutBlackness += 51;
            if (discFadeOutBlackness > 255) {
                discFadeOutPending = 0;
                enterRoutine = (int)EnterMainMode;
                theFrameRoutine = (int)RunMainMode;
                mouseRoutine = (int)OnMainMouseMove;
                keyRoutineHere = (int)OnMainKey;
                leaveRoutine = (int)LeaveMainMode;
                RequestGameMode((int)thisRoutines, graphics);
            }
        }
        if (discFadeInRunning) {
            FillDiscFadeSheet(discFadeInBlackness);
            StartDrawPass(1, graphics);
            DrawSpriteBlocks(discFadeSheet, graphics);
            discFadeInBlackness -= 51;
            if (discFadeInBlackness <= 0) {
                discFadeInRunning = 0;
            }
        }
        EndScene(graphics);
    }
}

/* WHAT IT DOES: Does nothing with the keys while the game asks for another disc.
 * HOW: It is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00404A73 ff7 OnDiscChangeKey */
void OnDiscChangeKey(void)
{
}

/* WHAT IT DOES: Does nothing with the mouse while the game asks for another disc.
 * HOW: It is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00404A78 ff7 OnDiscChangeMouse */
void OnDiscChangeMouse(void)
{
}

/* WHAT IT DOES: Tells which disc of the game lies in the drive.
 * HOW: Compares the name of the disc with those of the three game discs. Windows is told not to
 *      show its own message for an empty drive.
 * Entry: nothing.
 * Exit: returns 1 to 3, or 0 for another disc or none. */
/* @implements 0x00404A7D ff7 GetInsertedDisc */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int GetInsertedDisc(void)
{
    int unused[64];
    int discName[128];
    int wasRead;

    insertedDisc = 0;
    strncpy((int)discDriveLetter, discDrive, 2);
    SetErrorMode(1);
    wasRead = GetVolumeInformationA(discDrive, (int)discName, 256, 0, 0, 0, 0, 0);
    if (wasRead) {
        if (!strcmp((const char *)discName, (const char *)"FF7DISC1")) {
            insertedDisc = 1;
        } else if (!strcmp((const char *)discName, (const char *)"FF7DISC2")) {
            insertedDisc = 2;
        } else if (!strcmp((const char *)discName, (const char *)"FF7DISC3")) {
            insertedDisc = 3;
        }
    }
    return insertedDisc;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Asks for the game disc again when it is taken out in the middle of the game.
 * HOW: Only the message for a removed device, 0x8004, counts, and only while the screen for a
 *      change of disc is not up. It shows a box that names the disc, writes its number to the
 *      registry and runs cdcheck.exe until that ends, which holds the whole game. The record
 *      for the start of that program is cleared and gets its size.
 * Entry: the kind of change; the graphics record, which is not used.
 * Exit: nothing. */
/* @implements 0x00404B4A ff7 OnDiscMessage */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void OnDiscMessage(int changeKind, int graphics)
{
    int registryKey;
    int theWantedDisc;
    int startupInfo;
    int startupReservedWord;
    int startupDesktop;
    int notUsed[8];
    int startupFlags;
    s16 showWords[2];
    int theStartupReservedEnd;
    int thisUnused[3];
    int thisFailed;
    int statusHeld;
    int theValueName;
    s16 valueNameEndUsed[2];
    int unused;
    int messageUsed[64];
    int theCheckProcess;
    int checkThread;
    int theCheckProcessId;
    int checkThreadIdUsed;
    int oneProgramPath[64];

    if (isDiscChangeOpen || changeKind == 0x8000) {
    } else if (changeKind == 0x8004) {
        startupInfo = 0;
        memset(&startupReservedWord, 0, 64);
        theCheckProcess = 0;
        memset(&checkThread, 0, 12);
        thisFailed = 1;
        theValueName = wantedDiscValueName;
        valueNameEndUsed[0] = wantedDiscValueNameRest;
        *(u8 *)((char *)valueNameEndUsed + 2) = wantedDiscValueNameEnd;
        isDiscChangeOpen = 0;
        sprintf((int)messageUsed, (int)"Please insert Disc %i to continue.", requiredDisc);
        ShowNoticeBox((s8 *)messageUsed);
        statusHeld = RegOpenKeyExA(-0x7ffffffe, (int)wantedDiscKey, 0, 0x20006, (int)&registryKey);
        if (!statusHeld) {
            thisFailed = 1;
            theWantedDisc = requiredDisc;
            statusHeld = RegSetValueExA(registryKey, (int)&theValueName, 0, 4, (int)&theWantedDisc, 4);
            if (!statusHeld) {
                thisFailed = 0;
            }
            statusHeld = RegCloseKey(registryKey);
        }
        startupInfo = 68;
        startupReservedWord = 0;
        theStartupReservedEnd = 0;
        showWords[1] = 0;
        startupDesktop = 0;
        startupFlags = 0;
        strcpy((char *)oneProgramPath, (const char *)installPath);
        strcat((char *)oneProgramPath, (const char *)"cdcheck.exe");
        CreateProcessA(0, (int)oneProgramPath, 0, 0, 1, 32, 0, 0, (int)&startupInfo, (int)&theCheckProcess);
        WaitForSingleObject(theCheckProcess, -1);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
