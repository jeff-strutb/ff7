#include "game.h"

/* WHAT IT DOES: Fills the colour of one window corner from red, green and blue.
 * HOW: The upper byte, the transparency, is always set to 128.
 * Entry: the colour to fill, then red, green and blue.
 * Exit: nothing. */
/* @implements 0x006DCDF0 ff7 SetWindowColour */
void SetWindowColour(WindowColour *target, u8 red, u8 green, u8 blue)
{
    target->red = red;
    target->green = green;
    target->blue = blue;
    target->transparency = 128;
}

/* WHAT IT DOES: Does nothing. Nothing in the program calls it.
 * HOW: The body is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006DCE16 ff7 DoNothingBeforePortrait */
void DoNothingBeforePortrait(void)
{
}

/* WHAT IT DOES: Draws the portrait of one party member on the 640 by 480 screen.
 * HOW: Draws one picture of 84 by 96 pixels from the upper left part of the member's portrait,
 *      which takes 0.65625 of its width and 0.75 of its height. Does nothing while the menu may
 *      not draw.
 * Entry: x, y, party place, depth.
 * Exit: nothing. */
/* @implements 0x006DCE1B ff7 DrawPartyPortrait */
void DrawPartyPortrait(int xArg, int yArg, int member, int depth)
{
    ScreenVertex *portraitVertex3Cur;
    ScreenVertex *portraitVertex2;
    ScreenVertex *portraitLowerLeft;
    ScreenVertex *portraitUpperLeft;
    float partHeight;
    float textureWidth;
    float textureY;
    float textureX;

    if (!IsMenuDrawing()) {
    } else {
        if (ReserveSpritePrimitives(1, (DrawingList *)partyPortraits[member])) {
            textureY = 0.0f;
            textureX = textureY;
            textureWidth = 0.65625f;
            partHeight = 0.75f;
            portraitUpperLeft = (ScreenVertex *)*(int *)((char *)partyPortraits[member] + 112);
            portraitUpperLeft->x = (float)xArg;
            portraitUpperLeft->y = (float)yArg;
            portraitUpperLeft->z = depth;
            portraitUpperLeft->rhw = 0x3f800000;
            portraitUpperLeft->colour = -0x7f000001;
            portraitUpperLeft->specular = -0x1000000;
            portraitUpperLeft->u = *(int *)&textureX;
            portraitUpperLeft->v = *(int *)&textureY;
            portraitLowerLeft = (ScreenVertex *)(*(int *)((char *)partyPortraits[member] + 112) + 32);
            portraitLowerLeft->x = (float)xArg;
            portraitLowerLeft->y = (float)yArg + 96.0f;
            portraitLowerLeft->z = depth;
            portraitLowerLeft->rhw = 0x3f800000;
            portraitLowerLeft->colour = -0x7f000001;
            portraitLowerLeft->specular = -0x1000000;
            portraitLowerLeft->u = *(int *)&textureX;
            *(float *)&portraitLowerLeft->v = textureY + partHeight;
            portraitVertex2 = (ScreenVertex *)(*(int *)((char *)partyPortraits[member] + 112) + 64);
            portraitVertex2->x = (float)xArg + 84.0f;
            portraitVertex2->y = (float)yArg;
            portraitVertex2->z = depth;
            portraitVertex2->rhw = 0x3f800000;
            portraitVertex2->colour = -0x7f000001;
            portraitVertex2->specular = -0x1000000;
            *(float *)&portraitVertex2->u = textureX + textureWidth;
            portraitVertex2->v = *(int *)&textureY;
            portraitVertex3Cur = (ScreenVertex *)(*(int *)((char *)partyPortraits[member] + 112) + 96);
            portraitVertex3Cur->x = (float)xArg + 84.0f;
            portraitVertex3Cur->y = (float)yArg + 96.0f;
            portraitVertex3Cur->z = depth;
            portraitVertex3Cur->rhw = 0x3f800000;
            portraitVertex3Cur->colour = -0x7f000001;
            portraitVertex3Cur->specular = -0x1000000;
            *(float *)&portraitVertex3Cur->u = textureX + textureWidth;
            *(float *)&portraitVertex3Cur->v = textureY + partHeight;
            *(u8 *)*(int *)((char *)partyPortraits[member] + 120) = 0;
            *(int *)((char *)partyPortraits[member] + 124) = 0;
        }
    }
}

/* WHAT IT DOES: Does nothing. Nothing in the program calls it.
 * HOW: The body is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006DD021 ff7 DoNothingAfterPortrait */
void DoNothingAfterPortrait(void)
{
}

/* WHAT IT DOES: Draws the portrait of any character at a given size on the 640 by 480 screen.
 * HOW: Character 9 is shown with portrait 8. The part of the picture is 0.65625 of its width
 *      and 0.75 of its height. Does nothing while the menu may not draw.
 * Entry: x, y, width, height, character, depth.
 * Exit: nothing. */
/* @implements 0x006DD026 ff7 DrawCharacterPortrait */
void DrawCharacterPortrait(int xArg, int yArg, int width, int height, int character, int depth)
{
    ScreenVertex *portraitVertex3Cur;
    ScreenVertex *portraitVertex2;
    ScreenVertex *portraitLowerLeft;
    ScreenVertex *portraitUpperLeft;
    float partHeight;
    float textureWidth;
    float textureY;
    float textureX;

    if (!IsMenuDrawing()) {
    } else {
        if (character == 9) {
            character = 8;
        }
        if (ReserveSpritePrimitives(1, (DrawingList *)characterPortraits[character])) {
            textureY = 0.0f;
            textureX = textureY;
            textureWidth = 0.65625f;
            partHeight = 0.75f;
            portraitUpperLeft = (ScreenVertex *)*(int *)((char *)characterPortraits[character] + 112);
            portraitUpperLeft->x = (float)xArg;
            portraitUpperLeft->y = (float)yArg;
            portraitUpperLeft->z = depth;
            portraitUpperLeft->rhw = 0x3f800000;
            portraitUpperLeft->colour = -0x7f000001;
            portraitUpperLeft->specular = -0x1000000;
            portraitUpperLeft->u = *(int *)&textureX;
            portraitUpperLeft->v = *(int *)&textureY;
            portraitLowerLeft = (ScreenVertex *)(*(int *)((char *)characterPortraits[character] + 112) + 32);
            portraitLowerLeft->x = (float)xArg;
            portraitLowerLeft->y = (float)yArg + (float)height;
            portraitLowerLeft->z = depth;
            portraitLowerLeft->rhw = 0x3f800000;
            portraitLowerLeft->colour = -0x7f000001;
            portraitLowerLeft->specular = -0x1000000;
            portraitLowerLeft->u = *(int *)&textureX;
            *(float *)&portraitLowerLeft->v = textureY + partHeight;
            portraitVertex2 = (ScreenVertex *)(*(int *)((char *)characterPortraits[character] + 112) + 64);
            portraitVertex2->x = (float)xArg + (float)width;
            portraitVertex2->y = (float)yArg;
            portraitVertex2->z = depth;
            portraitVertex2->rhw = 0x3f800000;
            portraitVertex2->colour = -0x7f000001;
            portraitVertex2->specular = -0x1000000;
            *(float *)&portraitVertex2->u = textureX + textureWidth;
            portraitVertex2->v = *(int *)&textureY;
            portraitVertex3Cur = (ScreenVertex *)(*(int *)((char *)characterPortraits[character] + 112) + 96);
            portraitVertex3Cur->x = (float)xArg + (float)width;
            portraitVertex3Cur->y = (float)yArg + (float)height;
            portraitVertex3Cur->z = depth;
            portraitVertex3Cur->rhw = 0x3f800000;
            portraitVertex3Cur->colour = -0x7f000001;
            portraitVertex3Cur->specular = -0x1000000;
            *(float *)&portraitVertex3Cur->u = textureX + textureWidth;
            *(float *)&portraitVertex3Cur->v = textureY + partHeight;
            *(u8 *)*(int *)((char *)characterPortraits[character] + 120) = 0;
            *(int *)((char *)characterPortraits[character] + 124) = 0;
        }
    }
}

/* WHAT IT DOES: Draws the text of a window on the 640 by 480 screen, letter by letter.
 * HOW: Goes through the codes of the text, 1024 at most: 231 is a new line, 232, 233 and 255
 *      end it, 246 to 249 are pictures of 32 pixels, 250 to 254 take the next letter from
 *      another part of the font. After 254 the codes from 210 on are orders: a colour, or one
 *      of three switches (blinking, running colours, letters of equal width). A letter that
 *      does not fit starts a new line. Each letter is four vertices. Letters are 24 pixels
 *      high, lines 32 apart; the font is spread over two pictures, and the letters 210 and 211
 *      are taken from 78 places before.
 * Entry: x, y, width, the text, depth.
 * Exit: the y of the last line; windowCodesRead counts the codes, windowLettersLeft the letters
 *        still to show. */
/* @implements 0x006DD22D ff7 DrawFieldWindowText */
s16 DrawFieldWindowText(s16 xArg, s16 yArg, s16 width, u8 *text, int depth)
{
    ScreenVertex *letterLowerRightAt;
    ScreenVertex *myLetterCorner2;
    ScreenVertex *letterLowerLeft;
    ScreenVertex *letterUpperLeft;
    ScreenVertex *signCorner3;
    ScreenVertex *mySignUpperRight;
    ScreenVertex *thisSignCorner1;
    ScreenVertex *theSignUpperLeft;
    s16 oneHiddenStep;
    s16 code;
    float partHeight;
    float textureWidth;
    s16 letterKept;
    float textureY;
    s16 theColour;
    s16 pageShift;
    float textureX;
    s16 thisGlyph;
    s16 count;
    DrawingList *picture;
    s16 theWidthStart;
    s16 ownDrawnWidth;
    s16 pictureX;
    s16 myFontY;
    u16 colourStep;
    s16 thisFontX;
    float partPixels;

    colourStep = 0;
    for (count = 0; count < 0x400; count++, colourStep++) {
        code = *text;
        if (!windowLettersLeft || (*text == 255 || (*text == 232 || *text == 233))) {
            break;
        }
        if (*text == 231) {
            xArg = windowTextLeft + 16;
            yArg += 32;
            text++;
            windowLineBreaks++;
            windowCodesRead++;
            continue;
        }
        oneHiddenStep = 0;
        pageShift = oneHiddenStep;
        switch ((u32)*text) {
        case 250:
            windowCodesRead++;
            text++;
            myFontY = 132;
            theWidthStart = 231;
            break;
        case 251:
            windowCodesRead++;
            text++;
            myFontY = 0;
            oneHiddenStep = 16;
            theWidthStart = 441;
            break;
        case 252:
            windowCodesRead++;
            text++;
            myFontY = 132;
            oneHiddenStep = 16;
            theWidthStart = 672;
            break;
        case 253:
            windowCodesRead++;
            text++;
            myFontY = 132;
            theWidthStart = 882;
            pageShift = 0xffc0;
            break;
        case 254:
            text++;
            windowCodesRead++;
            if (*text < 210) {
                myFontY = 132;
                oneHiddenStep = 16;
                theWidthStart = 0x444;
                pageShift = 0xffc0;
            } else {
                windowCodesRead++;
                if (*text < 218) {
                    windowTextColour = *text - 210;
                    text++;
                    continue;
                }
                if (*text == 218) {
                    windowTextBlinks ^= 1;
                    text++;
                    continue;
                }
                if (*text == 219) {
                    windowTextRunsColours ^= 1;
                    text++;
                    continue;
                }
                if (*text == 233) {
                    windowTextFixedWidth ^= 1;
                    text++;
                    continue;
                }
            }
            break;
        default:
            if (*text >= 246 && *text <= 249) {
                switch ((u32)(*text - 246)) {
                case 0:
                    thisFontX = 192;
                    myFontY = 128;
                    picture = (DrawingList *)windowTextureA;
                    break;
                case 1:
                    thisFontX = 32;
                    myFontY = 128;
                    picture = windowTextureB;
                    break;
                case 2:
                    thisFontX = 0;
                    myFontY = 128;
                    picture = windowTextureB;
                    break;
                case 3:
                    thisFontX = 224;
                    myFontY = 128;
                    picture = (DrawingList *)windowTextureA;
                }
                if (ReserveSpritePrimitives(1, picture)) {
                    textureX = (float)thisFontX * 0.00390625f;
                    textureY = 0.5f;
                    textureWidth = 0.125f;
                    partHeight = 0.125f;
                    theSignUpperLeft = picture->currentVertices;
                    theSignUpperLeft->x = (float)xArg;
                    theSignUpperLeft->y = (float)yArg - 4.0f;
                    theSignUpperLeft->z = depth;
                    theSignUpperLeft->rhw = 0x3f800000;
                    theSignUpperLeft->colour = -0x7f000001;
                    theSignUpperLeft->specular = -0x1000000;
                    theSignUpperLeft->u = *(int *)&textureX;
                    theSignUpperLeft->v = *(int *)&textureY;
                    thisSignCorner1 = picture->currentVertices + 1;
                    thisSignCorner1->x = (float)xArg;
                    thisSignCorner1->y = (float)yArg - 4.0f + 32.0f;
                    thisSignCorner1->z = depth;
                    thisSignCorner1->rhw = 0x3f800000;
                    thisSignCorner1->colour = -0x7f000001;
                    thisSignCorner1->specular = -0x1000000;
                    thisSignCorner1->u = *(int *)&textureX;
                    *(float *)&thisSignCorner1->v = textureY + partHeight;
                    mySignUpperRight = picture->currentVertices + 2;
                    mySignUpperRight->x = (float)xArg + 32.0f;
                    mySignUpperRight->y = (float)yArg - 4.0f;
                    mySignUpperRight->z = depth;
                    mySignUpperRight->rhw = 0x3f800000;
                    mySignUpperRight->colour = -0x7f000001;
                    mySignUpperRight->specular = -0x1000000;
                    *(float *)&mySignUpperRight->u = textureX + textureWidth;
                    mySignUpperRight->v = *(int *)&textureY;
                    signCorner3 = picture->currentVertices + 3;
                    signCorner3->x = (float)xArg + 32.0f;
                    signCorner3->y = (float)yArg - 4.0f + 32.0f;
                    signCorner3->z = depth;
                    signCorner3->rhw = 0x3f800000;
                    signCorner3->colour = -0x7f000001;
                    signCorner3->specular = -0x1000000;
                    *(float *)&signCorner3->u = textureX + textureWidth;
                    *(float *)&signCorner3->v = textureY + partHeight;
                    *picture->currentPalette = 7;
                    picture->lastPalette = 7;
                }
                windowSignsWaiting = 1;
                text++;
                windowLettersLeft--;
                windowCodesRead++;
                xArg += 32;
                continue;
            }
            theWidthStart = 0;
            myFontY = 0;
        }
        if (!windowTextBlinks && !windowTextRunsColours) {
            theColour = windowTextColour;
        } else if (windowTextRunsColours) {
            theColour = (windowDrawCount >> 2) - colourStep & 7;
        } else if (windowDrawCount >> 2 & 1) {
            theColour = windowTextColour;
        } else {
            if (!windowTextColour) {
                xArg += oneHiddenStep;
                continue;
            }
            theColour = 0;
        }
        letterKept = *text;
        thisGlyph = *text;
        if (thisGlyph == 210 || thisGlyph == 211) {
            thisGlyph -= 78;
        }
        thisFontX = thisGlyph % 21 * 24;
        myFontY += thisGlyph / 21 * 24;
        if (xArg - windowTextLeft + ((letterWidths[letterKept + theWidthStart] >> 5) + (letterWidths[letterKept + theWidthStart] & 0x1f)) * 2 > width) {
            xArg = windowTextLeft + 16;
            yArg += 32;
            windowLineBreaks++;
        }
        if (!windowTextFixedWidth) {
            xArg += (letterWidths[letterKept + theWidthStart] >> 5) * 2;
        }
        if (thisFontX > 240) {
            pictureX = thisFontX - 256;
            partPixels = 24.0f;
            ownDrawnWidth = 24;
            picture = (DrawingList *)fontTextureB;
        } else {
            if (thisFontX == 240) {
                pictureX = thisFontX;
                partPixels = 16.0f;
                ownDrawnWidth = 16;
            } else {
                pictureX = thisFontX;
                partPixels = 24.0f;
                ownDrawnWidth = 24;
            }
            picture = (DrawingList *)fontTextureA;
        }
        if (ReserveSpritePrimitives(1, picture)) {
            textureX = (float)pictureX / 256.0f;
            textureY = (float)myFontY / 256.0f;
            textureWidth = partPixels / 256.0f;
            partHeight = 0.09375f;
            letterUpperLeft = picture->currentVertices;
            letterUpperLeft->x = (float)xArg;
            letterUpperLeft->y = (float)yArg;
            letterUpperLeft->z = depth;
            letterUpperLeft->rhw = 0x3f800000;
            letterUpperLeft->colour = -0x7f000001;
            letterUpperLeft->specular = -0x1000000;
            letterUpperLeft->u = *(int *)&textureX;
            letterUpperLeft->v = *(int *)&textureY;
            letterLowerLeft = picture->currentVertices + 1;
            letterLowerLeft->x = (float)xArg;
            letterLowerLeft->y = (float)yArg + 24.0f;
            letterLowerLeft->z = depth;
            letterLowerLeft->rhw = 0x3f800000;
            letterLowerLeft->colour = -0x7f000001;
            letterLowerLeft->specular = -0x1000000;
            letterLowerLeft->u = *(int *)&textureX;
            *(float *)&letterLowerLeft->v = textureY + partHeight;
            myLetterCorner2 = picture->currentVertices + 2;
            myLetterCorner2->x = (float)xArg + (float)ownDrawnWidth;
            myLetterCorner2->y = (float)yArg;
            myLetterCorner2->z = depth;
            myLetterCorner2->rhw = 0x3f800000;
            myLetterCorner2->colour = -0x7f000001;
            myLetterCorner2->specular = -0x1000000;
            *(float *)&myLetterCorner2->u = textureX + textureWidth;
            myLetterCorner2->v = *(int *)&textureY;
            letterLowerRightAt = picture->currentVertices + 3;
            letterLowerRightAt->x = (float)xArg + (float)ownDrawnWidth;
            letterLowerRightAt->y = (float)yArg + 24.0f;
            letterLowerRightAt->z = depth;
            letterLowerRightAt->rhw = 0x3f800000;
            letterLowerRightAt->colour = -0x7f000001;
            letterLowerRightAt->specular = -0x1000000;
            *(float *)&letterLowerRightAt->u = textureX + textureWidth;
            *(float *)&letterLowerRightAt->v = textureY + partHeight;
            *picture->currentPalette = theColour * 2;
            picture->lastPalette = theColour * 2;
            windowLettersWaiting = 1;
        }
        if (!windowTextFixedWidth) {
            xArg += (letterWidths[letterKept + theWidthStart] & 0x1f) * 2;
        } else {
            xArg += 26;
        }
        windowLettersLeft--;
        text++;
        windowCodesRead++;
    }
    return yArg;
}

/* WHAT IT DOES: Draws a line two pixels high between two x positions, as under the letters of a
 *      name.
 * HOW: Adds a rectangle in one colour to plainBoxes, unless the menu may not draw.
 * Entry: left x, right x, y, colour.
 * Exit: nothing. */
/* @implements 0x006DDD2A ff7 DrawNameUnderline */
void DrawNameUnderline(int left, int right, int y, int colour)
{
    if (!IsMenuDrawing()) {
    } else {
        AddPlainRect(left, y, right - left, 2, colour, 0, 0, (DrawingList *)plainBoxes);
    }
}

/* WHAT IT DOES: Fills a rectangle from x, y, width and height.
 * HOW: Stores the four values as short words.
 * Entry: the rectangle, then x, y, width and height.
 * Exit: nothing. */
/* @implements 0x006DDD61 ff7 SetMenuRect */
void SetMenuRect(MenuRects *rect, int xArg, int yArg, int width, int height)
{
    rect->x = xArg;
    rect->y = yArg;
    rect->width = width;
    rect->height = height;
}

/* WHAT IT DOES: Moves a rectangle by a distance.
 * HOW: Adds the distances to its place; the size stays.
 * Entry: the rectangle, distance to the right and down.
 * Exit: nothing. */
/* @implements 0x006DDD91 ff7 MoveMenuRect */
void MoveMenuRect(MenuRects *rect, s16 moveX, int moveY)
{
    rect->x += moveX;
    rect->y += moveY;
}

/* WHAT IT DOES: Copies a rectangle.
 * HOW: Copies place and size, four short words.
 * Entry: the rectangle to fill, the one to copy.
 * Exit: nothing. */
/* @implements 0x006DDDB8 ff7 CopyMenuRect */
void CopyMenuRect(MenuRects *target, PsxShortVector *source)
{
    target->x = source->x;
    target->y = source->y;
    target->width = source->z;
    target->height = source->height;
}

/* WHAT IT DOES: Keeps the four window colours aside, so that a window can be drawn in others.
 * HOW: There is one place for them, so a second call forgets the first.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006DDDF3 ff7 SaveWindowColours */
void SaveWindowColours(void)
{
    int corner;

    for (corner = 0; corner < 4; corner++) {
        savedWindowColours[corner] = windowColours[corner];
    }
}

/* WHAT IT DOES: Puts back the four window colours that were kept.
 * HOW: Copies them from savedWindowColours.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006DDE29 ff7 RestoreWindowColours */
void RestoreWindowColours(void)
{
    int corner;

    for (corner = 0; corner < 4; corner++) {
        windowColours[corner] = savedWindowColours[corner];
    }
}

/* WHAT IT DOES: Makes four given colours the window colours.
 * HOW: Copies them in the order upper left, lower left, upper right, lower right.
 * Entry: the four colours.
 * Exit: nothing. */
/* @implements 0x006DDE5F ff7 UseWindowColours */
void UseWindowColours(int *colours)
{
    int corner;

    for (corner = 0; corner < 4; corner++) {
        windowColours[corner] = *colours;
        colours++;
    }
}

/* WHAT IT DOES: Fills a rectangle with one colour on the 640 by 480 screen, as the sample of a
 *      window colour.
 * HOW: Adds it to plainBoxes, unless the menu may not draw.
 * Entry: the rectangle, colour, depth.
 * Exit: nothing. */
/* @implements 0x006DDE99 ff7 FillMenuRect */
void FillMenuRect(MenuRects *rect, int colour, int depth)
{
    if (!IsMenuDrawing()) {
    } else {
        AddPlainRect(rect->x, rect->y, rect->width, rect->height, colour, 0, depth, (DrawingList *)plainBoxes);
    }
}

/* WHAT IT DOES: Draws a window with its frame and shaded background on the 640 by 480 screen.
 * HOW: The frame is eight pieces of the window picture, 8 pixels thick: upper and lower edge
 *      when the window is wider than 16, right and left edge when it is higher than 16, then
 *      the four corners. Edges are stretched. The ground starts 6 pixels inside, lies 0.01
 *      deeper and has a window colour at each corner. It goes to blendedShapes while
 *      windowSeeThrough is set, else to opaqueShapes. Does nothing while the menu may not draw.
 * Entry: the rectangle, depth.
 * Exit: nothing. */
