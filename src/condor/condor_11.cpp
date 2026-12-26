#include "game.h"

/* WHAT IT DOES: Does nothing.
 * HOW: The body is empty. Nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006077F0 ff7 DoNothingForFortDamage */
void DoNothingForFortDamage(void)
{
}

/* WHAT IT DOES: Draws the numbers of damage and healing that rise above the units.
 * HOW: Each is shown for 35 frames and rises by one line every two frames. Healing, which has
 *      the bit 0x8000, is green. The test for the colour looks at the picture with the number
 *      of the place and not at that of the digit, so the places 0 to 15 keep their colour in
 *      the pictures 59 to 74. The ten is left out when it is 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006077F5 ff7 DrawDamageNumbers */
void DrawDamageNumbers(void)
{
    s16 age;
    int place;

    for (place = 0; place < 16; place++) {
        if (damageNumbers[place].frame) {
            damageNumbers[place].frame++;
            age = damageNumbers[place].frame & 0x7fff;
            if ((age & 0x7fff) == 2) {
                if (!(damageNumbers[place].frame & 0x8000)) {
                    SetFortPicturePalette(place + 59, 0);
                } else {
                    SetFortPicturePalette(place + 59, 4);
                }
            }
            if (age >= 36) {
                damageNumbers[place].frame = 0;
            } else {
                fortPictures[place + 59].x = damageNumbers[place].x;
                fortPictures[place + 59].y = damageNumbers[place].y - (age >> 1);
                if (damageNumbers[place].tens) {
                    fortPictures[damageNumbers[place].tens + 59].x = damageNumbers[place].x;
                    fortPictures[damageNumbers[place].tens + 59].y = damageNumbers[place].y - (age >> 1);
                    if (!fortPictures[place + 59].palette) {
                        DrawFortPicture(damageNumbers[place].tens + 59, 0xffff, 0);
                    } else {
                        DrawFortPictureGreen(damageNumbers[place].tens + 59, 0xffff, 0);
                    }
                }
                fortPictures[damageNumbers[place].ones + 59].x = damageNumbers[place].x + 8;
                fortPictures[damageNumbers[place].ones + 59].y = damageNumbers[place].y - (age >> 1);
                if (!fortPictures[place + 59].palette) {
                    DrawFortPicture(damageNumbers[place].ones + 59, 0xffff, 0);
                } else {
                    DrawFortPictureGreen(damageNumbers[place].ones + 59, 0xffff, 0);
                }
            }
        }
    }
}

/* WHAT IT DOES: Finds a free place for a number of damage.
 * HOW: Looks for the first of 16 that is not shown.
 * Entry: nothing.
 * Exit: the place, or 255. */
/* @implements 0x00607A75 ff7 FindFreeDamageNumber */
s16 FindFreeDamageNumber(void)
{
    int place;

    for (place = 0; place < 16; place++) {
        if (!damageNumbers[place].frame) {
            return place;
        }
    }
    return 255;
}

/* WHAT IT DOES: Splits a number of damage into its two digits.
 * HOW: Keeps only tens and ones; hundreds are lost. Counts that a number has appeared.
 * Entry: the place and the number.
 * Exit: nothing. */
/* @implements 0x00607AB2 ff7 SetDamageNumber */
void SetDamageNumber(int place, int damage)
{
    damageNumbers[place].tens = damage % 100 / 10;
    damageNumbers[place].ones = damage % 10;
    damageNumberAdded++;
}

/* WHAT IT DOES: Fills the record of one picture of the fort battle.
 * HOW: Passes everything on with the palette and the blending changed over.
 * Entry: the picture, its width and height, its place on the sheet, the palette, the blending,
 *        the place it is counted from or 0, the sheet and the depth.
 * Exit: nothing. */
/* @implements 0x00607B01 ff7 SetupFortPicture */
void SetupFortPicture(s16 picture, s16 width, s16 height, s16 sourceX, s16 sourceY, s16 palette, s16 blending, int origin, int sheet, int depth)
{
    FillFortPicture(picture, width, height, sourceX, sourceY, blending, palette, origin, sheet, depth);
}

/* WHAT IT DOES: Fills the record of one picture of the fort battle.
 * HOW: Sets its place to 0. A blended picture is taken from the sheet two further on, which
 *      holds the same pictures for blending; its number of blending is kept less 1.
 * Entry: the picture, its width and height, its place on the sheet, the blending or 0, the
 *        palette, the place it is counted from or 0, the sheet and the depth.
 * Exit: nothing. */
/* @implements 0x00607B3D ff7 FillFortPicture */
void FillFortPicture(u16 picture, s16 width, s16 height, s16 sourceX, s16 sourceY, u16 blending, u16 palette, int origin, int sheet, int depth)
{
    u16 blendNumber;
    FortPictureSetup *record;

    if (!blending) {
        blendNumber = 0;
    } else {
        blendNumber = blending - 1;
    }
    record = (FortPictureSetup *)(picture * 40 + (int)fortPictureRecords);
    record->width = width;
    record->height = height;
    record->x = 0;
    record->y = 0;
    record->depth = depth;
    record->unusedValue = fortPictureValue;
    record->origin = origin;
    record->sheet = sheet;
    record->palette = palette;
    if (blending) {
        record->isBlended = 1;
        record->sheet += 2;
    } else {
        record->isBlended = 0;
    }
    record->blendMode = blendNumber;
    record->sourceX = sourceX;
    record->sourceY = sourceY;
}

/* WHAT IT DOES: Draws a picture of the fort battle.
 * HOW: Takes the place given or, with 0xFFFF, the one it has, adds the place it is counted from
 *      and takes the view off. With double size, the sheets 1 to 6 have pictures twice as large
 *      in four parts of 256 by 256. The picture is then drawn from the part it lies in, or as
 *      two pieces when it lies across two. One that lies across all four is not drawn.
 * Entry: the picture and its place on the map.
 * Exit: nothing; the place in the record is changed. */
