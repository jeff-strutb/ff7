#include "game.h"

/* WHAT IT DOES: Does nothing with the number it is given; purpose not known.
 * HOW: It is empty.
 * Entry: a number, 128 where it is called in the save screen.
 * Exit: nothing. */
/* @implements 0x006EB650 ff7 MarkMenuPart */
void MarkMenuPart(int partNumber)
{
}

/* WHAT IT DOES: Sets how many letters are drawn or measured in one text at most.
 * HOW: Stores the number. Nothing calls it.
 * Entry: number of letters.
 * Exit: nothing. */
/* @implements 0x006EB655 ff7 SetMenuTextLimit */
void SetMenuTextLimit(u8 letterCount)
{
    menuTextLimit = letterCount;
}

/* WHAT IT DOES: Measures how wide a text is on the 640 by 480 screen.
 * HOW: Adds the two parts of each letter's width: the space before it in the upper three bits,
 *      the letter in the lower five. The codes 250 to 254 take the next letter from another
 *      part of the table. With the letters of the menu the parts are scaled by 5/3 and not by
 *      2.
 * Entry: the text, ended by 255 or by the limit of letters.
 * Exit: the width in pixels. */
/* @implements 0x006EB662 ff7 GetTextWidth */
int GetTextWidth(char *text)
{
    int width;
    int letter;
    int fontPartNow;

    letter = 0;
    for (width = letter; letter < menuTextLimit; letter++) {
        if (!text) {
            break;
        }
        if (*(u8 *)text == 255) {
            break;
        }
        switch ((u32)*(u8 *)text) {
        case 250:
            (*(int *)&text)++;
            fontPartNow = 231;
            break;
        case 251:
            (*(int *)&text)++;
            fontPartNow = 441;
            break;
        case 252:
            (*(int *)&text)++;
            fontPartNow = 672;
            break;
        case 253:
            (*(int *)&text)++;
            fontPartNow = 882;
            break;
        case 254:
            (*(int *)&text)++;
            fontPartNow = 0x444;
            break;
        default:
            fontPartNow = 0;
        }
        if (usesMenuFont) {
            width += (int)((float)(letterWidths[*(u8 *)text + fontPartNow] >> 5) * 1.6666666f);
            width += (int)((float)(letterWidths[*(u8 *)text + fontPartNow] & 0x1f) * 1.6666666f);
        } else {
            width = (letterWidths[*(u8 *)text + fontPartNow] >> 5) * 2 + width;
            width = (letterWidths[*(u8 *)text + fontPartNow] & 0x1f) * 2 + width;
        }
        (*(int *)&text)++;
    }
    return width;
}

/* WHAT IT DOES: Draws one letter on the 640 by 480 screen.
 * HOW: The letter's place in the font is its number divided by 21, 24 pixels to a cell; the
 *      codes 250 to 254 in the lower byte take it from another part of the font. The font is
 *      cut into two pictures at x 256, and the cell that lies over the cut is drawn 16 wide.
 *      Letters 210 and 211 share the cells of 132 and 133. Writes four vertices, then adds the
 *      width of the letter to x. Code 248 draws nothing.
 * Entry: x, y, colour, the letter (with a code, the letter is in the upper byte), depth.
 * Exit: the x for the next letter. */
/* @implements 0x006EB80E ff7 DrawMenuLetter */
int DrawMenuLetter(int xArg, int yArg, int colourArg, u16 letter, int depth)
{
    ScreenVertex *letterLowerRightAt;
    ScreenVertex *curLetterCornerC;
    ScreenVertex *letterLowerLeft;
    ScreenVertex *letterUpperLeft;
    s16 alsoUnused;
    float textureHeightNow;
    float theTextureWidth;
    float textureTop;
    s16 oneUnusedOffset;
    float ownLeftU;
    u16 cellWord;
    DrawingList *thisFontList;
    s16 fontPart;
    s16 drawnWidth;
    s16 sheetX;
    s16 cellY;
    s16 cellX;
    u8 *letterByte;
    float cellWidth;

    alsoUnused = 0;
    oneUnusedOffset = alsoUnused;
    letterByte = (u8 *)&letter;
    switch ((u32)*letterByte) {
    case 248:
        return xArg;
    case 250:
        letterByte++;
        cellY = 132;
        fontPart = 231;
        break;
    case 251:
        letterByte++;
        cellY = 0;
        alsoUnused = 16;
        fontPart = 441;
        break;
    case 252:
        letterByte++;
        cellY = 132;
        alsoUnused = 16;
        fontPart = 672;
        break;
    case 253:
        letterByte++;
        cellY = 132;
        fontPart = 882;
        oneUnusedOffset = 0xffc0;
        break;
    case 254:
        letterByte++;
        cellY = 132;
        alsoUnused = 16;
        fontPart = 0x444;
        oneUnusedOffset = 0xffc0;
        break;
    default:
        fontPart = 0;
        cellY = 0;
    }
    letter = *letterByte;
    cellWord = *letterByte;
    if (cellWord == 210 || cellWord == 211) {
        cellWord -= 78;
    }
    cellX = cellWord % 21 * 24;
    cellY += cellWord / 21 * 24;
    if (cellX > 240) {
        sheetX = cellX - 256;
        cellWidth = 24.0f;
        drawnWidth = 24;
        thisFontList = (DrawingList *)fontTextureB;
    } else {
        if (cellX == 240) {
            sheetX = cellX;
            cellWidth = 16.0f;
            drawnWidth = 16;
        } else {
            sheetX = cellX;
            cellWidth = 24.0f;
            drawnWidth = 24;
        }
        thisFontList = (DrawingList *)fontTextureA;
    }
    if (usesMenuFont) {
        xArg += (int)((float)(letterWidths[letter + fontPart] >> 5) * 1.6666666f);
    } else {
        xArg = (letterWidths[letter + fontPart] >> 5) * 2 + xArg;
    }
    if (IsMenuDrawing() && ReserveSpritePrimitives(1, thisFontList)) {
        ownLeftU = (float)sheetX * 0.00390625f;
        textureTop = (float)cellY * 0.00390625f;
        theTextureWidth = cellWidth * 0.00390625f;
        textureHeightNow = 0.09375f;
        letterUpperLeft = thisFontList->currentVertices;
        letterUpperLeft->x = (float)xArg;
        letterUpperLeft->y = (float)yArg;
        letterUpperLeft->z = depth;
        letterUpperLeft->rhw = 0x3f800000;
        letterUpperLeft->colour = -0x7f000001;
        letterUpperLeft->specular = -0x1000000;
        letterUpperLeft->u = *(int *)&ownLeftU;
        letterUpperLeft->v = *(int *)&textureTop;
        letterLowerLeft = thisFontList->currentVertices + 1;
        letterLowerLeft->x = (float)xArg;
        letterLowerLeft->y = (float)yArg + 24.0f;
        letterLowerLeft->z = depth;
        letterLowerLeft->rhw = 0x3f800000;
        letterLowerLeft->colour = -0x7f000001;
        letterLowerLeft->specular = -0x1000000;
        letterLowerLeft->u = *(int *)&ownLeftU;
        *(float *)&letterLowerLeft->v = textureTop + textureHeightNow;
        curLetterCornerC = thisFontList->currentVertices + 2;
        curLetterCornerC->x = (float)xArg + (float)drawnWidth;
        curLetterCornerC->y = (float)yArg;
        curLetterCornerC->z = depth;
        curLetterCornerC->rhw = 0x3f800000;
        curLetterCornerC->colour = -0x7f000001;
        curLetterCornerC->specular = -0x1000000;
        *(float *)&curLetterCornerC->u = ownLeftU + theTextureWidth;
        curLetterCornerC->v = *(int *)&textureTop;
        letterLowerRightAt = thisFontList->currentVertices + 3;
        letterLowerRightAt->x = (float)xArg + (float)drawnWidth;
        letterLowerRightAt->y = (float)yArg + 24.0f;
        letterLowerRightAt->z = depth;
        letterLowerRightAt->rhw = 0x3f800000;
        letterLowerRightAt->colour = -0x7f000001;
        letterLowerRightAt->specular = -0x1000000;
        *(float *)&letterLowerRightAt->u = ownLeftU + theTextureWidth;
        *(float *)&letterLowerRightAt->v = textureTop + textureHeightNow;
        *thisFontList->currentPalette = (colourArg & 0xff) * 2;
        thisFontList->lastPalette = colourArg * 2;
    }
    if (usesMenuFont) {
        xArg += (int)((float)(letterWidths[letter + fontPart] & 0x1f) * 1.6666666f);
    } else {
        xArg = (letterWidths[letter + fontPart] & 0x1f) * 2 + xArg;
    }
    return xArg;
}

/* WHAT IT DOES: Draws a text in one colour on the 640 by 480 screen.
 * HOW: Draws letter by letter up to 255 or the limit of letters. The codes 250 to 254 and 248
 *      take the next byte with them.
 * Entry: x, y, the text, colour, depth.
 * Exit: nothing. */
/* @implements 0x006EBCC3 ff7 DrawMenuText */
void DrawMenuText(int x, int y, char *text, u8 colour, int depth)
{
    s16 letter;

    if (!IsMenuDrawing()) {
    } else if (!text) {
    } else {
        for (letter = 0; letter < menuTextLimit; letter++) {
            if (*(u8 *)text == 255) {
                break;
            }
            if ((*(u8 *)text >= 250 && *(u8 *)text <= 254) || *(u8 *)text == 248) {
                x = DrawMenuLetter(x, y, colour, *(u8 *)text | *(u8 *)(text + 1) * 256, depth);
                *(int *)&text += 2;
            } else {
                x = DrawMenuLetter(x, y, colour, *(u8 *)(*(&text))++, depth);
            }
        }
    }
}

/* WHAT IT DOES: Draws one sign of the small letters on the 640 by 480 screen.
 * HOW: Signs 0 to 40 are signs 64 to 104 with a small mark above them, and 41 to 50 are signs
 *      64 to 73 with another mark, as Japanese syllables need. All other signs lie in the
 *      picture by their number, 16 to a row.
 * Entry: x, y, the sign, colour, depth.
 * Exit: nothing. */
/* @implements 0x006EBDCC ff7 DrawMenuSign */
void DrawMenuSign(int xArg, int yArg, u8 sign, u8 colourArg, int depth)
{
    ScreenVertex *signCornerD;
    ScreenVertex *signUpperRight;
    ScreenVertex *thisSignLowerLeft;
    ScreenVertex *thisSignUpperLeft;
    ScreenVertex *secondMarkLowerRight;
    ScreenVertex *theSecondMarkUpperRight;
    ScreenVertex *secondMarkLowerLeft;
    ScreenVertex *curSecondMarkUpperLeft;
    ScreenVertex *firstMarkCornerD;
    ScreenVertex *firstMarkCornerC;
    ScreenVertex *firstMarkLowerLeftAt;
    ScreenVertex *firstMarkUpperLeft;
    float heightV;
    float width_u;
    float topV;
    float leftUCur;
    s16 sheetYCur;
    s16 sheetXWord;

    if (!IsMenuDrawing()) {
    } else {
        if (sign <= 40) {
            if (ReserveSpritePrimitives(1, windowTextureD)) {
                leftUCur = 0.0625f;
                topV = 0.1875f;
                width_u = 0.0625f;
                heightV = 0.0625f;
                firstMarkUpperLeft = windowTextureD->currentVertices;
                firstMarkUpperLeft->x = (float)xArg;
                firstMarkUpperLeft->y = (float)yArg - 16.0f;
                firstMarkUpperLeft->z = depth;
                firstMarkUpperLeft->rhw = 0x3f800000;
                firstMarkUpperLeft->colour = -0x7f000001;
                firstMarkUpperLeft->specular = -0x1000000;
                firstMarkUpperLeft->u = *(int *)&leftUCur;
                firstMarkUpperLeft->v = *(int *)&topV;
                firstMarkLowerLeftAt = windowTextureD->currentVertices + 1;
                firstMarkLowerLeftAt->x = (float)xArg;
                firstMarkLowerLeftAt->y = (float)yArg - 16.0f + 16.0f;
                firstMarkLowerLeftAt->z = depth;
                firstMarkLowerLeftAt->rhw = 0x3f800000;
                firstMarkLowerLeftAt->colour = -0x7f000001;
                firstMarkLowerLeftAt->specular = -0x1000000;
                firstMarkLowerLeftAt->u = *(int *)&leftUCur;
                *(float *)&firstMarkLowerLeftAt->v = topV + heightV;
                firstMarkCornerC = windowTextureD->currentVertices + 2;
                firstMarkCornerC->x = (float)xArg + 16.0f;
                firstMarkCornerC->y = (float)yArg - 16.0f;
                firstMarkCornerC->z = depth;
                firstMarkCornerC->rhw = 0x3f800000;
                firstMarkCornerC->colour = -0x7f000001;
                firstMarkCornerC->specular = -0x1000000;
                *(float *)&firstMarkCornerC->u = leftUCur + width_u;
                firstMarkCornerC->v = *(int *)&topV;
                firstMarkCornerD = windowTextureD->currentVertices + 3;
                firstMarkCornerD->x = (float)xArg + 16.0f;
                firstMarkCornerD->y = (float)yArg - 16.0f + 16.0f;
                firstMarkCornerD->z = depth;
                firstMarkCornerD->rhw = 0x3f800000;
                firstMarkCornerD->colour = -0x7f000001;
                firstMarkCornerD->specular = -0x1000000;
                *(float *)&firstMarkCornerD->u = leftUCur + width_u;
                *(float *)&firstMarkCornerD->v = topV + heightV;
                *windowTextureD->currentPalette = colourArg;
                windowTextureD->lastPalette = (int)((void *)colourArg);
            }
            sheetXWord = (sign + 64 & 0xf) * 16;
            sheetYCur = (sign + 64 >> 4) * 16;
        } else if (sign >= 180 && sign <= 205) {
            sheetXWord = (sign & 0xf) * 16;
            sheetYCur = (sign >> 4) * 16;
        } else if (sign >= 41 && sign <= 50) {
            if (ReserveSpritePrimitives(1, windowTextureD)) {
                leftUCur = 0.125f;
                topV = 0.1875f;
                width_u = 0.0625f;
                heightV = 0.0625f;
                curSecondMarkUpperLeft = windowTextureD->currentVertices;
                curSecondMarkUpperLeft->x = (float)xArg;
                curSecondMarkUpperLeft->y = (float)yArg - 16.0f;
                curSecondMarkUpperLeft->z = depth;
                curSecondMarkUpperLeft->rhw = 0x3f800000;
                curSecondMarkUpperLeft->colour = -0x7f000001;
                curSecondMarkUpperLeft->specular = -0x1000000;
                curSecondMarkUpperLeft->u = *(int *)&leftUCur;
                curSecondMarkUpperLeft->v = *(int *)&topV;
                secondMarkLowerLeft = windowTextureD->currentVertices + 1;
                secondMarkLowerLeft->x = (float)xArg;
                secondMarkLowerLeft->y = (float)yArg - 16.0f + 16.0f;
                secondMarkLowerLeft->z = depth;
                secondMarkLowerLeft->rhw = 0x3f800000;
                secondMarkLowerLeft->colour = -0x7f000001;
                secondMarkLowerLeft->specular = -0x1000000;
                secondMarkLowerLeft->u = *(int *)&leftUCur;
                *(float *)&secondMarkLowerLeft->v = topV + heightV;
                theSecondMarkUpperRight = windowTextureD->currentVertices + 2;
                theSecondMarkUpperRight->x = (float)xArg + 16.0f;
                theSecondMarkUpperRight->y = (float)yArg - 16.0f;
                theSecondMarkUpperRight->z = depth;
                theSecondMarkUpperRight->rhw = 0x3f800000;
                theSecondMarkUpperRight->colour = -0x7f000001;
                theSecondMarkUpperRight->specular = -0x1000000;
                *(float *)&theSecondMarkUpperRight->u = leftUCur + width_u;
                theSecondMarkUpperRight->v = *(int *)&topV;
                secondMarkLowerRight = windowTextureD->currentVertices + 3;
                secondMarkLowerRight->x = (float)xArg + 16.0f;
                secondMarkLowerRight->y = (float)yArg - 16.0f + 16.0f;
                secondMarkLowerRight->z = depth;
                secondMarkLowerRight->rhw = 0x3f800000;
                secondMarkLowerRight->colour = -0x7f000001;
                secondMarkLowerRight->specular = -0x1000000;
                *(float *)&secondMarkLowerRight->u = leftUCur + width_u;
                *(float *)&secondMarkLowerRight->v = topV + heightV;
                *windowTextureD->currentPalette = colourArg;
                windowTextureD->lastPalette = (int)((void *)colourArg);
            }
            sheetXWord = (sign + 23 & 0xf) * 16;
            sheetYCur = (sign + 23 >> 4) * 16;
        } else {
            sheetXWord = (sign & 0xf) * 16;
            sheetYCur = (sign >> 4) * 16;
        }
        if (ReserveSpritePrimitives(1, windowTextureD)) {
            leftUCur = (float)sheetXWord * 0.00390625f;
            topV = (float)sheetYCur * 0.00390625f;
            width_u = 0.0625f;
            heightV = 0.0625f;
            thisSignUpperLeft = windowTextureD->currentVertices;
            thisSignUpperLeft->x = (float)xArg;
            thisSignUpperLeft->y = (float)yArg;
            thisSignUpperLeft->z = depth;
            thisSignUpperLeft->rhw = 0x3f800000;
            thisSignUpperLeft->colour = -0x7f000001;
            thisSignUpperLeft->specular = -0x1000000;
            thisSignUpperLeft->u = *(int *)&leftUCur;
            thisSignUpperLeft->v = *(int *)&topV;
            thisSignLowerLeft = windowTextureD->currentVertices + 1;
            thisSignLowerLeft->x = (float)xArg;
            thisSignLowerLeft->y = (float)yArg + 16.0f;
            thisSignLowerLeft->z = depth;
            thisSignLowerLeft->rhw = 0x3f800000;
            thisSignLowerLeft->colour = -0x7f000001;
            thisSignLowerLeft->specular = -0x1000000;
            thisSignLowerLeft->u = *(int *)&leftUCur;
            *(float *)&thisSignLowerLeft->v = topV + heightV;
            signUpperRight = windowTextureD->currentVertices + 2;
            signUpperRight->x = (float)xArg + 16.0f;
            signUpperRight->y = (float)yArg;
            signUpperRight->z = depth;
            signUpperRight->rhw = 0x3f800000;
            signUpperRight->colour = -0x7f000001;
            signUpperRight->specular = -0x1000000;
            *(float *)&signUpperRight->u = leftUCur + width_u;
            signUpperRight->v = *(int *)&topV;
            signCornerD = windowTextureD->currentVertices + 3;
            signCornerD->x = (float)xArg + 16.0f;
            signCornerD->y = (float)yArg + 16.0f;
            signCornerD->z = depth;
            signCornerD->rhw = 0x3f800000;
            signCornerD->colour = -0x7f000001;
            signCornerD->specular = -0x1000000;
            *(float *)&signCornerD->u = leftUCur + width_u;
            *(float *)&signCornerD->v = topV + heightV;
            *windowTextureD->currentPalette = colourArg;
            windowTextureD->lastPalette = (int)((void *)colourArg);
        }
    }
}

/* WHAT IT DOES: Draws a row of small letters on the 640 by 480 screen.
 * HOW: Each sign takes 13 pixels with the pictures of the menu, else 16. Ends at 255.
 * Entry: x, y, the signs, colour, depth.
 * Exit: nothing. */
/* @implements 0x006EC4B7 ff7 DrawMenuSigns */
void DrawMenuSigns(int x, int y, u8 *signs, u8 colour, int depth)
{
    s16 sign;

    if (!signs) {
    } else {
        for (sign = 0; sign < menuTextLimit; sign++) {
            if (*signs == 255) {
                break;
            }
            DrawMenuSign(x, y, *signs++, colour, depth);
            if (usesMenuFont) {
                x += 13;
            } else {
                x += 16;
            }
        }
    }
}

/* WHAT IT DOES: Draws a thin gauge of a value against its maximum on the 640 by 480 screen.
 * HOW: Up to three rectangles: a dark red ground two pixels higher than the gauge, the second
 *      value in green or red when there is one, and the value in the colour of the gauge, which
 *      runs to light grey.
 * Entry: the gauge, depth.
 * Exit: nothing. */