/* @implements 0x006DDEE0 ff7 DrawMenuWindow */
void DrawMenuWindow(MenuRects *rect, float depth)
{
    int thisLowerRightPieceHeightOf3;
    int lowerRightPieceYOf3Here;
    int lowerRightPieceWidthOf3Held;
    int lowerRightPieceLowerRightXUsed;
    int ownLowerRightPieceHeight2;
    int lowerRightPieceYOf2;
    int lowerRightPieceUpperRightWidthUsed;
    int myLowerRightPieceX2;
    int lowerRightPieceHeightOf1Here;
    int curLowerRightPieceY1;
    int curLowerRightPieceWidthOf1;
    int theLowerRightPieceLowerLeftX;
    int lowerRightPieceHeightOf0;
    int lowerRightPieceY0Val;
    int lowerRightPieceWidthOf0Word;
    int lowerRightPieceX0Value;
    int theLowerLeftPieceHeight3;
    int lowerLeftPieceY3Here;
    int lowerLeftPieceLowerRightXWord;
    int lowerLeftPieceHeight2Value;
    int oneLowerLeftPieceY2;
    int lowerLeftPieceX2;
    int lowerLeftPieceHeight1;
    int myLowerLeftPieceY1;
    int lowerLeftPieceXOf1;
    int lowerLeftPieceHeight0;
    int lowerLeftPieceYOf0;
    int lowerLeftPieceX0;
    int upperRightPieceY3;
    int upperRightPieceWidthOf3;
    int curUpperRightPieceX3;
    int upperRightPieceY2;
    int upperRightPieceWidthOf2;
    int upperRightPieceX2Kept;
    int curUpperRightPieceLowerLeftY;
    int upperRightPieceWidth1;
    int upperRightPieceLowerLeftX;
    int ownUpperRightPieceYOf0;
    int upperRightPieceWidth0;
    int upperRightPieceX0Value;
    int upperLeftPieceYOf3;
    int upperLeftPieceXOf3;
    int upperLeftPieceYOf2;
    int upperLeftPieceX2;
    int upperLeftPieceYOf1;
    int upperLeftPieceXOf1;
    int upperLeftPieceYOf0;
    int thisUpperLeftPieceXOf0;
    int ownLeftEdgeHeight3;
    int leftEdgeY3;
    int curLeftEdgeXOf3;
    int leftEdgeY2;
    int leftEdgeX2Here;
    int leftEdgeHeight1Value;
    int leftEdgeY1;
    int leftEdgeX1Kept;
    int leftEdgeUpperLeftY;
    int leftEdgeX0Now;
    int rightEdgeHeight3Kept;
    int oneRightEdgeY3;
    int curRightEdgeWidth3;
    int theRightEdgeLowerRightX;
    int curRightEdgeYOf2;
    int rightEdgeUpperRightWidthNow;
    int rightEdgeXOf2;
    int rightEdgeLowerLeftHeight;
    int rightEdgeY1;
    int thisRightEdgeWidth1;
    int rightEdgeX1Used;
    int theRightEdgeUpperLeftY;
    int rightEdgeUpperLeftWidth;
    int myRightEdgeX0;
    int thisBottomEdgeHeightOf3;
    int bottomEdgeYOf3;
    int bottomEdgeWidth3;
    int bottomEdgeXOf3Word;
    int bottomEdgeHeight2Used;
    int bottomEdgeUpperRightYNow;
    int bottomEdgeWidthOf2;
    int bottomEdgeUpperRightX;
    int curBottomEdgeLowerLeftHeight;
    int theBottomEdgeY1;
    int bottomEdgeX1Value;
    int theBottomEdgeHeight0;
    int bottomEdgeY0Used;
    int bottomEdgeUpperLeftX;
    int topEdgeY3Used;
    int topEdgeLowerRightWidth;
    int topEdgeX3Value;
    int topEdgeY2;
    int topEdgeWidthOf2Cur;
    int topEdgeXOf2Used;
    int topEdgeLowerLeftY;
    int topEdgeLowerLeftX;
    int ownTopEdgeY0;
    int theTopEdgeXOf0;
    ScreenVertex *solidGroundVertex3;
    ScreenVertex *mySolidGroundCorner2;
    ScreenVertex *curSolidGroundLowerLeft;
    ScreenVertex *curSolidGroundCorner0;
    ScreenVertex *clearGroundLowerRightRef;
    ScreenVertex *clearGroundUpperRightNow;
    ScreenVertex *oneClearGroundVertex1;
    ScreenVertex *ownClearGroundVertex0;
    ScreenVertex *lowerRightPieceCorner3;
    ScreenVertex *lowerRightPieceUpperRight;
    ScreenVertex *curLowerRightPieceLowerLeft;
    ScreenVertex *lowerRightPieceCorner0;
    ScreenVertex *lowerLeftPieceCorner3;
    ScreenVertex *lowerLeftPieceVertex2At;
    ScreenVertex *oneLowerLeftPieceLowerLeft;
    ScreenVertex *lowerLeftPieceVertex0;
    ScreenVertex *myUpperRightPieceLowerRight;
    ScreenVertex *oneUpperRightPieceUpperRight;
    ScreenVertex *upperRightPieceLowerLeft;
    ScreenVertex *myUpperRightPieceCorner0;
    ScreenVertex *upperLeftPieceCorner3;
    ScreenVertex *upperLeftPieceUpperRightUsed;
    ScreenVertex *theUpperLeftPieceLowerLeft;
    ScreenVertex *upperLeftPieceCorner0Used;
    ScreenVertex *curLeftEdgeCorner3;
    ScreenVertex *myLeftEdgeUpperRight;
    ScreenVertex *leftEdgeVertex1;
    ScreenVertex *left_edge_corner0_here;
    ScreenVertex *rightEdgeLowerRightKept;
    ScreenVertex *myRightEdgeCorner2;
    ScreenVertex *rightEdgeLowerLeftNow;
    ScreenVertex *rightEdgeUpperLeftHeld;
    ScreenVertex *bottomEdgeLowerRightNow;
    ScreenVertex *bottomEdgeUpperRight;
    ScreenVertex *bottomEdgeLowerLeftRef;
    ScreenVertex *bottomEdgeUpperLeft;
    ScreenVertex *curTopEdgeCorner3;
    ScreenVertex *topEdgeCorner2;
    ScreenVertex *topEdgeCorner1;
    ScreenVertex *curTopEdgeUpperLeft;
    float textureHeightHeld;
    float onePartWidth;
    float textureYNow;
    float oneTextureX;
    int myGroundY;
    int curInnerX;
    int innerHeightValue;
    int groundWidthHeld;

    if (!IsMenuDrawing()) {
    } else {
        if (rect->width > 16 && ReserveSpritePrimitives(2, windowFrameTexture)) {
            oneTextureX = 0.0f;
            textureYNow = 0.75f;
            onePartWidth = 0.0625f;
            textureHeightHeld = 0.03125f;
            curTopEdgeUpperLeft = windowFrameTexture->currentVertices;
            theTopEdgeXOf0 = rect->x;
            curTopEdgeUpperLeft->x = (float)theTopEdgeXOf0 + 8.0f;
            ownTopEdgeY0 = rect->y;
            curTopEdgeUpperLeft->y = (float)ownTopEdgeY0;
            curTopEdgeUpperLeft->z = *(int *)&depth;
            curTopEdgeUpperLeft->rhw = 0x3f800000;
            curTopEdgeUpperLeft->colour = -0x7f000001;
            curTopEdgeUpperLeft->specular = -0x1000000;
            curTopEdgeUpperLeft->u = *(int *)&oneTextureX;
            curTopEdgeUpperLeft->v = *(int *)&textureYNow;
            topEdgeCorner1 = windowFrameTexture->currentVertices + 1;
            topEdgeLowerLeftX = rect->x;
            topEdgeCorner1->x = (float)topEdgeLowerLeftX + 8.0f;
            topEdgeLowerLeftY = rect->y;
            topEdgeCorner1->y = (float)topEdgeLowerLeftY + 8.0f;
            topEdgeCorner1->z = *(int *)&depth;
            topEdgeCorner1->rhw = 0x3f800000;
            topEdgeCorner1->colour = -0x7f000001;
            topEdgeCorner1->specular = -0x1000000;
            topEdgeCorner1->u = *(int *)&oneTextureX;
            *(float *)&topEdgeCorner1->v = textureYNow + textureHeightHeld;
            topEdgeCorner2 = windowFrameTexture->currentVertices + 2;
            topEdgeXOf2Used = rect->x;
            topEdgeCorner2->x = (float)topEdgeXOf2Used + 8.0f + (float)(topEdgeWidthOf2Cur = rect->width) - 16.0f;
            topEdgeY2 = rect->y;
            topEdgeCorner2->y = (float)topEdgeY2;
            topEdgeCorner2->z = *(int *)&depth;
            topEdgeCorner2->rhw = 0x3f800000;
            topEdgeCorner2->colour = -0x7f000001;
            topEdgeCorner2->specular = -0x1000000;
            *(float *)&topEdgeCorner2->u = oneTextureX + onePartWidth;
            topEdgeCorner2->v = *(int *)&textureYNow;
            curTopEdgeCorner3 = windowFrameTexture->currentVertices + 3;
            topEdgeX3Value = rect->x;
            curTopEdgeCorner3->x = (float)topEdgeX3Value + 8.0f + (float)(topEdgeLowerRightWidth = rect->width) - 16.0f;
            topEdgeY3Used = rect->y;
            curTopEdgeCorner3->y = (float)topEdgeY3Used + 8.0f;
            curTopEdgeCorner3->z = *(int *)&depth;
            curTopEdgeCorner3->rhw = 0x3f800000;
            curTopEdgeCorner3->colour = -0x7f000001;
            curTopEdgeCorner3->specular = -0x1000000;
            *(float *)&curTopEdgeCorner3->u = oneTextureX + onePartWidth;
            *(float *)&curTopEdgeCorner3->v = textureYNow + textureHeightHeld;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            oneTextureX = 0.125f;
            textureYNow = 0.84375f;
            onePartWidth = 0.0625f;
            textureHeightHeld = 0.03125f;
            bottomEdgeUpperLeft = windowFrameTexture->currentVertices;
            bottomEdgeUpperLeftX = rect->x;
            bottomEdgeUpperLeft->x = (float)bottomEdgeUpperLeftX + 8.0f;
            bottomEdgeY0Used = rect->y;
            bottomEdgeUpperLeft->y = (float)bottomEdgeY0Used + (float)(theBottomEdgeHeight0 = rect->height) - 8.0f;
            bottomEdgeUpperLeft->z = *(int *)&depth;
            bottomEdgeUpperLeft->rhw = 0x3f800000;
            bottomEdgeUpperLeft->colour = -0x7f000001;
            bottomEdgeUpperLeft->specular = -0x1000000;
            bottomEdgeUpperLeft->u = *(int *)&oneTextureX;
            bottomEdgeUpperLeft->v = *(int *)&textureYNow;
            bottomEdgeLowerLeftRef = windowFrameTexture->currentVertices + 1;
            bottomEdgeX1Value = rect->x;
            bottomEdgeLowerLeftRef->x = (float)bottomEdgeX1Value + 8.0f;
            theBottomEdgeY1 = rect->y;
            bottomEdgeLowerLeftRef->y = (float)theBottomEdgeY1 + (float)(curBottomEdgeLowerLeftHeight = rect->height) - 8.0f + 8.0f;
            bottomEdgeLowerLeftRef->z = *(int *)&depth;
            bottomEdgeLowerLeftRef->rhw = 0x3f800000;
            bottomEdgeLowerLeftRef->colour = -0x7f000001;
            bottomEdgeLowerLeftRef->specular = -0x1000000;
            bottomEdgeLowerLeftRef->u = *(int *)&oneTextureX;
            *(float *)&bottomEdgeLowerLeftRef->v = textureYNow + textureHeightHeld;
            bottomEdgeUpperRight = windowFrameTexture->currentVertices + 2;
            bottomEdgeUpperRightX = rect->x;
            bottomEdgeUpperRight->x = (float)bottomEdgeUpperRightX + 8.0f + (float)(bottomEdgeWidthOf2 = rect->width) - 16.0f;
            bottomEdgeUpperRightYNow = rect->y;
            bottomEdgeUpperRight->y = (float)bottomEdgeUpperRightYNow + (float)(bottomEdgeHeight2Used = rect->height) - 8.0f;
            bottomEdgeUpperRight->z = *(int *)&depth;
            bottomEdgeUpperRight->rhw = 0x3f800000;
            bottomEdgeUpperRight->colour = -0x7f000001;
            bottomEdgeUpperRight->specular = -0x1000000;
            *(float *)&bottomEdgeUpperRight->u = oneTextureX + onePartWidth;
            bottomEdgeUpperRight->v = *(int *)&textureYNow;
            bottomEdgeLowerRightNow = windowFrameTexture->currentVertices + 3;
            bottomEdgeXOf3Word = rect->x;
            bottomEdgeLowerRightNow->x = (float)bottomEdgeXOf3Word + 8.0f + (float)(bottomEdgeWidth3 = rect->width) - 16.0f;
            bottomEdgeYOf3 = rect->y;
            bottomEdgeLowerRightNow->y = (float)bottomEdgeYOf3 + (float)(thisBottomEdgeHeightOf3 = rect->height) - 8.0f + 8.0f;
            bottomEdgeLowerRightNow->z = *(int *)&depth;
            bottomEdgeLowerRightNow->rhw = 0x3f800000;
            bottomEdgeLowerRightNow->colour = -0x7f000001;
            bottomEdgeLowerRightNow->specular = -0x1000000;
            *(float *)&bottomEdgeLowerRightNow->u = oneTextureX + onePartWidth;
            *(float *)&bottomEdgeLowerRightNow->v = textureYNow + textureHeightHeld;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
        }
        if (rect->height > 16 && ReserveSpritePrimitives(2, windowFrameTexture)) {
            oneTextureX = 0.21875f;
            textureYNow = 0.875f;
            onePartWidth = 0.03125f;
            textureHeightHeld = 0.0625f;
            rightEdgeUpperLeftHeld = windowFrameTexture->currentVertices;
            myRightEdgeX0 = rect->x;
            rightEdgeUpperLeftHeld->x = (float)myRightEdgeX0 + (float)(rightEdgeUpperLeftWidth = rect->width) - 8.0f;
            theRightEdgeUpperLeftY = rect->y;
            rightEdgeUpperLeftHeld->y = (float)theRightEdgeUpperLeftY + 8.0f;
            rightEdgeUpperLeftHeld->z = *(int *)&depth;
            rightEdgeUpperLeftHeld->rhw = 0x3f800000;
            rightEdgeUpperLeftHeld->colour = -0x7f000001;
            rightEdgeUpperLeftHeld->specular = -0x1000000;
            rightEdgeUpperLeftHeld->u = *(int *)&oneTextureX;
            rightEdgeUpperLeftHeld->v = *(int *)&textureYNow;
            rightEdgeLowerLeftNow = windowFrameTexture->currentVertices + 1;
            rightEdgeX1Used = rect->x;
            rightEdgeLowerLeftNow->x = (float)rightEdgeX1Used + (float)(thisRightEdgeWidth1 = rect->width) - 8.0f;
            rightEdgeY1 = rect->y;
            rightEdgeLowerLeftNow->y = (float)rightEdgeY1 + 8.0f + (float)(rightEdgeLowerLeftHeight = rect->height) - 16.0f;
            rightEdgeLowerLeftNow->z = *(int *)&depth;
            rightEdgeLowerLeftNow->rhw = 0x3f800000;
            rightEdgeLowerLeftNow->colour = -0x7f000001;
            rightEdgeLowerLeftNow->specular = -0x1000000;
            rightEdgeLowerLeftNow->u = *(int *)&oneTextureX;
            *(float *)&rightEdgeLowerLeftNow->v = textureYNow + textureHeightHeld;
            myRightEdgeCorner2 = windowFrameTexture->currentVertices + 2;
            rightEdgeXOf2 = rect->x;
            myRightEdgeCorner2->x = (float)rightEdgeXOf2 + (float)(rightEdgeUpperRightWidthNow = rect->width) - 8.0f + 8.0f;
            curRightEdgeYOf2 = rect->y;
            myRightEdgeCorner2->y = (float)curRightEdgeYOf2 + 8.0f;
            myRightEdgeCorner2->z = *(int *)&depth;
            myRightEdgeCorner2->rhw = 0x3f800000;
            myRightEdgeCorner2->colour = -0x7f000001;
            myRightEdgeCorner2->specular = -0x1000000;
            *(float *)&myRightEdgeCorner2->u = oneTextureX + onePartWidth;
            myRightEdgeCorner2->v = *(int *)&textureYNow;
            rightEdgeLowerRightKept = windowFrameTexture->currentVertices + 3;
            theRightEdgeLowerRightX = rect->x;
            rightEdgeLowerRightKept->x = (float)theRightEdgeLowerRightX + (float)(curRightEdgeWidth3 = rect->width) - 8.0f + 8.0f;
            oneRightEdgeY3 = rect->y;
            rightEdgeLowerRightKept->y = (float)oneRightEdgeY3 + 8.0f + (float)(rightEdgeHeight3Kept = rect->height) - 16.0f;
            rightEdgeLowerRightKept->z = *(int *)&depth;
            rightEdgeLowerRightKept->rhw = 0x3f800000;
            rightEdgeLowerRightKept->colour = -0x7f000001;
            rightEdgeLowerRightKept->specular = -0x1000000;
            *(float *)&rightEdgeLowerRightKept->u = oneTextureX + onePartWidth;
            *(float *)&rightEdgeLowerRightKept->v = textureYNow + textureHeightHeld;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            oneTextureX = 0.0f;
            textureYNow = 0.875f;
            onePartWidth = 0.03125f;
            textureHeightHeld = 0.0625f;
            left_edge_corner0_here = windowFrameTexture->currentVertices;
            leftEdgeX0Now = rect->x;
            left_edge_corner0_here->x = (float)leftEdgeX0Now;
            leftEdgeUpperLeftY = rect->y;
            left_edge_corner0_here->y = (float)leftEdgeUpperLeftY + 8.0f;
            left_edge_corner0_here->z = *(int *)&depth;
            left_edge_corner0_here->rhw = 0x3f800000;
            left_edge_corner0_here->colour = -0x7f000001;
            left_edge_corner0_here->specular = -0x1000000;
            left_edge_corner0_here->u = *(int *)&oneTextureX;
            left_edge_corner0_here->v = *(int *)&textureYNow;
            leftEdgeVertex1 = windowFrameTexture->currentVertices + 1;
            leftEdgeX1Kept = rect->x;
            leftEdgeVertex1->x = (float)leftEdgeX1Kept;
            leftEdgeY1 = rect->y;
            leftEdgeVertex1->y = (float)leftEdgeY1 + 8.0f + (float)(leftEdgeHeight1Value = rect->height) - 16.0f;
            leftEdgeVertex1->z = *(int *)&depth;
            leftEdgeVertex1->rhw = 0x3f800000;
            leftEdgeVertex1->colour = -0x7f000001;
            leftEdgeVertex1->specular = -0x1000000;
            leftEdgeVertex1->u = *(int *)&oneTextureX;
            *(float *)&leftEdgeVertex1->v = textureYNow + textureHeightHeld;
            myLeftEdgeUpperRight = windowFrameTexture->currentVertices + 2;
            leftEdgeX2Here = rect->x;
            myLeftEdgeUpperRight->x = (float)leftEdgeX2Here + 8.0f;
            leftEdgeY2 = rect->y;
            myLeftEdgeUpperRight->y = (float)leftEdgeY2 + 8.0f;
            myLeftEdgeUpperRight->z = *(int *)&depth;
            myLeftEdgeUpperRight->rhw = 0x3f800000;
            myLeftEdgeUpperRight->colour = -0x7f000001;
            myLeftEdgeUpperRight->specular = -0x1000000;
            *(float *)&myLeftEdgeUpperRight->u = oneTextureX + onePartWidth;
            myLeftEdgeUpperRight->v = *(int *)&textureYNow;
            curLeftEdgeCorner3 = windowFrameTexture->currentVertices + 3;
            curLeftEdgeXOf3 = rect->x;
            curLeftEdgeCorner3->x = (float)curLeftEdgeXOf3 + 8.0f;
            leftEdgeY3 = rect->y;
            curLeftEdgeCorner3->y = (float)leftEdgeY3 + 8.0f + (float)(ownLeftEdgeHeight3 = rect->height) - 16.0f;
            curLeftEdgeCorner3->z = *(int *)&depth;
            curLeftEdgeCorner3->rhw = 0x3f800000;
            curLeftEdgeCorner3->colour = -0x7f000001;
            curLeftEdgeCorner3->specular = -0x1000000;
            *(float *)&curLeftEdgeCorner3->u = oneTextureX + onePartWidth;
            *(float *)&curLeftEdgeCorner3->v = textureYNow + textureHeightHeld;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
        }
        if (ReserveSpritePrimitives(4, windowFrameTexture)) {
            textureHeightHeld = 0.03125f;
            onePartWidth = textureHeightHeld;
            oneTextureX = 0.0f;
            textureYNow = 0.8125f;
            upperLeftPieceCorner0Used = windowFrameTexture->currentVertices;
            thisUpperLeftPieceXOf0 = rect->x;
            upperLeftPieceCorner0Used->x = (float)thisUpperLeftPieceXOf0;
            upperLeftPieceYOf0 = rect->y;
            upperLeftPieceCorner0Used->y = (float)upperLeftPieceYOf0;
            upperLeftPieceCorner0Used->z = *(int *)&depth;
            upperLeftPieceCorner0Used->rhw = 0x3f800000;
            upperLeftPieceCorner0Used->colour = -0x7f000001;
            upperLeftPieceCorner0Used->specular = -0x1000000;
            upperLeftPieceCorner0Used->u = *(int *)&oneTextureX;
            upperLeftPieceCorner0Used->v = *(int *)&textureYNow;
            theUpperLeftPieceLowerLeft = windowFrameTexture->currentVertices + 1;
            upperLeftPieceXOf1 = rect->x;
            theUpperLeftPieceLowerLeft->x = (float)upperLeftPieceXOf1;
            upperLeftPieceYOf1 = rect->y;
            theUpperLeftPieceLowerLeft->y = (float)upperLeftPieceYOf1 + 8.0f;
            theUpperLeftPieceLowerLeft->z = *(int *)&depth;
            theUpperLeftPieceLowerLeft->rhw = 0x3f800000;
            theUpperLeftPieceLowerLeft->colour = -0x7f000001;
            theUpperLeftPieceLowerLeft->specular = -0x1000000;
            theUpperLeftPieceLowerLeft->u = *(int *)&oneTextureX;
            *(float *)&theUpperLeftPieceLowerLeft->v = textureYNow + textureHeightHeld;
            upperLeftPieceUpperRightUsed = windowFrameTexture->currentVertices + 2;
            upperLeftPieceX2 = rect->x;
            upperLeftPieceUpperRightUsed->x = (float)upperLeftPieceX2 + 8.0f;
            upperLeftPieceYOf2 = rect->y;
            upperLeftPieceUpperRightUsed->y = (float)upperLeftPieceYOf2;
            upperLeftPieceUpperRightUsed->z = *(int *)&depth;
            upperLeftPieceUpperRightUsed->rhw = 0x3f800000;
            upperLeftPieceUpperRightUsed->colour = -0x7f000001;
            upperLeftPieceUpperRightUsed->specular = -0x1000000;
            *(float *)&upperLeftPieceUpperRightUsed->u = oneTextureX + onePartWidth;
            upperLeftPieceUpperRightUsed->v = *(int *)&textureYNow;
            upperLeftPieceCorner3 = windowFrameTexture->currentVertices + 3;
            upperLeftPieceXOf3 = rect->x;
            upperLeftPieceCorner3->x = (float)upperLeftPieceXOf3 + 8.0f;
            upperLeftPieceYOf3 = rect->y;
            upperLeftPieceCorner3->y = (float)upperLeftPieceYOf3 + 8.0f;
            upperLeftPieceCorner3->z = *(int *)&depth;
            upperLeftPieceCorner3->rhw = 0x3f800000;
            upperLeftPieceCorner3->colour = -0x7f000001;
            upperLeftPieceCorner3->specular = -0x1000000;
            *(float *)&upperLeftPieceCorner3->u = oneTextureX + onePartWidth;
            *(float *)&upperLeftPieceCorner3->v = textureYNow + textureHeightHeld;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            oneTextureX = 0.09375f;
            myUpperRightPieceCorner0 = windowFrameTexture->currentVertices;
            upperRightPieceX0Value = rect->x;
            myUpperRightPieceCorner0->x = (float)upperRightPieceX0Value + (float)(upperRightPieceWidth0 = rect->width) - 8.0f;
            ownUpperRightPieceYOf0 = rect->y;
            myUpperRightPieceCorner0->y = (float)ownUpperRightPieceYOf0;
            myUpperRightPieceCorner0->z = *(int *)&depth;
            myUpperRightPieceCorner0->rhw = 0x3f800000;
            myUpperRightPieceCorner0->colour = -0x7f000001;
            myUpperRightPieceCorner0->specular = -0x1000000;
            myUpperRightPieceCorner0->u = *(int *)&oneTextureX;
            myUpperRightPieceCorner0->v = *(int *)&textureYNow;
            upperRightPieceLowerLeft = windowFrameTexture->currentVertices + 1;
            upperRightPieceLowerLeftX = rect->x;
            upperRightPieceLowerLeft->x = (float)upperRightPieceLowerLeftX + (float)(upperRightPieceWidth1 = rect->width) - 8.0f;
            curUpperRightPieceLowerLeftY = rect->y;
            upperRightPieceLowerLeft->y = (float)curUpperRightPieceLowerLeftY + 8.0f;
            upperRightPieceLowerLeft->z = *(int *)&depth;
            upperRightPieceLowerLeft->rhw = 0x3f800000;
            upperRightPieceLowerLeft->colour = -0x7f000001;
            upperRightPieceLowerLeft->specular = -0x1000000;
            upperRightPieceLowerLeft->u = *(int *)&oneTextureX;
            *(float *)&upperRightPieceLowerLeft->v = textureYNow + textureHeightHeld;
            oneUpperRightPieceUpperRight = windowFrameTexture->currentVertices + 2;
            upperRightPieceX2Kept = rect->x;
            oneUpperRightPieceUpperRight->x = (float)upperRightPieceX2Kept + (float)(upperRightPieceWidthOf2 = rect->width) - 8.0f + 8.0f;
            upperRightPieceY2 = rect->y;
            oneUpperRightPieceUpperRight->y = (float)upperRightPieceY2;
            oneUpperRightPieceUpperRight->z = *(int *)&depth;
            oneUpperRightPieceUpperRight->rhw = 0x3f800000;
            oneUpperRightPieceUpperRight->colour = -0x7f000001;
            oneUpperRightPieceUpperRight->specular = -0x1000000;
            *(float *)&oneUpperRightPieceUpperRight->u = oneTextureX + onePartWidth;
            oneUpperRightPieceUpperRight->v = *(int *)&textureYNow;
            myUpperRightPieceLowerRight = windowFrameTexture->currentVertices + 3;
            curUpperRightPieceX3 = rect->x;
            myUpperRightPieceLowerRight->x = (float)curUpperRightPieceX3 + (float)(upperRightPieceWidthOf3 = rect->width) - 8.0f + 8.0f;
            upperRightPieceY3 = rect->y;
            myUpperRightPieceLowerRight->y = (float)upperRightPieceY3 + 8.0f;
            myUpperRightPieceLowerRight->z = *(int *)&depth;
            myUpperRightPieceLowerRight->rhw = 0x3f800000;
            myUpperRightPieceLowerRight->colour = -0x7f000001;
            myUpperRightPieceLowerRight->specular = -0x1000000;
            *(float *)&myUpperRightPieceLowerRight->u = oneTextureX + onePartWidth;
            *(float *)&myUpperRightPieceLowerRight->v = textureYNow + textureHeightHeld;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            oneTextureX = 0.125f;
            textureYNow = 0.78125f;
            lowerLeftPieceVertex0 = windowFrameTexture->currentVertices;
            lowerLeftPieceX0 = rect->x;
            lowerLeftPieceVertex0->x = (float)lowerLeftPieceX0;
            lowerLeftPieceYOf0 = rect->y;
            lowerLeftPieceVertex0->y = (float)lowerLeftPieceYOf0 + (float)(lowerLeftPieceHeight0 = rect->height) - 8.0f;
            lowerLeftPieceVertex0->z = *(int *)&depth;
            lowerLeftPieceVertex0->rhw = 0x3f800000;
            lowerLeftPieceVertex0->colour = -0x7f000001;
            lowerLeftPieceVertex0->specular = -0x1000000;
            lowerLeftPieceVertex0->u = *(int *)&oneTextureX;
            lowerLeftPieceVertex0->v = *(int *)&textureYNow;
            oneLowerLeftPieceLowerLeft = windowFrameTexture->currentVertices + 1;
            lowerLeftPieceXOf1 = rect->x;
            oneLowerLeftPieceLowerLeft->x = (float)lowerLeftPieceXOf1;
            myLowerLeftPieceY1 = rect->y;
            oneLowerLeftPieceLowerLeft->y = (float)myLowerLeftPieceY1 + (float)(lowerLeftPieceHeight1 = rect->height) - 8.0f + 8.0f;
            oneLowerLeftPieceLowerLeft->z = *(int *)&depth;
            oneLowerLeftPieceLowerLeft->rhw = 0x3f800000;
            oneLowerLeftPieceLowerLeft->colour = -0x7f000001;
            oneLowerLeftPieceLowerLeft->specular = -0x1000000;
            oneLowerLeftPieceLowerLeft->u = *(int *)&oneTextureX;
            *(float *)&oneLowerLeftPieceLowerLeft->v = textureYNow + textureHeightHeld;
            lowerLeftPieceVertex2At = windowFrameTexture->currentVertices + 2;
            lowerLeftPieceX2 = rect->x;
            lowerLeftPieceVertex2At->x = (float)lowerLeftPieceX2 + 8.0f;
            oneLowerLeftPieceY2 = rect->y;
            lowerLeftPieceVertex2At->y = (float)oneLowerLeftPieceY2 + (float)(lowerLeftPieceHeight2Value = rect->height) - 8.0f;
            lowerLeftPieceVertex2At->z = *(int *)&depth;
            lowerLeftPieceVertex2At->rhw = 0x3f800000;
            lowerLeftPieceVertex2At->colour = -0x7f000001;
            lowerLeftPieceVertex2At->specular = -0x1000000;
            *(float *)&lowerLeftPieceVertex2At->u = oneTextureX + onePartWidth;
            lowerLeftPieceVertex2At->v = *(int *)&textureYNow;
            lowerLeftPieceCorner3 = windowFrameTexture->currentVertices + 3;
            lowerLeftPieceLowerRightXWord = rect->x;
            lowerLeftPieceCorner3->x = (float)lowerLeftPieceLowerRightXWord + 8.0f;
            lowerLeftPieceY3Here = rect->y;
            lowerLeftPieceCorner3->y = (float)lowerLeftPieceY3Here + (float)(theLowerLeftPieceHeight3 = rect->height) - 8.0f + 8.0f;
            lowerLeftPieceCorner3->z = *(int *)&depth;
            lowerLeftPieceCorner3->rhw = 0x3f800000;
            lowerLeftPieceCorner3->colour = -0x7f000001;
            lowerLeftPieceCorner3->specular = -0x1000000;
            *(float *)&lowerLeftPieceCorner3->u = oneTextureX + onePartWidth;
            *(float *)&lowerLeftPieceCorner3->v = textureYNow + textureHeightHeld;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            oneTextureX = 0.21875f;
            lowerRightPieceCorner0 = windowFrameTexture->currentVertices;
            lowerRightPieceX0Value = rect->x;
            lowerRightPieceCorner0->x = (float)lowerRightPieceX0Value + (float)(lowerRightPieceWidthOf0Word = rect->width) - 8.0f;
            lowerRightPieceY0Val = rect->y;
            lowerRightPieceCorner0->y = (float)lowerRightPieceY0Val + (float)(lowerRightPieceHeightOf0 = rect->height) - 8.0f;
            lowerRightPieceCorner0->z = *(int *)&depth;
            lowerRightPieceCorner0->rhw = 0x3f800000;
            lowerRightPieceCorner0->colour = -0x7f000001;
            lowerRightPieceCorner0->specular = -0x1000000;
            lowerRightPieceCorner0->u = *(int *)&oneTextureX;
            lowerRightPieceCorner0->v = *(int *)&textureYNow;
            curLowerRightPieceLowerLeft = windowFrameTexture->currentVertices + 1;
            theLowerRightPieceLowerLeftX = rect->x;
            curLowerRightPieceLowerLeft->x = (float)theLowerRightPieceLowerLeftX + (float)(curLowerRightPieceWidthOf1 = rect->width) - 8.0f;
            curLowerRightPieceY1 = rect->y;
            curLowerRightPieceLowerLeft->y = (float)curLowerRightPieceY1 + (float)(lowerRightPieceHeightOf1Here = rect->height) - 8.0f + 8.0f;
            curLowerRightPieceLowerLeft->z = *(int *)&depth;
            curLowerRightPieceLowerLeft->rhw = 0x3f800000;
            curLowerRightPieceLowerLeft->colour = -0x7f000001;
            curLowerRightPieceLowerLeft->specular = -0x1000000;
            curLowerRightPieceLowerLeft->u = *(int *)&oneTextureX;
            *(float *)&curLowerRightPieceLowerLeft->v = textureYNow + textureHeightHeld;
            lowerRightPieceUpperRight = windowFrameTexture->currentVertices + 2;
            myLowerRightPieceX2 = rect->x;
            lowerRightPieceUpperRight->x = (float)myLowerRightPieceX2 + (float)(lowerRightPieceUpperRightWidthUsed = rect->width) - 8.0f + 8.0f;
            lowerRightPieceYOf2 = rect->y;
            lowerRightPieceUpperRight->y = (float)lowerRightPieceYOf2 + (float)(ownLowerRightPieceHeight2 = rect->height) - 8.0f;
            lowerRightPieceUpperRight->z = *(int *)&depth;
            lowerRightPieceUpperRight->rhw = 0x3f800000;
            lowerRightPieceUpperRight->colour = -0x7f000001;
            lowerRightPieceUpperRight->specular = -0x1000000;
            *(float *)&lowerRightPieceUpperRight->u = oneTextureX + onePartWidth;
            lowerRightPieceUpperRight->v = *(int *)&textureYNow;
            lowerRightPieceCorner3 = windowFrameTexture->currentVertices + 3;
            lowerRightPieceLowerRightXUsed = rect->x;
            lowerRightPieceCorner3->x = (float)lowerRightPieceLowerRightXUsed + (float)(lowerRightPieceWidthOf3Held = rect->width) - 8.0f + 8.0f;
            lowerRightPieceYOf3Here = rect->y;
            lowerRightPieceCorner3->y = (float)lowerRightPieceYOf3Here + (float)(thisLowerRightPieceHeightOf3 = rect->height) - 8.0f + 8.0f;
            lowerRightPieceCorner3->z = *(int *)&depth;
            lowerRightPieceCorner3->rhw = 0x3f800000;
            lowerRightPieceCorner3->colour = -0x7f000001;
            lowerRightPieceCorner3->specular = -0x1000000;
            *(float *)&lowerRightPieceCorner3->u = oneTextureX + onePartWidth;
            *(float *)&lowerRightPieceCorner3->v = textureYNow + textureHeightHeld;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
        }
        if (rect->width > 12 && rect->height > 12) {
            curInnerX = rect->x + 6;
            myGroundY = rect->y + 6;
            groundWidthHeld = rect->width - 12;
            innerHeightValue = rect->height - 12;
            if (windowSeeThrough) {
                if (ReserveSpritePrimitives(1, blendedShapes)) {
                    ownClearGroundVertex0 = blendedShapes->currentVertices;
                    ownClearGroundVertex0->x = (float)curInnerX;
                    ownClearGroundVertex0->y = (float)myGroundY;
                    *(float *)&ownClearGroundVertex0->z = depth + 0.01f;
                    ownClearGroundVertex0->rhw = 0x3f800000;
                    ownClearGroundVertex0->colour = windowColours[0];
                    ownClearGroundVertex0->specular = -0x1000000;
                    oneClearGroundVertex1 = blendedShapes->currentVertices + 1;
                    oneClearGroundVertex1->x = (float)curInnerX;
                    oneClearGroundVertex1->y = (float)myGroundY + (float)innerHeightValue;
                    *(float *)&oneClearGroundVertex1->z = depth + 0.01f;
                    oneClearGroundVertex1->rhw = 0x3f800000;
                    oneClearGroundVertex1->colour = windowColourLowerLeft;
                    oneClearGroundVertex1->specular = -0x1000000;
                    clearGroundUpperRightNow = blendedShapes->currentVertices + 2;
                    clearGroundUpperRightNow->x = (float)curInnerX + (float)groundWidthHeld;
                    clearGroundUpperRightNow->y = (float)myGroundY;
                    *(float *)&clearGroundUpperRightNow->z = depth + 0.01f;
                    clearGroundUpperRightNow->rhw = 0x3f800000;
                    clearGroundUpperRightNow->colour = windowColourUpperRight;
                    clearGroundUpperRightNow->specular = -0x1000000;
                    clearGroundLowerRightRef = blendedShapes->currentVertices + 3;
                    clearGroundLowerRightRef->x = (float)curInnerX + (float)groundWidthHeld;
                    clearGroundLowerRightRef->y = (float)myGroundY + (float)innerHeightValue;
                    *(float *)&clearGroundLowerRightRef->z = depth + 0.01f;
                    clearGroundLowerRightRef->rhw = 0x3f800000;
                    clearGroundLowerRightRef->colour = windowColourLowerRight;
                    clearGroundLowerRightRef->specular = -0x1000000;
                }
            } else {
                if (ReserveSpritePrimitives(1, opaqueShapes)) {
                    curSolidGroundCorner0 = opaqueShapes->currentVertices;
                    curSolidGroundCorner0->x = (float)curInnerX;
                    curSolidGroundCorner0->y = (float)myGroundY;
                    *(float *)&curSolidGroundCorner0->z = depth + 0.01f;
                    curSolidGroundCorner0->rhw = 0x3f800000;
                    curSolidGroundCorner0->colour = windowColours[0];
                    curSolidGroundCorner0->specular = -0x1000000;
                    curSolidGroundLowerLeft = opaqueShapes->currentVertices + 1;
                    curSolidGroundLowerLeft->x = (float)curInnerX;
                    curSolidGroundLowerLeft->y = (float)myGroundY + (float)innerHeightValue;
                    *(float *)&curSolidGroundLowerLeft->z = depth + 0.01f;
                    curSolidGroundLowerLeft->rhw = 0x3f800000;
                    curSolidGroundLowerLeft->colour = windowColourLowerLeft;
                    curSolidGroundLowerLeft->specular = -0x1000000;
                    mySolidGroundCorner2 = opaqueShapes->currentVertices + 2;
                    mySolidGroundCorner2->x = (float)curInnerX + (float)groundWidthHeld;
                    mySolidGroundCorner2->y = (float)myGroundY;
                    *(float *)&mySolidGroundCorner2->z = depth + 0.01f;
                    mySolidGroundCorner2->rhw = 0x3f800000;
                    mySolidGroundCorner2->colour = windowColourUpperRight;
                    mySolidGroundCorner2->specular = -0x1000000;
                    solidGroundVertex3 = opaqueShapes->currentVertices + 3;
                    solidGroundVertex3->x = (float)curInnerX + (float)groundWidthHeld;
                    solidGroundVertex3->y = (float)myGroundY + (float)innerHeightValue;
                    *(float *)&solidGroundVertex3->z = depth + 0.01f;
                    solidGroundVertex3->rhw = 0x3f800000;
                    solidGroundVertex3->colour = windowColourLowerRight;
                    solidGroundVertex3->specular = -0x1000000;
                }
            }
        }
    }
}

/* WHAT IT DOES: Draws the frame and ground of a message window of the field or the world map on
 *      the 640 by 480 screen.
 * HOW: Works as DrawMenuWindow: eight pieces of frame, 8 pixels thick, and a ground 6 pixels
 *      inside with a window colour at each corner. The ground lies only 0.000001 deeper, as the
 *      windows lie close behind each other. It notes that there is something to draw in
 *      blendedShapes or opaqueShapes. The colours the player chose are put into four colours
 *      first, but these are never used. Does nothing while the menu may not draw.
 * Entry: the rectangle, depth.
 * Exit: nothing. */
