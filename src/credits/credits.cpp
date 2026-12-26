#include "game.h"

/* WHAT IT DOES: Sets how long the present step of the opening waits.
 * HOW: Turns the time into ticks of the clock.
 * Entry: the time in thousandths of a second; the second value is not used.
 * Exit: nothing. */
/* @implements 0x0079B210 ff7 SetCreditsWait */
void SetCreditsWait(double milliseconds, int unusedValue)
{
    creditsWaitTicks = creditsTicksPerMillisecond * milliseconds;
}

/* WHAT IT DOES: Is called when a name has arrived and changes nothing.
 * HOW: Sets the fading of the name to 0 only when it is 0 already.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0079B224 ff7 CheckCreditsNameFade */
void CheckCreditsNameFade(void)
{
    if (!creditsHasArrived) {
    } else if (!creditsNameFade) {
        creditsNameFade = 0;
    }
}

/* WHAT IT DOES: Moves one piece of a picture with names and its shadow on by one step.
 * HOW: The shadow starts first. The name itself starts when the shadow has as far to go as the
 *      name, so both arrive together from different sides. Even pieces move sideways; odd ones
 *      move up or down and start when the shadow of the piece before has as far to go as their
 *      own. The four kinds differ only in the directions: in 0 the shadow goes left and then
 *      up, in 1 right and up, in 2 left and down, in 3 right and down. The test whether both
 *      pieces have arrived compares the second one first, so of the first piece only the shadow
 *      counts.
 * Entry: the number of the piece.
 * Exit: nothing; places and state of the piece are changed. */
/* @implements 0x0079B247 ff7 MoveCreditsPiece */
void MoveCreditsPiece(int piece)
{
    switch (creditsPieces[piece].moveKind) {
    case 0:
        creditsPieces[piece].arrived = 0;
        creditsPieces[piece].shadowX += creditsPieces[piece].shadowStepX;
        if (creditsPieces[piece].shadowX < creditsPieces[piece].shadowEndX) {
            creditsPieces[piece].shadowX = creditsPieces[piece].shadowEndX;
            creditsPieces[piece].arrived = 1;
        }
        if (creditsPieces[piece].shadowX - creditsPieces[piece].shadowEndX <= creditsPieces[piece].nameWay) {
            creditsPieces[piece].nameX += creditsPieces[piece].nameStepX;
            if (creditsPieces[piece].nameX > creditsPieces[piece].nameEndX) {
                creditsPieces[piece].nameX = creditsPieces[piece].nameEndX;
                creditsPieces[piece].arrived |= 2;
            }
        }
        if (creditsPieces[piece].isSecond) {
            creditsPieces[piece].arrived = 0;
            if (creditsPieces[piece - 1].shadowX - creditsPieces[piece - 1].shadowEndX <= creditsPieces[piece].shadowWay) {
                creditsPieces[piece].shadowY += creditsPieces[piece].shadowStepY;
                if (creditsPieces[piece].shadowY < creditsPieces[piece].shadowEndY) {
                    creditsPieces[piece].shadowY = creditsPieces[piece].shadowEndY;
                    creditsPieces[piece].arrived = 1;
                }
                if (creditsPieces[piece].shadowEndY - creditsPieces[piece].shadowY >= creditsPieces[piece].nameWay) {
                    creditsPieces[piece].nameY += creditsPieces[piece].nameStepY;
                    if (creditsPieces[piece].nameY > creditsPieces[piece].nameEndY) {
                        creditsPieces[piece].nameY = creditsPieces[piece].nameEndY;
                        creditsPieces[piece].arrived |= 2;
                    }
                }
                if (creditsPieces[piece - 1].arrived & creditsPieces[piece].arrived == 3) {
                    creditsHasArrived = 1;
                    CheckCreditsNameFade();
                } else {
                    creditsHasArrived = 0;
                }
            }
        }
        break;
    case 1:
        creditsPieces[piece].arrived = 0;
        creditsPieces[piece].shadowX += creditsPieces[piece].shadowStepX;
        if (creditsPieces[piece].shadowX > creditsPieces[piece].shadowEndX) {
            creditsPieces[piece].shadowX = creditsPieces[piece].shadowEndX;
            creditsPieces[piece].arrived = 1;
        }
        if (creditsPieces[piece].shadowEndX - creditsPieces[piece].shadowX <= creditsPieces[piece].nameWay) {
            creditsPieces[piece].nameX += creditsPieces[piece].nameStepX;
            if (creditsPieces[piece].nameX < creditsPieces[piece].nameEndX) {
                creditsPieces[piece].nameX = creditsPieces[piece].nameEndX;
                creditsPieces[piece].arrived |= 2;
            }
        }
        if (creditsPieces[piece].isSecond) {
            creditsPieces[piece].arrived = 0;
            if (creditsPieces[piece - 1].shadowEndX - creditsPieces[piece - 1].shadowX <= creditsPieces[piece].shadowWay) {
                creditsPieces[piece].shadowY += creditsPieces[piece].shadowStepY;
                if (creditsPieces[piece].shadowY < creditsPieces[piece].shadowEndY) {
                    creditsPieces[piece].shadowY = creditsPieces[piece].shadowEndY;
                    creditsPieces[piece].arrived = 1;
                }
                if (creditsPieces[piece].shadowEndY - creditsPieces[piece].shadowY >= creditsPieces[piece].nameWay) {
                    creditsPieces[piece].nameY += creditsPieces[piece].nameStepY;
                    if (creditsPieces[piece].nameY > creditsPieces[piece].nameEndY) {
                        creditsPieces[piece].nameY = creditsPieces[piece].nameEndY;
                        creditsPieces[piece].arrived |= 2;
                    }
                }
                if (creditsPieces[piece - 1].arrived & creditsPieces[piece].arrived == 3) {
                    creditsHasArrived = 1;
                    CheckCreditsNameFade();
                } else {
                    creditsHasArrived = 0;
                }
            }
        }
        break;
    case 2:
        creditsPieces[piece].arrived = 0;
        creditsPieces[piece].shadowX += creditsPieces[piece].shadowStepX;
        if (creditsPieces[piece].shadowX < creditsPieces[piece].shadowEndX) {
            creditsPieces[piece].shadowX = creditsPieces[piece].shadowEndX;
            creditsPieces[piece].arrived = 1;
        }
        if (creditsPieces[piece].shadowX - creditsPieces[piece].shadowEndX <= creditsPieces[piece].nameWay) {
            creditsPieces[piece].nameX += creditsPieces[piece].nameStepX;
            if (creditsPieces[piece].nameX > creditsPieces[piece].nameEndX) {
                creditsPieces[piece].nameX = creditsPieces[piece].nameEndX;
                creditsPieces[piece].arrived |= 2;
            }
        }
        if (creditsPieces[piece].isSecond) {
            creditsPieces[piece].arrived = 0;
            if (creditsPieces[piece - 1].shadowX - creditsPieces[piece - 1].shadowEndX <= creditsPieces[piece].shadowWay) {
                creditsPieces[piece].shadowY += creditsPieces[piece].shadowStepY;
                if (creditsPieces[piece].shadowY > creditsPieces[piece].shadowEndY) {
                    creditsPieces[piece].shadowY = creditsPieces[piece].shadowEndY;
                    creditsPieces[piece].arrived = 1;
                }
                if (creditsPieces[piece].shadowEndY - creditsPieces[piece].shadowY <= creditsPieces[piece].nameWay) {
                    creditsPieces[piece].nameY += creditsPieces[piece].nameStepY;
                    if (creditsPieces[piece].nameY < creditsPieces[piece].nameEndY) {
                        creditsPieces[piece].nameY = creditsPieces[piece].nameEndY;
                        creditsPieces[piece].arrived |= 2;
                    }
                }
                if (creditsPieces[piece - 1].arrived & creditsPieces[piece].arrived == 3) {
                    creditsHasArrived = 1;
                    CheckCreditsNameFade();
                } else {
                    creditsHasArrived = 0;
                }
            }
        }
        break;
    case 3:
        creditsPieces[piece].arrived = 0;
        creditsPieces[piece].shadowX += creditsPieces[piece].shadowStepX;
        if (creditsPieces[piece].shadowX > creditsPieces[piece].shadowEndX) {
            creditsPieces[piece].shadowX = creditsPieces[piece].shadowEndX;
            creditsPieces[piece].arrived = 1;
        }
        if (creditsPieces[piece].shadowEndX - creditsPieces[piece].shadowX <= creditsPieces[piece].nameWay) {
            creditsPieces[piece].nameX += creditsPieces[piece].nameStepX;
            if (creditsPieces[piece].nameX < creditsPieces[piece].nameEndX) {
                creditsPieces[piece].nameX = creditsPieces[piece].nameEndX;
                creditsPieces[piece].arrived |= 2;
            }
        }
        if (creditsPieces[piece].isSecond) {
            creditsPieces[piece].arrived = 0;
            if (creditsPieces[piece - 1].shadowEndX - creditsPieces[piece - 1].shadowX <= creditsPieces[piece].shadowWay) {
                creditsPieces[piece].shadowY += creditsPieces[piece].shadowStepY;
                if (creditsPieces[piece].shadowY > creditsPieces[piece].shadowEndY) {
                    creditsPieces[piece].shadowY = creditsPieces[piece].shadowEndY;
                    creditsPieces[piece].arrived = 1;
                }
                if (creditsPieces[piece].shadowEndY - creditsPieces[piece].shadowY <= creditsPieces[piece].nameWay) {
                    creditsPieces[piece].nameY += creditsPieces[piece].nameStepY;
                    if (creditsPieces[piece].nameY < creditsPieces[piece].nameEndY) {
                        creditsPieces[piece].nameY = creditsPieces[piece].nameEndY;
                        creditsPieces[piece].arrived |= 2;
                    }
                }
                if (creditsPieces[piece - 1].arrived & creditsPieces[piece].arrived == 3) {
                    creditsHasArrived = 1;
                    CheckCreditsNameFade();
                } else {
                    creditsHasArrived = 0;
                }
            }
        }
    }
}

