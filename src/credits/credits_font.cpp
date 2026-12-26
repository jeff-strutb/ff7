#include "game.h"

/* WHAT IT DOES: Sets the area that is covered with black.
 * HOW: Keeps the edges; right and lower edge are worked out from the size.
 * Entry: left and upper edge, width and height.
 * Exit: nothing. */
/* @implements 0x007A0900 ff7 SetCreditsCover */
void SetCreditsCover(int left, int top, int width, int height)
{
    creditsCoverLeft = left;
    creditsCoverTop = top;
    creditsCoverRight = left + width;
    creditsCoverBottom = top + height;
}

/* WHAT IT DOES: Starts to take the black off an area of the picture.
 * HOW: Begins fully black; the step is negative.
 * Entry: how much the strength of the black falls in a frame, of 255.
 * Exit: nothing. */
/* @implements 0x007A092D ff7 UncoverCredits */
void UncoverCredits(int step)
{
    creditsCoverStep = -step;
    creditsCoverStrength = 255;
    creditsCoverFades = 1;
}

/* WHAT IT DOES: Starts to darken an area of the picture to black.
 * HOW: Begins without any black; the step is positive.
 * Entry: how much the strength of the black grows in a frame, of 255.
 * Exit: nothing. */
/* @implements 0x007A0950 ff7 CoverCredits */
void CoverCredits(int step)
{
    creditsCoverStep = step;
    creditsCoverStrength = 0;
    creditsCoverFades = 1;
}

/* WHAT IT DOES: Tells whether the black area still gets lighter or darker.
 * HOW: Gives the noted value.
 * Entry: nothing.
 * Exit: 1 while it goes on, else 0. */
/* @implements 0x007A0971 ff7 IsCreditsCoverFading */
int IsCreditsCoverFading(void)
{
    return creditsCoverFades;
}

/* WHAT IT DOES: Moves the black area on by one step and draws it.
 * HOW: The strength is held between 0 and 255, and at either end the fading is over. A black
 *      rectangle with that strength lies in front of everything. Once the fading is over
 *      nothing is drawn.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007A097B ff7 DrawCreditsCover */
void DrawCreditsCover(void)
{
    ScreenVertex *lowerRight;
    ScreenVertex *curUpperRight;
    ScreenVertex *corner2;
    ScreenVertex *upperLeft;
    int blackColour[1];

    if (creditsCoverFades) {
        *(u8 *)blackColour = 0;
        *(u8 *)((char *)blackColour + 1) = blackColour[0];
        *(u8 *)((char *)blackColour + 2) = *(u8 *)((char *)blackColour + 1);
        creditsCoverStrength += creditsCoverStep;
        if (creditsCoverStrength < 0) {
            creditsCoverFades = 0;
            *(u8 *)((char *)blackColour + 3) = 0;
        } else if (creditsCoverStrength > 255) {
            creditsCoverFades = 0;
            *(u8 *)((char *)blackColour + 3) = 255;
        } else {
            *(u8 *)((char *)blackColour + 3) = creditsCoverStrength;
        }
        if (ReserveSpritePrimitives(1, creditsCoverSprite)) {
            upperLeft = creditsCoverSprite->currentVertices;
            upperLeft->x = (float)creditsCoverLeft;
            upperLeft->y = (float)creditsCoverTop;
            upperLeft->z = 0;
            upperLeft->rhw = 0x3f800000;
            upperLeft->colour = blackColour[0];
            upperLeft->specular = -0x1000000;
            corner2 = creditsCoverSprite->currentVertices + 1;
            corner2->x = (float)creditsCoverLeft;
            corner2->y = (float)creditsCoverBottom;
            corner2->z = 0;
            corner2->rhw = 0x3f800000;
            corner2->colour = blackColour[0];
            corner2->specular = -0x1000000;
            curUpperRight = creditsCoverSprite->currentVertices + 2;
            curUpperRight->x = (float)creditsCoverRight;
            curUpperRight->y = (float)creditsCoverTop;
            curUpperRight->z = 0;
            curUpperRight->rhw = 0x3f800000;
            curUpperRight->colour = blackColour[0];
            curUpperRight->specular = -0x1000000;
            lowerRight = creditsCoverSprite->currentVertices + 3;
            lowerRight->x = (float)creditsCoverRight;
            lowerRight->y = (float)creditsCoverBottom;
            lowerRight->z = 0;
            lowerRight->rhw = 0x3f800000;
            lowerRight->colour = blackColour[0];
            lowerRight->specular = -0x1000000;
        }
    }
}

/* WHAT IT DOES: Draws the picture behind the names in the large size.
 * HOW: Six pictures cover 640 by 480: two of 256 and one of 128 in width, in an upper row of
 *      256 and a lower one of 224. All have the depth 0.2 and the palette 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007A0B3B ff7 DrawCreditsBackdrop */