/* @implements 0x00607C35 ff7 DrawFortPicture */
void DrawFortPicture(u16 pictureNumber, u16 mapX, u16 mapY)
{
    int lowerRest;
    s16 screenX;
    int thisSourceBottom;
    SpritePaletteChoice *drawnQuad;
    int sourceTop;
    int sourceRight;
    int sourceHeight;
    int leftEdge;
    int theSourceWidth;
    FortPictureOrigin *origin;
    DrawnFortPicture *picture;
    s16 screenY;
    int myCutWidth;

    picture = (DrawnFortPicture *)(pictureNumber * 40 + (int)fortPictureRecords);
    if (mapX != 0xffff) {
        picture->x = mapX;
        picture->y = mapY;
    }
    if (picture->origin) {
        origin = picture->origin;
        picture->x += origin->x;
        picture->y += origin->y;
    }
    screenX = picture->x - fortViewX;
    screenY = picture->y - fortViewY;
    if (condorScreenMode == 2) {
        if (picture->sheet < 1 || picture->sheet > 6) {
            drawnQuad = AddTintedTexturedRect(screenX * 2, screenY * 2 + 20, picture->width * 2, picture->height * 2, picture->sourceX, picture->sourceY, picture->width, picture->height, -0x7f000001, picture->palette, picture->depth, 0x3f800000, fortSheets[picture->sheet].graphic);
            fortSheets[picture->sheet].isUsed = 1;
        } else {
            leftEdge = picture->sourceX * 2;
            theSourceWidth = picture->width * 2;
            sourceRight = picture->sourceX * 2 + theSourceWidth;
            sourceTop = picture->sourceY * 2;
            sourceHeight = picture->height * 2;
            thisSourceBottom = picture->sourceY * 2 + sourceHeight;
            if (sourceRight <= 256 && thisSourceBottom <= 256) {
                drawnQuad = AddTintedTexturedRect(screenX * 2, screenY * 2 + 20, picture->width * 2, picture->height * 2, leftEdge, sourceTop, theSourceWidth, sourceHeight, -0x7f000001, picture->palette, picture->depth, 0x3f800000, fortLargeSheets[picture->sheet - 1].topLeft);
                fortLargeSheets[picture->sheet - 1].topLeftUsed = 1;
                return;
            }
            if (leftEdge >= 256 && sourceTop >= 256) {
                drawnQuad = AddTintedTexturedRect(screenX * 2, screenY * 2 + 20, picture->width * 2, picture->height * 2, leftEdge - 256, sourceTop - 256, theSourceWidth, sourceHeight, -0x7f000001, picture->palette, picture->depth, 0x3f800000, fortLargeSheets[picture->sheet - 1].bottomRight);
                fortLargeSheets[picture->sheet - 1].bottomRightUsed = 1;
                return;
            }
            if (leftEdge >= 256 && thisSourceBottom <= 256) {
                drawnQuad = AddTintedTexturedRect(screenX * 2, screenY * 2 + 20, picture->width * 2, picture->height * 2, leftEdge - 256, sourceTop, theSourceWidth, sourceHeight, -0x7f000001, picture->palette, picture->depth, 0x3f800000, fortLargeSheets[picture->sheet - 1].topRight);
                fortLargeSheets[picture->sheet - 1].topRightUsed = 1;
                return;
            }
            if (sourceRight <= 256 && sourceTop >= 256) {
                drawnQuad = AddTintedTexturedRect(screenX * 2, screenY * 2 + 20, picture->width * 2, picture->height * 2, leftEdge, sourceTop - 256, theSourceWidth, sourceHeight, -0x7f000001, picture->palette, picture->depth, 0x3f800000, fortLargeSheets[picture->sheet - 1].bottomLeft);
                fortLargeSheets[picture->sheet - 1].bottomLeftUsed = 1;
                return;
            }
            if (thisSourceBottom <= 256) {
                myCutWidth = sourceRight - 256;
                drawnQuad = AddTintedTexturedRect(screenX * 2, screenY * 2 + 20, picture->width * 2 - myCutWidth, picture->height * 2, leftEdge, sourceTop, theSourceWidth - myCutWidth, sourceHeight, -0x7f000001, picture->palette, picture->depth, 0x3f800000, fortLargeSheets[picture->sheet - 1].topLeft);
                fortLargeSheets[picture->sheet - 1].topLeftUsed = 1;
                drawnQuad = AddTintedTexturedRect(screenX * 2 + picture->width * 2 - myCutWidth, screenY * 2 + 20, myCutWidth, picture->height * 2, 0, sourceTop, myCutWidth, sourceHeight, -0x7f000001, picture->palette, picture->depth, 0x3f800000, fortLargeSheets[picture->sheet - 1].topRight);
                fortLargeSheets[picture->sheet - 1].topRightUsed = 1;
                return;
            }
            if (sourceTop >= 256) {
                myCutWidth = sourceRight - 256;
                drawnQuad = AddTintedTexturedRect(screenX * 2, screenY * 2 + 20, picture->width * 2 - myCutWidth, picture->height * 2, leftEdge, sourceTop - 256, theSourceWidth - myCutWidth, sourceHeight, -0x7f000001, picture->palette, picture->depth, 0x3f800000, fortLargeSheets[picture->sheet - 1].bottomLeft);
                fortLargeSheets[picture->sheet - 1].bottomLeftUsed = 1;
                drawnQuad = AddTintedTexturedRect(screenX * 2 + picture->width * 2 - myCutWidth, screenY * 2 + 20, myCutWidth, picture->height * 2, 0, sourceTop - 256, myCutWidth, sourceHeight, -0x7f000001, picture->palette, picture->depth, 0x3f800000, fortLargeSheets[picture->sheet - 1].bottomRight);
                fortLargeSheets[picture->sheet - 1].bottomRightUsed = 1;
                return;
            }
            if (sourceRight <= 256) {
                lowerRest = thisSourceBottom - 256;
                drawnQuad = AddTintedTexturedRect(screenX * 2, screenY * 2 + 20, picture->width * 2, picture->height * 2 - lowerRest, leftEdge, sourceTop, theSourceWidth, sourceHeight - lowerRest, -0x7f000001, picture->palette, picture->depth, 0x3f800000, fortLargeSheets[picture->sheet - 1].topLeft);
                fortLargeSheets[picture->sheet - 1].topLeftUsed = 1;
                drawnQuad = AddTintedTexturedRect(screenX * 2, screenY * 2 + picture->height * 2 + 20 - lowerRest, picture->width * 2, lowerRest, leftEdge, 0, theSourceWidth, lowerRest, -0x7f000001, picture->palette, picture->depth, 0x3f800000, fortLargeSheets[picture->sheet - 1].bottomLeft);
                fortLargeSheets[picture->sheet - 1].bottomLeftUsed = 1;
                return;
            }
            if (leftEdge >= 256) {
                lowerRest = thisSourceBottom - 256;
                drawnQuad = AddTintedTexturedRect(screenX * 2, screenY * 2 + 20, picture->width * 2, picture->height * 2 - lowerRest, leftEdge - 256, sourceTop, theSourceWidth, sourceHeight - lowerRest, -0x7f000001, picture->palette, picture->depth, 0x3f800000, fortLargeSheets[picture->sheet - 1].topRight);
                fortLargeSheets[picture->sheet - 1].topRightUsed = 1;
                drawnQuad = AddTintedTexturedRect(screenX * 2, screenY * 2 + picture->height * 2 + 20 - lowerRest, picture->width * 2, lowerRest, leftEdge - 256, 0, theSourceWidth, lowerRest, -0x7f000001, picture->palette, picture->depth, 0x3f800000, fortLargeSheets[picture->sheet - 1].bottomRight);
                fortLargeSheets[picture->sheet - 1].bottomRightUsed = 1;
                return;
            }
        }
    } else {
        drawnQuad = AddTintedTexturedRect(screenX + condorOriginX, screenY + condorOriginY + 10, picture->width, picture->height, picture->sourceX, picture->sourceY, picture->width, picture->height, -0x7f000001, picture->palette, picture->depth, 0x3f800000, fortSheets[picture->sheet].graphic);
        fortSheets[picture->sheet].isUsed = 1;
    }
}