/* WHAT IT DOES: Holds a picture with names and then lets it fade.
 * HOW: Once both pieces have arrived it waits three more frames and then a whole second in one
 *      go. Then the names lose 4 of 255 in a frame. The shadow keeps its strength until the
 *      names are about as weak as it is. After 256 the next picture comes.
 * Entry: the colour of the shadow and the colour of the names.
 * Exit: nothing; both colours are changed. */
/* @implements 0x0079BD0A ff7 FadeCreditsName */
void FadeCreditsName(int *shadowColour, int *nameColour)
{
    u8 nameParts[4];
    int shadowParts[1];

    if (creditsHoldFrames > 3) {
        creditsNameFades = 1;
    }
    if (!creditsHasArrived && !creditsNameFades) {
    } else {
        creditsHoldFrames++;
        if (!creditsHasPaused && creditsNameFades) {
            ((int (*)(int, int))WaitInCredits)(0, 0x408f4000);
            creditsHasPaused = 1;
        }
        shadowParts[0] = *shadowColour;
        *(int *)nameParts = *nameColour;
        if (creditsNameFade > 91) {
            shadowParts[0] = 0;
            *(u8 *)((char *)shadowParts + 3) -= creditsNameFade;
        }
        nameParts[3] -= creditsNameFade;
        nameParts[0] = nameParts[3];
        nameParts[1] = nameParts[0];
        nameParts[2] = nameParts[1];
        *shadowColour = shadowParts[0];
        *nameColour = *(int *)nameParts;
        creditsNameFade += 4;
        if (creditsNameFade > 256) {
            creditsPicture++;
            creditsNameFade = 0;
            creditsHasArrived = 0;
            creditsNameFades = 0;
            creditsHasPaused = creditsNameFades;
            creditsHoldFrames = creditsHasPaused;
        }
    }
}

/* WHAT IT DOES: Draws the present picture with names and moves its pieces on.
 * HOW: Each piece is drawn twice from the same part of its sheet: a black shadow, a little
 *      transparent, and in front of it the names.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0079BE2E ff7 DrawCreditsNames */