void DrawCreditsBackdrop(void)
{
    ScreenVertex *lowerRight6;
    ScreenVertex *upperRight6Kept;
    ScreenVertex *thisLowerLeft6;
    ScreenVertex *curUpperLeft6;
    ScreenVertex *lowerRight5;
    ScreenVertex *corner19;
    ScreenVertex *myCorner18;
    ScreenVertex *theUpperLeft5;
    ScreenVertex *lowerRight4;
    ScreenVertex *upperRight4Kept;
    ScreenVertex *theLowerLeft4;
    ScreenVertex *theUpperLeft4;
    ScreenVertex *lowerRight3;
    ScreenVertex *myUpperRight3;
    ScreenVertex *curLowerLeft3;
    ScreenVertex *theUpperLeft3;
    ScreenVertex *lowerRight2;
    ScreenVertex *corner7;
    ScreenVertex *lowerLeft2;
    ScreenVertex *thisCorner5;
    BackdropLowerRight *corner4;
    BackdropUpperRight *upperRight1;
    BackdropLowerLeft *corner2;
    BackdropUpperLeft *upperLeft1;
    float heightV;
    float width_u;
    int depthValue;
    float topV;
    float leftUCur;

    depthValue = 0x3e4ccccd;
    topV = 0.0f;
    leftUCur = topV;
    heightV = 1.0f;
    width_u = heightV;
    if (ReserveSpritePrimitives(1, (DrawingList *)creditsBackSprites[0])) {
        upperLeft1 = (BackdropUpperLeft *)*(int *)((char *)creditsBackSprites[0] + 112);
        upperLeft1->x = 0;
        upperLeft1->y = 0;
        upperLeft1->z = depthValue;
        upperLeft1->rhw = 0x3f800000;
        upperLeft1->colour = -0x7f000001;
        upperLeft1->specular = -0x1000000;
        upperLeft1->u = *(int *)&leftUCur;
        upperLeft1->v = *(int *)&topV;
        corner2 = (BackdropLowerLeft *)(*(int *)((char *)creditsBackSprites[0] + 112) + 32);
        corner2->x = 0;
        corner2->y = 0x43800000;
        corner2->z = depthValue;
        corner2->rhw = 0x3f800000;
        corner2->colour = -0x7f000001;
        corner2->specular = -0x1000000;
        corner2->u = *(int *)&leftUCur;
        corner2->v = topV + heightV;
        upperRight1 = (BackdropUpperRight *)(*(int *)((char *)creditsBackSprites[0] + 112) + 64);
        upperRight1->x = 0x43800000;
        upperRight1->y = 0;
        upperRight1->z = depthValue;
        upperRight1->rhw = 0x3f800000;
        upperRight1->colour = -0x7f000001;
        upperRight1->specular = -0x1000000;
        upperRight1->u = leftUCur + width_u;
        upperRight1->v = *(int *)&topV;
        corner4 = (BackdropLowerRight *)(*(int *)((char *)creditsBackSprites[0] + 112) + 96);
        corner4->x = 0x43800000;
        corner4->y = 0x43800000;
        corner4->z = depthValue;
        corner4->rhw = 0x3f800000;
        corner4->colour = -0x7f000001;
        corner4->specular = -0x1000000;
        corner4->u = leftUCur + width_u;
        corner4->v = topV + heightV;
        *(u8 *)*(int *)((char *)creditsBackSprites[0] + 120) = 0;
        *(int *)((char *)creditsBackSprites[0] + 124) = 0;
    }
    if (ReserveSpritePrimitives(1, creditsBackSprite2)) {
        thisCorner5 = creditsBackSprite2->currentVertices;
        thisCorner5->x = 256.0f;
        thisCorner5->y = 0.0f;
        thisCorner5->z = depthValue;
        thisCorner5->rhw = 0x3f800000;
        thisCorner5->colour = -0x7f000001;
        thisCorner5->specular = -0x1000000;
        thisCorner5->u = *(int *)&leftUCur;
        thisCorner5->v = *(int *)&topV;
        lowerLeft2 = creditsBackSprite2->currentVertices + 1;
        *(int *)&lowerLeft2->x = 0x43800000;
        *(int *)&lowerLeft2->y = 0x43800000;
        lowerLeft2->z = depthValue;
        lowerLeft2->rhw = 0x3f800000;
        lowerLeft2->colour = -0x7f000001;
        lowerLeft2->specular = -0x1000000;
        lowerLeft2->u = *(int *)&leftUCur;
        *(float *)&lowerLeft2->v = topV + heightV;
        corner7 = creditsBackSprite2->currentVertices + 2;
        *(int *)&corner7->x = 0x44000000;
        *(int *)&corner7->y = 0;
        corner7->z = depthValue;
        corner7->rhw = 0x3f800000;
        corner7->colour = -0x7f000001;
        corner7->specular = -0x1000000;
        *(float *)&corner7->u = leftUCur + width_u;
        corner7->v = *(int *)&topV;
        lowerRight2 = creditsBackSprite2->currentVertices + 3;
        *(int *)&lowerRight2->x = 0x44000000;
        *(int *)&lowerRight2->y = 0x43800000;
        lowerRight2->z = depthValue;
        lowerRight2->rhw = 0x3f800000;
        lowerRight2->colour = -0x7f000001;
        lowerRight2->specular = -0x1000000;
        *(float *)&lowerRight2->u = leftUCur + width_u;
        *(float *)&lowerRight2->v = topV + heightV;
        *creditsBackSprite2->currentPalette = 0;
        creditsBackSprite2->lastPalette = 0;
    }
    if (ReserveSpritePrimitives(1, creditsBackSprite3)) {
        theUpperLeft3 = creditsBackSprite3->currentVertices;
        *(int *)&theUpperLeft3->x = 0x44000000;
        *(int *)&theUpperLeft3->y = 0;
        theUpperLeft3->z = depthValue;
        theUpperLeft3->rhw = 0x3f800000;
        theUpperLeft3->colour = -0x7f000001;
        theUpperLeft3->specular = -0x1000000;
        theUpperLeft3->u = *(int *)&leftUCur;
        theUpperLeft3->v = *(int *)&topV;
        curLowerLeft3 = creditsBackSprite3->currentVertices + 1;
        *(int *)&curLowerLeft3->x = 0x44000000;
        *(int *)&curLowerLeft3->y = 0x43800000;
        curLowerLeft3->z = depthValue;
        curLowerLeft3->rhw = 0x3f800000;
        curLowerLeft3->colour = -0x7f000001;
        curLowerLeft3->specular = -0x1000000;
        curLowerLeft3->u = *(int *)&leftUCur;
        *(float *)&curLowerLeft3->v = topV + heightV;
        myUpperRight3 = creditsBackSprite3->currentVertices + 2;
        *(int *)&myUpperRight3->x = 0x44200000;
        *(int *)&myUpperRight3->y = 0;
        myUpperRight3->z = depthValue;
        myUpperRight3->rhw = 0x3f800000;
        myUpperRight3->colour = -0x7f000001;
        myUpperRight3->specular = -0x1000000;
        *(float *)&myUpperRight3->u = leftUCur + width_u;
        myUpperRight3->v = *(int *)&topV;
        lowerRight3 = creditsBackSprite3->currentVertices + 3;
        *(int *)&lowerRight3->x = 0x44200000;
        *(int *)&lowerRight3->y = 0x43800000;
        lowerRight3->z = depthValue;
        lowerRight3->rhw = 0x3f800000;
        lowerRight3->colour = -0x7f000001;
        lowerRight3->specular = -0x1000000;
        *(float *)&lowerRight3->u = leftUCur + width_u;
        *(float *)&lowerRight3->v = topV + heightV;
        *creditsBackSprite3->currentPalette = 0;
        creditsBackSprite3->lastPalette = 0;
    }
    heightV = 0.875f;
    if (ReserveSpritePrimitives(1, creditsBackSprite4)) {
        theUpperLeft4 = creditsBackSprite4->currentVertices;
        *(int *)&theUpperLeft4->x = 0;
        *(int *)&theUpperLeft4->y = 0x43800000;
        theUpperLeft4->z = depthValue;
        theUpperLeft4->rhw = 0x3f800000;
        theUpperLeft4->colour = -0x7f000001;
        theUpperLeft4->specular = -0x1000000;
        theUpperLeft4->u = *(int *)&leftUCur;
        theUpperLeft4->v = *(int *)&topV;
        theLowerLeft4 = creditsBackSprite4->currentVertices + 1;
        *(int *)&theLowerLeft4->x = 0;
        *(int *)&theLowerLeft4->y = 0x43f00000;
        theLowerLeft4->z = depthValue;
        theLowerLeft4->rhw = 0x3f800000;
        theLowerLeft4->colour = -0x7f000001;
        theLowerLeft4->specular = -0x1000000;
        theLowerLeft4->u = *(int *)&leftUCur;
        *(float *)&theLowerLeft4->v = topV + heightV;
        upperRight4Kept = creditsBackSprite4->currentVertices + 2;
        *(int *)&upperRight4Kept->x = 0x43800000;
        *(int *)&upperRight4Kept->y = 0x43800000;
        upperRight4Kept->z = depthValue;
        upperRight4Kept->rhw = 0x3f800000;
        upperRight4Kept->colour = -0x7f000001;
        upperRight4Kept->specular = -0x1000000;
        *(float *)&upperRight4Kept->u = leftUCur + width_u;
        upperRight4Kept->v = *(int *)&topV;
        lowerRight4 = creditsBackSprite4->currentVertices + 3;
        *(int *)&lowerRight4->x = 0x43800000;
        *(int *)&lowerRight4->y = 0x43f00000;
        lowerRight4->z = depthValue;
        lowerRight4->rhw = 0x3f800000;
        lowerRight4->colour = -0x7f000001;
        lowerRight4->specular = -0x1000000;
        *(float *)&lowerRight4->u = leftUCur + width_u;
        *(float *)&lowerRight4->v = topV + heightV;
        *creditsBackSprite4->currentPalette = 0;
        creditsBackSprite4->lastPalette = 0;
    }
    if (ReserveSpritePrimitives(1, creditsBackSprite5)) {
        theUpperLeft5 = creditsBackSprite5->currentVertices;
        *(int *)&theUpperLeft5->x = 0x43800000;
        *(int *)&theUpperLeft5->y = 0x43800000;
        theUpperLeft5->z = depthValue;
        theUpperLeft5->rhw = 0x3f800000;
        theUpperLeft5->colour = -0x7f000001;
        theUpperLeft5->specular = -0x1000000;
        theUpperLeft5->u = *(int *)&leftUCur;
        theUpperLeft5->v = *(int *)&topV;
        myCorner18 = creditsBackSprite5->currentVertices + 1;
        *(int *)&myCorner18->x = 0x43800000;
        *(int *)&myCorner18->y = 0x43f00000;
        myCorner18->z = depthValue;
        myCorner18->rhw = 0x3f800000;
        myCorner18->colour = -0x7f000001;
        myCorner18->specular = -0x1000000;
        myCorner18->u = *(int *)&leftUCur;
        *(float *)&myCorner18->v = topV + heightV;
        corner19 = creditsBackSprite5->currentVertices + 2;
        *(int *)&corner19->x = 0x44000000;
        *(int *)&corner19->y = 0x43800000;
        corner19->z = depthValue;
        corner19->rhw = 0x3f800000;
        corner19->colour = -0x7f000001;
        corner19->specular = -0x1000000;
        *(float *)&corner19->u = leftUCur + width_u;
        corner19->v = *(int *)&topV;
        lowerRight5 = creditsBackSprite5->currentVertices + 3;
        *(int *)&lowerRight5->x = 0x44000000;
        *(int *)&lowerRight5->y = 0x43f00000;
        lowerRight5->z = depthValue;
        lowerRight5->rhw = 0x3f800000;
        lowerRight5->colour = -0x7f000001;
        lowerRight5->specular = -0x1000000;
        *(float *)&lowerRight5->u = leftUCur + width_u;
        *(float *)&lowerRight5->v = topV + heightV;
        *creditsBackSprite5->currentPalette = 0;
        creditsBackSprite5->lastPalette = 0;
    }
    if (ReserveSpritePrimitives(1, creditsBackSprite6)) {
        curUpperLeft6 = creditsBackSprite6->currentVertices;
        *(int *)&curUpperLeft6->x = 0x44000000;
        *(int *)&curUpperLeft6->y = 0x43800000;
        curUpperLeft6->z = depthValue;
        curUpperLeft6->rhw = 0x3f800000;
        curUpperLeft6->colour = -0x7f000001;
        curUpperLeft6->specular = -0x1000000;
        curUpperLeft6->u = *(int *)&leftUCur;
        curUpperLeft6->v = *(int *)&topV;
        thisLowerLeft6 = creditsBackSprite6->currentVertices + 1;
        *(int *)&thisLowerLeft6->x = 0x44000000;
        *(int *)&thisLowerLeft6->y = 0x43f00000;
        thisLowerLeft6->z = depthValue;
        thisLowerLeft6->rhw = 0x3f800000;
        thisLowerLeft6->colour = -0x7f000001;
        thisLowerLeft6->specular = -0x1000000;
        thisLowerLeft6->u = *(int *)&leftUCur;
        *(float *)&thisLowerLeft6->v = topV + heightV;
        upperRight6Kept = creditsBackSprite6->currentVertices + 2;
        *(int *)&upperRight6Kept->x = 0x44200000;
        *(int *)&upperRight6Kept->y = 0x43800000;
        upperRight6Kept->z = depthValue;
        upperRight6Kept->rhw = 0x3f800000;
        upperRight6Kept->colour = -0x7f000001;
        upperRight6Kept->specular = -0x1000000;
        *(float *)&upperRight6Kept->u = leftUCur + width_u;
        upperRight6Kept->v = *(int *)&topV;
        lowerRight6 = creditsBackSprite6->currentVertices + 3;
        *(int *)&lowerRight6->x = 0x44200000;
        *(int *)&lowerRight6->y = 0x43f00000;
        lowerRight6->z = depthValue;
        lowerRight6->rhw = 0x3f800000;
        lowerRight6->colour = -0x7f000001;
        lowerRight6->specular = -0x1000000;
        *(float *)&lowerRight6->u = leftUCur + width_u;
        *(float *)&lowerRight6->v = topV + heightV;
        *creditsBackSprite6->currentPalette = 0;
        creditsBackSprite6->lastPalette = 0;
    }
}