/* @implements 0x006DF9A0 ff7 DrawFieldWindowFrame */
void DrawFieldWindowFrame(PsxShortVector *rect, float depth)
{
    int thisLowerRightPieceHeightOf3;
    int lowerRightPieceYOf3Here;
    int lowerRightPieceWidthOf3Held;
    int lowerRightPieceLowerRightXUsed;
    int ownLowerRightPieceHeight2;
    int lowerRightPieceYOf2;
    int lowerRightPieceUpperRightWidthUsed;
    int myLowerRightPieceX2;
    int lowerRightPieceHeightOf1Here;
    int curLowerRightPieceY1;
    int curLowerRightPieceWidthOf1;
    int theLowerRightPieceLowerLeftX;
    int lowerRightPieceHeightOf0;
    int lowerRightPieceY0Val;
    int lowerRightPieceWidthOf0Word;
    int lowerRightPieceX0Value;
    int theLowerLeftPieceHeight3;
    int lowerLeftPieceY3Here;
    int lowerLeftPieceLowerRightXWord;
    int lowerLeftPieceHeight2Value;
    int oneLowerLeftPieceY2;
    int lowerLeftPieceX2;
    int lowerLeftPieceHeight1;
    int myLowerLeftPieceY1;
    int lowerLeftPieceXOf1;
    int lowerLeftPieceHeight0;
    int lowerLeftPieceYOf0;
    int lowerLeftPieceX0;
    int upperRightPieceY3;
    int upperRightPieceWidthOf3;
    int curUpperRightPieceX3;
    int upperRightPieceY2;
    int upperRightPieceWidthOf2;
    int upperRightPieceX2Kept;
    int curUpperRightPieceLowerLeftY;
    int upperRightPieceWidth1;
    int upperRightPieceLowerLeftX;
    int ownUpperRightPieceYOf0;
    int upperRightPieceWidth0;
    int upperRightPieceX0Value;
    int upperLeftPieceYOf3;
    int upperLeftPieceXOf3;
    int upperLeftPieceYOf2;
    int upperLeftPieceX2;
    int upperLeftPieceYOf1;
    int upperLeftPieceXOf1;
    int upperLeftPieceYOf0;
    int thisUpperLeftPieceXOf0;
    int ownLeftEdgeHeight3;
    int leftEdgeY3;
    int curLeftEdgeXOf3;
    int leftEdgeY2;
    int leftEdgeX2Here;
    int leftEdgeHeight1Value;
    int leftEdgeY1;
    int leftEdgeX1Kept;
    int leftEdgeUpperLeftY;
    int leftEdgeX0Now;
    int rightEdgeHeight3Kept;
    int oneRightEdgeY3;
    int curRightEdgeWidth3;
    int theRightEdgeLowerRightX;
    int curRightEdgeYOf2;
    int rightEdgeUpperRightWidthNow;
    int rightEdgeXOf2;
    int rightEdgeLowerLeftHeight;
    int rightEdgeY1;
    int thisRightEdgeWidth1;
    int rightEdgeX1Used;
    int theRightEdgeUpperLeftY;
    int rightEdgeUpperLeftWidth;
    int myRightEdgeX0;
    int thisBottomEdgeHeightOf3;
    int bottomEdgeYOf3;
    int bottomEdgeWidth3;
    int bottomEdgeXOf3Word;
    int bottomEdgeHeight2Used;
    int bottomEdgeUpperRightYNow;
    int bottomEdgeWidthOf2;
    int bottomEdgeUpperRightX;
    int curBottomEdgeLowerLeftHeight;
    int theBottomEdgeY1;
    int bottomEdgeX1Value;
    int theBottomEdgeHeight0;
    int bottomEdgeY0Used;
    int bottomEdgeUpperLeftX;
    int topEdgeY3Kept;
    int topEdgeLowerRightWidthValue;
    int topEdgeX3Kept;
    int theTopEdgeYOf2;
    int topEdgeUpperRightWidth;
    int curTopEdgeX2;
    int topEdgeY1Now;
    int topEdgeX1Value;
    int topEdgeY0Held;
    int thisTopEdgeX0;
    ScreenVertex *solidGroundLowerRightRef;
    ScreenVertex *solidGroundUpperRightAt;
    ScreenVertex *solidGroundLowerLeftHere;
    ScreenVertex *ownSolidGroundUpperLeft;
    float curSolidDepthStep;
    ScreenVertex *oneClearGroundCorner3;
    ScreenVertex *clearGroundCorner2Kept;
    ScreenVertex *clearGroundCorner1Held;
    ScreenVertex *clearGroundCorner0;
    float clearDepthStep;
    ScreenVertex *lowerRightPieceVertex3;
    ScreenVertex *lowerRightPieceUpperRightRef;
    ScreenVertex *ownLowerRightPieceVertex1;
    ScreenVertex *lowerRightPieceUpperLeft;
    ScreenVertex *lowerLeftPieceLowerRight;
    ScreenVertex *lowerLeftPieceUpperRight;
    ScreenVertex *lowerLeftPieceLowerLeft;
    ScreenVertex *ownLowerLeftPieceCorner0;
    ScreenVertex *theUpperRightPieceLowerRight;
    ScreenVertex *upperRightPieceVertex2;
    ScreenVertex *upperRightPieceLowerLeftNow;
    ScreenVertex *ownUpperRightPieceCorner0;
    ScreenVertex *upperLeftPieceLowerRight;
    ScreenVertex *curUpperLeftPieceUpperRight;
    ScreenVertex *upperLeftPieceLowerLeft;
    ScreenVertex *myUpperLeftPieceCorner0;
    ScreenVertex *leftEdgeLowerRightHeld;
    ScreenVertex *leftEdgeUpperRight;
    ScreenVertex *leftEdgeVertex1;
    ScreenVertex *left_edge_corner0_here;
    ScreenVertex *rightEdgeLowerRightKept;
    ScreenVertex *myRightEdgeCorner2;
    ScreenVertex *rightEdgeLowerLeftNow;
    ScreenVertex *rightEdgeUpperLeftHeld;
    ScreenVertex *bottomEdgeLowerRightNow;
    ScreenVertex *bottomEdgeUpperRight;
    ScreenVertex *bottomEdgeLowerLeftRef;
    ScreenVertex *bottomEdgeUpperLeft;
    ScreenVertex *curTopEdgeCorner3;
    ScreenVertex *topEdgeCorner2;
    ScreenVertex *ownTopEdgeVertex1;
    ScreenVertex *myTopEdgeUpperLeft;
    float textureHeight;
    float partWidthCur;
    float oneTextureY;
    float uUsed;
    int colourPlace;
    int groundYUsed;
    int corner;
    int innerXNow;
    int oneGroundHeight;
    int groundWidthHeld;
    int chosenColoursNow[4];

    if (!IsMenuDrawing()) {
    } else {
        for (corner = 0; corner < 4; corner++) {
            colourPlace = corner * 3;
            SetWindowColour((WindowColour *)((int)chosenColoursNow + corner * 4), chosenWindowRed[colourPlace], chosenWindowGreen[colourPlace], chosenWindowBlue[colourPlace]);
        }
        if (rect->z > 16 && ReserveSpritePrimitives(2, windowFrameTexture)) {
            uUsed = 0.0f;
            oneTextureY = 0.75f;
            partWidthCur = 0.0625f;
            textureHeight = 0.03125f;
            myTopEdgeUpperLeft = windowFrameTexture->currentVertices;
            thisTopEdgeX0 = rect->x;
            myTopEdgeUpperLeft->x = (float)thisTopEdgeX0 + 8.0f;
            topEdgeY0Held = rect->y;
            myTopEdgeUpperLeft->y = (float)topEdgeY0Held;
            myTopEdgeUpperLeft->z = *(int *)&depth;
            myTopEdgeUpperLeft->rhw = 0x3f800000;
            myTopEdgeUpperLeft->colour = -0x7f000001;
            myTopEdgeUpperLeft->specular = -0x1000000;
            myTopEdgeUpperLeft->u = *(int *)&uUsed;
            myTopEdgeUpperLeft->v = *(int *)&oneTextureY;
            ownTopEdgeVertex1 = windowFrameTexture->currentVertices + 1;
            topEdgeX1Value = rect->x;
            ownTopEdgeVertex1->x = (float)topEdgeX1Value + 8.0f;
            topEdgeY1Now = rect->y;
            ownTopEdgeVertex1->y = (float)topEdgeY1Now + 8.0f;
            ownTopEdgeVertex1->z = *(int *)&depth;
            ownTopEdgeVertex1->rhw = 0x3f800000;
            ownTopEdgeVertex1->colour = -0x7f000001;
            ownTopEdgeVertex1->specular = -0x1000000;
            ownTopEdgeVertex1->u = *(int *)&uUsed;
            *(float *)&ownTopEdgeVertex1->v = oneTextureY + textureHeight;
            topEdgeCorner2 = windowFrameTexture->currentVertices + 2;
            curTopEdgeX2 = rect->x;
            topEdgeCorner2->x = (float)curTopEdgeX2 + 8.0f + (float)(topEdgeUpperRightWidth = rect->z) - 16.0f;
            theTopEdgeYOf2 = rect->y;
            topEdgeCorner2->y = (float)theTopEdgeYOf2;
            topEdgeCorner2->z = *(int *)&depth;
            topEdgeCorner2->rhw = 0x3f800000;
            topEdgeCorner2->colour = -0x7f000001;
            topEdgeCorner2->specular = -0x1000000;
            *(float *)&topEdgeCorner2->u = uUsed + partWidthCur;
            topEdgeCorner2->v = *(int *)&oneTextureY;
            curTopEdgeCorner3 = windowFrameTexture->currentVertices + 3;
            topEdgeX3Kept = rect->x;
            curTopEdgeCorner3->x = (float)topEdgeX3Kept + 8.0f + (float)(topEdgeLowerRightWidthValue = rect->z) - 16.0f;
            topEdgeY3Kept = rect->y;
            curTopEdgeCorner3->y = (float)topEdgeY3Kept + 8.0f;
            curTopEdgeCorner3->z = *(int *)&depth;
            curTopEdgeCorner3->rhw = 0x3f800000;
            curTopEdgeCorner3->colour = -0x7f000001;
            curTopEdgeCorner3->specular = -0x1000000;
            *(float *)&curTopEdgeCorner3->u = uUsed + partWidthCur;
            *(float *)&curTopEdgeCorner3->v = oneTextureY + textureHeight;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            uUsed = 0.125f;
            oneTextureY = 0.84375f;
            partWidthCur = 0.0625f;
            textureHeight = 0.03125f;
            bottomEdgeUpperLeft = windowFrameTexture->currentVertices;
            bottomEdgeUpperLeftX = rect->x;
            bottomEdgeUpperLeft->x = (float)bottomEdgeUpperLeftX + 8.0f;
            bottomEdgeY0Used = rect->y;
            bottomEdgeUpperLeft->y = (float)bottomEdgeY0Used + (float)(theBottomEdgeHeight0 = rect->height) - 8.0f;
            bottomEdgeUpperLeft->z = *(int *)&depth;
            bottomEdgeUpperLeft->rhw = 0x3f800000;
            bottomEdgeUpperLeft->colour = -0x7f000001;
            bottomEdgeUpperLeft->specular = -0x1000000;
            bottomEdgeUpperLeft->u = *(int *)&uUsed;
            bottomEdgeUpperLeft->v = *(int *)&oneTextureY;
            bottomEdgeLowerLeftRef = windowFrameTexture->currentVertices + 1;
            bottomEdgeX1Value = rect->x;
            bottomEdgeLowerLeftRef->x = (float)bottomEdgeX1Value + 8.0f;
            theBottomEdgeY1 = rect->y;
            bottomEdgeLowerLeftRef->y = (float)theBottomEdgeY1 + (float)(curBottomEdgeLowerLeftHeight = rect->height) - 8.0f + 8.0f;
            bottomEdgeLowerLeftRef->z = *(int *)&depth;
            bottomEdgeLowerLeftRef->rhw = 0x3f800000;
            bottomEdgeLowerLeftRef->colour = -0x7f000001;
            bottomEdgeLowerLeftRef->specular = -0x1000000;
            bottomEdgeLowerLeftRef->u = *(int *)&uUsed;
            *(float *)&bottomEdgeLowerLeftRef->v = oneTextureY + textureHeight;
            bottomEdgeUpperRight = windowFrameTexture->currentVertices + 2;
            bottomEdgeUpperRightX = rect->x;
            bottomEdgeUpperRight->x = (float)bottomEdgeUpperRightX + 8.0f + (float)(bottomEdgeWidthOf2 = rect->z) - 16.0f;
            bottomEdgeUpperRightYNow = rect->y;
            bottomEdgeUpperRight->y = (float)bottomEdgeUpperRightYNow + (float)(bottomEdgeHeight2Used = rect->height) - 8.0f;
            bottomEdgeUpperRight->z = *(int *)&depth;
            bottomEdgeUpperRight->rhw = 0x3f800000;
            bottomEdgeUpperRight->colour = -0x7f000001;
            bottomEdgeUpperRight->specular = -0x1000000;
            *(float *)&bottomEdgeUpperRight->u = uUsed + partWidthCur;
            bottomEdgeUpperRight->v = *(int *)&oneTextureY;
            bottomEdgeLowerRightNow = windowFrameTexture->currentVertices + 3;
            bottomEdgeXOf3Word = rect->x;
            bottomEdgeLowerRightNow->x = (float)bottomEdgeXOf3Word + 8.0f + (float)(bottomEdgeWidth3 = rect->z) - 16.0f;
            bottomEdgeYOf3 = rect->y;
            bottomEdgeLowerRightNow->y = (float)bottomEdgeYOf3 + (float)(thisBottomEdgeHeightOf3 = rect->height) - 8.0f + 8.0f;
            bottomEdgeLowerRightNow->z = *(int *)&depth;
            bottomEdgeLowerRightNow->rhw = 0x3f800000;
            bottomEdgeLowerRightNow->colour = -0x7f000001;
            bottomEdgeLowerRightNow->specular = -0x1000000;
            *(float *)&bottomEdgeLowerRightNow->u = uUsed + partWidthCur;
            *(float *)&bottomEdgeLowerRightNow->v = oneTextureY + textureHeight;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
        }
        if (rect->height > 16 && ReserveSpritePrimitives(2, windowFrameTexture)) {
            uUsed = 0.21875f;
            oneTextureY = 0.875f;
            partWidthCur = 0.03125f;
            textureHeight = 0.0625f;
            rightEdgeUpperLeftHeld = windowFrameTexture->currentVertices;
            myRightEdgeX0 = rect->x;
            rightEdgeUpperLeftHeld->x = (float)myRightEdgeX0 + (float)(rightEdgeUpperLeftWidth = rect->z) - 8.0f;
            theRightEdgeUpperLeftY = rect->y;
            rightEdgeUpperLeftHeld->y = (float)theRightEdgeUpperLeftY + 8.0f;
            rightEdgeUpperLeftHeld->z = *(int *)&depth;
            rightEdgeUpperLeftHeld->rhw = 0x3f800000;
            rightEdgeUpperLeftHeld->colour = -0x7f000001;
            rightEdgeUpperLeftHeld->specular = -0x1000000;
            rightEdgeUpperLeftHeld->u = *(int *)&uUsed;
            rightEdgeUpperLeftHeld->v = *(int *)&oneTextureY;
            rightEdgeLowerLeftNow = windowFrameTexture->currentVertices + 1;
            rightEdgeX1Used = rect->x;
            rightEdgeLowerLeftNow->x = (float)rightEdgeX1Used + (float)(thisRightEdgeWidth1 = rect->z) - 8.0f;
            rightEdgeY1 = rect->y;
            rightEdgeLowerLeftNow->y = (float)rightEdgeY1 + 8.0f + (float)(rightEdgeLowerLeftHeight = rect->height) - 16.0f;
            rightEdgeLowerLeftNow->z = *(int *)&depth;
            rightEdgeLowerLeftNow->rhw = 0x3f800000;
            rightEdgeLowerLeftNow->colour = -0x7f000001;
            rightEdgeLowerLeftNow->specular = -0x1000000;
            rightEdgeLowerLeftNow->u = *(int *)&uUsed;
            *(float *)&rightEdgeLowerLeftNow->v = oneTextureY + textureHeight;
            myRightEdgeCorner2 = windowFrameTexture->currentVertices + 2;
            rightEdgeXOf2 = rect->x;
            myRightEdgeCorner2->x = (float)rightEdgeXOf2 + (float)(rightEdgeUpperRightWidthNow = rect->z) - 8.0f + 8.0f;
            curRightEdgeYOf2 = rect->y;
            myRightEdgeCorner2->y = (float)curRightEdgeYOf2 + 8.0f;
            myRightEdgeCorner2->z = *(int *)&depth;
            myRightEdgeCorner2->rhw = 0x3f800000;
            myRightEdgeCorner2->colour = -0x7f000001;
            myRightEdgeCorner2->specular = -0x1000000;
            *(float *)&myRightEdgeCorner2->u = uUsed + partWidthCur;
            myRightEdgeCorner2->v = *(int *)&oneTextureY;
            rightEdgeLowerRightKept = windowFrameTexture->currentVertices + 3;
            theRightEdgeLowerRightX = rect->x;
            rightEdgeLowerRightKept->x = (float)theRightEdgeLowerRightX + (float)(curRightEdgeWidth3 = rect->z) - 8.0f + 8.0f;
            oneRightEdgeY3 = rect->y;
            rightEdgeLowerRightKept->y = (float)oneRightEdgeY3 + 8.0f + (float)(rightEdgeHeight3Kept = rect->height) - 16.0f;
            rightEdgeLowerRightKept->z = *(int *)&depth;
            rightEdgeLowerRightKept->rhw = 0x3f800000;
            rightEdgeLowerRightKept->colour = -0x7f000001;
            rightEdgeLowerRightKept->specular = -0x1000000;
            *(float *)&rightEdgeLowerRightKept->u = uUsed + partWidthCur;
            *(float *)&rightEdgeLowerRightKept->v = oneTextureY + textureHeight;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            uUsed = 0.0f;
            oneTextureY = 0.875f;
            partWidthCur = 0.03125f;
            textureHeight = 0.0625f;
            left_edge_corner0_here = windowFrameTexture->currentVertices;
            leftEdgeX0Now = rect->x;
            left_edge_corner0_here->x = (float)leftEdgeX0Now;
            leftEdgeUpperLeftY = rect->y;
            left_edge_corner0_here->y = (float)leftEdgeUpperLeftY + 8.0f;
            left_edge_corner0_here->z = *(int *)&depth;
            left_edge_corner0_here->rhw = 0x3f800000;
            left_edge_corner0_here->colour = -0x7f000001;
            left_edge_corner0_here->specular = -0x1000000;
            left_edge_corner0_here->u = *(int *)&uUsed;
            left_edge_corner0_here->v = *(int *)&oneTextureY;
            leftEdgeVertex1 = windowFrameTexture->currentVertices + 1;
            leftEdgeX1Kept = rect->x;
            leftEdgeVertex1->x = (float)leftEdgeX1Kept;
            leftEdgeY1 = rect->y;
            leftEdgeVertex1->y = (float)leftEdgeY1 + 8.0f + (float)(leftEdgeHeight1Value = rect->height) - 16.0f;
            leftEdgeVertex1->z = *(int *)&depth;
            leftEdgeVertex1->rhw = 0x3f800000;
            leftEdgeVertex1->colour = -0x7f000001;
            leftEdgeVertex1->specular = -0x1000000;
            leftEdgeVertex1->u = *(int *)&uUsed;
            *(float *)&leftEdgeVertex1->v = oneTextureY + textureHeight;
            leftEdgeUpperRight = windowFrameTexture->currentVertices + 2;
            leftEdgeX2Here = rect->x;
            leftEdgeUpperRight->x = (float)leftEdgeX2Here + 8.0f;
            leftEdgeY2 = rect->y;
            leftEdgeUpperRight->y = (float)leftEdgeY2 + 8.0f;
            leftEdgeUpperRight->z = *(int *)&depth;
            leftEdgeUpperRight->rhw = 0x3f800000;
            leftEdgeUpperRight->colour = -0x7f000001;
            leftEdgeUpperRight->specular = -0x1000000;
            *(float *)&leftEdgeUpperRight->u = uUsed + partWidthCur;
            leftEdgeUpperRight->v = *(int *)&oneTextureY;
            leftEdgeLowerRightHeld = windowFrameTexture->currentVertices + 3;
            curLeftEdgeXOf3 = rect->x;
            leftEdgeLowerRightHeld->x = (float)curLeftEdgeXOf3 + 8.0f;
            leftEdgeY3 = rect->y;
            leftEdgeLowerRightHeld->y = (float)leftEdgeY3 + 8.0f + (float)(ownLeftEdgeHeight3 = rect->height) - 16.0f;
            leftEdgeLowerRightHeld->z = *(int *)&depth;
            leftEdgeLowerRightHeld->rhw = 0x3f800000;
            leftEdgeLowerRightHeld->colour = -0x7f000001;
            leftEdgeLowerRightHeld->specular = -0x1000000;
            *(float *)&leftEdgeLowerRightHeld->u = uUsed + partWidthCur;
            *(float *)&leftEdgeLowerRightHeld->v = oneTextureY + textureHeight;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
        }
        if (ReserveSpritePrimitives(4, windowFrameTexture)) {
            textureHeight = 0.03125f;
            partWidthCur = textureHeight;
            uUsed = 0.0f;
            oneTextureY = 0.8125f;
            myUpperLeftPieceCorner0 = windowFrameTexture->currentVertices;
            thisUpperLeftPieceXOf0 = rect->x;
            myUpperLeftPieceCorner0->x = (float)thisUpperLeftPieceXOf0;
            upperLeftPieceYOf0 = rect->y;
            myUpperLeftPieceCorner0->y = (float)upperLeftPieceYOf0;
            myUpperLeftPieceCorner0->z = *(int *)&depth;
            myUpperLeftPieceCorner0->rhw = 0x3f800000;
            myUpperLeftPieceCorner0->colour = -0x7f000001;
            myUpperLeftPieceCorner0->specular = -0x1000000;
            myUpperLeftPieceCorner0->u = *(int *)&uUsed;
            myUpperLeftPieceCorner0->v = *(int *)&oneTextureY;
            upperLeftPieceLowerLeft = windowFrameTexture->currentVertices + 1;
            upperLeftPieceXOf1 = rect->x;
            upperLeftPieceLowerLeft->x = (float)upperLeftPieceXOf1;
            upperLeftPieceYOf1 = rect->y;
            upperLeftPieceLowerLeft->y = (float)upperLeftPieceYOf1 + 8.0f;
            upperLeftPieceLowerLeft->z = *(int *)&depth;
            upperLeftPieceLowerLeft->rhw = 0x3f800000;
            upperLeftPieceLowerLeft->colour = -0x7f000001;
            upperLeftPieceLowerLeft->specular = -0x1000000;
            upperLeftPieceLowerLeft->u = *(int *)&uUsed;
            *(float *)&upperLeftPieceLowerLeft->v = oneTextureY + textureHeight;
            curUpperLeftPieceUpperRight = windowFrameTexture->currentVertices + 2;
            upperLeftPieceX2 = rect->x;
            curUpperLeftPieceUpperRight->x = (float)upperLeftPieceX2 + 8.0f;
            upperLeftPieceYOf2 = rect->y;
            curUpperLeftPieceUpperRight->y = (float)upperLeftPieceYOf2;
            curUpperLeftPieceUpperRight->z = *(int *)&depth;
            curUpperLeftPieceUpperRight->rhw = 0x3f800000;
            curUpperLeftPieceUpperRight->colour = -0x7f000001;
            curUpperLeftPieceUpperRight->specular = -0x1000000;
            *(float *)&curUpperLeftPieceUpperRight->u = uUsed + partWidthCur;
            curUpperLeftPieceUpperRight->v = *(int *)&oneTextureY;
            upperLeftPieceLowerRight = windowFrameTexture->currentVertices + 3;
            upperLeftPieceXOf3 = rect->x;
            upperLeftPieceLowerRight->x = (float)upperLeftPieceXOf3 + 8.0f;
            upperLeftPieceYOf3 = rect->y;
            upperLeftPieceLowerRight->y = (float)upperLeftPieceYOf3 + 8.0f;
            upperLeftPieceLowerRight->z = *(int *)&depth;
            upperLeftPieceLowerRight->rhw = 0x3f800000;
            upperLeftPieceLowerRight->colour = -0x7f000001;
            upperLeftPieceLowerRight->specular = -0x1000000;
            *(float *)&upperLeftPieceLowerRight->u = uUsed + partWidthCur;
            *(float *)&upperLeftPieceLowerRight->v = oneTextureY + textureHeight;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            uUsed = 0.09375f;
            ownUpperRightPieceCorner0 = windowFrameTexture->currentVertices;
            upperRightPieceX0Value = rect->x;
            ownUpperRightPieceCorner0->x = (float)upperRightPieceX0Value + (float)(upperRightPieceWidth0 = rect->z) - 8.0f;
            ownUpperRightPieceYOf0 = rect->y;
            ownUpperRightPieceCorner0->y = (float)ownUpperRightPieceYOf0;
            ownUpperRightPieceCorner0->z = *(int *)&depth;
            ownUpperRightPieceCorner0->rhw = 0x3f800000;
            ownUpperRightPieceCorner0->colour = -0x7f000001;
            ownUpperRightPieceCorner0->specular = -0x1000000;
            ownUpperRightPieceCorner0->u = *(int *)&uUsed;
            ownUpperRightPieceCorner0->v = *(int *)&oneTextureY;
            upperRightPieceLowerLeftNow = windowFrameTexture->currentVertices + 1;
            upperRightPieceLowerLeftX = rect->x;
            upperRightPieceLowerLeftNow->x = (float)upperRightPieceLowerLeftX + (float)(upperRightPieceWidth1 = rect->z) - 8.0f;
            curUpperRightPieceLowerLeftY = rect->y;
            upperRightPieceLowerLeftNow->y = (float)curUpperRightPieceLowerLeftY + 8.0f;
            upperRightPieceLowerLeftNow->z = *(int *)&depth;
            upperRightPieceLowerLeftNow->rhw = 0x3f800000;
            upperRightPieceLowerLeftNow->colour = -0x7f000001;
            upperRightPieceLowerLeftNow->specular = -0x1000000;
            upperRightPieceLowerLeftNow->u = *(int *)&uUsed;
            *(float *)&upperRightPieceLowerLeftNow->v = oneTextureY + textureHeight;
            upperRightPieceVertex2 = windowFrameTexture->currentVertices + 2;
            upperRightPieceX2Kept = rect->x;
            upperRightPieceVertex2->x = (float)upperRightPieceX2Kept + (float)(upperRightPieceWidthOf2 = rect->z) - 8.0f + 8.0f;
            upperRightPieceY2 = rect->y;
            upperRightPieceVertex2->y = (float)upperRightPieceY2;
            upperRightPieceVertex2->z = *(int *)&depth;
            upperRightPieceVertex2->rhw = 0x3f800000;
            upperRightPieceVertex2->colour = -0x7f000001;
            upperRightPieceVertex2->specular = -0x1000000;
            *(float *)&upperRightPieceVertex2->u = uUsed + partWidthCur;
            upperRightPieceVertex2->v = *(int *)&oneTextureY;
            theUpperRightPieceLowerRight = windowFrameTexture->currentVertices + 3;
            curUpperRightPieceX3 = rect->x;
            theUpperRightPieceLowerRight->x = (float)curUpperRightPieceX3 + (float)(upperRightPieceWidthOf3 = rect->z) - 8.0f + 8.0f;
            upperRightPieceY3 = rect->y;
            theUpperRightPieceLowerRight->y = (float)upperRightPieceY3 + 8.0f;
            theUpperRightPieceLowerRight->z = *(int *)&depth;
            theUpperRightPieceLowerRight->rhw = 0x3f800000;
            theUpperRightPieceLowerRight->colour = -0x7f000001;
            theUpperRightPieceLowerRight->specular = -0x1000000;
            *(float *)&theUpperRightPieceLowerRight->u = uUsed + partWidthCur;
            *(float *)&theUpperRightPieceLowerRight->v = oneTextureY + textureHeight;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            uUsed = 0.125f;
            oneTextureY = 0.78125f;
            ownLowerLeftPieceCorner0 = windowFrameTexture->currentVertices;
            lowerLeftPieceX0 = rect->x;
            ownLowerLeftPieceCorner0->x = (float)lowerLeftPieceX0;
            lowerLeftPieceYOf0 = rect->y;
            ownLowerLeftPieceCorner0->y = (float)lowerLeftPieceYOf0 + (float)(lowerLeftPieceHeight0 = rect->height) - 8.0f;
            ownLowerLeftPieceCorner0->z = *(int *)&depth;
            ownLowerLeftPieceCorner0->rhw = 0x3f800000;
            ownLowerLeftPieceCorner0->colour = -0x7f000001;
            ownLowerLeftPieceCorner0->specular = -0x1000000;
            ownLowerLeftPieceCorner0->u = *(int *)&uUsed;
            ownLowerLeftPieceCorner0->v = *(int *)&oneTextureY;
            lowerLeftPieceLowerLeft = windowFrameTexture->currentVertices + 1;
            lowerLeftPieceXOf1 = rect->x;
            lowerLeftPieceLowerLeft->x = (float)lowerLeftPieceXOf1;
            myLowerLeftPieceY1 = rect->y;
            lowerLeftPieceLowerLeft->y = (float)myLowerLeftPieceY1 + (float)(lowerLeftPieceHeight1 = rect->height) - 8.0f + 8.0f;
            lowerLeftPieceLowerLeft->z = *(int *)&depth;
            lowerLeftPieceLowerLeft->rhw = 0x3f800000;
            lowerLeftPieceLowerLeft->colour = -0x7f000001;
            lowerLeftPieceLowerLeft->specular = -0x1000000;
            lowerLeftPieceLowerLeft->u = *(int *)&uUsed;
            *(float *)&lowerLeftPieceLowerLeft->v = oneTextureY + textureHeight;
            lowerLeftPieceUpperRight = windowFrameTexture->currentVertices + 2;
            lowerLeftPieceX2 = rect->x;
            lowerLeftPieceUpperRight->x = (float)lowerLeftPieceX2 + 8.0f;
            oneLowerLeftPieceY2 = rect->y;
            lowerLeftPieceUpperRight->y = (float)oneLowerLeftPieceY2 + (float)(lowerLeftPieceHeight2Value = rect->height) - 8.0f;
            lowerLeftPieceUpperRight->z = *(int *)&depth;
            lowerLeftPieceUpperRight->rhw = 0x3f800000;
            lowerLeftPieceUpperRight->colour = -0x7f000001;
            lowerLeftPieceUpperRight->specular = -0x1000000;
            *(float *)&lowerLeftPieceUpperRight->u = uUsed + partWidthCur;
            lowerLeftPieceUpperRight->v = *(int *)&oneTextureY;
            lowerLeftPieceLowerRight = windowFrameTexture->currentVertices + 3;
            lowerLeftPieceLowerRightXWord = rect->x;
            lowerLeftPieceLowerRight->x = (float)lowerLeftPieceLowerRightXWord + 8.0f;
            lowerLeftPieceY3Here = rect->y;
            lowerLeftPieceLowerRight->y = (float)lowerLeftPieceY3Here + (float)(theLowerLeftPieceHeight3 = rect->height) - 8.0f + 8.0f;
            lowerLeftPieceLowerRight->z = *(int *)&depth;
            lowerLeftPieceLowerRight->rhw = 0x3f800000;
            lowerLeftPieceLowerRight->colour = -0x7f000001;
            lowerLeftPieceLowerRight->specular = -0x1000000;
            *(float *)&lowerLeftPieceLowerRight->u = uUsed + partWidthCur;
            *(float *)&lowerLeftPieceLowerRight->v = oneTextureY + textureHeight;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            uUsed = 0.21875f;
            lowerRightPieceUpperLeft = windowFrameTexture->currentVertices;
            lowerRightPieceX0Value = rect->x;
            lowerRightPieceUpperLeft->x = (float)lowerRightPieceX0Value + (float)(lowerRightPieceWidthOf0Word = rect->z) - 8.0f;
            lowerRightPieceY0Val = rect->y;
            lowerRightPieceUpperLeft->y = (float)lowerRightPieceY0Val + (float)(lowerRightPieceHeightOf0 = rect->height) - 8.0f;
            lowerRightPieceUpperLeft->z = *(int *)&depth;
            lowerRightPieceUpperLeft->rhw = 0x3f800000;
            lowerRightPieceUpperLeft->colour = -0x7f000001;
            lowerRightPieceUpperLeft->specular = -0x1000000;
            lowerRightPieceUpperLeft->u = *(int *)&uUsed;
            lowerRightPieceUpperLeft->v = *(int *)&oneTextureY;
            ownLowerRightPieceVertex1 = windowFrameTexture->currentVertices + 1;
            theLowerRightPieceLowerLeftX = rect->x;
            ownLowerRightPieceVertex1->x = (float)theLowerRightPieceLowerLeftX + (float)(curLowerRightPieceWidthOf1 = rect->z) - 8.0f;
            curLowerRightPieceY1 = rect->y;
            ownLowerRightPieceVertex1->y = (float)curLowerRightPieceY1 + (float)(lowerRightPieceHeightOf1Here = rect->height) - 8.0f + 8.0f;
            ownLowerRightPieceVertex1->z = *(int *)&depth;
            ownLowerRightPieceVertex1->rhw = 0x3f800000;
            ownLowerRightPieceVertex1->colour = -0x7f000001;
            ownLowerRightPieceVertex1->specular = -0x1000000;
            ownLowerRightPieceVertex1->u = *(int *)&uUsed;
            *(float *)&ownLowerRightPieceVertex1->v = oneTextureY + textureHeight;
            lowerRightPieceUpperRightRef = windowFrameTexture->currentVertices + 2;
            myLowerRightPieceX2 = rect->x;
            lowerRightPieceUpperRightRef->x = (float)myLowerRightPieceX2 + (float)(lowerRightPieceUpperRightWidthUsed = rect->z) - 8.0f + 8.0f;
            lowerRightPieceYOf2 = rect->y;
            lowerRightPieceUpperRightRef->y = (float)lowerRightPieceYOf2 + (float)(ownLowerRightPieceHeight2 = rect->height) - 8.0f;
            lowerRightPieceUpperRightRef->z = *(int *)&depth;
            lowerRightPieceUpperRightRef->rhw = 0x3f800000;
            lowerRightPieceUpperRightRef->colour = -0x7f000001;
            lowerRightPieceUpperRightRef->specular = -0x1000000;
            *(float *)&lowerRightPieceUpperRightRef->u = uUsed + partWidthCur;
            lowerRightPieceUpperRightRef->v = *(int *)&oneTextureY;
            lowerRightPieceVertex3 = windowFrameTexture->currentVertices + 3;
            lowerRightPieceLowerRightXUsed = rect->x;
            lowerRightPieceVertex3->x = (float)lowerRightPieceLowerRightXUsed + (float)(lowerRightPieceWidthOf3Held = rect->z) - 8.0f + 8.0f;
            lowerRightPieceYOf3Here = rect->y;
            lowerRightPieceVertex3->y = (float)lowerRightPieceYOf3Here + (float)(thisLowerRightPieceHeightOf3 = rect->height) - 8.0f + 8.0f;
            lowerRightPieceVertex3->z = *(int *)&depth;
            lowerRightPieceVertex3->rhw = 0x3f800000;
            lowerRightPieceVertex3->colour = -0x7f000001;
            lowerRightPieceVertex3->specular = -0x1000000;
            *(float *)&lowerRightPieceVertex3->u = uUsed + partWidthCur;
            *(float *)&lowerRightPieceVertex3->v = oneTextureY + textureHeight;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
        }
        if (rect->z > 12 && rect->height > 12) {
            innerXNow = rect->x + 6;
            groundYUsed = rect->y + 6;
            groundWidthHeld = rect->z - 12;
            oneGroundHeight = rect->height - 12;
            if (windowSeeThrough) {
                if (ReserveSpritePrimitives(1, blendedShapes)) {
                    clearDepthStep = 1e-06f;
                    clearGroundCorner0 = blendedShapes->currentVertices;
                    clearGroundCorner0->x = (float)innerXNow;
                    clearGroundCorner0->y = (float)groundYUsed;
                    *(float *)&clearGroundCorner0->z = depth + clearDepthStep;
                    clearGroundCorner0->rhw = 0x3f800000;
                    clearGroundCorner0->colour = windowColours[0];
                    clearGroundCorner0->specular = -0x1000000;
                    clearGroundCorner1Held = blendedShapes->currentVertices + 1;
                    clearGroundCorner1Held->x = (float)innerXNow;
                    clearGroundCorner1Held->y = (float)groundYUsed + (float)oneGroundHeight;
                    *(float *)&clearGroundCorner1Held->z = depth + clearDepthStep;
                    clearGroundCorner1Held->rhw = 0x3f800000;
                    clearGroundCorner1Held->colour = windowColourLowerLeft;
                    clearGroundCorner1Held->specular = -0x1000000;
                    clearGroundCorner2Kept = blendedShapes->currentVertices + 2;
                    clearGroundCorner2Kept->x = (float)innerXNow + (float)groundWidthHeld;
                    clearGroundCorner2Kept->y = (float)groundYUsed;
                    *(float *)&clearGroundCorner2Kept->z = depth + clearDepthStep;
                    clearGroundCorner2Kept->rhw = 0x3f800000;
                    clearGroundCorner2Kept->colour = windowColourUpperRight;
                    clearGroundCorner2Kept->specular = -0x1000000;
                    oneClearGroundCorner3 = blendedShapes->currentVertices + 3;
                    oneClearGroundCorner3->x = (float)innerXNow + (float)groundWidthHeld;
                    oneClearGroundCorner3->y = (float)groundYUsed + (float)oneGroundHeight;
                    *(float *)&oneClearGroundCorner3->z = depth + clearDepthStep;
                    oneClearGroundCorner3->rhw = 0x3f800000;
                    oneClearGroundCorner3->colour = windowColourLowerRight;
                    oneClearGroundCorner3->specular = -0x1000000;
                    clearGroundsWaiting = 1;
                }
            } else {
                if (ReserveSpritePrimitives(1, opaqueShapes)) {
                    curSolidDepthStep = 1e-06f;
                    ownSolidGroundUpperLeft = opaqueShapes->currentVertices;
                    ownSolidGroundUpperLeft->x = (float)innerXNow;
                    ownSolidGroundUpperLeft->y = (float)groundYUsed;
                    *(float *)&ownSolidGroundUpperLeft->z = depth + curSolidDepthStep;
                    ownSolidGroundUpperLeft->rhw = 0x3f800000;
                    ownSolidGroundUpperLeft->colour = windowColours[0];
                    ownSolidGroundUpperLeft->specular = -0x1000000;
                    solidGroundLowerLeftHere = opaqueShapes->currentVertices + 1;
                    solidGroundLowerLeftHere->x = (float)innerXNow;
                    solidGroundLowerLeftHere->y = (float)groundYUsed + (float)oneGroundHeight;
                    *(float *)&solidGroundLowerLeftHere->z = depth + curSolidDepthStep;
                    solidGroundLowerLeftHere->rhw = 0x3f800000;
                    solidGroundLowerLeftHere->colour = windowColourLowerLeft;
                    solidGroundLowerLeftHere->specular = -0x1000000;
                    solidGroundUpperRightAt = opaqueShapes->currentVertices + 2;
                    solidGroundUpperRightAt->x = (float)innerXNow + (float)groundWidthHeld;
                    solidGroundUpperRightAt->y = (float)groundYUsed;
                    *(float *)&solidGroundUpperRightAt->z = depth + curSolidDepthStep;
                    solidGroundUpperRightAt->rhw = 0x3f800000;
                    solidGroundUpperRightAt->colour = windowColourUpperRight;
                    solidGroundUpperRightAt->specular = -0x1000000;
                    solidGroundLowerRightRef = opaqueShapes->currentVertices + 3;
                    solidGroundLowerRightRef->x = (float)innerXNow + (float)groundWidthHeld;
                    solidGroundLowerRightRef->y = (float)groundYUsed + (float)oneGroundHeight;
                    *(float *)&solidGroundLowerRightRef->z = depth + curSolidDepthStep;
                    solidGroundLowerRightRef->rhw = 0x3f800000;
                    solidGroundLowerRightRef->colour = windowColourLowerRight;
                    solidGroundLowerRightRef->specular = -0x1000000;
                }
                solidGroundsWaiting = 1;
            }
        }
    }
}

/* WHAT IT DOES: Draws the pointing hand on the 640 by 480 screen.
 * HOW: The hand is a picture of 48 by 26 pixels. Its shadow, 48 by 8 pixels and half
 *      transparent, lies 24 pixels below. Does nothing while the menu may not draw.
 * Entry: x, y, depth.
 * Exit: nothing. */
/* @implements 0x006E1578 ff7 DrawMenuHand */
void DrawMenuHand(int xArg, int yArg, int depth)
{
    ScreenVertex *shadowLowerRight;
    ScreenVertex *shadowUpperRight;
    ScreenVertex *shadowLowerLeft;
    ScreenVertex *shadowCorner0;
    ScreenVertex *handCorner3;
    ScreenVertex *handCorner2;
    ScreenVertex *handLowerLeft;
    ScreenVertex *handCorner0;
    float textureHeightHeld;
    float onePartWidth;
    float textureYNow;
    float oneTextureX;

    if (!IsMenuDrawing()) {
    } else {
        if (ReserveSpritePrimitives(1, windowTextureB)) {
            oneTextureX = 0.75f;
            textureYNow = 0.0625f;
            onePartWidth = 0.1875f;
            textureHeightHeld = 0.1015625f;
            handCorner0 = windowTextureB->currentVertices;
            handCorner0->x = (float)xArg;
            handCorner0->y = (float)yArg;
            handCorner0->z = depth;
            handCorner0->rhw = 0x3f800000;
            handCorner0->colour = -0x7f000001;
            handCorner0->specular = -0x1000000;
            handCorner0->u = *(int *)&oneTextureX;
            handCorner0->v = *(int *)&textureYNow;
            handLowerLeft = windowTextureB->currentVertices + 1;
            handLowerLeft->x = (float)xArg;
            handLowerLeft->y = (float)yArg + 26.0f;
            handLowerLeft->z = depth;
            handLowerLeft->rhw = 0x3f800000;
            handLowerLeft->colour = -0x7f000001;
            handLowerLeft->specular = -0x1000000;
            handLowerLeft->u = *(int *)&oneTextureX;
            *(float *)&handLowerLeft->v = textureYNow + textureHeightHeld;
            handCorner2 = windowTextureB->currentVertices + 2;
            handCorner2->x = (float)xArg + 48.0f;
            handCorner2->y = (float)yArg;
            handCorner2->z = depth;
            handCorner2->rhw = 0x3f800000;
            handCorner2->colour = -0x7f000001;
            handCorner2->specular = -0x1000000;
            *(float *)&handCorner2->u = oneTextureX + onePartWidth;
            handCorner2->v = *(int *)&textureYNow;
            handCorner3 = windowTextureB->currentVertices + 3;
            handCorner3->x = (float)xArg + 48.0f;
            handCorner3->y = (float)yArg + 26.0f;
            handCorner3->z = depth;
            handCorner3->rhw = 0x3f800000;
            handCorner3->colour = -0x7f000001;
            handCorner3->specular = -0x1000000;
            *(float *)&handCorner3->u = oneTextureX + onePartWidth;
            *(float *)&handCorner3->v = textureYNow + textureHeightHeld;
            *windowTextureB->currentPalette = 1;
            windowTextureB->lastPalette = 1;
        }
        if (ReserveSpritePrimitives(1, windowTextureAHalf)) {
            oneTextureX = 0.1875f;
            textureYNow = 0.59375f;
            onePartWidth = 0.1875f;
            textureHeightHeld = 0.03125f;
            shadowCorner0 = windowTextureAHalf->currentVertices;
            shadowCorner0->x = (float)xArg;
            shadowCorner0->y = (float)yArg + 24.0f;
            shadowCorner0->z = depth;
            shadowCorner0->rhw = 0x3f800000;
            shadowCorner0->colour = -0x7f000001;
            shadowCorner0->specular = -0x1000000;
            shadowCorner0->u = *(int *)&oneTextureX;
            shadowCorner0->v = *(int *)&textureYNow;
            shadowLowerLeft = windowTextureAHalf->currentVertices + 1;
            shadowLowerLeft->x = (float)xArg;
            shadowLowerLeft->y = (float)yArg + 24.0f + 8.0f;
            shadowLowerLeft->z = depth;
            shadowLowerLeft->rhw = 0x3f800000;
            shadowLowerLeft->colour = -0x7f000001;
            shadowLowerLeft->specular = -0x1000000;
            shadowLowerLeft->u = *(int *)&oneTextureX;
            *(float *)&shadowLowerLeft->v = textureYNow + textureHeightHeld;
            shadowUpperRight = windowTextureAHalf->currentVertices + 2;
            shadowUpperRight->x = (float)xArg + 48.0f;
            shadowUpperRight->y = (float)yArg + 24.0f;
            shadowUpperRight->z = depth;
            shadowUpperRight->rhw = 0x3f800000;
            shadowUpperRight->colour = -0x7f000001;
            shadowUpperRight->specular = -0x1000000;
            *(float *)&shadowUpperRight->u = oneTextureX + onePartWidth;
            shadowUpperRight->v = *(int *)&textureYNow;
            shadowLowerRight = windowTextureAHalf->currentVertices + 3;
            shadowLowerRight->x = (float)xArg + 48.0f;
            shadowLowerRight->y = (float)yArg + 24.0f + 8.0f;
            shadowLowerRight->z = depth;
            shadowLowerRight->rhw = 0x3f800000;
            shadowLowerRight->colour = -0x7f000001;
            shadowLowerRight->specular = -0x1000000;
            *(float *)&shadowLowerRight->u = oneTextureX + onePartWidth;
            *(float *)&shadowLowerRight->v = textureYNow + textureHeightHeld;
            *windowTextureAHalf->currentPalette = 1;
            windowTextureAHalf->lastPalette = 1;
            clearGroundsWaiting = 1;
        }
    }
}

/* WHAT IT DOES: Draws a time in seconds as minutes and seconds in a window, on the 640 by 480
 *      screen.
 * HOW: Draws the colon first, one of two pictures by the lowest bit of the time, so it blinks.
 *      Then takes the four digits with the divisors 600, 60, 10 and 1 and writes four vertices
 *      for each. The time stops at 5999 (99:59). While windowClockFades is set, the place it
 *      covers is given to DarkenFieldWindow.
 * Entry: x, y, the time in seconds.
 * Exit: nothing; the vertices are added to the list of the texture. */
/* @implements 0x006E1953 ff7 DrawFieldWindowClock */
void DrawFieldWindowClock(int xArg, int yArg, int seconds)
{
    int oneClockHeight;
    int clockWidth;
    ScreenVertex *thisDigitLowerRight;
    ScreenVertex *digitUpperRight;
    ScreenVertex *digitLowerLeft;
    ScreenVertex *digitCorner0;
    ScreenVertex *colonLowerRightPointer;
    ScreenVertex *colonUpperRightHere;
    ScreenVertex *colonLowerLeft;
    ScreenVertex *colonCorner0;
    float textureHeightHere;
    float textureWidth;
    int digit;
    float thisTextureY;
    float textureX;
    int clockYHere;
    int ownPlace;
    int curClockX;

    curClockX = xArg;
    clockYHere = yArg;
    if (ReserveSpritePrimitives(5, windowTextureB)) {
        textureX = seconds & 1 ? 0.3125f : 0.25f;
        thisTextureY = 0.625f;
        textureWidth = 0.0625f;
        textureHeightHere = 0.1640625f;
        colonCorner0 = windowTextureB->currentVertices;
        colonCorner0->x = (float)xArg + 64.0f;
        colonCorner0->y = (float)yArg;
        colonCorner0->z = 0x3749539c;
        colonCorner0->rhw = 0x3f800000;
        colonCorner0->colour = -0x7f000001;
        colonCorner0->specular = -0x1000000;
        colonCorner0->u = *(int *)&textureX;
        colonCorner0->v = *(int *)&thisTextureY;
        colonLowerLeft = windowTextureB->currentVertices + 1;
        colonLowerLeft->x = (float)xArg + 64.0f;
        colonLowerLeft->y = (float)yArg + 42.0f;
        colonLowerLeft->z = 0x3749539c;
        colonLowerLeft->rhw = 0x3f800000;
        colonLowerLeft->colour = -0x7f000001;
        colonLowerLeft->specular = -0x1000000;
        colonLowerLeft->u = *(int *)&textureX;
        *(float *)&colonLowerLeft->v = thisTextureY + textureHeightHere;
        colonUpperRightHere = windowTextureB->currentVertices + 2;
        colonUpperRightHere->x = (float)xArg + 64.0f + 16.0f;
        colonUpperRightHere->y = (float)yArg;
        colonUpperRightHere->z = 0x3749539c;
        colonUpperRightHere->rhw = 0x3f800000;
        colonUpperRightHere->colour = -0x7f000001;
        colonUpperRightHere->specular = -0x1000000;
        *(float *)&colonUpperRightHere->u = textureX + textureWidth;
        colonUpperRightHere->v = *(int *)&thisTextureY;
        colonLowerRightPointer = windowTextureB->currentVertices + 3;
        colonLowerRightPointer->x = (float)xArg + 64.0f + 16.0f;
        colonLowerRightPointer->y = (float)yArg + 42.0f;
        colonLowerRightPointer->z = 0x3749539c;
        colonLowerRightPointer->rhw = 0x3f800000;
        colonLowerRightPointer->colour = -0x7f000001;
        colonLowerRightPointer->specular = -0x1000000;
        *(float *)&colonLowerRightPointer->u = textureX + textureWidth;
        *(float *)&colonLowerRightPointer->v = thisTextureY + textureHeightHere;
        *windowTextureB->currentPalette = 12;
        windowTextureB->lastPalette = 12;
        *(int *)((char *)windowTextureB + 112) += windowTextureB->vertexBytes;
        windowTextureB->currentPalette++;
        if (seconds > 0x176f) {
            seconds = 0x176f;
        }
        for (ownPlace = 0; ownPlace < 4; ownPlace++) {
            digit = seconds / clockDivisors[ownPlace];
            textureX = (float)(digit % 5 * 32 + 96) * 0.00390625f;
            thisTextureY = digit > 4 ? 0.8125f : 0.625f;
            textureWidth = 0.125f;
            digitCorner0 = windowTextureB->currentVertices;
            digitCorner0->x = (float)xArg;
            digitCorner0->y = (float)yArg;
            digitCorner0->z = 0x3749539c;
            digitCorner0->rhw = 0x3f800000;
            digitCorner0->colour = -0x7f000001;
            digitCorner0->specular = -0x1000000;
            digitCorner0->u = *(int *)&textureX;
            digitCorner0->v = *(int *)&thisTextureY;
            digitLowerLeft = windowTextureB->currentVertices + 1;
            digitLowerLeft->x = (float)xArg;
            digitLowerLeft->y = (float)yArg + 42.0f;
            digitLowerLeft->z = 0x3749539c;
            digitLowerLeft->rhw = 0x3f800000;
            digitLowerLeft->colour = -0x7f000001;
            digitLowerLeft->specular = -0x1000000;
            digitLowerLeft->u = *(int *)&textureX;
            *(float *)&digitLowerLeft->v = thisTextureY + textureHeightHere;
            digitUpperRight = windowTextureB->currentVertices + 2;
            digitUpperRight->x = (float)xArg + 32.0f;
            digitUpperRight->y = (float)yArg;
            digitUpperRight->z = 0x3749539c;
            digitUpperRight->rhw = 0x3f800000;
            digitUpperRight->colour = -0x7f000001;
            digitUpperRight->specular = -0x1000000;
            *(float *)&digitUpperRight->u = textureX + textureWidth;
            digitUpperRight->v = *(int *)&thisTextureY;
            thisDigitLowerRight = windowTextureB->currentVertices + 3;
            thisDigitLowerRight->x = (float)xArg + 32.0f;
            thisDigitLowerRight->y = (float)yArg + 42.0f;
            thisDigitLowerRight->z = 0x3749539c;
            thisDigitLowerRight->rhw = 0x3f800000;
            thisDigitLowerRight->colour = -0x7f000001;
            thisDigitLowerRight->specular = -0x1000000;
            *(float *)&thisDigitLowerRight->u = textureX + textureWidth;
            *(float *)&thisDigitLowerRight->v = thisTextureY + textureHeightHere;
            *windowTextureB->currentPalette = 12;
            windowTextureB->lastPalette = 12;
            *(int *)((char *)windowTextureB + 112) += windowTextureB->vertexBytes;
            windowTextureB->currentPalette++;
            if (ownPlace == 1) {
                xArg += 16;
            }
            seconds %= clockDivisors[ownPlace];
            xArg += 32;
        }
    }
    if (windowClockFades) {
        clockWidth = 144;
        oneClockHeight = 42;
        DarkenFieldWindow(curClockX, clockYHere, clockWidth, oneClockHeight);
        windowCoversWaiting = 1;
    }
}

/* WHAT IT DOES: Draws a number of up to eight digits in a window, on the 640 by 480 screen.
 * HOW: Takes the digits from the left with a table of the powers of ten and draws those of the
 *      wanted count, zeros too, 32 pixels apart. Each is four vertices.
 * Entry: x, y, number, how many digits; the last parameter is not used.
 * Exit: nothing. */