/* WHAT IT DOES: Draws a picture of the fort battle in green, for numbers of healing.
 * HOW: Works like the drawing of a common picture, but with pure green as the colour of the
 *      corners.
 * Entry: the picture and its place on the map.
 * Exit: nothing; the place in the record is changed. */
/* @implements 0x0060861B ff7 DrawFortPictureGreen */
void DrawFortPictureGreen(u16 pictureNumber, u16 mapX, s16 mapY)
{
    int lowerRest;
    s16 screenX;
    int thisSourceBottom;
    SpritePaletteChoice *drawnQuad;
    int sourceTop;
    u16 indexHeld;
    int sourceRight;
    int sourceHeight;
    int leftEdge;
    int theSourceWidth;
    GreenPictureOrigin *origin;
    GreenFortPicture *picture;
    s16 screenY;
    int myCutWidth;

    picture = (GreenFortPicture *)(pictureNumber * 40 + (int)fortPictureRecords);
    if (mapX != 0xffff) {
        picture->x = mapX;
        picture->y = mapY;
    }
    if (picture->origin) {
        origin = picture->origin;
        picture->x += origin->x;
        picture->y += origin->y;
    }
    screenX = picture->x - fortViewX;
    screenY = picture->y - fortViewY;
    if (condorScreenMode == 2) {
        if (picture->sheet < 1 || picture->sheet > 6) {
            drawnQuad = AddTexturedRect(condorOriginX + screenX * condorScale, condorOriginY + condorTopMargin + screenY * condorScale, picture->width * condorScale, picture->height * condorScale, picture->sourceX, picture->sourceY, picture->width, picture->height, 0, (int)picture->depth, 0x3f800000, fortSheets[picture->sheet].graphic);
            if (!drawnQuad) {
                return;
            }
            for (indexHeld = 0; indexHeld < 4; indexHeld++) {
                *(u8 *)((char *)drawnQuad + indexHeld * 4 + 94) = 0;
                *(u8 *)((char *)drawnQuad + indexHeld * 4 + 93) = 255;
                *(u8 *)((char *)drawnQuad + indexHeld * 4 + 92) = 0;
                *(u8 *)((char *)drawnQuad + indexHeld * 4 + 95) = 255;
            }
            fortSheets[picture->sheet].isUsed = 1;
        } else {
            leftEdge = picture->sourceX * 2;
            theSourceWidth = picture->width * 2;
            sourceRight = picture->sourceX * 2 + theSourceWidth;
            sourceTop = picture->sourceY * 2;
            sourceHeight = picture->height * 2;
            thisSourceBottom = picture->sourceY * 2 + sourceHeight;
            if (sourceRight <= 256 && thisSourceBottom <= 256) {
                AddTintedTexturedRect(screenX * 2, screenY * 2 + 20, picture->width * 2, picture->height * 2, leftEdge, sourceTop, theSourceWidth, sourceHeight, -0xff0100, picture->palette, picture->depth, 0x3f800000, fortLargeSheets[picture->sheet - 1].topLeft);
                fortLargeSheets[picture->sheet - 1].topLeftUsed = 1;
                return;
            }
            if (leftEdge >= 256 && sourceTop >= 256) {
                drawnQuad = AddTintedTexturedRect(screenX * 2, screenY * 2 + 20, picture->width * 2, picture->height * 2, leftEdge - 256, sourceTop - 256, theSourceWidth, sourceHeight, -0xff0100, picture->palette, picture->depth, 0x3f800000, fortLargeSheets[picture->sheet - 1].bottomRight);
                fortLargeSheets[picture->sheet - 1].bottomRightUsed = 1;
                return;
            }
            if (leftEdge >= 256 && thisSourceBottom <= 256) {
                drawnQuad = AddTintedTexturedRect(screenX * 2, screenY * 2 + 20, picture->width * 2, picture->height * 2, leftEdge - 256, sourceTop, theSourceWidth, sourceHeight, -0xff0100, picture->palette, picture->depth, 0x3f800000, fortLargeSheets[picture->sheet - 1].topRight);
                fortLargeSheets[picture->sheet - 1].topRightUsed = 1;
                return;
            }
            if (sourceRight <= 256 && sourceTop >= 256) {
                drawnQuad = AddTintedTexturedRect(screenX * 2, screenY * 2 + 20, picture->width * 2, picture->height * 2, leftEdge, sourceTop - 256, theSourceWidth, sourceHeight, -0xff0100, picture->palette, picture->depth, 0x3f800000, fortLargeSheets[picture->sheet - 1].bottomLeft);
                fortLargeSheets[picture->sheet - 1].bottomLeftUsed = 1;
                return;
            }
            if (thisSourceBottom <= 256) {
                myCutWidth = sourceRight - 256;
                drawnQuad = AddTintedTexturedRect(screenX * 2, screenY * 2 + 20, picture->width * 2 - myCutWidth, picture->height * 2, leftEdge, sourceTop, theSourceWidth - myCutWidth, sourceHeight, -0xff0100, picture->palette, picture->depth, 0x3f800000, fortLargeSheets[picture->sheet - 1].topLeft);
                fortLargeSheets[picture->sheet - 1].topLeftUsed = 1;
                drawnQuad = AddTintedTexturedRect(screenX * 2 + picture->width * 2 - myCutWidth, screenY * 2 + 20, myCutWidth, picture->height * 2, 0, sourceTop, myCutWidth, sourceHeight, -0xff0100, picture->palette, picture->depth, 0x3f800000, fortLargeSheets[picture->sheet - 1].topRight);
                fortLargeSheets[picture->sheet - 1].topRightUsed = 1;
                return;
            }
            if (sourceTop >= 256) {
                myCutWidth = sourceRight - 256;
                drawnQuad = AddTintedTexturedRect(screenX * 2, screenY * 2 + 20, picture->width * 2 - myCutWidth, picture->height * 2, leftEdge, sourceTop - 256, theSourceWidth - myCutWidth, sourceHeight, -0xff0100, picture->palette, picture->depth, 0x3f800000, fortLargeSheets[picture->sheet - 1].bottomLeft);
                fortLargeSheets[picture->sheet - 1].bottomLeftUsed = 1;
                drawnQuad = AddTintedTexturedRect(screenX * 2 + picture->width * 2 - myCutWidth, screenY * 2 + 20, myCutWidth, picture->height * 2, 0, sourceTop - 256, myCutWidth, sourceHeight, -0xff0100, picture->palette, picture->depth, 0x3f800000, fortLargeSheets[picture->sheet - 1].bottomRight);
                fortLargeSheets[picture->sheet - 1].bottomRightUsed = 1;
                return;
            }
            if (sourceRight <= 256) {
                lowerRest = thisSourceBottom - 256;
                drawnQuad = AddTintedTexturedRect(screenX * 2, screenY * 2 + 20, picture->width * 2, picture->height * 2 - lowerRest, leftEdge, sourceTop, theSourceWidth, sourceHeight - lowerRest, -0xff0100, picture->palette, picture->depth, 0x3f800000, fortLargeSheets[picture->sheet - 1].topLeft);
                fortLargeSheets[picture->sheet - 1].topLeftUsed = 1;
                drawnQuad = AddTintedTexturedRect(screenX * 2, screenY * 2 + picture->height * 2 + 20 - lowerRest, picture->width * 2, lowerRest, leftEdge, 0, theSourceWidth, lowerRest, -0xff0100, picture->palette, picture->depth, 0x3f800000, fortLargeSheets[picture->sheet - 1].bottomLeft);
                fortLargeSheets[picture->sheet - 1].bottomLeftUsed = 1;
                return;
            }
            if (leftEdge >= 256) {
                lowerRest = thisSourceBottom - 256;
                drawnQuad = AddTintedTexturedRect(screenX * 2, screenY * 2 + 20, picture->width * 2, picture->height * 2 - lowerRest, leftEdge - 256, sourceTop, theSourceWidth, sourceHeight - lowerRest, -0xff0100, picture->palette, picture->depth, 0x3f800000, fortLargeSheets[picture->sheet - 1].topRight);
                fortLargeSheets[picture->sheet - 1].topRightUsed = 1;
                drawnQuad = AddTintedTexturedRect(screenX * 2, screenY * 2 + picture->height * 2 + 20 - lowerRest, picture->width * 2, lowerRest, leftEdge - 256, 0, theSourceWidth, lowerRest, -0xff0100, picture->palette, picture->depth, 0x3f800000, fortLargeSheets[picture->sheet - 1].bottomRight);
                fortLargeSheets[picture->sheet - 1].bottomRightUsed = 1;
                return;
            }
        }
    } else {
        drawnQuad = AddTexturedRect(condorOriginX + screenX * condorScale, condorOriginY + condorTopMargin + screenY * condorScale, picture->width * condorScale, picture->height * condorScale, picture->sourceX, picture->sourceY, picture->width, picture->height, 0, (int)picture->depth, 0x3f800000, fortSheets[picture->sheet].graphic);
        if (!drawnQuad) {
            return;
        }
        for (indexHeld = 0; indexHeld < 4; indexHeld++) {
            *(u8 *)((char *)drawnQuad + indexHeld * 4 + 94) = 0;
            *(u8 *)((char *)drawnQuad + indexHeld * 4 + 93) = 255;
            *(u8 *)((char *)drawnQuad + indexHeld * 4 + 92) = 0;
            *(u8 *)((char *)drawnQuad + indexHeld * 4 + 95) = 255;
        }
        fortSheets[picture->sheet].isUsed = 1;
    }
}