/* WHAT IT DOES: Draws the picture behind the names in the small size.
 * HOW: Two pictures of 256 and 64 in width cover 320 by 240 from the corner of the picture on.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007A1549 ff7 DrawSmallCreditsBackdrop */
void DrawSmallCreditsBackdrop(void)
{
    ScreenVertex *lowerRight2;
    ScreenVertex *corner7;
    ScreenVertex *lowerLeft2;
    ScreenVertex *thisCorner5;
    ScreenVertex *corner4;
    ScreenVertex *upperRight1;
    ScreenVertex *corner2;
    ScreenVertex *upperLeft1Held;
    float theTextureHeight;
    float textureWidthHeld;
    int depth;
    int screenY;
    int theScreenX;
    float topV;
    float leftUCur;

    depth = 0x3e4ccccd;
    theScreenX = creditsLeft;
    screenY = creditsTop;
    topV = 0.0f;
    leftUCur = topV;
    textureWidthHeld = 1.0f;
    theTextureHeight = 0.9375f;
    if (ReserveSpritePrimitives(1, (DrawingList *)creditsBackSprites[0])) {
        upperLeft1Held = (ScreenVertex *)*(int *)((char *)creditsBackSprites[0] + 112);
        upperLeft1Held->x = (float)theScreenX;
        upperLeft1Held->y = (float)screenY;
        upperLeft1Held->z = depth;
        upperLeft1Held->rhw = 0x3f800000;
        upperLeft1Held->colour = -0x7f000001;
        upperLeft1Held->specular = -0x1000000;
        upperLeft1Held->u = *(int *)&leftUCur;
        upperLeft1Held->v = *(int *)&topV;
        corner2 = (ScreenVertex *)(*(int *)((char *)creditsBackSprites[0] + 112) + 32);
        corner2->x = (float)theScreenX;
        corner2->y = (float)screenY + 240.0f;
        corner2->z = depth;
        corner2->rhw = 0x3f800000;
        corner2->colour = -0x7f000001;
        corner2->specular = -0x1000000;
        corner2->u = *(int *)&leftUCur;
        *(float *)&corner2->v = topV + theTextureHeight;
        upperRight1 = (ScreenVertex *)(*(int *)((char *)creditsBackSprites[0] + 112) + 64);
        upperRight1->x = (float)theScreenX + 256.0f;
        upperRight1->y = (float)screenY;
        upperRight1->z = depth;
        upperRight1->rhw = 0x3f800000;
        upperRight1->colour = -0x7f000001;
        upperRight1->specular = -0x1000000;
        *(float *)&upperRight1->u = leftUCur + textureWidthHeld;
        upperRight1->v = *(int *)&topV;
        corner4 = (ScreenVertex *)(*(int *)((char *)creditsBackSprites[0] + 112) + 96);
        corner4->x = (float)theScreenX + 256.0f;
        corner4->y = (float)screenY + 240.0f;
        corner4->z = depth;
        corner4->rhw = 0x3f800000;
        corner4->colour = -0x7f000001;
        corner4->specular = -0x1000000;
        *(float *)&corner4->u = leftUCur + textureWidthHeld;
        *(float *)&corner4->v = topV + theTextureHeight;
        *(u8 *)*(int *)((char *)creditsBackSprites[0] + 120) = 0;
        *(int *)((char *)creditsBackSprites[0] + 124) = 0;
    }
    theScreenX += 256;
    if (ReserveSpritePrimitives(1, creditsBackSprite2)) {
        thisCorner5 = creditsBackSprite2->currentVertices;
        thisCorner5->x = (float)theScreenX;
        thisCorner5->y = (float)screenY;
        thisCorner5->z = depth;
        thisCorner5->rhw = 0x3f800000;
        thisCorner5->colour = -0x7f000001;
        thisCorner5->specular = -0x1000000;
        thisCorner5->u = *(int *)&leftUCur;
        thisCorner5->v = *(int *)&topV;
        lowerLeft2 = creditsBackSprite2->currentVertices + 1;
        lowerLeft2->x = (float)theScreenX;
        lowerLeft2->y = (float)screenY + 240.0f;
        lowerLeft2->z = depth;
        lowerLeft2->rhw = 0x3f800000;
        lowerLeft2->colour = -0x7f000001;
        lowerLeft2->specular = -0x1000000;
        lowerLeft2->u = *(int *)&leftUCur;
        *(float *)&lowerLeft2->v = topV + theTextureHeight;
        corner7 = creditsBackSprite2->currentVertices + 2;
        corner7->x = (float)theScreenX + 64.0f;
        corner7->y = (float)screenY;
        corner7->z = depth;
        corner7->rhw = 0x3f800000;
        corner7->colour = -0x7f000001;
        corner7->specular = -0x1000000;
        *(float *)&corner7->u = leftUCur + textureWidthHeld;
        corner7->v = *(int *)&topV;
        lowerRight2 = creditsBackSprite2->currentVertices + 3;
        lowerRight2->x = (float)theScreenX + 64.0f;
        lowerRight2->y = (float)screenY + 240.0f;
        lowerRight2->z = depth;
        lowerRight2->rhw = 0x3f800000;
        lowerRight2->colour = -0x7f000001;
        lowerRight2->specular = -0x1000000;
        *(float *)&lowerRight2->u = leftUCur + textureWidthHeld;
        *(float *)&lowerRight2->v = topV + theTextureHeight;
        *creditsBackSprite2->currentPalette = 0;
        creditsBackSprite2->lastPalette = 0;
    }
}

/* WHAT IT DOES: Draws the title of the game in the large size.
 * HOW: The upper part is 640 wide and 256 high from line 20 on and comes from three pictures.
 *      The lower part, 64 high, comes from the third and the fourth.
 * Entry: how strong it is: 0 not to be seen, 255 full.
 * Exit: nothing. */