/* @implements 0x006E1E54 ff7 DrawFieldWindowNumber */
void DrawFieldWindowNumber(int xArg, int yArg, int number, int digits, int option)
{
    ScreenVertex *thisDigitLowerRight;
    ScreenVertex *digitUpperRight;
    ScreenVertex *digitLowerLeft;
    ScreenVertex *thisDigitUpperLeft;
    float partHeight;
    float textureWidth;
    int digit;
    float thisTextureY;
    float textureX;
    int curPlace;

    for (curPlace = 0; curPlace < 8; curPlace++) {
        digit = number / windowPowersOfTen[curPlace];
        if (8 - curPlace <= digits) {
            if (ReserveSpritePrimitives(1, windowTextureB)) {
                textureX = (float)(digit % 5 * 32 + 96) * 0.00390625f;
                thisTextureY = digit > 4 ? 0.8125f : 0.625f;
                textureWidth = 0.125f;
                partHeight = 0.1640625f;
                thisDigitUpperLeft = windowTextureB->currentVertices;
                thisDigitUpperLeft->x = (float)xArg;
                thisDigitUpperLeft->y = (float)yArg;
                thisDigitUpperLeft->z = 0x3727c5ac;
                thisDigitUpperLeft->rhw = 0x3f800000;
                thisDigitUpperLeft->colour = -0x7f000001;
                thisDigitUpperLeft->specular = -0x1000000;
                thisDigitUpperLeft->u = *(int *)&textureX;
                thisDigitUpperLeft->v = *(int *)&thisTextureY;
                digitLowerLeft = windowTextureB->currentVertices + 1;
                digitLowerLeft->x = (float)xArg;
                digitLowerLeft->y = (float)yArg + 42.0f;
                digitLowerLeft->z = 0x3727c5ac;
                digitLowerLeft->rhw = 0x3f800000;
                digitLowerLeft->colour = -0x7f000001;
                digitLowerLeft->specular = -0x1000000;
                digitLowerLeft->u = *(int *)&textureX;
                *(float *)&digitLowerLeft->v = thisTextureY + partHeight;
                digitUpperRight = windowTextureB->currentVertices + 2;
                digitUpperRight->x = (float)xArg + 32.0f;
                digitUpperRight->y = (float)yArg;
                digitUpperRight->z = 0x3727c5ac;
                digitUpperRight->rhw = 0x3f800000;
                digitUpperRight->colour = -0x7f000001;
                digitUpperRight->specular = -0x1000000;
                *(float *)&digitUpperRight->u = textureX + textureWidth;
                digitUpperRight->v = *(int *)&thisTextureY;
                thisDigitLowerRight = windowTextureB->currentVertices + 3;
                thisDigitLowerRight->x = (float)xArg + 32.0f;
                thisDigitLowerRight->y = (float)yArg + 42.0f;
                thisDigitLowerRight->z = 0x3727c5ac;
                thisDigitLowerRight->rhw = 0x3f800000;
                thisDigitLowerRight->colour = -0x7f000001;
                thisDigitLowerRight->specular = -0x1000000;
                *(float *)&thisDigitLowerRight->u = textureX + textureWidth;
                *(float *)&thisDigitLowerRight->v = thisTextureY + partHeight;
                *windowTextureB->currentPalette = 12;
                windowTextureB->lastPalette = 12;
                *(int *)((char *)windowTextureB + 112) += windowTextureB->vertexBytes;
                windowTextureB->currentPalette++;
            }
            xArg += 32;
        }
        number %= windowPowersOfTen[curPlace];
    }
}

/* WHAT IT DOES: Draws the message windows of the field and the world map with text, clock or
 *      number and hand.
 * HOW: Goes through the windows from the last to the first and leaves out those whose state is
 *      0. Everything collected before is drawn, then the viewport is set to the part of the
 *      window that is open, so the text is cut there. In each window it draws the hand, the
 *      clock or number, the text and the frame; while the window opens or closes, the frame has
 *      its shown size about the same centre. The style decides: 1 no frame, 2 a see-through
 *      ground. The text gives back how many codes and lines it has, and whether the next line
 *      would pass the height; that y counts from the top of the screen, not of the window. When
 *      the windows are darkened, each but the one with the clock is covered. The code stands
 *      there twice; on the 640 by 480 screen all places and sizes are doubled. A height that is
 *      too large by mistake sets the width of the viewport in place of the height.
 * Entry: the windows, how many; the last parameter is not used.
 * Exit: always 0; the windows' textLength, lineCount and textPastEnd are set. */
/* @implements 0x006E20EC ff7 DrawFieldWindows */
int DrawFieldWindows(MessageWindow *windows, s16 windowCount, int buffer)
{
    s16 curLastLineY;
    int theViewWidth;
    s16 index;
    int viewY;
    int viewX;
    int viewHeight;
    int topY;
    int frameRect[2];

    allWindowsCollected = 0;
    menuDrawFlag = 1;
    windowDrawCount++;
    if (isLowResolution != 1) {
        for (index = windowCount - 1; index >= 0; index--) {
            if (!windows[index].state) {
                continue;
            }
            windowTextFixedWidth = 0;
            windowLineBreaks = 0;
            windowCodesRead = 0;
            windowTextLeft = windows[index].x * 2;
            topY = windows[index].y * 2 + fieldWindowOffsetY;
            FlushFieldWindows();
            viewX = windowTextLeft + windows[index].width - windows[index].shownWidth;
            viewY = topY + windows[index].height - windows[index].shownHeight;
            theViewWidth = windows[index].shownWidth * 2;
            viewHeight = windows[index].shownHeight * 2;
            if (viewX < 0) {
                viewX = 0;
            }
            if (viewY < 0) {
                viewY = 0;
            }
            if (theViewWidth > 639) {
                theViewWidth = 639;
            }
            if (viewHeight > 479) {
                theViewWidth = 479;
            }
            SetViewport(viewX, viewY, theViewWidth, viewHeight, GetGraphicsState());
            if (*(s8 *)&windows[index].cursorShown) {
                DrawMenuHand(windows[index].cursorX * 2 + windowTextLeft, windows[index].cursorY * 2 + topY, 0);
                windowSignsWaiting = 1;
            }
            switch (windows[index].extraKind) {
            case 1:
                DrawFieldWindowClock(windows[index].extraX * 2 + windowTextLeft, windows[index].extraY * 2 + topY, countdownTime);
                windowSignsWaiting = 1;
                break;
            case 2:
                DrawFieldWindowNumber(windows[index].extraX * 2 + windowTextLeft, windows[index].extraY * 2 + topY, windows[index].number, *(s8 *)&windows[index].numberDigits, windows[index].numberOption);
                windowSignsWaiting = 1;
            }
            windowStyleFour = windows[index].style & 4 ? 1 : 0;
            windowTextColour = 7;
            windowTextRunsColours = 0;
            windowTextBlinks = windowTextRunsColours;
            windowLettersLeft = windows[index].shownLength;
            curLastLineY = DrawFieldWindowText(windowTextLeft + 16, windows[index].textScroll * 2 + topY + 12, windows[index].width * 2 + (-6), (u8 *)windows[index].text, windowTextDepths[index]);
            if (curLastLineY + 32 > windows[index].height * 2 + (-6)) {
                windows[index].textPastEnd = 1;
            } else {
                windows[index].textPastEnd = 0;
            }
            if (windows[index].style & 2) {
                windowSeeThrough = 1;
            } else {
                windowSeeThrough = 0;
            }
            if (!(windows[index].style & 1)) {
                windowFramesWaiting = 1;
                if (windows[index].width != windows[index].shownWidth || windows[index].height != windows[index].shownHeight) {
                    SetMenuRect((MenuRects *)frameRect, windowTextLeft + windows[index].width - windows[index].shownWidth, topY + windows[index].height - windows[index].shownHeight, windows[index].shownWidth * 2, windows[index].shownHeight * 2);
                    ((int (*)(int, int))DrawFieldWindowFrame)((int)frameRect, windowTextDepths[index]);
                } else {
                    SetMenuRect((MenuRects *)frameRect, windowTextLeft, topY, windows[index].width * 2, windows[index].height * 2);
                    ((int (*)(int, int))DrawFieldWindowFrame)((int)frameRect, windowTextDepths[index]);
                }
            }
            windows[index].textLength = windowCodesRead;
            windows[index].lineCount = windowLineBreaks;
            windowSeeThrough = 0;
            if (fieldWindowsFade && windows[index].extraKind != 1) {
                DarkenFieldWindow(viewX, viewY, theViewWidth, viewHeight);
                windowCoversWaiting = 1;
            }
        }
    } else {
        for (index = windowCount - 1; index >= 0; index--) {
            if (!windows[index].state) {
                continue;
            }
            windowTextFixedWidth = 0;
            windowLineBreaks = 0;
            windowCodesRead = 0;
            windowTextLeft = windows[index].x;
            topY = windows[index].y + fieldWindowOffsetY;
            FlushFieldWindows();
            viewX = windowTextLeft + (windows[index].width >> 1) - (windows[index].shownWidth >> 1);
            viewY = topY + (windows[index].height >> 1) - (windows[index].shownHeight >> 1);
            theViewWidth = windows[index].shownWidth;
            viewHeight = windows[index].shownHeight;
            if (viewX < 0) {
                viewX = 0;
            }
            if (viewY < 0) {
                viewY = 0;
            }
            if (theViewWidth > 319) {
                theViewWidth = 319;
            }
            if (viewHeight > 239) {
                theViewWidth = 239;
            }
            SetViewport(viewX + menuOriginX, viewY + menuOriginY, theViewWidth, viewHeight, GetGraphicsState());
            if (*(s8 *)&windows[index].cursorShown) {
                DrawMenuHandLow(windows[index].cursorX + windowTextLeft, windows[index].cursorY + topY, 0);
                windowSignsWaiting = 1;
            }
            switch (windows[index].extraKind) {
            case 1:
                DrawFieldWindowClockLow(windows[index].extraX + windowTextLeft, windows[index].extraY + topY, countdownTime);
                windowSignsWaiting = 1;
                break;
            case 2:
                DrawFieldWindowNumberLow(windows[index].extraX + windowTextLeft, windows[index].extraY + topY, windows[index].number, *(s8 *)&windows[index].numberDigits, windows[index].numberOption);
                windowSignsWaiting = 1;
            }
            windowStyleFour = windows[index].style & 4 ? 1 : 0;
            windowTextColour = 7;
            windowTextRunsColours = 0;
            windowTextBlinks = windowTextRunsColours;
            windowLettersLeft = windows[index].shownLength;
            curLastLineY = DrawFieldWindowTextLow(windowTextLeft + 8, windows[index].textScroll + topY + 6, windows[index].width - 3, (u8 *)windows[index].text, windowTextDepths[index]);
            if (curLastLineY + 16 > windows[index].height - 3) {
                windows[index].textPastEnd = 1;
            } else {
                windows[index].textPastEnd = 0;
            }
            if (windows[index].style & 2) {
                windowSeeThrough = 1;
            } else {
                windowSeeThrough = 0;
            }
            if (!(windows[index].style & 1)) {
                windowFramesWaiting = 1;
                if (windows[index].width != windows[index].shownWidth || windows[index].height != windows[index].shownHeight) {
                    SetMenuRect((MenuRects *)frameRect, windowTextLeft + (windows[index].width >> 1) - (windows[index].shownWidth >> 1), topY + (windows[index].height >> 1) - (windows[index].shownHeight >> 1), windows[index].shownWidth, windows[index].shownHeight);
                    ((int (*)(int, int))DrawFieldWindowFrameLow)((int)frameRect, windowTextDepths[index]);
                } else {
                    SetMenuRect((MenuRects *)frameRect, windowTextLeft, topY, windows[index].width, windows[index].height);
                    ((int (*)(int, int))DrawFieldWindowFrameLow)((int)frameRect, windowTextDepths[index]);
                }
            }
            windows[index].textLength = windowCodesRead;
            windows[index].lineCount = windowLineBreaks;
            windowSeeThrough = 0;
            if (fieldWindowsFade && windows[index].extraKind != 1) {
                DarkenFieldWindow(viewX + menuOriginX, viewY + menuOriginY, theViewWidth, viewHeight);
                windowCoversWaiting = 1;
            }
        }
    }
    allWindowsCollected = 1;
    return 0;
}

/* WHAT IT DOES: Draws all that the message windows collected and empties the lists.
 * HOW: Each group of lists has a flag that says something is in it. The order is: solid
 *      grounds, see-through grounds with the shadows of the hand, letters, the parts of the
 *      window pictures, the dark covers. When covers were drawn, the darkening of the clock is
 *      switched off, and that of the windows too once all windows are through. On the 320 by
 *      240 screen the flag for frames is never cleared.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006E2C28 ff7 FlushFieldWindows */
void FlushFieldWindows(void)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    if (isLowResolution != 1) {
        if (solidGroundsWaiting) {
            StartDrawPass(0, graphics);
            SetRenderFeature(2, 0, graphics);
            DrawSpriteBlocks(opaqueShapes, graphics);
            ForgetSpriteBlocks(opaqueShapes);
            solidGroundsWaiting = 0;
        }
        if (clearGroundsWaiting) {
            StartDrawPass(1, graphics);
            SetRenderFeature(2, 0, graphics);
            DrawSpriteBlocks(blendedShapes, graphics);
            DrawSpriteBlocks(windowTextureAHalf, graphics);
            ForgetSpriteBlocks(windowTextureAHalf);
            ForgetSpriteBlocks(blendedShapes);
            clearGroundsWaiting = 0;
        }
        StartDrawPass(0, graphics);
        SetRenderFeature(2, 0, graphics);
        if (windowLettersWaiting) {
            DrawSpriteBlocks((DrawingList *)fontTextureA, graphics);
            DrawSpriteBlocks((DrawingList *)fontTextureB, graphics);
            ForgetSpriteBlocks((DrawingList *)fontTextureA);
            ForgetSpriteBlocks((DrawingList *)fontTextureB);
            windowLettersWaiting = 0;
        }
        if (windowSignsWaiting || windowFramesWaiting) {
            DrawSpriteBlocks((DrawingList *)windowTextureA, graphics);
            DrawSpriteBlocks(windowTextureB, graphics);
            DrawSpriteBlocks((DrawingList *)windowTextureC, graphics);
            DrawSpriteBlocks(windowFrameTexture, graphics);
            DrawSpriteBlocks(windowTextureD, graphics);
            ForgetSpriteBlocks((DrawingList *)windowTextureA);
            ForgetSpriteBlocks(windowTextureB);
            ForgetSpriteBlocks((DrawingList *)windowTextureC);
            ForgetSpriteBlocks(windowTextureD);
            ForgetSpriteBlocks(windowFrameTexture);
            windowFramesWaiting = 0;
            windowSignsWaiting = windowFramesWaiting;
        }
        if (windowCoversWaiting) {
            StartDrawPass(1, graphics);
            SetRenderFeature(2, 0, graphics);
            DrawSpriteBlocks(fadeBoxes, graphics);
            ForgetSpriteBlocks(fadeBoxes);
            windowClockFades = 0;
            windowCoversWaiting = windowClockFades;
            if (allWindowsCollected) {
                fieldWindowsFade = 0;
            }
        }
    } else {
        if (solidGroundsWaiting) {
            DrawSpriteBlocks(opaqueShapes, graphics);
            ForgetSpriteBlocks(opaqueShapes);
            solidGroundsWaiting = 0;
        }
        if (clearGroundsWaiting) {
            StartDrawPass(1, graphics);
            SetRenderFeature(2, 0, graphics);
            DrawSpriteBlocks(blendedShapes, graphics);
            DrawSpriteBlocks(windowTextureLowHalf, graphics);
            ForgetSpriteBlocks(windowTextureLowHalf);
            ForgetSpriteBlocks(blendedShapes);
            clearGroundsWaiting = 0;
        }
        StartDrawPass(0, graphics);
        SetRenderFeature(2, 0, graphics);
        if (windowLettersWaiting) {
            DrawSpriteBlocks(fontTextureLow, graphics);
            ForgetSpriteBlocks(fontTextureLow);
            windowLettersWaiting = 0;
        }
        if (windowSignsWaiting || windowFramesWaiting) {
            DrawSpriteBlocks(windowTextureLow, graphics);
            DrawSpriteBlocks(windowFrameTexture, graphics);
            ForgetSpriteBlocks(windowTextureLow);
            ForgetSpriteBlocks(windowFrameTexture);
            windowSignsWaiting = 0;
        }
        if (windowCoversWaiting) {
            StartDrawPass(1, graphics);
            SetRenderFeature(2, 0, graphics);
            DrawSpriteBlocks(fadeBoxes, graphics);
            ForgetSpriteBlocks(fadeBoxes);
            windowClockFades = 0;
            windowCoversWaiting = windowClockFades;
            if (allWindowsCollected) {
                fieldWindowsFade = 0;
            }
        }
    }
}

/* WHAT IT DOES: Draws the portrait of one party member on the 320 by 240 screen.
 * HOW: Draws one picture of 40 by 48 pixels from the upper left part of the member's portrait,
 *      which takes 0.625 of its width and 0.75 of its height. Does nothing while the menu may
 *      not draw.
 * Entry: x, y, party place, depth.
 * Exit: nothing. */
/* @implements 0x006E308E ff7 DrawPartyPortraitLow */
void DrawPartyPortraitLow(int xArg, int yArg, int member, int depth)
{
    ScreenVertex *portraitVertex3Cur;
    ScreenVertex *portraitVertex2;
    ScreenVertex *portraitLowerLeft;
    ScreenVertex *portraitUpperLeft;
    float partHeight;
    float textureWidth;
    float textureY;
    float textureX;

    if (!IsMenuDrawing()) {
    } else {
        xArg += menuOriginX;
        yArg += menuOriginY;
        if (ReserveSpritePrimitives(1, (DrawingList *)partyPortraits[member])) {
            textureY = 0.0f;
            textureX = textureY;
            textureWidth = 0.625f;
            partHeight = 0.75f;
            portraitUpperLeft = (ScreenVertex *)*(int *)((char *)partyPortraits[member] + 112);
            portraitUpperLeft->x = (float)xArg;
            portraitUpperLeft->y = (float)yArg;
            portraitUpperLeft->z = depth;
            portraitUpperLeft->rhw = 0x3f800000;
            portraitUpperLeft->colour = -0x7f000001;
            portraitUpperLeft->specular = -0x1000000;
            portraitUpperLeft->u = *(int *)&textureX;
            portraitUpperLeft->v = *(int *)&textureY;
            portraitLowerLeft = (ScreenVertex *)(*(int *)((char *)partyPortraits[member] + 112) + 32);
            portraitLowerLeft->x = (float)xArg;
            portraitLowerLeft->y = (float)yArg + 48.0f;
            portraitLowerLeft->z = depth;
            portraitLowerLeft->rhw = 0x3f800000;
            portraitLowerLeft->colour = -0x7f000001;
            portraitLowerLeft->specular = -0x1000000;
            portraitLowerLeft->u = *(int *)&textureX;
            *(float *)&portraitLowerLeft->v = textureY + partHeight;
            portraitVertex2 = (ScreenVertex *)(*(int *)((char *)partyPortraits[member] + 112) + 64);
            portraitVertex2->x = (float)xArg + 40.0f;
            portraitVertex2->y = (float)yArg;
            portraitVertex2->z = depth;
            portraitVertex2->rhw = 0x3f800000;
            portraitVertex2->colour = -0x7f000001;
            portraitVertex2->specular = -0x1000000;
            *(float *)&portraitVertex2->u = textureX + textureWidth;
            portraitVertex2->v = *(int *)&textureY;
            portraitVertex3Cur = (ScreenVertex *)(*(int *)((char *)partyPortraits[member] + 112) + 96);
            portraitVertex3Cur->x = (float)xArg + 40.0f;
            portraitVertex3Cur->y = (float)yArg + 48.0f;
            portraitVertex3Cur->z = depth;
            portraitVertex3Cur->rhw = 0x3f800000;
            portraitVertex3Cur->colour = -0x7f000001;
            portraitVertex3Cur->specular = -0x1000000;
            *(float *)&portraitVertex3Cur->u = textureX + textureWidth;
            *(float *)&portraitVertex3Cur->v = textureY + partHeight;
            *(u8 *)*(int *)((char *)partyPortraits[member] + 120) = 0;
            *(int *)((char *)partyPortraits[member] + 124) = 0;
        }
    }
}

/* WHAT IT DOES: Draws the portrait of any character at a given size on the 320 by 240 screen.
 * HOW: Character 9 is shown with portrait 8. The part of the picture is 0.625 of its width and
 *      0.75 of its height. Does nothing while the menu may not draw.
 * Entry: x, y, width, height, character, depth.
 * Exit: nothing. */
/* @implements 0x006E32AC ff7 DrawCharacterPortraitLow */
void DrawCharacterPortraitLow(int xArg, int yArg, int width, int height, int character, int depth)
{
    ScreenVertex *portraitVertex3Cur;
    ScreenVertex *portraitVertex2;
    ScreenVertex *portraitLowerLeft;
    ScreenVertex *portraitUpperLeft;
    float partHeight;
    float textureWidth;
    float textureY;
    float textureX;

    if (!IsMenuDrawing()) {
    } else {
        if (character == 9) {
            character = 8;
        }
        xArg += menuOriginX;
        yArg += menuOriginY;
        if (ReserveSpritePrimitives(1, (DrawingList *)characterPortraits[character])) {
            textureY = 0.0f;
            textureX = textureY;
            textureWidth = 0.625f;
            partHeight = 0.75f;
            portraitUpperLeft = (ScreenVertex *)*(int *)((char *)characterPortraits[character] + 112);
            portraitUpperLeft->x = (float)xArg;
            portraitUpperLeft->y = (float)yArg;
            portraitUpperLeft->z = depth;
            portraitUpperLeft->rhw = 0x3f800000;
            portraitUpperLeft->colour = -0x7f000001;
            portraitUpperLeft->specular = -0x1000000;
            portraitUpperLeft->u = *(int *)&textureX;
            portraitUpperLeft->v = *(int *)&textureY;
            portraitLowerLeft = (ScreenVertex *)(*(int *)((char *)characterPortraits[character] + 112) + 32);
            portraitLowerLeft->x = (float)xArg;
            portraitLowerLeft->y = (float)yArg + (float)height;
            portraitLowerLeft->z = depth;
            portraitLowerLeft->rhw = 0x3f800000;
            portraitLowerLeft->colour = -0x7f000001;
            portraitLowerLeft->specular = -0x1000000;
            portraitLowerLeft->u = *(int *)&textureX;
            *(float *)&portraitLowerLeft->v = textureY + partHeight;
            portraitVertex2 = (ScreenVertex *)(*(int *)((char *)characterPortraits[character] + 112) + 64);
            portraitVertex2->x = (float)xArg + (float)width;
            portraitVertex2->y = (float)yArg;
            portraitVertex2->z = depth;
            portraitVertex2->rhw = 0x3f800000;
            portraitVertex2->colour = -0x7f000001;
            portraitVertex2->specular = -0x1000000;
            *(float *)&portraitVertex2->u = textureX + textureWidth;
            portraitVertex2->v = *(int *)&textureY;
            portraitVertex3Cur = (ScreenVertex *)(*(int *)((char *)characterPortraits[character] + 112) + 96);
            portraitVertex3Cur->x = (float)xArg + (float)width;
            portraitVertex3Cur->y = (float)yArg + (float)height;
            portraitVertex3Cur->z = depth;
            portraitVertex3Cur->rhw = 0x3f800000;
            portraitVertex3Cur->colour = -0x7f000001;
            portraitVertex3Cur->specular = -0x1000000;
            *(float *)&portraitVertex3Cur->u = textureX + textureWidth;
            *(float *)&portraitVertex3Cur->v = textureY + partHeight;
            *(u8 *)*(int *)((char *)characterPortraits[character] + 120) = 0;
            *(int *)((char *)characterPortraits[character] + 124) = 0;
        }
    }
}

/* WHAT IT DOES: Draws the text of a window on the 320 by 240 screen, letter by letter.
 * HOW: Goes through the codes of the text, 1024 at most: 231 is a new line, 232, 233 and 255
 *      end it, 246 to 249 are pictures of 16 pixels, 250 to 254 take the next letter from
 *      another part of the font. After 254 the codes from 210 on are orders: a colour, or one
 *      of three switches (blinking, running colours, letters of equal width). A letter that
 *      does not fit starts a new line. Each letter is four vertices. Letters are 12 pixels
 *      high, lines 16 apart, and the whole font is one picture.
 * Entry: x, y, width, the text, depth.
 * Exit: the y of the last line; windowCodesRead counts the codes, windowLettersLeft the letters
 *        still to show. */
/* @implements 0x006E34CB ff7 DrawFieldWindowTextLow */
s16 DrawFieldWindowTextLow(s16 xArg, s16 yArg, s16 width, u8 *text, int depth)
{
    ScreenVertex *letterLowerRightAt;
    ScreenVertex *myLetterCorner2;
    ScreenVertex *letterLowerLeft;
    ScreenVertex *letterUpperLeft;
    ScreenVertex *signCorner3;
    ScreenVertex *mySignUpperRight;
    ScreenVertex *thisSignCorner1;
    ScreenVertex *theSignUpperLeft;
    s16 oneHiddenStep;
    s16 code;
    float partHeight;
    float textureWidth;
    s16 letterKept;
    float textureY;
    s16 theColour;
    s16 pageShift;
    float textureX;
    s16 count;
    s16 widthStart;
    s16 thisFontY;
    u16 letterNumberKept;
    s16 curFontX;

    xArg += menuOriginX;
    yArg += menuOriginY;
    letterNumberKept = 0;
    for (count = 0; count < 0x400; count++, letterNumberKept++) {
        code = *text;
        if (!windowLettersLeft || (*text == 255 || (*text == 232 || *text == 233))) {
            break;
        }
        if (*text == 231) {
            xArg = windowTextLeft + menuOriginX + 8;
            yArg += 16;
            text++;
            windowLineBreaks++;
            windowCodesRead++;
            continue;
        }
        oneHiddenStep = 0;
        pageShift = oneHiddenStep;
        switch ((u32)*text) {
        case 250:
            windowCodesRead++;
            text++;
            thisFontY = 132;
            widthStart = 231;
            break;
        case 251:
            windowCodesRead++;
            text++;
            thisFontY = 0;
            oneHiddenStep = 16;
            widthStart = 441;
            break;
        case 252:
            windowCodesRead++;
            text++;
            thisFontY = 132;
            oneHiddenStep = 16;
            widthStart = 672;
            break;
        case 253:
            windowCodesRead++;
            text++;
            thisFontY = 132;
            widthStart = 882;
            pageShift = 0xffc0;
            break;
        case 254:
            text++;
            windowCodesRead++;
            if (*text < 210) {
                thisFontY = 132;
                oneHiddenStep = 16;
                widthStart = 0x444;
                pageShift = 0xffc0;
            } else {
                windowCodesRead++;
                if (*text < 218) {
                    windowTextColour = *text - 210;
                    text++;
                    continue;
                }
                if (*text == 218) {
                    windowTextBlinks ^= 1;
                    text++;
                    continue;
                }
                if (*text == 219) {
                    windowTextRunsColours ^= 1;
                    text++;
                    continue;
                }
                if (*text == 233) {
                    windowTextFixedWidth ^= 1;
                    text++;
                    continue;
                }
            }
            break;
        default:
            if (*text >= 246 && *text <= 249) {
                switch ((u32)(*text - 246)) {
                case 0:
                    curFontX = 96;
                    thisFontY = 64;
                    break;
                case 1:
                    curFontX = 144;
                    thisFontY = 64;
                    break;
                case 2:
                    curFontX = 128;
                    thisFontY = 64;
                    break;
                case 3:
                    curFontX = 112;
                    thisFontY = 64;
                }
                if (ReserveSpritePrimitives(1, windowTextureLow)) {
                    textureX = (float)curFontX * 0.00390625f;
                    textureY = (float)thisFontY * 0.00390625f;
                    textureWidth = 0.0625f;
                    partHeight = 0.0625f;
                    theSignUpperLeft = windowTextureLow->currentVertices;
                    theSignUpperLeft->x = (float)xArg;
                    theSignUpperLeft->y = (float)yArg - 2.0f;
                    theSignUpperLeft->z = depth;
                    theSignUpperLeft->rhw = 0x3f800000;
                    theSignUpperLeft->colour = -0x7f000001;
                    theSignUpperLeft->specular = -0x1000000;
                    theSignUpperLeft->u = *(int *)&textureX;
                    theSignUpperLeft->v = *(int *)&textureY;
                    thisSignCorner1 = windowTextureLow->currentVertices + 1;
                    thisSignCorner1->x = (float)xArg;
                    thisSignCorner1->y = (float)yArg - 2.0f + 16.0f;
                    thisSignCorner1->z = depth;
                    thisSignCorner1->rhw = 0x3f800000;
                    thisSignCorner1->colour = -0x7f000001;
                    thisSignCorner1->specular = -0x1000000;
                    thisSignCorner1->u = *(int *)&textureX;
                    *(float *)&thisSignCorner1->v = textureY + partHeight;
                    mySignUpperRight = windowTextureLow->currentVertices + 2;
                    mySignUpperRight->x = (float)xArg + 16.0f;
                    mySignUpperRight->y = (float)yArg - 2.0f;
                    mySignUpperRight->z = depth;
                    mySignUpperRight->rhw = 0x3f800000;
                    mySignUpperRight->colour = -0x7f000001;
                    mySignUpperRight->specular = -0x1000000;
                    *(float *)&mySignUpperRight->u = textureX + textureWidth;
                    mySignUpperRight->v = *(int *)&textureY;
                    signCorner3 = windowTextureLow->currentVertices + 3;
                    signCorner3->x = (float)xArg + 16.0f;
                    signCorner3->y = (float)yArg - 2.0f + 16.0f;
                    signCorner3->z = depth;
                    signCorner3->rhw = 0x3f800000;
                    signCorner3->colour = -0x7f000001;
                    signCorner3->specular = -0x1000000;
                    *(float *)&signCorner3->u = textureX + textureWidth;
                    *(float *)&signCorner3->v = textureY + partHeight;
                    *windowTextureLow->currentPalette = 10;
                    windowTextureLow->lastPalette = 10;
                }
                windowSignsWaiting = 1;
                text++;
                windowLettersLeft--;
                windowCodesRead++;
                xArg += 16;
                continue;
            }
            widthStart = 0;
            thisFontY = 0;
        }
        if (!windowTextBlinks && !windowTextRunsColours) {
            theColour = windowTextColour;
        } else if (windowTextRunsColours) {
            theColour = (windowDrawCount >> 2) - letterNumberKept & 7;
        } else if (windowDrawCount >> 2 & 1) {
            theColour = windowTextColour;
        } else {
            if (!windowTextColour) {
                xArg += oneHiddenStep;
                continue;
            }
            theColour = 0;
        }
        letterKept = *text;
        curFontX = letterKept % 21 * 12;
        thisFontY += letterKept / 21 * 12;
        if (xArg - windowTextLeft - menuOriginX + (letterWidths[letterKept + widthStart] >> 5) + (letterWidths[letterKept + widthStart] & 0x1f) > width) {
            xArg = windowTextLeft + menuOriginX + 8;
            yArg += 16;
            windowLineBreaks++;
        }
        if (!windowTextFixedWidth) {
            xArg += letterWidths[letterKept + widthStart] >> 5;
        }
        if (ReserveSpritePrimitives(1, fontTextureLow)) {
            textureX = (float)curFontX * 0.00390625f;
            textureY = (float)thisFontY * 0.00390625f;
            partHeight = 0.046875f;
            textureWidth = partHeight;
            letterUpperLeft = fontTextureLow->currentVertices;
            letterUpperLeft->x = (float)xArg;
            letterUpperLeft->y = (float)yArg;
            letterUpperLeft->z = depth;
            letterUpperLeft->rhw = 0x3f800000;
            letterUpperLeft->colour = -0x7f000001;
            letterUpperLeft->specular = -0x1000000;
            letterUpperLeft->u = *(int *)&textureX;
            letterUpperLeft->v = *(int *)&textureY;
            letterLowerLeft = fontTextureLow->currentVertices + 1;
            letterLowerLeft->x = (float)xArg;
            letterLowerLeft->y = (float)yArg + 12.0f;
            letterLowerLeft->z = depth;
            letterLowerLeft->rhw = 0x3f800000;
            letterLowerLeft->colour = -0x7f000001;
            letterLowerLeft->specular = -0x1000000;
            letterLowerLeft->u = *(int *)&textureX;
            *(float *)&letterLowerLeft->v = textureY + partHeight;
            myLetterCorner2 = fontTextureLow->currentVertices + 2;
            myLetterCorner2->x = (float)xArg + 12.0f;
            myLetterCorner2->y = (float)yArg;
            myLetterCorner2->z = depth;
            myLetterCorner2->rhw = 0x3f800000;
            myLetterCorner2->colour = -0x7f000001;
            myLetterCorner2->specular = -0x1000000;
            *(float *)&myLetterCorner2->u = textureX + textureWidth;
            myLetterCorner2->v = *(int *)&textureY;
            letterLowerRightAt = fontTextureLow->currentVertices + 3;
            letterLowerRightAt->x = (float)xArg + 12.0f;
            letterLowerRightAt->y = (float)yArg + 12.0f;
            letterLowerRightAt->z = depth;
            letterLowerRightAt->rhw = 0x3f800000;
            letterLowerRightAt->colour = -0x7f000001;
            letterLowerRightAt->specular = -0x1000000;
            *(float *)&letterLowerRightAt->u = textureX + textureWidth;
            *(float *)&letterLowerRightAt->v = textureY + partHeight;
            *fontTextureLow->currentPalette = theColour * 2;
            fontTextureLow->lastPalette = theColour * 2;
            windowLettersWaiting = 1;
        }
        if (!windowTextFixedWidth) {
            xArg += letterWidths[letterKept + widthStart] & 0x1f;
        } else {
            xArg += 13;
        }
        windowLettersLeft--;
        text++;
        windowCodesRead++;
    }
    return yArg;
}

/* WHAT IT DOES: Draws a line one pixel high between two x positions on the 320 by 240 screen,
 *      as under the letters of a name.
 * HOW: Moves the line by the origin of the menu picture and adds a rectangle in one colour to
 *      plainBoxes, unless the menu may not draw.
 * Entry: left x, right x, y, colour.
 * Exit: nothing. */
/* @implements 0x006E3F2F ff7 DrawNameUnderlineLow */
void DrawNameUnderlineLow(int left, int right, int y, int colour)
{
    if (!IsMenuDrawing()) {
    } else {
        left += menuOriginX;
        right += menuOriginX;
        y += menuOriginY;
        AddPlainRect(left, y, right - left, 1, colour, 0, 0, (DrawingList *)plainBoxes);
    }
}

/* WHAT IT DOES: Fills a rectangle with one colour on the 320 by 240 screen.
 * HOW: Moves it by the origin of the menu picture and adds it to plainBoxes, unless the menu
 *      may not draw. Nothing in the program calls it; the 320 by 240 screens use FillMenuRect.
 * Entry: the rectangle, colour, depth.
 * Exit: nothing. */
/* @implements 0x006E3F8A ff7 FillMenuRectLow */
void FillMenuRectLow(PsxShortVector *rect, int colour, int depth)
{
    if (!IsMenuDrawing()) {
    } else {
        AddPlainRect(rect->x + menuOriginX, rect->y + menuOriginY, rect->z, rect->height, colour, 0, depth, (DrawingList *)plainBoxes);
    }
}

/* WHAT IT DOES: Draws a window with its frame and shaded background on the 320 by 240 screen.
 * HOW: The frame is eight pieces of the window picture, 4 pixels thick: upper and lower edge
 *      when the window is wider than 8, right and left edge when it is higher than 8, then the
 *      four corners. Edges are stretched. The ground starts 3 pixels inside, lies 0.01 deeper
 *      and has a window colour at each corner. It goes to blendedShapes while windowSeeThrough
 *      is set, else to opaqueShapes. All is moved by the origin of the menu picture. Does
 *      nothing while the menu may not draw.
 * Entry: the rectangle, depth.
 * Exit: nothing. */