/* WHAT IT DOES: Changes the place on the sheet a picture is taken from.
 * HOW: Writes both numbers to its record.
 * Entry: the picture and the new place.
 * Exit: nothing. */
/* @implements 0x00609111 ff7 SetFortPictureSource */
void SetFortPictureSource(u16 picture, s16 sourceX, s16 sourceY)
{
    FortPictureSource *record;

    record = (FortPictureSource *)(picture * 40 + (int)fortPictureRecords);
    record->sourceX = sourceX;
    record->sourceY = sourceY;
}

/* WHAT IT DOES: Changes the palette of a picture.
 * HOW: Writes it to its record.
 * Entry: the picture and the palette.
 * Exit: nothing. */
/* @implements 0x00609142 ff7 SetFortPicturePalette */
void SetFortPicturePalette(u16 picture, u16 palette)
{
    FortPicturePalette *record;

    record = (FortPicturePalette *)(picture * 40 + (int)fortPictureRecords);
    record->palette = palette;
}

/* WHAT IT DOES: Splits the numbers of units on both sides into tens and ones for display.
 * HOW: Takes the digits of fortAllyCount and then of fortEnemyCount one after the other and
 *      stores them in the records of two counters.
 * Entry: nothing.
 * Exit: nothing; the two records are filled. */