/* @implements 0x006EC54C ff7 DrawGauge */
void DrawGauge(Gauge *gauge, int depth)
{
    int barHeightCopy;
    int barTopCopy;
    int filledWidthCopy;
    int barLeftAgainHeld;
    int barTopWholeKept;
    int filledWidthAgain;
    int barLeftCopy;
    int bar_height_copy_local;
    int thisBarTopCopyNow;
    int myBarLeftCopyCur;
    int theBarTopCopyHere;
    int curBarLeftCopyHeld;
    int bar_height_copy_kept;
    int bar_top_again_held;
    int theSecondWidthWhole;
    int thisBarLeftCopyHere;
    int bar_top_copy_value;
    int secondWidthCopyUsed;
    int theBarLeftCopyValue;
    int bar_height_again;
    int barTopWholeVal;
    int theBarLeftCopyHere;
    int barTopCopyCur;
    int bar_left_int_kept;
    int thisBarHeightAgain;
    int ownBarTopInt;
    int myFullWidthWhole;
    int bar_left_again_now;
    int barTopAgainValue;
    int fullWidthCopyHeld;
    int bar_left_copy_here;
    int barHeightInt;
    int thisBarTopCopy;
    int barLeftWholeHere;
    int barTopAgain;
    int barLeftCopyHeld;
    ScreenVertex *filledCornerDUsed;
    ScreenVertex *filledUpperRightNow;
    ScreenVertex *filledCornerBUsed;
    ScreenVertex *filledCornerAAt;
    ScreenVertex *second_lower_right_local;
    ScreenVertex *thisSecondUpperRight;
    ScreenVertex *secondLowerLeft;
    ScreenVertex *secondUpperLeftKept;
    ScreenVertex *curGroundLowerRight;
    ScreenVertex *groundUpperRightRef;
    ScreenVertex *groundCornerB;
    ScreenVertex *myGroundCornerA;
    int barColourHeld;
    s16 barTopUsed;
    s16 barLeftWord;
    s16 oneGaugeHeight;
    s16 secondWidth;
    s16 fullWidth;
    s16 thisFilledWidth;

    if (!IsMenuDrawing()) {
    } else if (!gauge->maximum) {
    } else {
        barLeftWord = gauge->x;
        barTopUsed = gauge->y;
        fullWidth = gauge->width;
        oneGaugeHeight = gauge->height;
        thisFilledWidth = gauge->width * gauge->value / gauge->maximum;
        secondWidth = gauge->width * gauge->secondValue / gauge->maximum;
        if (ReserveSpritePrimitives(gauge->secondKind ? 3 : 2, opaqueShapes)) {
            myGroundCornerA = opaqueShapes->currentVertices;
            barLeftCopyHeld = barLeftWord;
            myGroundCornerA->x = (float)barLeftCopyHeld;
            barTopAgain = barTopUsed;
            myGroundCornerA->y = (float)barTopAgain;
            myGroundCornerA->z = depth;
            myGroundCornerA->rhw = 0x3f800000;
            myGroundCornerA->colour = -0x7fb00000;
            myGroundCornerA->specular = -0x1000000;
            groundCornerB = opaqueShapes->currentVertices + 1;
            barLeftWholeHere = barLeftWord;
            groundCornerB->x = (float)barLeftWholeHere;
            thisBarTopCopy = barTopUsed;
            groundCornerB->y = (float)thisBarTopCopy + (float)(barHeightInt = oneGaugeHeight) + 2.0f;
            groundCornerB->z = depth;
            groundCornerB->rhw = 0x3f800000;
            groundCornerB->colour = -0x80000000;
            groundCornerB->specular = -0x1000000;
            groundUpperRightRef = opaqueShapes->currentVertices + 2;
            bar_left_copy_here = barLeftWord;
            groundUpperRightRef->x = (float)bar_left_copy_here + (float)(fullWidthCopyHeld = fullWidth);
            barTopAgainValue = barTopUsed;
            groundUpperRightRef->y = (float)barTopAgainValue;
            groundUpperRightRef->z = depth;
            groundUpperRightRef->rhw = 0x3f800000;
            groundUpperRightRef->colour = -0x7fb00000;
            groundUpperRightRef->specular = -0x1000000;
            curGroundLowerRight = opaqueShapes->currentVertices + 3;
            bar_left_again_now = barLeftWord;
            curGroundLowerRight->x = (float)bar_left_again_now + (float)(myFullWidthWhole = fullWidth);
            ownBarTopInt = barTopUsed;
            curGroundLowerRight->y = (float)ownBarTopInt + (float)(thisBarHeightAgain = oneGaugeHeight) + 2.0f;
            curGroundLowerRight->z = depth;
            curGroundLowerRight->rhw = 0x3f800000;
            curGroundLowerRight->colour = -0x80000000;
            curGroundLowerRight->specular = -0x1000000;
            *(int *)((char *)opaqueShapes + 112) += opaqueShapes->vertexBytes;
            if (gauge->secondKind) {
                if (gauge->secondKind == 1) {
                    barColourHeld = -0x7fff37b0;
                } else {
                    barColourHeld = -0x7f380000;
                }
                secondUpperLeftKept = opaqueShapes->currentVertices;
                bar_left_int_kept = barLeftWord;
                secondUpperLeftKept->x = (float)bar_left_int_kept;
                barTopCopyCur = barTopUsed;
                secondUpperLeftKept->y = (float)barTopCopyCur;
                secondUpperLeftKept->z = depth;
                secondUpperLeftKept->rhw = 0x3f800000;
                secondUpperLeftKept->colour = barColourHeld;
                secondUpperLeftKept->specular = -0x1000000;
                secondLowerLeft = opaqueShapes->currentVertices + 1;
                theBarLeftCopyHere = barLeftWord;
                secondLowerLeft->x = (float)theBarLeftCopyHere;
                barTopWholeVal = barTopUsed;
                secondLowerLeft->y = (float)barTopWholeVal + (float)(bar_height_again = oneGaugeHeight);
                secondLowerLeft->z = depth;
                secondLowerLeft->rhw = 0x3f800000;
                secondLowerLeft->colour = barColourHeld;
                secondLowerLeft->specular = -0x1000000;
                thisSecondUpperRight = opaqueShapes->currentVertices + 2;
                theBarLeftCopyValue = barLeftWord;
                thisSecondUpperRight->x = (float)theBarLeftCopyValue + (float)(secondWidthCopyUsed = secondWidth);
                bar_top_copy_value = barTopUsed;
                thisSecondUpperRight->y = (float)bar_top_copy_value;
                thisSecondUpperRight->z = depth;
                thisSecondUpperRight->rhw = 0x3f800000;
                thisSecondUpperRight->colour = barColourHeld;
                thisSecondUpperRight->specular = -0x1000000;
                second_lower_right_local = opaqueShapes->currentVertices + 3;
                thisBarLeftCopyHere = barLeftWord;
                second_lower_right_local->x = (float)thisBarLeftCopyHere + (float)(theSecondWidthWhole = secondWidth);
                bar_top_again_held = barTopUsed;
                second_lower_right_local->y = (float)bar_top_again_held + (float)(bar_height_copy_kept = oneGaugeHeight);
                second_lower_right_local->z = depth;
                second_lower_right_local->rhw = 0x3f800000;
                second_lower_right_local->colour = barColourHeld;
                second_lower_right_local->specular = -0x1000000;
                *(int *)((char *)opaqueShapes + 112) += opaqueShapes->vertexBytes;
            }
            barColourHeld = gauge->colour;
            filledCornerAAt = opaqueShapes->currentVertices;
            curBarLeftCopyHeld = barLeftWord;
            filledCornerAAt->x = (float)curBarLeftCopyHeld;
            theBarTopCopyHere = barTopUsed;
            filledCornerAAt->y = (float)theBarTopCopyHere;
            filledCornerAAt->z = depth;
            filledCornerAAt->rhw = 0x3f800000;
            filledCornerAAt->colour = barColourHeld;
            filledCornerAAt->specular = -0x1000000;
            filledCornerBUsed = opaqueShapes->currentVertices + 1;
            myBarLeftCopyCur = barLeftWord;
            filledCornerBUsed->x = (float)myBarLeftCopyCur;
            thisBarTopCopyNow = barTopUsed;
            filledCornerBUsed->y = (float)thisBarTopCopyNow + (float)(bar_height_copy_local = oneGaugeHeight);
            filledCornerBUsed->z = depth;
            filledCornerBUsed->rhw = 0x3f800000;
            filledCornerBUsed->colour = barColourHeld;
            filledCornerBUsed->specular = -0x1000000;
            filledUpperRightNow = opaqueShapes->currentVertices + 2;
            barLeftCopy = barLeftWord;
            filledUpperRightNow->x = (float)barLeftCopy + (float)(filledWidthAgain = thisFilledWidth);
            barTopWholeKept = barTopUsed;
            filledUpperRightNow->y = (float)barTopWholeKept;
            filledUpperRightNow->z = depth;
            filledUpperRightNow->rhw = 0x3f800000;
            filledUpperRightNow->colour = -0x7f373738;
            filledUpperRightNow->specular = -0x1000000;
            filledCornerDUsed = opaqueShapes->currentVertices + 3;
            barLeftAgainHeld = barLeftWord;
            filledCornerDUsed->x = (float)barLeftAgainHeld + (float)(filledWidthCopy = thisFilledWidth);
            barTopCopy = barTopUsed;
            filledCornerDUsed->y = (float)barTopCopy + (float)(barHeightCopy = oneGaugeHeight);
            filledCornerDUsed->z = depth;
            filledCornerDUsed->rhw = 0x3f800000;
            filledCornerDUsed->colour = -0x7f373738;
            filledCornerDUsed->specular = -0x1000000;
        }
    }
}

/* WHAT IT DOES: Draws a light box in a given grey around a place on the 640 by 480 screen.
 * HOW: One pixel larger on each side. The colour has the strength 0xA0.
 * Entry: x, y, width, height, how bright, 0 to 255.
 * Exit: nothing. */
/* @implements 0x006ECB6A ff7 DrawGreyBox */
void DrawGreyBox(int x, int y, int width, int height, int brightness)
{
    int boxColour;

    if (!IsMenuDrawing()) {
    } else {
        boxColour = brightness << 16 | ~0x5fffffff | brightness * 256 | brightness;
        AddPlainRect(x - 1, y - 1, width + 2, height + 2, boxColour, 0, 0x3e4ccccd, (DrawingList *)plainBoxes);
    }
}

/* WHAT IT DOES: Draws the dark frame and ground of a scroll bar on the 640 by 480 screen.
 * HOW: Five half transparent rectangles: four lines of one pixel, dark above and at the left,
 *      light below and at the right, and the ground. The width of the rectangle is in the third
 *      number of its record.
 * Entry: the rectangle, depth.
 * Exit: nothing. */
/* @implements 0x006ECBCC ff7 DrawRectFrame */
void DrawRectFrame(PsxShortVector *rect, float depth)
{
    ScreenVertex *theGroundLowerRight;
    ScreenVertex *groundUpperRight;
    ScreenVertex *groundLowerLeft;
    ScreenVertex *theGroundUpperLeft;
    ScreenVertex *rightLineCornerD;
    ScreenVertex *curRightLineUpperRight;
    ScreenVertex *rightLineLowerLeft;
    ScreenVertex *rightLineUpperLeft;
    ScreenVertex *leftLineLowerRightUsed;
    ScreenVertex *leftLineUpperRight;
    ScreenVertex *theLeftLineLowerLeft;
    ScreenVertex *leftLineUpperLeftPtr;
    ScreenVertex *oneBottomLineLowerRight;
    ScreenVertex *myBottomLineUpperRight;
    ScreenVertex *bottomLineLowerLeft;
    ScreenVertex *bottomLineUpperLeft;
    ScreenVertex *topLineLowerRight;
    ScreenVertex *thisTopLineCornerC;
    ScreenVertex *topLineLowerLeft;
    ScreenVertex *theTopLineUpperLeft;
    int myPartTop;
    int curPartLeft;
    int high;
    int wide;

    if (!IsMenuDrawing()) {
    } else {
        depth += 0.001f;
        if (ReserveSpritePrimitives(5, blendedBoxes)) {
            curPartLeft = rect->x;
            myPartTop = rect->y;
            wide = rect->z - 1;
            high = 1;
            theTopLineUpperLeft = blendedBoxes->currentVertices;
            theTopLineUpperLeft->x = (float)curPartLeft;
            theTopLineUpperLeft->y = (float)myPartTop;
            theTopLineUpperLeft->z = *(int *)&depth;
            theTopLineUpperLeft->rhw = 0x3f800000;
            theTopLineUpperLeft->colour = 0x10101010;
            theTopLineUpperLeft->specular = -0x1000000;
            topLineLowerLeft = blendedBoxes->currentVertices + 1;
            topLineLowerLeft->x = (float)curPartLeft;
            topLineLowerLeft->y = (float)myPartTop + (float)high;
            topLineLowerLeft->z = *(int *)&depth;
            topLineLowerLeft->rhw = 0x3f800000;
            topLineLowerLeft->colour = 0x10101010;
            topLineLowerLeft->specular = -0x1000000;
            thisTopLineCornerC = blendedBoxes->currentVertices + 2;
            thisTopLineCornerC->x = (float)curPartLeft + (float)wide;
            thisTopLineCornerC->y = (float)myPartTop;
            thisTopLineCornerC->z = *(int *)&depth;
            thisTopLineCornerC->rhw = 0x3f800000;
            thisTopLineCornerC->colour = 0x10101010;
            thisTopLineCornerC->specular = -0x1000000;
            topLineLowerRight = blendedBoxes->currentVertices + 3;
            topLineLowerRight->x = (float)curPartLeft + (float)wide;
            topLineLowerRight->y = (float)myPartTop + (float)high;
            topLineLowerRight->z = *(int *)&depth;
            topLineLowerRight->rhw = 0x3f800000;
            topLineLowerRight->colour = 0x10101010;
            topLineLowerRight->specular = -0x1000000;
            *(int *)((char *)blendedBoxes + 112) += blendedBoxes->vertexBytes;
            curPartLeft = rect->x;
            myPartTop = rect->y + rect->height + (-1);
            wide = rect->z - 1;
            high = 1;
            bottomLineUpperLeft = blendedBoxes->currentVertices;
            bottomLineUpperLeft->x = (float)curPartLeft;
            bottomLineUpperLeft->y = (float)myPartTop;
            bottomLineUpperLeft->z = *(int *)&depth;
            bottomLineUpperLeft->rhw = 0x3f800000;
            bottomLineUpperLeft->colour = 0x70707070;
            bottomLineUpperLeft->specular = -0x1000000;
            bottomLineLowerLeft = blendedBoxes->currentVertices + 1;
            bottomLineLowerLeft->x = (float)curPartLeft;
            bottomLineLowerLeft->y = (float)myPartTop + (float)high;
            bottomLineLowerLeft->z = *(int *)&depth;
            bottomLineLowerLeft->rhw = 0x3f800000;
            bottomLineLowerLeft->colour = 0x70707070;
            bottomLineLowerLeft->specular = -0x1000000;
            myBottomLineUpperRight = blendedBoxes->currentVertices + 2;
            myBottomLineUpperRight->x = (float)curPartLeft + (float)wide;
            myBottomLineUpperRight->y = (float)myPartTop;
            myBottomLineUpperRight->z = *(int *)&depth;
            myBottomLineUpperRight->rhw = 0x3f800000;
            myBottomLineUpperRight->colour = 0x70707070;
            myBottomLineUpperRight->specular = -0x1000000;
            oneBottomLineLowerRight = blendedBoxes->currentVertices + 3;
            oneBottomLineLowerRight->x = (float)curPartLeft + (float)wide;
            oneBottomLineLowerRight->y = (float)myPartTop + (float)high;
            oneBottomLineLowerRight->z = *(int *)&depth;
            oneBottomLineLowerRight->rhw = 0x3f800000;
            oneBottomLineLowerRight->colour = 0x70707070;
            oneBottomLineLowerRight->specular = -0x1000000;
            *(int *)((char *)blendedBoxes + 112) += blendedBoxes->vertexBytes;
            curPartLeft = rect->x;
            myPartTop = rect->y;
            wide = 1;
            high = rect->height - 1;
            leftLineUpperLeftPtr = blendedBoxes->currentVertices;
            leftLineUpperLeftPtr->x = (float)curPartLeft;
            leftLineUpperLeftPtr->y = (float)myPartTop;
            leftLineUpperLeftPtr->z = *(int *)&depth;
            leftLineUpperLeftPtr->rhw = 0x3f800000;
            leftLineUpperLeftPtr->colour = 0x20202020;
            leftLineUpperLeftPtr->specular = -0x1000000;
            theLeftLineLowerLeft = blendedBoxes->currentVertices + 1;
            theLeftLineLowerLeft->x = (float)curPartLeft;
            theLeftLineLowerLeft->y = (float)myPartTop + (float)high;
            theLeftLineLowerLeft->z = *(int *)&depth;
            theLeftLineLowerLeft->rhw = 0x3f800000;
            theLeftLineLowerLeft->colour = 0x20202020;
            theLeftLineLowerLeft->specular = -0x1000000;
            leftLineUpperRight = blendedBoxes->currentVertices + 2;
            leftLineUpperRight->x = (float)curPartLeft + (float)wide;
            leftLineUpperRight->y = (float)myPartTop;
            leftLineUpperRight->z = *(int *)&depth;
            leftLineUpperRight->rhw = 0x3f800000;
            leftLineUpperRight->colour = 0x20202020;
            leftLineUpperRight->specular = -0x1000000;
            leftLineLowerRightUsed = blendedBoxes->currentVertices + 3;
            leftLineLowerRightUsed->x = (float)curPartLeft + (float)wide;
            leftLineLowerRightUsed->y = (float)myPartTop + (float)high;
            leftLineLowerRightUsed->z = *(int *)&depth;
            leftLineLowerRightUsed->rhw = 0x3f800000;
            leftLineLowerRightUsed->colour = 0x20202020;
            leftLineLowerRightUsed->specular = -0x1000000;
            *(int *)((char *)blendedBoxes + 112) += blendedBoxes->vertexBytes;
            curPartLeft = rect->x + rect->z + (-1);
            myPartTop = rect->y;
            wide = 1;
            high = rect->height;
            rightLineUpperLeft = blendedBoxes->currentVertices;
            rightLineUpperLeft->x = (float)curPartLeft;
            rightLineUpperLeft->y = (float)myPartTop;
            rightLineUpperLeft->z = *(int *)&depth;
            rightLineUpperLeft->rhw = 0x3f800000;
            rightLineUpperLeft->colour = 0x70707070;
            rightLineUpperLeft->specular = -0x1000000;
            rightLineLowerLeft = blendedBoxes->currentVertices + 1;
            rightLineLowerLeft->x = (float)curPartLeft;
            rightLineLowerLeft->y = (float)myPartTop + (float)high;
            rightLineLowerLeft->z = *(int *)&depth;
            rightLineLowerLeft->rhw = 0x3f800000;
            rightLineLowerLeft->colour = 0x70707070;
            rightLineLowerLeft->specular = -0x1000000;
            curRightLineUpperRight = blendedBoxes->currentVertices + 2;
            curRightLineUpperRight->x = (float)curPartLeft + (float)wide;
            curRightLineUpperRight->y = (float)myPartTop;
            curRightLineUpperRight->z = *(int *)&depth;
            curRightLineUpperRight->rhw = 0x3f800000;
            curRightLineUpperRight->colour = 0x70707070;
            curRightLineUpperRight->specular = -0x1000000;
            rightLineCornerD = blendedBoxes->currentVertices + 3;
            rightLineCornerD->x = (float)curPartLeft + (float)wide;
            rightLineCornerD->y = (float)myPartTop + (float)high;
            rightLineCornerD->z = *(int *)&depth;
            rightLineCornerD->rhw = 0x3f800000;
            rightLineCornerD->colour = 0x70707070;
            rightLineCornerD->specular = -0x1000000;
            *(int *)((char *)blendedBoxes + 112) += blendedBoxes->vertexBytes;
            curPartLeft = rect->x;
            myPartTop = rect->y;
            wide = rect->z;
            high = rect->height;
            theGroundUpperLeft = blendedBoxes->currentVertices;
            theGroundUpperLeft->x = (float)curPartLeft;
            theGroundUpperLeft->y = (float)myPartTop;
            theGroundUpperLeft->z = *(int *)&depth;
            theGroundUpperLeft->rhw = 0x3f800000;
            theGroundUpperLeft->colour = 0x50505050;
            theGroundUpperLeft->specular = -0x1000000;
            groundLowerLeft = blendedBoxes->currentVertices + 1;
            groundLowerLeft->x = (float)curPartLeft;
            groundLowerLeft->y = (float)myPartTop + (float)high;
            groundLowerLeft->z = *(int *)&depth;
            groundLowerLeft->rhw = 0x3f800000;
            groundLowerLeft->colour = 0x50505050;
            groundLowerLeft->specular = -0x1000000;
            groundUpperRight = blendedBoxes->currentVertices + 2;
            groundUpperRight->x = (float)curPartLeft + (float)wide;
            groundUpperRight->y = (float)myPartTop;
            groundUpperRight->z = *(int *)&depth;
            groundUpperRight->rhw = 0x3f800000;
            groundUpperRight->colour = 0x50505050;
            groundUpperRight->specular = -0x1000000;
            theGroundLowerRight = blendedBoxes->currentVertices + 3;
            theGroundLowerRight->x = (float)curPartLeft + (float)wide;
            theGroundLowerRight->y = (float)myPartTop + (float)high;
            theGroundLowerRight->z = *(int *)&depth;
            theGroundLowerRight->rhw = 0x3f800000;
            theGroundLowerRight->colour = 0x50505050;
            theGroundLowerRight->specular = -0x1000000;
        }
    }
}

/* WHAT IT DOES: Draws a grey box with light and dark edges on the 640 by 480 screen.
 * HOW: Four lines of one pixel, light above and at the left, dark below and at the right, and
 *      the box. The width of the rectangle is in the third number of its record.
 * Entry: the rectangle, depth.
 * Exit: nothing. */
/* @implements 0x006ED2FB ff7 DrawRaisedBox */
void DrawRaisedBox(PsxShortVector *rect, int depth)
{
    if (!IsMenuDrawing()) {
    } else {
        AddPlainRect(rect->x, rect->y, rect->z - 1, 1, -0x5f0f0f10, 0, depth, (DrawingList *)plainBoxes);
        AddPlainRect(rect->x, rect->y + rect->height + (-1), rect->z - 1, 1, -0x5fbfbfc0, 0, depth, (DrawingList *)plainBoxes);
        AddPlainRect(rect->x, rect->y, 1, rect->height - 1, -0x5f373738, 0, depth, (DrawingList *)plainBoxes);
        AddPlainRect(rect->x + rect->z + (-1), rect->y, 1, rect->height, -0x5f8f8f90, 0, depth, (DrawingList *)plainBoxes);
        AddPlainRect(rect->x, rect->y, rect->z, rect->height, -0x5f5f5f60, 0, depth, (DrawingList *)plainBoxes);
    }
}

/* WHAT IT DOES: Draws a scroll bar with its slider on the 640 by 480 screen.
 * HOW: The slider takes the same part of the height as the visible rows of all rows. Draws the
 *      slider as a raised box and the frame around the whole bar.
 * Entry: the bar, depth.
 * Exit: nothing. */
/* @implements 0x006ED430 ff7 DrawScrollBar */
void DrawScrollBar(ScrollBar *bar, int depth)
{
    s16 sliderOffset;
    s16 sliderHeight;
    s16 place[2];
    s16 size[2];

    if (!IsMenuDrawing()) {
    } else {
        sliderHeight = bar->height * bar->visibleRows / bar->totalRows;
        sliderOffset = bar->height * bar->firstRow / bar->totalRows;
        place[0] = bar->x;
        place[1] = bar->y + sliderOffset;
        size[0] = bar->width - 1;
        size[1] = sliderHeight + 1;
        DrawRaisedBox((PsxShortVector *)place, depth);
        place[0] = bar->x;
        place[1] = bar->y;
        size[0] = bar->width;
        size[1] = bar->height;
        ((int (*)(int, int))DrawRectFrame)((int)place, depth);
    }
}

/* WHAT IT DOES: Draws a bar that is brightest in the middle, as gauges are filled, on the 640
 *      by 480 screen.
 * HOW: Two rectangles, one for each half: black to the colour above, grey to the colour below.
 *      They are added to what is behind.
 * Entry: x, y, width, height, colour, depth.
 * Exit: nothing. */
/* @implements 0x006ED506 ff7 DrawShadedBar */
void DrawShadedBar(int xArg, int yArg, int width, int height, int colourArg, int depth)
{
    int half_height_held;
    int half_height;
    int halfHere;
    int halfHeight;
    ScreenVertex *upperHalfCornerD;
    ScreenVertex *myUpperHalfUpperRight;
    ScreenVertex *upperHalfLowerLeft;
    ScreenVertex *upperHalfCornerA;
    ScreenVertex *lowerHalfLowerRight;
    ScreenVertex *thisLowerHalfUpperRight;
    ScreenVertex *lowerHalfLowerLeft;
    ScreenVertex *ownLowerHalfUpperLeft;

    if (!IsMenuDrawing()) {
    } else {
        if (ReserveSpritePrimitives(2, glowShapes)) {
            ownLowerHalfUpperLeft = glowShapes->currentVertices;
            ownLowerHalfUpperLeft->x = (float)xArg;
            ownLowerHalfUpperLeft->y = (float)yArg + (float)(halfHeight = height / 2);
            ownLowerHalfUpperLeft->z = depth;
            ownLowerHalfUpperLeft->rhw = 0x3f800000;
            ownLowerHalfUpperLeft->colour = -0x6f7f7f80;
            ownLowerHalfUpperLeft->specular = -0x1000000;
            lowerHalfLowerLeft = glowShapes->currentVertices + 1;
            lowerHalfLowerLeft->x = (float)xArg;
            lowerHalfLowerLeft->y = (float)yArg + (float)height;
            lowerHalfLowerLeft->z = depth;
            lowerHalfLowerLeft->rhw = 0x3f800000;
            lowerHalfLowerLeft->colour = colourArg;
            lowerHalfLowerLeft->specular = -0x1000000;
            thisLowerHalfUpperRight = glowShapes->currentVertices + 2;
            thisLowerHalfUpperRight->x = (float)xArg + (float)width;
            thisLowerHalfUpperRight->y = (float)yArg + (float)(halfHere = height / 2);
            thisLowerHalfUpperRight->z = depth;
            thisLowerHalfUpperRight->rhw = 0x3f800000;
            thisLowerHalfUpperRight->colour = -0x6f7f7f80;
            thisLowerHalfUpperRight->specular = -0x1000000;
            lowerHalfLowerRight = glowShapes->currentVertices + 3;
            lowerHalfLowerRight->x = (float)xArg + (float)width;
            lowerHalfLowerRight->y = (float)yArg + (float)height;
            lowerHalfLowerRight->z = depth;
            lowerHalfLowerRight->rhw = 0x3f800000;
            lowerHalfLowerRight->colour = colourArg;
            lowerHalfLowerRight->specular = -0x1000000;
            *(int *)((char *)glowShapes + 112) += glowShapes->vertexBytes;
            upperHalfCornerA = glowShapes->currentVertices;
            upperHalfCornerA->x = (float)xArg;
            upperHalfCornerA->y = (float)yArg;
            upperHalfCornerA->z = depth;
            upperHalfCornerA->rhw = 0x3f800000;
            upperHalfCornerA->colour = -0x70000000;
            upperHalfCornerA->specular = -0x1000000;
            upperHalfLowerLeft = glowShapes->currentVertices + 1;
            upperHalfLowerLeft->x = (float)xArg;
            upperHalfLowerLeft->y = (float)yArg + (float)(half_height = height / 2);
            upperHalfLowerLeft->z = depth;
            upperHalfLowerLeft->rhw = 0x3f800000;
            upperHalfLowerLeft->colour = colourArg;
            upperHalfLowerLeft->specular = -0x1000000;
            myUpperHalfUpperRight = glowShapes->currentVertices + 2;
            myUpperHalfUpperRight->x = (float)xArg + (float)width;
            myUpperHalfUpperRight->y = (float)yArg;
            myUpperHalfUpperRight->z = depth;
            myUpperHalfUpperRight->rhw = 0x3f800000;
            myUpperHalfUpperRight->colour = -0x70000000;
            myUpperHalfUpperRight->specular = -0x1000000;
            upperHalfCornerD = glowShapes->currentVertices + 3;
            upperHalfCornerD->x = (float)xArg + (float)width;
            upperHalfCornerD->y = (float)yArg + (float)(half_height_held = height / 2);
            upperHalfCornerD->z = depth;
            upperHalfCornerD->rhw = 0x3f800000;
            upperHalfCornerD->colour = colourArg;
            upperHalfCornerD->specular = -0x1000000;
        }
    }
}