/* @implements 0x006E3FDD ff7 DrawMenuWindowLow */
void DrawMenuWindowLow(MenuRects *rect, float depth)
{
    int thisLowerRightPieceHeightOf3;
    int lowerRightPieceWidthOf3Held;
    int ownLowerRightPieceHeight2;
    int lowerRightPieceUpperRightWidthUsed;
    int lowerRightPieceHeightOf1Here;
    int curLowerRightPieceWidthOf1;
    int lowerRightPieceHeightOf0;
    int ownLowerRightPieceWidthOf0;
    int lowerLeftPieceLowerRightHeight;
    int lower_left_piece_height_of2;
    int lowerLeftPieceLowerLeftHeight;
    int lowerLeftPieceHeight0;
    int upperRightPieceWidth3;
    int upperRightPieceWidth2Word;
    int myUpperRightPieceWidth1;
    int upperRightPieceWidthOf0;
    int thisLeftEdgeHeight3;
    int curLeftEdgeHeight1;
    int rightEdgeHeightOf3;
    int right_edge_lower_right_width;
    int rightEdgeWidth2;
    int rightEdgeHeight1Value;
    int oneRightEdgeWidth1;
    int rightEdgeWidthOf0;
    int bottomEdgeHeightOf3;
    int theBottomEdgeWidth3;
    int bottomEdgeHeight2;
    int ownBottomEdgeWidth2;
    int bottomEdgeHeight1Used;
    int bottomEdgeHeightOf0;
    int topEdgeWidth3Held;
    int topEdgeWidth2;
    ScreenVertex *solidGroundLowerRight;
    ScreenVertex *ownSolidGroundCorner2;
    ScreenVertex *oneSolidGroundLowerLeft;
    ScreenVertex *solidGroundUpperLeftHere;
    ScreenVertex *myClearGroundLowerRight;
    ScreenVertex *myClearGroundCorner2;
    ScreenVertex *clearGroundLowerLeftHeld;
    ScreenVertex *clearGroundUpperLeftUsed;
    ScreenVertex *lowerRightPieceLowerRight;
    ScreenVertex *lowerRightPieceCorner2Used;
    ScreenVertex *lowerRightPieceLowerLeft;
    ScreenVertex *lowerRightPieceUpperLeftHere;
    ScreenVertex *oneLowerLeftPieceLowerRight;
    ScreenVertex *lowerLeftPieceUpperRightHeld;
    ScreenVertex *theLowerLeftPieceLowerLeft;
    ScreenVertex *lowerLeftPieceUpperLeft;
    ScreenVertex *upperRightPieceLowerRight;
    ScreenVertex *upperRightPieceCorner2;
    ScreenVertex *upperRightPieceCorner1;
    ScreenVertex *theUpperRightPieceUpperLeft;
    ScreenVertex *upperLeftPieceLowerRightUsed;
    ScreenVertex *upperLeftPieceVertex2;
    ScreenVertex *upperLeftPieceLowerLeftHeld;
    ScreenVertex *upperLeftPieceVertex0;
    ScreenVertex *leftEdgeLowerRight;
    ScreenVertex *leftEdgeCorner2;
    ScreenVertex *leftEdgeLowerLeft;
    ScreenVertex *theLeftEdgeUpperLeft;
    ScreenVertex *rightEdgeVertex3;
    ScreenVertex *rightEdgeUpperRight;
    ScreenVertex *rightEdgeVertex1;
    ScreenVertex *rightEdgeCorner0;
    ScreenVertex *bottomEdgeLowerRight;
    ScreenVertex *bottomEdgeUpperRightPointer;
    ScreenVertex *thisBottomEdgeLowerLeft;
    ScreenVertex *thisBottomEdgeUpperLeft;
    ScreenVertex *topEdgeLowerRight;
    ScreenVertex *topEdgeUpperRight;
    ScreenVertex *thisTopEdgeLowerLeft;
    ScreenVertex *theTopEdgeCorner0;
    float partHeightValue;
    float partWidth;
    float textureYHeld;
    float textureXKept;
    int innerY;
    int groundXHere;
    int theGroundHeight;
    int innerWidth;
    int screenY;
    int theFrameX;

    if (!IsMenuDrawing()) {
    } else {
        theFrameX = rect->x + menuOriginX;
        screenY = rect->y + menuOriginY;
        if (rect->width > 8 && ReserveSpritePrimitives(2, windowFrameTexture)) {
            textureXKept = 0.0f;
            textureYHeld = 0.875f;
            partWidth = 0.03125f;
            partHeightValue = 0.015625f;
            theTopEdgeCorner0 = windowFrameTexture->currentVertices;
            theTopEdgeCorner0->x = (float)theFrameX + 4.0f;
            theTopEdgeCorner0->y = (float)screenY;
            theTopEdgeCorner0->z = *(int *)&depth;
            theTopEdgeCorner0->rhw = 0x3f800000;
            theTopEdgeCorner0->colour = -0x7f000001;
            theTopEdgeCorner0->specular = -0x1000000;
            theTopEdgeCorner0->u = *(int *)&textureXKept;
            theTopEdgeCorner0->v = *(int *)&textureYHeld;
            thisTopEdgeLowerLeft = windowFrameTexture->currentVertices + 1;
            thisTopEdgeLowerLeft->x = (float)theFrameX + 4.0f;
            thisTopEdgeLowerLeft->y = (float)screenY + 4.0f;
            thisTopEdgeLowerLeft->z = *(int *)&depth;
            thisTopEdgeLowerLeft->rhw = 0x3f800000;
            thisTopEdgeLowerLeft->colour = -0x7f000001;
            thisTopEdgeLowerLeft->specular = -0x1000000;
            thisTopEdgeLowerLeft->u = *(int *)&textureXKept;
            *(float *)&thisTopEdgeLowerLeft->v = textureYHeld + partHeightValue;
            topEdgeUpperRight = windowFrameTexture->currentVertices + 2;
            topEdgeUpperRight->x = (float)theFrameX + 4.0f + (float)(topEdgeWidth2 = rect->width) - 8.0f;
            topEdgeUpperRight->y = (float)screenY;
            topEdgeUpperRight->z = *(int *)&depth;
            topEdgeUpperRight->rhw = 0x3f800000;
            topEdgeUpperRight->colour = -0x7f000001;
            topEdgeUpperRight->specular = -0x1000000;
            *(float *)&topEdgeUpperRight->u = textureXKept + partWidth;
            topEdgeUpperRight->v = *(int *)&textureYHeld;
            topEdgeLowerRight = windowFrameTexture->currentVertices + 3;
            topEdgeLowerRight->x = (float)theFrameX + 4.0f + (float)(topEdgeWidth3Held = rect->width) - 8.0f;
            topEdgeLowerRight->y = (float)screenY + 4.0f;
            topEdgeLowerRight->z = *(int *)&depth;
            topEdgeLowerRight->rhw = 0x3f800000;
            topEdgeLowerRight->colour = -0x7f000001;
            topEdgeLowerRight->specular = -0x1000000;
            *(float *)&topEdgeLowerRight->u = textureXKept + partWidth;
            *(float *)&topEdgeLowerRight->v = textureYHeld + partHeightValue;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            textureXKept = 0.0625f;
            textureYHeld = 0.921875f;
            partWidth = 0.03125f;
            partHeightValue = 0.015625f;
            thisBottomEdgeUpperLeft = windowFrameTexture->currentVertices;
            thisBottomEdgeUpperLeft->x = (float)theFrameX + 4.0f;
            thisBottomEdgeUpperLeft->y = (float)screenY + (float)(bottomEdgeHeightOf0 = rect->height) - 4.0f;
            thisBottomEdgeUpperLeft->z = *(int *)&depth;
            thisBottomEdgeUpperLeft->rhw = 0x3f800000;
            thisBottomEdgeUpperLeft->colour = -0x7f000001;
            thisBottomEdgeUpperLeft->specular = -0x1000000;
            thisBottomEdgeUpperLeft->u = *(int *)&textureXKept;
            thisBottomEdgeUpperLeft->v = *(int *)&textureYHeld;
            thisBottomEdgeLowerLeft = windowFrameTexture->currentVertices + 1;
            thisBottomEdgeLowerLeft->x = (float)theFrameX + 4.0f;
            thisBottomEdgeLowerLeft->y = (float)screenY + (float)(bottomEdgeHeight1Used = rect->height) - 4.0f + 4.0f;
            thisBottomEdgeLowerLeft->z = *(int *)&depth;
            thisBottomEdgeLowerLeft->rhw = 0x3f800000;
            thisBottomEdgeLowerLeft->colour = -0x7f000001;
            thisBottomEdgeLowerLeft->specular = -0x1000000;
            thisBottomEdgeLowerLeft->u = *(int *)&textureXKept;
            *(float *)&thisBottomEdgeLowerLeft->v = textureYHeld + partHeightValue;
            bottomEdgeUpperRightPointer = windowFrameTexture->currentVertices + 2;
            bottomEdgeUpperRightPointer->x = (float)theFrameX + 4.0f + (float)(ownBottomEdgeWidth2 = rect->width) - 8.0f;
            bottomEdgeUpperRightPointer->y = (float)screenY + (float)(bottomEdgeHeight2 = rect->height) - 4.0f;
            bottomEdgeUpperRightPointer->z = *(int *)&depth;
            bottomEdgeUpperRightPointer->rhw = 0x3f800000;
            bottomEdgeUpperRightPointer->colour = -0x7f000001;
            bottomEdgeUpperRightPointer->specular = -0x1000000;
            *(float *)&bottomEdgeUpperRightPointer->u = textureXKept + partWidth;
            bottomEdgeUpperRightPointer->v = *(int *)&textureYHeld;
            bottomEdgeLowerRight = windowFrameTexture->currentVertices + 3;
            bottomEdgeLowerRight->x = (float)theFrameX + 4.0f + (float)(theBottomEdgeWidth3 = rect->width) - 8.0f;
            bottomEdgeLowerRight->y = (float)screenY + (float)(bottomEdgeHeightOf3 = rect->height) - 4.0f + 4.0f;
            bottomEdgeLowerRight->z = *(int *)&depth;
            bottomEdgeLowerRight->rhw = 0x3f800000;
            bottomEdgeLowerRight->colour = -0x7f000001;
            bottomEdgeLowerRight->specular = -0x1000000;
            *(float *)&bottomEdgeLowerRight->u = textureXKept + partWidth;
            *(float *)&bottomEdgeLowerRight->v = textureYHeld + partHeightValue;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
        }
        if (rect->height > 8 && ReserveSpritePrimitives(2, windowFrameTexture)) {
            textureXKept = 0.109375f;
            textureYHeld = 0.9375f;
            partWidth = 0.015625f;
            partHeightValue = 0.03125f;
            rightEdgeCorner0 = windowFrameTexture->currentVertices;
            rightEdgeCorner0->x = (float)theFrameX + (float)(rightEdgeWidthOf0 = rect->width) - 4.0f;
            rightEdgeCorner0->y = (float)screenY + 4.0f;
            rightEdgeCorner0->z = *(int *)&depth;
            rightEdgeCorner0->rhw = 0x3f800000;
            rightEdgeCorner0->colour = -0x7f000001;
            rightEdgeCorner0->specular = -0x1000000;
            rightEdgeCorner0->u = *(int *)&textureXKept;
            rightEdgeCorner0->v = *(int *)&textureYHeld;
            rightEdgeVertex1 = windowFrameTexture->currentVertices + 1;
            rightEdgeVertex1->x = (float)theFrameX + (float)(oneRightEdgeWidth1 = rect->width) - 4.0f;
            rightEdgeVertex1->y = (float)screenY + 4.0f + (float)(rightEdgeHeight1Value = rect->height) - 8.0f;
            rightEdgeVertex1->z = *(int *)&depth;
            rightEdgeVertex1->rhw = 0x3f800000;
            rightEdgeVertex1->colour = -0x7f000001;
            rightEdgeVertex1->specular = -0x1000000;
            rightEdgeVertex1->u = *(int *)&textureXKept;
            *(float *)&rightEdgeVertex1->v = textureYHeld + partHeightValue;
            rightEdgeUpperRight = windowFrameTexture->currentVertices + 2;
            rightEdgeUpperRight->x = (float)theFrameX + (float)(rightEdgeWidth2 = rect->width) - 4.0f + 4.0f;
            rightEdgeUpperRight->y = (float)screenY + 4.0f;
            rightEdgeUpperRight->z = *(int *)&depth;
            rightEdgeUpperRight->rhw = 0x3f800000;
            rightEdgeUpperRight->colour = -0x7f000001;
            rightEdgeUpperRight->specular = -0x1000000;
            *(float *)&rightEdgeUpperRight->u = textureXKept + partWidth;
            rightEdgeUpperRight->v = *(int *)&textureYHeld;
            rightEdgeVertex3 = windowFrameTexture->currentVertices + 3;
            rightEdgeVertex3->x = (float)theFrameX + (float)(right_edge_lower_right_width = rect->width) - 4.0f + 4.0f;
            rightEdgeVertex3->y = (float)screenY + 4.0f + (float)(rightEdgeHeightOf3 = rect->height) - 8.0f;
            rightEdgeVertex3->z = *(int *)&depth;
            rightEdgeVertex3->rhw = 0x3f800000;
            rightEdgeVertex3->colour = -0x7f000001;
            rightEdgeVertex3->specular = -0x1000000;
            *(float *)&rightEdgeVertex3->u = textureXKept + partWidth;
            *(float *)&rightEdgeVertex3->v = textureYHeld + partHeightValue;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            textureXKept = 0.0f;
            textureYHeld = 0.921875f;
            partWidth = 0.015625f;
            partHeightValue = 0.03125f;
            theLeftEdgeUpperLeft = windowFrameTexture->currentVertices;
            theLeftEdgeUpperLeft->x = (float)theFrameX;
            theLeftEdgeUpperLeft->y = (float)screenY + 4.0f;
            theLeftEdgeUpperLeft->z = *(int *)&depth;
            theLeftEdgeUpperLeft->rhw = 0x3f800000;
            theLeftEdgeUpperLeft->colour = -0x7f000001;
            theLeftEdgeUpperLeft->specular = -0x1000000;
            theLeftEdgeUpperLeft->u = *(int *)&textureXKept;
            theLeftEdgeUpperLeft->v = *(int *)&textureYHeld;
            leftEdgeLowerLeft = windowFrameTexture->currentVertices + 1;
            leftEdgeLowerLeft->x = (float)theFrameX;
            leftEdgeLowerLeft->y = (float)screenY + 4.0f + (float)(curLeftEdgeHeight1 = rect->height) - 8.0f;
            leftEdgeLowerLeft->z = *(int *)&depth;
            leftEdgeLowerLeft->rhw = 0x3f800000;
            leftEdgeLowerLeft->colour = -0x7f000001;
            leftEdgeLowerLeft->specular = -0x1000000;
            leftEdgeLowerLeft->u = *(int *)&textureXKept;
            *(float *)&leftEdgeLowerLeft->v = textureYHeld + partHeightValue;
            leftEdgeCorner2 = windowFrameTexture->currentVertices + 2;
            leftEdgeCorner2->x = (float)theFrameX + 4.0f;
            leftEdgeCorner2->y = (float)screenY + 4.0f;
            leftEdgeCorner2->z = *(int *)&depth;
            leftEdgeCorner2->rhw = 0x3f800000;
            leftEdgeCorner2->colour = -0x7f000001;
            leftEdgeCorner2->specular = -0x1000000;
            *(float *)&leftEdgeCorner2->u = textureXKept + partWidth;
            leftEdgeCorner2->v = *(int *)&textureYHeld;
            leftEdgeLowerRight = windowFrameTexture->currentVertices + 3;
            leftEdgeLowerRight->x = (float)theFrameX + 4.0f;
            leftEdgeLowerRight->y = (float)screenY + 4.0f + (float)(thisLeftEdgeHeight3 = rect->height) - 8.0f;
            leftEdgeLowerRight->z = *(int *)&depth;
            leftEdgeLowerRight->rhw = 0x3f800000;
            leftEdgeLowerRight->colour = -0x7f000001;
            leftEdgeLowerRight->specular = -0x1000000;
            *(float *)&leftEdgeLowerRight->u = textureXKept + partWidth;
            *(float *)&leftEdgeLowerRight->v = textureYHeld + partHeightValue;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
        }
        if (ReserveSpritePrimitives(4, windowFrameTexture)) {
            partHeightValue = 0.015625f;
            partWidth = partHeightValue;
            textureXKept = 0.0f;
            textureYHeld = 0.90625f;
            upperLeftPieceVertex0 = windowFrameTexture->currentVertices;
            upperLeftPieceVertex0->x = (float)theFrameX;
            upperLeftPieceVertex0->y = (float)screenY;
            upperLeftPieceVertex0->z = *(int *)&depth;
            upperLeftPieceVertex0->rhw = 0x3f800000;
            upperLeftPieceVertex0->colour = -0x7f000001;
            upperLeftPieceVertex0->specular = -0x1000000;
            upperLeftPieceVertex0->u = *(int *)&textureXKept;
            upperLeftPieceVertex0->v = *(int *)&textureYHeld;
            upperLeftPieceLowerLeftHeld = windowFrameTexture->currentVertices + 1;
            upperLeftPieceLowerLeftHeld->x = (float)theFrameX;
            upperLeftPieceLowerLeftHeld->y = (float)screenY + 4.0f;
            upperLeftPieceLowerLeftHeld->z = *(int *)&depth;
            upperLeftPieceLowerLeftHeld->rhw = 0x3f800000;
            upperLeftPieceLowerLeftHeld->colour = -0x7f000001;
            upperLeftPieceLowerLeftHeld->specular = -0x1000000;
            upperLeftPieceLowerLeftHeld->u = *(int *)&textureXKept;
            *(float *)&upperLeftPieceLowerLeftHeld->v = textureYHeld + partHeightValue;
            upperLeftPieceVertex2 = windowFrameTexture->currentVertices + 2;
            upperLeftPieceVertex2->x = (float)theFrameX + 4.0f;
            upperLeftPieceVertex2->y = (float)screenY;
            upperLeftPieceVertex2->z = *(int *)&depth;
            upperLeftPieceVertex2->rhw = 0x3f800000;
            upperLeftPieceVertex2->colour = -0x7f000001;
            upperLeftPieceVertex2->specular = -0x1000000;
            *(float *)&upperLeftPieceVertex2->u = textureXKept + partWidth;
            upperLeftPieceVertex2->v = *(int *)&textureYHeld;
            upperLeftPieceLowerRightUsed = windowFrameTexture->currentVertices + 3;
            upperLeftPieceLowerRightUsed->x = (float)theFrameX + 4.0f;
            upperLeftPieceLowerRightUsed->y = (float)screenY + 4.0f;
            upperLeftPieceLowerRightUsed->z = *(int *)&depth;
            upperLeftPieceLowerRightUsed->rhw = 0x3f800000;
            upperLeftPieceLowerRightUsed->colour = -0x7f000001;
            upperLeftPieceLowerRightUsed->specular = -0x1000000;
            *(float *)&upperLeftPieceLowerRightUsed->u = textureXKept + partWidth;
            *(float *)&upperLeftPieceLowerRightUsed->v = textureYHeld + partHeightValue;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            textureXKept = 0.046875f;
            theUpperRightPieceUpperLeft = windowFrameTexture->currentVertices;
            theUpperRightPieceUpperLeft->x = (float)theFrameX + (float)(upperRightPieceWidthOf0 = rect->width) - 4.0f;
            theUpperRightPieceUpperLeft->y = (float)screenY;
            theUpperRightPieceUpperLeft->z = *(int *)&depth;
            theUpperRightPieceUpperLeft->rhw = 0x3f800000;
            theUpperRightPieceUpperLeft->colour = -0x7f000001;
            theUpperRightPieceUpperLeft->specular = -0x1000000;
            theUpperRightPieceUpperLeft->u = *(int *)&textureXKept;
            theUpperRightPieceUpperLeft->v = *(int *)&textureYHeld;
            upperRightPieceCorner1 = windowFrameTexture->currentVertices + 1;
            upperRightPieceCorner1->x = (float)theFrameX + (float)(myUpperRightPieceWidth1 = rect->width) - 4.0f;
            upperRightPieceCorner1->y = (float)screenY + 4.0f;
            upperRightPieceCorner1->z = *(int *)&depth;
            upperRightPieceCorner1->rhw = 0x3f800000;
            upperRightPieceCorner1->colour = -0x7f000001;
            upperRightPieceCorner1->specular = -0x1000000;
            upperRightPieceCorner1->u = *(int *)&textureXKept;
            *(float *)&upperRightPieceCorner1->v = textureYHeld + partHeightValue;
            upperRightPieceCorner2 = windowFrameTexture->currentVertices + 2;
            upperRightPieceCorner2->x = (float)theFrameX + (float)(upperRightPieceWidth2Word = rect->width) - 4.0f + 4.0f;
            upperRightPieceCorner2->y = (float)screenY;
            upperRightPieceCorner2->z = *(int *)&depth;
            upperRightPieceCorner2->rhw = 0x3f800000;
            upperRightPieceCorner2->colour = -0x7f000001;
            upperRightPieceCorner2->specular = -0x1000000;
            *(float *)&upperRightPieceCorner2->u = textureXKept + partWidth;
            upperRightPieceCorner2->v = *(int *)&textureYHeld;
            upperRightPieceLowerRight = windowFrameTexture->currentVertices + 3;
            upperRightPieceLowerRight->x = (float)theFrameX + (float)(upperRightPieceWidth3 = rect->width) - 4.0f + 4.0f;
            upperRightPieceLowerRight->y = (float)screenY + 4.0f;
            upperRightPieceLowerRight->z = *(int *)&depth;
            upperRightPieceLowerRight->rhw = 0x3f800000;
            upperRightPieceLowerRight->colour = -0x7f000001;
            upperRightPieceLowerRight->specular = -0x1000000;
            *(float *)&upperRightPieceLowerRight->u = textureXKept + partWidth;
            *(float *)&upperRightPieceLowerRight->v = textureYHeld + partHeightValue;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            textureXKept = 0.0625f;
            textureYHeld = 0.890625f;
            lowerLeftPieceUpperLeft = windowFrameTexture->currentVertices;
            lowerLeftPieceUpperLeft->x = (float)theFrameX;
            lowerLeftPieceUpperLeft->y = (float)screenY + (float)(lowerLeftPieceHeight0 = rect->height) - 4.0f;
            lowerLeftPieceUpperLeft->z = *(int *)&depth;
            lowerLeftPieceUpperLeft->rhw = 0x3f800000;
            lowerLeftPieceUpperLeft->colour = -0x7f000001;
            lowerLeftPieceUpperLeft->specular = -0x1000000;
            lowerLeftPieceUpperLeft->u = *(int *)&textureXKept;
            lowerLeftPieceUpperLeft->v = *(int *)&textureYHeld;
            theLowerLeftPieceLowerLeft = windowFrameTexture->currentVertices + 1;
            theLowerLeftPieceLowerLeft->x = (float)theFrameX;
            theLowerLeftPieceLowerLeft->y = (float)screenY + (float)(lowerLeftPieceLowerLeftHeight = rect->height) - 4.0f + 4.0f;
            theLowerLeftPieceLowerLeft->z = *(int *)&depth;
            theLowerLeftPieceLowerLeft->rhw = 0x3f800000;
            theLowerLeftPieceLowerLeft->colour = -0x7f000001;
            theLowerLeftPieceLowerLeft->specular = -0x1000000;
            theLowerLeftPieceLowerLeft->u = *(int *)&textureXKept;
            *(float *)&theLowerLeftPieceLowerLeft->v = textureYHeld + partHeightValue;
            lowerLeftPieceUpperRightHeld = windowFrameTexture->currentVertices + 2;
            lowerLeftPieceUpperRightHeld->x = (float)theFrameX + 4.0f;
            lowerLeftPieceUpperRightHeld->y = (float)screenY + (float)(lower_left_piece_height_of2 = rect->height) - 4.0f;
            lowerLeftPieceUpperRightHeld->z = *(int *)&depth;
            lowerLeftPieceUpperRightHeld->rhw = 0x3f800000;
            lowerLeftPieceUpperRightHeld->colour = -0x7f000001;
            lowerLeftPieceUpperRightHeld->specular = -0x1000000;
            *(float *)&lowerLeftPieceUpperRightHeld->u = textureXKept + partWidth;
            lowerLeftPieceUpperRightHeld->v = *(int *)&textureYHeld;
            oneLowerLeftPieceLowerRight = windowFrameTexture->currentVertices + 3;
            oneLowerLeftPieceLowerRight->x = (float)theFrameX + 4.0f;
            oneLowerLeftPieceLowerRight->y = (float)screenY + (float)(lowerLeftPieceLowerRightHeight = rect->height) - 4.0f + 4.0f;
            oneLowerLeftPieceLowerRight->z = *(int *)&depth;
            oneLowerLeftPieceLowerRight->rhw = 0x3f800000;
            oneLowerLeftPieceLowerRight->colour = -0x7f000001;
            oneLowerLeftPieceLowerRight->specular = -0x1000000;
            *(float *)&oneLowerLeftPieceLowerRight->u = textureXKept + partWidth;
            *(float *)&oneLowerLeftPieceLowerRight->v = textureYHeld + partHeightValue;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            textureXKept = 0.109375f;
            lowerRightPieceUpperLeftHere = windowFrameTexture->currentVertices;
            lowerRightPieceUpperLeftHere->x = (float)theFrameX + (float)(ownLowerRightPieceWidthOf0 = rect->width) - 4.0f;
            lowerRightPieceUpperLeftHere->y = (float)screenY + (float)(lowerRightPieceHeightOf0 = rect->height) - 4.0f;
            lowerRightPieceUpperLeftHere->z = *(int *)&depth;
            lowerRightPieceUpperLeftHere->rhw = 0x3f800000;
            lowerRightPieceUpperLeftHere->colour = -0x7f000001;
            lowerRightPieceUpperLeftHere->specular = -0x1000000;
            lowerRightPieceUpperLeftHere->u = *(int *)&textureXKept;
            lowerRightPieceUpperLeftHere->v = *(int *)&textureYHeld;
            lowerRightPieceLowerLeft = windowFrameTexture->currentVertices + 1;
            lowerRightPieceLowerLeft->x = (float)theFrameX + (float)(curLowerRightPieceWidthOf1 = rect->width) - 4.0f;
            lowerRightPieceLowerLeft->y = (float)screenY + (float)(lowerRightPieceHeightOf1Here = rect->height) - 4.0f + 4.0f;
            lowerRightPieceLowerLeft->z = *(int *)&depth;
            lowerRightPieceLowerLeft->rhw = 0x3f800000;
            lowerRightPieceLowerLeft->colour = -0x7f000001;
            lowerRightPieceLowerLeft->specular = -0x1000000;
            lowerRightPieceLowerLeft->u = *(int *)&textureXKept;
            *(float *)&lowerRightPieceLowerLeft->v = textureYHeld + partHeightValue;
            lowerRightPieceCorner2Used = windowFrameTexture->currentVertices + 2;
            lowerRightPieceCorner2Used->x = (float)theFrameX + (float)(lowerRightPieceUpperRightWidthUsed = rect->width) - 4.0f + 4.0f;
            lowerRightPieceCorner2Used->y = (float)screenY + (float)(ownLowerRightPieceHeight2 = rect->height) - 4.0f;
            lowerRightPieceCorner2Used->z = *(int *)&depth;
            lowerRightPieceCorner2Used->rhw = 0x3f800000;
            lowerRightPieceCorner2Used->colour = -0x7f000001;
            lowerRightPieceCorner2Used->specular = -0x1000000;
            *(float *)&lowerRightPieceCorner2Used->u = textureXKept + partWidth;
            lowerRightPieceCorner2Used->v = *(int *)&textureYHeld;
            lowerRightPieceLowerRight = windowFrameTexture->currentVertices + 3;
            lowerRightPieceLowerRight->x = (float)theFrameX + (float)(lowerRightPieceWidthOf3Held = rect->width) - 4.0f + 4.0f;
            lowerRightPieceLowerRight->y = (float)screenY + (float)(thisLowerRightPieceHeightOf3 = rect->height) - 4.0f + 4.0f;
            lowerRightPieceLowerRight->z = *(int *)&depth;
            lowerRightPieceLowerRight->rhw = 0x3f800000;
            lowerRightPieceLowerRight->colour = -0x7f000001;
            lowerRightPieceLowerRight->specular = -0x1000000;
            *(float *)&lowerRightPieceLowerRight->u = textureXKept + partWidth;
            *(float *)&lowerRightPieceLowerRight->v = textureYHeld + partHeightValue;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
        }
        if (rect->width > 6 && rect->height > 6) {
            groundXHere = theFrameX + 3;
            innerY = screenY + 3;
            innerWidth = rect->width - 6;
            theGroundHeight = rect->height - 6;
            if (windowSeeThrough) {
                if (ReserveSpritePrimitives(1, blendedShapes)) {
                    clearGroundUpperLeftUsed = blendedShapes->currentVertices;
                    clearGroundUpperLeftUsed->x = (float)groundXHere;
                    clearGroundUpperLeftUsed->y = (float)innerY;
                    *(float *)&clearGroundUpperLeftUsed->z = depth + 0.01f;
                    clearGroundUpperLeftUsed->rhw = 0x3f800000;
                    clearGroundUpperLeftUsed->colour = windowColours[0];
                    clearGroundUpperLeftUsed->specular = -0x1000000;
                    clearGroundLowerLeftHeld = blendedShapes->currentVertices + 1;
                    clearGroundLowerLeftHeld->x = (float)groundXHere;
                    clearGroundLowerLeftHeld->y = (float)innerY + (float)theGroundHeight;
                    *(float *)&clearGroundLowerLeftHeld->z = depth + 0.01f;
                    clearGroundLowerLeftHeld->rhw = 0x3f800000;
                    clearGroundLowerLeftHeld->colour = windowColourLowerLeft;
                    clearGroundLowerLeftHeld->specular = -0x1000000;
                    myClearGroundCorner2 = blendedShapes->currentVertices + 2;
                    myClearGroundCorner2->x = (float)groundXHere + (float)innerWidth;
                    myClearGroundCorner2->y = (float)innerY;
                    *(float *)&myClearGroundCorner2->z = depth + 0.01f;
                    myClearGroundCorner2->rhw = 0x3f800000;
                    myClearGroundCorner2->colour = windowColourUpperRight;
                    myClearGroundCorner2->specular = -0x1000000;
                    myClearGroundLowerRight = blendedShapes->currentVertices + 3;
                    myClearGroundLowerRight->x = (float)groundXHere + (float)innerWidth;
                    myClearGroundLowerRight->y = (float)innerY + (float)theGroundHeight;
                    *(float *)&myClearGroundLowerRight->z = depth + 0.01f;
                    myClearGroundLowerRight->rhw = 0x3f800000;
                    myClearGroundLowerRight->colour = windowColourLowerRight;
                    myClearGroundLowerRight->specular = -0x1000000;
                }
            } else {
                if (ReserveSpritePrimitives(1, opaqueShapes)) {
                    solidGroundUpperLeftHere = opaqueShapes->currentVertices;
                    solidGroundUpperLeftHere->x = (float)groundXHere;
                    solidGroundUpperLeftHere->y = (float)innerY;
                    *(float *)&solidGroundUpperLeftHere->z = depth + 0.01f;
                    solidGroundUpperLeftHere->rhw = 0x3f800000;
                    solidGroundUpperLeftHere->colour = windowColours[0];
                    solidGroundUpperLeftHere->specular = -0x1000000;
                    oneSolidGroundLowerLeft = opaqueShapes->currentVertices + 1;
                    oneSolidGroundLowerLeft->x = (float)groundXHere;
                    oneSolidGroundLowerLeft->y = (float)innerY + (float)theGroundHeight;
                    *(float *)&oneSolidGroundLowerLeft->z = depth + 0.01f;
                    oneSolidGroundLowerLeft->rhw = 0x3f800000;
                    oneSolidGroundLowerLeft->colour = windowColourLowerLeft;
                    oneSolidGroundLowerLeft->specular = -0x1000000;
                    ownSolidGroundCorner2 = opaqueShapes->currentVertices + 2;
                    ownSolidGroundCorner2->x = (float)groundXHere + (float)innerWidth;
                    ownSolidGroundCorner2->y = (float)innerY;
                    *(float *)&ownSolidGroundCorner2->z = depth + 0.01f;
                    ownSolidGroundCorner2->rhw = 0x3f800000;
                    ownSolidGroundCorner2->colour = windowColourUpperRight;
                    ownSolidGroundCorner2->specular = -0x1000000;
                    solidGroundLowerRight = opaqueShapes->currentVertices + 3;
                    solidGroundLowerRight->x = (float)groundXHere + (float)innerWidth;
                    solidGroundLowerRight->y = (float)innerY + (float)theGroundHeight;
                    *(float *)&solidGroundLowerRight->z = depth + 0.01f;
                    solidGroundLowerRight->rhw = 0x3f800000;
                    solidGroundLowerRight->colour = windowColourLowerRight;
                    solidGroundLowerRight->specular = -0x1000000;
                }
            }
        }
    }
}

/* WHAT IT DOES: Draws the frame and ground of a message window of the field or the world map on
 *      the 320 by 240 screen.
 * HOW: Works as DrawMenuWindowLow: eight pieces of frame, 4 pixels thick, and a ground 3 pixels
 *      inside with a window colour at each corner. The ground lies only 0.000001 deeper, as the
 *      windows lie close behind each other. It notes that there is something to draw in
 *      blendedShapes or opaqueShapes. The colours the player chose are put into four colours
 *      first, but these are never used. Does nothing while the menu may not draw.
 * Entry: the rectangle, depth.
 * Exit: nothing. */