/* @implements 0x0060916C ff7 UpdateFortUnitCounts */
void UpdateFortUnitCounts(void)
{
    u8 digits[2];

    splitDigitCount = 0;
    numberToSplit = fortAllyCount;
    digits[0] = TakeNextFortDigit(10);
    digits[1] = TakeNextFortDigit(1);
    allyCountLength = 2;
    allyCountTens = digits[0];
    allyCountOnes = digits[1];
    allyCountShown = 1;
    splitDigitCount = 0;
    numberToSplit = fortEnemyCount;
    digits[0] = TakeNextFortDigit(10);
    digits[1] = TakeNextFortDigit(1);
    enemyCountLength = 2;
    enemyCountTens = digits[0];
    enemyCountOnes = digits[1];
    enemyCountShown = 1;
}

/* WHAT IT DOES: Sets the name and the number of a unit that are shown.
 * HOW: While the ring is open the number is the one the next unit of that kind gets. Without a
 *      slot two signs stand for the number. A ten that would be blank becomes 0.
 * Entry: the kind, or -1 to change nothing, and the slot of the unit, or -1 for none.
 * Exit: nothing. */
/* @implements 0x00609232 ff7 SetFortUnitTitle */
void SetFortUnitTitle(s16 kind, s16 slot)
{
    u8 digits[8];
    int unusedZero;

    unusedZero = 0;
    if (kind == -1) {
    } else {
        if (slot == -1) {
            digits[0] = 11;
            digits[1] = 11;
        } else {
            numberToSplit = fortUnits[slot].titleNumber;
            if (fortState == 7) {
                numberToSplit = nextFortUnitNumbers[kind];
            }
            splitDigitCount = 0;
            digits[0] = TakeNextFortDigit(10);
            digits[1] = TakeNextFortDigit(1);
            if (digits[0] == 255) {
                digits[0] = 0;
            }
        }
        lastTitleKind = kind;
        unitTitleKind = kind;
        unitTitleTens = digits[0];
        unitTitleOnes = digits[1];
        unitTitleShown = 1;
    }
}

/* WHAT IT DOES: Takes the next digit off the number that is being split.
 * HOW: Divides the number by the place value and keeps the rest. A leading zero gives 255, a
 *      blank, but the last digit of the number 0 gives 0. A counter tells how many digits were
 *      not blank.
 * Entry: the place value: 10 for tens, 1 for ones.
 * Exit: the digit, or 255 for a blank. */
/* @implements 0x00609303 ff7 TakeNextFortDigit */
u8 TakeNextFortDigit(int placeValue)
{
    u8 digit;

    if (!numberToSplit) {
        if (!splitDigitCount) {
            if (placeValue != 1) {
                return 0xff;
            }
            return 0;
        }
        return 0;
    }
    if (!(numberToSplit / placeValue)) {
        if (!splitDigitCount) {
            return 0xff;
        }
        return 0;
    }
    splitDigitCount++;
    digit = numberToSplit / placeValue;
    numberToSplit -= numberToSplit / placeValue * placeValue;
    return digit;
}

/* WHAT IT DOES: Sets the numbers in the windows of the ring for a kind of unit: health, attack,
 *      range, gil and price.
 * HOW: An attack or a range of 0 is shown as a sign. A range above 1 is shown as 1, a sign and
 *      the range. The attack is moved to the left by half a digit for each digit it has more
 *      than one. A list with the places of the 14 pictures of units is filled as well and never
 *      read.
 * Entry: the kind.
 * Exit: nothing. */
/* @implements 0x00609390 ff7 SetHireNumbers */
void SetHireNumbers(s16 kind)
{
    u8 numberDigits[12];
    u8 myPortraitPlaces[4];
    u8 places2To3Used[4];
    u8 places4To5[4];
    u8 fourthPlaces[4];
    u8 places8To9[4];
    u8 curPlaces10To11[4];
    u8 places12To13[4];
    int thisUnused;
    int digitUsed;
    int unused;
    u16 *myDataOffset;
    HireKindValues *kindValues;

    myPortraitPlaces[0] = 10;
    myPortraitPlaces[1] = 6;
    myPortraitPlaces[2] = 0;
    myPortraitPlaces[3] = 0;
    places2To3Used[0] = 0;
    places2To3Used[1] = 2;
    places2To3Used[2] = 0;
    places2To3Used[3] = 4;
    places4To5[0] = 0;
    places4To5[1] = 6;
    places4To5[2] = 5;
    places4To5[3] = 0;
    fourthPlaces[0] = 5;
    fourthPlaces[1] = 2;
    fourthPlaces[2] = 5;
    fourthPlaces[3] = 4;
    places8To9[0] = 5;
    places8To9[1] = 6;
    places8To9[2] = 10;
    places8To9[3] = 6;
    curPlaces10To11[0] = 10;
    curPlaces10To11[1] = 6;
    curPlaces10To11[2] = 10;
    curPlaces10To11[3] = 6;
    places12To13[0] = 10;
    places12To13[1] = 0;
    places12To13[2] = 10;
    places12To13[3] = 2;
    hirePictureKind = kind;
    myDataOffset = (u16 *)fortData;
    kindValues = (HireKindValues *)((int)fortData + (*myDataOffset & 0xffff));
    *(int *)&kindValues += kind * 32;
    numberToSplit = kindValues->health;
    splitDigitCount = 0;
    numberDigits[0] = TakeNextFortDigit(100);
    numberDigits[1] = TakeNextFortDigit(10);
    numberDigits[2] = TakeNextFortDigit(1);
    for (digitUsed = 0; digitUsed < 3; digitUsed++) {
        fortHealthDigits[digitUsed] = numberDigits[digitUsed];
    }
    fortHealthLength = 3;
    fortHealthShown = 1;
    hireHealthShift = 0;
    numberToSplit = kindValues->attack;
    if (!numberToSplit) {
        numberDigits[0] = 0;
        numberDigits[1] = 14;
        for (digitUsed = 0; digitUsed < 2; digitUsed++) {
            hireAttackDigits[digitUsed] = numberDigits[digitUsed];
        }
        hireAttackLength = 2;
        hireAttackShown = 1;
        hireAttackShift = 0;
    } else {
        splitDigitCount = 0;
        numberDigits[0] = TakeNextFortDigit(100);
        numberDigits[1] = TakeNextFortDigit(10);
        numberDigits[2] = TakeNextFortDigit(1);
        for (digitUsed = 0; digitUsed < 3; digitUsed++) {
            hireAttackDigits[digitUsed] = numberDigits[digitUsed];
        }
        hireAttackLength = 3;
        hireAttackShown = 1;
        hireAttackShift = 8;
        if (numberDigits[1] != 255) {
            hireAttackShift = 4;
        }
        if (numberDigits[0] != 255) {
            hireAttackShift = 0;
        }
    }
    numberToSplit = kindValues->range;
    if (numberToSplit <= 1) {
        numberDigits[0] = 0;
        numberDigits[1] = 0;
        if (!numberToSplit) {
            numberDigits[2] = 14;
        } else {
            numberDigits[2] = 1;
        }
        for (digitUsed = 0; digitUsed < 3; digitUsed++) {
            hireRangeDigits[digitUsed] = numberDigits[digitUsed];
        }
        hireRangeLength = 3;
        hireRangeShown = 1;
    } else {
        numberDigits[0] = 1;
        numberDigits[1] = 13;
        numberDigits[2] = numberToSplit;
        for (digitUsed = 0; digitUsed < 3; digitUsed++) {
            hireRangeDigits[digitUsed] = numberDigits[digitUsed];
        }
    }
    hireRangeLength = 3;
    hireRangeShown = 1;
    SetHireMoney(kindValues);
}