/* @implements 0x007A18FC ff7 DrawCreditsLogo */
void DrawCreditsLogo(u8 strength)
{
    ScreenVertex *lowerRight5;
    ScreenVertex *corner19;
    ScreenVertex *myCorner18;
    ScreenVertex *theUpperLeft5;
    ScreenVertex *lowerRight4;
    ScreenVertex *upperRight4Kept;
    ScreenVertex *theLowerLeft4;
    ScreenVertex *theUpperLeft4;
    ScreenVertex *lowerRight3;
    ScreenVertex *myUpperRight3;
    ScreenVertex *curLowerLeft3;
    ScreenVertex *theUpperLeft3;
    ScreenVertex *lowerRight2;
    ScreenVertex *corner7;
    ScreenVertex *lowerLeft2;
    ScreenVertex *thisCorner5;
    LogoLowerRight *corner4;
    LogoUpperRight *upperRight1;
    LogoLowerLeft *corner2;
    LogoUpperLeft *upperLeft1;
    float heightV;
    int logoColourArea[1];
    float width_u;
    int depthValue;
    float topV;
    float leftUCur;

    depthValue = 0x3dcccccd;
    topV = 0.0f;
    leftUCur = topV;
    heightV = 1.0f;
    width_u = heightV;
    logoColourArea[0] = -1;
    *(u8 *)((char *)logoColourArea + 3) = strength;
    if (ReserveSpritePrimitives(1, (DrawingList *)creditsLogoSprites[0])) {
        upperLeft1 = (LogoUpperLeft *)*(int *)((char *)creditsLogoSprites[0] + 112);
        upperLeft1->x = 0;
        upperLeft1->y = 0x41a00000;
        upperLeft1->z = depthValue;
        upperLeft1->rhw = 0x3f800000;
        upperLeft1->colour = logoColourArea[0];
        upperLeft1->specular = -0x1000000;
        upperLeft1->u = *(int *)&leftUCur;
        upperLeft1->v = *(int *)&topV;
        corner2 = (LogoLowerLeft *)(*(int *)((char *)creditsLogoSprites[0] + 112) + 32);
        corner2->x = 0;
        corner2->y = 0x438a0000;
        corner2->z = depthValue;
        corner2->rhw = 0x3f800000;
        corner2->colour = logoColourArea[0];
        corner2->specular = -0x1000000;
        corner2->u = *(int *)&leftUCur;
        corner2->v = topV + heightV;
        upperRight1 = (LogoUpperRight *)(*(int *)((char *)creditsLogoSprites[0] + 112) + 64);
        upperRight1->x = 0x43800000;
        upperRight1->y = 0x41a00000;
        upperRight1->z = depthValue;
        upperRight1->rhw = 0x3f800000;
        upperRight1->colour = logoColourArea[0];
        upperRight1->specular = -0x1000000;
        upperRight1->u = leftUCur + width_u;
        upperRight1->v = *(int *)&topV;
        corner4 = (LogoLowerRight *)(*(int *)((char *)creditsLogoSprites[0] + 112) + 96);
        corner4->x = 0x43800000;
        corner4->y = 0x438a0000;
        corner4->z = depthValue;
        corner4->rhw = 0x3f800000;
        corner4->colour = logoColourArea[0];
        corner4->specular = -0x1000000;
        corner4->u = leftUCur + width_u;
        corner4->v = topV + heightV;
        *(u8 *)*(int *)((char *)creditsLogoSprites[0] + 120) = 0;
        *(int *)((char *)creditsLogoSprites[0] + 124) = 0;
    }
    if (ReserveSpritePrimitives(1, creditsLogoSprite2)) {
        thisCorner5 = creditsLogoSprite2->currentVertices;
        *(int *)&thisCorner5->x = 0x43800000;
        *(int *)&thisCorner5->y = 0x41a00000;
        thisCorner5->z = depthValue;
        thisCorner5->rhw = 0x3f800000;
        thisCorner5->colour = logoColourArea[0];
        thisCorner5->specular = -0x1000000;
        thisCorner5->u = *(int *)&leftUCur;
        thisCorner5->v = *(int *)&topV;
        lowerLeft2 = creditsLogoSprite2->currentVertices + 1;
        *(int *)&lowerLeft2->x = 0x43800000;
        *(int *)&lowerLeft2->y = 0x438a0000;
        lowerLeft2->z = depthValue;
        lowerLeft2->rhw = 0x3f800000;
        lowerLeft2->colour = logoColourArea[0];
        lowerLeft2->specular = -0x1000000;
        lowerLeft2->u = *(int *)&leftUCur;
        *(float *)&lowerLeft2->v = topV + heightV;
        corner7 = creditsLogoSprite2->currentVertices + 2;
        *(int *)&corner7->x = 0x44000000;
        *(int *)&corner7->y = 0x41a00000;
        corner7->z = depthValue;
        corner7->rhw = 0x3f800000;
        corner7->colour = logoColourArea[0];
        corner7->specular = -0x1000000;
        *(float *)&corner7->u = leftUCur + width_u;
        corner7->v = *(int *)&topV;
        lowerRight2 = creditsLogoSprite2->currentVertices + 3;
        *(int *)&lowerRight2->x = 0x44000000;
        *(int *)&lowerRight2->y = 0x438a0000;
        lowerRight2->z = depthValue;
        lowerRight2->rhw = 0x3f800000;
        lowerRight2->colour = logoColourArea[0];
        lowerRight2->specular = -0x1000000;
        *(float *)&lowerRight2->u = leftUCur + width_u;
        *(float *)&lowerRight2->v = topV + heightV;
        *creditsLogoSprite2->currentPalette = 0;
        creditsLogoSprite2->lastPalette = 0;
    }
    if (ReserveSpritePrimitives(2, creditsLogoSprite3)) {
        width_u = 0.5f;
        theUpperLeft3 = creditsLogoSprite3->currentVertices;
        *(int *)&theUpperLeft3->x = 0x44000000;
        *(int *)&theUpperLeft3->y = 0x41a00000;
        theUpperLeft3->z = depthValue;
        theUpperLeft3->rhw = 0x3f800000;
        theUpperLeft3->colour = logoColourArea[0];
        theUpperLeft3->specular = -0x1000000;
        theUpperLeft3->u = *(int *)&leftUCur;
        theUpperLeft3->v = *(int *)&topV;
        curLowerLeft3 = creditsLogoSprite3->currentVertices + 1;
        *(int *)&curLowerLeft3->x = 0x44000000;
        *(int *)&curLowerLeft3->y = 0x438a0000;
        curLowerLeft3->z = depthValue;
        curLowerLeft3->rhw = 0x3f800000;
        curLowerLeft3->colour = logoColourArea[0];
        curLowerLeft3->specular = -0x1000000;
        curLowerLeft3->u = *(int *)&leftUCur;
        *(float *)&curLowerLeft3->v = topV + heightV;
        myUpperRight3 = creditsLogoSprite3->currentVertices + 2;
        *(int *)&myUpperRight3->x = 0x44200000;
        *(int *)&myUpperRight3->y = 0x41a00000;
        myUpperRight3->z = depthValue;
        myUpperRight3->rhw = 0x3f800000;
        myUpperRight3->colour = logoColourArea[0];
        myUpperRight3->specular = -0x1000000;
        *(float *)&myUpperRight3->u = leftUCur + width_u;
        myUpperRight3->v = *(int *)&topV;
        lowerRight3 = creditsLogoSprite3->currentVertices + 3;
        *(int *)&lowerRight3->x = 0x44200000;
        *(int *)&lowerRight3->y = 0x438a0000;
        lowerRight3->z = depthValue;
        lowerRight3->rhw = 0x3f800000;
        lowerRight3->colour = logoColourArea[0];
        lowerRight3->specular = -0x1000000;
        *(float *)&lowerRight3->u = leftUCur + width_u;
        *(float *)&lowerRight3->v = topV + heightV;
        *creditsLogoSprite3->currentPalette = 0;
        creditsLogoSprite3->lastPalette = 0;
        *(int *)((char *)creditsLogoSprite3 + 112) += creditsLogoSprite3->vertexBytes;
        creditsLogoSprite3->currentPalette++;
        leftUCur = 0.5f;
        heightV = 0.25f;
        theUpperLeft4 = creditsLogoSprite3->currentVertices;
        *(int *)&theUpperLeft4->x = 0x43000000;
        *(int *)&theUpperLeft4->y = 0x438a0000;
        theUpperLeft4->z = depthValue;
        theUpperLeft4->rhw = 0x3f800000;
        theUpperLeft4->colour = logoColourArea[0];
        theUpperLeft4->specular = -0x1000000;
        theUpperLeft4->u = *(int *)&leftUCur;
        theUpperLeft4->v = *(int *)&topV;
        theLowerLeft4 = creditsLogoSprite3->currentVertices + 1;
        *(int *)&theLowerLeft4->x = 0x43000000;
        *(int *)&theLowerLeft4->y = 0x43aa0000;
        theLowerLeft4->z = depthValue;
        theLowerLeft4->rhw = 0x3f800000;
        theLowerLeft4->colour = logoColourArea[0];
        theLowerLeft4->specular = -0x1000000;
        theLowerLeft4->u = *(int *)&leftUCur;
        *(float *)&theLowerLeft4->v = topV + heightV;
        upperRight4Kept = creditsLogoSprite3->currentVertices + 2;
        *(int *)&upperRight4Kept->x = 0x43800000;
        *(int *)&upperRight4Kept->y = 0x438a0000;
        upperRight4Kept->z = depthValue;
        upperRight4Kept->rhw = 0x3f800000;
        upperRight4Kept->colour = logoColourArea[0];
        upperRight4Kept->specular = -0x1000000;
        *(float *)&upperRight4Kept->u = leftUCur + width_u;
        upperRight4Kept->v = *(int *)&topV;
        lowerRight4 = creditsLogoSprite3->currentVertices + 3;
        *(int *)&lowerRight4->x = 0x43800000;
        *(int *)&lowerRight4->y = 0x43aa0000;
        lowerRight4->z = depthValue;
        lowerRight4->rhw = 0x3f800000;
        lowerRight4->colour = logoColourArea[0];
        lowerRight4->specular = -0x1000000;
        *(float *)&lowerRight4->u = leftUCur + width_u;
        *(float *)&lowerRight4->v = topV + heightV;
        *creditsLogoSprite3->currentPalette = 0;
        creditsLogoSprite3->lastPalette = 0;
    }
    if (ReserveSpritePrimitives(1, creditsLogoSprite4)) {
        topV = 0.0f;
        leftUCur = topV;
        width_u = 0.25f;
        theUpperLeft5 = creditsLogoSprite4->currentVertices;
        *(int *)&theUpperLeft5->x = 0x43800000;
        *(int *)&theUpperLeft5->y = 0x438a0000;
        theUpperLeft5->z = depthValue;
        theUpperLeft5->rhw = 0x3f800000;
        theUpperLeft5->colour = logoColourArea[0];
        theUpperLeft5->specular = -0x1000000;
        theUpperLeft5->u = *(int *)&leftUCur;
        theUpperLeft5->v = *(int *)&topV;
        myCorner18 = creditsLogoSprite4->currentVertices + 1;
        *(int *)&myCorner18->x = 0x43800000;
        *(int *)&myCorner18->y = 0x43aa0000;
        myCorner18->z = depthValue;
        myCorner18->rhw = 0x3f800000;
        myCorner18->colour = logoColourArea[0];
        myCorner18->specular = -0x1000000;
        myCorner18->u = *(int *)&leftUCur;
        *(float *)&myCorner18->v = topV + heightV;
        corner19 = creditsLogoSprite4->currentVertices + 2;
        *(int *)&corner19->x = 0x43a00000;
        *(int *)&corner19->y = 0x438a0000;
        corner19->z = depthValue;
        corner19->rhw = 0x3f800000;
        corner19->colour = logoColourArea[0];
        corner19->specular = -0x1000000;
        *(float *)&corner19->u = leftUCur + width_u;
        corner19->v = *(int *)&topV;
        lowerRight5 = creditsLogoSprite4->currentVertices + 3;
        *(int *)&lowerRight5->x = 0x43a00000;
        *(int *)&lowerRight5->y = 0x43aa0000;
        lowerRight5->z = depthValue;
        lowerRight5->rhw = 0x3f800000;
        lowerRight5->colour = logoColourArea[0];
        lowerRight5->specular = -0x1000000;
        *(float *)&lowerRight5->u = leftUCur + width_u;
        *(float *)&lowerRight5->v = topV + heightV;
        *creditsLogoSprite4->currentPalette = 0;
        creditsLogoSprite4->lastPalette = 0;
    }
}