/* @implements 0x006E570A ff7 DrawFieldWindowFrameLow */
void DrawFieldWindowFrameLow(PsxShortVector *rect, float depth)
{
    int thisLowerRightPieceHeightOf3;
    int lowerRightPieceWidthOf3Held;
    int ownLowerRightPieceHeight2;
    int lowerRightPieceUpperRightWidthUsed;
    int lowerRightPieceHeightOf1Here;
    int curLowerRightPieceWidthOf1;
    int lowerRightPieceHeightOf0;
    int ownLowerRightPieceWidthOf0;
    int lowerLeftPieceLowerRightHeight;
    int lower_left_piece_height_of2;
    int lowerLeftPieceLowerLeftHeight;
    int lowerLeftPieceHeight0;
    int upperRightPieceWidth3;
    int upperRightPieceWidth2Word;
    int myUpperRightPieceWidth1;
    int upperRightPieceWidthOf0;
    int thisLeftEdgeHeight3;
    int curLeftEdgeHeight1;
    int rightEdgeHeightOf3;
    int right_edge_lower_right_width;
    int rightEdgeWidth2;
    int rightEdgeHeight1Value;
    int oneRightEdgeWidth1;
    int rightEdgeWidthOf0;
    int bottomEdgeHeightOf3;
    int theBottomEdgeWidth3;
    int bottomEdgeHeight2;
    int ownBottomEdgeWidth2;
    int bottomEdgeHeight1Used;
    int bottomEdgeHeightOf0;
    int topEdgeWidth3Held;
    int topEdgeWidth2;
    ScreenVertex *solidGroundLowerRight;
    ScreenVertex *ownSolidGroundCorner2;
    ScreenVertex *oneSolidGroundLowerLeft;
    ScreenVertex *solidGroundUpperLeftHere;
    ScreenVertex *myClearGroundLowerRight;
    ScreenVertex *myClearGroundCorner2;
    ScreenVertex *clearGroundLowerLeftHeld;
    ScreenVertex *clearGroundUpperLeftUsed;
    ScreenVertex *lowerRightPieceLowerRight;
    ScreenVertex *lowerRightPieceCorner2Used;
    ScreenVertex *lowerRightPieceLowerLeft;
    ScreenVertex *lowerRightPieceUpperLeftHere;
    ScreenVertex *oneLowerLeftPieceLowerRight;
    ScreenVertex *lowerLeftPieceUpperRightHeld;
    ScreenVertex *theLowerLeftPieceLowerLeft;
    ScreenVertex *lowerLeftPieceUpperLeft;
    ScreenVertex *upperRightPieceLowerRight;
    ScreenVertex *upperRightPieceCorner2;
    ScreenVertex *upperRightPieceCorner1;
    ScreenVertex *theUpperRightPieceUpperLeft;
    ScreenVertex *upperLeftPieceLowerRightUsed;
    ScreenVertex *upperLeftPieceVertex2;
    ScreenVertex *upperLeftPieceLowerLeftHeld;
    ScreenVertex *upperLeftPieceVertex0;
    ScreenVertex *leftEdgeLowerRight;
    ScreenVertex *leftEdgeCorner2;
    ScreenVertex *leftEdgeLowerLeft;
    ScreenVertex *theLeftEdgeUpperLeft;
    ScreenVertex *rightEdgeVertex3;
    ScreenVertex *rightEdgeUpperRight;
    ScreenVertex *rightEdgeVertex1;
    ScreenVertex *rightEdgeCorner0;
    ScreenVertex *bottomEdgeLowerRight;
    ScreenVertex *bottomEdgeUpperRightPointer;
    ScreenVertex *thisBottomEdgeLowerLeft;
    ScreenVertex *thisBottomEdgeUpperLeft;
    ScreenVertex *topEdgeLowerRight;
    ScreenVertex *topEdgeUpperRight;
    ScreenVertex *thisTopEdgeLowerLeft;
    ScreenVertex *theTopEdgeCorner0;
    float partHeightValue;
    float partWidth;
    float textureYHeld;
    float textureXKept;
    int chosenPlaceUsed;
    int innerY;
    int theCorner;
    int groundXHere;
    int theGroundHeight;
    int innerWidth;
    int screenY;
    int frameXHere;
    int playerColours[4];

    if (!IsMenuDrawing()) {
    } else {
        for (theCorner = 0; theCorner < 4; theCorner++) {
            chosenPlaceUsed = theCorner * 3;
            SetWindowColour((WindowColour *)((int)playerColours + theCorner * 4), chosenWindowRed[chosenPlaceUsed], chosenWindowGreen[chosenPlaceUsed], chosenWindowBlue[chosenPlaceUsed]);
        }
        frameXHere = rect->x + menuOriginX;
        screenY = rect->y + menuOriginY;
        if (rect->z > 8 && ReserveSpritePrimitives(2, windowFrameTexture)) {
            textureXKept = 0.0f;
            textureYHeld = 0.875f;
            partWidth = 0.03125f;
            partHeightValue = 0.015625f;
            theTopEdgeCorner0 = windowFrameTexture->currentVertices;
            theTopEdgeCorner0->x = (float)frameXHere + 4.0f;
            theTopEdgeCorner0->y = (float)screenY;
            theTopEdgeCorner0->z = *(int *)&depth;
            theTopEdgeCorner0->rhw = 0x3f800000;
            theTopEdgeCorner0->colour = -0x7f000001;
            theTopEdgeCorner0->specular = -0x1000000;
            theTopEdgeCorner0->u = *(int *)&textureXKept;
            theTopEdgeCorner0->v = *(int *)&textureYHeld;
            thisTopEdgeLowerLeft = windowFrameTexture->currentVertices + 1;
            thisTopEdgeLowerLeft->x = (float)frameXHere + 4.0f;
            thisTopEdgeLowerLeft->y = (float)screenY + 4.0f;
            thisTopEdgeLowerLeft->z = *(int *)&depth;
            thisTopEdgeLowerLeft->rhw = 0x3f800000;
            thisTopEdgeLowerLeft->colour = -0x7f000001;
            thisTopEdgeLowerLeft->specular = -0x1000000;
            thisTopEdgeLowerLeft->u = *(int *)&textureXKept;
            *(float *)&thisTopEdgeLowerLeft->v = textureYHeld + partHeightValue;
            topEdgeUpperRight = windowFrameTexture->currentVertices + 2;
            topEdgeUpperRight->x = (float)frameXHere + 4.0f + (float)(topEdgeWidth2 = rect->z) - 8.0f;
            topEdgeUpperRight->y = (float)screenY;
            topEdgeUpperRight->z = *(int *)&depth;
            topEdgeUpperRight->rhw = 0x3f800000;
            topEdgeUpperRight->colour = -0x7f000001;
            topEdgeUpperRight->specular = -0x1000000;
            *(float *)&topEdgeUpperRight->u = textureXKept + partWidth;
            topEdgeUpperRight->v = *(int *)&textureYHeld;
            topEdgeLowerRight = windowFrameTexture->currentVertices + 3;
            topEdgeLowerRight->x = (float)frameXHere + 4.0f + (float)(topEdgeWidth3Held = rect->z) - 8.0f;
            topEdgeLowerRight->y = (float)screenY + 4.0f;
            topEdgeLowerRight->z = *(int *)&depth;
            topEdgeLowerRight->rhw = 0x3f800000;
            topEdgeLowerRight->colour = -0x7f000001;
            topEdgeLowerRight->specular = -0x1000000;
            *(float *)&topEdgeLowerRight->u = textureXKept + partWidth;
            *(float *)&topEdgeLowerRight->v = textureYHeld + partHeightValue;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            textureXKept = 0.0625f;
            textureYHeld = 0.921875f;
            partWidth = 0.03125f;
            partHeightValue = 0.015625f;
            thisBottomEdgeUpperLeft = windowFrameTexture->currentVertices;
            thisBottomEdgeUpperLeft->x = (float)frameXHere + 4.0f;
            thisBottomEdgeUpperLeft->y = (float)screenY + (float)(bottomEdgeHeightOf0 = rect->height) - 4.0f;
            thisBottomEdgeUpperLeft->z = *(int *)&depth;
            thisBottomEdgeUpperLeft->rhw = 0x3f800000;
            thisBottomEdgeUpperLeft->colour = -0x7f000001;
            thisBottomEdgeUpperLeft->specular = -0x1000000;
            thisBottomEdgeUpperLeft->u = *(int *)&textureXKept;
            thisBottomEdgeUpperLeft->v = *(int *)&textureYHeld;
            thisBottomEdgeLowerLeft = windowFrameTexture->currentVertices + 1;
            thisBottomEdgeLowerLeft->x = (float)frameXHere + 4.0f;
            thisBottomEdgeLowerLeft->y = (float)screenY + (float)(bottomEdgeHeight1Used = rect->height) - 4.0f + 4.0f;
            thisBottomEdgeLowerLeft->z = *(int *)&depth;
            thisBottomEdgeLowerLeft->rhw = 0x3f800000;
            thisBottomEdgeLowerLeft->colour = -0x7f000001;
            thisBottomEdgeLowerLeft->specular = -0x1000000;
            thisBottomEdgeLowerLeft->u = *(int *)&textureXKept;
            *(float *)&thisBottomEdgeLowerLeft->v = textureYHeld + partHeightValue;
            bottomEdgeUpperRightPointer = windowFrameTexture->currentVertices + 2;
            bottomEdgeUpperRightPointer->x = (float)frameXHere + 4.0f + (float)(ownBottomEdgeWidth2 = rect->z) - 8.0f;
            bottomEdgeUpperRightPointer->y = (float)screenY + (float)(bottomEdgeHeight2 = rect->height) - 4.0f;
            bottomEdgeUpperRightPointer->z = *(int *)&depth;
            bottomEdgeUpperRightPointer->rhw = 0x3f800000;
            bottomEdgeUpperRightPointer->colour = -0x7f000001;
            bottomEdgeUpperRightPointer->specular = -0x1000000;
            *(float *)&bottomEdgeUpperRightPointer->u = textureXKept + partWidth;
            bottomEdgeUpperRightPointer->v = *(int *)&textureYHeld;
            bottomEdgeLowerRight = windowFrameTexture->currentVertices + 3;
            bottomEdgeLowerRight->x = (float)frameXHere + 4.0f + (float)(theBottomEdgeWidth3 = rect->z) - 8.0f;
            bottomEdgeLowerRight->y = (float)screenY + (float)(bottomEdgeHeightOf3 = rect->height) - 4.0f + 4.0f;
            bottomEdgeLowerRight->z = *(int *)&depth;
            bottomEdgeLowerRight->rhw = 0x3f800000;
            bottomEdgeLowerRight->colour = -0x7f000001;
            bottomEdgeLowerRight->specular = -0x1000000;
            *(float *)&bottomEdgeLowerRight->u = textureXKept + partWidth;
            *(float *)&bottomEdgeLowerRight->v = textureYHeld + partHeightValue;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
        }
        if (rect->height > 8 && ReserveSpritePrimitives(2, windowFrameTexture)) {
            textureXKept = 0.109375f;
            textureYHeld = 0.9375f;
            partWidth = 0.015625f;
            partHeightValue = 0.03125f;
            rightEdgeCorner0 = windowFrameTexture->currentVertices;
            rightEdgeCorner0->x = (float)frameXHere + (float)(rightEdgeWidthOf0 = rect->z) - 4.0f;
            rightEdgeCorner0->y = (float)screenY + 4.0f;
            rightEdgeCorner0->z = *(int *)&depth;
            rightEdgeCorner0->rhw = 0x3f800000;
            rightEdgeCorner0->colour = -0x7f000001;
            rightEdgeCorner0->specular = -0x1000000;
            rightEdgeCorner0->u = *(int *)&textureXKept;
            rightEdgeCorner0->v = *(int *)&textureYHeld;
            rightEdgeVertex1 = windowFrameTexture->currentVertices + 1;
            rightEdgeVertex1->x = (float)frameXHere + (float)(oneRightEdgeWidth1 = rect->z) - 4.0f;
            rightEdgeVertex1->y = (float)screenY + 4.0f + (float)(rightEdgeHeight1Value = rect->height) - 8.0f;
            rightEdgeVertex1->z = *(int *)&depth;
            rightEdgeVertex1->rhw = 0x3f800000;
            rightEdgeVertex1->colour = -0x7f000001;
            rightEdgeVertex1->specular = -0x1000000;
            rightEdgeVertex1->u = *(int *)&textureXKept;
            *(float *)&rightEdgeVertex1->v = textureYHeld + partHeightValue;
            rightEdgeUpperRight = windowFrameTexture->currentVertices + 2;
            rightEdgeUpperRight->x = (float)frameXHere + (float)(rightEdgeWidth2 = rect->z) - 4.0f + 4.0f;
            rightEdgeUpperRight->y = (float)screenY + 4.0f;
            rightEdgeUpperRight->z = *(int *)&depth;
            rightEdgeUpperRight->rhw = 0x3f800000;
            rightEdgeUpperRight->colour = -0x7f000001;
            rightEdgeUpperRight->specular = -0x1000000;
            *(float *)&rightEdgeUpperRight->u = textureXKept + partWidth;
            rightEdgeUpperRight->v = *(int *)&textureYHeld;
            rightEdgeVertex3 = windowFrameTexture->currentVertices + 3;
            rightEdgeVertex3->x = (float)frameXHere + (float)(right_edge_lower_right_width = rect->z) - 4.0f + 4.0f;
            rightEdgeVertex3->y = (float)screenY + 4.0f + (float)(rightEdgeHeightOf3 = rect->height) - 8.0f;
            rightEdgeVertex3->z = *(int *)&depth;
            rightEdgeVertex3->rhw = 0x3f800000;
            rightEdgeVertex3->colour = -0x7f000001;
            rightEdgeVertex3->specular = -0x1000000;
            *(float *)&rightEdgeVertex3->u = textureXKept + partWidth;
            *(float *)&rightEdgeVertex3->v = textureYHeld + partHeightValue;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            textureXKept = 0.0f;
            textureYHeld = 0.921875f;
            partWidth = 0.015625f;
            partHeightValue = 0.03125f;
            theLeftEdgeUpperLeft = windowFrameTexture->currentVertices;
            theLeftEdgeUpperLeft->x = (float)frameXHere;
            theLeftEdgeUpperLeft->y = (float)screenY + 4.0f;
            theLeftEdgeUpperLeft->z = *(int *)&depth;
            theLeftEdgeUpperLeft->rhw = 0x3f800000;
            theLeftEdgeUpperLeft->colour = -0x7f000001;
            theLeftEdgeUpperLeft->specular = -0x1000000;
            theLeftEdgeUpperLeft->u = *(int *)&textureXKept;
            theLeftEdgeUpperLeft->v = *(int *)&textureYHeld;
            leftEdgeLowerLeft = windowFrameTexture->currentVertices + 1;
            leftEdgeLowerLeft->x = (float)frameXHere;
            leftEdgeLowerLeft->y = (float)screenY + 4.0f + (float)(curLeftEdgeHeight1 = rect->height) - 8.0f;
            leftEdgeLowerLeft->z = *(int *)&depth;
            leftEdgeLowerLeft->rhw = 0x3f800000;
            leftEdgeLowerLeft->colour = -0x7f000001;
            leftEdgeLowerLeft->specular = -0x1000000;
            leftEdgeLowerLeft->u = *(int *)&textureXKept;
            *(float *)&leftEdgeLowerLeft->v = textureYHeld + partHeightValue;
            leftEdgeCorner2 = windowFrameTexture->currentVertices + 2;
            leftEdgeCorner2->x = (float)frameXHere + 4.0f;
            leftEdgeCorner2->y = (float)screenY + 4.0f;
            leftEdgeCorner2->z = *(int *)&depth;
            leftEdgeCorner2->rhw = 0x3f800000;
            leftEdgeCorner2->colour = -0x7f000001;
            leftEdgeCorner2->specular = -0x1000000;
            *(float *)&leftEdgeCorner2->u = textureXKept + partWidth;
            leftEdgeCorner2->v = *(int *)&textureYHeld;
            leftEdgeLowerRight = windowFrameTexture->currentVertices + 3;
            leftEdgeLowerRight->x = (float)frameXHere + 4.0f;
            leftEdgeLowerRight->y = (float)screenY + 4.0f + (float)(thisLeftEdgeHeight3 = rect->height) - 8.0f;
            leftEdgeLowerRight->z = *(int *)&depth;
            leftEdgeLowerRight->rhw = 0x3f800000;
            leftEdgeLowerRight->colour = -0x7f000001;
            leftEdgeLowerRight->specular = -0x1000000;
            *(float *)&leftEdgeLowerRight->u = textureXKept + partWidth;
            *(float *)&leftEdgeLowerRight->v = textureYHeld + partHeightValue;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
        }
        if (ReserveSpritePrimitives(4, windowFrameTexture)) {
            partHeightValue = 0.015625f;
            partWidth = partHeightValue;
            textureXKept = 0.0f;
            textureYHeld = 0.90625f;
            upperLeftPieceVertex0 = windowFrameTexture->currentVertices;
            upperLeftPieceVertex0->x = (float)frameXHere;
            upperLeftPieceVertex0->y = (float)screenY;
            upperLeftPieceVertex0->z = *(int *)&depth;
            upperLeftPieceVertex0->rhw = 0x3f800000;
            upperLeftPieceVertex0->colour = -0x7f000001;
            upperLeftPieceVertex0->specular = -0x1000000;
            upperLeftPieceVertex0->u = *(int *)&textureXKept;
            upperLeftPieceVertex0->v = *(int *)&textureYHeld;
            upperLeftPieceLowerLeftHeld = windowFrameTexture->currentVertices + 1;
            upperLeftPieceLowerLeftHeld->x = (float)frameXHere;
            upperLeftPieceLowerLeftHeld->y = (float)screenY + 4.0f;
            upperLeftPieceLowerLeftHeld->z = *(int *)&depth;
            upperLeftPieceLowerLeftHeld->rhw = 0x3f800000;
            upperLeftPieceLowerLeftHeld->colour = -0x7f000001;
            upperLeftPieceLowerLeftHeld->specular = -0x1000000;
            upperLeftPieceLowerLeftHeld->u = *(int *)&textureXKept;
            *(float *)&upperLeftPieceLowerLeftHeld->v = textureYHeld + partHeightValue;
            upperLeftPieceVertex2 = windowFrameTexture->currentVertices + 2;
            upperLeftPieceVertex2->x = (float)frameXHere + 4.0f;
            upperLeftPieceVertex2->y = (float)screenY;
            upperLeftPieceVertex2->z = *(int *)&depth;
            upperLeftPieceVertex2->rhw = 0x3f800000;
            upperLeftPieceVertex2->colour = -0x7f000001;
            upperLeftPieceVertex2->specular = -0x1000000;
            *(float *)&upperLeftPieceVertex2->u = textureXKept + partWidth;
            upperLeftPieceVertex2->v = *(int *)&textureYHeld;
            upperLeftPieceLowerRightUsed = windowFrameTexture->currentVertices + 3;
            upperLeftPieceLowerRightUsed->x = (float)frameXHere + 4.0f;
            upperLeftPieceLowerRightUsed->y = (float)screenY + 4.0f;
            upperLeftPieceLowerRightUsed->z = *(int *)&depth;
            upperLeftPieceLowerRightUsed->rhw = 0x3f800000;
            upperLeftPieceLowerRightUsed->colour = -0x7f000001;
            upperLeftPieceLowerRightUsed->specular = -0x1000000;
            *(float *)&upperLeftPieceLowerRightUsed->u = textureXKept + partWidth;
            *(float *)&upperLeftPieceLowerRightUsed->v = textureYHeld + partHeightValue;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            textureXKept = 0.046875f;
            theUpperRightPieceUpperLeft = windowFrameTexture->currentVertices;
            theUpperRightPieceUpperLeft->x = (float)frameXHere + (float)(upperRightPieceWidthOf0 = rect->z) - 4.0f;
            theUpperRightPieceUpperLeft->y = (float)screenY;
            theUpperRightPieceUpperLeft->z = *(int *)&depth;
            theUpperRightPieceUpperLeft->rhw = 0x3f800000;
            theUpperRightPieceUpperLeft->colour = -0x7f000001;
            theUpperRightPieceUpperLeft->specular = -0x1000000;
            theUpperRightPieceUpperLeft->u = *(int *)&textureXKept;
            theUpperRightPieceUpperLeft->v = *(int *)&textureYHeld;
            upperRightPieceCorner1 = windowFrameTexture->currentVertices + 1;
            upperRightPieceCorner1->x = (float)frameXHere + (float)(myUpperRightPieceWidth1 = rect->z) - 4.0f;
            upperRightPieceCorner1->y = (float)screenY + 4.0f;
            upperRightPieceCorner1->z = *(int *)&depth;
            upperRightPieceCorner1->rhw = 0x3f800000;
            upperRightPieceCorner1->colour = -0x7f000001;
            upperRightPieceCorner1->specular = -0x1000000;
            upperRightPieceCorner1->u = *(int *)&textureXKept;
            *(float *)&upperRightPieceCorner1->v = textureYHeld + partHeightValue;
            upperRightPieceCorner2 = windowFrameTexture->currentVertices + 2;
            upperRightPieceCorner2->x = (float)frameXHere + (float)(upperRightPieceWidth2Word = rect->z) - 4.0f + 4.0f;
            upperRightPieceCorner2->y = (float)screenY;
            upperRightPieceCorner2->z = *(int *)&depth;
            upperRightPieceCorner2->rhw = 0x3f800000;
            upperRightPieceCorner2->colour = -0x7f000001;
            upperRightPieceCorner2->specular = -0x1000000;
            *(float *)&upperRightPieceCorner2->u = textureXKept + partWidth;
            upperRightPieceCorner2->v = *(int *)&textureYHeld;
            upperRightPieceLowerRight = windowFrameTexture->currentVertices + 3;
            upperRightPieceLowerRight->x = (float)frameXHere + (float)(upperRightPieceWidth3 = rect->z) - 4.0f + 4.0f;
            upperRightPieceLowerRight->y = (float)screenY + 4.0f;
            upperRightPieceLowerRight->z = *(int *)&depth;
            upperRightPieceLowerRight->rhw = 0x3f800000;
            upperRightPieceLowerRight->colour = -0x7f000001;
            upperRightPieceLowerRight->specular = -0x1000000;
            *(float *)&upperRightPieceLowerRight->u = textureXKept + partWidth;
            *(float *)&upperRightPieceLowerRight->v = textureYHeld + partHeightValue;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            textureXKept = 0.0625f;
            textureYHeld = 0.890625f;
            lowerLeftPieceUpperLeft = windowFrameTexture->currentVertices;
            lowerLeftPieceUpperLeft->x = (float)frameXHere;
            lowerLeftPieceUpperLeft->y = (float)screenY + (float)(lowerLeftPieceHeight0 = rect->height) - 4.0f;
            lowerLeftPieceUpperLeft->z = *(int *)&depth;
            lowerLeftPieceUpperLeft->rhw = 0x3f800000;
            lowerLeftPieceUpperLeft->colour = -0x7f000001;
            lowerLeftPieceUpperLeft->specular = -0x1000000;
            lowerLeftPieceUpperLeft->u = *(int *)&textureXKept;
            lowerLeftPieceUpperLeft->v = *(int *)&textureYHeld;
            theLowerLeftPieceLowerLeft = windowFrameTexture->currentVertices + 1;
            theLowerLeftPieceLowerLeft->x = (float)frameXHere;
            theLowerLeftPieceLowerLeft->y = (float)screenY + (float)(lowerLeftPieceLowerLeftHeight = rect->height) - 4.0f + 4.0f;
            theLowerLeftPieceLowerLeft->z = *(int *)&depth;
            theLowerLeftPieceLowerLeft->rhw = 0x3f800000;
            theLowerLeftPieceLowerLeft->colour = -0x7f000001;
            theLowerLeftPieceLowerLeft->specular = -0x1000000;
            theLowerLeftPieceLowerLeft->u = *(int *)&textureXKept;
            *(float *)&theLowerLeftPieceLowerLeft->v = textureYHeld + partHeightValue;
            lowerLeftPieceUpperRightHeld = windowFrameTexture->currentVertices + 2;
            lowerLeftPieceUpperRightHeld->x = (float)frameXHere + 4.0f;
            lowerLeftPieceUpperRightHeld->y = (float)screenY + (float)(lower_left_piece_height_of2 = rect->height) - 4.0f;
            lowerLeftPieceUpperRightHeld->z = *(int *)&depth;
            lowerLeftPieceUpperRightHeld->rhw = 0x3f800000;
            lowerLeftPieceUpperRightHeld->colour = -0x7f000001;
            lowerLeftPieceUpperRightHeld->specular = -0x1000000;
            *(float *)&lowerLeftPieceUpperRightHeld->u = textureXKept + partWidth;
            lowerLeftPieceUpperRightHeld->v = *(int *)&textureYHeld;
            oneLowerLeftPieceLowerRight = windowFrameTexture->currentVertices + 3;
            oneLowerLeftPieceLowerRight->x = (float)frameXHere + 4.0f;
            oneLowerLeftPieceLowerRight->y = (float)screenY + (float)(lowerLeftPieceLowerRightHeight = rect->height) - 4.0f + 4.0f;
            oneLowerLeftPieceLowerRight->z = *(int *)&depth;
            oneLowerLeftPieceLowerRight->rhw = 0x3f800000;
            oneLowerLeftPieceLowerRight->colour = -0x7f000001;
            oneLowerLeftPieceLowerRight->specular = -0x1000000;
            *(float *)&oneLowerLeftPieceLowerRight->u = textureXKept + partWidth;
            *(float *)&oneLowerLeftPieceLowerRight->v = textureYHeld + partHeightValue;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            textureXKept = 0.109375f;
            lowerRightPieceUpperLeftHere = windowFrameTexture->currentVertices;
            lowerRightPieceUpperLeftHere->x = (float)frameXHere + (float)(ownLowerRightPieceWidthOf0 = rect->z) - 4.0f;
            lowerRightPieceUpperLeftHere->y = (float)screenY + (float)(lowerRightPieceHeightOf0 = rect->height) - 4.0f;
            lowerRightPieceUpperLeftHere->z = *(int *)&depth;
            lowerRightPieceUpperLeftHere->rhw = 0x3f800000;
            lowerRightPieceUpperLeftHere->colour = -0x7f000001;
            lowerRightPieceUpperLeftHere->specular = -0x1000000;
            lowerRightPieceUpperLeftHere->u = *(int *)&textureXKept;
            lowerRightPieceUpperLeftHere->v = *(int *)&textureYHeld;
            lowerRightPieceLowerLeft = windowFrameTexture->currentVertices + 1;
            lowerRightPieceLowerLeft->x = (float)frameXHere + (float)(curLowerRightPieceWidthOf1 = rect->z) - 4.0f;
            lowerRightPieceLowerLeft->y = (float)screenY + (float)(lowerRightPieceHeightOf1Here = rect->height) - 4.0f + 4.0f;
            lowerRightPieceLowerLeft->z = *(int *)&depth;
            lowerRightPieceLowerLeft->rhw = 0x3f800000;
            lowerRightPieceLowerLeft->colour = -0x7f000001;
            lowerRightPieceLowerLeft->specular = -0x1000000;
            lowerRightPieceLowerLeft->u = *(int *)&textureXKept;
            *(float *)&lowerRightPieceLowerLeft->v = textureYHeld + partHeightValue;
            lowerRightPieceCorner2Used = windowFrameTexture->currentVertices + 2;
            lowerRightPieceCorner2Used->x = (float)frameXHere + (float)(lowerRightPieceUpperRightWidthUsed = rect->z) - 4.0f + 4.0f;
            lowerRightPieceCorner2Used->y = (float)screenY + (float)(ownLowerRightPieceHeight2 = rect->height) - 4.0f;
            lowerRightPieceCorner2Used->z = *(int *)&depth;
            lowerRightPieceCorner2Used->rhw = 0x3f800000;
            lowerRightPieceCorner2Used->colour = -0x7f000001;
            lowerRightPieceCorner2Used->specular = -0x1000000;
            *(float *)&lowerRightPieceCorner2Used->u = textureXKept + partWidth;
            lowerRightPieceCorner2Used->v = *(int *)&textureYHeld;
            lowerRightPieceLowerRight = windowFrameTexture->currentVertices + 3;
            lowerRightPieceLowerRight->x = (float)frameXHere + (float)(lowerRightPieceWidthOf3Held = rect->z) - 4.0f + 4.0f;
            lowerRightPieceLowerRight->y = (float)screenY + (float)(thisLowerRightPieceHeightOf3 = rect->height) - 4.0f + 4.0f;
            lowerRightPieceLowerRight->z = *(int *)&depth;
            lowerRightPieceLowerRight->rhw = 0x3f800000;
            lowerRightPieceLowerRight->colour = -0x7f000001;
            lowerRightPieceLowerRight->specular = -0x1000000;
            *(float *)&lowerRightPieceLowerRight->u = textureXKept + partWidth;
            *(float *)&lowerRightPieceLowerRight->v = textureYHeld + partHeightValue;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
        }
        if (rect->z > 6 && rect->height > 6) {
            groundXHere = frameXHere + 3;
            innerY = screenY + 3;
            innerWidth = rect->z - 6;
            theGroundHeight = rect->height - 6;
            if (windowSeeThrough) {
                if (ReserveSpritePrimitives(1, blendedShapes)) {
                    clearGroundUpperLeftUsed = blendedShapes->currentVertices;
                    clearGroundUpperLeftUsed->x = (float)groundXHere;
                    clearGroundUpperLeftUsed->y = (float)innerY;
                    *(float *)&clearGroundUpperLeftUsed->z = depth + 1e-06f;
                    clearGroundUpperLeftUsed->rhw = 0x3f800000;
                    clearGroundUpperLeftUsed->colour = windowColours[0];
                    clearGroundUpperLeftUsed->specular = -0x1000000;
                    clearGroundLowerLeftHeld = blendedShapes->currentVertices + 1;
                    clearGroundLowerLeftHeld->x = (float)groundXHere;
                    clearGroundLowerLeftHeld->y = (float)innerY + (float)theGroundHeight;
                    *(float *)&clearGroundLowerLeftHeld->z = depth + 1e-06f;
                    clearGroundLowerLeftHeld->rhw = 0x3f800000;
                    clearGroundLowerLeftHeld->colour = windowColourLowerLeft;
                    clearGroundLowerLeftHeld->specular = -0x1000000;
                    myClearGroundCorner2 = blendedShapes->currentVertices + 2;
                    myClearGroundCorner2->x = (float)groundXHere + (float)innerWidth;
                    myClearGroundCorner2->y = (float)innerY;
                    *(float *)&myClearGroundCorner2->z = depth + 1e-06f;
                    myClearGroundCorner2->rhw = 0x3f800000;
                    myClearGroundCorner2->colour = windowColourUpperRight;
                    myClearGroundCorner2->specular = -0x1000000;
                    myClearGroundLowerRight = blendedShapes->currentVertices + 3;
                    myClearGroundLowerRight->x = (float)groundXHere + (float)innerWidth;
                    myClearGroundLowerRight->y = (float)innerY + (float)theGroundHeight;
                    *(float *)&myClearGroundLowerRight->z = depth + 1e-06f;
                    myClearGroundLowerRight->rhw = 0x3f800000;
                    myClearGroundLowerRight->colour = windowColourLowerRight;
                    myClearGroundLowerRight->specular = -0x1000000;
                }
                clearGroundsWaiting = 1;
            } else {
                if (ReserveSpritePrimitives(1, opaqueShapes)) {
                    solidGroundUpperLeftHere = opaqueShapes->currentVertices;
                    solidGroundUpperLeftHere->x = (float)groundXHere;
                    solidGroundUpperLeftHere->y = (float)innerY;
                    *(float *)&solidGroundUpperLeftHere->z = depth + 1e-06f;
                    solidGroundUpperLeftHere->rhw = 0x3f800000;
                    solidGroundUpperLeftHere->colour = windowColours[0];
                    solidGroundUpperLeftHere->specular = -0x1000000;
                    oneSolidGroundLowerLeft = opaqueShapes->currentVertices + 1;
                    oneSolidGroundLowerLeft->x = (float)groundXHere;
                    oneSolidGroundLowerLeft->y = (float)innerY + (float)theGroundHeight;
                    *(float *)&oneSolidGroundLowerLeft->z = depth + 1e-06f;
                    oneSolidGroundLowerLeft->rhw = 0x3f800000;
                    oneSolidGroundLowerLeft->colour = windowColourLowerLeft;
                    oneSolidGroundLowerLeft->specular = -0x1000000;
                    ownSolidGroundCorner2 = opaqueShapes->currentVertices + 2;
                    ownSolidGroundCorner2->x = (float)groundXHere + (float)innerWidth;
                    ownSolidGroundCorner2->y = (float)innerY;
                    *(float *)&ownSolidGroundCorner2->z = depth + 1e-06f;
                    ownSolidGroundCorner2->rhw = 0x3f800000;
                    ownSolidGroundCorner2->colour = windowColourUpperRight;
                    ownSolidGroundCorner2->specular = -0x1000000;
                    solidGroundLowerRight = opaqueShapes->currentVertices + 3;
                    solidGroundLowerRight->x = (float)groundXHere + (float)innerWidth;
                    solidGroundLowerRight->y = (float)innerY + (float)theGroundHeight;
                    *(float *)&solidGroundLowerRight->z = depth + 1e-06f;
                    solidGroundLowerRight->rhw = 0x3f800000;
                    solidGroundLowerRight->colour = windowColourLowerRight;
                    solidGroundLowerRight->specular = -0x1000000;
                }
                solidGroundsWaiting = 1;
            }
        }
    }
}

/* WHAT IT DOES: Draws the pointing hand on the 320 by 240 screen.
 * HOW: The hand is a picture of 24 by 13 pixels. Its shadow, 24 by 4 pixels and half
 *      transparent, lies 12 pixels below. Does nothing while the menu may not draw.
 * Entry: x, y, depth.
 * Exit: nothing. */
/* @implements 0x006E6F3D ff7 DrawMenuHandLow */
void DrawMenuHandLow(int xArg, int yArg, int depth)
{
    ScreenVertex *shadowLowerRight;
    ScreenVertex *shadowUpperRight;
    ScreenVertex *shadowLowerLeft;
    ScreenVertex *shadowCorner0;
    ScreenVertex *handCorner3;
    ScreenVertex *handCorner2;
    ScreenVertex *handLowerLeft;
    ScreenVertex *handCorner0;
    float textureHeightHeld;
    float onePartWidth;
    float textureYNow;
    float oneTextureX;

    if (!IsMenuDrawing()) {
    } else {
        xArg += menuOriginX;
        yArg += menuOriginY;
        if (ReserveSpritePrimitives(1, windowTextureLow)) {
            oneTextureX = 0.875f;
            textureYNow = 0.03125f;
            onePartWidth = 0.09375f;
            textureHeightHeld = 0.05078125f;
            handCorner0 = windowTextureLow->currentVertices;
            handCorner0->x = (float)xArg;
            handCorner0->y = (float)yArg;
            handCorner0->z = depth;
            handCorner0->rhw = 0x3f800000;
            handCorner0->colour = -0x7f000001;
            handCorner0->specular = -0x1000000;
            handCorner0->u = *(int *)&oneTextureX;
            handCorner0->v = *(int *)&textureYNow;
            handLowerLeft = windowTextureLow->currentVertices + 1;
            handLowerLeft->x = (float)xArg;
            handLowerLeft->y = (float)yArg + 13.0f;
            handLowerLeft->z = depth;
            handLowerLeft->rhw = 0x3f800000;
            handLowerLeft->colour = -0x7f000001;
            handLowerLeft->specular = -0x1000000;
            handLowerLeft->u = *(int *)&oneTextureX;
            *(float *)&handLowerLeft->v = textureYNow + textureHeightHeld;
            handCorner2 = windowTextureLow->currentVertices + 2;
            handCorner2->x = (float)xArg + 24.0f;
            handCorner2->y = (float)yArg;
            handCorner2->z = depth;
            handCorner2->rhw = 0x3f800000;
            handCorner2->colour = -0x7f000001;
            handCorner2->specular = -0x1000000;
            *(float *)&handCorner2->u = oneTextureX + onePartWidth;
            handCorner2->v = *(int *)&textureYNow;
            handCorner3 = windowTextureLow->currentVertices + 3;
            handCorner3->x = (float)xArg + 24.0f;
            handCorner3->y = (float)yArg + 13.0f;
            handCorner3->z = depth;
            handCorner3->rhw = 0x3f800000;
            handCorner3->colour = -0x7f000001;
            handCorner3->specular = -0x1000000;
            *(float *)&handCorner3->u = oneTextureX + onePartWidth;
            *(float *)&handCorner3->v = textureYNow + textureHeightHeld;
            *windowTextureLow->currentPalette = 1;
            windowTextureLow->lastPalette = 1;
        }
        if (ReserveSpritePrimitives(1, windowTextureLowHalf)) {
            oneTextureX = 0.1015625f;
            textureYNow = 0.296875f;
            onePartWidth = 0.09375f;
            textureHeightHeld = 0.015625f;
            shadowCorner0 = windowTextureLowHalf->currentVertices;
            shadowCorner0->x = (float)xArg;
            shadowCorner0->y = (float)yArg + 12.0f;
            shadowCorner0->z = depth;
            shadowCorner0->rhw = 0x3f800000;
            shadowCorner0->colour = -0x7f000001;
            shadowCorner0->specular = -0x1000000;
            shadowCorner0->u = *(int *)&oneTextureX;
            shadowCorner0->v = *(int *)&textureYNow;
            shadowLowerLeft = windowTextureLowHalf->currentVertices + 1;
            shadowLowerLeft->x = (float)xArg;
            shadowLowerLeft->y = (float)yArg + 12.0f + 4.0f;
            shadowLowerLeft->z = depth;
            shadowLowerLeft->rhw = 0x3f800000;
            shadowLowerLeft->colour = -0x7f000001;
            shadowLowerLeft->specular = -0x1000000;
            shadowLowerLeft->u = *(int *)&oneTextureX;
            *(float *)&shadowLowerLeft->v = textureYNow + textureHeightHeld;
            shadowUpperRight = windowTextureLowHalf->currentVertices + 2;
            shadowUpperRight->x = (float)xArg + 24.0f;
            shadowUpperRight->y = (float)yArg + 12.0f;
            shadowUpperRight->z = depth;
            shadowUpperRight->rhw = 0x3f800000;
            shadowUpperRight->colour = -0x7f000001;
            shadowUpperRight->specular = -0x1000000;
            *(float *)&shadowUpperRight->u = oneTextureX + onePartWidth;
            shadowUpperRight->v = *(int *)&textureYNow;
            shadowLowerRight = windowTextureLowHalf->currentVertices + 3;
            shadowLowerRight->x = (float)xArg + 24.0f;
            shadowLowerRight->y = (float)yArg + 12.0f + 4.0f;
            shadowLowerRight->z = depth;
            shadowLowerRight->rhw = 0x3f800000;
            shadowLowerRight->colour = -0x7f000001;
            shadowLowerRight->specular = -0x1000000;
            *(float *)&shadowLowerRight->u = oneTextureX + onePartWidth;
            *(float *)&shadowLowerRight->v = textureYNow + textureHeightHeld;
            *windowTextureLowHalf->currentPalette = 1;
            windowTextureLowHalf->lastPalette = 1;
            clearGroundsWaiting = 1;
        }
    }
}

/* WHAT IT DOES: Draws a time in seconds as minutes and seconds in a window, on the 320 by 240
 *      screen.
 * HOW: Draws the colon first, one of two pictures by the lowest bit of the time, so it blinks.
 *      Then takes the four digits with the divisors 600, 60, 10 and 1 and writes four vertices
 *      for each. The time stops at 5999 (99:59). While windowClockFades is set, the place it
 *      covers is given to DarkenFieldWindow.
 * Entry: x, y, the time in seconds.
 * Exit: nothing; the vertices are added to the list of the texture. */
/* @implements 0x006E7331 ff7 DrawFieldWindowClockLow */
void DrawFieldWindowClockLow(int xArg, int yArg, int seconds)
{
    int oneClockHeight;
    int clockWidth;
    ScreenVertex *thisDigitLowerRight;
    ScreenVertex *digitUpperRight;
    ScreenVertex *digitLowerLeft;
    ScreenVertex *digitCorner0;
    ScreenVertex *colonLowerRightPointer;
    ScreenVertex *colonUpperRightHere;
    ScreenVertex *colonLowerLeft;
    ScreenVertex *colonCorner0;
    float textureHeightHere;
    float textureWidth;
    int digit;
    float thisTextureY;
    float textureX;
    int clockYHere;
    int ownPlace;
    int curClockX;

    xArg += menuOriginX;
    yArg += menuOriginY;
    curClockX = xArg;
    clockYHere = yArg;
    if (ReserveSpritePrimitives(5, windowTextureLow)) {
        textureX = seconds & 1 ? 0.65625f : 0.625f;
        thisTextureY = 0.3125f;
        textureWidth = 0.03125f;
        textureHeightHere = 0.08203125f;
        colonCorner0 = windowTextureLow->currentVertices;
        colonCorner0->x = (float)xArg + 32.0f;
        colonCorner0->y = (float)yArg;
        colonCorner0->z = 0x3749539c;
        colonCorner0->rhw = 0x3f800000;
        colonCorner0->colour = -0x7f000001;
        colonCorner0->specular = -0x1000000;
        colonCorner0->u = *(int *)&textureX;
        colonCorner0->v = *(int *)&thisTextureY;
        colonLowerLeft = windowTextureLow->currentVertices + 1;
        colonLowerLeft->x = (float)xArg + 32.0f;
        colonLowerLeft->y = (float)yArg + 21.0f;
        colonLowerLeft->z = 0x3749539c;
        colonLowerLeft->rhw = 0x3f800000;
        colonLowerLeft->colour = -0x7f000001;
        colonLowerLeft->specular = -0x1000000;
        colonLowerLeft->u = *(int *)&textureX;
        *(float *)&colonLowerLeft->v = thisTextureY + textureHeightHere;
        colonUpperRightHere = windowTextureLow->currentVertices + 2;
        colonUpperRightHere->x = (float)xArg + 32.0f + 8.0f;
        colonUpperRightHere->y = (float)yArg;
        colonUpperRightHere->z = 0x3749539c;
        colonUpperRightHere->rhw = 0x3f800000;
        colonUpperRightHere->colour = -0x7f000001;
        colonUpperRightHere->specular = -0x1000000;
        *(float *)&colonUpperRightHere->u = textureX + textureWidth;
        colonUpperRightHere->v = *(int *)&thisTextureY;
        colonLowerRightPointer = windowTextureLow->currentVertices + 3;
        colonLowerRightPointer->x = (float)xArg + 32.0f + 8.0f;
        colonLowerRightPointer->y = (float)yArg + 21.0f;
        colonLowerRightPointer->z = 0x3749539c;
        colonLowerRightPointer->rhw = 0x3f800000;
        colonLowerRightPointer->colour = -0x7f000001;
        colonLowerRightPointer->specular = -0x1000000;
        *(float *)&colonLowerRightPointer->u = textureX + textureWidth;
        *(float *)&colonLowerRightPointer->v = thisTextureY + textureHeightHere;
        *windowTextureLow->currentPalette = 12;
        windowTextureLow->lastPalette = 12;
        *(int *)((char *)windowTextureLow + 112) += windowTextureLow->vertexBytes;
        windowTextureLow->currentPalette++;
        if (seconds > 0x176f) {
            seconds = 0x176f;
        }
        for (ownPlace = 0; ownPlace < 4; ownPlace++) {
            digit = seconds / clockDivisors[ownPlace];
            textureX = (float)(digit % 5 * 16 + 176) * 0.00390625f;
            thisTextureY = digit > 4 ? 0.40625f : 0.3125f;
            textureWidth = 0.0625f;
            digitCorner0 = windowTextureLow->currentVertices;
            digitCorner0->x = (float)xArg;
            digitCorner0->y = (float)yArg;
            digitCorner0->z = 0x3749539c;
            digitCorner0->rhw = 0x3f800000;
            digitCorner0->colour = -0x7f000001;
            digitCorner0->specular = -0x1000000;
            digitCorner0->u = *(int *)&textureX;
            digitCorner0->v = *(int *)&thisTextureY;
            digitLowerLeft = windowTextureLow->currentVertices + 1;
            digitLowerLeft->x = (float)xArg;
            digitLowerLeft->y = (float)yArg + 21.0f;
            digitLowerLeft->z = 0x3749539c;
            digitLowerLeft->rhw = 0x3f800000;
            digitLowerLeft->colour = -0x7f000001;
            digitLowerLeft->specular = -0x1000000;
            digitLowerLeft->u = *(int *)&textureX;
            *(float *)&digitLowerLeft->v = thisTextureY + textureHeightHere;
            digitUpperRight = windowTextureLow->currentVertices + 2;
            digitUpperRight->x = (float)xArg + 16.0f;
            digitUpperRight->y = (float)yArg;
            digitUpperRight->z = 0x3749539c;
            digitUpperRight->rhw = 0x3f800000;
            digitUpperRight->colour = -0x7f000001;
            digitUpperRight->specular = -0x1000000;
            *(float *)&digitUpperRight->u = textureX + textureWidth;
            digitUpperRight->v = *(int *)&thisTextureY;
            thisDigitLowerRight = windowTextureLow->currentVertices + 3;
            thisDigitLowerRight->x = (float)xArg + 16.0f;
            thisDigitLowerRight->y = (float)yArg + 21.0f;
            thisDigitLowerRight->z = 0x3749539c;
            thisDigitLowerRight->rhw = 0x3f800000;
            thisDigitLowerRight->colour = -0x7f000001;
            thisDigitLowerRight->specular = -0x1000000;
            *(float *)&thisDigitLowerRight->u = textureX + textureWidth;
            *(float *)&thisDigitLowerRight->v = thisTextureY + textureHeightHere;
            *windowTextureLow->currentPalette = 12;
            windowTextureLow->lastPalette = 12;
            *(int *)((char *)windowTextureLow + 112) += windowTextureLow->vertexBytes;
            windowTextureLow->currentPalette++;
            if (ownPlace == 1) {
                xArg += 8;
            }
            seconds %= clockDivisors[ownPlace];
            xArg += 16;
        }
    }
    if (windowClockFades) {
        clockWidth = 72;
        oneClockHeight = 21;
        DarkenFieldWindow(curClockX, clockYHere, clockWidth, oneClockHeight);
        windowCoversWaiting = 1;
    }
}

/* WHAT IT DOES: Draws a number of up to eight digits in a window, on the 320 by 240 screen.
 * HOW: Takes the digits from the left with a table of the powers of ten and draws those of the
 *      wanted count, zeros too, 16 pixels apart. Each is four vertices.
 * Entry: x, y, number, how many digits; the last parameter is not used.
 * Exit: nothing. */
/* @implements 0x006E784B ff7 DrawFieldWindowNumberLow */
void DrawFieldWindowNumberLow(int xArg, int yArg, int number, int digits, int option)
{
    ScreenVertex *thisDigitLowerRight;
    ScreenVertex *digitUpperRight;
    ScreenVertex *digitLowerLeft;
    ScreenVertex *thisDigitUpperLeft;
    float partHeight;
    float textureWidth;
    int digit;
    float thisTextureY;
    float textureX;
    int curPlace;

    xArg += menuOriginX;
    yArg += menuOriginY;
    for (curPlace = 0; curPlace < 8; curPlace++) {
        digit = number / windowPowersOfTen[curPlace];
        if (8 - curPlace <= digits) {
            if (ReserveSpritePrimitives(1, windowTextureLow)) {
                textureX = (float)(digit % 5 * 16 + 176) * 0.00390625f;
                thisTextureY = digit > 4 ? 0.40625f : 0.3125f;
                textureWidth = 0.0625f;
                partHeight = 0.08203125f;
                thisDigitUpperLeft = windowTextureLow->currentVertices;
                thisDigitUpperLeft->x = (float)xArg;
                thisDigitUpperLeft->y = (float)yArg;
                thisDigitUpperLeft->z = 0x3727c5ac;
                thisDigitUpperLeft->rhw = 0x3f800000;
                thisDigitUpperLeft->colour = -0x7f000001;
                thisDigitUpperLeft->specular = -0x1000000;
                thisDigitUpperLeft->u = *(int *)&textureX;
                thisDigitUpperLeft->v = *(int *)&thisTextureY;
                digitLowerLeft = windowTextureLow->currentVertices + 1;
                digitLowerLeft->x = (float)xArg;
                digitLowerLeft->y = (float)yArg + 21.0f;
                digitLowerLeft->z = 0x3727c5ac;
                digitLowerLeft->rhw = 0x3f800000;
                digitLowerLeft->colour = -0x7f000001;
                digitLowerLeft->specular = -0x1000000;
                digitLowerLeft->u = *(int *)&textureX;
                *(float *)&digitLowerLeft->v = thisTextureY + partHeight;
                digitUpperRight = windowTextureLow->currentVertices + 2;
                digitUpperRight->x = (float)xArg + 16.0f;
                digitUpperRight->y = (float)yArg;
                digitUpperRight->z = 0x3727c5ac;
                digitUpperRight->rhw = 0x3f800000;
                digitUpperRight->colour = -0x7f000001;
                digitUpperRight->specular = -0x1000000;
                *(float *)&digitUpperRight->u = textureX + textureWidth;
                digitUpperRight->v = *(int *)&thisTextureY;
                thisDigitLowerRight = windowTextureLow->currentVertices + 3;
                thisDigitLowerRight->x = (float)xArg + 16.0f;
                thisDigitLowerRight->y = (float)yArg + 21.0f;
                thisDigitLowerRight->z = 0x3727c5ac;
                thisDigitLowerRight->rhw = 0x3f800000;
                thisDigitLowerRight->colour = -0x7f000001;
                thisDigitLowerRight->specular = -0x1000000;
                *(float *)&thisDigitLowerRight->u = textureX + textureWidth;
                *(float *)&thisDigitLowerRight->v = thisTextureY + partHeight;
                *windowTextureLow->currentPalette = 12;
                windowTextureLow->lastPalette = 12;
                *(int *)((char *)windowTextureLow + 112) += windowTextureLow->vertexBytes;
                windowTextureLow->currentPalette++;
            }
            xArg += 16;
        }
        number %= windowPowersOfTen[curPlace];
    }
}