/* WHAT IT DOES: Sets the player's gil and the price of a kind of unit in the window of the
 *      ring.
 * HOW: Each has seven digits, of which the price uses four, and three pictures with the unit of
 *      money behind them. The price is kept for the hiring as well.
 * Entry: the entry of the kind.
 * Exit: nothing. */
/* @implements 0x006096B8 ff7 SetHireMoney */
void SetHireMoney(HireKindValues *kindEntry)
{
    u8 highDigits[4];
    u8 theLowDigits[4];
    u8 lastSigns[4];
    int curDigit;

    numberToSplit = fortMoney;
    splitDigitCount = 0;
    highDigits[0] = TakeNextFortDigit(0xf4240);
    highDigits[1] = TakeNextFortDigit(0x186a0);
    highDigits[2] = TakeNextFortDigit(0x2710);
    highDigits[3] = TakeNextFortDigit(1000);
    theLowDigits[0] = TakeNextFortDigit(100);
    theLowDigits[1] = TakeNextFortDigit(10);
    theLowDigits[2] = TakeNextFortDigit(1);
    theLowDigits[3] = 139;
    lastSigns[0] = 140;
    lastSigns[1] = 141;
    for (curDigit = 0; curDigit < 10; curDigit++) {
        *(int *)((char *)fortNumbers + curDigit * 4) = highDigits[curDigit];
    }
    fortNumbers[0].digitCount = 10;
    fortNumbers[0].isShown = 1;
    hirePrice = kindEntry->price;
    numberToSplit = kindEntry->price;
    splitDigitCount = 0;
    highDigits[0] = 0;
    highDigits[1] = 0;
    highDigits[2] = 0;
    highDigits[3] = TakeNextFortDigit(1000);
    theLowDigits[0] = TakeNextFortDigit(100);
    theLowDigits[1] = TakeNextFortDigit(10);
    theLowDigits[2] = TakeNextFortDigit(1);
    theLowDigits[3] = 139;
    lastSigns[0] = 140;
    lastSigns[1] = 141;
    for (curDigit = 0; curDigit < 10; curDigit++) {
        hirePriceDigits[curDigit] = highDigits[curDigit];
    }
    hirePriceLength = 10;
    hirePriceShown = 1;
}

/* WHAT IT DOES: Sets the health of the chosen unit and its highest health for the window.
 * HOW: Puts three blanks, both numbers with a stroke between them and the name of the unit.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0060983D ff7 UpdateFortUnitHealth */
void UpdateFortUnitHealth(void)
{
    u8 highDigits[4];
    u8 theLowDigits[4];
    u8 lastDigits[4];
    int curDigit;

    highDigits[0] = 0;
    highDigits[1] = 0;
    highDigits[2] = 0;
    splitDigitCount = 0;
    numberToSplit = fortUnits[chosenFortUnit].health;
    highDigits[3] = TakeNextFortDigit(100);
    theLowDigits[0] = TakeNextFortDigit(10);
    theLowDigits[1] = TakeNextFortDigit(1);
    theLowDigits[2] = 12;
    splitDigitCount = 0;
    numberToSplit = fortUnits[chosenFortUnit].fullHealth;
    theLowDigits[3] = TakeNextFortDigit(100);
    lastDigits[0] = TakeNextFortDigit(10);
    lastDigits[1] = TakeNextFortDigit(1);
    for (curDigit = 0; curDigit < 10; curDigit++) {
        fortHealthDigits[curDigit] = highDigits[curDigit];
    }
    fortHealthLength = 10;
    fortHealthShown = 1;
    SetFortUnitTitle(fortUnits[chosenFortUnit].kind, chosenFortUnit);
}

/* WHAT IT DOES: Keeps the present place of the view for the frame that is drawn.
 * HOW: Copies both edges.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00609949 ff7 HoldFortView */
void HoldFortView(void)
{
    drawnFortViewX = fortViewX;
    drawnFortViewY = fortViewY;
}

/* WHAT IT DOES: Draws the map, or the help picture in its place.
 * HOW: While units are placed and no state waits, the map has the brightness that is just
 *      fading. In the battle it has one of three steps: 128, 80 or 48. The help picture is
 *      copied straight to the picture that is being drawn, by a way of its own for the software
 *      driver.
 * Entry: nothing.
 * Exit: always 1. */