void DrawCreditsNames(void)
{
    ScreenVertex *lowerRightOfName;
    ScreenVertex *corner7;
    ScreenVertex *lowerLeftOfName;
    ScreenVertex *upperLeftOfNamePointer;
    ScreenVertex *corner4;
    ScreenVertex *myUpperRightOfShadow;
    ScreenVertex *lowerLeftOfShadow;
    ScreenVertex *corner1Kept;
    float myHeightV;
    float widthU;
    int picture;
    int nameColour;
    int thisShadowColour;
    int depth;
    int screenY;
    int myScreenX;
    int pieceHeight;
    float topV;
    float leftUCur;
    int nameSheet;
    int shadowSheetHere;
    int pieceHeld;

    thisShadowColour = -0x60000000;
    nameColour = -1;
    FadeCreditsName(&thisShadowColour, &nameColour);
    picture = creditsPicture;
    for (pieceHeld = creditsPictures[picture].firstPiece; pieceHeld < creditsPictures[picture].endPiece; pieceHeld++) {
        depth = 0x3dcccccd;
        shadowSheetHere = creditsPieces[pieceHeld].shadowSheet;
        *(int *)&leftUCur = creditsPieces[pieceHeld].textureLeft;
        *(int *)&topV = creditsPieces[pieceHeld].textureTop;
        *(int *)&widthU = creditsPieces[pieceHeld].textureWidth;
        *(int *)&myHeightV = creditsPieces[pieceHeld].textureHeight;
        pieceHeight = creditsPieces[pieceHeld].height;
        if (ReserveSpritePrimitives(1, (DrawingList *)creditsShadowSprites[shadowSheetHere])) {
            myScreenX = creditsPieces[pieceHeld].shadowX + creditsLeft;
            screenY = creditsPieces[pieceHeld].shadowY + creditsTop;
            corner1Kept = (ScreenVertex *)*(int *)((char *)creditsShadowSprites[shadowSheetHere] + 112);
            corner1Kept->x = (float)myScreenX;
            corner1Kept->y = (float)screenY;
            corner1Kept->z = depth;
            corner1Kept->rhw = 0x3f800000;
            corner1Kept->colour = thisShadowColour;
            corner1Kept->specular = -0x1000000;
            corner1Kept->u = *(int *)&leftUCur;
            corner1Kept->v = *(int *)&topV;
            lowerLeftOfShadow = (ScreenVertex *)(*(int *)((char *)creditsShadowSprites[shadowSheetHere] + 112) + 32);
            lowerLeftOfShadow->x = (float)myScreenX;
            lowerLeftOfShadow->y = (float)screenY + (float)pieceHeight;
            lowerLeftOfShadow->z = depth;
            lowerLeftOfShadow->rhw = 0x3f800000;
            lowerLeftOfShadow->colour = thisShadowColour;
            lowerLeftOfShadow->specular = -0x1000000;
            lowerLeftOfShadow->u = *(int *)&leftUCur;
            *(float *)&lowerLeftOfShadow->v = topV + myHeightV;
            myUpperRightOfShadow = (ScreenVertex *)(*(int *)((char *)creditsShadowSprites[shadowSheetHere] + 112) + 64);
            myUpperRightOfShadow->x = (float)myScreenX + (float)creditsPieceWidth;
            myUpperRightOfShadow->y = (float)screenY;
            myUpperRightOfShadow->z = depth;
            myUpperRightOfShadow->rhw = 0x3f800000;
            myUpperRightOfShadow->colour = thisShadowColour;
            myUpperRightOfShadow->specular = -0x1000000;
            *(float *)&myUpperRightOfShadow->u = leftUCur + widthU;
            myUpperRightOfShadow->v = *(int *)&topV;
            corner4 = (ScreenVertex *)(*(int *)((char *)creditsShadowSprites[shadowSheetHere] + 112) + 96);
            corner4->x = (float)myScreenX + (float)creditsPieceWidth;
            corner4->y = (float)screenY + (float)pieceHeight;
            corner4->z = depth;
            corner4->rhw = 0x3f800000;
            corner4->colour = thisShadowColour;
            corner4->specular = -0x1000000;
            *(float *)&corner4->u = leftUCur + widthU;
            *(float *)&corner4->v = topV + myHeightV;
        }
        nameSheet = creditsPieces[pieceHeld].nameSheet;
        depth = 0;
        if (ReserveSpritePrimitives(1, (DrawingList *)creditsNameSprites[nameSheet])) {
            myScreenX = creditsPieces[pieceHeld].nameX + creditsLeft;
            screenY = creditsPieces[pieceHeld].nameY + creditsTop;
            upperLeftOfNamePointer = (ScreenVertex *)*(int *)((char *)creditsNameSprites[nameSheet] + 112);
            upperLeftOfNamePointer->x = (float)myScreenX;
            upperLeftOfNamePointer->y = (float)screenY;
            upperLeftOfNamePointer->z = depth;
            upperLeftOfNamePointer->rhw = 0x3f800000;
            upperLeftOfNamePointer->colour = nameColour;
            upperLeftOfNamePointer->specular = -0x1000000;
            upperLeftOfNamePointer->u = *(int *)&leftUCur;
            upperLeftOfNamePointer->v = *(int *)&topV;
            lowerLeftOfName = (ScreenVertex *)(*(int *)((char *)creditsNameSprites[nameSheet] + 112) + 32);
            lowerLeftOfName->x = (float)myScreenX;
            lowerLeftOfName->y = (float)screenY + (float)pieceHeight;
            lowerLeftOfName->z = depth;
            lowerLeftOfName->rhw = 0x3f800000;
            lowerLeftOfName->colour = nameColour;
            lowerLeftOfName->specular = -0x1000000;
            lowerLeftOfName->u = *(int *)&leftUCur;
            *(float *)&lowerLeftOfName->v = topV + myHeightV;
            corner7 = (ScreenVertex *)(*(int *)((char *)creditsNameSprites[nameSheet] + 112) + 64);
            corner7->x = (float)myScreenX + (float)creditsPieceWidth;
            corner7->y = (float)screenY;
            corner7->z = depth;
            corner7->rhw = 0x3f800000;
            corner7->colour = nameColour;
            corner7->specular = -0x1000000;
            *(float *)&corner7->u = leftUCur + widthU;
            corner7->v = *(int *)&topV;
            lowerRightOfName = (ScreenVertex *)(*(int *)((char *)creditsNameSprites[nameSheet] + 112) + 96);
            lowerRightOfName->x = (float)myScreenX + (float)creditsPieceWidth;
            lowerRightOfName->y = (float)screenY + (float)pieceHeight;
            lowerRightOfName->z = depth;
            lowerRightOfName->rhw = 0x3f800000;
            lowerRightOfName->colour = nameColour;
            lowerRightOfName->specular = -0x1000000;
            *(float *)&lowerRightOfName->u = leftUCur + widthU;
            *(float *)&lowerRightOfName->v = topV + myHeightV;
        }
        MoveCreditsPiece(pieceHeld);
    }
}

/* WHAT IT DOES: Sets up the 60 pieces of the pictures with names.
 * HOW: Each piece gets the number of its sheet, its place scaled by the size of the picture,
 *      the length of its way to its last place (even pieces go sideways, odd ones up or down),
 *      its steps, its size and its corner on the sheet. The large size has one set of tables;
 *      the small one has another at half the size, and there the steps are halved and the scale
 *      is set to 1. A few pieces have values of their own.
 * Entry: nothing.
 * Exit: nothing; the records of the pieces are filled. */