/* WHAT IT DOES: Sets the place and size of the menu picture for the three screen modes.
 * HOW: 0 is a screen of 320 by 240; 1 puts the picture of 320 by 240 in the middle of a larger
 *      screen, at 160 and 120; anything else is 640 by 480. Drawing is allowed again.
 * Entry: the screen mode.
 * Exit: nothing. */
/* @implements 0x006E7AFE ff7 SetMenuScreenSize */
void SetMenuScreenSize(int mode)
{
    SetMenuDrawing(1);
    if (!mode) {
        menuOriginX = 0;
        menuOriginY = 0;
        menuWidth = 320;
        menuHeight = 240;
        isLowResolution = 1;
    } else if (mode == 1) {
        menuOriginX = 160;
        menuOriginY = 120;
        menuWidth = 320;
        menuHeight = 240;
        isLowResolution = 1;
    } else {
        menuOriginX = 0;
        menuOriginY = 0;
        menuWidth = 640;
        menuHeight = 480;
        isLowResolution = 0;
    }
}

/* WHAT IT DOES: Sets the distance all message windows are moved down.
 * HOW: Stores it for the next time they are drawn.
 * Entry: the distance in pixels of the screen.
 * Exit: nothing. */
/* @implements 0x006E7BB3 ff7 SetFieldWindowOffsetY */
void SetFieldWindowOffsetY(int offsetY)
{
    fieldWindowOffsetY = offsetY;
}

/* WHAT IT DOES: Draws the window of a short menu message on the 640 by 480 screen.
 * HOW: Works as DrawMenuWindow: eight pieces of frame, 8 pixels thick, and a ground 6 pixels
 *      inside with a window colour at each corner. The ground has the same depth as the frame.
 *      Does nothing while the menu may not draw.
 * Entry: the rectangle, depth.
 * Exit: nothing. */
/* @implements 0x006E7BC0 ff7 DrawMessageWindow */
void DrawMessageWindow(MenuRects *rect, int depth)
{
    int thisLowerRightPieceHeightOf3;
    int lowerRightPieceYOf3Here;
    int lowerRightPieceWidthOf3Held;
    int lowerRightPieceLowerRightXUsed;
    int ownLowerRightPieceHeight2;
    int lowerRightPieceYOf2;
    int lowerRightPieceUpperRightWidthUsed;
    int myLowerRightPieceX2;
    int lowerRightPieceHeightOf1Here;
    int curLowerRightPieceY1;
    int curLowerRightPieceWidthOf1;
    int theLowerRightPieceLowerLeftX;
    int lowerRightPieceHeightOf0;
    int lowerRightPieceY0Val;
    int lowerRightPieceWidthOf0Word;
    int lowerRightPieceX0Value;
    int theLowerLeftPieceHeight3;
    int lowerLeftPieceY3Here;
    int lowerLeftPieceLowerRightXWord;
    int lowerLeftPieceHeight2Value;
    int oneLowerLeftPieceY2;
    int lowerLeftPieceX2;
    int lowerLeftPieceHeight1;
    int myLowerLeftPieceY1;
    int lowerLeftPieceXOf1;
    int lowerLeftPieceHeight0;
    int lowerLeftPieceYOf0;
    int lowerLeftPieceX0;
    int upperRightPieceY3;
    int upperRightPieceWidthOf3;
    int curUpperRightPieceX3;
    int upperRightPieceY2;
    int upperRightPieceWidthOf2;
    int upperRightPieceX2Kept;
    int curUpperRightPieceLowerLeftY;
    int upperRightPieceWidth1;
    int upperRightPieceLowerLeftX;
    int ownUpperRightPieceYOf0;
    int upperRightPieceWidth0;
    int upperRightPieceX0Value;
    int upperLeftPieceYOf3;
    int upperLeftPieceXOf3;
    int upperLeftPieceYOf2;
    int upperLeftPieceX2;
    int upperLeftPieceYOf1;
    int upperLeftPieceXOf1;
    int upperLeftPieceYOf0;
    int thisUpperLeftPieceXOf0;
    int ownLeftEdgeHeight3;
    int leftEdgeY3;
    int curLeftEdgeXOf3;
    int leftEdgeY2;
    int leftEdgeX2Here;
    int leftEdgeHeight1Value;
    int leftEdgeY1;
    int leftEdgeX1Kept;
    int leftEdgeUpperLeftY;
    int leftEdgeX0Now;
    int rightEdgeHeight3Kept;
    int oneRightEdgeY3;
    int curRightEdgeWidth3;
    int theRightEdgeLowerRightX;
    int curRightEdgeYOf2;
    int rightEdgeUpperRightWidthNow;
    int rightEdgeXOf2;
    int rightEdgeLowerLeftHeight;
    int rightEdgeY1;
    int thisRightEdgeWidth1;
    int rightEdgeX1Used;
    int theRightEdgeUpperLeftY;
    int rightEdgeUpperLeftWidth;
    int myRightEdgeX0;
    int thisBottomEdgeHeightOf3;
    int bottomEdgeYOf3;
    int bottomEdgeWidth3;
    int bottomEdgeXOf3Word;
    int bottomEdgeHeight2Used;
    int bottomEdgeUpperRightYNow;
    int bottomEdgeWidthOf2;
    int bottomEdgeUpperRightX;
    int curBottomEdgeLowerLeftHeight;
    int theBottomEdgeY1;
    int bottomEdgeX1Value;
    int theBottomEdgeHeight0;
    int bottomEdgeY0Used;
    int bottomEdgeUpperLeftX;
    int topEdgeY3Used;
    int topEdgeLowerRightWidth;
    int topEdgeX3Value;
    int topEdgeY2;
    int topEdgeWidthOf2Cur;
    int topEdgeXOf2Used;
    int topEdgeLowerLeftY;
    int topEdgeLowerLeftX;
    int ownTopEdgeY0;
    int theTopEdgeXOf0;
    ScreenVertex *solidGroundVertex3;
    ScreenVertex *mySolidGroundCorner2;
    ScreenVertex *curSolidGroundLowerLeft;
    ScreenVertex *curSolidGroundCorner0;
    ScreenVertex *clearGroundLowerRightRef;
    ScreenVertex *clearGroundUpperRightNow;
    ScreenVertex *oneClearGroundVertex1;
    ScreenVertex *ownClearGroundVertex0;
    ScreenVertex *lowerRightPieceCorner3;
    ScreenVertex *lowerRightPieceUpperRight;
    ScreenVertex *curLowerRightPieceLowerLeft;
    ScreenVertex *lowerRightPieceCorner0;
    ScreenVertex *lowerLeftPieceCorner3;
    ScreenVertex *lowerLeftPieceVertex2At;
    ScreenVertex *oneLowerLeftPieceLowerLeft;
    ScreenVertex *lowerLeftPieceVertex0;
    ScreenVertex *myUpperRightPieceLowerRight;
    ScreenVertex *oneUpperRightPieceUpperRight;
    ScreenVertex *upperRightPieceLowerLeft;
    ScreenVertex *myUpperRightPieceCorner0;
    ScreenVertex *upperLeftPieceCorner3;
    ScreenVertex *upperLeftPieceUpperRightUsed;
    ScreenVertex *theUpperLeftPieceLowerLeft;
    ScreenVertex *upperLeftPieceCorner0Used;
    ScreenVertex *curLeftEdgeCorner3;
    ScreenVertex *myLeftEdgeUpperRight;
    ScreenVertex *leftEdgeVertex1;
    ScreenVertex *left_edge_corner0_here;
    ScreenVertex *rightEdgeLowerRightKept;
    ScreenVertex *myRightEdgeCorner2;
    ScreenVertex *rightEdgeLowerLeftNow;
    ScreenVertex *rightEdgeUpperLeftHeld;
    ScreenVertex *bottomEdgeLowerRightNow;
    ScreenVertex *bottomEdgeUpperRight;
    ScreenVertex *bottomEdgeLowerLeftRef;
    ScreenVertex *bottomEdgeUpperLeft;
    ScreenVertex *curTopEdgeCorner3;
    ScreenVertex *topEdgeCorner2;
    ScreenVertex *topEdgeCorner1;
    ScreenVertex *curTopEdgeUpperLeft;
    float textureHeightHeld;
    float onePartWidth;
    float textureYNow;
    float oneTextureX;
    int myGroundY;
    int curInnerX;
    int innerHeightValue;
    int groundWidthHeld;

    if (!IsMenuDrawing()) {
    } else {
        if (rect->width > 16 && ReserveSpritePrimitives(2, windowFrameTexture)) {
            oneTextureX = 0.0f;
            textureYNow = 0.75f;
            onePartWidth = 0.0625f;
            textureHeightHeld = 0.03125f;
            curTopEdgeUpperLeft = windowFrameTexture->currentVertices;
            theTopEdgeXOf0 = rect->x;
            curTopEdgeUpperLeft->x = (float)theTopEdgeXOf0 + 8.0f;
            ownTopEdgeY0 = rect->y;
            curTopEdgeUpperLeft->y = (float)ownTopEdgeY0;
            curTopEdgeUpperLeft->z = depth;
            curTopEdgeUpperLeft->rhw = 0x3f800000;
            curTopEdgeUpperLeft->colour = -0x7f000001;
            curTopEdgeUpperLeft->specular = -0x1000000;
            curTopEdgeUpperLeft->u = *(int *)&oneTextureX;
            curTopEdgeUpperLeft->v = *(int *)&textureYNow;
            topEdgeCorner1 = windowFrameTexture->currentVertices + 1;
            topEdgeLowerLeftX = rect->x;
            topEdgeCorner1->x = (float)topEdgeLowerLeftX + 8.0f;
            topEdgeLowerLeftY = rect->y;
            topEdgeCorner1->y = (float)topEdgeLowerLeftY + 8.0f;
            topEdgeCorner1->z = depth;
            topEdgeCorner1->rhw = 0x3f800000;
            topEdgeCorner1->colour = -0x7f000001;
            topEdgeCorner1->specular = -0x1000000;
            topEdgeCorner1->u = *(int *)&oneTextureX;
            *(float *)&topEdgeCorner1->v = textureYNow + textureHeightHeld;
            topEdgeCorner2 = windowFrameTexture->currentVertices + 2;
            topEdgeXOf2Used = rect->x;
            topEdgeCorner2->x = (float)topEdgeXOf2Used + 8.0f + (float)(topEdgeWidthOf2Cur = rect->width) - 16.0f;
            topEdgeY2 = rect->y;
            topEdgeCorner2->y = (float)topEdgeY2;
            topEdgeCorner2->z = depth;
            topEdgeCorner2->rhw = 0x3f800000;
            topEdgeCorner2->colour = -0x7f000001;
            topEdgeCorner2->specular = -0x1000000;
            *(float *)&topEdgeCorner2->u = oneTextureX + onePartWidth;
            topEdgeCorner2->v = *(int *)&textureYNow;
            curTopEdgeCorner3 = windowFrameTexture->currentVertices + 3;
            topEdgeX3Value = rect->x;
            curTopEdgeCorner3->x = (float)topEdgeX3Value + 8.0f + (float)(topEdgeLowerRightWidth = rect->width) - 16.0f;
            topEdgeY3Used = rect->y;
            curTopEdgeCorner3->y = (float)topEdgeY3Used + 8.0f;
            curTopEdgeCorner3->z = depth;
            curTopEdgeCorner3->rhw = 0x3f800000;
            curTopEdgeCorner3->colour = -0x7f000001;
            curTopEdgeCorner3->specular = -0x1000000;
            *(float *)&curTopEdgeCorner3->u = oneTextureX + onePartWidth;
            *(float *)&curTopEdgeCorner3->v = textureYNow + textureHeightHeld;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            oneTextureX = 0.125f;
            textureYNow = 0.84375f;
            onePartWidth = 0.0625f;
            textureHeightHeld = 0.03125f;
            bottomEdgeUpperLeft = windowFrameTexture->currentVertices;
            bottomEdgeUpperLeftX = rect->x;
            bottomEdgeUpperLeft->x = (float)bottomEdgeUpperLeftX + 8.0f;
            bottomEdgeY0Used = rect->y;
            bottomEdgeUpperLeft->y = (float)bottomEdgeY0Used + (float)(theBottomEdgeHeight0 = rect->height) - 8.0f;
            bottomEdgeUpperLeft->z = depth;
            bottomEdgeUpperLeft->rhw = 0x3f800000;
            bottomEdgeUpperLeft->colour = -0x7f000001;
            bottomEdgeUpperLeft->specular = -0x1000000;
            bottomEdgeUpperLeft->u = *(int *)&oneTextureX;
            bottomEdgeUpperLeft->v = *(int *)&textureYNow;
            bottomEdgeLowerLeftRef = windowFrameTexture->currentVertices + 1;
            bottomEdgeX1Value = rect->x;
            bottomEdgeLowerLeftRef->x = (float)bottomEdgeX1Value + 8.0f;
            theBottomEdgeY1 = rect->y;
            bottomEdgeLowerLeftRef->y = (float)theBottomEdgeY1 + (float)(curBottomEdgeLowerLeftHeight = rect->height) - 8.0f + 8.0f;
            bottomEdgeLowerLeftRef->z = depth;
            bottomEdgeLowerLeftRef->rhw = 0x3f800000;
            bottomEdgeLowerLeftRef->colour = -0x7f000001;
            bottomEdgeLowerLeftRef->specular = -0x1000000;
            bottomEdgeLowerLeftRef->u = *(int *)&oneTextureX;
            *(float *)&bottomEdgeLowerLeftRef->v = textureYNow + textureHeightHeld;
            bottomEdgeUpperRight = windowFrameTexture->currentVertices + 2;
            bottomEdgeUpperRightX = rect->x;
            bottomEdgeUpperRight->x = (float)bottomEdgeUpperRightX + 8.0f + (float)(bottomEdgeWidthOf2 = rect->width) - 16.0f;
            bottomEdgeUpperRightYNow = rect->y;
            bottomEdgeUpperRight->y = (float)bottomEdgeUpperRightYNow + (float)(bottomEdgeHeight2Used = rect->height) - 8.0f;
            bottomEdgeUpperRight->z = depth;
            bottomEdgeUpperRight->rhw = 0x3f800000;
            bottomEdgeUpperRight->colour = -0x7f000001;
            bottomEdgeUpperRight->specular = -0x1000000;
            *(float *)&bottomEdgeUpperRight->u = oneTextureX + onePartWidth;
            bottomEdgeUpperRight->v = *(int *)&textureYNow;
            bottomEdgeLowerRightNow = windowFrameTexture->currentVertices + 3;
            bottomEdgeXOf3Word = rect->x;
            bottomEdgeLowerRightNow->x = (float)bottomEdgeXOf3Word + 8.0f + (float)(bottomEdgeWidth3 = rect->width) - 16.0f;
            bottomEdgeYOf3 = rect->y;
            bottomEdgeLowerRightNow->y = (float)bottomEdgeYOf3 + (float)(thisBottomEdgeHeightOf3 = rect->height) - 8.0f + 8.0f;
            bottomEdgeLowerRightNow->z = depth;
            bottomEdgeLowerRightNow->rhw = 0x3f800000;
            bottomEdgeLowerRightNow->colour = -0x7f000001;
            bottomEdgeLowerRightNow->specular = -0x1000000;
            *(float *)&bottomEdgeLowerRightNow->u = oneTextureX + onePartWidth;
            *(float *)&bottomEdgeLowerRightNow->v = textureYNow + textureHeightHeld;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
        }
        if (rect->height > 16 && ReserveSpritePrimitives(2, windowFrameTexture)) {
            oneTextureX = 0.21875f;
            textureYNow = 0.875f;
            onePartWidth = 0.03125f;
            textureHeightHeld = 0.0625f;
            rightEdgeUpperLeftHeld = windowFrameTexture->currentVertices;
            myRightEdgeX0 = rect->x;
            rightEdgeUpperLeftHeld->x = (float)myRightEdgeX0 + (float)(rightEdgeUpperLeftWidth = rect->width) - 8.0f;
            theRightEdgeUpperLeftY = rect->y;
            rightEdgeUpperLeftHeld->y = (float)theRightEdgeUpperLeftY + 8.0f;
            rightEdgeUpperLeftHeld->z = depth;
            rightEdgeUpperLeftHeld->rhw = 0x3f800000;
            rightEdgeUpperLeftHeld->colour = -0x7f000001;
            rightEdgeUpperLeftHeld->specular = -0x1000000;
            rightEdgeUpperLeftHeld->u = *(int *)&oneTextureX;
            rightEdgeUpperLeftHeld->v = *(int *)&textureYNow;
            rightEdgeLowerLeftNow = windowFrameTexture->currentVertices + 1;
            rightEdgeX1Used = rect->x;
            rightEdgeLowerLeftNow->x = (float)rightEdgeX1Used + (float)(thisRightEdgeWidth1 = rect->width) - 8.0f;
            rightEdgeY1 = rect->y;
            rightEdgeLowerLeftNow->y = (float)rightEdgeY1 + 8.0f + (float)(rightEdgeLowerLeftHeight = rect->height) - 16.0f;
            rightEdgeLowerLeftNow->z = depth;
            rightEdgeLowerLeftNow->rhw = 0x3f800000;
            rightEdgeLowerLeftNow->colour = -0x7f000001;
            rightEdgeLowerLeftNow->specular = -0x1000000;
            rightEdgeLowerLeftNow->u = *(int *)&oneTextureX;
            *(float *)&rightEdgeLowerLeftNow->v = textureYNow + textureHeightHeld;
            myRightEdgeCorner2 = windowFrameTexture->currentVertices + 2;
            rightEdgeXOf2 = rect->x;
            myRightEdgeCorner2->x = (float)rightEdgeXOf2 + (float)(rightEdgeUpperRightWidthNow = rect->width) - 8.0f + 8.0f;
            curRightEdgeYOf2 = rect->y;
            myRightEdgeCorner2->y = (float)curRightEdgeYOf2 + 8.0f;
            myRightEdgeCorner2->z = depth;
            myRightEdgeCorner2->rhw = 0x3f800000;
            myRightEdgeCorner2->colour = -0x7f000001;
            myRightEdgeCorner2->specular = -0x1000000;
            *(float *)&myRightEdgeCorner2->u = oneTextureX + onePartWidth;
            myRightEdgeCorner2->v = *(int *)&textureYNow;
            rightEdgeLowerRightKept = windowFrameTexture->currentVertices + 3;
            theRightEdgeLowerRightX = rect->x;
            rightEdgeLowerRightKept->x = (float)theRightEdgeLowerRightX + (float)(curRightEdgeWidth3 = rect->width) - 8.0f + 8.0f;
            oneRightEdgeY3 = rect->y;
            rightEdgeLowerRightKept->y = (float)oneRightEdgeY3 + 8.0f + (float)(rightEdgeHeight3Kept = rect->height) - 16.0f;
            rightEdgeLowerRightKept->z = depth;
            rightEdgeLowerRightKept->rhw = 0x3f800000;
            rightEdgeLowerRightKept->colour = -0x7f000001;
            rightEdgeLowerRightKept->specular = -0x1000000;
            *(float *)&rightEdgeLowerRightKept->u = oneTextureX + onePartWidth;
            *(float *)&rightEdgeLowerRightKept->v = textureYNow + textureHeightHeld;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            oneTextureX = 0.0f;
            textureYNow = 0.875f;
            onePartWidth = 0.03125f;
            textureHeightHeld = 0.0625f;
            left_edge_corner0_here = windowFrameTexture->currentVertices;
            leftEdgeX0Now = rect->x;
            left_edge_corner0_here->x = (float)leftEdgeX0Now;
            leftEdgeUpperLeftY = rect->y;
            left_edge_corner0_here->y = (float)leftEdgeUpperLeftY + 8.0f;
            left_edge_corner0_here->z = depth;
            left_edge_corner0_here->rhw = 0x3f800000;
            left_edge_corner0_here->colour = -0x7f000001;
            left_edge_corner0_here->specular = -0x1000000;
            left_edge_corner0_here->u = *(int *)&oneTextureX;
            left_edge_corner0_here->v = *(int *)&textureYNow;
            leftEdgeVertex1 = windowFrameTexture->currentVertices + 1;
            leftEdgeX1Kept = rect->x;
            leftEdgeVertex1->x = (float)leftEdgeX1Kept;
            leftEdgeY1 = rect->y;
            leftEdgeVertex1->y = (float)leftEdgeY1 + 8.0f + (float)(leftEdgeHeight1Value = rect->height) - 16.0f;
            leftEdgeVertex1->z = depth;
            leftEdgeVertex1->rhw = 0x3f800000;
            leftEdgeVertex1->colour = -0x7f000001;
            leftEdgeVertex1->specular = -0x1000000;
            leftEdgeVertex1->u = *(int *)&oneTextureX;
            *(float *)&leftEdgeVertex1->v = textureYNow + textureHeightHeld;
            myLeftEdgeUpperRight = windowFrameTexture->currentVertices + 2;
            leftEdgeX2Here = rect->x;
            myLeftEdgeUpperRight->x = (float)leftEdgeX2Here + 8.0f;
            leftEdgeY2 = rect->y;
            myLeftEdgeUpperRight->y = (float)leftEdgeY2 + 8.0f;
            myLeftEdgeUpperRight->z = depth;
            myLeftEdgeUpperRight->rhw = 0x3f800000;
            myLeftEdgeUpperRight->colour = -0x7f000001;
            myLeftEdgeUpperRight->specular = -0x1000000;
            *(float *)&myLeftEdgeUpperRight->u = oneTextureX + onePartWidth;
            myLeftEdgeUpperRight->v = *(int *)&textureYNow;
            curLeftEdgeCorner3 = windowFrameTexture->currentVertices + 3;
            curLeftEdgeXOf3 = rect->x;
            curLeftEdgeCorner3->x = (float)curLeftEdgeXOf3 + 8.0f;
            leftEdgeY3 = rect->y;
            curLeftEdgeCorner3->y = (float)leftEdgeY3 + 8.0f + (float)(ownLeftEdgeHeight3 = rect->height) - 16.0f;
            curLeftEdgeCorner3->z = depth;
            curLeftEdgeCorner3->rhw = 0x3f800000;
            curLeftEdgeCorner3->colour = -0x7f000001;
            curLeftEdgeCorner3->specular = -0x1000000;
            *(float *)&curLeftEdgeCorner3->u = oneTextureX + onePartWidth;
            *(float *)&curLeftEdgeCorner3->v = textureYNow + textureHeightHeld;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
        }
        if (ReserveSpritePrimitives(4, windowFrameTexture)) {
            textureHeightHeld = 0.03125f;
            onePartWidth = textureHeightHeld;
            oneTextureX = 0.0f;
            textureYNow = 0.8125f;
            upperLeftPieceCorner0Used = windowFrameTexture->currentVertices;
            thisUpperLeftPieceXOf0 = rect->x;
            upperLeftPieceCorner0Used->x = (float)thisUpperLeftPieceXOf0;
            upperLeftPieceYOf0 = rect->y;
            upperLeftPieceCorner0Used->y = (float)upperLeftPieceYOf0;
            upperLeftPieceCorner0Used->z = depth;
            upperLeftPieceCorner0Used->rhw = 0x3f800000;
            upperLeftPieceCorner0Used->colour = -0x7f000001;
            upperLeftPieceCorner0Used->specular = -0x1000000;
            upperLeftPieceCorner0Used->u = *(int *)&oneTextureX;
            upperLeftPieceCorner0Used->v = *(int *)&textureYNow;
            theUpperLeftPieceLowerLeft = windowFrameTexture->currentVertices + 1;
            upperLeftPieceXOf1 = rect->x;
            theUpperLeftPieceLowerLeft->x = (float)upperLeftPieceXOf1;
            upperLeftPieceYOf1 = rect->y;
            theUpperLeftPieceLowerLeft->y = (float)upperLeftPieceYOf1 + 8.0f;
            theUpperLeftPieceLowerLeft->z = depth;
            theUpperLeftPieceLowerLeft->rhw = 0x3f800000;
            theUpperLeftPieceLowerLeft->colour = -0x7f000001;
            theUpperLeftPieceLowerLeft->specular = -0x1000000;
            theUpperLeftPieceLowerLeft->u = *(int *)&oneTextureX;
            *(float *)&theUpperLeftPieceLowerLeft->v = textureYNow + textureHeightHeld;
            upperLeftPieceUpperRightUsed = windowFrameTexture->currentVertices + 2;
            upperLeftPieceX2 = rect->x;
            upperLeftPieceUpperRightUsed->x = (float)upperLeftPieceX2 + 8.0f;
            upperLeftPieceYOf2 = rect->y;
            upperLeftPieceUpperRightUsed->y = (float)upperLeftPieceYOf2;
            upperLeftPieceUpperRightUsed->z = depth;
            upperLeftPieceUpperRightUsed->rhw = 0x3f800000;
            upperLeftPieceUpperRightUsed->colour = -0x7f000001;
            upperLeftPieceUpperRightUsed->specular = -0x1000000;
            *(float *)&upperLeftPieceUpperRightUsed->u = oneTextureX + onePartWidth;
            upperLeftPieceUpperRightUsed->v = *(int *)&textureYNow;
            upperLeftPieceCorner3 = windowFrameTexture->currentVertices + 3;
            upperLeftPieceXOf3 = rect->x;
            upperLeftPieceCorner3->x = (float)upperLeftPieceXOf3 + 8.0f;
            upperLeftPieceYOf3 = rect->y;
            upperLeftPieceCorner3->y = (float)upperLeftPieceYOf3 + 8.0f;
            upperLeftPieceCorner3->z = depth;
            upperLeftPieceCorner3->rhw = 0x3f800000;
            upperLeftPieceCorner3->colour = -0x7f000001;
            upperLeftPieceCorner3->specular = -0x1000000;
            *(float *)&upperLeftPieceCorner3->u = oneTextureX + onePartWidth;
            *(float *)&upperLeftPieceCorner3->v = textureYNow + textureHeightHeld;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            oneTextureX = 0.09375f;
            myUpperRightPieceCorner0 = windowFrameTexture->currentVertices;
            upperRightPieceX0Value = rect->x;
            myUpperRightPieceCorner0->x = (float)upperRightPieceX0Value + (float)(upperRightPieceWidth0 = rect->width) - 8.0f;
            ownUpperRightPieceYOf0 = rect->y;
            myUpperRightPieceCorner0->y = (float)ownUpperRightPieceYOf0;
            myUpperRightPieceCorner0->z = depth;
            myUpperRightPieceCorner0->rhw = 0x3f800000;
            myUpperRightPieceCorner0->colour = -0x7f000001;
            myUpperRightPieceCorner0->specular = -0x1000000;
            myUpperRightPieceCorner0->u = *(int *)&oneTextureX;
            myUpperRightPieceCorner0->v = *(int *)&textureYNow;
            upperRightPieceLowerLeft = windowFrameTexture->currentVertices + 1;
            upperRightPieceLowerLeftX = rect->x;
            upperRightPieceLowerLeft->x = (float)upperRightPieceLowerLeftX + (float)(upperRightPieceWidth1 = rect->width) - 8.0f;
            curUpperRightPieceLowerLeftY = rect->y;
            upperRightPieceLowerLeft->y = (float)curUpperRightPieceLowerLeftY + 8.0f;
            upperRightPieceLowerLeft->z = depth;
            upperRightPieceLowerLeft->rhw = 0x3f800000;
            upperRightPieceLowerLeft->colour = -0x7f000001;
            upperRightPieceLowerLeft->specular = -0x1000000;
            upperRightPieceLowerLeft->u = *(int *)&oneTextureX;
            *(float *)&upperRightPieceLowerLeft->v = textureYNow + textureHeightHeld;
            oneUpperRightPieceUpperRight = windowFrameTexture->currentVertices + 2;
            upperRightPieceX2Kept = rect->x;
            oneUpperRightPieceUpperRight->x = (float)upperRightPieceX2Kept + (float)(upperRightPieceWidthOf2 = rect->width) - 8.0f + 8.0f;
            upperRightPieceY2 = rect->y;
            oneUpperRightPieceUpperRight->y = (float)upperRightPieceY2;
            oneUpperRightPieceUpperRight->z = depth;
            oneUpperRightPieceUpperRight->rhw = 0x3f800000;
            oneUpperRightPieceUpperRight->colour = -0x7f000001;
            oneUpperRightPieceUpperRight->specular = -0x1000000;
            *(float *)&oneUpperRightPieceUpperRight->u = oneTextureX + onePartWidth;
            oneUpperRightPieceUpperRight->v = *(int *)&textureYNow;
            myUpperRightPieceLowerRight = windowFrameTexture->currentVertices + 3;
            curUpperRightPieceX3 = rect->x;
            myUpperRightPieceLowerRight->x = (float)curUpperRightPieceX3 + (float)(upperRightPieceWidthOf3 = rect->width) - 8.0f + 8.0f;
            upperRightPieceY3 = rect->y;
            myUpperRightPieceLowerRight->y = (float)upperRightPieceY3 + 8.0f;
            myUpperRightPieceLowerRight->z = depth;
            myUpperRightPieceLowerRight->rhw = 0x3f800000;
            myUpperRightPieceLowerRight->colour = -0x7f000001;
            myUpperRightPieceLowerRight->specular = -0x1000000;
            *(float *)&myUpperRightPieceLowerRight->u = oneTextureX + onePartWidth;
            *(float *)&myUpperRightPieceLowerRight->v = textureYNow + textureHeightHeld;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            oneTextureX = 0.125f;
            textureYNow = 0.78125f;
            lowerLeftPieceVertex0 = windowFrameTexture->currentVertices;
            lowerLeftPieceX0 = rect->x;
            lowerLeftPieceVertex0->x = (float)lowerLeftPieceX0;
            lowerLeftPieceYOf0 = rect->y;
            lowerLeftPieceVertex0->y = (float)lowerLeftPieceYOf0 + (float)(lowerLeftPieceHeight0 = rect->height) - 8.0f;
            lowerLeftPieceVertex0->z = depth;
            lowerLeftPieceVertex0->rhw = 0x3f800000;
            lowerLeftPieceVertex0->colour = -0x7f000001;
            lowerLeftPieceVertex0->specular = -0x1000000;
            lowerLeftPieceVertex0->u = *(int *)&oneTextureX;
            lowerLeftPieceVertex0->v = *(int *)&textureYNow;
            oneLowerLeftPieceLowerLeft = windowFrameTexture->currentVertices + 1;
            lowerLeftPieceXOf1 = rect->x;
            oneLowerLeftPieceLowerLeft->x = (float)lowerLeftPieceXOf1;
            myLowerLeftPieceY1 = rect->y;
            oneLowerLeftPieceLowerLeft->y = (float)myLowerLeftPieceY1 + (float)(lowerLeftPieceHeight1 = rect->height) - 8.0f + 8.0f;
            oneLowerLeftPieceLowerLeft->z = depth;
            oneLowerLeftPieceLowerLeft->rhw = 0x3f800000;
            oneLowerLeftPieceLowerLeft->colour = -0x7f000001;
            oneLowerLeftPieceLowerLeft->specular = -0x1000000;
            oneLowerLeftPieceLowerLeft->u = *(int *)&oneTextureX;
            *(float *)&oneLowerLeftPieceLowerLeft->v = textureYNow + textureHeightHeld;
            lowerLeftPieceVertex2At = windowFrameTexture->currentVertices + 2;
            lowerLeftPieceX2 = rect->x;
            lowerLeftPieceVertex2At->x = (float)lowerLeftPieceX2 + 8.0f;
            oneLowerLeftPieceY2 = rect->y;
            lowerLeftPieceVertex2At->y = (float)oneLowerLeftPieceY2 + (float)(lowerLeftPieceHeight2Value = rect->height) - 8.0f;
            lowerLeftPieceVertex2At->z = depth;
            lowerLeftPieceVertex2At->rhw = 0x3f800000;
            lowerLeftPieceVertex2At->colour = -0x7f000001;
            lowerLeftPieceVertex2At->specular = -0x1000000;
            *(float *)&lowerLeftPieceVertex2At->u = oneTextureX + onePartWidth;
            lowerLeftPieceVertex2At->v = *(int *)&textureYNow;
            lowerLeftPieceCorner3 = windowFrameTexture->currentVertices + 3;
            lowerLeftPieceLowerRightXWord = rect->x;
            lowerLeftPieceCorner3->x = (float)lowerLeftPieceLowerRightXWord + 8.0f;
            lowerLeftPieceY3Here = rect->y;
            lowerLeftPieceCorner3->y = (float)lowerLeftPieceY3Here + (float)(theLowerLeftPieceHeight3 = rect->height) - 8.0f + 8.0f;
            lowerLeftPieceCorner3->z = depth;
            lowerLeftPieceCorner3->rhw = 0x3f800000;
            lowerLeftPieceCorner3->colour = -0x7f000001;
            lowerLeftPieceCorner3->specular = -0x1000000;
            *(float *)&lowerLeftPieceCorner3->u = oneTextureX + onePartWidth;
            *(float *)&lowerLeftPieceCorner3->v = textureYNow + textureHeightHeld;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            oneTextureX = 0.21875f;
            lowerRightPieceCorner0 = windowFrameTexture->currentVertices;
            lowerRightPieceX0Value = rect->x;
            lowerRightPieceCorner0->x = (float)lowerRightPieceX0Value + (float)(lowerRightPieceWidthOf0Word = rect->width) - 8.0f;
            lowerRightPieceY0Val = rect->y;
            lowerRightPieceCorner0->y = (float)lowerRightPieceY0Val + (float)(lowerRightPieceHeightOf0 = rect->height) - 8.0f;
            lowerRightPieceCorner0->z = depth;
            lowerRightPieceCorner0->rhw = 0x3f800000;
            lowerRightPieceCorner0->colour = -0x7f000001;
            lowerRightPieceCorner0->specular = -0x1000000;
            lowerRightPieceCorner0->u = *(int *)&oneTextureX;
            lowerRightPieceCorner0->v = *(int *)&textureYNow;
            curLowerRightPieceLowerLeft = windowFrameTexture->currentVertices + 1;
            theLowerRightPieceLowerLeftX = rect->x;
            curLowerRightPieceLowerLeft->x = (float)theLowerRightPieceLowerLeftX + (float)(curLowerRightPieceWidthOf1 = rect->width) - 8.0f;
            curLowerRightPieceY1 = rect->y;
            curLowerRightPieceLowerLeft->y = (float)curLowerRightPieceY1 + (float)(lowerRightPieceHeightOf1Here = rect->height) - 8.0f + 8.0f;
            curLowerRightPieceLowerLeft->z = depth;
            curLowerRightPieceLowerLeft->rhw = 0x3f800000;
            curLowerRightPieceLowerLeft->colour = -0x7f000001;
            curLowerRightPieceLowerLeft->specular = -0x1000000;
            curLowerRightPieceLowerLeft->u = *(int *)&oneTextureX;
            *(float *)&curLowerRightPieceLowerLeft->v = textureYNow + textureHeightHeld;
            lowerRightPieceUpperRight = windowFrameTexture->currentVertices + 2;
            myLowerRightPieceX2 = rect->x;
            lowerRightPieceUpperRight->x = (float)myLowerRightPieceX2 + (float)(lowerRightPieceUpperRightWidthUsed = rect->width) - 8.0f + 8.0f;
            lowerRightPieceYOf2 = rect->y;
            lowerRightPieceUpperRight->y = (float)lowerRightPieceYOf2 + (float)(ownLowerRightPieceHeight2 = rect->height) - 8.0f;
            lowerRightPieceUpperRight->z = depth;
            lowerRightPieceUpperRight->rhw = 0x3f800000;
            lowerRightPieceUpperRight->colour = -0x7f000001;
            lowerRightPieceUpperRight->specular = -0x1000000;
            *(float *)&lowerRightPieceUpperRight->u = oneTextureX + onePartWidth;
            lowerRightPieceUpperRight->v = *(int *)&textureYNow;
            lowerRightPieceCorner3 = windowFrameTexture->currentVertices + 3;
            lowerRightPieceLowerRightXUsed = rect->x;
            lowerRightPieceCorner3->x = (float)lowerRightPieceLowerRightXUsed + (float)(lowerRightPieceWidthOf3Held = rect->width) - 8.0f + 8.0f;
            lowerRightPieceYOf3Here = rect->y;
            lowerRightPieceCorner3->y = (float)lowerRightPieceYOf3Here + (float)(thisLowerRightPieceHeightOf3 = rect->height) - 8.0f + 8.0f;
            lowerRightPieceCorner3->z = depth;
            lowerRightPieceCorner3->rhw = 0x3f800000;
            lowerRightPieceCorner3->colour = -0x7f000001;
            lowerRightPieceCorner3->specular = -0x1000000;
            *(float *)&lowerRightPieceCorner3->u = oneTextureX + onePartWidth;
            *(float *)&lowerRightPieceCorner3->v = textureYNow + textureHeightHeld;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
        }
        if (rect->width > 12 && rect->height > 12) {
            curInnerX = rect->x + 6;
            myGroundY = rect->y + 6;
            groundWidthHeld = rect->width - 12;
            innerHeightValue = rect->height - 12;
            if (windowSeeThrough) {
                if (ReserveSpritePrimitives(1, blendedShapes)) {
                    ownClearGroundVertex0 = blendedShapes->currentVertices;
                    ownClearGroundVertex0->x = (float)curInnerX;
                    ownClearGroundVertex0->y = (float)myGroundY;
                    ownClearGroundVertex0->z = depth;
                    ownClearGroundVertex0->rhw = 0x3f800000;
                    ownClearGroundVertex0->colour = windowColours[0];
                    ownClearGroundVertex0->specular = -0x1000000;
                    oneClearGroundVertex1 = blendedShapes->currentVertices + 1;
                    oneClearGroundVertex1->x = (float)curInnerX;
                    oneClearGroundVertex1->y = (float)myGroundY + (float)innerHeightValue;
                    oneClearGroundVertex1->z = depth;
                    oneClearGroundVertex1->rhw = 0x3f800000;
                    oneClearGroundVertex1->colour = windowColourLowerLeft;
                    oneClearGroundVertex1->specular = -0x1000000;
                    clearGroundUpperRightNow = blendedShapes->currentVertices + 2;
                    clearGroundUpperRightNow->x = (float)curInnerX + (float)groundWidthHeld;
                    clearGroundUpperRightNow->y = (float)myGroundY;
                    clearGroundUpperRightNow->z = depth;
                    clearGroundUpperRightNow->rhw = 0x3f800000;
                    clearGroundUpperRightNow->colour = windowColourUpperRight;
                    clearGroundUpperRightNow->specular = -0x1000000;
                    clearGroundLowerRightRef = blendedShapes->currentVertices + 3;
                    clearGroundLowerRightRef->x = (float)curInnerX + (float)groundWidthHeld;
                    clearGroundLowerRightRef->y = (float)myGroundY + (float)innerHeightValue;
                    clearGroundLowerRightRef->z = depth;
                    clearGroundLowerRightRef->rhw = 0x3f800000;
                    clearGroundLowerRightRef->colour = windowColourLowerRight;
                    clearGroundLowerRightRef->specular = -0x1000000;
                }
            } else {
                if (ReserveSpritePrimitives(1, opaqueShapes)) {
                    curSolidGroundCorner0 = opaqueShapes->currentVertices;
                    curSolidGroundCorner0->x = (float)curInnerX;
                    curSolidGroundCorner0->y = (float)myGroundY;
                    curSolidGroundCorner0->z = depth;
                    curSolidGroundCorner0->rhw = 0x3f800000;
                    curSolidGroundCorner0->colour = windowColours[0];
                    curSolidGroundCorner0->specular = -0x1000000;
                    curSolidGroundLowerLeft = opaqueShapes->currentVertices + 1;
                    curSolidGroundLowerLeft->x = (float)curInnerX;
                    curSolidGroundLowerLeft->y = (float)myGroundY + (float)innerHeightValue;
                    curSolidGroundLowerLeft->z = depth;
                    curSolidGroundLowerLeft->rhw = 0x3f800000;
                    curSolidGroundLowerLeft->colour = windowColourLowerLeft;
                    curSolidGroundLowerLeft->specular = -0x1000000;
                    mySolidGroundCorner2 = opaqueShapes->currentVertices + 2;
                    mySolidGroundCorner2->x = (float)curInnerX + (float)groundWidthHeld;
                    mySolidGroundCorner2->y = (float)myGroundY;
                    mySolidGroundCorner2->z = depth;
                    mySolidGroundCorner2->rhw = 0x3f800000;
                    mySolidGroundCorner2->colour = windowColourUpperRight;
                    mySolidGroundCorner2->specular = -0x1000000;
                    solidGroundVertex3 = opaqueShapes->currentVertices + 3;
                    solidGroundVertex3->x = (float)curInnerX + (float)groundWidthHeld;
                    solidGroundVertex3->y = (float)myGroundY + (float)innerHeightValue;
                    solidGroundVertex3->z = depth;
                    solidGroundVertex3->rhw = 0x3f800000;
                    solidGroundVertex3->colour = windowColourLowerRight;
                    solidGroundVertex3->specular = -0x1000000;
                }
            }
        }
    }
}