/* WHAT IT DOES: Draws the title of the game in the small size.
 * HOW: One picture holds it in three pieces: 256 by 128, 64 by 128 to the right of it, and 96
 *      by 32 below.
 * Entry: how strong it is: 0 not to be seen, 255 full.
 * Exit: nothing. */
/* @implements 0x007A2197 ff7 DrawSmallCreditsLogo */
void DrawSmallCreditsLogo(u8 strength)
{
    ScreenVertex *lowerRight3;
    ScreenVertex *myUpperRight3;
    ScreenVertex *curLowerLeft3;
    ScreenVertex *theUpperLeft3;
    ScreenVertex *lowerRight2;
    ScreenVertex *corner7;
    ScreenVertex *lowerLeft2;
    ScreenVertex *thisCorner5;
    ScreenVertex *corner4;
    ScreenVertex *upperRight1;
    ScreenVertex *corner2;
    ScreenVertex *upperLeft1Held;
    float theTextureHeight;
    int colourStore[1];
    float textureWidthHeld;
    int depth;
    int screenY;
    int theScreenX;
    float topV;
    float leftUCur;

    depth = 0x3dcccccd;
    theScreenX = creditsLeft;
    screenY = creditsTop;
    topV = 0.0f;
    leftUCur = topV;
    textureWidthHeld = 1.0f;
    theTextureHeight = 0.5f;
    colourStore[0] = -1;
    *(u8 *)((char *)colourStore + 3) = strength;
    if (ReserveSpritePrimitives(3, (DrawingList *)creditsLogoSprites[0])) {
        upperLeft1Held = (ScreenVertex *)*(int *)((char *)creditsLogoSprites[0] + 112);
        upperLeft1Held->x = (float)theScreenX;
        upperLeft1Held->y = (float)screenY + 10.0f;
        upperLeft1Held->z = depth;
        upperLeft1Held->rhw = 0x3f800000;
        upperLeft1Held->colour = colourStore[0];
        upperLeft1Held->specular = -0x1000000;
        upperLeft1Held->u = *(int *)&leftUCur;
        upperLeft1Held->v = *(int *)&topV;
        corner2 = (ScreenVertex *)(*(int *)((char *)creditsLogoSprites[0] + 112) + 32);
        corner2->x = (float)theScreenX;
        corner2->y = (float)screenY + 10.0f + 128.0f;
        corner2->z = depth;
        corner2->rhw = 0x3f800000;
        corner2->colour = colourStore[0];
        corner2->specular = -0x1000000;
        corner2->u = *(int *)&leftUCur;
        *(float *)&corner2->v = topV + theTextureHeight;
        upperRight1 = (ScreenVertex *)(*(int *)((char *)creditsLogoSprites[0] + 112) + 64);
        upperRight1->x = (float)theScreenX + 256.0f;
        upperRight1->y = (float)screenY + 10.0f;
        upperRight1->z = depth;
        upperRight1->rhw = 0x3f800000;
        upperRight1->colour = colourStore[0];
        upperRight1->specular = -0x1000000;
        *(float *)&upperRight1->u = leftUCur + textureWidthHeld;
        upperRight1->v = *(int *)&topV;
        corner4 = (ScreenVertex *)(*(int *)((char *)creditsLogoSprites[0] + 112) + 96);
        corner4->x = (float)theScreenX + 256.0f;
        corner4->y = (float)screenY + 10.0f + 128.0f;
        corner4->z = depth;
        corner4->rhw = 0x3f800000;
        corner4->colour = colourStore[0];
        corner4->specular = -0x1000000;
        *(float *)&corner4->u = leftUCur + textureWidthHeld;
        *(float *)&corner4->v = topV + theTextureHeight;
        *(u8 *)*(int *)((char *)creditsLogoSprites[0] + 120) = 0;
        *(int *)((char *)creditsLogoSprites[0] + 124) = 0;
        *(int *)((char *)creditsLogoSprites[0] + 112) += *(int *)((char *)creditsLogoSprites[0] + 64);
        (*(int *)((char *)creditsLogoSprites[0] + 120))++;
        topV = 0.5f;
        textureWidthHeld = 0.25f;
        theTextureHeight = 0.5f;
        thisCorner5 = (ScreenVertex *)*(int *)((char *)creditsLogoSprites[0] + 112);
        thisCorner5->x = (float)theScreenX + 256.0f;
        thisCorner5->y = (float)screenY + 10.0f;
        thisCorner5->z = depth;
        thisCorner5->rhw = 0x3f800000;
        thisCorner5->colour = colourStore[0];
        thisCorner5->specular = -0x1000000;
        thisCorner5->u = *(int *)&leftUCur;
        thisCorner5->v = *(int *)&topV;
        lowerLeft2 = (ScreenVertex *)(*(int *)((char *)creditsLogoSprites[0] + 112) + 32);
        lowerLeft2->x = (float)theScreenX + 256.0f;
        lowerLeft2->y = (float)screenY + 10.0f + 128.0f;
        lowerLeft2->z = depth;
        lowerLeft2->rhw = 0x3f800000;
        lowerLeft2->colour = colourStore[0];
        lowerLeft2->specular = -0x1000000;
        lowerLeft2->u = *(int *)&leftUCur;
        *(float *)&lowerLeft2->v = topV + theTextureHeight;
        corner7 = (ScreenVertex *)(*(int *)((char *)creditsLogoSprites[0] + 112) + 64);
        corner7->x = (float)theScreenX + 256.0f + 64.0f;
        corner7->y = (float)screenY + 10.0f;
        corner7->z = depth;
        corner7->rhw = 0x3f800000;
        corner7->colour = colourStore[0];
        corner7->specular = -0x1000000;
        *(float *)&corner7->u = leftUCur + textureWidthHeld;
        corner7->v = *(int *)&topV;
        lowerRight2 = (ScreenVertex *)(*(int *)((char *)creditsLogoSprites[0] + 112) + 96);
        lowerRight2->x = (float)theScreenX + 256.0f + 64.0f;
        lowerRight2->y = (float)screenY + 10.0f + 128.0f;
        lowerRight2->z = depth;
        lowerRight2->rhw = 0x3f800000;
        lowerRight2->colour = colourStore[0];
        lowerRight2->specular = -0x1000000;
        *(float *)&lowerRight2->u = leftUCur + textureWidthHeld;
        *(float *)&lowerRight2->v = topV + theTextureHeight;
        *(u8 *)*(int *)((char *)creditsLogoSprites[0] + 120) = 0;
        *(int *)((char *)creditsLogoSprites[0] + 124) = 0;
        *(int *)((char *)creditsLogoSprites[0] + 112) += *(int *)((char *)creditsLogoSprites[0] + 64);
        (*(int *)((char *)creditsLogoSprites[0] + 120))++;
        leftUCur = 0.25f;
        textureWidthHeld = 0.375f;
        theTextureHeight = 0.125f;
        theUpperLeft3 = (ScreenVertex *)*(int *)((char *)creditsLogoSprites[0] + 112);
        theUpperLeft3->x = (float)theScreenX + 64.0f;
        theUpperLeft3->y = (float)screenY + 10.0f + 128.0f;
        theUpperLeft3->z = depth;
        theUpperLeft3->rhw = 0x3f800000;
        theUpperLeft3->colour = colourStore[0];
        theUpperLeft3->specular = -0x1000000;
        theUpperLeft3->u = *(int *)&leftUCur;
        theUpperLeft3->v = *(int *)&topV;
        curLowerLeft3 = (ScreenVertex *)(*(int *)((char *)creditsLogoSprites[0] + 112) + 32);
        curLowerLeft3->x = (float)theScreenX + 64.0f;
        curLowerLeft3->y = (float)screenY + 10.0f + 128.0f + 32.0f;
        curLowerLeft3->z = depth;
        curLowerLeft3->rhw = 0x3f800000;
        curLowerLeft3->colour = colourStore[0];
        curLowerLeft3->specular = -0x1000000;
        curLowerLeft3->u = *(int *)&leftUCur;
        *(float *)&curLowerLeft3->v = topV + theTextureHeight;
        myUpperRight3 = (ScreenVertex *)(*(int *)((char *)creditsLogoSprites[0] + 112) + 64);
        myUpperRight3->x = (float)theScreenX + 64.0f + 96.0f;
        myUpperRight3->y = (float)screenY + 10.0f + 128.0f;
        myUpperRight3->z = depth;
        myUpperRight3->rhw = 0x3f800000;
        myUpperRight3->colour = colourStore[0];
        myUpperRight3->specular = -0x1000000;
        *(float *)&myUpperRight3->u = leftUCur + textureWidthHeld;
        myUpperRight3->v = *(int *)&topV;
        lowerRight3 = (ScreenVertex *)(*(int *)((char *)creditsLogoSprites[0] + 112) + 96);
        lowerRight3->x = (float)theScreenX + 64.0f + 96.0f;
        lowerRight3->y = (float)screenY + 10.0f + 128.0f + 32.0f;
        lowerRight3->z = depth;
        lowerRight3->rhw = 0x3f800000;
        lowerRight3->colour = colourStore[0];
        lowerRight3->specular = -0x1000000;
        *(float *)&lowerRight3->u = leftUCur + textureWidthHeld;
        *(float *)&lowerRight3->v = topV + theTextureHeight;
        *(u8 *)*(int *)((char *)creditsLogoSprites[0] + 120) = 0;
        *(int *)((char *)creditsLogoSprites[0] + 124) = 0;
    }
}