/* WHAT IT DOES: Darkens the upper and lower third of the slot reels on the 640 by 480 screen.
 * HOW: Two rectangles that run from black to clear. When the graphics card cannot change
 *      transparency within a shape, sixteen steps of two lines each do the same.
 * Entry: x, y, width, height.
 * Exit: nothing. */
/* @implements 0x006ED7C7 ff7 DrawReelShading */
void DrawReelShading(int xArg, int yArg, int width, int height)
{
    int myThirdNow;
    int theThirdKept;
    int third_height_cur;
    int third;
    ScreenVertex *curLowerStripeLowerRight;
    ScreenVertex *lowerStripeCornerCHere;
    ScreenVertex *ownLowerStripeLowerLeft;
    ScreenVertex *lowerStripeUpperLeftHeld;
    ScreenVertex *upperStripeLowerRight;
    ScreenVertex *upperStripeUpperRightUsed;
    ScreenVertex *upperStripeCornerB;
    ScreenVertex *upperStripeUpperLeftPointer;
    int stepStart;
    int stepEndWord;
    int clearColourUsed[1];
    int step;
    int oneStripeColour[1];
    ScreenVertex *lowerCornerD;
    ScreenVertex *lowerUpperRight;
    ScreenVertex *lowerLowerLeft;
    ScreenVertex *lowerUpperLeft;
    ScreenVertex *upperLowerRight;
    ScreenVertex *upperUpperRight;
    ScreenVertex *upperCornerB;
    ScreenVertex *upperCornerA;
    int depth;

    if (!IsMenuDrawing()) {
    } else {
        depth = 0x3e99999a;
        if (canShadeTransparency) {
            if (ReserveSpritePrimitives(2, blendedShapes)) {
                upperCornerA = blendedShapes->currentVertices;
                upperCornerA->x = (float)xArg;
                upperCornerA->y = (float)yArg;
                upperCornerA->z = depth;
                upperCornerA->rhw = 0x3f800000;
                upperCornerA->colour = -0x1000000;
                upperCornerA->specular = -0x1000000;
                upperCornerB = blendedShapes->currentVertices + 1;
                upperCornerB->x = (float)xArg;
                upperCornerB->y = (float)yArg + (float)(third = height / 3);
                upperCornerB->z = depth;
                upperCornerB->rhw = 0x3f800000;
                upperCornerB->colour = 0;
                upperCornerB->specular = -0x1000000;
                upperUpperRight = blendedShapes->currentVertices + 2;
                upperUpperRight->x = (float)xArg + (float)width;
                upperUpperRight->y = (float)yArg;
                upperUpperRight->z = depth;
                upperUpperRight->rhw = 0x3f800000;
                upperUpperRight->colour = -0x1000000;
                upperUpperRight->specular = -0x1000000;
                upperLowerRight = blendedShapes->currentVertices + 3;
                upperLowerRight->x = (float)xArg + (float)width;
                upperLowerRight->y = (float)yArg + (float)(third_height_cur = height / 3);
                upperLowerRight->z = depth;
                upperLowerRight->rhw = 0x3f800000;
                upperLowerRight->colour = 0;
                upperLowerRight->specular = -0x1000000;
                *(int *)((char *)blendedShapes + 112) += blendedShapes->vertexBytes;
                lowerUpperLeft = blendedShapes->currentVertices;
                lowerUpperLeft->x = (float)xArg;
                lowerUpperLeft->y = (float)yArg + (float)height - (float)(theThirdKept = height / 3);
                lowerUpperLeft->z = depth;
                lowerUpperLeft->rhw = 0x3f800000;
                lowerUpperLeft->colour = 0;
                lowerUpperLeft->specular = -0x1000000;
                lowerLowerLeft = blendedShapes->currentVertices + 1;
                lowerLowerLeft->x = (float)xArg;
                lowerLowerLeft->y = (float)yArg + (float)height;
                lowerLowerLeft->z = depth;
                lowerLowerLeft->rhw = 0x3f800000;
                lowerLowerLeft->colour = -0x1000000;
                lowerLowerLeft->specular = -0x1000000;
                lowerUpperRight = blendedShapes->currentVertices + 2;
                lowerUpperRight->x = (float)xArg + (float)width;
                lowerUpperRight->y = (float)yArg + (float)height - (float)(myThirdNow = height / 3);
                lowerUpperRight->z = depth;
                lowerUpperRight->rhw = 0x3f800000;
                lowerUpperRight->colour = 0;
                lowerUpperRight->specular = -0x1000000;
                lowerCornerD = blendedShapes->currentVertices + 3;
                lowerCornerD->x = (float)xArg + (float)width;
                lowerCornerD->y = (float)yArg + (float)height;
                lowerCornerD->z = depth;
                lowerCornerD->rhw = 0x3f800000;
                lowerCornerD->colour = -0x1000000;
                lowerCornerD->specular = -0x1000000;
            }
        } else {
            if (ReserveSpritePrimitives(32, blendedBoxes)) {
                clearColourUsed[0] = 0;
                oneStripeColour[0] = clearColourUsed[0];
                for (step = 0; step < 16; step++) {
                    stepStart = step * 2;
                    stepEndWord = stepStart + 2;
                    *(u8 *)((char *)oneStripeColour + 3) = 224 - step * 14;
                    *(u8 *)((char *)clearColourUsed + 3) = step * 14;
                    upperStripeUpperLeftPointer = blendedBoxes->currentVertices;
                    upperStripeUpperLeftPointer->x = (float)xArg;
                    upperStripeUpperLeftPointer->y = (float)yArg + (float)stepStart;
                    upperStripeUpperLeftPointer->z = depth;
                    upperStripeUpperLeftPointer->rhw = 0x3f800000;
                    upperStripeUpperLeftPointer->colour = oneStripeColour[0];
                    upperStripeUpperLeftPointer->specular = -0x1000000;
                    upperStripeCornerB = blendedBoxes->currentVertices + 1;
                    upperStripeCornerB->x = (float)xArg;
                    upperStripeCornerB->y = (float)yArg + (float)stepEndWord;
                    upperStripeCornerB->z = depth;
                    upperStripeCornerB->rhw = 0x3f800000;
                    upperStripeCornerB->colour = oneStripeColour[0];
                    upperStripeCornerB->specular = -0x1000000;
                    upperStripeUpperRightUsed = blendedBoxes->currentVertices + 2;
                    upperStripeUpperRightUsed->x = (float)xArg + (float)width;
                    upperStripeUpperRightUsed->y = (float)yArg + (float)stepStart;
                    upperStripeUpperRightUsed->z = depth;
                    upperStripeUpperRightUsed->rhw = 0x3f800000;
                    upperStripeUpperRightUsed->colour = oneStripeColour[0];
                    upperStripeUpperRightUsed->specular = -0x1000000;
                    upperStripeLowerRight = blendedBoxes->currentVertices + 3;
                    upperStripeLowerRight->x = (float)xArg + (float)width;
                    upperStripeLowerRight->y = (float)yArg + (float)stepEndWord;
                    upperStripeLowerRight->z = depth;
                    upperStripeLowerRight->rhw = 0x3f800000;
                    upperStripeLowerRight->colour = oneStripeColour[0];
                    upperStripeLowerRight->specular = -0x1000000;
                    *(int *)((char *)blendedBoxes + 112) += blendedBoxes->vertexBytes;
                    lowerStripeUpperLeftHeld = blendedBoxes->currentVertices;
                    lowerStripeUpperLeftHeld->x = (float)xArg;
                    lowerStripeUpperLeftHeld->y = (float)yArg + (float)height - (float)stepEndWord;
                    lowerStripeUpperLeftHeld->z = depth;
                    lowerStripeUpperLeftHeld->rhw = 0x3f800000;
                    lowerStripeUpperLeftHeld->colour = oneStripeColour[0];
                    lowerStripeUpperLeftHeld->specular = -0x1000000;
                    ownLowerStripeLowerLeft = blendedBoxes->currentVertices + 1;
                    ownLowerStripeLowerLeft->x = (float)xArg;
                    ownLowerStripeLowerLeft->y = (float)yArg + (float)height - (float)stepStart;
                    ownLowerStripeLowerLeft->z = depth;
                    ownLowerStripeLowerLeft->rhw = 0x3f800000;
                    ownLowerStripeLowerLeft->colour = oneStripeColour[0];
                    ownLowerStripeLowerLeft->specular = -0x1000000;
                    lowerStripeCornerCHere = blendedBoxes->currentVertices + 2;
                    lowerStripeCornerCHere->x = (float)xArg + (float)width;
                    lowerStripeCornerCHere->y = (float)yArg + (float)height - (float)stepEndWord;
                    lowerStripeCornerCHere->z = depth;
                    lowerStripeCornerCHere->rhw = 0x3f800000;
                    lowerStripeCornerCHere->colour = oneStripeColour[0];
                    lowerStripeCornerCHere->specular = -0x1000000;
                    curLowerStripeLowerRight = blendedBoxes->currentVertices + 3;
                    curLowerStripeLowerRight->x = (float)xArg + (float)width;
                    curLowerStripeLowerRight->y = (float)yArg + (float)height - (float)stepStart;
                    curLowerStripeLowerRight->z = depth;
                    curLowerStripeLowerRight->rhw = 0x3f800000;
                    curLowerStripeLowerRight->colour = oneStripeColour[0];
                    curLowerStripeLowerRight->specular = -0x1000000;
                    if (step != 16) {
                        *(int *)((char *)blendedBoxes + 112) += blendedBoxes->vertexBytes;
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Draws a part of the window pictures on the 640 by 480 screen.
 * HOW: All numbers for the picture are doubled first, as they are given for the small one. The
 *      large picture is cut into four of 256 by 256, so a part that lies over a cut is drawn as
 *      two or four rectangles, each from its own picture.
 * Entry: x, y, place and size in the small picture, colour, not 0 to add it to what is behind,
 *        a value that is not used, depth.
 * Exit: nothing. */
/* @implements 0x006EDDBB ff7 DrawMenuSprite */
void DrawMenuSprite(int xArg, int yArg, int pictureX, int pictureY, int width, int height, int colourArg, int glows, int unusedValue, int depth)
{
    ScreenVertex *onePartFourLowerRight;
    ScreenVertex *myPartFourUpperRight;
    ScreenVertex *partFourLowerLeft;
    ScreenVertex *partFourUpperLeftHeld;
    ScreenVertex *partThreeCornerD;
    ScreenVertex *partThreeUpperRight;
    ScreenVertex *myPartThreeLowerLeft;
    ScreenVertex *onePartThreeUpperLeft;
    ScreenVertex *thisPartTwoLowerRight;
    ScreenVertex *partTwoCornerC;
    ScreenVertex *partTwoLowerLeft;
    ScreenVertex *partTwoCornerA;
    ScreenVertex *partOneLowerRight;
    ScreenVertex *partOneCornerC;
    ScreenVertex *partOneCornerBNow;
    ScreenVertex *curPartOneCornerA;
    ScreenVertex *bottomPartLowerRightPointer;
    ScreenVertex *bottomPartCornerC;
    ScreenVertex *bottomPartLowerLeft;
    ScreenVertex *oneBottomPartUpperLeft;
    ScreenVertex *topPartLowerRightHeld;
    ScreenVertex *topPartCornerC;
    ScreenVertex *topPartCornerBHeld;
    ScreenVertex *topPartUpperLeftKept;
    ScreenVertex *rightPartCornerD;
    ScreenVertex *rightPartUpperRight;
    ScreenVertex *rightPartCornerB;
    ScreenVertex *rightPartCornerARef;
    ScreenVertex *leftPartLowerRightNow;
    ScreenVertex *leftPartUpperRightUsed;
    ScreenVertex *leftPartCornerBPointer;
    ScreenVertex *leftPartCornerAUsed;
    ScreenVertex *theWholeCornerD;
    ScreenVertex *wholeUpperRight;
    ScreenVertex *wholeLowerLeft;
    ScreenVertex *thisWholeUpperLeft;
    s16 pictureCase;
    s16 oneFirstTop;
    float myHeightV;
    float widthU;
    s16 bottomBeyond;
    s16 topBeyond;
    s16 secondU;
    float topV;
    s16 ownFirstLeft;
    float leftUCur;
    s16 rightBeyond;
    s16 startsRightHeld;
    s16 theSecondHeight;
    s16 ownFirstHeight;
    DrawingList *listUsed;
    s16 secondWidthNow;
    s16 firstWidth;
    s16 mySecondV;

    if (!IsMenuDrawing()) {
        return;
    }
    pictureX *= 2;
    pictureY *= 2;
    width *= 2;
    height *= 2;
    startsRightHeld = pictureX >= 256;
    rightBeyond = pictureX + width > 256;
    topBeyond = pictureY >= 256;
    bottomBeyond = pictureY + height > 256;
    if (startsRightHeld == rightBeyond && topBeyond == bottomBeyond) {
        pictureCase = startsRightHeld * 2 | topBeyond;
        switch ((u32)pictureCase) {
        case 0:
            ownFirstLeft = pictureX;
            oneFirstTop = pictureY;
            if (glows) {
                listUsed = (DrawingList *)windowTextureAGlow;
            } else {
                listUsed = (DrawingList *)windowTextureA;
            }
            break;
        case 1:
            ownFirstLeft = pictureX;
            oneFirstTop = pictureY - 256;
            if (glows) {
                listUsed = (DrawingList *)windowTextureCGlow;
            } else {
                listUsed = (DrawingList *)windowTextureC;
            }
            break;
        case 2:
            ownFirstLeft = pictureX - 256;
            oneFirstTop = pictureY;
            if (glows) {
                listUsed = (DrawingList *)windowTextureBGlow;
            } else {
                listUsed = windowTextureB;
            }
            break;
        case 3:
            ownFirstLeft = pictureX - 256;
            oneFirstTop = pictureY - 256;
            if (glows) {
                listUsed = (DrawingList *)windowTextureDGlow;
            } else {
                listUsed = windowTextureD;
            }
        }
        if (ReserveSpritePrimitives(1, listUsed)) {
            leftUCur = (float)ownFirstLeft * 0.00390625f;
            topV = (float)oneFirstTop * 0.00390625f;
            widthU = (float)width * 0.00390625f;
            myHeightV = (float)height * 0.00390625f;
            thisWholeUpperLeft = listUsed->currentVertices;
            thisWholeUpperLeft->x = (float)xArg;
            thisWholeUpperLeft->y = (float)yArg;
            thisWholeUpperLeft->z = depth;
            thisWholeUpperLeft->rhw = 0x3f800000;
            thisWholeUpperLeft->colour = -0x7f000001;
            thisWholeUpperLeft->specular = -0x1000000;
            thisWholeUpperLeft->u = *(int *)&leftUCur;
            thisWholeUpperLeft->v = *(int *)&topV;
            wholeLowerLeft = listUsed->currentVertices + 1;
            wholeLowerLeft->x = (float)xArg;
            wholeLowerLeft->y = (float)yArg + (float)height;
            wholeLowerLeft->z = depth;
            wholeLowerLeft->rhw = 0x3f800000;
            wholeLowerLeft->colour = -0x7f000001;
            wholeLowerLeft->specular = -0x1000000;
            wholeLowerLeft->u = *(int *)&leftUCur;
            *(float *)&wholeLowerLeft->v = topV + myHeightV;
            wholeUpperRight = listUsed->currentVertices + 2;
            wholeUpperRight->x = (float)xArg + (float)width;
            wholeUpperRight->y = (float)yArg;
            wholeUpperRight->z = depth;
            wholeUpperRight->rhw = 0x3f800000;
            wholeUpperRight->colour = -0x7f000001;
            wholeUpperRight->specular = -0x1000000;
            *(float *)&wholeUpperRight->u = leftUCur + widthU;
            wholeUpperRight->v = *(int *)&topV;
            theWholeCornerD = listUsed->currentVertices + 3;
            theWholeCornerD->x = (float)xArg + (float)width;
            theWholeCornerD->y = (float)yArg + (float)height;
            theWholeCornerD->z = depth;
            theWholeCornerD->rhw = 0x3f800000;
            theWholeCornerD->colour = -0x7f000001;
            theWholeCornerD->specular = -0x1000000;
            *(float *)&theWholeCornerD->u = leftUCur + widthU;
            *(float *)&theWholeCornerD->v = topV + myHeightV;
            *listUsed->currentPalette = colourArg;
            listUsed->lastPalette = colourArg;
        }
    } else {
        if (!startsRightHeld && rightBeyond) {
            if (topBeyond) {
                pictureCase = 2;
            } else if (bottomBeyond) {
                pictureCase = 5;
            } else {
                pictureCase = 1;
            }
        } else if (startsRightHeld) {
            pictureCase = 4;
        } else {
            pictureCase = 3;
        }
        switch ((u32)pictureCase) {
        case 1:
        case 2:
            ownFirstLeft = pictureX;
            oneFirstTop = pictureY;
            firstWidth = 256 - pictureX;
            ownFirstHeight = height;
            secondU = 0;
            mySecondV = pictureY;
            secondWidthNow = pictureX + width + (-256);
            theSecondHeight = height;
            if (glows) {
                listUsed = pictureCase == 1 ? (DrawingList *)windowTextureAGlow : (DrawingList *)windowTextureCGlow;
            } else {
                listUsed = pictureCase == 1 ? (DrawingList *)windowTextureA : (DrawingList *)windowTextureC;
            }
            if (ReserveSpritePrimitives(1, listUsed)) {
                leftUCur = (float)ownFirstLeft * 0.00390625f;
                topV = (float)oneFirstTop * 0.00390625f;
                widthU = (float)firstWidth * 0.00390625f;
                myHeightV = (float)ownFirstHeight * 0.00390625f;
                leftPartCornerAUsed = listUsed->currentVertices;
                leftPartCornerAUsed->x = (float)xArg;
                leftPartCornerAUsed->y = (float)yArg;
                leftPartCornerAUsed->z = depth;
                leftPartCornerAUsed->rhw = 0x3f800000;
                leftPartCornerAUsed->colour = -0x7f000001;
                leftPartCornerAUsed->specular = -0x1000000;
                leftPartCornerAUsed->u = *(int *)&leftUCur;
                leftPartCornerAUsed->v = *(int *)&topV;
                leftPartCornerBPointer = listUsed->currentVertices + 1;
                leftPartCornerBPointer->x = (float)xArg;
                leftPartCornerBPointer->y = (float)yArg + (float)ownFirstHeight;
                leftPartCornerBPointer->z = depth;
                leftPartCornerBPointer->rhw = 0x3f800000;
                leftPartCornerBPointer->colour = -0x7f000001;
                leftPartCornerBPointer->specular = -0x1000000;
                leftPartCornerBPointer->u = *(int *)&leftUCur;
                *(float *)&leftPartCornerBPointer->v = topV + myHeightV;
                leftPartUpperRightUsed = listUsed->currentVertices + 2;
                leftPartUpperRightUsed->x = (float)xArg + (float)firstWidth;
                leftPartUpperRightUsed->y = (float)yArg;
                leftPartUpperRightUsed->z = depth;
                leftPartUpperRightUsed->rhw = 0x3f800000;
                leftPartUpperRightUsed->colour = -0x7f000001;
                leftPartUpperRightUsed->specular = -0x1000000;
                *(float *)&leftPartUpperRightUsed->u = leftUCur + widthU;
                leftPartUpperRightUsed->v = *(int *)&topV;
                leftPartLowerRightNow = listUsed->currentVertices + 3;
                leftPartLowerRightNow->x = (float)xArg + (float)firstWidth;
                leftPartLowerRightNow->y = (float)yArg + (float)ownFirstHeight;
                leftPartLowerRightNow->z = depth;
                leftPartLowerRightNow->rhw = 0x3f800000;
                leftPartLowerRightNow->colour = -0x7f000001;
                leftPartLowerRightNow->specular = -0x1000000;
                *(float *)&leftPartLowerRightNow->u = leftUCur + widthU;
                *(float *)&leftPartLowerRightNow->v = topV + myHeightV;
                *listUsed->currentPalette = colourArg;
                listUsed->lastPalette = colourArg;
            }
            if (glows) {
                listUsed = pictureCase == 1 ? (DrawingList *)windowTextureBGlow : (DrawingList *)windowTextureDGlow;
            } else {
                listUsed = pictureCase == 1 ? windowTextureB : windowTextureD;
            }
            if (ReserveSpritePrimitives(1, listUsed)) {
                leftUCur = (float)secondU * 0.00390625f;
                topV = (float)mySecondV * 0.00390625f;
                widthU = (float)secondWidthNow * 0.00390625f;
                myHeightV = (float)theSecondHeight * 0.00390625f;
                xArg += firstWidth;
                rightPartCornerARef = listUsed->currentVertices;
                rightPartCornerARef->x = (float)xArg;
                rightPartCornerARef->y = (float)yArg;
                rightPartCornerARef->z = depth;
                rightPartCornerARef->rhw = 0x3f800000;
                rightPartCornerARef->colour = -0x7f000001;
                rightPartCornerARef->specular = -0x1000000;
                rightPartCornerARef->u = *(int *)&leftUCur;
                rightPartCornerARef->v = *(int *)&topV;
                rightPartCornerB = listUsed->currentVertices + 1;
                rightPartCornerB->x = (float)xArg;
                rightPartCornerB->y = (float)yArg + (float)theSecondHeight;
                rightPartCornerB->z = depth;
                rightPartCornerB->rhw = 0x3f800000;
                rightPartCornerB->colour = -0x7f000001;
                rightPartCornerB->specular = -0x1000000;
                rightPartCornerB->u = *(int *)&leftUCur;
                *(float *)&rightPartCornerB->v = topV + myHeightV;
                rightPartUpperRight = listUsed->currentVertices + 2;
                rightPartUpperRight->x = (float)xArg + (float)secondWidthNow;
                rightPartUpperRight->y = (float)yArg;
                rightPartUpperRight->z = depth;
                rightPartUpperRight->rhw = 0x3f800000;
                rightPartUpperRight->colour = -0x7f000001;
                rightPartUpperRight->specular = -0x1000000;
                *(float *)&rightPartUpperRight->u = leftUCur + widthU;
                rightPartUpperRight->v = *(int *)&topV;
                rightPartCornerD = listUsed->currentVertices + 3;
                rightPartCornerD->x = (float)xArg + (float)secondWidthNow;
                rightPartCornerD->y = (float)yArg + (float)theSecondHeight;
                rightPartCornerD->z = depth;
                rightPartCornerD->rhw = 0x3f800000;
                rightPartCornerD->colour = -0x7f000001;
                rightPartCornerD->specular = -0x1000000;
                *(float *)&rightPartCornerD->u = leftUCur + widthU;
                *(float *)&rightPartCornerD->v = topV + myHeightV;
                *listUsed->currentPalette = colourArg;
                listUsed->lastPalette = colourArg;
            }
            break;
        case 3:
        case 4:
            ownFirstLeft = pictureX;
            oneFirstTop = pictureY;
            firstWidth = width;
            ownFirstHeight = 256 - pictureY;
            secondU = pictureX;
            mySecondV = 0;
            secondWidthNow = width;
            theSecondHeight = pictureY + height + (-256);
            if (glows) {
                listUsed = pictureCase == 3 ? (DrawingList *)windowTextureAGlow : (DrawingList *)windowTextureBGlow;
            } else {
                listUsed = pictureCase == 3 ? (DrawingList *)windowTextureA : windowTextureB;
            }
            if (ReserveSpritePrimitives(1, listUsed)) {
                leftUCur = (float)ownFirstLeft * 0.00390625f;
                topV = (float)oneFirstTop * 0.00390625f;
                widthU = (float)firstWidth * 0.00390625f;
                myHeightV = (float)ownFirstHeight * 0.00390625f;
                topPartUpperLeftKept = listUsed->currentVertices;
                topPartUpperLeftKept->x = (float)xArg;
                topPartUpperLeftKept->y = (float)yArg;
                topPartUpperLeftKept->z = depth;
                topPartUpperLeftKept->rhw = 0x3f800000;
                topPartUpperLeftKept->colour = -0x7f000001;
                topPartUpperLeftKept->specular = -0x1000000;
                topPartUpperLeftKept->u = *(int *)&leftUCur;
                topPartUpperLeftKept->v = *(int *)&topV;
                topPartCornerBHeld = listUsed->currentVertices + 1;
                topPartCornerBHeld->x = (float)xArg;
                topPartCornerBHeld->y = (float)yArg + (float)ownFirstHeight;
                topPartCornerBHeld->z = depth;
                topPartCornerBHeld->rhw = 0x3f800000;
                topPartCornerBHeld->colour = -0x7f000001;
                topPartCornerBHeld->specular = -0x1000000;
                topPartCornerBHeld->u = *(int *)&leftUCur;
                *(float *)&topPartCornerBHeld->v = topV + myHeightV;
                topPartCornerC = listUsed->currentVertices + 2;
                topPartCornerC->x = (float)xArg + (float)firstWidth;
                topPartCornerC->y = (float)yArg;
                topPartCornerC->z = depth;
                topPartCornerC->rhw = 0x3f800000;
                topPartCornerC->colour = -0x7f000001;
                topPartCornerC->specular = -0x1000000;
                *(float *)&topPartCornerC->u = leftUCur + widthU;
                topPartCornerC->v = *(int *)&topV;
                topPartLowerRightHeld = listUsed->currentVertices + 3;
                topPartLowerRightHeld->x = (float)xArg + (float)firstWidth;
                topPartLowerRightHeld->y = (float)yArg + (float)ownFirstHeight;
                topPartLowerRightHeld->z = depth;
                topPartLowerRightHeld->rhw = 0x3f800000;
                topPartLowerRightHeld->colour = -0x7f000001;
                topPartLowerRightHeld->specular = -0x1000000;
                *(float *)&topPartLowerRightHeld->u = leftUCur + widthU;
                *(float *)&topPartLowerRightHeld->v = topV + myHeightV;
                *listUsed->currentPalette = colourArg;
                listUsed->lastPalette = colourArg;
            }
            if (glows) {
                listUsed = pictureCase == 3 ? (DrawingList *)windowTextureCGlow : (DrawingList *)windowTextureDGlow;
            } else {
                listUsed = pictureCase == 3 ? (DrawingList *)windowTextureC : windowTextureD;
            }
            if (ReserveSpritePrimitives(1, listUsed)) {
                leftUCur = (float)secondU * 0.00390625f;
                topV = (float)mySecondV * 0.00390625f;
                widthU = (float)secondWidthNow * 0.00390625f;
                myHeightV = (float)theSecondHeight * 0.00390625f;
                yArg += ownFirstHeight;
                oneBottomPartUpperLeft = listUsed->currentVertices;
                oneBottomPartUpperLeft->x = (float)xArg;
                oneBottomPartUpperLeft->y = (float)yArg;
                oneBottomPartUpperLeft->z = depth;
                oneBottomPartUpperLeft->rhw = 0x3f800000;
                oneBottomPartUpperLeft->colour = -0x7f000001;
                oneBottomPartUpperLeft->specular = -0x1000000;
                oneBottomPartUpperLeft->u = *(int *)&leftUCur;
                oneBottomPartUpperLeft->v = *(int *)&topV;
                bottomPartLowerLeft = listUsed->currentVertices + 1;
                bottomPartLowerLeft->x = (float)xArg;
                bottomPartLowerLeft->y = (float)yArg + (float)theSecondHeight;
                bottomPartLowerLeft->z = depth;
                bottomPartLowerLeft->rhw = 0x3f800000;
                bottomPartLowerLeft->colour = -0x7f000001;
                bottomPartLowerLeft->specular = -0x1000000;
                bottomPartLowerLeft->u = *(int *)&leftUCur;
                *(float *)&bottomPartLowerLeft->v = topV + myHeightV;
                bottomPartCornerC = listUsed->currentVertices + 2;
                bottomPartCornerC->x = (float)xArg + (float)secondWidthNow;
                bottomPartCornerC->y = (float)yArg;
                bottomPartCornerC->z = depth;
                bottomPartCornerC->rhw = 0x3f800000;
                bottomPartCornerC->colour = -0x7f000001;
                bottomPartCornerC->specular = -0x1000000;
                *(float *)&bottomPartCornerC->u = leftUCur + widthU;
                bottomPartCornerC->v = *(int *)&topV;
                bottomPartLowerRightPointer = listUsed->currentVertices + 3;
                bottomPartLowerRightPointer->x = (float)xArg + (float)secondWidthNow;
                bottomPartLowerRightPointer->y = (float)yArg + (float)theSecondHeight;
                bottomPartLowerRightPointer->z = depth;
                bottomPartLowerRightPointer->rhw = 0x3f800000;
                bottomPartLowerRightPointer->colour = -0x7f000001;
                bottomPartLowerRightPointer->specular = -0x1000000;
                *(float *)&bottomPartLowerRightPointer->u = leftUCur + widthU;
                *(float *)&bottomPartLowerRightPointer->v = topV + myHeightV;
                *listUsed->currentPalette = colourArg;
                listUsed->lastPalette = colourArg;
            }
            break;
        case 5:
            ownFirstLeft = pictureX;
            oneFirstTop = pictureY;
            firstWidth = 256 - pictureX;
            ownFirstHeight = 256 - pictureY;
            secondU = 0;
            mySecondV = pictureY;
            secondWidthNow = pictureX + width + (-256);
            theSecondHeight = 256 - pictureY;
            if (glows) {
                listUsed = (DrawingList *)windowTextureAGlow;
            } else {
                listUsed = (DrawingList *)windowTextureA;
            }
            if (ReserveSpritePrimitives(1, listUsed)) {
                leftUCur = (float)ownFirstLeft * 0.00390625f;
                topV = (float)oneFirstTop * 0.00390625f;
                widthU = (float)firstWidth * 0.00390625f;
                myHeightV = (float)ownFirstHeight * 0.00390625f;
                curPartOneCornerA = listUsed->currentVertices;
                curPartOneCornerA->x = (float)xArg;
                curPartOneCornerA->y = (float)yArg;
                curPartOneCornerA->z = depth;
                curPartOneCornerA->rhw = 0x3f800000;
                curPartOneCornerA->colour = -0x7f000001;
                curPartOneCornerA->specular = -0x1000000;
                curPartOneCornerA->u = *(int *)&leftUCur;
                curPartOneCornerA->v = *(int *)&topV;
                partOneCornerBNow = listUsed->currentVertices + 1;
                partOneCornerBNow->x = (float)xArg;
                partOneCornerBNow->y = (float)yArg + (float)ownFirstHeight;
                partOneCornerBNow->z = depth;
                partOneCornerBNow->rhw = 0x3f800000;
                partOneCornerBNow->colour = -0x7f000001;
                partOneCornerBNow->specular = -0x1000000;
                partOneCornerBNow->u = *(int *)&leftUCur;
                *(float *)&partOneCornerBNow->v = topV + myHeightV;
                partOneCornerC = listUsed->currentVertices + 2;
                partOneCornerC->x = (float)xArg + (float)firstWidth;
                partOneCornerC->y = (float)yArg;
                partOneCornerC->z = depth;
                partOneCornerC->rhw = 0x3f800000;
                partOneCornerC->colour = -0x7f000001;
                partOneCornerC->specular = -0x1000000;
                *(float *)&partOneCornerC->u = leftUCur + widthU;
                partOneCornerC->v = *(int *)&topV;
                partOneLowerRight = listUsed->currentVertices + 3;
                partOneLowerRight->x = (float)xArg + (float)firstWidth;
                partOneLowerRight->y = (float)yArg + (float)ownFirstHeight;
                partOneLowerRight->z = depth;
                partOneLowerRight->rhw = 0x3f800000;
                partOneLowerRight->colour = -0x7f000001;
                partOneLowerRight->specular = -0x1000000;
                *(float *)&partOneLowerRight->u = leftUCur + widthU;
                *(float *)&partOneLowerRight->v = topV + myHeightV;
                *listUsed->currentPalette = colourArg;
                listUsed->lastPalette = colourArg;
            }
            if (glows) {
                listUsed = (DrawingList *)windowTextureBGlow;
            } else {
                listUsed = windowTextureB;
            }
            if (ReserveSpritePrimitives(1, listUsed)) {
                leftUCur = (float)secondU * 0.00390625f;
                topV = (float)mySecondV * 0.00390625f;
                widthU = (float)secondWidthNow * 0.00390625f;
                myHeightV = (float)theSecondHeight * 0.00390625f;
                xArg += firstWidth;
                partTwoCornerA = listUsed->currentVertices;
                partTwoCornerA->x = (float)xArg;
                partTwoCornerA->y = (float)yArg;
                partTwoCornerA->z = depth;
                partTwoCornerA->rhw = 0x3f800000;
                partTwoCornerA->colour = -0x7f000001;
                partTwoCornerA->specular = -0x1000000;
                partTwoCornerA->u = *(int *)&leftUCur;
                partTwoCornerA->v = *(int *)&topV;
                partTwoLowerLeft = listUsed->currentVertices + 1;
                partTwoLowerLeft->x = (float)xArg;
                partTwoLowerLeft->y = (float)yArg + (float)theSecondHeight;
                partTwoLowerLeft->z = depth;
                partTwoLowerLeft->rhw = 0x3f800000;
                partTwoLowerLeft->colour = -0x7f000001;
                partTwoLowerLeft->specular = -0x1000000;
                partTwoLowerLeft->u = *(int *)&leftUCur;
                *(float *)&partTwoLowerLeft->v = topV + myHeightV;
                partTwoCornerC = listUsed->currentVertices + 2;
                partTwoCornerC->x = (float)xArg + (float)secondWidthNow;
                partTwoCornerC->y = (float)yArg;
                partTwoCornerC->z = depth;
                partTwoCornerC->rhw = 0x3f800000;
                partTwoCornerC->colour = -0x7f000001;
                partTwoCornerC->specular = -0x1000000;
                *(float *)&partTwoCornerC->u = leftUCur + widthU;
                partTwoCornerC->v = *(int *)&topV;
                thisPartTwoLowerRight = listUsed->currentVertices + 3;
                thisPartTwoLowerRight->x = (float)xArg + (float)secondWidthNow;
                thisPartTwoLowerRight->y = (float)yArg + (float)theSecondHeight;
                thisPartTwoLowerRight->z = depth;
                thisPartTwoLowerRight->rhw = 0x3f800000;
                thisPartTwoLowerRight->colour = -0x7f000001;
                thisPartTwoLowerRight->specular = -0x1000000;
                *(float *)&thisPartTwoLowerRight->u = leftUCur + widthU;
                *(float *)&thisPartTwoLowerRight->v = topV + myHeightV;
                *listUsed->currentPalette = colourArg;
                listUsed->lastPalette = colourArg;
            }
            xArg -= firstWidth;
            yArg += ownFirstHeight;
            oneFirstTop = 0;
            ownFirstHeight = pictureY + height + (-256);
            mySecondV = 0;
            theSecondHeight = pictureY + height + (-256);
            if (glows) {
                listUsed = (DrawingList *)windowTextureCGlow;
            } else {
                listUsed = (DrawingList *)windowTextureC;
            }
            if (ReserveSpritePrimitives(1, listUsed)) {
                leftUCur = (float)ownFirstLeft * 0.00390625f;
                topV = (float)oneFirstTop * 0.00390625f;
                widthU = (float)firstWidth * 0.00390625f;
                myHeightV = (float)ownFirstHeight * 0.00390625f;
                onePartThreeUpperLeft = listUsed->currentVertices;
                onePartThreeUpperLeft->x = (float)xArg;
                onePartThreeUpperLeft->y = (float)yArg;
                onePartThreeUpperLeft->z = depth;
                onePartThreeUpperLeft->rhw = 0x3f800000;
                onePartThreeUpperLeft->colour = -0x7f000001;
                onePartThreeUpperLeft->specular = -0x1000000;
                onePartThreeUpperLeft->u = *(int *)&leftUCur;
                onePartThreeUpperLeft->v = *(int *)&topV;
                myPartThreeLowerLeft = listUsed->currentVertices + 1;
                myPartThreeLowerLeft->x = (float)xArg;
                myPartThreeLowerLeft->y = (float)yArg + (float)ownFirstHeight;
                myPartThreeLowerLeft->z = depth;
                myPartThreeLowerLeft->rhw = 0x3f800000;
                myPartThreeLowerLeft->colour = -0x7f000001;
                myPartThreeLowerLeft->specular = -0x1000000;
                myPartThreeLowerLeft->u = *(int *)&leftUCur;
                *(float *)&myPartThreeLowerLeft->v = topV + myHeightV;
                partThreeUpperRight = listUsed->currentVertices + 2;
                partThreeUpperRight->x = (float)xArg + (float)firstWidth;
                partThreeUpperRight->y = (float)yArg;
                partThreeUpperRight->z = depth;
                partThreeUpperRight->rhw = 0x3f800000;
                partThreeUpperRight->colour = -0x7f000001;
                partThreeUpperRight->specular = -0x1000000;
                *(float *)&partThreeUpperRight->u = leftUCur + widthU;
                partThreeUpperRight->v = *(int *)&topV;
                partThreeCornerD = listUsed->currentVertices + 3;
                partThreeCornerD->x = (float)xArg + (float)firstWidth;
                partThreeCornerD->y = (float)yArg + (float)ownFirstHeight;
                partThreeCornerD->z = depth;
                partThreeCornerD->rhw = 0x3f800000;
                partThreeCornerD->colour = -0x7f000001;
                partThreeCornerD->specular = -0x1000000;
                *(float *)&partThreeCornerD->u = leftUCur + widthU;
                *(float *)&partThreeCornerD->v = topV + myHeightV;
                *listUsed->currentPalette = colourArg;
                listUsed->lastPalette = colourArg;
            }
            if (glows) {
                listUsed = (DrawingList *)windowTextureDGlow;
            } else {
                listUsed = windowTextureD;
            }
            if (ReserveSpritePrimitives(1, listUsed)) {
                leftUCur = (float)secondU * 0.00390625f;
                topV = (float)mySecondV * 0.00390625f;
                widthU = (float)secondWidthNow * 0.00390625f;
                myHeightV = (float)theSecondHeight * 0.00390625f;
                xArg += firstWidth;
                partFourUpperLeftHeld = listUsed->currentVertices;
                partFourUpperLeftHeld->x = (float)xArg;
                partFourUpperLeftHeld->y = (float)yArg;
                partFourUpperLeftHeld->z = depth;
                partFourUpperLeftHeld->rhw = 0x3f800000;
                partFourUpperLeftHeld->colour = -0x7f000001;
                partFourUpperLeftHeld->specular = -0x1000000;
                partFourUpperLeftHeld->u = *(int *)&leftUCur;
                partFourUpperLeftHeld->v = *(int *)&topV;
                partFourLowerLeft = listUsed->currentVertices + 1;
                partFourLowerLeft->x = (float)xArg;
                partFourLowerLeft->y = (float)yArg + (float)theSecondHeight;
                partFourLowerLeft->z = depth;
                partFourLowerLeft->rhw = 0x3f800000;
                partFourLowerLeft->colour = -0x7f000001;
                partFourLowerLeft->specular = -0x1000000;
                partFourLowerLeft->u = *(int *)&leftUCur;
                *(float *)&partFourLowerLeft->v = topV + myHeightV;
                myPartFourUpperRight = listUsed->currentVertices + 2;
                myPartFourUpperRight->x = (float)xArg + (float)secondWidthNow;
                myPartFourUpperRight->y = (float)yArg;
                myPartFourUpperRight->z = depth;
                myPartFourUpperRight->rhw = 0x3f800000;
                myPartFourUpperRight->colour = -0x7f000001;
                myPartFourUpperRight->specular = -0x1000000;
                *(float *)&myPartFourUpperRight->u = leftUCur + widthU;
                myPartFourUpperRight->v = *(int *)&topV;
                onePartFourLowerRight = listUsed->currentVertices + 3;
                onePartFourLowerRight->x = (float)xArg + (float)secondWidthNow;
                onePartFourLowerRight->y = (float)yArg + (float)theSecondHeight;
                onePartFourLowerRight->z = depth;
                onePartFourLowerRight->rhw = 0x3f800000;
                onePartFourLowerRight->colour = -0x7f000001;
                onePartFourLowerRight->specular = -0x1000000;
                *(float *)&onePartFourLowerRight->u = leftUCur + widthU;
                *(float *)&onePartFourLowerRight->v = topV + myHeightV;
                *listUsed->currentPalette = colourArg;
                listUsed->lastPalette = colourArg;
            }
        }
    }
}

/* WHAT IT DOES: Draws a number with blanks before it on the 640 by 480 screen.
 * HOW: Goes from the highest place down and leaves out zeros before the first other digit; the
 *      last digit is always drawn. With three places the number is held at 999. A digit takes
 *      12 pixels with the pictures of the menu, else 14.
 * Entry: x, y, the number, how many places, colour, depth.
 * Exit: nothing. */
/* @implements 0x006EF8F4 ff7 DrawNumber */
void DrawNumber(int xArg, int yArg, int number, s8 places, s8 colourArg, int depth)
{
    ScreenVertex *thisLastDigitLowerRight;
    ScreenVertex *lastDigitUpperRightAt;
    ScreenVertex *lastDigitLowerLeft;
    ScreenVertex *last_digit_upper_left_local;
    ScreenVertex *digitLowerRight;
    ScreenVertex *myDigitUpperRight;
    ScreenVertex *digitLowerLeft;
    ScreenVertex *digitCornerA;
    float textureHeightHere;
    float textureWidth;
    float ownTextureTop;
    float textureLeft;
    s16 place;
    int ownDigitX;
    u32 rest;
    u32 ownPlaceValue;
    s16 curIsLeading;

    if (!IsMenuDrawing()) {
    } else {
        ownPlaceValue = 1;
        curIsLeading = ownPlaceValue;
        for (place = 1; place < places; place++) {
            ownPlaceValue *= 10;
        }
        rest = number;
        if (places == 3 && rest > 999) {
            rest = 999;
        }
        for (place = 1; place < places; place++) {
            if (!curIsLeading || rest / ownPlaceValue) {
                curIsLeading = 0;
                if (ReserveSpritePrimitives(1, windowTextureB)) {
                    textureLeft = (float)(rest / ownPlaceValue * 16 + 16) * 0.00390625f;
                    ownTextureTop = 0.0f;
                    textureWidth = 0.0546875f;
                    textureHeightHere = 0.0625f;
                    if (usesMenuFont) {
                        ownDigitX = xArg + (place - 1) * 12;
                    } else {
                        ownDigitX = xArg + (place - 1) * 14;
                    }
                    digitCornerA = windowTextureB->currentVertices;
                    digitCornerA->x = (float)ownDigitX;
                    digitCornerA->y = (float)yArg;
                    digitCornerA->z = depth;
                    digitCornerA->rhw = 0x3f800000;
                    digitCornerA->colour = -0x7f000001;
                    digitCornerA->specular = -0x1000000;
                    digitCornerA->u = *(int *)&textureLeft;
                    digitCornerA->v = *(int *)&ownTextureTop;
                    digitLowerLeft = windowTextureB->currentVertices + 1;
                    digitLowerLeft->x = (float)ownDigitX;
                    digitLowerLeft->y = (float)yArg + 16.0f;
                    digitLowerLeft->z = depth;
                    digitLowerLeft->rhw = 0x3f800000;
                    digitLowerLeft->colour = -0x7f000001;
                    digitLowerLeft->specular = -0x1000000;
                    digitLowerLeft->u = *(int *)&textureLeft;
                    *(float *)&digitLowerLeft->v = ownTextureTop + textureHeightHere;
                    myDigitUpperRight = windowTextureB->currentVertices + 2;
                    myDigitUpperRight->x = (float)ownDigitX + 14.0f;
                    myDigitUpperRight->y = (float)yArg;
                    myDigitUpperRight->z = depth;
                    myDigitUpperRight->rhw = 0x3f800000;
                    myDigitUpperRight->colour = -0x7f000001;
                    myDigitUpperRight->specular = -0x1000000;
                    *(float *)&myDigitUpperRight->u = textureLeft + textureWidth;
                    myDigitUpperRight->v = *(int *)&ownTextureTop;
                    digitLowerRight = windowTextureB->currentVertices + 3;
                    digitLowerRight->x = (float)ownDigitX + 14.0f;
                    digitLowerRight->y = (float)yArg + 16.0f;
                    digitLowerRight->z = depth;
                    digitLowerRight->rhw = 0x3f800000;
                    digitLowerRight->colour = -0x7f000001;
                    digitLowerRight->specular = -0x1000000;
                    *(float *)&digitLowerRight->u = textureLeft + textureWidth;
                    *(float *)&digitLowerRight->v = ownTextureTop + textureHeightHere;
                    *windowTextureB->currentPalette = colourArg;
                    windowTextureB->lastPalette = (int)((void *)colourArg);
                }
            }
            rest %= ownPlaceValue;
            ownPlaceValue /= 10;
        }
        if (ReserveSpritePrimitives(1, windowTextureB)) {
            textureLeft = (float)(rest * 16 + 16) * 0.00390625f;
            ownTextureTop = 0.0f;
            textureWidth = 0.0546875f;
            textureHeightHere = 0.0625f;
            if (usesMenuFont) {
                ownDigitX = xArg + (places - 1) * 12;
            } else {
                ownDigitX = xArg + (places - 1) * 14;
            }
            last_digit_upper_left_local = windowTextureB->currentVertices;
            last_digit_upper_left_local->x = (float)ownDigitX;
            last_digit_upper_left_local->y = (float)yArg;
            last_digit_upper_left_local->z = depth;
            last_digit_upper_left_local->rhw = 0x3f800000;
            last_digit_upper_left_local->colour = -0x7f000001;
            last_digit_upper_left_local->specular = -0x1000000;
            last_digit_upper_left_local->u = *(int *)&textureLeft;
            last_digit_upper_left_local->v = *(int *)&ownTextureTop;
            lastDigitLowerLeft = windowTextureB->currentVertices + 1;
            lastDigitLowerLeft->x = (float)ownDigitX;
            lastDigitLowerLeft->y = (float)yArg + 16.0f;
            lastDigitLowerLeft->z = depth;
            lastDigitLowerLeft->rhw = 0x3f800000;
            lastDigitLowerLeft->colour = -0x7f000001;
            lastDigitLowerLeft->specular = -0x1000000;
            lastDigitLowerLeft->u = *(int *)&textureLeft;
            *(float *)&lastDigitLowerLeft->v = ownTextureTop + textureHeightHere;
            lastDigitUpperRightAt = windowTextureB->currentVertices + 2;
            lastDigitUpperRightAt->x = (float)ownDigitX + 14.0f;
            lastDigitUpperRightAt->y = (float)yArg;
            lastDigitUpperRightAt->z = depth;
            lastDigitUpperRightAt->rhw = 0x3f800000;
            lastDigitUpperRightAt->colour = -0x7f000001;
            lastDigitUpperRightAt->specular = -0x1000000;
            *(float *)&lastDigitUpperRightAt->u = textureLeft + textureWidth;
            lastDigitUpperRightAt->v = *(int *)&ownTextureTop;
            thisLastDigitLowerRight = windowTextureB->currentVertices + 3;
            thisLastDigitLowerRight->x = (float)ownDigitX + 14.0f;
            thisLastDigitLowerRight->y = (float)yArg + 16.0f;
            thisLastDigitLowerRight->z = depth;
            thisLastDigitLowerRight->rhw = 0x3f800000;
            thisLastDigitLowerRight->colour = -0x7f000001;
            thisLastDigitLowerRight->specular = -0x1000000;
            *(float *)&thisLastDigitLowerRight->u = textureLeft + textureWidth;
            *(float *)&thisLastDigitLowerRight->v = ownTextureTop + textureHeightHere;
            *windowTextureB->currentPalette = colourArg;
            windowTextureB->lastPalette = (int)((void *)colourArg);
        }
    }
}

/* WHAT IT DOES: Draws a number with zeros before it on the 640 by 480 screen.
 * HOW: Goes from the highest place down and draws every digit. A digit takes 12 pixels with the
 *      pictures of the menu, else 14.
 * Entry: x, y, the number, how many places, colour, depth.
 * Exit: nothing. */
/* @implements 0x006EFDFF ff7 DrawNumberZeros */
void DrawNumberZeros(int xArg, int yArg, int number, u8 places, u8 colourArg, int depth)
{
    ScreenVertex *thisLastDigitLowerRight;
    ScreenVertex *lastDigitUpperRightAt;
    ScreenVertex *lastDigitLowerLeft;
    ScreenVertex *last_digit_upper_left_local;
    ScreenVertex *digitLowerRight;
    ScreenVertex *myDigitUpperRight;
    ScreenVertex *digitLowerLeft;
    ScreenVertex *digitCornerA;
    float textureHeightHere;
    float textureWidth;
    float ownTextureTop;
    float textureLeft;
    s16 place;
    int ownDigitX;
    u32 rest;
    u32 ownPlaceValue;
    s16 curIsLeading;

    if (!IsMenuDrawing()) {
    } else {
        ownPlaceValue = 1;
        curIsLeading = ownPlaceValue;
        for (place = 1; place < places; place++) {
            ownPlaceValue *= 10;
        }
        rest = number;
        for (place = 1; place < places; place++) {
            if (ReserveSpritePrimitives(1, windowTextureB)) {
                textureLeft = (float)(rest / ownPlaceValue * 16 + 16) * 0.00390625f;
                ownTextureTop = 0.0f;
                textureWidth = 0.0546875f;
                textureHeightHere = 0.0625f;
                if (usesMenuFont) {
                    ownDigitX = xArg + (place - 1) * 12;
                } else {
                    ownDigitX = xArg + (place - 1) * 14;
                }
                digitCornerA = windowTextureB->currentVertices;
                digitCornerA->x = (float)ownDigitX;
                digitCornerA->y = (float)yArg;
                digitCornerA->z = depth;
                digitCornerA->rhw = 0x3f800000;
                digitCornerA->colour = -0x7f000001;
                digitCornerA->specular = -0x1000000;
                digitCornerA->u = *(int *)&textureLeft;
                digitCornerA->v = *(int *)&ownTextureTop;
                digitLowerLeft = windowTextureB->currentVertices + 1;
                digitLowerLeft->x = (float)ownDigitX;
                digitLowerLeft->y = (float)yArg + 16.0f;
                digitLowerLeft->z = depth;
                digitLowerLeft->rhw = 0x3f800000;
                digitLowerLeft->colour = -0x7f000001;
                digitLowerLeft->specular = -0x1000000;
                digitLowerLeft->u = *(int *)&textureLeft;
                *(float *)&digitLowerLeft->v = ownTextureTop + textureHeightHere;
                myDigitUpperRight = windowTextureB->currentVertices + 2;
                myDigitUpperRight->x = (float)ownDigitX + 14.0f;
                myDigitUpperRight->y = (float)yArg;
                myDigitUpperRight->z = depth;
                myDigitUpperRight->rhw = 0x3f800000;
                myDigitUpperRight->colour = -0x7f000001;
                myDigitUpperRight->specular = -0x1000000;
                *(float *)&myDigitUpperRight->u = textureLeft + textureWidth;
                myDigitUpperRight->v = *(int *)&ownTextureTop;
                digitLowerRight = windowTextureB->currentVertices + 3;
                digitLowerRight->x = (float)ownDigitX + 14.0f;
                digitLowerRight->y = (float)yArg + 16.0f;
                digitLowerRight->z = depth;
                digitLowerRight->rhw = 0x3f800000;
                digitLowerRight->colour = -0x7f000001;
                digitLowerRight->specular = -0x1000000;
                *(float *)&digitLowerRight->u = textureLeft + textureWidth;
                *(float *)&digitLowerRight->v = ownTextureTop + textureHeightHere;
                *windowTextureB->currentPalette = colourArg;
                windowTextureB->lastPalette = (int)((void *)colourArg);
            }
            rest %= ownPlaceValue;
            ownPlaceValue /= 10;
        }
        if (ReserveSpritePrimitives(1, windowTextureB)) {
            textureLeft = (float)(rest * 16 + 16) * 0.00390625f;
            ownTextureTop = 0.0f;
            textureWidth = 0.0546875f;
            textureHeightHere = 0.0625f;
            if (usesMenuFont) {
                ownDigitX = xArg + (places - 1) * 12;
            } else {
                ownDigitX = xArg + (places - 1) * 14;
            }
            last_digit_upper_left_local = windowTextureB->currentVertices;
            last_digit_upper_left_local->x = (float)ownDigitX;
            last_digit_upper_left_local->y = (float)yArg;
            last_digit_upper_left_local->z = depth;
            last_digit_upper_left_local->rhw = 0x3f800000;
            last_digit_upper_left_local->colour = -0x7f000001;
            last_digit_upper_left_local->specular = -0x1000000;
            last_digit_upper_left_local->u = *(int *)&textureLeft;
            last_digit_upper_left_local->v = *(int *)&ownTextureTop;
            lastDigitLowerLeft = windowTextureB->currentVertices + 1;
            lastDigitLowerLeft->x = (float)ownDigitX;
            lastDigitLowerLeft->y = (float)yArg + 16.0f;
            lastDigitLowerLeft->z = depth;
            lastDigitLowerLeft->rhw = 0x3f800000;
            lastDigitLowerLeft->colour = -0x7f000001;
            lastDigitLowerLeft->specular = -0x1000000;
            lastDigitLowerLeft->u = *(int *)&textureLeft;
            *(float *)&lastDigitLowerLeft->v = ownTextureTop + textureHeightHere;
            lastDigitUpperRightAt = windowTextureB->currentVertices + 2;
            lastDigitUpperRightAt->x = (float)ownDigitX + 14.0f;
            lastDigitUpperRightAt->y = (float)yArg;
            lastDigitUpperRightAt->z = depth;
            lastDigitUpperRightAt->rhw = 0x3f800000;
            lastDigitUpperRightAt->colour = -0x7f000001;
            lastDigitUpperRightAt->specular = -0x1000000;
            *(float *)&lastDigitUpperRightAt->u = textureLeft + textureWidth;
            lastDigitUpperRightAt->v = *(int *)&ownTextureTop;
            thisLastDigitLowerRight = windowTextureB->currentVertices + 3;
            thisLastDigitLowerRight->x = (float)ownDigitX + 14.0f;
            thisLastDigitLowerRight->y = (float)yArg + 16.0f;
            thisLastDigitLowerRight->z = depth;
            thisLastDigitLowerRight->rhw = 0x3f800000;
            thisLastDigitLowerRight->colour = -0x7f000001;
            thisLastDigitLowerRight->specular = -0x1000000;
            *(float *)&thisLastDigitLowerRight->u = textureLeft + textureWidth;
            *(float *)&thisLastDigitLowerRight->v = ownTextureTop + textureHeightHere;
            *windowTextureB->currentPalette = colourArg;
            windowTextureB->lastPalette = (int)((void *)colourArg);
        }
    }
}

/* WHAT IT DOES: Draws all that was collected and limits what follows to a rectangle, on the 640
 *      by 480 screen.
 * HOW: Draws the lists without transparency and then the others, empties them and sets the
 *      viewport to the rectangle. The half transparent window picture and the plain boxes are
 *      not drawn here.
 * Entry: x, y, width, height.
 * Exit: nothing. */
/* @implements 0x006F02EA ff7 BeginMenuClip */
void BeginMenuClip(int x, int y, int width, int height)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    StartDrawPass(0, graphics);
    SetRenderFeature(2, 0, graphics);
    DrawSpriteBlocks(opaqueShapes, graphics);
    DrawSpriteBlocks((DrawingList *)windowTextureA, graphics);
    DrawSpriteBlocks(windowTextureB, graphics);
    DrawSpriteBlocks((DrawingList *)windowTextureC, graphics);
    DrawSpriteBlocks(windowFrameTexture, graphics);
    DrawSpriteBlocks(windowTextureD, graphics);
    DrawSpriteBlocks((DrawingList *)fontTextureA, graphics);
    DrawSpriteBlocks((DrawingList *)fontTextureB, graphics);
    StartDrawPass(1, graphics);
    SetRenderFeature(2, 0, graphics);
    DrawSpriteBlocks((DrawingList *)windowTextureAGlow, graphics);
    DrawSpriteBlocks((DrawingList *)windowTextureBGlow, graphics);
    DrawSpriteBlocks((DrawingList *)windowTextureCGlow, graphics);
    DrawSpriteBlocks((DrawingList *)windowTextureDGlow, graphics);
    DrawSpriteBlocks(blendedShapes, graphics);
    ForgetSpriteBlocks(blendedShapes);
    ForgetSpriteBlocks((DrawingList *)fontTextureA);
    ForgetSpriteBlocks((DrawingList *)fontTextureB);
    ForgetSpriteBlocks((DrawingList *)windowTextureA);
    ForgetSpriteBlocks(windowTextureB);
    ForgetSpriteBlocks((DrawingList *)windowTextureC);
    ForgetSpriteBlocks(windowFrameTexture);
    ForgetSpriteBlocks(windowTextureD);
    ForgetSpriteBlocks((DrawingList *)windowTextureAGlow);
    ForgetSpriteBlocks((DrawingList *)windowTextureBGlow);
    ForgetSpriteBlocks((DrawingList *)windowTextureCGlow);
    ForgetSpriteBlocks((DrawingList *)windowTextureDGlow);
    ForgetSpriteBlocks(opaqueShapes);
    SetViewport(x, y, width, height, graphics);
}

/* WHAT IT DOES: Draws all that was collected in the rectangle and opens the whole 640 by 480
 *      screen again.
 * HOW: Draws the lists without transparency and then the others, empties them and sets the
 *      viewport back.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006F0502 ff7 EndMenuClip */
void EndMenuClip(void)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    StartDrawPass(0, graphics);
    SetRenderFeature(2, 0, graphics);
    DrawSpriteBlocks(opaqueShapes, graphics);
    DrawSpriteBlocks((DrawingList *)windowTextureA, graphics);
    DrawSpriteBlocks(windowTextureB, graphics);
    DrawSpriteBlocks((DrawingList *)windowTextureC, graphics);
    DrawSpriteBlocks(windowFrameTexture, graphics);
    DrawSpriteBlocks(windowTextureD, graphics);
    DrawSpriteBlocks((DrawingList *)fontTextureA, graphics);
    DrawSpriteBlocks((DrawingList *)fontTextureB, graphics);
    StartDrawPass(1, graphics);
    SetRenderFeature(2, 0, graphics);
    DrawSpriteBlocks(blendedShapes, graphics);
    ForgetSpriteBlocks(blendedShapes);
    DrawSpriteBlocks((DrawingList *)windowTextureAGlow, graphics);
    DrawSpriteBlocks((DrawingList *)windowTextureBGlow, graphics);
    DrawSpriteBlocks((DrawingList *)windowTextureCGlow, graphics);
    DrawSpriteBlocks((DrawingList *)windowTextureDGlow, graphics);
    ForgetSpriteBlocks((DrawingList *)fontTextureA);
    ForgetSpriteBlocks((DrawingList *)fontTextureB);
    ForgetSpriteBlocks(opaqueShapes);
    ForgetSpriteBlocks((DrawingList *)windowTextureA);
    ForgetSpriteBlocks(windowTextureB);
    ForgetSpriteBlocks((DrawingList *)windowTextureC);
    ForgetSpriteBlocks(windowFrameTexture);
    ForgetSpriteBlocks(windowTextureD);
    ForgetSpriteBlocks((DrawingList *)windowTextureAGlow);
    ForgetSpriteBlocks((DrawingList *)windowTextureBGlow);
    ForgetSpriteBlocks((DrawingList *)windowTextureCGlow);
    ForgetSpriteBlocks((DrawingList *)windowTextureDGlow);
    SetViewport(0, 0, 640, 480, graphics);
}

/* WHAT IT DOES: Measures how wide a text is on the 320 by 240 screen.
 * HOW: Adds the two parts of each letter's width: the space before it in the upper three bits,
 *      the letter in the lower five. The codes 250 to 254 take the next letter from another
 *      part of the table. With the letters of the menu the parts are scaled by 5/6.
 * Entry: the text, ended by 255 or by the limit of letters.
 * Exit: the width in pixels. */
/* @implements 0x006F0718 ff7 GetTextWidthLow */
int GetTextWidthLow(char *text)
{
    int width;
    int letter;
    int fontPartNow;

    letter = 0;
    for (width = letter; letter < menuTextLimit; letter++) {
        if (!text) {
            break;
        }
        if (*(u8 *)text == 255) {
            break;
        }
        switch ((u32)*(u8 *)text) {
        case 250:
            (*(int *)&text)++;
            fontPartNow = 231;
            break;
        case 251:
            (*(int *)&text)++;
            fontPartNow = 441;
            break;
        case 252:
            (*(int *)&text)++;
            fontPartNow = 672;
            break;
        case 253:
            (*(int *)&text)++;
            fontPartNow = 882;
            break;
        case 254:
            (*(int *)&text)++;
            fontPartNow = 0x444;
            break;
        default:
            fontPartNow = 0;
        }
        if (usesMenuFont) {
            width += (int)((float)(letterWidths[*(u8 *)text + fontPartNow] >> 5) * 0.8333333f);
            width += (int)((float)(letterWidths[*(u8 *)text + fontPartNow] & 0x1f) * 0.8333333f);
        } else {
            width += letterWidths[*(u8 *)text + fontPartNow] >> 5;
            width += letterWidths[*(u8 *)text + fontPartNow] & 0x1f;
        }
        (*(int *)&text)++;
    }
    return width;
}

/* WHAT IT DOES: Draws one letter on the 320 by 240 screen.
 * HOW: The letter's place in the font is its number divided by 21, 12 pixels to a cell; the
 *      codes 250 to 254 in the lower byte take it from another part of the font. Writes four
 *      vertices, then adds the width of the letter to x. The space before the letter moves only
 *      the x that is given back, not the letter itself. Code 248 draws nothing.
 * Entry: x, y, colour, the letter (with a code, the letter is in the upper byte), depth.
 * Exit: the x for the next letter. */
/* @implements 0x006F08C1 ff7 DrawMenuLetterLow */
int DrawMenuLetterLow(int xArg, int yArg, int colourArg, u16 letter, int depth)
{
    ScreenVertex *letterLowerRightAt;
    ScreenVertex *curLetterCornerC;
    ScreenVertex *letterLowerLeft;
    ScreenVertex *letterUpperLeft;
    s16 alsoUnused;
    float theTextureWidth;
    float textureHeightNow;
    float textureTop;
    s16 notUsed;
    float textureLeft;
    int drawnX;
    s16 tablePartWord;
    s16 cellY;
    s16 cellX;
    u8 *letterByte;

    drawnX = xArg + menuOriginX;
    yArg += menuOriginY;
    alsoUnused = 0;
    notUsed = alsoUnused;
    letterByte = (u8 *)&letter;
    switch ((u32)*letterByte) {
    case 248:
        return xArg;
    case 250:
        letterByte++;
        cellY = 132;
        tablePartWord = 231;
        break;
    case 251:
        letterByte++;
        cellY = 0;
        alsoUnused = 16;
        tablePartWord = 441;
        break;
    case 252:
        letterByte++;
        cellY = 132;
        alsoUnused = 16;
        tablePartWord = 672;
        break;
    case 253:
        letterByte++;
        cellY = 132;
        tablePartWord = 882;
        notUsed = 0xffc0;
        break;
    case 254:
        letterByte++;
        cellY = 132;
        alsoUnused = 16;
        tablePartWord = 0x444;
        notUsed = 0xffc0;
        break;
    default:
        tablePartWord = 0;
        cellY = 0;
    }
    letter = *letterByte;
    cellX = letter % 21 * 12;
    cellY += letter / 21 * 12;
    if (usesMenuFont) {
        xArg += (int)((float)(letterWidths[letter + tablePartWord] >> 5) * 0.8333333f);
    } else {
        xArg += letterWidths[letter + tablePartWord] >> 5;
    }
    if (IsMenuDrawing() && ReserveSpritePrimitives(1, fontTextureLow)) {
        textureLeft = (float)cellX * 0.00390625f;
        textureTop = (float)cellY * 0.00390625f;
        theTextureWidth = 0.046875f;
        textureHeightNow = theTextureWidth;
        letterUpperLeft = fontTextureLow->currentVertices;
        letterUpperLeft->x = (float)drawnX;
        letterUpperLeft->y = (float)yArg;
        letterUpperLeft->z = depth;
        letterUpperLeft->rhw = 0x3f800000;
        letterUpperLeft->colour = -0x7f000001;
        letterUpperLeft->specular = -0x1000000;
        letterUpperLeft->u = *(int *)&textureLeft;
        letterUpperLeft->v = *(int *)&textureTop;
        letterLowerLeft = fontTextureLow->currentVertices + 1;
        letterLowerLeft->x = (float)drawnX;
        letterLowerLeft->y = (float)yArg + 12.0f;
        letterLowerLeft->z = depth;
        letterLowerLeft->rhw = 0x3f800000;
        letterLowerLeft->colour = -0x7f000001;
        letterLowerLeft->specular = -0x1000000;
        letterLowerLeft->u = *(int *)&textureLeft;
        *(float *)&letterLowerLeft->v = textureTop + theTextureWidth;
        curLetterCornerC = fontTextureLow->currentVertices + 2;
        curLetterCornerC->x = (float)drawnX + 12.0f;
        curLetterCornerC->y = (float)yArg;
        curLetterCornerC->z = depth;
        curLetterCornerC->rhw = 0x3f800000;
        curLetterCornerC->colour = -0x7f000001;
        curLetterCornerC->specular = -0x1000000;
        *(float *)&curLetterCornerC->u = textureLeft + textureHeightNow;
        curLetterCornerC->v = *(int *)&textureTop;
        letterLowerRightAt = fontTextureLow->currentVertices + 3;
        letterLowerRightAt->x = (float)drawnX + 12.0f;
        letterLowerRightAt->y = (float)yArg + 12.0f;
        letterLowerRightAt->z = depth;
        letterLowerRightAt->rhw = 0x3f800000;
        letterLowerRightAt->colour = -0x7f000001;
        letterLowerRightAt->specular = -0x1000000;
        *(float *)&letterLowerRightAt->u = textureLeft + textureHeightNow;
        *(float *)&letterLowerRightAt->v = textureTop + theTextureWidth;
        *fontTextureLow->currentPalette = (colourArg & 0xff) * 2;
        fontTextureLow->lastPalette = colourArg * 2;
    }
    if (usesMenuFont) {
        xArg += (int)((float)(letterWidths[letter + tablePartWord] & 0x1f) * 0.8333333f);
    } else {
        xArg += letterWidths[letter + tablePartWord] & 0x1f;
    }
    return xArg;
}

/* WHAT IT DOES: Draws a text in one colour on the 320 by 240 screen.
 * HOW: Draws letter by letter up to 255 or the limit of letters. The codes 250 to 254 and 248
 *      take the next byte with them.
 * Entry: x, y, the text, colour, depth.
 * Exit: nothing. */
/* @implements 0x006F0CEA ff7 DrawMenuTextLow */
void DrawMenuTextLow(int x, int y, char *text, u8 colour, int depth)
{
    s16 letter;

    if (!IsMenuDrawing()) {
    } else if (!text) {
    } else {
        for (letter = 0; letter < menuTextLimit; letter++) {
            if (*(u8 *)text == 255) {
                break;
            }
            if ((*(u8 *)text >= 250 && *(u8 *)text <= 254) || *(u8 *)text == 248) {
                x = DrawMenuLetterLow(x, y, colour, *(u8 *)text | *(u8 *)(text + 1) * 256, depth);
                *(int *)&text += 2;
            } else {
                x = DrawMenuLetterLow(x, y, colour, *(u8 *)(*(&text))++, depth);
            }
        }
    }
}

/* WHAT IT DOES: Draws one sign of the small letters on the 320 by 240 screen.
 * HOW: Signs 0 to 40 are signs 64 to 104 with a small mark above them, and 41 to 50 are signs
 *      64 to 73 with another mark, as Japanese syllables need. All other signs lie in the
 *      picture by their number, 16 to a row.
 * Entry: x, y, the sign, colour, depth.
 * Exit: nothing. */
/* @implements 0x006F0DF3 ff7 DrawMenuSignLow */
void DrawMenuSignLow(int xArg, int yArg, u8 sign, u8 colourArg, int depth)
{
    ScreenVertex *signCornerD;
    ScreenVertex *signUpperRight;
    ScreenVertex *thisSignLowerLeft;
    ScreenVertex *thisSignUpperLeft;
    ScreenVertex *secondMarkLowerRight;
    ScreenVertex *theSecondMarkUpperRight;
    ScreenVertex *secondMarkLowerLeft;
    ScreenVertex *curSecondMarkUpperLeft;
    ScreenVertex *firstMarkCornerD;
    ScreenVertex *firstMarkCornerC;
    ScreenVertex *firstMarkLowerLeftAt;
    ScreenVertex *firstMarkUpperLeft;
    float heightV;
    float width_u;
    float topV;
    float leftUCur;
    s16 sheetYCur;
    s16 sheetXWord;

    if (!IsMenuDrawing()) {
    } else {
        xArg += menuOriginX;
        yArg += menuOriginY;
        if (sign <= 40) {
            if (ReserveSpritePrimitives(1, windowTextureLow)) {
                leftUCur = 0.53125f;
                topV = 0.59375f;
                width_u = 0.03125f;
                heightV = 0.03125f;
                firstMarkUpperLeft = windowTextureLow->currentVertices;
                firstMarkUpperLeft->x = (float)xArg;
                firstMarkUpperLeft->y = (float)yArg - 8.0f;
                firstMarkUpperLeft->z = depth;
                firstMarkUpperLeft->rhw = 0x3f800000;
                firstMarkUpperLeft->colour = -0x7f000001;
                firstMarkUpperLeft->specular = -0x1000000;
                firstMarkUpperLeft->u = *(int *)&leftUCur;
                firstMarkUpperLeft->v = *(int *)&topV;
                firstMarkLowerLeftAt = windowTextureLow->currentVertices + 1;
                firstMarkLowerLeftAt->x = (float)xArg;
                firstMarkLowerLeftAt->y = (float)yArg - 8.0f + 8.0f;
                firstMarkLowerLeftAt->z = depth;
                firstMarkLowerLeftAt->rhw = 0x3f800000;
                firstMarkLowerLeftAt->colour = -0x7f000001;
                firstMarkLowerLeftAt->specular = -0x1000000;
                firstMarkLowerLeftAt->u = *(int *)&leftUCur;
                *(float *)&firstMarkLowerLeftAt->v = topV + heightV;
                firstMarkCornerC = windowTextureLow->currentVertices + 2;
                firstMarkCornerC->x = (float)xArg + 8.0f;
                firstMarkCornerC->y = (float)yArg - 8.0f;
                firstMarkCornerC->z = depth;
                firstMarkCornerC->rhw = 0x3f800000;
                firstMarkCornerC->colour = -0x7f000001;
                firstMarkCornerC->specular = -0x1000000;
                *(float *)&firstMarkCornerC->u = leftUCur + width_u;
                firstMarkCornerC->v = *(int *)&topV;
                firstMarkCornerD = windowTextureLow->currentVertices + 3;
                firstMarkCornerD->x = (float)xArg + 8.0f;
                firstMarkCornerD->y = (float)yArg - 8.0f + 8.0f;
                firstMarkCornerD->z = depth;
                firstMarkCornerD->rhw = 0x3f800000;
                firstMarkCornerD->colour = -0x7f000001;
                firstMarkCornerD->specular = -0x1000000;
                *(float *)&firstMarkCornerD->u = leftUCur + width_u;
                *(float *)&firstMarkCornerD->v = topV + heightV;
                *windowTextureLow->currentPalette = colourArg;
                windowTextureLow->lastPalette = (int)((void *)colourArg);
            }
            sheetXWord = (sign + 64 & 0xf) * 8 + 128;
            sheetYCur = (sign + 64 >> 4) * 8 + 128;
        } else if (sign >= 180 && sign <= 205) {
            sheetXWord = (sign & 0xf) * 8 + 128;
            sheetYCur = (sign >> 4) * 8 + 128;
        } else if (sign >= 41 && sign <= 50) {
            if (ReserveSpritePrimitives(1, windowTextureLow)) {
                leftUCur = 0.5625f;
                topV = 0.59375f;
                width_u = 0.03125f;
                heightV = 0.03125f;
                curSecondMarkUpperLeft = windowTextureLow->currentVertices;
                curSecondMarkUpperLeft->x = (float)xArg;
                curSecondMarkUpperLeft->y = (float)yArg - 8.0f;
                curSecondMarkUpperLeft->z = depth;
                curSecondMarkUpperLeft->rhw = 0x3f800000;
                curSecondMarkUpperLeft->colour = -0x7f000001;
                curSecondMarkUpperLeft->specular = -0x1000000;
                curSecondMarkUpperLeft->u = *(int *)&leftUCur;
                curSecondMarkUpperLeft->v = *(int *)&topV;
                secondMarkLowerLeft = windowTextureLow->currentVertices + 1;
                secondMarkLowerLeft->x = (float)xArg;
                secondMarkLowerLeft->y = (float)yArg - 8.0f + 8.0f;
                secondMarkLowerLeft->z = depth;
                secondMarkLowerLeft->rhw = 0x3f800000;
                secondMarkLowerLeft->colour = -0x7f000001;
                secondMarkLowerLeft->specular = -0x1000000;
                secondMarkLowerLeft->u = *(int *)&leftUCur;
                *(float *)&secondMarkLowerLeft->v = topV + heightV;
                theSecondMarkUpperRight = windowTextureLow->currentVertices + 2;
                theSecondMarkUpperRight->x = (float)xArg + 8.0f;
                theSecondMarkUpperRight->y = (float)yArg - 8.0f;
                theSecondMarkUpperRight->z = depth;
                theSecondMarkUpperRight->rhw = 0x3f800000;
                theSecondMarkUpperRight->colour = -0x7f000001;
                theSecondMarkUpperRight->specular = -0x1000000;
                *(float *)&theSecondMarkUpperRight->u = leftUCur + width_u;
                theSecondMarkUpperRight->v = *(int *)&topV;
                secondMarkLowerRight = windowTextureLow->currentVertices + 3;
                secondMarkLowerRight->x = (float)xArg + 8.0f;
                secondMarkLowerRight->y = (float)yArg - 8.0f + 8.0f;
                secondMarkLowerRight->z = depth;
                secondMarkLowerRight->rhw = 0x3f800000;
                secondMarkLowerRight->colour = -0x7f000001;
                secondMarkLowerRight->specular = -0x1000000;
                *(float *)&secondMarkLowerRight->u = leftUCur + width_u;
                *(float *)&secondMarkLowerRight->v = topV + heightV;
                *windowTextureLow->currentPalette = colourArg;
                windowTextureLow->lastPalette = (int)((void *)colourArg);
            }
            sheetXWord = (sign + 23 & 0xf) * 8 + 128;
            sheetYCur = (sign + 23 >> 4) * 8 + 128;
        } else {
            sheetXWord = (sign & 0xf) * 8 + 128;
            sheetYCur = (sign >> 4) * 8 + 128;
        }
        if (ReserveSpritePrimitives(1, windowTextureLow)) {
            leftUCur = (float)sheetXWord * 0.00390625f;
            topV = (float)sheetYCur * 0.00390625f;
            width_u = 0.03125f;
            heightV = 0.03125f;
            thisSignUpperLeft = windowTextureLow->currentVertices;
            thisSignUpperLeft->x = (float)xArg;
            thisSignUpperLeft->y = (float)yArg;
            thisSignUpperLeft->z = depth;
            thisSignUpperLeft->rhw = 0x3f800000;
            thisSignUpperLeft->colour = -0x7f000001;
            thisSignUpperLeft->specular = -0x1000000;
            thisSignUpperLeft->u = *(int *)&leftUCur;
            thisSignUpperLeft->v = *(int *)&topV;
            thisSignLowerLeft = windowTextureLow->currentVertices + 1;
            thisSignLowerLeft->x = (float)xArg;
            thisSignLowerLeft->y = (float)yArg + 8.0f;
            thisSignLowerLeft->z = depth;
            thisSignLowerLeft->rhw = 0x3f800000;
            thisSignLowerLeft->colour = -0x7f000001;
            thisSignLowerLeft->specular = -0x1000000;
            thisSignLowerLeft->u = *(int *)&leftUCur;
            *(float *)&thisSignLowerLeft->v = topV + heightV;
            signUpperRight = windowTextureLow->currentVertices + 2;
            signUpperRight->x = (float)xArg + 8.0f;
            signUpperRight->y = (float)yArg;
            signUpperRight->z = depth;
            signUpperRight->rhw = 0x3f800000;
            signUpperRight->colour = -0x7f000001;
            signUpperRight->specular = -0x1000000;
            *(float *)&signUpperRight->u = leftUCur + width_u;
            signUpperRight->v = *(int *)&topV;
            signCornerD = windowTextureLow->currentVertices + 3;
            signCornerD->x = (float)xArg + 8.0f;
            signCornerD->y = (float)yArg + 8.0f;
            signCornerD->z = depth;
            signCornerD->rhw = 0x3f800000;
            signCornerD->colour = -0x7f000001;
            signCornerD->specular = -0x1000000;
            *(float *)&signCornerD->u = leftUCur + width_u;
            *(float *)&signCornerD->v = topV + heightV;
            *windowTextureLow->currentPalette = colourArg;
            windowTextureLow->lastPalette = (int)((void *)colourArg);
        }
    }
}

/* WHAT IT DOES: Draws a row of small letters on the 320 by 240 screen.
 * HOW: Each sign takes 7 pixels with the pictures of the menu, else 8. Ends at 255.
 * Entry: x, y, the signs, colour, depth.
 * Exit: nothing. */
/* @implements 0x006F1517 ff7 DrawMenuSignsLow */
void DrawMenuSignsLow(int x, int y, u8 *signs, u8 colour, int depth)
{
    s16 sign;

    if (!IsMenuDrawing()) {
    } else if (!signs) {
    } else {
        for (sign = 0; sign < menuTextLimit; sign++) {
            if (*signs == 255) {
                break;
            }
            DrawMenuSignLow(x, y, *signs++, colour, depth);
            if (usesMenuFont) {
                x += 7;
            } else {
                x += 8;
            }
        }
    }
}

/* WHAT IT DOES: Draws a thin gauge of a value against its maximum on the 320 by 240 screen.
 * HOW: Up to three rectangles: a dark red ground two pixels higher than the gauge, the second
 *      value in green or red when there is one, and the value in the colour of the gauge, which
 *      runs to light grey.
 * Entry: the gauge, depth.
 * Exit: nothing. */
/* @implements 0x006F15BA ff7 DrawGaugeLow */
void DrawGaugeLow(GaugeLow *gauge, int depth)
{
    int barHeightCopy;
    int barTopCopy;
    int filledWidthCopy;
    int barLeftAgainHeld;
    int barTopWholeKept;
    int filledWidthAgain;
    int barLeftCopy;
    int bar_height_copy_local;
    int thisBarTopCopyNow;
    int myBarLeftCopyCur;
    int theBarTopCopyHere;
    int curBarLeftCopyHeld;
    int bar_height_copy_kept;
    int bar_top_again_held;
    int theSecondWidthWhole;
    int thisBarLeftCopyHere;
    int bar_top_copy_value;
    int secondWidthCopyUsed;
    int theBarLeftCopyValue;
    int bar_height_again;
    int barTopWholeVal;
    int theBarLeftCopyHere;
    int barTopCopyCur;
    int bar_left_int_kept;
    int thisBarHeightAgain;
    int ownBarTopInt;
    int myFullWidthWhole;
    int bar_left_again_now;
    int barTopAgainValue;
    int fullWidthCopyHeld;
    int bar_left_copy_here;
    int barHeightInt;
    int thisBarTopCopy;
    int barLeftWholeHere;
    int barTopAgain;
    int barLeftCopyHeld;
    ScreenVertex *filledCornerDUsed;
    ScreenVertex *filledUpperRightNow;
    ScreenVertex *filledCornerBUsed;
    ScreenVertex *filledCornerAAt;
    ScreenVertex *second_lower_right_local;
    ScreenVertex *thisSecondUpperRight;
    ScreenVertex *secondLowerLeft;
    ScreenVertex *secondUpperLeftKept;
    ScreenVertex *curGroundLowerRight;
    ScreenVertex *groundUpperRightRef;
    ScreenVertex *groundCornerB;
    ScreenVertex *myGroundCornerA;
    int barColourHeld;
    s16 barTopUsed;
    s16 barLeftWord;
    s16 oneGaugeHeight;
    s16 secondWidth;
    s16 fullWidth;
    s16 thisFilledWidth;

    if (!IsMenuDrawing()) {
    } else if (!gauge->maximum) {
    } else {
        barLeftWord = gauge->x + menuOriginX;
        barTopUsed = gauge->y + menuOriginY;
        fullWidth = gauge->width;
        oneGaugeHeight = gauge->height;
        thisFilledWidth = gauge->width * gauge->value / gauge->maximum;
        secondWidth = gauge->width * gauge->secondValue / gauge->maximum;
        if (ReserveSpritePrimitives(gauge->secondKind ? 3 : 2, opaqueShapes)) {
            myGroundCornerA = opaqueShapes->currentVertices;
            barLeftCopyHeld = barLeftWord;
            myGroundCornerA->x = (float)barLeftCopyHeld;
            barTopAgain = barTopUsed;
            myGroundCornerA->y = (float)barTopAgain;
            myGroundCornerA->z = depth;
            myGroundCornerA->rhw = 0x3f800000;
            myGroundCornerA->colour = -0x7fb00000;
            myGroundCornerA->specular = -0x1000000;
            groundCornerB = opaqueShapes->currentVertices + 1;
            barLeftWholeHere = barLeftWord;
            groundCornerB->x = (float)barLeftWholeHere;
            thisBarTopCopy = barTopUsed;
            groundCornerB->y = (float)thisBarTopCopy + (float)(barHeightInt = oneGaugeHeight) + 1.0f;
            groundCornerB->z = depth;
            groundCornerB->rhw = 0x3f800000;
            groundCornerB->colour = -0x80000000;
            groundCornerB->specular = -0x1000000;
            groundUpperRightRef = opaqueShapes->currentVertices + 2;
            bar_left_copy_here = barLeftWord;
            groundUpperRightRef->x = (float)bar_left_copy_here + (float)(fullWidthCopyHeld = fullWidth);
            barTopAgainValue = barTopUsed;
            groundUpperRightRef->y = (float)barTopAgainValue;
            groundUpperRightRef->z = depth;
            groundUpperRightRef->rhw = 0x3f800000;
            groundUpperRightRef->colour = -0x7fb00000;
            groundUpperRightRef->specular = -0x1000000;
            curGroundLowerRight = opaqueShapes->currentVertices + 3;
            bar_left_again_now = barLeftWord;
            curGroundLowerRight->x = (float)bar_left_again_now + (float)(myFullWidthWhole = fullWidth);
            ownBarTopInt = barTopUsed;
            curGroundLowerRight->y = (float)ownBarTopInt + (float)(thisBarHeightAgain = oneGaugeHeight) + 1.0f;
            curGroundLowerRight->z = depth;
            curGroundLowerRight->rhw = 0x3f800000;
            curGroundLowerRight->colour = -0x80000000;
            curGroundLowerRight->specular = -0x1000000;
            *(int *)((char *)opaqueShapes + 112) += opaqueShapes->vertexBytes;
            if (gauge->secondKind) {
                if (gauge->secondKind == 1) {
                    barColourHeld = -0x7fff37b0;
                } else {
                    barColourHeld = -0x7f380000;
                }
                secondUpperLeftKept = opaqueShapes->currentVertices;
                bar_left_int_kept = barLeftWord;
                secondUpperLeftKept->x = (float)bar_left_int_kept;
                barTopCopyCur = barTopUsed;
                secondUpperLeftKept->y = (float)barTopCopyCur;
                secondUpperLeftKept->z = depth;
                secondUpperLeftKept->rhw = 0x3f800000;
                secondUpperLeftKept->colour = barColourHeld;
                secondUpperLeftKept->specular = -0x1000000;
                secondLowerLeft = opaqueShapes->currentVertices + 1;
                theBarLeftCopyHere = barLeftWord;
                secondLowerLeft->x = (float)theBarLeftCopyHere;
                barTopWholeVal = barTopUsed;
                secondLowerLeft->y = (float)barTopWholeVal + (float)(bar_height_again = oneGaugeHeight);
                secondLowerLeft->z = depth;
                secondLowerLeft->rhw = 0x3f800000;
                secondLowerLeft->colour = barColourHeld;
                secondLowerLeft->specular = -0x1000000;
                thisSecondUpperRight = opaqueShapes->currentVertices + 2;
                theBarLeftCopyValue = barLeftWord;
                thisSecondUpperRight->x = (float)theBarLeftCopyValue + (float)(secondWidthCopyUsed = secondWidth);
                bar_top_copy_value = barTopUsed;
                thisSecondUpperRight->y = (float)bar_top_copy_value;
                thisSecondUpperRight->z = depth;
                thisSecondUpperRight->rhw = 0x3f800000;
                thisSecondUpperRight->colour = barColourHeld;
                thisSecondUpperRight->specular = -0x1000000;
                second_lower_right_local = opaqueShapes->currentVertices + 3;
                thisBarLeftCopyHere = barLeftWord;
                second_lower_right_local->x = (float)thisBarLeftCopyHere + (float)(theSecondWidthWhole = secondWidth);
                bar_top_again_held = barTopUsed;
                second_lower_right_local->y = (float)bar_top_again_held + (float)(bar_height_copy_kept = oneGaugeHeight);
                second_lower_right_local->z = depth;
                second_lower_right_local->rhw = 0x3f800000;
                second_lower_right_local->colour = barColourHeld;
                second_lower_right_local->specular = -0x1000000;
                *(int *)((char *)opaqueShapes + 112) += opaqueShapes->vertexBytes;
            }
            barColourHeld = gauge->colour;
            filledCornerAAt = opaqueShapes->currentVertices;
            curBarLeftCopyHeld = barLeftWord;
            filledCornerAAt->x = (float)curBarLeftCopyHeld;
            theBarTopCopyHere = barTopUsed;
            filledCornerAAt->y = (float)theBarTopCopyHere;
            filledCornerAAt->z = depth;
            filledCornerAAt->rhw = 0x3f800000;
            filledCornerAAt->colour = barColourHeld;
            filledCornerAAt->specular = -0x1000000;
            filledCornerBUsed = opaqueShapes->currentVertices + 1;
            myBarLeftCopyCur = barLeftWord;
            filledCornerBUsed->x = (float)myBarLeftCopyCur;
            thisBarTopCopyNow = barTopUsed;
            filledCornerBUsed->y = (float)thisBarTopCopyNow + (float)(bar_height_copy_local = oneGaugeHeight);
            filledCornerBUsed->z = depth;
            filledCornerBUsed->rhw = 0x3f800000;
            filledCornerBUsed->colour = barColourHeld;
            filledCornerBUsed->specular = -0x1000000;
            filledUpperRightNow = opaqueShapes->currentVertices + 2;
            barLeftCopy = barLeftWord;
            filledUpperRightNow->x = (float)barLeftCopy + (float)(filledWidthAgain = thisFilledWidth);
            barTopWholeKept = barTopUsed;
            filledUpperRightNow->y = (float)barTopWholeKept;
            filledUpperRightNow->z = depth;
            filledUpperRightNow->rhw = 0x3f800000;
            filledUpperRightNow->colour = -0x7f373738;
            filledUpperRightNow->specular = -0x1000000;
            filledCornerDUsed = opaqueShapes->currentVertices + 3;
            barLeftAgainHeld = barLeftWord;
            filledCornerDUsed->x = (float)barLeftAgainHeld + (float)(filledWidthCopy = thisFilledWidth);
            barTopCopy = barTopUsed;
            filledCornerDUsed->y = (float)barTopCopy + (float)(barHeightCopy = oneGaugeHeight);
            filledCornerDUsed->z = depth;
            filledCornerDUsed->rhw = 0x3f800000;
            filledCornerDUsed->colour = -0x7f373738;
            filledCornerDUsed->specular = -0x1000000;
        }
    }
}

/* WHAT IT DOES: Draws a light box in a given grey around a place on the 320 by 240 screen.
 * HOW: One pixel larger on each side. The colour has the strength 0xA0.
 * Entry: x, y, width, height, how bright, 0 to 255.
 * Exit: nothing. */
/* @implements 0x006F1BE4 ff7 DrawGreyBoxLow */
void DrawGreyBoxLow(int x, int y, int width, int height, int brightness)
{
    int boxColour;

    if (!IsMenuDrawing()) {
    } else {
        x += menuOriginX;
        y += menuOriginY;
        boxColour = brightness << 16 | ~0x5fffffff | brightness * 256 | brightness;
        AddPlainRect(x - 1, y - 1, width + 2, height + 2, boxColour, 0, 0x3e4ccccd, (DrawingList *)plainBoxes);
    }
}

/* WHAT IT DOES: Draws the dark frame and ground of a scroll bar on the 320 by 240 screen.
 * HOW: Five half transparent rectangles: four lines of one pixel, dark above and at the left,
 *      light below and at the right, and the ground. The width of the rectangle is in the third
 *      number of its record.
 * Entry: the rectangle, depth.
 * Exit: nothing. */
/* @implements 0x006F1C5F ff7 DrawRectFrameLow */
void DrawRectFrameLow(PsxShortVector *rect, float depth)
{
    ScreenVertex *theGroundLowerRight;
    ScreenVertex *groundUpperRight;
    ScreenVertex *groundLowerLeft;
    ScreenVertex *theGroundUpperLeft;
    ScreenVertex *rightLineCornerD;
    ScreenVertex *curRightLineUpperRight;
    ScreenVertex *rightLineLowerLeft;
    ScreenVertex *rightLineUpperLeft;
    ScreenVertex *leftLineLowerRightUsed;
    ScreenVertex *leftLineUpperRight;
    ScreenVertex *theLeftLineLowerLeft;
    ScreenVertex *leftLineUpperLeftPtr;
    ScreenVertex *oneBottomLineLowerRight;
    ScreenVertex *myBottomLineUpperRight;
    ScreenVertex *bottomLineLowerLeft;
    ScreenVertex *bottomLineUpperLeft;
    ScreenVertex *topLineLowerRight;
    ScreenVertex *thisTopLineCornerC;
    ScreenVertex *topLineLowerLeft;
    ScreenVertex *theTopLineUpperLeft;
    int myPartTop;
    int curPartLeft;
    int high;
    int wide;

    if (!IsMenuDrawing()) {
        return;
    }
    depth += 0.001f;
    if (ReserveSpritePrimitives(5, blendedBoxes)) {
        curPartLeft = rect->x + menuOriginX;
        myPartTop = rect->y + menuOriginY;
        wide = rect->z - 1;
        high = 1;
        theTopLineUpperLeft = blendedBoxes->currentVertices;
        theTopLineUpperLeft->x = (float)curPartLeft;
        theTopLineUpperLeft->y = (float)myPartTop;
        theTopLineUpperLeft->z = *(int *)&depth;
        theTopLineUpperLeft->rhw = 0x3f800000;
        theTopLineUpperLeft->colour = 0x10101010;
        theTopLineUpperLeft->specular = -0x1000000;
        topLineLowerLeft = blendedBoxes->currentVertices + 1;
        topLineLowerLeft->x = (float)curPartLeft;
        topLineLowerLeft->y = (float)myPartTop + (float)high;
        topLineLowerLeft->z = *(int *)&depth;
        topLineLowerLeft->rhw = 0x3f800000;
        topLineLowerLeft->colour = 0x10101010;
        topLineLowerLeft->specular = -0x1000000;
        thisTopLineCornerC = blendedBoxes->currentVertices + 2;
        thisTopLineCornerC->x = (float)curPartLeft + (float)wide;
        thisTopLineCornerC->y = (float)myPartTop;
        thisTopLineCornerC->z = *(int *)&depth;
        thisTopLineCornerC->rhw = 0x3f800000;
        thisTopLineCornerC->colour = 0x10101010;
        thisTopLineCornerC->specular = -0x1000000;
        topLineLowerRight = blendedBoxes->currentVertices + 3;
        topLineLowerRight->x = (float)curPartLeft + (float)wide;
        topLineLowerRight->y = (float)myPartTop + (float)high;
        topLineLowerRight->z = *(int *)&depth;
        topLineLowerRight->rhw = 0x3f800000;
        topLineLowerRight->colour = 0x10101010;
        topLineLowerRight->specular = -0x1000000;
        *(int *)((char *)blendedBoxes + 112) += blendedBoxes->vertexBytes;
        curPartLeft = rect->x + menuOriginX;
        myPartTop = rect->y + rect->height + menuOriginY + (-1);
        wide = rect->z - 1;
        high = 1;
        bottomLineUpperLeft = blendedBoxes->currentVertices;
        bottomLineUpperLeft->x = (float)curPartLeft;
        bottomLineUpperLeft->y = (float)myPartTop;
        bottomLineUpperLeft->z = *(int *)&depth;
        bottomLineUpperLeft->rhw = 0x3f800000;
        bottomLineUpperLeft->colour = 0x70707070;
        bottomLineUpperLeft->specular = -0x1000000;
        bottomLineLowerLeft = blendedBoxes->currentVertices + 1;
        bottomLineLowerLeft->x = (float)curPartLeft;
        bottomLineLowerLeft->y = (float)myPartTop + (float)high;
        bottomLineLowerLeft->z = *(int *)&depth;
        bottomLineLowerLeft->rhw = 0x3f800000;
        bottomLineLowerLeft->colour = 0x70707070;
        bottomLineLowerLeft->specular = -0x1000000;
        myBottomLineUpperRight = blendedBoxes->currentVertices + 2;
        myBottomLineUpperRight->x = (float)curPartLeft + (float)wide;
        myBottomLineUpperRight->y = (float)myPartTop;
        myBottomLineUpperRight->z = *(int *)&depth;
        myBottomLineUpperRight->rhw = 0x3f800000;
        myBottomLineUpperRight->colour = 0x70707070;
        myBottomLineUpperRight->specular = -0x1000000;
        oneBottomLineLowerRight = blendedBoxes->currentVertices + 3;
        oneBottomLineLowerRight->x = (float)curPartLeft + (float)wide;
        oneBottomLineLowerRight->y = (float)myPartTop + (float)high;
        oneBottomLineLowerRight->z = *(int *)&depth;
        oneBottomLineLowerRight->rhw = 0x3f800000;
        oneBottomLineLowerRight->colour = 0x70707070;
        oneBottomLineLowerRight->specular = -0x1000000;
        *(int *)((char *)blendedBoxes + 112) += blendedBoxes->vertexBytes;
        curPartLeft = rect->x + menuOriginX;
        myPartTop = rect->y + menuOriginY;
        wide = 1;
        high = rect->height - 1;
        leftLineUpperLeftPtr = blendedBoxes->currentVertices;
        leftLineUpperLeftPtr->x = (float)curPartLeft;
        leftLineUpperLeftPtr->y = (float)myPartTop;
        leftLineUpperLeftPtr->z = *(int *)&depth;
        leftLineUpperLeftPtr->rhw = 0x3f800000;
        leftLineUpperLeftPtr->colour = 0x20202020;
        leftLineUpperLeftPtr->specular = -0x1000000;
        theLeftLineLowerLeft = blendedBoxes->currentVertices + 1;
        theLeftLineLowerLeft->x = (float)curPartLeft;
        theLeftLineLowerLeft->y = (float)myPartTop + (float)high;
        theLeftLineLowerLeft->z = *(int *)&depth;
        theLeftLineLowerLeft->rhw = 0x3f800000;
        theLeftLineLowerLeft->colour = 0x20202020;
        theLeftLineLowerLeft->specular = -0x1000000;
        leftLineUpperRight = blendedBoxes->currentVertices + 2;
        leftLineUpperRight->x = (float)curPartLeft + (float)wide;
        leftLineUpperRight->y = (float)myPartTop;
        leftLineUpperRight->z = *(int *)&depth;
        leftLineUpperRight->rhw = 0x3f800000;
        leftLineUpperRight->colour = 0x20202020;
        leftLineUpperRight->specular = -0x1000000;
        leftLineLowerRightUsed = blendedBoxes->currentVertices + 3;
        leftLineLowerRightUsed->x = (float)curPartLeft + (float)wide;
        leftLineLowerRightUsed->y = (float)myPartTop + (float)high;
        leftLineLowerRightUsed->z = *(int *)&depth;
        leftLineLowerRightUsed->rhw = 0x3f800000;
        leftLineLowerRightUsed->colour = 0x20202020;
        leftLineLowerRightUsed->specular = -0x1000000;
        *(int *)((char *)blendedBoxes + 112) += blendedBoxes->vertexBytes;
        curPartLeft = rect->x + rect->z + menuOriginX + (-1);
        myPartTop = rect->y + menuOriginY;
        wide = 1;
        high = rect->height;
        rightLineUpperLeft = blendedBoxes->currentVertices;
        rightLineUpperLeft->x = (float)curPartLeft;
        rightLineUpperLeft->y = (float)myPartTop;
        rightLineUpperLeft->z = *(int *)&depth;
        rightLineUpperLeft->rhw = 0x3f800000;
        rightLineUpperLeft->colour = 0x70707070;
        rightLineUpperLeft->specular = -0x1000000;
        rightLineLowerLeft = blendedBoxes->currentVertices + 1;
        rightLineLowerLeft->x = (float)curPartLeft;
        rightLineLowerLeft->y = (float)myPartTop + (float)high;
        rightLineLowerLeft->z = *(int *)&depth;
        rightLineLowerLeft->rhw = 0x3f800000;
        rightLineLowerLeft->colour = 0x70707070;
        rightLineLowerLeft->specular = -0x1000000;
        curRightLineUpperRight = blendedBoxes->currentVertices + 2;
        curRightLineUpperRight->x = (float)curPartLeft + (float)wide;
        curRightLineUpperRight->y = (float)myPartTop;
        curRightLineUpperRight->z = *(int *)&depth;
        curRightLineUpperRight->rhw = 0x3f800000;
        curRightLineUpperRight->colour = 0x70707070;
        curRightLineUpperRight->specular = -0x1000000;
        rightLineCornerD = blendedBoxes->currentVertices + 3;
        rightLineCornerD->x = (float)curPartLeft + (float)wide;
        rightLineCornerD->y = (float)myPartTop + (float)high;
        rightLineCornerD->z = *(int *)&depth;
        rightLineCornerD->rhw = 0x3f800000;
        rightLineCornerD->colour = 0x70707070;
        rightLineCornerD->specular = -0x1000000;
        *(int *)((char *)blendedBoxes + 112) += blendedBoxes->vertexBytes;
        curPartLeft = rect->x + menuOriginX;
        myPartTop = rect->y + menuOriginY;
        wide = rect->z;
        high = rect->height;
        theGroundUpperLeft = blendedBoxes->currentVertices;
        theGroundUpperLeft->x = (float)curPartLeft;
        theGroundUpperLeft->y = (float)myPartTop;
        theGroundUpperLeft->z = *(int *)&depth;
        theGroundUpperLeft->rhw = 0x3f800000;
        theGroundUpperLeft->colour = 0x50505050;
        theGroundUpperLeft->specular = -0x1000000;
        groundLowerLeft = blendedBoxes->currentVertices + 1;
        groundLowerLeft->x = (float)curPartLeft;
        groundLowerLeft->y = (float)myPartTop + (float)high;
        groundLowerLeft->z = *(int *)&depth;
        groundLowerLeft->rhw = 0x3f800000;
        groundLowerLeft->colour = 0x50505050;
        groundLowerLeft->specular = -0x1000000;
        groundUpperRight = blendedBoxes->currentVertices + 2;
        groundUpperRight->x = (float)curPartLeft + (float)wide;
        groundUpperRight->y = (float)myPartTop;
        groundUpperRight->z = *(int *)&depth;
        groundUpperRight->rhw = 0x3f800000;
        groundUpperRight->colour = 0x50505050;
        groundUpperRight->specular = -0x1000000;
        theGroundLowerRight = blendedBoxes->currentVertices + 3;
        theGroundLowerRight->x = (float)curPartLeft + (float)wide;
        theGroundLowerRight->y = (float)myPartTop + (float)high;
        theGroundLowerRight->z = *(int *)&depth;
        theGroundLowerRight->rhw = 0x3f800000;
        theGroundLowerRight->colour = 0x50505050;
        theGroundLowerRight->specular = -0x1000000;
    }
}

/* WHAT IT DOES: Draws a grey box with light and dark edges on the 320 by 240 screen.
 * HOW: Four lines of one pixel, light above and at the left, dark below and at the right, and
 *      the box. The width of the rectangle is in the third number of its record.
 * Entry: the rectangle, depth.
 * Exit: nothing. */
/* @implements 0x006F23D3 ff7 DrawRaisedBoxLow */
void DrawRaisedBoxLow(PsxShortVector *rect, int depth)
{
    if (!IsMenuDrawing()) {
        return;
    }
    AddPlainRect(rect->x + menuOriginX, rect->y + menuOriginY, rect->z - 1, 1, -0x5f0f0f10, 0, depth, (DrawingList *)plainBoxes);
    AddPlainRect(rect->x + menuOriginX, rect->y + rect->height + menuOriginY + (-1), rect->z - 1, 1, -0x5fbfbfc0, 0, depth, (DrawingList *)plainBoxes);
    AddPlainRect(rect->x + menuOriginX, rect->y + menuOriginY, 1, rect->height - 1, -0x5f373738, 0, depth, (DrawingList *)plainBoxes);
    AddPlainRect(rect->x + rect->z + menuOriginX + (-1), rect->y + menuOriginY, 1, rect->height, -0x5f8f8f90, 0, depth, (DrawingList *)plainBoxes);
    AddPlainRect(rect->x + menuOriginX, rect->y + menuOriginY, rect->z, rect->height, -0x5f5f5f60, 0, depth, (DrawingList *)plainBoxes);
}

/* WHAT IT DOES: Draws a scroll bar with its slider on the 320 by 240 screen.
 * HOW: The slider takes the same part of the height as the visible rows of all rows. Draws the
 *      slider as a raised box and the frame around the whole bar.
 * Entry: the bar, depth.
 * Exit: nothing. */
/* @implements 0x006F2547 ff7 DrawScrollBarLow */
void DrawScrollBarLow(ScrollBar *bar, int depth)
{
    s16 sliderOffset;
    s16 sliderHeight;
    s16 place[2];
    s16 size[2];

    if (!IsMenuDrawing()) {
    } else {
        sliderHeight = bar->height * bar->visibleRows / bar->totalRows;
        sliderOffset = bar->height * bar->firstRow / bar->totalRows;
        place[0] = bar->x;
        place[1] = bar->y + sliderOffset;
        size[0] = bar->width - 1;
        size[1] = sliderHeight + 1;
        DrawRaisedBoxLow((PsxShortVector *)place, depth);
        place[0] = bar->x;
        place[1] = bar->y;
        size[0] = bar->width;
        size[1] = bar->height;
        ((int (*)(int, int))DrawRectFrameLow)((int)place, depth);
    }
}

/* WHAT IT DOES: Draws a bar that is brightest in the middle, as gauges are filled, on the 320
 *      by 240 screen.
 * HOW: Two rectangles, one for each half: black to the colour above, grey to the colour below.
 *      They are added to what is behind.
 * Entry: x, y, width, height, colour, depth.
 * Exit: nothing. */
/* @implements 0x006F261D ff7 DrawShadedBarLow */
void DrawShadedBarLow(int xArg, int yArg, int width, int height, int colourArg, int depth)
{
    int half_height_held;
    int half_height;
    int halfHere;
    int halfHeight;
    ScreenVertex *upperHalfCornerD;
    ScreenVertex *myUpperHalfUpperRight;
    ScreenVertex *upperHalfLowerLeft;
    ScreenVertex *upperHalfCornerA;
    ScreenVertex *lowerHalfLowerRight;
    ScreenVertex *thisLowerHalfUpperRight;
    ScreenVertex *lowerHalfLowerLeft;
    ScreenVertex *ownLowerHalfUpperLeft;

    if (!IsMenuDrawing()) {
    } else {
        xArg += menuOriginX;
        yArg += menuOriginY;
        if (ReserveSpritePrimitives(2, glowShapes)) {
            ownLowerHalfUpperLeft = glowShapes->currentVertices;
            ownLowerHalfUpperLeft->x = (float)xArg;
            ownLowerHalfUpperLeft->y = (float)yArg + (float)(halfHeight = height / 2);
            ownLowerHalfUpperLeft->z = depth;
            ownLowerHalfUpperLeft->rhw = 0x3f800000;
            ownLowerHalfUpperLeft->colour = -0x6f7f7f80;
            ownLowerHalfUpperLeft->specular = -0x1000000;
            lowerHalfLowerLeft = glowShapes->currentVertices + 1;
            lowerHalfLowerLeft->x = (float)xArg;
            lowerHalfLowerLeft->y = (float)yArg + (float)height;
            lowerHalfLowerLeft->z = depth;
            lowerHalfLowerLeft->rhw = 0x3f800000;
            lowerHalfLowerLeft->colour = colourArg;
            lowerHalfLowerLeft->specular = -0x1000000;
            thisLowerHalfUpperRight = glowShapes->currentVertices + 2;
            thisLowerHalfUpperRight->x = (float)xArg + (float)width;
            thisLowerHalfUpperRight->y = (float)yArg + (float)(halfHere = height / 2);
            thisLowerHalfUpperRight->z = depth;
            thisLowerHalfUpperRight->rhw = 0x3f800000;
            thisLowerHalfUpperRight->colour = -0x6f7f7f80;
            thisLowerHalfUpperRight->specular = -0x1000000;
            lowerHalfLowerRight = glowShapes->currentVertices + 3;
            lowerHalfLowerRight->x = (float)xArg + (float)width;
            lowerHalfLowerRight->y = (float)yArg + (float)height;
            lowerHalfLowerRight->z = depth;
            lowerHalfLowerRight->rhw = 0x3f800000;
            lowerHalfLowerRight->colour = colourArg;
            lowerHalfLowerRight->specular = -0x1000000;
            *(int *)((char *)glowShapes + 112) += glowShapes->vertexBytes;
            upperHalfCornerA = glowShapes->currentVertices;
            upperHalfCornerA->x = (float)xArg;
            upperHalfCornerA->y = (float)yArg;
            upperHalfCornerA->z = depth;
            upperHalfCornerA->rhw = 0x3f800000;
            upperHalfCornerA->colour = -0x70000000;
            upperHalfCornerA->specular = -0x1000000;
            upperHalfLowerLeft = glowShapes->currentVertices + 1;
            upperHalfLowerLeft->x = (float)xArg;
            upperHalfLowerLeft->y = (float)yArg + (float)(half_height = height / 2);
            upperHalfLowerLeft->z = depth;
            upperHalfLowerLeft->rhw = 0x3f800000;
            upperHalfLowerLeft->colour = colourArg;
            upperHalfLowerLeft->specular = -0x1000000;
            myUpperHalfUpperRight = glowShapes->currentVertices + 2;
            myUpperHalfUpperRight->x = (float)xArg + (float)width;
            myUpperHalfUpperRight->y = (float)yArg;
            myUpperHalfUpperRight->z = depth;
            myUpperHalfUpperRight->rhw = 0x3f800000;
            myUpperHalfUpperRight->colour = -0x70000000;
            myUpperHalfUpperRight->specular = -0x1000000;
            upperHalfCornerD = glowShapes->currentVertices + 3;
            upperHalfCornerD->x = (float)xArg + (float)width;
            upperHalfCornerD->y = (float)yArg + (float)(half_height_held = height / 2);
            upperHalfCornerD->z = depth;
            upperHalfCornerD->rhw = 0x3f800000;
            upperHalfCornerD->colour = colourArg;
            upperHalfCornerD->specular = -0x1000000;
        }
    }
}

/* WHAT IT DOES: Darkens the upper and lower third of the slot reels on the 320 by 240 screen.
 * HOW: Two rectangles that run from black to clear. When the graphics card cannot change
 *      transparency within a shape, sixteen steps of two lines each do the same.
 * Entry: x, y, width, height.
 * Exit: nothing. */
/* @implements 0x006F28F5 ff7 DrawReelShadingLow */
void DrawReelShadingLow(int xArg, int yArg, int width, int height)
{
    int myThirdNow;
    int theThirdKept;
    int third_height_cur;
    int third;
    ScreenVertex *curLowerStripeLowerRight;
    ScreenVertex *lowerStripeCornerCHere;
    ScreenVertex *ownLowerStripeLowerLeft;
    ScreenVertex *lowerStripeUpperLeftHeld;
    ScreenVertex *upperStripeLowerRight;
    ScreenVertex *upperStripeUpperRightUsed;
    ScreenVertex *upperStripeCornerB;
    ScreenVertex *upperStripeUpperLeftPointer;
    int stepStart;
    int stepEndWord;
    int clearColourUsed[1];
    int step;
    int oneStripeColour[1];
    ScreenVertex *lowerCornerD;
    ScreenVertex *lowerUpperRight;
    ScreenVertex *lowerLowerLeft;
    ScreenVertex *lowerUpperLeft;
    ScreenVertex *upperLowerRight;
    ScreenVertex *upperUpperRight;
    ScreenVertex *upperCornerB;
    ScreenVertex *upperCornerA;
    int depth;

    if (!IsMenuDrawing()) {
    } else {
        xArg += menuOriginX;
        yArg += menuOriginY;
        depth = 0x3e99999a;
        if (canShadeTransparency) {
            if (ReserveSpritePrimitives(2, blendedShapes)) {
                upperCornerA = blendedShapes->currentVertices;
                upperCornerA->x = (float)xArg;
                upperCornerA->y = (float)yArg;
                upperCornerA->z = depth;
                upperCornerA->rhw = 0x3f800000;
                upperCornerA->colour = -0x1000000;
                upperCornerA->specular = -0x1000000;
                upperCornerB = blendedShapes->currentVertices + 1;
                upperCornerB->x = (float)xArg;
                upperCornerB->y = (float)yArg + (float)(third = height / 3);
                upperCornerB->z = depth;
                upperCornerB->rhw = 0x3f800000;
                upperCornerB->colour = 0;
                upperCornerB->specular = -0x1000000;
                upperUpperRight = blendedShapes->currentVertices + 2;
                upperUpperRight->x = (float)xArg + (float)width;
                upperUpperRight->y = (float)yArg;
                upperUpperRight->z = depth;
                upperUpperRight->rhw = 0x3f800000;
                upperUpperRight->colour = -0x1000000;
                upperUpperRight->specular = -0x1000000;
                upperLowerRight = blendedShapes->currentVertices + 3;
                upperLowerRight->x = (float)xArg + (float)width;
                upperLowerRight->y = (float)yArg + (float)(third_height_cur = height / 3);
                upperLowerRight->z = depth;
                upperLowerRight->rhw = 0x3f800000;
                upperLowerRight->colour = 0;
                upperLowerRight->specular = -0x1000000;
                *(int *)((char *)blendedShapes + 112) += blendedShapes->vertexBytes;
                lowerUpperLeft = blendedShapes->currentVertices;
                lowerUpperLeft->x = (float)xArg;
                lowerUpperLeft->y = (float)yArg + (float)height - (float)(theThirdKept = height / 3);
                lowerUpperLeft->z = depth;
                lowerUpperLeft->rhw = 0x3f800000;
                lowerUpperLeft->colour = 0;
                lowerUpperLeft->specular = -0x1000000;
                lowerLowerLeft = blendedShapes->currentVertices + 1;
                lowerLowerLeft->x = (float)xArg;
                lowerLowerLeft->y = (float)yArg + (float)height;
                lowerLowerLeft->z = depth;
                lowerLowerLeft->rhw = 0x3f800000;
                lowerLowerLeft->colour = -0x1000000;
                lowerLowerLeft->specular = -0x1000000;
                lowerUpperRight = blendedShapes->currentVertices + 2;
                lowerUpperRight->x = (float)xArg + (float)width;
                lowerUpperRight->y = (float)yArg + (float)height - (float)(myThirdNow = height / 3);
                lowerUpperRight->z = depth;
                lowerUpperRight->rhw = 0x3f800000;
                lowerUpperRight->colour = 0;
                lowerUpperRight->specular = -0x1000000;
                lowerCornerD = blendedShapes->currentVertices + 3;
                lowerCornerD->x = (float)xArg + (float)width;
                lowerCornerD->y = (float)yArg + (float)height;
                lowerCornerD->z = depth;
                lowerCornerD->rhw = 0x3f800000;
                lowerCornerD->colour = -0x1000000;
                lowerCornerD->specular = -0x1000000;
            }
        } else {
            if (ReserveSpritePrimitives(16, blendedBoxes)) {
                clearColourUsed[0] = 0;
                oneStripeColour[0] = clearColourUsed[0];
                for (step = 0; step < 8; step++) {
                    stepStart = step * 2;
                    stepEndWord = stepStart + 2;
                    *(u8 *)((char *)oneStripeColour + 3) = 224 - step * 28;
                    *(u8 *)((char *)clearColourUsed + 3) = step * 28;
                    upperStripeUpperLeftPointer = blendedBoxes->currentVertices;
                    upperStripeUpperLeftPointer->x = (float)xArg;
                    upperStripeUpperLeftPointer->y = (float)yArg + (float)stepStart;
                    upperStripeUpperLeftPointer->z = depth;
                    upperStripeUpperLeftPointer->rhw = 0x3f800000;
                    upperStripeUpperLeftPointer->colour = oneStripeColour[0];
                    upperStripeUpperLeftPointer->specular = -0x1000000;
                    upperStripeCornerB = blendedBoxes->currentVertices + 1;
                    upperStripeCornerB->x = (float)xArg;
                    upperStripeCornerB->y = (float)yArg + (float)stepEndWord;
                    upperStripeCornerB->z = depth;
                    upperStripeCornerB->rhw = 0x3f800000;
                    upperStripeCornerB->colour = oneStripeColour[0];
                    upperStripeCornerB->specular = -0x1000000;
                    upperStripeUpperRightUsed = blendedBoxes->currentVertices + 2;
                    upperStripeUpperRightUsed->x = (float)xArg + (float)width;
                    upperStripeUpperRightUsed->y = (float)yArg + (float)stepStart;
                    upperStripeUpperRightUsed->z = depth;
                    upperStripeUpperRightUsed->rhw = 0x3f800000;
                    upperStripeUpperRightUsed->colour = oneStripeColour[0];
                    upperStripeUpperRightUsed->specular = -0x1000000;
                    upperStripeLowerRight = blendedBoxes->currentVertices + 3;
                    upperStripeLowerRight->x = (float)xArg + (float)width;
                    upperStripeLowerRight->y = (float)yArg + (float)stepEndWord;
                    upperStripeLowerRight->z = depth;
                    upperStripeLowerRight->rhw = 0x3f800000;
                    upperStripeLowerRight->colour = oneStripeColour[0];
                    upperStripeLowerRight->specular = -0x1000000;
                    *(int *)((char *)blendedBoxes + 112) += blendedBoxes->vertexBytes;
                    lowerStripeUpperLeftHeld = blendedBoxes->currentVertices;
                    lowerStripeUpperLeftHeld->x = (float)xArg;
                    lowerStripeUpperLeftHeld->y = (float)yArg + (float)height - (float)stepEndWord;
                    lowerStripeUpperLeftHeld->z = depth;
                    lowerStripeUpperLeftHeld->rhw = 0x3f800000;
                    lowerStripeUpperLeftHeld->colour = oneStripeColour[0];
                    lowerStripeUpperLeftHeld->specular = -0x1000000;
                    ownLowerStripeLowerLeft = blendedBoxes->currentVertices + 1;
                    ownLowerStripeLowerLeft->x = (float)xArg;
                    ownLowerStripeLowerLeft->y = (float)yArg + (float)height - (float)stepStart;
                    ownLowerStripeLowerLeft->z = depth;
                    ownLowerStripeLowerLeft->rhw = 0x3f800000;
                    ownLowerStripeLowerLeft->colour = oneStripeColour[0];
                    ownLowerStripeLowerLeft->specular = -0x1000000;
                    lowerStripeCornerCHere = blendedBoxes->currentVertices + 2;
                    lowerStripeCornerCHere->x = (float)xArg + (float)width;
                    lowerStripeCornerCHere->y = (float)yArg + (float)height - (float)stepEndWord;
                    lowerStripeCornerCHere->z = depth;
                    lowerStripeCornerCHere->rhw = 0x3f800000;
                    lowerStripeCornerCHere->colour = oneStripeColour[0];
                    lowerStripeCornerCHere->specular = -0x1000000;
                    curLowerStripeLowerRight = blendedBoxes->currentVertices + 3;
                    curLowerStripeLowerRight->x = (float)xArg + (float)width;
                    curLowerStripeLowerRight->y = (float)yArg + (float)height - (float)stepStart;
                    curLowerStripeLowerRight->z = depth;
                    curLowerStripeLowerRight->rhw = 0x3f800000;
                    curLowerStripeLowerRight->colour = oneStripeColour[0];
                    curLowerStripeLowerRight->specular = -0x1000000;
                    if (step != 8) {
                        *(int *)((char *)blendedBoxes + 112) += blendedBoxes->vertexBytes;
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Draws a part of the window picture on the 320 by 240 screen.
 * HOW: One rectangle, as the small picture is not cut.
 * Entry: x, y, place and size in the picture, colour, not 0 to add it to what is behind, a
 *        value that is not used, depth.
 * Exit: nothing. */
/* @implements 0x006F2F00 ff7 DrawMenuSpriteLow */
void DrawMenuSpriteLow(int xArg, int yArg, int pictureX, int pictureY, int width, int height, int colourArg, int glows, int unusedValue, int depth)
{
    ScreenVertex *spriteCornerD;
    ScreenVertex *spriteCornerC;
    ScreenVertex *spriteCornerB;
    ScreenVertex *ownSpriteUpperLeft;
    float textureHeightHere;
    float textureWidth;
    float ownTextureTop;
    float textureLeft;
    DrawingList *list;

    if (!IsMenuDrawing()) {
    } else {
        list = glows ? (DrawingList *)windowTextureLowGlow : windowTextureLow;
        xArg += menuOriginX;
        yArg += menuOriginY;
        if (ReserveSpritePrimitives(1, list)) {
            textureLeft = (float)pictureX * 0.00390625f;
            ownTextureTop = (float)pictureY * 0.00390625f;
            textureWidth = (float)width * 0.00390625f;
            textureHeightHere = (float)height * 0.00390625f;
            ownSpriteUpperLeft = list->currentVertices;
            ownSpriteUpperLeft->x = (float)xArg;
            ownSpriteUpperLeft->y = (float)yArg;
            ownSpriteUpperLeft->z = depth;
            ownSpriteUpperLeft->rhw = 0x3f800000;
            ownSpriteUpperLeft->colour = -0x7f000001;
            ownSpriteUpperLeft->specular = -0x1000000;
            ownSpriteUpperLeft->u = *(int *)&textureLeft;
            ownSpriteUpperLeft->v = *(int *)&ownTextureTop;
            spriteCornerB = list->currentVertices + 1;
            spriteCornerB->x = (float)xArg;
            spriteCornerB->y = (float)yArg + (float)height;
            spriteCornerB->z = depth;
            spriteCornerB->rhw = 0x3f800000;
            spriteCornerB->colour = -0x7f000001;
            spriteCornerB->specular = -0x1000000;
            spriteCornerB->u = *(int *)&textureLeft;
            *(float *)&spriteCornerB->v = ownTextureTop + textureHeightHere;
            spriteCornerC = list->currentVertices + 2;
            spriteCornerC->x = (float)xArg + (float)width;
            spriteCornerC->y = (float)yArg;
            spriteCornerC->z = depth;
            spriteCornerC->rhw = 0x3f800000;
            spriteCornerC->colour = -0x7f000001;
            spriteCornerC->specular = -0x1000000;
            *(float *)&spriteCornerC->u = textureLeft + textureWidth;
            spriteCornerC->v = *(int *)&ownTextureTop;
            spriteCornerD = list->currentVertices + 3;
            spriteCornerD->x = (float)xArg + (float)width;
            spriteCornerD->y = (float)yArg + (float)height;
            spriteCornerD->z = depth;
            spriteCornerD->rhw = 0x3f800000;
            spriteCornerD->colour = -0x7f000001;
            spriteCornerD->specular = -0x1000000;
            *(float *)&spriteCornerD->u = textureLeft + textureWidth;
            *(float *)&spriteCornerD->v = ownTextureTop + textureHeightHere;
            *list->currentPalette = colourArg;
            list->lastPalette = colourArg;
        }
    }
}

/* WHAT IT DOES: Draws a number with blanks before it on the 320 by 240 screen.
 * HOW: Goes from the highest place down and leaves out zeros before the first other digit; the
 *      last digit is always drawn. With three places the number is held at 999. A digit takes 6
 *      pixels with the pictures of the menu, else 7.
 * Entry: x, y, the number, how many places, colour, depth.
 * Exit: nothing. */
/* @implements 0x006F3116 ff7 DrawNumberLow */
void DrawNumberLow(int xArg, int yArg, int number, s8 places, s8 colourArg, int depth)
{
    ScreenVertex *thisLastDigitLowerRight;
    ScreenVertex *lastDigitUpperRightAt;
    ScreenVertex *lastDigitLowerLeft;
    ScreenVertex *last_digit_upper_left_local;
    ScreenVertex *digitLowerRight;
    ScreenVertex *myDigitUpperRight;
    ScreenVertex *digitLowerLeft;
    ScreenVertex *digitCornerA;
    float textureHeightHere;
    float textureWidth;
    float ownTextureTop;
    float textureLeft;
    s16 place;
    int ownDigitX;
    u32 rest;
    u32 ownPlaceValue;
    s16 curIsLeading;

    if (!IsMenuDrawing()) {
    } else {
        yArg += menuOriginY;
        ownPlaceValue = 1;
        curIsLeading = ownPlaceValue;
        for (place = 1; place < places; place++) {
            ownPlaceValue *= 10;
        }
        rest = number;
        if (places == 3 && rest > 999) {
            rest = 999;
        }
        for (place = 1; place < places; place++) {
            if (!curIsLeading || rest / ownPlaceValue) {
                curIsLeading = 0;
                if (ReserveSpritePrimitives(1, windowTextureLow)) {
                    textureLeft = (float)(rest / ownPlaceValue * 8 + 136) * 0.00390625f;
                    ownTextureTop = 0.0f;
                    textureWidth = 0.02734375f;
                    textureHeightHere = 0.03125f;
                    if (usesMenuFont) {
                        ownDigitX = xArg + (place - 1) * 6 + menuOriginX;
                    } else {
                        ownDigitX = xArg + (place - 1) * 7 + menuOriginX;
                    }
                    digitCornerA = windowTextureLow->currentVertices;
                    digitCornerA->x = (float)ownDigitX;
                    digitCornerA->y = (float)yArg;
                    digitCornerA->z = depth;
                    digitCornerA->rhw = 0x3f800000;
                    digitCornerA->colour = -0x7f000001;
                    digitCornerA->specular = -0x1000000;
                    digitCornerA->u = *(int *)&textureLeft;
                    digitCornerA->v = *(int *)&ownTextureTop;
                    digitLowerLeft = windowTextureLow->currentVertices + 1;
                    digitLowerLeft->x = (float)ownDigitX;
                    digitLowerLeft->y = (float)yArg + 8.0f;
                    digitLowerLeft->z = depth;
                    digitLowerLeft->rhw = 0x3f800000;
                    digitLowerLeft->colour = -0x7f000001;
                    digitLowerLeft->specular = -0x1000000;
                    digitLowerLeft->u = *(int *)&textureLeft;
                    *(float *)&digitLowerLeft->v = ownTextureTop + textureHeightHere;
                    myDigitUpperRight = windowTextureLow->currentVertices + 2;
                    myDigitUpperRight->x = (float)ownDigitX + 7.0f;
                    myDigitUpperRight->y = (float)yArg;
                    myDigitUpperRight->z = depth;
                    myDigitUpperRight->rhw = 0x3f800000;
                    myDigitUpperRight->colour = -0x7f000001;
                    myDigitUpperRight->specular = -0x1000000;
                    *(float *)&myDigitUpperRight->u = textureLeft + textureWidth;
                    myDigitUpperRight->v = *(int *)&ownTextureTop;
                    digitLowerRight = windowTextureLow->currentVertices + 3;
                    digitLowerRight->x = (float)ownDigitX + 7.0f;
                    digitLowerRight->y = (float)yArg + 8.0f;
                    digitLowerRight->z = depth;
                    digitLowerRight->rhw = 0x3f800000;
                    digitLowerRight->colour = -0x7f000001;
                    digitLowerRight->specular = -0x1000000;
                    *(float *)&digitLowerRight->u = textureLeft + textureWidth;
                    *(float *)&digitLowerRight->v = ownTextureTop + textureHeightHere;
                    *windowTextureLow->currentPalette = colourArg;
                    windowTextureLow->lastPalette = (int)((void *)colourArg);
                }
            }
            rest %= ownPlaceValue;
            ownPlaceValue /= 10;
        }
        if (ReserveSpritePrimitives(1, windowTextureLow)) {
            textureLeft = (float)(rest * 8 + 136) * 0.00390625f;
            ownTextureTop = 0.0f;
            textureWidth = 0.02734375f;
            textureHeightHere = 0.03125f;
            if (usesMenuFont) {
                ownDigitX = xArg + (places - 1) * 6 + menuOriginX;
            } else {
                ownDigitX = xArg + (places - 1) * 7 + menuOriginX;
            }
            last_digit_upper_left_local = windowTextureLow->currentVertices;
            last_digit_upper_left_local->x = (float)ownDigitX;
            last_digit_upper_left_local->y = (float)yArg;
            last_digit_upper_left_local->z = depth;
            last_digit_upper_left_local->rhw = 0x3f800000;
            last_digit_upper_left_local->colour = -0x7f000001;
            last_digit_upper_left_local->specular = -0x1000000;
            last_digit_upper_left_local->u = *(int *)&textureLeft;
            last_digit_upper_left_local->v = *(int *)&ownTextureTop;
            lastDigitLowerLeft = windowTextureLow->currentVertices + 1;
            lastDigitLowerLeft->x = (float)ownDigitX;
            lastDigitLowerLeft->y = (float)yArg + 8.0f;
            lastDigitLowerLeft->z = depth;
            lastDigitLowerLeft->rhw = 0x3f800000;
            lastDigitLowerLeft->colour = -0x7f000001;
            lastDigitLowerLeft->specular = -0x1000000;
            lastDigitLowerLeft->u = *(int *)&textureLeft;
            *(float *)&lastDigitLowerLeft->v = ownTextureTop + textureHeightHere;
            lastDigitUpperRightAt = windowTextureLow->currentVertices + 2;
            lastDigitUpperRightAt->x = (float)ownDigitX + 7.0f;
            lastDigitUpperRightAt->y = (float)yArg;
            lastDigitUpperRightAt->z = depth;
            lastDigitUpperRightAt->rhw = 0x3f800000;
            lastDigitUpperRightAt->colour = -0x7f000001;
            lastDigitUpperRightAt->specular = -0x1000000;
            *(float *)&lastDigitUpperRightAt->u = textureLeft + textureWidth;
            lastDigitUpperRightAt->v = *(int *)&ownTextureTop;
            thisLastDigitLowerRight = windowTextureLow->currentVertices + 3;
            thisLastDigitLowerRight->x = (float)ownDigitX + 7.0f;
            thisLastDigitLowerRight->y = (float)yArg + 8.0f;
            thisLastDigitLowerRight->z = depth;
            thisLastDigitLowerRight->rhw = 0x3f800000;
            thisLastDigitLowerRight->colour = -0x7f000001;
            thisLastDigitLowerRight->specular = -0x1000000;
            *(float *)&thisLastDigitLowerRight->u = textureLeft + textureWidth;
            *(float *)&thisLastDigitLowerRight->v = ownTextureTop + textureHeightHere;
            *windowTextureLow->currentPalette = colourArg;
            windowTextureLow->lastPalette = (int)((void *)colourArg);
        }
    }
}

/* WHAT IT DOES: Draws a number with zeros before it on the 320 by 240 screen.
 * HOW: Goes from the highest place down and draws every digit. A digit takes 6 pixels with the
 *      pictures of the menu, else 7.
 * Entry: x, y, the number, how many places, colour, depth.
 * Exit: nothing. */
/* @implements 0x006F3646 ff7 DrawNumberZerosLow */
void DrawNumberZerosLow(int xArg, int yArg, int number, u8 places, u8 colourArg, int depth)
{
    ScreenVertex *thisLastDigitLowerRight;
    ScreenVertex *lastDigitUpperRightAt;
    ScreenVertex *lastDigitLowerLeft;
    ScreenVertex *last_digit_upper_left_local;
    ScreenVertex *digitLowerRight;
    ScreenVertex *myDigitUpperRight;
    ScreenVertex *digitLowerLeft;
    ScreenVertex *digitCornerA;
    float textureHeightHere;
    float textureWidth;
    float ownTextureTop;
    float textureLeft;
    s16 place;
    int ownDigitX;
    u32 rest;
    u32 ownPlaceValue;
    s16 curIsLeading;

    if (!IsMenuDrawing()) {
    } else {
        yArg += menuOriginY;
        ownPlaceValue = 1;
        curIsLeading = ownPlaceValue;
        for (place = 1; place < places; place++) {
            ownPlaceValue *= 10;
        }
        rest = number;
        for (place = 1; place < places; place++) {
            if (ReserveSpritePrimitives(1, windowTextureLow)) {
                textureLeft = (float)(rest / ownPlaceValue * 8 + 136) * 0.00390625f;
                ownTextureTop = 0.0f;
                textureWidth = 0.02734375f;
                textureHeightHere = 0.03125f;
                if (usesMenuFont) {
                    ownDigitX = xArg + (place - 1) * 6 + menuOriginX;
                } else {
                    ownDigitX = xArg + (place - 1) * 7 + menuOriginX;
                }
                digitCornerA = windowTextureLow->currentVertices;
                digitCornerA->x = (float)ownDigitX;
                digitCornerA->y = (float)yArg;
                digitCornerA->z = depth;
                digitCornerA->rhw = 0x3f800000;
                digitCornerA->colour = -0x7f000001;
                digitCornerA->specular = -0x1000000;
                digitCornerA->u = *(int *)&textureLeft;
                digitCornerA->v = *(int *)&ownTextureTop;
                digitLowerLeft = windowTextureLow->currentVertices + 1;
                digitLowerLeft->x = (float)ownDigitX;
                digitLowerLeft->y = (float)yArg + 8.0f;
                digitLowerLeft->z = depth;
                digitLowerLeft->rhw = 0x3f800000;
                digitLowerLeft->colour = -0x7f000001;
                digitLowerLeft->specular = -0x1000000;
                digitLowerLeft->u = *(int *)&textureLeft;
                *(float *)&digitLowerLeft->v = ownTextureTop + textureHeightHere;
                myDigitUpperRight = windowTextureLow->currentVertices + 2;
                myDigitUpperRight->x = (float)ownDigitX + 7.0f;
                myDigitUpperRight->y = (float)yArg;
                myDigitUpperRight->z = depth;
                myDigitUpperRight->rhw = 0x3f800000;
                myDigitUpperRight->colour = -0x7f000001;
                myDigitUpperRight->specular = -0x1000000;
                *(float *)&myDigitUpperRight->u = textureLeft + textureWidth;
                myDigitUpperRight->v = *(int *)&ownTextureTop;
                digitLowerRight = windowTextureLow->currentVertices + 3;
                digitLowerRight->x = (float)ownDigitX + 7.0f;
                digitLowerRight->y = (float)yArg + 8.0f;
                digitLowerRight->z = depth;
                digitLowerRight->rhw = 0x3f800000;
                digitLowerRight->colour = -0x7f000001;
                digitLowerRight->specular = -0x1000000;
                *(float *)&digitLowerRight->u = textureLeft + textureWidth;
                *(float *)&digitLowerRight->v = ownTextureTop + textureHeightHere;
                *windowTextureLow->currentPalette = colourArg;
                windowTextureLow->lastPalette = (int)((void *)colourArg);
            }
            rest %= ownPlaceValue;
            ownPlaceValue /= 10;
        }
        if (ReserveSpritePrimitives(1, windowTextureLow)) {
            textureLeft = (float)(rest * 8 + 136) * 0.00390625f;
            ownTextureTop = 0.0f;
            textureWidth = 0.02734375f;
            textureHeightHere = 0.03125f;
            if (usesMenuFont) {
                ownDigitX = xArg + (places - 1) * 6 + menuOriginX;
            } else {
                ownDigitX = xArg + (places - 1) * 7 + menuOriginX;
            }
            last_digit_upper_left_local = windowTextureLow->currentVertices;
            last_digit_upper_left_local->x = (float)ownDigitX;
            last_digit_upper_left_local->y = (float)yArg;
            last_digit_upper_left_local->z = depth;
            last_digit_upper_left_local->rhw = 0x3f800000;
            last_digit_upper_left_local->colour = -0x7f000001;
            last_digit_upper_left_local->specular = -0x1000000;
            last_digit_upper_left_local->u = *(int *)&textureLeft;
            last_digit_upper_left_local->v = *(int *)&ownTextureTop;
            lastDigitLowerLeft = windowTextureLow->currentVertices + 1;
            lastDigitLowerLeft->x = (float)ownDigitX;
            lastDigitLowerLeft->y = (float)yArg + 8.0f;
            lastDigitLowerLeft->z = depth;
            lastDigitLowerLeft->rhw = 0x3f800000;
            lastDigitLowerLeft->colour = -0x7f000001;
            lastDigitLowerLeft->specular = -0x1000000;
            lastDigitLowerLeft->u = *(int *)&textureLeft;
            *(float *)&lastDigitLowerLeft->v = ownTextureTop + textureHeightHere;
            lastDigitUpperRightAt = windowTextureLow->currentVertices + 2;
            lastDigitUpperRightAt->x = (float)ownDigitX + 7.0f;
            lastDigitUpperRightAt->y = (float)yArg;
            lastDigitUpperRightAt->z = depth;
            lastDigitUpperRightAt->rhw = 0x3f800000;
            lastDigitUpperRightAt->colour = -0x7f000001;
            lastDigitUpperRightAt->specular = -0x1000000;
            *(float *)&lastDigitUpperRightAt->u = textureLeft + textureWidth;
            lastDigitUpperRightAt->v = *(int *)&ownTextureTop;
            thisLastDigitLowerRight = windowTextureLow->currentVertices + 3;
            thisLastDigitLowerRight->x = (float)ownDigitX + 7.0f;
            thisLastDigitLowerRight->y = (float)yArg + 8.0f;
            thisLastDigitLowerRight->z = depth;
            thisLastDigitLowerRight->rhw = 0x3f800000;
            thisLastDigitLowerRight->colour = -0x7f000001;
            thisLastDigitLowerRight->specular = -0x1000000;
            *(float *)&thisLastDigitLowerRight->u = textureLeft + textureWidth;
            *(float *)&thisLastDigitLowerRight->v = ownTextureTop + textureHeightHere;
            *windowTextureLow->currentPalette = colourArg;
            windowTextureLow->lastPalette = (int)((void *)colourArg);
        }
    }
}

/* WHAT IT DOES: Draws all that was collected and limits what follows to a rectangle, on the 320
 *      by 240 screen.
 * HOW: Draws the lists without transparency and then the others, empties them and sets the
 *      viewport to the rectangle. The half transparent window picture and the plain boxes are
 *      not drawn here.
 * Entry: x, y, width, height.
 * Exit: nothing. */
/* @implements 0x006F3B5E ff7 BeginMenuClipLow */
void BeginMenuClipLow(int x, int y, int width, int height)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    x += menuOriginX;
    y += menuOriginY;
    StartDrawPass(0, graphics);
    SetRenderFeature(2, 0, graphics);
    DrawSpriteBlocks(opaqueShapes, graphics);
    DrawSpriteBlocks(windowTextureLow, graphics);
    DrawSpriteBlocks(fontTextureLow, graphics);
    DrawSpriteBlocks(windowFrameTexture, graphics);
    StartDrawPass(1, graphics);
    SetRenderFeature(2, 0, graphics);
    DrawSpriteBlocks((DrawingList *)windowTextureLowGlow, graphics);
    DrawSpriteBlocks(blendedShapes, graphics);
    ForgetSpriteBlocks(blendedShapes);
    ForgetSpriteBlocks(fontTextureLow);
    ForgetSpriteBlocks(windowTextureLow);
    ForgetSpriteBlocks(windowFrameTexture);
    ForgetSpriteBlocks((DrawingList *)windowTextureLowGlow);
    ForgetSpriteBlocks(opaqueShapes);
    SetViewport(x, y, width, height, graphics);
}

/* WHAT IT DOES: Draws all that was collected in the rectangle and opens the whole 320 by 240
 *      screen again.
 * HOW: Draws the lists without transparency and then the others, empties them and sets the
 *      viewport back.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006F3CA6 ff7 EndMenuClipLow */
void EndMenuClipLow(void)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    StartDrawPass(0, graphics);
    SetRenderFeature(2, 0, graphics);
    DrawSpriteBlocks(opaqueShapes, graphics);
    DrawSpriteBlocks(windowTextureLow, graphics);
    DrawSpriteBlocks(fontTextureLow, graphics);
    DrawSpriteBlocks(windowFrameTexture, graphics);
    StartDrawPass(1, graphics);
    SetRenderFeature(2, 0, graphics);
    DrawSpriteBlocks(blendedShapes, graphics);
    ForgetSpriteBlocks(blendedShapes);
    DrawSpriteBlocks((DrawingList *)windowTextureLowGlow, graphics);
    ForgetSpriteBlocks(fontTextureLow);
    ForgetSpriteBlocks(opaqueShapes);
    ForgetSpriteBlocks(windowTextureLow);
    ForgetSpriteBlocks(windowFrameTexture);
    ForgetSpriteBlocks((DrawingList *)windowTextureLowGlow);
    SetViewport(menuOriginX, menuOriginY, menuWidth, menuHeight, graphics);
}

/* WHAT IT DOES: Draws the collected letters and empties their lists.
 * HOW: Two lists for the 640 by 480 screen, one for 320 by 240.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x006F3DE1 ff7 FlushMenuFont */
void FlushMenuFont(GraphicsState *graphics)
{
    if (isLowResolution != 1) {
        DrawSpriteBlocks((DrawingList *)fontTextureA, graphics);
        DrawSpriteBlocks((DrawingList *)fontTextureB, graphics);
        ForgetSpriteBlocks((DrawingList *)fontTextureA);
        ForgetSpriteBlocks((DrawingList *)fontTextureB);
    } else {
        DrawSpriteBlocks(fontTextureLow, graphics);
        ForgetSpriteBlocks(fontTextureLow);
    }
}