/* WHAT IT DOES: Draws the window of a short menu message on the 320 by 240 screen.
 * HOW: Works as DrawMenuWindowLow: eight pieces of frame, 4 pixels thick, and a ground 3 pixels
 *      inside with a window colour at each corner. The ground has the same depth as the frame.
 *      Does nothing while the menu may not draw.
 * Entry: the rectangle, depth.
 * Exit: nothing. */
/* @implements 0x006E9652 ff7 DrawMessageWindowLow */
void DrawMessageWindowLow(MenuRects *rect, int depth)
{
    int thisLowerRightPieceHeightOf3;
    int lowerRightPieceWidthOf3Held;
    int ownLowerRightPieceHeight2;
    int lowerRightPieceUpperRightWidthUsed;
    int lowerRightPieceHeightOf1Here;
    int curLowerRightPieceWidthOf1;
    int lowerRightPieceHeightOf0;
    int ownLowerRightPieceWidthOf0;
    int lowerLeftPieceLowerRightHeight;
    int lower_left_piece_height_of2;
    int lowerLeftPieceLowerLeftHeight;
    int lowerLeftPieceHeight0;
    int upperRightPieceWidth3;
    int upperRightPieceWidth2Word;
    int myUpperRightPieceWidth1;
    int upperRightPieceWidthOf0;
    int thisLeftEdgeHeight3;
    int curLeftEdgeHeight1;
    int rightEdgeHeightOf3;
    int right_edge_lower_right_width;
    int rightEdgeWidth2;
    int rightEdgeHeight1Value;
    int oneRightEdgeWidth1;
    int rightEdgeWidthOf0;
    int bottomEdgeHeightOf3;
    int theBottomEdgeWidth3;
    int bottomEdgeHeight2;
    int ownBottomEdgeWidth2;
    int bottomEdgeHeight1Used;
    int bottomEdgeHeightOf0;
    int topEdgeWidth3Held;
    int topEdgeWidth2;
    ScreenVertex *solidGroundLowerRight;
    ScreenVertex *ownSolidGroundCorner2;
    ScreenVertex *oneSolidGroundLowerLeft;
    ScreenVertex *solidGroundUpperLeftHere;
    ScreenVertex *myClearGroundLowerRight;
    ScreenVertex *myClearGroundCorner2;
    ScreenVertex *clearGroundLowerLeftHeld;
    ScreenVertex *clearGroundUpperLeftUsed;
    ScreenVertex *lowerRightPieceLowerRight;
    ScreenVertex *lowerRightPieceCorner2Used;
    ScreenVertex *lowerRightPieceLowerLeft;
    ScreenVertex *lowerRightPieceUpperLeftHere;
    ScreenVertex *oneLowerLeftPieceLowerRight;
    ScreenVertex *lowerLeftPieceUpperRightHeld;
    ScreenVertex *theLowerLeftPieceLowerLeft;
    ScreenVertex *lowerLeftPieceUpperLeft;
    ScreenVertex *upperRightPieceLowerRight;
    ScreenVertex *upperRightPieceCorner2;
    ScreenVertex *upperRightPieceCorner1;
    ScreenVertex *theUpperRightPieceUpperLeft;
    ScreenVertex *upperLeftPieceLowerRightUsed;
    ScreenVertex *upperLeftPieceVertex2;
    ScreenVertex *upperLeftPieceLowerLeftHeld;
    ScreenVertex *upperLeftPieceVertex0;
    ScreenVertex *leftEdgeLowerRight;
    ScreenVertex *leftEdgeCorner2;
    ScreenVertex *leftEdgeLowerLeft;
    ScreenVertex *theLeftEdgeUpperLeft;
    ScreenVertex *rightEdgeVertex3;
    ScreenVertex *rightEdgeUpperRight;
    ScreenVertex *rightEdgeVertex1;
    ScreenVertex *rightEdgeCorner0;
    ScreenVertex *bottomEdgeLowerRight;
    ScreenVertex *bottomEdgeUpperRightPointer;
    ScreenVertex *thisBottomEdgeLowerLeft;
    ScreenVertex *thisBottomEdgeUpperLeft;
    ScreenVertex *topEdgeLowerRight;
    ScreenVertex *topEdgeUpperRight;
    ScreenVertex *thisTopEdgeLowerLeft;
    ScreenVertex *theTopEdgeCorner0;
    float partHeightValue;
    float partWidth;
    float textureYHeld;
    float textureXKept;
    int innerY;
    int groundXHere;
    int theGroundHeight;
    int innerWidth;
    int screenY;
    int theFrameX;

    if (!IsMenuDrawing()) {
    } else {
        theFrameX = rect->x + menuOriginX;
        screenY = rect->y + menuOriginY;
        if (rect->width > 8 && ReserveSpritePrimitives(2, windowFrameTexture)) {
            textureXKept = 0.0f;
            textureYHeld = 0.875f;
            partWidth = 0.03125f;
            partHeightValue = 0.015625f;
            theTopEdgeCorner0 = windowFrameTexture->currentVertices;
            theTopEdgeCorner0->x = (float)theFrameX + 4.0f;
            theTopEdgeCorner0->y = (float)screenY;
            theTopEdgeCorner0->z = depth;
            theTopEdgeCorner0->rhw = 0x3f800000;
            theTopEdgeCorner0->colour = -0x7f000001;
            theTopEdgeCorner0->specular = -0x1000000;
            theTopEdgeCorner0->u = *(int *)&textureXKept;
            theTopEdgeCorner0->v = *(int *)&textureYHeld;
            thisTopEdgeLowerLeft = windowFrameTexture->currentVertices + 1;
            thisTopEdgeLowerLeft->x = (float)theFrameX + 4.0f;
            thisTopEdgeLowerLeft->y = (float)screenY + 4.0f;
            thisTopEdgeLowerLeft->z = depth;
            thisTopEdgeLowerLeft->rhw = 0x3f800000;
            thisTopEdgeLowerLeft->colour = -0x7f000001;
            thisTopEdgeLowerLeft->specular = -0x1000000;
            thisTopEdgeLowerLeft->u = *(int *)&textureXKept;
            *(float *)&thisTopEdgeLowerLeft->v = textureYHeld + partHeightValue;
            topEdgeUpperRight = windowFrameTexture->currentVertices + 2;
            topEdgeUpperRight->x = (float)theFrameX + 4.0f + (float)(topEdgeWidth2 = rect->width) - 8.0f;
            topEdgeUpperRight->y = (float)screenY;
            topEdgeUpperRight->z = depth;
            topEdgeUpperRight->rhw = 0x3f800000;
            topEdgeUpperRight->colour = -0x7f000001;
            topEdgeUpperRight->specular = -0x1000000;
            *(float *)&topEdgeUpperRight->u = textureXKept + partWidth;
            topEdgeUpperRight->v = *(int *)&textureYHeld;
            topEdgeLowerRight = windowFrameTexture->currentVertices + 3;
            topEdgeLowerRight->x = (float)theFrameX + 4.0f + (float)(topEdgeWidth3Held = rect->width) - 8.0f;
            topEdgeLowerRight->y = (float)screenY + 4.0f;
            topEdgeLowerRight->z = depth;
            topEdgeLowerRight->rhw = 0x3f800000;
            topEdgeLowerRight->colour = -0x7f000001;
            topEdgeLowerRight->specular = -0x1000000;
            *(float *)&topEdgeLowerRight->u = textureXKept + partWidth;
            *(float *)&topEdgeLowerRight->v = textureYHeld + partHeightValue;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            textureXKept = 0.0625f;
            textureYHeld = 0.921875f;
            partWidth = 0.03125f;
            partHeightValue = 0.015625f;
            thisBottomEdgeUpperLeft = windowFrameTexture->currentVertices;
            thisBottomEdgeUpperLeft->x = (float)theFrameX + 4.0f;
            thisBottomEdgeUpperLeft->y = (float)screenY + (float)(bottomEdgeHeightOf0 = rect->height) - 4.0f;
            thisBottomEdgeUpperLeft->z = depth;
            thisBottomEdgeUpperLeft->rhw = 0x3f800000;
            thisBottomEdgeUpperLeft->colour = -0x7f000001;
            thisBottomEdgeUpperLeft->specular = -0x1000000;
            thisBottomEdgeUpperLeft->u = *(int *)&textureXKept;
            thisBottomEdgeUpperLeft->v = *(int *)&textureYHeld;
            thisBottomEdgeLowerLeft = windowFrameTexture->currentVertices + 1;
            thisBottomEdgeLowerLeft->x = (float)theFrameX + 4.0f;
            thisBottomEdgeLowerLeft->y = (float)screenY + (float)(bottomEdgeHeight1Used = rect->height) - 4.0f + 4.0f;
            thisBottomEdgeLowerLeft->z = depth;
            thisBottomEdgeLowerLeft->rhw = 0x3f800000;
            thisBottomEdgeLowerLeft->colour = -0x7f000001;
            thisBottomEdgeLowerLeft->specular = -0x1000000;
            thisBottomEdgeLowerLeft->u = *(int *)&textureXKept;
            *(float *)&thisBottomEdgeLowerLeft->v = textureYHeld + partHeightValue;
            bottomEdgeUpperRightPointer = windowFrameTexture->currentVertices + 2;
            bottomEdgeUpperRightPointer->x = (float)theFrameX + 4.0f + (float)(ownBottomEdgeWidth2 = rect->width) - 8.0f;
            bottomEdgeUpperRightPointer->y = (float)screenY + (float)(bottomEdgeHeight2 = rect->height) - 4.0f;
            bottomEdgeUpperRightPointer->z = depth;
            bottomEdgeUpperRightPointer->rhw = 0x3f800000;
            bottomEdgeUpperRightPointer->colour = -0x7f000001;
            bottomEdgeUpperRightPointer->specular = -0x1000000;
            *(float *)&bottomEdgeUpperRightPointer->u = textureXKept + partWidth;
            bottomEdgeUpperRightPointer->v = *(int *)&textureYHeld;
            bottomEdgeLowerRight = windowFrameTexture->currentVertices + 3;
            bottomEdgeLowerRight->x = (float)theFrameX + 4.0f + (float)(theBottomEdgeWidth3 = rect->width) - 8.0f;
            bottomEdgeLowerRight->y = (float)screenY + (float)(bottomEdgeHeightOf3 = rect->height) - 4.0f + 4.0f;
            bottomEdgeLowerRight->z = depth;
            bottomEdgeLowerRight->rhw = 0x3f800000;
            bottomEdgeLowerRight->colour = -0x7f000001;
            bottomEdgeLowerRight->specular = -0x1000000;
            *(float *)&bottomEdgeLowerRight->u = textureXKept + partWidth;
            *(float *)&bottomEdgeLowerRight->v = textureYHeld + partHeightValue;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
        }
        if (rect->height > 8 && ReserveSpritePrimitives(2, windowFrameTexture)) {
            textureXKept = 0.109375f;
            textureYHeld = 0.9375f;
            partWidth = 0.015625f;
            partHeightValue = 0.03125f;
            rightEdgeCorner0 = windowFrameTexture->currentVertices;
            rightEdgeCorner0->x = (float)theFrameX + (float)(rightEdgeWidthOf0 = rect->width) - 4.0f;
            rightEdgeCorner0->y = (float)screenY + 4.0f;
            rightEdgeCorner0->z = depth;
            rightEdgeCorner0->rhw = 0x3f800000;
            rightEdgeCorner0->colour = -0x7f000001;
            rightEdgeCorner0->specular = -0x1000000;
            rightEdgeCorner0->u = *(int *)&textureXKept;
            rightEdgeCorner0->v = *(int *)&textureYHeld;
            rightEdgeVertex1 = windowFrameTexture->currentVertices + 1;
            rightEdgeVertex1->x = (float)theFrameX + (float)(oneRightEdgeWidth1 = rect->width) - 4.0f;
            rightEdgeVertex1->y = (float)screenY + 4.0f + (float)(rightEdgeHeight1Value = rect->height) - 8.0f;
            rightEdgeVertex1->z = depth;
            rightEdgeVertex1->rhw = 0x3f800000;
            rightEdgeVertex1->colour = -0x7f000001;
            rightEdgeVertex1->specular = -0x1000000;
            rightEdgeVertex1->u = *(int *)&textureXKept;
            *(float *)&rightEdgeVertex1->v = textureYHeld + partHeightValue;
            rightEdgeUpperRight = windowFrameTexture->currentVertices + 2;
            rightEdgeUpperRight->x = (float)theFrameX + (float)(rightEdgeWidth2 = rect->width) - 4.0f + 4.0f;
            rightEdgeUpperRight->y = (float)screenY + 4.0f;
            rightEdgeUpperRight->z = depth;
            rightEdgeUpperRight->rhw = 0x3f800000;
            rightEdgeUpperRight->colour = -0x7f000001;
            rightEdgeUpperRight->specular = -0x1000000;
            *(float *)&rightEdgeUpperRight->u = textureXKept + partWidth;
            rightEdgeUpperRight->v = *(int *)&textureYHeld;
            rightEdgeVertex3 = windowFrameTexture->currentVertices + 3;
            rightEdgeVertex3->x = (float)theFrameX + (float)(right_edge_lower_right_width = rect->width) - 4.0f + 4.0f;
            rightEdgeVertex3->y = (float)screenY + 4.0f + (float)(rightEdgeHeightOf3 = rect->height) - 8.0f;
            rightEdgeVertex3->z = depth;
            rightEdgeVertex3->rhw = 0x3f800000;
            rightEdgeVertex3->colour = -0x7f000001;
            rightEdgeVertex3->specular = -0x1000000;
            *(float *)&rightEdgeVertex3->u = textureXKept + partWidth;
            *(float *)&rightEdgeVertex3->v = textureYHeld + partHeightValue;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            textureXKept = 0.0f;
            textureYHeld = 0.921875f;
            partWidth = 0.015625f;
            partHeightValue = 0.03125f;
            theLeftEdgeUpperLeft = windowFrameTexture->currentVertices;
            theLeftEdgeUpperLeft->x = (float)theFrameX;
            theLeftEdgeUpperLeft->y = (float)screenY + 4.0f;
            theLeftEdgeUpperLeft->z = depth;
            theLeftEdgeUpperLeft->rhw = 0x3f800000;
            theLeftEdgeUpperLeft->colour = -0x7f000001;
            theLeftEdgeUpperLeft->specular = -0x1000000;
            theLeftEdgeUpperLeft->u = *(int *)&textureXKept;
            theLeftEdgeUpperLeft->v = *(int *)&textureYHeld;
            leftEdgeLowerLeft = windowFrameTexture->currentVertices + 1;
            leftEdgeLowerLeft->x = (float)theFrameX;
            leftEdgeLowerLeft->y = (float)screenY + 4.0f + (float)(curLeftEdgeHeight1 = rect->height) - 8.0f;
            leftEdgeLowerLeft->z = depth;
            leftEdgeLowerLeft->rhw = 0x3f800000;
            leftEdgeLowerLeft->colour = -0x7f000001;
            leftEdgeLowerLeft->specular = -0x1000000;
            leftEdgeLowerLeft->u = *(int *)&textureXKept;
            *(float *)&leftEdgeLowerLeft->v = textureYHeld + partHeightValue;
            leftEdgeCorner2 = windowFrameTexture->currentVertices + 2;
            leftEdgeCorner2->x = (float)theFrameX + 4.0f;
            leftEdgeCorner2->y = (float)screenY + 4.0f;
            leftEdgeCorner2->z = depth;
            leftEdgeCorner2->rhw = 0x3f800000;
            leftEdgeCorner2->colour = -0x7f000001;
            leftEdgeCorner2->specular = -0x1000000;
            *(float *)&leftEdgeCorner2->u = textureXKept + partWidth;
            leftEdgeCorner2->v = *(int *)&textureYHeld;
            leftEdgeLowerRight = windowFrameTexture->currentVertices + 3;
            leftEdgeLowerRight->x = (float)theFrameX + 4.0f;
            leftEdgeLowerRight->y = (float)screenY + 4.0f + (float)(thisLeftEdgeHeight3 = rect->height) - 8.0f;
            leftEdgeLowerRight->z = depth;
            leftEdgeLowerRight->rhw = 0x3f800000;
            leftEdgeLowerRight->colour = -0x7f000001;
            leftEdgeLowerRight->specular = -0x1000000;
            *(float *)&leftEdgeLowerRight->u = textureXKept + partWidth;
            *(float *)&leftEdgeLowerRight->v = textureYHeld + partHeightValue;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
        }
        if (ReserveSpritePrimitives(4, windowFrameTexture)) {
            partHeightValue = 0.015625f;
            partWidth = partHeightValue;
            textureXKept = 0.0f;
            textureYHeld = 0.90625f;
            upperLeftPieceVertex0 = windowFrameTexture->currentVertices;
            upperLeftPieceVertex0->x = (float)theFrameX;
            upperLeftPieceVertex0->y = (float)screenY;
            upperLeftPieceVertex0->z = depth;
            upperLeftPieceVertex0->rhw = 0x3f800000;
            upperLeftPieceVertex0->colour = -0x7f000001;
            upperLeftPieceVertex0->specular = -0x1000000;
            upperLeftPieceVertex0->u = *(int *)&textureXKept;
            upperLeftPieceVertex0->v = *(int *)&textureYHeld;
            upperLeftPieceLowerLeftHeld = windowFrameTexture->currentVertices + 1;
            upperLeftPieceLowerLeftHeld->x = (float)theFrameX;
            upperLeftPieceLowerLeftHeld->y = (float)screenY + 4.0f;
            upperLeftPieceLowerLeftHeld->z = depth;
            upperLeftPieceLowerLeftHeld->rhw = 0x3f800000;
            upperLeftPieceLowerLeftHeld->colour = -0x7f000001;
            upperLeftPieceLowerLeftHeld->specular = -0x1000000;
            upperLeftPieceLowerLeftHeld->u = *(int *)&textureXKept;
            *(float *)&upperLeftPieceLowerLeftHeld->v = textureYHeld + partHeightValue;
            upperLeftPieceVertex2 = windowFrameTexture->currentVertices + 2;
            upperLeftPieceVertex2->x = (float)theFrameX + 4.0f;
            upperLeftPieceVertex2->y = (float)screenY;
            upperLeftPieceVertex2->z = depth;
            upperLeftPieceVertex2->rhw = 0x3f800000;
            upperLeftPieceVertex2->colour = -0x7f000001;
            upperLeftPieceVertex2->specular = -0x1000000;
            *(float *)&upperLeftPieceVertex2->u = textureXKept + partWidth;
            upperLeftPieceVertex2->v = *(int *)&textureYHeld;
            upperLeftPieceLowerRightUsed = windowFrameTexture->currentVertices + 3;
            upperLeftPieceLowerRightUsed->x = (float)theFrameX + 4.0f;
            upperLeftPieceLowerRightUsed->y = (float)screenY + 4.0f;
            upperLeftPieceLowerRightUsed->z = depth;
            upperLeftPieceLowerRightUsed->rhw = 0x3f800000;
            upperLeftPieceLowerRightUsed->colour = -0x7f000001;
            upperLeftPieceLowerRightUsed->specular = -0x1000000;
            *(float *)&upperLeftPieceLowerRightUsed->u = textureXKept + partWidth;
            *(float *)&upperLeftPieceLowerRightUsed->v = textureYHeld + partHeightValue;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            textureXKept = 0.046875f;
            theUpperRightPieceUpperLeft = windowFrameTexture->currentVertices;
            theUpperRightPieceUpperLeft->x = (float)theFrameX + (float)(upperRightPieceWidthOf0 = rect->width) - 4.0f;
            theUpperRightPieceUpperLeft->y = (float)screenY;
            theUpperRightPieceUpperLeft->z = depth;
            theUpperRightPieceUpperLeft->rhw = 0x3f800000;
            theUpperRightPieceUpperLeft->colour = -0x7f000001;
            theUpperRightPieceUpperLeft->specular = -0x1000000;
            theUpperRightPieceUpperLeft->u = *(int *)&textureXKept;
            theUpperRightPieceUpperLeft->v = *(int *)&textureYHeld;
            upperRightPieceCorner1 = windowFrameTexture->currentVertices + 1;
            upperRightPieceCorner1->x = (float)theFrameX + (float)(myUpperRightPieceWidth1 = rect->width) - 4.0f;
            upperRightPieceCorner1->y = (float)screenY + 4.0f;
            upperRightPieceCorner1->z = depth;
            upperRightPieceCorner1->rhw = 0x3f800000;
            upperRightPieceCorner1->colour = -0x7f000001;
            upperRightPieceCorner1->specular = -0x1000000;
            upperRightPieceCorner1->u = *(int *)&textureXKept;
            *(float *)&upperRightPieceCorner1->v = textureYHeld + partHeightValue;
            upperRightPieceCorner2 = windowFrameTexture->currentVertices + 2;
            upperRightPieceCorner2->x = (float)theFrameX + (float)(upperRightPieceWidth2Word = rect->width) - 4.0f + 4.0f;
            upperRightPieceCorner2->y = (float)screenY;
            upperRightPieceCorner2->z = depth;
            upperRightPieceCorner2->rhw = 0x3f800000;
            upperRightPieceCorner2->colour = -0x7f000001;
            upperRightPieceCorner2->specular = -0x1000000;
            *(float *)&upperRightPieceCorner2->u = textureXKept + partWidth;
            upperRightPieceCorner2->v = *(int *)&textureYHeld;
            upperRightPieceLowerRight = windowFrameTexture->currentVertices + 3;
            upperRightPieceLowerRight->x = (float)theFrameX + (float)(upperRightPieceWidth3 = rect->width) - 4.0f + 4.0f;
            upperRightPieceLowerRight->y = (float)screenY + 4.0f;
            upperRightPieceLowerRight->z = depth;
            upperRightPieceLowerRight->rhw = 0x3f800000;
            upperRightPieceLowerRight->colour = -0x7f000001;
            upperRightPieceLowerRight->specular = -0x1000000;
            *(float *)&upperRightPieceLowerRight->u = textureXKept + partWidth;
            *(float *)&upperRightPieceLowerRight->v = textureYHeld + partHeightValue;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            textureXKept = 0.0625f;
            textureYHeld = 0.890625f;
            lowerLeftPieceUpperLeft = windowFrameTexture->currentVertices;
            lowerLeftPieceUpperLeft->x = (float)theFrameX;
            lowerLeftPieceUpperLeft->y = (float)screenY + (float)(lowerLeftPieceHeight0 = rect->height) - 4.0f;
            lowerLeftPieceUpperLeft->z = depth;
            lowerLeftPieceUpperLeft->rhw = 0x3f800000;
            lowerLeftPieceUpperLeft->colour = -0x7f000001;
            lowerLeftPieceUpperLeft->specular = -0x1000000;
            lowerLeftPieceUpperLeft->u = *(int *)&textureXKept;
            lowerLeftPieceUpperLeft->v = *(int *)&textureYHeld;
            theLowerLeftPieceLowerLeft = windowFrameTexture->currentVertices + 1;
            theLowerLeftPieceLowerLeft->x = (float)theFrameX;
            theLowerLeftPieceLowerLeft->y = (float)screenY + (float)(lowerLeftPieceLowerLeftHeight = rect->height) - 4.0f + 4.0f;
            theLowerLeftPieceLowerLeft->z = depth;
            theLowerLeftPieceLowerLeft->rhw = 0x3f800000;
            theLowerLeftPieceLowerLeft->colour = -0x7f000001;
            theLowerLeftPieceLowerLeft->specular = -0x1000000;
            theLowerLeftPieceLowerLeft->u = *(int *)&textureXKept;
            *(float *)&theLowerLeftPieceLowerLeft->v = textureYHeld + partHeightValue;
            lowerLeftPieceUpperRightHeld = windowFrameTexture->currentVertices + 2;
            lowerLeftPieceUpperRightHeld->x = (float)theFrameX + 4.0f;
            lowerLeftPieceUpperRightHeld->y = (float)screenY + (float)(lower_left_piece_height_of2 = rect->height) - 4.0f;
            lowerLeftPieceUpperRightHeld->z = depth;
            lowerLeftPieceUpperRightHeld->rhw = 0x3f800000;
            lowerLeftPieceUpperRightHeld->colour = -0x7f000001;
            lowerLeftPieceUpperRightHeld->specular = -0x1000000;
            *(float *)&lowerLeftPieceUpperRightHeld->u = textureXKept + partWidth;
            lowerLeftPieceUpperRightHeld->v = *(int *)&textureYHeld;
            oneLowerLeftPieceLowerRight = windowFrameTexture->currentVertices + 3;
            oneLowerLeftPieceLowerRight->x = (float)theFrameX + 4.0f;
            oneLowerLeftPieceLowerRight->y = (float)screenY + (float)(lowerLeftPieceLowerRightHeight = rect->height) - 4.0f + 4.0f;
            oneLowerLeftPieceLowerRight->z = depth;
            oneLowerLeftPieceLowerRight->rhw = 0x3f800000;
            oneLowerLeftPieceLowerRight->colour = -0x7f000001;
            oneLowerLeftPieceLowerRight->specular = -0x1000000;
            *(float *)&oneLowerLeftPieceLowerRight->u = textureXKept + partWidth;
            *(float *)&oneLowerLeftPieceLowerRight->v = textureYHeld + partHeightValue;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
            *(int *)((char *)windowFrameTexture + 112) += windowFrameTexture->vertexBytes;
            windowFrameTexture->currentPalette++;
            textureXKept = 0.109375f;
            lowerRightPieceUpperLeftHere = windowFrameTexture->currentVertices;
            lowerRightPieceUpperLeftHere->x = (float)theFrameX + (float)(ownLowerRightPieceWidthOf0 = rect->width) - 4.0f;
            lowerRightPieceUpperLeftHere->y = (float)screenY + (float)(lowerRightPieceHeightOf0 = rect->height) - 4.0f;
            lowerRightPieceUpperLeftHere->z = depth;
            lowerRightPieceUpperLeftHere->rhw = 0x3f800000;
            lowerRightPieceUpperLeftHere->colour = -0x7f000001;
            lowerRightPieceUpperLeftHere->specular = -0x1000000;
            lowerRightPieceUpperLeftHere->u = *(int *)&textureXKept;
            lowerRightPieceUpperLeftHere->v = *(int *)&textureYHeld;
            lowerRightPieceLowerLeft = windowFrameTexture->currentVertices + 1;
            lowerRightPieceLowerLeft->x = (float)theFrameX + (float)(curLowerRightPieceWidthOf1 = rect->width) - 4.0f;
            lowerRightPieceLowerLeft->y = (float)screenY + (float)(lowerRightPieceHeightOf1Here = rect->height) - 4.0f + 4.0f;
            lowerRightPieceLowerLeft->z = depth;
            lowerRightPieceLowerLeft->rhw = 0x3f800000;
            lowerRightPieceLowerLeft->colour = -0x7f000001;
            lowerRightPieceLowerLeft->specular = -0x1000000;
            lowerRightPieceLowerLeft->u = *(int *)&textureXKept;
            *(float *)&lowerRightPieceLowerLeft->v = textureYHeld + partHeightValue;
            lowerRightPieceCorner2Used = windowFrameTexture->currentVertices + 2;
            lowerRightPieceCorner2Used->x = (float)theFrameX + (float)(lowerRightPieceUpperRightWidthUsed = rect->width) - 4.0f + 4.0f;
            lowerRightPieceCorner2Used->y = (float)screenY + (float)(ownLowerRightPieceHeight2 = rect->height) - 4.0f;
            lowerRightPieceCorner2Used->z = depth;
            lowerRightPieceCorner2Used->rhw = 0x3f800000;
            lowerRightPieceCorner2Used->colour = -0x7f000001;
            lowerRightPieceCorner2Used->specular = -0x1000000;
            *(float *)&lowerRightPieceCorner2Used->u = textureXKept + partWidth;
            lowerRightPieceCorner2Used->v = *(int *)&textureYHeld;
            lowerRightPieceLowerRight = windowFrameTexture->currentVertices + 3;
            lowerRightPieceLowerRight->x = (float)theFrameX + (float)(lowerRightPieceWidthOf3Held = rect->width) - 4.0f + 4.0f;
            lowerRightPieceLowerRight->y = (float)screenY + (float)(thisLowerRightPieceHeightOf3 = rect->height) - 4.0f + 4.0f;
            lowerRightPieceLowerRight->z = depth;
            lowerRightPieceLowerRight->rhw = 0x3f800000;
            lowerRightPieceLowerRight->colour = -0x7f000001;
            lowerRightPieceLowerRight->specular = -0x1000000;
            *(float *)&lowerRightPieceLowerRight->u = textureXKept + partWidth;
            *(float *)&lowerRightPieceLowerRight->v = textureYHeld + partHeightValue;
            *windowFrameTexture->currentPalette = 0;
            windowFrameTexture->lastPalette = 0;
        }
        if (rect->width > 6 && rect->height > 6) {
            groundXHere = theFrameX + 3;
            innerY = screenY + 3;
            innerWidth = rect->width - 6;
            theGroundHeight = rect->height - 6;
            if (windowSeeThrough) {
                if (ReserveSpritePrimitives(1, blendedShapes)) {
                    clearGroundUpperLeftUsed = blendedShapes->currentVertices;
                    clearGroundUpperLeftUsed->x = (float)groundXHere;
                    clearGroundUpperLeftUsed->y = (float)innerY;
                    clearGroundUpperLeftUsed->z = depth;
                    clearGroundUpperLeftUsed->rhw = 0x3f800000;
                    clearGroundUpperLeftUsed->colour = windowColours[0];
                    clearGroundUpperLeftUsed->specular = -0x1000000;
                    clearGroundLowerLeftHeld = blendedShapes->currentVertices + 1;
                    clearGroundLowerLeftHeld->x = (float)groundXHere;
                    clearGroundLowerLeftHeld->y = (float)innerY + (float)theGroundHeight;
                    clearGroundLowerLeftHeld->z = depth;
                    clearGroundLowerLeftHeld->rhw = 0x3f800000;
                    clearGroundLowerLeftHeld->colour = windowColourLowerLeft;
                    clearGroundLowerLeftHeld->specular = -0x1000000;
                    myClearGroundCorner2 = blendedShapes->currentVertices + 2;
                    myClearGroundCorner2->x = (float)groundXHere + (float)innerWidth;
                    myClearGroundCorner2->y = (float)innerY;
                    myClearGroundCorner2->z = depth;
                    myClearGroundCorner2->rhw = 0x3f800000;
                    myClearGroundCorner2->colour = windowColourUpperRight;
                    myClearGroundCorner2->specular = -0x1000000;
                    myClearGroundLowerRight = blendedShapes->currentVertices + 3;
                    myClearGroundLowerRight->x = (float)groundXHere + (float)innerWidth;
                    myClearGroundLowerRight->y = (float)innerY + (float)theGroundHeight;
                    myClearGroundLowerRight->z = depth;
                    myClearGroundLowerRight->rhw = 0x3f800000;
                    myClearGroundLowerRight->colour = windowColourLowerRight;
                    myClearGroundLowerRight->specular = -0x1000000;
                }
            } else {
                if (ReserveSpritePrimitives(1, opaqueShapes)) {
                    solidGroundUpperLeftHere = opaqueShapes->currentVertices;
                    solidGroundUpperLeftHere->x = (float)groundXHere;
                    solidGroundUpperLeftHere->y = (float)innerY;
                    solidGroundUpperLeftHere->z = depth;
                    solidGroundUpperLeftHere->rhw = 0x3f800000;
                    solidGroundUpperLeftHere->colour = windowColours[0];
                    solidGroundUpperLeftHere->specular = -0x1000000;
                    oneSolidGroundLowerLeft = opaqueShapes->currentVertices + 1;
                    oneSolidGroundLowerLeft->x = (float)groundXHere;
                    oneSolidGroundLowerLeft->y = (float)innerY + (float)theGroundHeight;
                    oneSolidGroundLowerLeft->z = depth;
                    oneSolidGroundLowerLeft->rhw = 0x3f800000;
                    oneSolidGroundLowerLeft->colour = windowColourLowerLeft;
                    oneSolidGroundLowerLeft->specular = -0x1000000;
                    ownSolidGroundCorner2 = opaqueShapes->currentVertices + 2;
                    ownSolidGroundCorner2->x = (float)groundXHere + (float)innerWidth;
                    ownSolidGroundCorner2->y = (float)innerY;
                    ownSolidGroundCorner2->z = depth;
                    ownSolidGroundCorner2->rhw = 0x3f800000;
                    ownSolidGroundCorner2->colour = windowColourUpperRight;
                    ownSolidGroundCorner2->specular = -0x1000000;
                    solidGroundLowerRight = opaqueShapes->currentVertices + 3;
                    solidGroundLowerRight->x = (float)groundXHere + (float)innerWidth;
                    solidGroundLowerRight->y = (float)innerY + (float)theGroundHeight;
                    solidGroundLowerRight->z = depth;
                    solidGroundLowerRight->rhw = 0x3f800000;
                    solidGroundLowerRight->colour = windowColourLowerRight;
                    solidGroundLowerRight->specular = -0x1000000;
                }
            }
        }
    }
}

/* WHAT IT DOES: Covers a message window, or the clock in it, with a black box, so that it fades
 *      with the picture.
 * HOW: Adds a box to fadeBoxes at depth 0. Its colour is black, with windowFadeStrength as
 *      transparency.
 * Entry: x, y, width and height on the screen.
 * Exit: nothing. */
/* @implements 0x006EAD51 ff7 DarkenFieldWindow */
void DarkenFieldWindow(int xArg, int yArg, int width, int height)
{
    ScreenVertex *coverCorner3;
    ScreenVertex *coverVertex2;
    ScreenVertex *coverLowerLeft;
    ScreenVertex *coverUpperLeft;
    int depth;
    int colourHere[1];
    int boxHeightNow;
    int boxWidth;

    depth = 0;
    *(u8 *)colourHere = 0;
    *(u8 *)((char *)colourHere + 1) = colourHere[0];
    *(u8 *)((char *)colourHere + 2) = *(u8 *)((char *)colourHere + 1);
    *(u8 *)((char *)colourHere + 3) = windowFadeStrength;
    boxWidth = width;
    boxHeightNow = height;
    if (ReserveSpritePrimitives(1, fadeBoxes)) {
        coverUpperLeft = fadeBoxes->currentVertices;
        coverUpperLeft->x = (float)xArg;
        coverUpperLeft->y = (float)yArg;
        coverUpperLeft->z = depth;
        coverUpperLeft->rhw = 0x3f800000;
        coverUpperLeft->colour = colourHere[0];
        coverUpperLeft->specular = -0x1000000;
        coverLowerLeft = fadeBoxes->currentVertices + 1;
        coverLowerLeft->x = (float)xArg;
        coverLowerLeft->y = (float)yArg + (float)boxHeightNow;
        coverLowerLeft->z = depth;
        coverLowerLeft->rhw = 0x3f800000;
        coverLowerLeft->colour = colourHere[0];
        coverLowerLeft->specular = -0x1000000;
        coverVertex2 = fadeBoxes->currentVertices + 2;
        coverVertex2->x = (float)xArg + (float)boxWidth;
        coverVertex2->y = (float)yArg;
        coverVertex2->z = depth;
        coverVertex2->rhw = 0x3f800000;
        coverVertex2->colour = colourHere[0];
        coverVertex2->specular = -0x1000000;
        coverCorner3 = fadeBoxes->currentVertices + 3;
        coverCorner3->x = (float)xArg + (float)boxWidth;
        coverCorner3->y = (float)yArg + (float)boxHeightNow;
        coverCorner3->z = depth;
        coverCorner3->rhw = 0x3f800000;
        coverCorner3->colour = colourHere[0];
        coverCorner3->specular = -0x1000000;
    }
}

/* WHAT IT DOES: Sets whether the clock in a window is darkened and how strongly windows are.
 * HOW: Stores both. The first is cleared again once the covers are drawn.
 * Entry: whether the clock is darkened, strength of the black from 0 to 255.
 * Exit: nothing. */
/* @implements 0x006EAEBF ff7 SetFieldWindowFade */
void SetFieldWindowFade(int darkenClock, u8 strength)
{
    windowClockFades = darkenClock;
    windowFadeStrength = strength;
}

/* WHAT IT DOES: Turns the darkening of the message windows on or off.
 * HOW: Stores the switch; it is cleared again once all windows are drawn with their covers.
 * Entry: 1 for on, 0 for off.
 * Exit: nothing. */
/* @implements 0x006EAED5 ff7 EnableFieldWindowFade */
void EnableFieldWindowFade(int enabled)
{
    fieldWindowsFade = enabled;
}