/* WHAT IT DOES: Draws the line below the title of the game in the large size.
 * HOW: It is 320 by 32 at 160 by 408 and comes in two pieces from the third and the fourth
 *      picture of the title.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007A27D8 ff7 DrawCreditsLowerLine */
void DrawCreditsLowerLine(void)
{
    ScreenVertex *lowerRight2;
    ScreenVertex *corner7;
    ScreenVertex *lowerLeft2;
    ScreenVertex *thisCorner5;
    ScreenVertex *corner4;
    ScreenVertex *upperRight1;
    ScreenVertex *corner2;
    ScreenVertex *upperLeft1;
    float heightV;
    float width_u;
    int depthValue;
    float topV;
    float leftUCur;

    depthValue = 0x3dcccccd;
    if (ReserveSpritePrimitives(1, creditsLogoSprite3)) {
        leftUCur = 0.5f;
        topV = 0.375f;
        width_u = 0.5f;
        heightV = 0.125f;
        upperLeft1 = creditsLogoSprite3->currentVertices;
        *(int *)&upperLeft1->x = 0x43200000;
        *(int *)&upperLeft1->y = 0x43cc0000;
        upperLeft1->z = depthValue;
        upperLeft1->rhw = 0x3f800000;
        upperLeft1->colour = -1;
        upperLeft1->specular = -0x1000000;
        upperLeft1->u = *(int *)&leftUCur;
        upperLeft1->v = *(int *)&topV;
        corner2 = creditsLogoSprite3->currentVertices + 1;
        *(int *)&corner2->x = 0x43200000;
        *(int *)&corner2->y = 0x43dc0000;
        corner2->z = depthValue;
        corner2->rhw = 0x3f800000;
        corner2->colour = -1;
        corner2->specular = -0x1000000;
        corner2->u = *(int *)&leftUCur;
        *(float *)&corner2->v = topV + heightV;
        upperRight1 = creditsLogoSprite3->currentVertices + 2;
        *(int *)&upperRight1->x = 0x43900000;
        *(int *)&upperRight1->y = 0x43cc0000;
        upperRight1->z = depthValue;
        upperRight1->rhw = 0x3f800000;
        upperRight1->colour = -1;
        upperRight1->specular = -0x1000000;
        *(float *)&upperRight1->u = leftUCur + width_u;
        upperRight1->v = *(int *)&topV;
        corner4 = creditsLogoSprite3->currentVertices + 3;
        *(int *)&corner4->x = 0x43900000;
        *(int *)&corner4->y = 0x43dc0000;
        corner4->z = depthValue;
        corner4->rhw = 0x3f800000;
        corner4->colour = -1;
        corner4->specular = -0x1000000;
        *(float *)&corner4->u = leftUCur + width_u;
        *(float *)&corner4->v = topV + heightV;
        *creditsLogoSprite3->currentPalette = 0;
        creditsLogoSprite3->lastPalette = 0;
    }
    if (ReserveSpritePrimitives(1, creditsLogoSprite4)) {
        leftUCur = 0.0f;
        topV = 0.375f;
        width_u = 0.75f;
        heightV = 0.125f;
        thisCorner5 = creditsLogoSprite4->currentVertices;
        *(int *)&thisCorner5->x = 0x43900000;
        *(int *)&thisCorner5->y = 0x43cc0000;
        thisCorner5->z = depthValue;
        thisCorner5->rhw = 0x3f800000;
        thisCorner5->colour = -1;
        thisCorner5->specular = -0x1000000;
        thisCorner5->u = *(int *)&leftUCur;
        thisCorner5->v = *(int *)&topV;
        lowerLeft2 = creditsLogoSprite4->currentVertices + 1;
        *(int *)&lowerLeft2->x = 0x43900000;
        *(int *)&lowerLeft2->y = 0x43dc0000;
        lowerLeft2->z = depthValue;
        lowerLeft2->rhw = 0x3f800000;
        lowerLeft2->colour = -1;
        lowerLeft2->specular = -0x1000000;
        lowerLeft2->u = *(int *)&leftUCur;
        *(float *)&lowerLeft2->v = topV + heightV;
        corner7 = creditsLogoSprite4->currentVertices + 2;
        *(int *)&corner7->x = 0x43f00000;
        *(int *)&corner7->y = 0x43cc0000;
        corner7->z = depthValue;
        corner7->rhw = 0x3f800000;
        corner7->colour = -1;
        corner7->specular = -0x1000000;
        *(float *)&corner7->u = leftUCur + width_u;
        corner7->v = *(int *)&topV;
        lowerRight2 = creditsLogoSprite4->currentVertices + 3;
        *(int *)&lowerRight2->x = 0x43f00000;
        *(int *)&lowerRight2->y = 0x43dc0000;
        lowerRight2->z = depthValue;
        lowerRight2->rhw = 0x3f800000;
        lowerRight2->colour = -1;
        lowerRight2->specular = -0x1000000;
        *(float *)&lowerRight2->u = leftUCur + width_u;
        *(float *)&lowerRight2->v = topV + heightV;
        *creditsLogoSprite4->currentPalette = 0;
        creditsLogoSprite4->lastPalette = 0;
    }
}

/* WHAT IT DOES: Draws the line below the title of the game in the small size.
 * HOW: It is 160 by 16 at 80 by 204 and comes from the picture of the title.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007A2B6A ff7 DrawSmallCreditsLowerLine */