/* @implements 0x00609968 ff7 DrawFortMap */
s16 DrawFortMap(void)
{
    int targetRect[4];
    int scaledTop;
    int ownSoftwarePitch;
    int softwarePixels;
    int scaledLeft;
    int sourceRect[4];

    if (!fortStateTime && fortPhase == 1) {
        SetRect((int)targetRect, condorViewLeft, condorViewTop, condorViewWidth + condorViewLeft - condorOriginX, condorViewHeight + condorTopMargin);
        SetRect((int)sourceRect, drawnFortViewX, drawnFortViewY, drawnFortViewX + 320, drawnFortViewY + 220);
        DrawFortMapParts((GraphicsPaletteOrRect *)sourceRect, (GraphicsPaletteOrRect *)targetRect, fortBrightness);
        return 1;
    }
    if (fortState == 14) {
        if (fortHelpPicture) {
            SetRect((int)targetRect, condorViewLeft, condorViewTop, condorViewWidth + condorViewLeft - condorOriginX, condorViewHeight + condorTopMargin);
            SetRect((int)sourceRect, 0, 0, condorViewWidth, condorViewHeight);
            if (!condorDriverKind) {
                CopyHelpToSurface(condorBackSurface, fortHelpPicture, (GraphicsPaletteOrRect *)sourceRect, (GraphicsPaletteOrRect *)targetRect, condorViewWidth);
            } else {
                if (GetSoftwarePicture((SoftwarePictureInfo *)&ownSoftwarePitch, GetGraphicsState())) {
                    CopyHelpToPicture(softwarePixels, fortHelpPicture, (GraphicsPaletteOrRect *)sourceRect, (GraphicsPaletteOrRect *)targetRect, condorViewWidth, ownSoftwarePitch);
                }
            }
        }
        return 1;
    }
    scaledLeft = drawnFortViewX * condorScale;
    scaledTop = drawnFortViewY * condorScale;
    switch (fortFade) {
    case 0:
    case 1:
        SetRect((int)targetRect, condorViewLeft, condorViewTop, condorViewWidth + condorViewLeft - condorOriginX, condorViewHeight + condorTopMargin);
        SetRect((int)sourceRect, drawnFortViewX, drawnFortViewY, drawnFortViewX + 320, drawnFortViewY + 220);
        DrawFortMapParts((GraphicsPaletteOrRect *)sourceRect, (GraphicsPaletteOrRect *)targetRect, 128);
        break;
    case 2:
        SetRect((int)targetRect, condorViewLeft, condorViewTop, condorViewWidth + condorViewLeft - condorOriginX, condorViewHeight + condorTopMargin);
        SetRect((int)sourceRect, drawnFortViewX, drawnFortViewY, drawnFortViewX + 320, drawnFortViewY + 220);
        DrawFortMapParts((GraphicsPaletteOrRect *)sourceRect, (GraphicsPaletteOrRect *)targetRect, 80);
        break;
    case 3:
        SetRect((int)targetRect, condorViewLeft, condorViewTop, condorViewWidth + condorViewLeft - condorOriginX, condorViewHeight + condorTopMargin);
        SetRect((int)sourceRect, drawnFortViewX, drawnFortViewY, drawnFortViewX + 320, drawnFortViewY + 220);
        DrawFortMapParts((GraphicsPaletteOrRect *)sourceRect, (GraphicsPaletteOrRect *)targetRect, 48);
    }
    return 1;
}

/* WHAT IT DOES: Starts to make the map bright again.
 * HOW: Sets the kind of fading to 1 for both drawing buffers.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00609CF9 ff7 BrightenFort */
void BrightenFort(void)
{
    fortFade = 1;
    fortFadeSecondBuffer = 1;
    fortFadeFirstBuffer = fortFadeSecondBuffer;
}

/* WHAT IT DOES: Starts to dim the map.
 * HOW: Sets the kind of fading to 2 for both drawing buffers.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00609D1C ff7 DimFort */
void DimFort(void)
{
    fortFade = 2;
    fortFadeSecondBuffer = 1;
    fortFadeFirstBuffer = fortFadeSecondBuffer;
}

/* WHAT IT DOES: Starts to make the map dark.
 * HOW: Sets the kind of fading to 3 for both drawing buffers.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00609D3F ff7 DarkenFort */
void DarkenFort(void)
{
    fortFade = 3;
    fortFadeSecondBuffer = 1;
    fortFadeFirstBuffer = fortFadeSecondBuffer;
}

/* WHAT IT DOES: Notes that the fading is done in the present drawing buffer.
 * HOW: When it is done in both, the kind of fading is kept as the last one and the fading ends.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00609D62 ff7 EndFortFadeInBuffer */
void EndFortFadeInBuffer(void)
{
    if (!fortDrawBuffer) {
        fortFadeFirstBuffer = 0;
    } else {
        fortFadeSecondBuffer = 0;
    }
    if (!(fortFadeFirstBuffer | fortFadeSecondBuffer)) {
        lastFortFade = fortFade;
        fortFade = 0;
    }
}

/* WHAT IT DOES: Makes the map brighter by one step.
 * HOW: Adds 16 until 128 is reached.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00609DAF ff7 StepFortBrighten */
void StepFortBrighten(void)
{
    s16 brightness;

    brightness = fortBrightness & 0xff;
    if (brightness < 128) {
        fortBrightness += 16;
    } else {
        EndFortFadeInBuffer();
    }
}

/* WHAT IT DOES: Moves the brightness of the map by one step to 80.
 * HOW: Takes 16 off when the map was bright and adds 16 when it was dark. When it was dimmed
 *      already, the fading ends at once. When the last kind is none of these, it never ends.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00609DE7 ff7 StepFortDim */
void StepFortDim(void)
{
    if (lastFortFade == 1) {
        if (fortBrightness > 80) {
            fortBrightness -= 16;
        } else {
            EndFortFadeInBuffer();
        }
    }
    if (lastFortFade == 3) {
        if (fortBrightness < 80) {
            fortBrightness += 16;
        } else {
            EndFortFadeInBuffer();
        }
    }
    if (lastFortFade == 2) {
        EndFortFadeInBuffer();
    }
}

/* WHAT IT DOES: Makes the map darker by one step.
 * HOW: Takes 16 off until 48 is reached.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00609E51 ff7 StepFortDarken */
void StepFortDarken(void)
{
    if (fortBrightness > 48) {
        fortBrightness -= 16;
    } else {
        EndFortFadeInBuffer();
    }
}

/* WHAT IT DOES: Moves the brightness of the map on.
 * HOW: Calls the step for the present kind of fading. Also clears the counter of the changed
 *      poses, which nothing else reads.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00609E73 ff7 UpdateFortBrightness */