/* @implements 0x0079C2B6 ff7 SetupCreditsPieces */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void SetupCreditsPieces(void)
{
    int hasOwnSizeSmall;
    int thisStepEntrySmall;
    int hasOwnSize;
    int thisStepEntry;
    int unusedZero;
    int piece;
    int sheet;

    sheet = 0;
    unusedZero = 0;
    if (creditsIsSmall != 1) {
        for (piece = 0; piece < 60; piece++) {
            if (!(piece % 4) & piece != 0) {
                sheet++;
            }
            creditsPieces[piece].nameSheet = sheet;
            creditsPieces[piece].shadowSheet = sheet;
            if (piece == 54 || (piece == 58 || piece == 59)) {
                creditsPieces[piece].nameSheet++;
                creditsPieces[piece].shadowSheet++;
            }
            creditsPieces[piece].nameX = creditsWays[piece].nameX * creditsPlaceScale;
            creditsPieces[piece].nameY = creditsWays[piece].nameY * creditsPlaceScale;
            creditsPieces[piece].shadowX = creditsWays[piece].shadowX * creditsPlaceScale + 1;
            creditsPieces[piece].shadowY = creditsWays[piece].shadowY * creditsPlaceScale + 1;
            if (!(piece % 2)) {
                creditsPieces[piece].nameWay = abs(creditsPieces[piece].nameX - creditsWays[piece].nameEndX * creditsPlaceScale);
                creditsPieces[piece].shadowWay = abs(creditsPieces[piece].shadowX - creditsWays[piece].shadowEndX * creditsPlaceScale);
                creditsPieces[piece].nameEndX = creditsWays[piece].nameEndX * creditsPlaceScale;
                creditsPieces[piece].shadowEndX = creditsWays[piece].shadowEndX * creditsPlaceScale;
                creditsPieces[piece].nameEndY = creditsPieces[piece].nameY;
                creditsPieces[piece].shadowEndY = creditsPieces[piece].shadowY;
            } else {
                if (piece % 4 == 1 || piece == 39) {
                    creditsPieces[piece].nameWay = -abs(creditsPieces[piece].nameY - creditsWays[piece].nameEndY * creditsPlaceScale);
                } else {
                    creditsPieces[piece].nameWay = abs(creditsPieces[piece].nameY - creditsWays[piece].nameEndY * creditsPlaceScale);
                }
                creditsPieces[piece].shadowWay = abs(creditsPieces[piece].shadowY - creditsWays[piece].shadowEndY * creditsPlaceScale);
                creditsPieces[piece].nameEndX = creditsPieces[piece].nameX;
                creditsPieces[piece].nameEndY = creditsWays[piece].nameEndY * creditsPlaceScale;
                creditsPieces[piece].shadowEndX = creditsPieces[piece].shadowX;
                creditsPieces[piece].shadowEndY = creditsWays[piece].shadowEndY * creditsPlaceScale;
            }
            if (piece > 37 && piece < 40) {
                thisStepEntry = (piece == 39) + 4;
                creditsPieces[piece].nameStepX = creditsNameStepsX[thisStepEntry];
                creditsPieces[piece].shadowStepX = creditsShadowStepsX[thisStepEntry];
                creditsPieces[piece].nameStepY = creditsNameStepsY[thisStepEntry];
                creditsPieces[piece].shadowStepY = creditsShadowStepsY[thisStepEntry];
                creditsPieces[piece].textureLeft = 0;
                *(float *)&creditsPieces[piece].textureTop = piece == 39 ? 0.55078125f : 0.3984375f;
                creditsPieces[piece].textureWidth = 0x3f800000;
                creditsPieces[piece].textureHeight = 0x3e1c0000;
                creditsPieces[piece].height = 39;
                creditsPieces[piece].moveKind = creditsMoveKinds[thisStepEntry];
                creditsPieces[piece].isSecond = piece == 39;
            } else {
                hasOwnSize = piece == 37 || (piece == 56 || (piece == 57 || piece == 58));
                creditsPieces[piece].nameStepX = creditsNameStepsX[piece % 8];
                creditsPieces[piece].shadowStepX = creditsShadowStepsX[piece % 8];
                creditsPieces[piece].nameStepY = creditsNameStepsY[piece % 8];
                creditsPieces[piece].shadowStepY = creditsShadowStepsY[piece % 8];
                creditsPieces[piece].textureLeft = 0;
                creditsPieces[piece].textureTop = creditsTextureTops[piece % 4];
                creditsPieces[piece].textureWidth = 0x3f800000;
                if (piece == 54) {
                    creditsPieces[piece].textureTop = 0;
                }
                if (piece == 56) {
                    creditsPieces[piece].textureTop = 0x3f000000;
                }
                if (piece == 57) {
                    creditsPieces[piece].textureTop = 0x3f380000;
                }
                if (piece == 58) {
                    creditsPieces[piece].textureTop = 0x3f000000;
                }
                if (piece == 59) {
                    creditsPieces[piece].textureTop = 0x3e800000;
                }
                if (hasOwnSize) {
                    switch ((u32)piece) {
                    case 37:
                        creditsPieces[piece].textureHeight = 0x3e1c0000;
                        creditsPieces[piece].height = 39;
                        break;
                    case 56:
                        creditsPieces[piece].textureHeight = 0x3e580000;
                        creditsPieces[piece].height = 54;
                        break;
                    case 57:
                    case 58:
                        creditsPieces[piece].textureHeight = 0x3e900000;
                        creditsPieces[piece].height = 72;
                    }
                } else {
                    creditsPieces[piece].textureHeight = 0x3e800000;
                    creditsPieces[piece].height = 64;
                }
                creditsPieces[piece].moveKind = creditsMoveKinds[piece % 8];
                creditsPieces[piece].isSecond = piece % 2 ? 1 : 0;
            }
        }
    } else {
        creditsPlaceScale = 1;
        for (piece = 0; piece < 60; piece++) {
            if (!(piece % 8) & piece != 0) {
                sheet++;
            }
            creditsPieces[piece].nameSheet = sheet;
            creditsPieces[piece].shadowSheet = sheet;
            if (piece == 54) {
                creditsPieces[piece].nameSheet++;
                creditsPieces[piece].shadowSheet++;
            }
            creditsPieces[piece].nameX = creditsWays[piece].nameX * creditsPlaceScale;
            creditsPieces[piece].nameY = creditsWays[piece].nameY * creditsPlaceScale;
            creditsPieces[piece].shadowX = creditsWays[piece].shadowX * creditsPlaceScale + 1;
            creditsPieces[piece].shadowY = creditsWays[piece].shadowY * creditsPlaceScale + 1;
            if (!(piece % 2)) {
                creditsPieces[piece].nameWay = abs(creditsPieces[piece].nameX - creditsWays[piece].nameEndX * creditsPlaceScale);
                creditsPieces[piece].shadowWay = abs(creditsPieces[piece].shadowX - creditsWays[piece].shadowEndX * creditsPlaceScale);
                creditsPieces[piece].nameEndX = creditsWays[piece].nameEndX * creditsPlaceScale;
                creditsPieces[piece].shadowEndX = creditsWays[piece].shadowEndX * creditsPlaceScale;
                creditsPieces[piece].nameEndY = creditsPieces[piece].nameY;
                creditsPieces[piece].shadowEndY = creditsPieces[piece].shadowY;
            } else {
                if (piece % 4 == 1 || piece == 39) {
                    creditsPieces[piece].nameWay = -abs(creditsPieces[piece].nameY - creditsWays[piece].nameEndY * creditsPlaceScale);
                } else {
                    creditsPieces[piece].nameWay = abs(creditsPieces[piece].nameY - creditsWays[piece].nameEndY * creditsPlaceScale);
                }
                creditsPieces[piece].shadowWay = abs(creditsPieces[piece].shadowY - creditsWays[piece].shadowEndY * creditsPlaceScale);
                creditsPieces[piece].nameEndX = creditsPieces[piece].nameX;
                creditsPieces[piece].nameEndY = creditsWays[piece].nameEndY * creditsPlaceScale;
                creditsPieces[piece].shadowEndX = creditsPieces[piece].shadowX;
                creditsPieces[piece].shadowEndY = creditsWays[piece].shadowEndY * creditsPlaceScale;
            }
            if (piece > 37 && piece < 40) {
                thisStepEntrySmall = (piece == 39) + 4;
                creditsPieces[piece].nameStepX = creditsNameStepsX[thisStepEntrySmall] >> 1;
                creditsPieces[piece].shadowStepX = creditsShadowStepsX[thisStepEntrySmall] >> 1;
                creditsPieces[piece].nameStepY = creditsNameStepsY[thisStepEntrySmall] >> 1;
                creditsPieces[piece].shadowStepY = creditsShadowStepsY[thisStepEntrySmall] >> 1;
                creditsPieces[piece].textureLeft = 0;
                *(float *)&creditsPieces[piece].textureTop = piece == 39 ? 0.859375f : 0.7265625f;
                creditsPieces[piece].textureWidth = 0x3f800000;
                creditsPieces[piece].textureHeight = 0x3db00000;
                creditsPieces[piece].height = 22;
                creditsPieces[piece].moveKind = creditsMoveKinds[thisStepEntrySmall];
                creditsPieces[piece].isSecond = piece == 39;
            } else {
                hasOwnSizeSmall = piece == 37 || (piece == 54 || (piece == 56 || (piece == 57 || piece == 58)));
                creditsPieces[piece].nameStepX = creditsNameStepsX[piece % 8] >> 1;
                creditsPieces[piece].shadowStepX = creditsShadowStepsX[piece % 8] >> 1;
                creditsPieces[piece].nameStepY = creditsNameStepsY[piece % 8] >> 1;
                creditsPieces[piece].shadowStepY = creditsShadowStepsY[piece % 8] >> 1;
                creditsPieces[piece].textureLeft = 0;
                creditsPieces[piece].textureTop = creditsSmallTextureTops[piece % 8];
                creditsPieces[piece].textureWidth = 0x3f800000;
                if (piece == 59) {
                    creditsPieces[piece].textureTop = 0x3f200000;
                }
                if (hasOwnSizeSmall) {
                    switch ((u32)piece) {
                    case 37:
                        creditsPieces[piece].textureHeight = 0x3db00000;
                        creditsPieces[piece].height = 22;
                        break;
                    case 54:
                        creditsPieces[piece].textureTop = 0;
                        creditsPieces[piece].textureHeight = 0x3e180000;
                        creditsPieces[piece].height = 38;
                        break;
                    case 56:
                        creditsPieces[piece].textureTop = 0x3e800000;
                        creditsPieces[piece].textureHeight = 0x3dd00000;
                        creditsPieces[piece].height = 26;
                        break;
                    case 57:
                        creditsPieces[piece].textureTop = 0x3eb40000;
                        creditsPieces[piece].textureHeight = 0x3e300000;
                        creditsPieces[piece].height = 44;
                        break;
                    case 58:
                        creditsPieces[piece].textureTop = 0x3f400000;
                        creditsPieces[piece].textureHeight = 0x3e180000;
                        creditsPieces[piece].height = 38;
                    }
                } else {
                    creditsPieces[piece].textureHeight = 0x3e000000;
                    creditsPieces[piece].height = 32;
                }
                creditsPieces[piece].moveKind = creditsMoveKinds[piece % 8];
                creditsPieces[piece].isSecond = piece % 2 ? 1 : 0;
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Waits for a given time and lets nothing else happen.
 * HOW: Reads the clock again and again.
 * Entry: the time in thousandths of a second; the second value is not used.
 * Exit: nothing. */
/* @implements 0x0079D154 ff7 WaitInCredits */
void WaitInCredits(double milliseconds, int unusedValue)
{
    int elapsedClock[2];
    double oneElapsedTicks[1];
    int presentClock[2];
    double theWaitTicks;
    GraphicsState *graphics;
    double tickRate[1];
    int startClock[2];

    graphics = GetGraphicsState();
    *(int *)oneElapsedTicks = 0;
    *(int *)((char *)oneElapsedTicks + 4) = 0;
    *(int *)tickRate = *(int *)&creditsTicksPerMillisecond;
    *(int *)((char *)tickRate + 4) = creditsTicksPerMillisecondHigh;
    theWaitTicks = tickRate[0] * milliseconds;
    ReadClockCounter((int)startClock);
    do {
        ReadClockCounter((int)presentClock);
        SubtractClockTime((int)presentClock, (int)startClock, (int)elapsedClock);
        oneElapsedTicks[0] = ClockTimeToDouble((ClockReading *)elapsedClock);
    } while (oneElapsedTicks[0] < theWaitTicks);
}

/* WHAT IT DOES: Gets the opening ready to run once more.
 * HOW: Opens the second movie, goes back to the first picture and loads the pictures again.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0079D1D6 ff7 RestartCreditsOpening */
void RestartCreditsOpening(void)
{
    OpenCreditsMovie(1);
    creditsPicture = 0;
    SetupCreditsPieces();
    LoadCreditsNames();
}

/* WHAT IT DOES: Draws the picture behind the names.
 * HOW: Takes the way for the large or the small size.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0079D1F9 ff7 DrawCreditsBackground */
void DrawCreditsBackground(void)
{
    if (creditsIsSmall != 1) {
        DrawCreditsBackdrop();
    } else {
        DrawSmallCreditsBackdrop();
    }
}

/* WHAT IT DOES: Runs the opening: movies, the names over a picture, and the title of the game.
 * HOW: 7 plays the first movie and 0 the second. 1 starts the music, waits 3 seconds and lets
 *      the picture appear. 2 shows the 29 pictures with names. 3 plays the third movie while
 *      the title gets stronger with the number of its frame times 8.5. 4 waits 3 seconds, then
 *      lets the line below the title appear. 5 waits 16 seconds and starts to darken. 6 waits
 *      for the dark and begins again at 0. While the opening is being left, the black area is
 *      always the whole picture.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0079D213 ff7 RunCreditsOpening */
void RunCreditsOpening(void)
{
    switch (creditsStep) {
    case 0:
        if (!creditsMoviePlays) {
            StartMovie();
            creditsMoviePlays = 1;
        }
        if (IsMovieFinished()) {
            CloseMovie();
            creditsMoviePlays = 0;
            creditsStep = 1;
            SetupCreditsPieces();
            RunSoundCommand(192, 127, 0, 0, 0, 0, 0, 0, 0);
        }
        break;
    case 1:
        RunSoundCommand(16, 95, 0, 0, 0, 0, 0, 0, 0);
        ((int (*)(int, int))WaitInCredits)(0, 0x40a77000);
        SetCreditsCover(creditsLeft, creditsTop, creditsWidth, creditsHeight);
        UncoverCredits(10);
        creditsStep = 2;
        creditsClearsPicture = 0;
        break;
    case 2:
        if (creditsPicture >= 29) {
            OpenCreditsMovie(2);
            creditsStep = 3;
            creditsClearsPicture = 1;
            FreeCreditsNames();
            LoadCreditsLogo();
        } else {
            DrawCreditsBackground();
            DrawCreditsNames();
        }
        break;
    case 3:
        if (!creditsMoviePlays) {
            StartMovie();
            creditsMoviePlays = 1;
        }
        creditsMovieFrame = GetMovieFrameNumber();
        creditsLogoStrength = (int)((float)creditsMovieFrame * 8.5f);
        if (creditsIsSmall != 1) {
            DrawCreditsLogo(creditsLogoStrength);
        } else {
            DrawSmallCreditsLogo(creditsLogoStrength);
        }
        if (IsMovieFinished()) {
            CloseMovie();
            creditsMoviePlays = 0;
            creditsStep = 4;
            ReadClockCounter((int)creditsWaitStart);
            ((int (*)(int, int))SetCreditsWait)(0, 0x40a77000);
        }
        break;
    case 4:
        ReadClockCounter((int)creditsWaitNow);
        SubtractClockTime((int)creditsWaitNow, (int)creditsWaitStart, (int)creditsWaitClock);
        creditsWaitedTicks = ClockTimeToDouble((ClockReading *)creditsWaitClock);
        if (creditsIsSmall != 1) {
            DrawCreditsLogo(255);
            if (creditsWaitedTicks > creditsWaitTicks) {
                SetCreditsCover(160, 408, 320, 32);
                DrawCreditsLowerLine();
                UncoverCredits(4);
                creditsStep = 5;
                ReadClockCounter((int)creditsWaitStart);
                ((int (*)(int, int))SetCreditsWait)(0, 0x40cf4000);
            }
        } else {
            DrawSmallCreditsLogo(255);
            if (creditsWaitedTicks > creditsWaitTicks) {
                SetCreditsCover(creditsLeft + 80, creditsTop + 204, 160, 16);
                DrawSmallCreditsLowerLine();
                UncoverCredits(4);
                creditsStep = 5;
                ReadClockCounter((int)creditsWaitStart);
                ((int (*)(int, int))SetCreditsWait)(0, 0x40cf4000);
            }
        }
        break;
    case 5:
        ReadClockCounter((int)creditsWaitNow);
        SubtractClockTime((int)creditsWaitNow, (int)creditsWaitStart, (int)creditsWaitClock);
        creditsWaitedTicks = ClockTimeToDouble((ClockReading *)creditsWaitClock);
        if (creditsIsSmall != 1) {
            DrawCreditsLogo(255);
            DrawCreditsLowerLine();
        } else {
            DrawSmallCreditsLogo(255);
            DrawSmallCreditsLowerLine();
        }
        if (creditsWaitedTicks > creditsWaitTicks) {
            SetCreditsCover(creditsLeft, creditsTop, creditsWidth, creditsHeight);
            CoverCredits(10);
            creditsStep = 6;
            RunSoundCommand(193, 60, 0, 0, 0, 0, 0, 0, 0);
        }
        break;
    case 6:
        if (!IsCreditsCoverFading()) {
            RunSoundCommand(240, 0, 0, 0, 0, 0, 0, 0, 0);
            FreeCreditsLogo();
            RestartCreditsOpening();
            creditsStep = 0;
        } else if (creditsIsSmall != 1) {
            DrawCreditsLogo(255);
            DrawCreditsLowerLine();
        } else {
            DrawSmallCreditsLogo(255);
            DrawSmallCreditsLowerLine();
        }
        break;
    case 7:
        if (!creditsMoviePlays) {
            StartMovie();
            creditsMoviePlays = 1;
        }
        if (IsMovieFinished()) {
            CloseMovie();
            creditsMoviePlays = 0;
            creditsStep = 0;
            OpenCreditsMovie(1);
        }
    }
    if (creditsIsLeaving == 1) {
        SetCreditsCover(creditsLeft, creditsTop, creditsWidth, creditsHeight);
    }
}

/* WHAT IT DOES: Draws the eleven lines of the rolling names that are in view.
 * HOW: Each is drawn by the function its font has in a table; the small size begins three fonts
 *      later in it. Notes the height of the first line, by which the rolling knows when it is
 *      out of view.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0079D6EA ff7 DrawCreditsLines */
void DrawCreditsLines(void)
{
    int index;
    int top;
    int nextY;
    int letterDrawer;
    int firstFont;

    firstFont = ReadScreenSizeMode() - 2 ? 3 : 0;
    nextY = 0;
    for (index = 0; index < 11; index++) {
        letterDrawer = *(int *)((char *)creditsLines + (index + creditsFirstLine) * 64) + firstFont;
        top = nextY;
        ((int (*)(int, int, int, int))creditsLetterDrawers[letterDrawer])(*(int *)((char *)creditsLines + (index + creditsFirstLine) * 64 + 8), top + creditsRollPlace, creditsLines + (index + creditsFirstLine) * 64 + 12, *(int *)((char *)creditsLines + (index + creditsFirstLine) * 64 + 4));
        nextY += *(int *)((char *)creditsLines + (index + creditsFirstLine) * 64 + 60);
        if (!index) {
            creditsFirstLineHeight = *(int *)((char *)creditsLines + (index + creditsFirstLine) * 64 + 60);
        }
    }
}

/* WHAT IT DOES: Runs the part with the rolling names.
 * HOW: 0 draws the lines. 1 uncovers the last picture with black strips. 2 darkens it. 3 plays
 *      the last movie and then asks to leave.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0079D7E6 ff7 RunCreditsRoll */
void RunCreditsRoll(void)
{
    switch ((u32)creditsRollStep) {
    case 0:
        DrawCreditsLines();
        break;
    case 1:
        if (creditsIsSmall != 1) {
            DrawCreditsLastPicture();
        } else {
            DrawSmallCreditsLastPicture();
        }
        if (DrawCreditsStrips()) {
            creditsKeepsTime = 0;
            SetCreditsCover(creditsLeft, creditsTop, creditsWidth, creditsHeight);
            CoverCredits(10);
            creditsRollStep = 2;
        }
        break;
    case 2:
        if (!IsCreditsCoverFading()) {
            OpenCreditsMovie(3);
            creditsRollStep = 3;
        } else if (creditsIsSmall != 1) {
            DrawCreditsLastPicture();
        } else {
            DrawSmallCreditsLastPicture();
        }
        break;
    case 3:
        if (!creditsMoviePlays) {
            StartMovie();
            creditsMoviePlays = 1;
        }
        if (IsMovieFinished()) {
            CloseMovie();
            creditsMoviePlays = 0;
            creditsIsOver = 1;
        }
    }
}

/* WHAT IT DOES: Runs the part that is chosen.
 * HOW: 0 is the opening, 1 the rolling names.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0079D8F5 ff7 RunCreditsPart */
void RunCreditsPart(void)
{
    switch (creditsPart) {
    case 0:
        RunCreditsOpening();
        break;
    case 1:
        RunCreditsRoll();
    }
}

/* WHAT IT DOES: Sets up the opening of the game or the rolling names when that part is reached.
 * HOW: Takes size and place of the picture from the screen mode: 320 by 240, the same in the
 *      middle of 640 by 480, or the full 640 by 480. For the opening it opens the first or the
 *      second movie and loads the pictures. For the rolling names the area is 356 lines high
 *      from line 62 on; it loads the lines, works out the length of a frame and starts music
 *      98.
 * Entry: the graphics record, of which only the clock is used.
 * Exit: nothing. */
/* @implements 0x0079D91F ff7 EnterCredits */
void EnterCredits(CreditsClockSource *graphics)
{
    int isSmall;
    int isSmallToo;
    int screenModeHeld;

    LogText("START OF CREDITS!!!\n");
    creditsTicksPerMillisecond = graphics->clockFrequency / 1000.0;
    screenModeHeld = ReadScreenSizeMode();
    creditsHasFrameStart = 0;
    if (!screenModeHeld) {
        creditsLeft = 0;
        creditsTop = 0;
        creditsWidth = 320;
        creditsHeight = 240;
        creditsIsSmall = 1;
    } else if (screenModeHeld == 1) {
        creditsLeft = 160;
        creditsTop = 120;
        creditsWidth = 320;
        creditsHeight = 240;
        creditsIsSmall = 1;
    } else {
        creditsLeft = 0;
        creditsTop = 0;
        creditsWidth = 640;
        creditsHeight = 480;
        creditsIsSmall = 0;
    }
    if (!creditsPart) {
        isSmallToo = screenModeHeld != 2;
        ResetCreditsOpening();
        creditsPieceWidth = 256 >> isSmallToo;
        if (creditsIsSmall != 1) {
            creditsWays = (CreditsWay *)creditsWayTable;
        } else {
            creditsWays = (CreditsWay *)creditsWayTable;
        }
        if (creditsStartStep == 7) {
            OpenCreditsMovie(0);
        } else {
            OpenCreditsMovie(1);
        }
        LoadCreditsOpening();
        creditsNameFades = 0;
        creditsHasPaused = creditsNameFades;
        creditsHoldFrames = creditsHasPaused;
        creditsPicture = 0;
        creditsStep = creditsStartStep;
    } else {
        isSmall = screenModeHeld != 2;
        creditsTop += 62 >> isSmall;
        creditsWidth = 640 >> isSmall;
        creditsHeight = 356 >> isSmall;
        ResetCreditsRoll();
        LoadCreditsRoll();
        creditsRollStep = 0;
        creditsFirstLine = 0;
        creditsRollPlace = 0;
        creditsFrameTicks = graphics->clockFrequency / creditsFrameRate;
        creditsRollSpeed = 2 >> isSmall;
        RunSoundCommand(192, 127, 0, 0, 0, 0, 0, 0, 0);
        RunSoundCommand(16, 98, 0, 0, 0, 0, 0, 0, 0);
    }
}

/* WHAT IT DOES: Ends this part of the game, frees it and sets what comes next.
 * HOW: After the opening comes mode 20, the menu before the game. After the rolling names comes
 *      mode 19, which closes the program. Closes the archive 15.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0079DB6E ff7 LeaveCredits */
void LeaveCredits(void)
{
    creditsMoviePlays = 0;
    CloseMovie();
    if (!creditsPart) {
        FreeCreditsOpening();
        previousModule = 27;
        currentGameMode = 20;
    } else {
        FreeCreditsRoll();
        fieldRequest = 0;
        previousModule = 28;
        currentGameMode = 19;
    }
    CloseArchive(15);
    LogText("END OF CREDITS!!!\n");
}

/* WHAT IT DOES: Does nothing with the mouse.
 * HOW: The body is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0079DBD9 ff7 OnCreditsMouse */
void OnCreditsMouse(void)
{
}

/* WHAT IT DOES: Does nothing with the keys.
 * HOW: The body is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0079DBDE ff7 OnCreditsKey */
void OnCreditsKey(void)
{
}

/* WHAT IT DOES: Runs one frame of the opening or of the rolling names.
 * HOW: Waits for the time of the frame, clears the screen, draws, and moves the state on. Any
 *      button darkens the opening within 64 frames and then ends it. While the names roll,
 *      their place goes up by 2 lines in a frame, or 1 in the small size, and each time a whole
 *      line is out of view the number of the first line grows. After line 528 the last picture
 *      follows, with 10 frames a second. A last block, which would let a button end the rolling
 *      names, is switched off in the source by a constant. When the part is over the main mode
 *      is asked for.
 * Entry: the graphics record.
 * Exit: nothing; the state is moved on. */
/* @implements 0x0079DBE3 ff7 RunCredits */
void RunCredits(GraphicsState *graphics)
{
    int sizeShift;
    int theUnusedOne;
    int backgroundRed;
    int clearGreen;
    int backgroundBlue;
    int clearAlpha;

    if (creditsKeepsTime) {
        if (creditsHasFrameStart) {
            WaitForCreditsFrame((int)graphics);
        }
        creditsHasFrameStart = 1;
        ReadClockCounter((int)creditsFrameStart);
    }
    theUnusedOne = 1;
    ReadInputDevices(0);
    ResetInstancePool(graphics);
    ResetSpritePools(graphics);
    backgroundBlue = 0;
    clearGreen = 0;
    backgroundRed = 0;
    clearAlpha = 0x3f800000;
    SetBackgroundColour((int)&backgroundRed, graphics);
    ClearScreenParts(creditsClearsPicture, 1, 0, graphics);
    if (BeginScene(0, graphics)) {
        RunCreditsPart();
        if (creditsMoviePlays) {
            DrawMovieFrame(GetScreenSurface(1));
        }
        DrawCreditsCover();
        if (creditsIsLeaving == 1 && !IsCreditsCoverFading()) {
            creditsIsOver = 1;
            RunSoundCommand(240, 0, 0, 0, 0, 0, 0, 0, 0);
        }
        DrawCreditsSprites(graphics);
        EndScene(graphics);
    }
    ClearDrawStats(graphics->drawStats);
    if (!creditsPart) {
        if (AreButtonsPressed(-1) && creditsIsLeaving != 1) {
            SetCreditsCover(creditsLeft, creditsTop, creditsWidth, creditsHeight);
            CoverCredits(4);
            creditsIsLeaving = 1;
            RunSoundCommand(193, 60, 0, 0, 0, 0, 0, 0, 0);
        }
    } else if (creditsLinesRoll) {
        creditsRollPlace -= creditsRollSpeed;
        if (creditsRollPlace <= -creditsFirstLineHeight) {
            creditsRollPlace = 0;
            if (creditsFirstLine != 528) {
                creditsFirstLine++;
            } else {
                sizeShift = ReadScreenSizeMode() != 2;
                creditsRollStep = 1;
                creditsLinesRoll = 0;
                creditsTop -= 62 >> sizeShift;
                creditsHeight = 480 >> sizeShift;
                SetupCreditsStrips();
                SetCreditsFrameRate(0, 0x40240000);
                RunSoundCommand(193, 60, 0, 0, 0, 0, 0, 0, 0);
            }
        }
    } else if (0) {
        if (creditsIsLeaving != 1) {
            SetCreditsCover(creditsLeft, creditsTop, creditsWidth, creditsHeight);
            CoverCredits(4);
            creditsIsLeaving = 1;
            RunSoundCommand(240, 0, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    if (creditsIsOver) {
        ReadGameModeHandlers((GameModeRoutines *)creditsNextMode, graphics);
        creditsNextEnter = (int)EnterMainMode;
        creditsNextMouse = (int)OnMainMouseMove;
        creditsNextKey = (int)OnMainKey;
        creditsNextRun = (int)RunMainMode;
        creditsNextLeave = (int)LeaveMainMode;
        RequestGameMode((int)creditsNextMode, graphics);
        creditsIsOver = 0;
    }
    UpdateSound();
}

/* WHAT IT DOES: Draws all that was collected for the frame.
 * HOW: The opening draws the pictures behind first, then in a second pass each sheet of shadows
 *      with the names in front of it and the title. The rolling names draw the sheets with
 *      letters. The black areas come last. At the end the viewport is set to the area of the
 *      picture.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x0079DF44 ff7 DrawCreditsSprites */
void DrawCreditsSprites(GraphicsState *graphics)
{
    int sheet;

    StartDrawPass(0, graphics);
    SetRenderFeature(2, 0, graphics);
    if (!creditsPart) {
        if (creditsIsSmall != 1) {
            for (sheet = 0; sheet < 6; sheet++) {
                DrawSpriteBlocks((DrawingList *)creditsBackSprites[sheet], graphics);
            }
        } else {
            for (sheet = 0; sheet < 2; sheet++) {
                DrawSpriteBlocks((DrawingList *)creditsBackSprites[sheet], graphics);
            }
        }
        StartDrawPass(1, graphics);
        SetRenderFeature(2, 0, graphics);
        if (creditsIsSmall != 1) {
            for (sheet = 0; sheet < 16; sheet++) {
                DrawSpriteBlocks((DrawingList *)creditsShadowSprites[sheet], graphics);
                DrawSpriteBlocks((DrawingList *)creditsNameSprites[sheet], graphics);
            }
            for (sheet = 0; sheet < 4; sheet++) {
                DrawSpriteBlocks((DrawingList *)creditsLogoSprites[sheet], graphics);
            }
        } else {
            for (sheet = 0; sheet < 8; sheet++) {
                DrawSpriteBlocks((DrawingList *)creditsShadowSprites[sheet], graphics);
                DrawSpriteBlocks((DrawingList *)creditsNameSprites[sheet], graphics);
            }
            DrawSpriteBlocks((DrawingList *)creditsLogoSprites[0], graphics);
        }
    } else {
        for (sheet = 0; sheet < 5; sheet++) {
            DrawSpriteBlocks((DrawingList *)creditsFontSprites[sheet], graphics);
        }
        StartDrawPass(1, graphics);
        SetRenderFeature(2, 0, graphics);
    }
    SetRenderFeature(9, 1, graphics);
    DrawSpriteBlocks(creditsCoverSprite, graphics);
    SetViewport(creditsLeft, creditsTop, creditsWidth, creditsHeight, graphics);
}

/* WHAT IT DOES: Waits until the time of a frame has passed.
 * HOW: Reads the clock again and again until the length of a frame has gone by. A second way
 *      takes off the time by which a frame was late, but nothing ever sets the flag for it. The
 *      opening does not work out the length of a frame, so there it does not wait.
 * Entry: the graphics record, which is not used.
 * Exit: nothing. */
/* @implements 0x0079E17B ff7 WaitForCreditsFrame */
void WaitForCreditsFrame(int graphics)
{
    int elapsedClock[2];
    double elapsedTicks[1];

    *(int *)elapsedTicks = 0;
    *(int *)((char *)elapsedTicks + 4) = 0;
    ReadClockCounter((int)creditsClockNow);
    SubtractClockTime((int)creditsClockNow, (int)creditsFrameStart, (int)elapsedClock);
    elapsedTicks[0] = ClockTimeToDouble((ClockReading *)elapsedClock);
    if (!creditsFrameWasLate) {
        if (elapsedTicks[0] <= creditsFrameTicks) {
            while (elapsedTicks[0] < creditsFrameTicks) {
                ReadClockCounter((int)creditsClockNow);
                SubtractClockTime((int)creditsClockNow, (int)creditsFrameStart, (int)elapsedClock);
                elapsedTicks[0] = ClockTimeToDouble((ClockReading *)elapsedClock);
            }
            creditsFrameWasLate = 0;
            *(int *)&creditsLateTicks = 0;
            creditsLateTicksHigh = 0;
        }
    } else {
        while (creditsFrameTicks - creditsLateTicks > elapsedTicks[0]) {
            ReadClockCounter((int)creditsClockNow);
            SubtractClockTime((int)creditsClockNow, (int)creditsFrameStart, (int)elapsedClock);
            elapsedTicks[0] = ClockTimeToDouble((ClockReading *)elapsedClock);
        }
        creditsFrameWasLate = 0;
        *(int *)&creditsLateTicks = 0;
        creditsLateTicksHigh = 0;
    }
}

/* WHAT IT DOES: Chooses the part to show.
 * HOW: 0 is the opening of the game, 1 the rolling names.
 * Entry: the part.
 * Exit: nothing. */
/* @implements 0x0079E2AA ff7 SetCreditsPart */
void SetCreditsPart(int part)
{
    creditsPart = part;
}

/* WHAT IT DOES: Sets the step the opening starts with.
 * HOW: 7 starts with the first movie, 0 with the second.
 * Entry: the step.
 * Exit: nothing. */
/* @implements 0x0079E2B7 ff7 SetCreditsStart */
void SetCreditsStart(int step)
{
    creditsStartStep = step;
}

/* WHAT IT DOES: Sets how many frames are shown in a second.
 * HOW: Keeps the number and works out the length of a frame in ticks of the clock.
 * Entry: the two halves of the number.
 * Exit: nothing. */
/* @implements 0x0079E2C4 ff7 SetCreditsFrameRate */
void SetCreditsFrameRate(int rateLow, int rateHigh)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    *(int *)&creditsFrameRate = rateLow;
    creditsFrameRateHigh = rateHigh;
    creditsFrameTicks = graphics->clockFrequency / creditsFrameRate;
}