void DrawSmallCreditsLowerLine(void)
{
    ScreenVertex *lowerRight;
    ScreenVertex *curUpperRight;
    ScreenVertex *corner2;
    ScreenVertex *upperLeft;
    float theTextureHeight;
    float textureWidthHeld;
    int depth;
    int screenY;
    int theScreenX;
    float topV;
    float leftUCur;

    depth = 0x3dcccccd;
    theScreenX = creditsLeft;
    screenY = creditsTop;
    if (ReserveSpritePrimitives(1, (DrawingList *)creditsLogoSprites[0])) {
        leftUCur = 0.25f;
        topV = 0.6875f;
        textureWidthHeld = 0.625f;
        theTextureHeight = 0.0625f;
        upperLeft = (ScreenVertex *)*(int *)((char *)creditsLogoSprites[0] + 112);
        upperLeft->x = (float)theScreenX + 80.0f;
        upperLeft->y = (float)screenY + 204.0f;
        upperLeft->z = depth;
        upperLeft->rhw = 0x3f800000;
        upperLeft->colour = -1;
        upperLeft->specular = -0x1000000;
        upperLeft->u = *(int *)&leftUCur;
        upperLeft->v = *(int *)&topV;
        corner2 = (ScreenVertex *)(*(int *)((char *)creditsLogoSprites[0] + 112) + 32);
        corner2->x = (float)theScreenX + 80.0f;
        corner2->y = (float)screenY + 204.0f + 16.0f;
        corner2->z = depth;
        corner2->rhw = 0x3f800000;
        corner2->colour = -1;
        corner2->specular = -0x1000000;
        corner2->u = *(int *)&leftUCur;
        *(float *)&corner2->v = topV + theTextureHeight;
        curUpperRight = (ScreenVertex *)(*(int *)((char *)creditsLogoSprites[0] + 112) + 64);
        curUpperRight->x = (float)theScreenX + 80.0f + 160.0f;
        curUpperRight->y = (float)screenY + 204.0f;
        curUpperRight->z = depth;
        curUpperRight->rhw = 0x3f800000;
        curUpperRight->colour = -1;
        curUpperRight->specular = -0x1000000;
        *(float *)&curUpperRight->u = leftUCur + textureWidthHeld;
        curUpperRight->v = *(int *)&topV;
        lowerRight = (ScreenVertex *)(*(int *)((char *)creditsLogoSprites[0] + 112) + 96);
        lowerRight->x = (float)theScreenX + 80.0f + 160.0f;
        lowerRight->y = (float)screenY + 204.0f + 16.0f;
        lowerRight->z = depth;
        lowerRight->rhw = 0x3f800000;
        lowerRight->colour = -1;
        lowerRight->specular = -0x1000000;
        *(float *)&lowerRight->u = leftUCur + textureWidthHeld;
        *(float *)&lowerRight->v = topV + theTextureHeight;
        *(u8 *)*(int *)((char *)creditsLogoSprites[0] + 120) = 0;
        *(int *)((char *)creditsLogoSprites[0] + 124) = 0;
    }
}

/* WHAT IT DOES: Draws the last picture after the rolling names in the large size.
 * HOW: Its two halves lie one below the other in the file and are put side by side: 200 and 187
 *      wide and 32 high, at line 224. They overlap by 7.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007A2D8D ff7 DrawCreditsLastPicture */
void DrawCreditsLastPicture(void)
{
    ScreenVertex *lowerRight2;
    ScreenVertex *corner7;
    ScreenVertex *lowerLeft2;
    ScreenVertex *thisCorner5;
    ScreenVertex *corner4;
    ScreenVertex *upperRight1;
    ScreenVertex *corner2;
    ScreenVertex *upperLeft1;
    float heightV;
    float width_u;
    int depthValue;
    int rightXHeld;
    float topV;
    int leftX;
    float leftUCur;
    int firstWidth;

    depthValue = 0x3dcccccd;
    leftX = 131;
    rightXHeld = 324;
    firstWidth = 200;
    width_u = 0.78125f;
    if (ReserveSpritePrimitives(2, creditsLastSprite)) {
        topV = 0.0f;
        leftUCur = topV;
        heightV = 0.25f;
        upperLeft1 = creditsLastSprite->currentVertices;
        upperLeft1->x = (float)leftX;
        upperLeft1->y = 224.0f;
        upperLeft1->z = depthValue;
        upperLeft1->rhw = 0x3f800000;
        upperLeft1->colour = -0x7f000001;
        upperLeft1->specular = -0x1000000;
        upperLeft1->u = *(int *)&leftUCur;
        upperLeft1->v = *(int *)&topV;
        corner2 = creditsLastSprite->currentVertices + 1;
        corner2->x = (float)leftX;
        *(int *)&corner2->y = 0x43800000;
        corner2->z = depthValue;
        corner2->rhw = 0x3f800000;
        corner2->colour = -0x7f000001;
        corner2->specular = -0x1000000;
        corner2->u = *(int *)&leftUCur;
        *(float *)&corner2->v = topV + heightV;
        upperRight1 = creditsLastSprite->currentVertices + 2;
        upperRight1->x = (float)leftX + (float)firstWidth;
        *(int *)&upperRight1->y = 0x43600000;
        upperRight1->z = depthValue;
        upperRight1->rhw = 0x3f800000;
        upperRight1->colour = -0x7f000001;
        upperRight1->specular = -0x1000000;
        *(float *)&upperRight1->u = leftUCur + width_u;
        upperRight1->v = *(int *)&topV;
        corner4 = creditsLastSprite->currentVertices + 3;
        corner4->x = (float)leftX + (float)firstWidth;
        *(int *)&corner4->y = 0x43800000;
        corner4->z = depthValue;
        corner4->rhw = 0x3f800000;
        corner4->colour = -0x7f000001;
        corner4->specular = -0x1000000;
        *(float *)&corner4->u = leftUCur + width_u;
        *(float *)&corner4->v = topV + heightV;
        *creditsLastSprite->currentPalette = 0;
        creditsLastSprite->lastPalette = 0;
        *(int *)((char *)creditsLastSprite + 112) += creditsLastSprite->vertexBytes;
        creditsLastSprite->currentPalette++;
        topV = 0.25f;
        width_u = 0.73046875f;
        thisCorner5 = creditsLastSprite->currentVertices;
        thisCorner5->x = (float)rightXHeld;
        thisCorner5->y = 224.0f;
        thisCorner5->z = depthValue;
        thisCorner5->rhw = 0x3f800000;
        thisCorner5->colour = -0x7f000001;
        thisCorner5->specular = -0x1000000;
        thisCorner5->u = *(int *)&leftUCur;
        thisCorner5->v = *(int *)&topV;
        lowerLeft2 = creditsLastSprite->currentVertices + 1;
        lowerLeft2->x = (float)rightXHeld;
        *(int *)&lowerLeft2->y = 0x43800000;
        lowerLeft2->z = depthValue;
        lowerLeft2->rhw = 0x3f800000;
        lowerLeft2->colour = -0x7f000001;
        lowerLeft2->specular = -0x1000000;
        lowerLeft2->u = *(int *)&leftUCur;
        *(float *)&lowerLeft2->v = topV + heightV;
        corner7 = creditsLastSprite->currentVertices + 2;
        corner7->x = (float)rightXHeld + 187.0f;
        *(int *)&corner7->y = 0x43600000;
        corner7->z = depthValue;
        corner7->rhw = 0x3f800000;
        corner7->colour = -0x7f000001;
        corner7->specular = -0x1000000;
        *(float *)&corner7->u = leftUCur + width_u;
        corner7->v = *(int *)&topV;
        lowerRight2 = creditsLastSprite->currentVertices + 3;
        lowerRight2->x = (float)rightXHeld + 187.0f;
        *(int *)&lowerRight2->y = 0x43800000;
        lowerRight2->z = depthValue;
        lowerRight2->rhw = 0x3f800000;
        lowerRight2->colour = -0x7f000001;
        lowerRight2->specular = -0x1000000;
        *(float *)&lowerRight2->u = leftUCur + width_u;
        *(float *)&lowerRight2->v = topV + heightV;
        *creditsLastSprite->currentPalette = 0;
        creditsLastSprite->lastPalette = 0;
    }
}

/* WHAT IT DOES: Draws the last picture after the rolling names in the small size.
 * HOW: The lower half of the file holds it at half the size, again in two pieces: 100 and 94
 *      wide and 16 high, at line 112.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007A3144 ff7 DrawSmallCreditsLastPicture */