void UpdateFortBrightness(void)
{
    if (fortPoseChanges) {
        fortPoseChanges = 0;
    }
    switch (fortFade) {
    case 1:
        StepFortBrighten();
        break;
    case 2:
        StepFortDim();
        break;
    case 3:
        StepFortDarken();
    }
}

/* WHAT IT DOES: Adds a rectangle of the map to its sprite.
 * HOW: Fills the four corners: upper left, lower left, upper right and lower right. All have
 *      the same colour and depth and no fog.
 * Entry: the record that describes the rectangle.
 * Exit: nothing. */
/* @implements 0x00609EBF ff7 AddFortMapQuad */
void AddFortMapQuad(FortMapQuad *quad)
{
    ScreenVertex *lowerRight;
    ScreenVertex *curUpperRight;
    ScreenVertex *corner2;
    ScreenVertex *upperLeft;

    if (ReserveSpritePrimitives(1, quad->sprite)) {
        *quad->sprite->currentPalette = quad->palette;
        quad->sprite->lastPalette = quad->palette;
        upperLeft = quad->sprite->currentVertices;
        *(int *)&upperLeft->x = *(int *)((char *)quad + 8);
        *(int *)&upperLeft->y = *(int *)((char *)quad + 12);
        upperLeft->z = quad->depth;
        upperLeft->rhw = 0x3f800000;
        upperLeft->colour = quad->colour;
        upperLeft->specular = -0x1000000;
        upperLeft->u = *(int *)((char *)quad + 28);
        upperLeft->v = *(int *)((char *)quad + 32);
        corner2 = quad->sprite->currentVertices + 1;
        *(int *)&corner2->x = *(int *)((char *)quad + 8);
        corner2->y = quad->y + quad->height;
        corner2->z = quad->depth;
        corner2->rhw = 0x3f800000;
        corner2->colour = quad->colour;
        corner2->specular = -0x1000000;
        corner2->u = *(int *)((char *)quad + 28);
        *(float *)&corner2->v = quad->v + quad->vHeight;
        curUpperRight = quad->sprite->currentVertices + 2;
        curUpperRight->x = quad->x + quad->width;
        *(int *)&curUpperRight->y = *(int *)((char *)quad + 12);
        curUpperRight->z = quad->depth;
        curUpperRight->rhw = 0x3f800000;
        curUpperRight->colour = quad->colour;
        curUpperRight->specular = -0x1000000;
        *(float *)&curUpperRight->u = quad->u + quad->uWidth;
        curUpperRight->v = *(int *)((char *)quad + 32);
        lowerRight = quad->sprite->currentVertices + 3;
        lowerRight->x = quad->x + quad->width;
        lowerRight->y = quad->y + quad->height;
        lowerRight->z = quad->depth;
        lowerRight->rhw = 0x3f800000;
        lowerRight->colour = quad->colour;
        lowerRight->specular = -0x1000000;
        *(float *)&lowerRight->u = quad->u + quad->uWidth;
        *(float *)&lowerRight->v = quad->v + quad->vHeight;
    }
}

/* WHAT IT DOES: Draws the part of the map that is in view.
 * HOW: The map is made of eight pictures of 256 by 256. For each that is in view the piece
 *      inside the view is worked out and added as one rectangle. The brightness goes into the
 *      colour of the corners, where 128 stands for full.
 * Entry: the part of the map, its place on the screen and the brightness.
 * Exit: nothing. */
/* @implements 0x0060A0D0 ff7 DrawFortMapParts */
void DrawFortMapParts(GraphicsPaletteOrRect *mapRect, GraphicsPaletteOrRect *screenRect, u8 brightness)
{
    int thisPartLeft;
    int partTopNow;
    int ownUnused[2];
    u16 onePart;
    int grey;
    int ownQuadSprite;
    int quadPalette;
    float screenX;
    float thisQuadY;
    float quadWidth;
    float screenHeight;
    int theQuadDepth;
    float quadU;
    float sourceV;
    float widthU;
    float theQuadVHeight;
    int quadColourHere;
    int partHeightValue;
    int partWidth;

    grey = brightness * 2;
    if (grey > 255) {
        grey = 255;
    }
    quadColourHere = grey << 16 | ~0x7fffffff | grey * 256 | grey;
    for (onePart = 0; onePart < 8; onePart++) {
        if (fortMapPlaces[onePart].x + 256 < mapRect->options || fortMapPlaces[onePart].x > mapRect->bitsPerPixel) {
            continue;
        }
        if (fortMapPlaces[onePart].y + 256 < mapRect->colourCount || fortMapPlaces[onePart].y > mapRect->paletteCount) {
            continue;
        }
        thisPartLeft = fortMapPlaces[onePart].x > mapRect->options ? fortMapPlaces[onePart].x : mapRect->options;
        partTopNow = fortMapPlaces[onePart].y > mapRect->colourCount ? fortMapPlaces[onePart].y : mapRect->colourCount;
        partWidth = (fortMapPlaces[onePart].x + 256 < mapRect->bitsPerPixel ? fortMapPlaces[onePart].x + 256 : mapRect->bitsPerPixel) - thisPartLeft;
        partHeightValue = (fortMapPlaces[onePart].y + 256 < mapRect->paletteCount ? fortMapPlaces[onePart].y + 256 : mapRect->paletteCount) - partTopNow;
        quadPalette = 0;
        ownQuadSprite = fortMapPictures[onePart].graphic;
        theQuadDepth = 0x3f7ae148;
        screenX = (float)(screenRect->options + (thisPartLeft - mapRect->options) * condorScale);
        thisQuadY = (float)(screenRect->colourCount + (partTopNow - mapRect->colourCount) * condorScale);
        quadWidth = (float)(partWidth * condorScale);
        screenHeight = (float)(partHeightValue * condorScale);
        thisPartLeft -= fortMapPlaces[onePart].x;
        partTopNow -= fortMapPlaces[onePart].y;
        quadU = (float)thisPartLeft / 256.0f;
        sourceV = (float)partTopNow / 256.0f;
        widthU = (float)partWidth / 256.0f;
        theQuadVHeight = (float)partHeightValue / 256.0f;
        AddFortMapQuad((FortMapQuad *)&ownQuadSprite);
        fortMapPictures[onePart].isUsed = 1;
    }
}