void DrawSmallCreditsLastPicture(void)
{
    ScreenVertex *lowerRight2;
    ScreenVertex *corner7;
    ScreenVertex *lowerLeft2;
    ScreenVertex *thisCorner5;
    ScreenVertex *corner4;
    ScreenVertex *oneUpperRight1;
    ScreenVertex *thisCorner2;
    ScreenVertex *corner1Kept;
    float myHeightV;
    float widthU;
    int screenDepth;
    int pictureTop;
    int pictureLeftHeld;
    int secondX;
    float topV;
    int leftX;
    float leftUCur;
    int firstWidth;

    screenDepth = 0x3dcccccd;
    pictureLeftHeld = creditsLeft;
    pictureTop = creditsTop;
    leftX = 67;
    secondX = 162;
    firstWidth = 100;
    widthU = 0.390625f;
    if (ReserveSpritePrimitives(2, creditsLastSprite)) {
        leftUCur = 0.0f;
        topV = 0.5f;
        myHeightV = 0.125f;
        corner1Kept = creditsLastSprite->currentVertices;
        corner1Kept->x = (float)pictureLeftHeld + (float)leftX;
        corner1Kept->y = (float)pictureTop + 112.0f;
        corner1Kept->z = screenDepth;
        corner1Kept->rhw = 0x3f800000;
        corner1Kept->colour = -0x7f000001;
        corner1Kept->specular = -0x1000000;
        corner1Kept->u = *(int *)&leftUCur;
        corner1Kept->v = *(int *)&topV;
        thisCorner2 = creditsLastSprite->currentVertices + 1;
        thisCorner2->x = (float)pictureLeftHeld + (float)leftX;
        thisCorner2->y = (float)pictureTop + 112.0f + 16.0f;
        thisCorner2->z = screenDepth;
        thisCorner2->rhw = 0x3f800000;
        thisCorner2->colour = -0x7f000001;
        thisCorner2->specular = -0x1000000;
        thisCorner2->u = *(int *)&leftUCur;
        *(float *)&thisCorner2->v = topV + myHeightV;
        oneUpperRight1 = creditsLastSprite->currentVertices + 2;
        oneUpperRight1->x = (float)pictureLeftHeld + (float)leftX + (float)firstWidth;
        oneUpperRight1->y = (float)pictureTop + 112.0f;
        oneUpperRight1->z = screenDepth;
        oneUpperRight1->rhw = 0x3f800000;
        oneUpperRight1->colour = -0x7f000001;
        oneUpperRight1->specular = -0x1000000;
        *(float *)&oneUpperRight1->u = leftUCur + widthU;
        oneUpperRight1->v = *(int *)&topV;
        corner4 = creditsLastSprite->currentVertices + 3;
        corner4->x = (float)pictureLeftHeld + (float)leftX + (float)firstWidth;
        corner4->y = (float)pictureTop + 112.0f + 16.0f;
        corner4->z = screenDepth;
        corner4->rhw = 0x3f800000;
        corner4->colour = -0x7f000001;
        corner4->specular = -0x1000000;
        *(float *)&corner4->u = leftUCur + widthU;
        *(float *)&corner4->v = topV + myHeightV;
        *creditsLastSprite->currentPalette = 0;
        creditsLastSprite->lastPalette = 0;
        *(int *)((char *)creditsLastSprite + 112) += creditsLastSprite->vertexBytes;
        creditsLastSprite->currentPalette++;
        topV = 0.625f;
        widthU = 0.3671875f;
        thisCorner5 = creditsLastSprite->currentVertices;
        thisCorner5->x = (float)pictureLeftHeld + (float)secondX;
        thisCorner5->y = (float)pictureTop + 112.0f;
        thisCorner5->z = screenDepth;
        thisCorner5->rhw = 0x3f800000;
        thisCorner5->colour = -0x7f000001;
        thisCorner5->specular = -0x1000000;
        thisCorner5->u = *(int *)&leftUCur;
        thisCorner5->v = *(int *)&topV;
        lowerLeft2 = creditsLastSprite->currentVertices + 1;
        lowerLeft2->x = (float)pictureLeftHeld + (float)secondX;
        lowerLeft2->y = (float)pictureTop + 112.0f + 16.0f;
        lowerLeft2->z = screenDepth;
        lowerLeft2->rhw = 0x3f800000;
        lowerLeft2->colour = -0x7f000001;
        lowerLeft2->specular = -0x1000000;
        lowerLeft2->u = *(int *)&leftUCur;
        *(float *)&lowerLeft2->v = topV + myHeightV;
        corner7 = creditsLastSprite->currentVertices + 2;
        corner7->x = (float)pictureLeftHeld + (float)secondX + 94.0f;
        corner7->y = (float)pictureTop + 112.0f;
        corner7->z = screenDepth;
        corner7->rhw = 0x3f800000;
        corner7->colour = -0x7f000001;
        corner7->specular = -0x1000000;
        *(float *)&corner7->u = leftUCur + widthU;
        corner7->v = *(int *)&topV;
        lowerRight2 = creditsLastSprite->currentVertices + 3;
        lowerRight2->x = (float)pictureLeftHeld + (float)secondX + 94.0f;
        lowerRight2->y = (float)pictureTop + 112.0f + 16.0f;
        lowerRight2->z = screenDepth;
        lowerRight2->rhw = 0x3f800000;
        lowerRight2->colour = -0x7f000001;
        lowerRight2->specular = -0x1000000;
        *(float *)&lowerRight2->u = leftUCur + widthU;
        *(float *)&lowerRight2->v = topV + myHeightV;
        *creditsLastSprite->currentPalette = 0;
        creditsLastSprite->lastPalette = 0;
    }
}

/* WHAT IT DOES: Sets up the black strips that uncover the last picture.
 * HOW: 76 strips stand side by side, each fully black. The first loses 40 in a frame and the
 *      later ones less and less, so the picture appears from left to right.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007A3566 ff7 SetupCreditsStrips */
void SetupCreditsStrips(void)
{
    int strip;
    int isSmall;

    isSmall = ReadScreenSizeMode() != 2;
    for (strip = 0; strip < 76; strip++) {
        creditsStrips[strip].strength = 255;
        creditsStrips[strip].step = -(76 - strip + 4) >> 1;
        creditsStrips[strip].isShown = 1;
    }
    creditsStrips[0].stripsLeft = 76;
    creditsStripLeft = (isSmall ? 66 : 131) + creditsLeft;
    creditsStripTop = (224 >> isSmall) + creditsTop;
    creditsStripWidth = isSmall ? 3 : 5;
    creditsStripHeight = 32 >> isSmall;
}

/* WHAT IT DOES: Draws the black strips over the last picture and moves them on by one step.
 * HOW: A strip that has lost all its black is left out from then on. The number of strips that
 *      are left stands in the first record.
 * Entry: nothing.
 * Exit: 1 when no strip is left, else 0. */
/* @implements 0x007A3632 ff7 DrawCreditsStrips */
int DrawCreditsStrips(void)
{
    ScreenVertex *lowerRightKept;
    ScreenVertex *theUpperRight;
    ScreenVertex *lowerLeft;
    ScreenVertex *theUpperLeft;
    int stripCount;
    int isDone;
    int theStrip;
    int screenY;
    int theScreenX;
    int blackColour[1];

    stripCount = creditsStrips[0].stripsLeft;
    isDone = 0;
    screenY = creditsStripTop;
    blackColour[0] = 0;
    if (stripCount > 0) {
        if (ReserveSpritePrimitives(stripCount, creditsCoverSprite)) {
            for (theStrip = 0; theStrip < 76; theStrip++) {
                if (!creditsStrips[theStrip].isShown) {
                    continue;
                }
                theScreenX = theStrip * creditsStripWidth + creditsStripLeft;
                *(u8 *)((char *)blackColour + 3) = creditsStrips[theStrip].strength;
                theUpperLeft = creditsCoverSprite->currentVertices;
                theUpperLeft->x = (float)theScreenX;
                theUpperLeft->y = (float)screenY;
                theUpperLeft->z = 0;
                theUpperLeft->rhw = 0x3f800000;
                theUpperLeft->colour = blackColour[0];
                theUpperLeft->specular = -0x1000000;
                lowerLeft = creditsCoverSprite->currentVertices + 1;
                lowerLeft->x = (float)theScreenX;
                lowerLeft->y = (float)screenY + (float)creditsStripHeight;
                lowerLeft->z = 0;
                lowerLeft->rhw = 0x3f800000;
                lowerLeft->colour = blackColour[0];
                lowerLeft->specular = -0x1000000;
                theUpperRight = creditsCoverSprite->currentVertices + 2;
                theUpperRight->x = (float)theScreenX + (float)creditsStripWidth;
                theUpperRight->y = (float)screenY;
                theUpperRight->z = 0;
                theUpperRight->rhw = 0x3f800000;
                theUpperRight->colour = blackColour[0];
                theUpperRight->specular = -0x1000000;
                lowerRightKept = creditsCoverSprite->currentVertices + 3;
                lowerRightKept->x = (float)theScreenX + (float)creditsStripWidth;
                lowerRightKept->y = (float)screenY + (float)creditsStripHeight;
                lowerRightKept->z = 0;
                lowerRightKept->rhw = 0x3f800000;
                lowerRightKept->colour = blackColour[0];
                lowerRightKept->specular = -0x1000000;
                *(int *)((char *)creditsCoverSprite + 112) += creditsCoverSprite->vertexBytes;
                creditsStrips[theStrip].strength += creditsStrips[theStrip].step;
                if (creditsStrips[theStrip].strength <= 0) {
                    creditsStrips[theStrip].isShown = 0;
                    creditsStrips[0].stripsLeft--;
                }
            }
        }
    } else {
        isDone = 1;
    }
    return isDone;
}
