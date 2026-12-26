#include "game.h"

/* WHAT IT DOES: Gives the width of a line of the rolling names.
 * HOW: Adds the widths of its letters from a table. 127 ends the line. A line with the mark 48
 *      counts as wide as the picture, so it begins at the left edge.
 * Entry: the line, and how often the widths are halved for smaller letters.
 * Exit: the width. */
/* @implements 0x0079E300 ff7 GetCreditsTextWidth */
int GetCreditsTextWidth(s8 *text, int halvings)
{
    int sheetRow;
    int sheetColumn;
    int sum;

    sum = 0;
    while (*text != 127) {
        if (*text > 47) {
            switch (*text) {
            case 48:
                return creditsWidth;
            }
        } else {
            sheetColumn = *text % 8;
            sheetRow = *text / 8;
            sum += creditsLetterWidths[sheetColumn + sheetRow * 8] >> halvings;
        }
        text++;
    }
    return sum;
}

/* WHAT IT DOES: Draws a line of the rolling names with large letters from the first font file.
 * HOW: Letters lie 8 to a row on the sheet and are 32 by 40 in size; each moves the place on by
 *      its width from the table. 127 ends the line, and the mark 48 goes on at the middle of
 *      the picture. The table of letter drawers calls it for font 0 in the large size.
 * Entry: the place from the left and from above, the line and the palette.
 * Exit: nothing. */
/* @implements 0x0079E392 ff7 DrawCreditsLargeText1 */
void DrawCreditsLargeText1(int textX, int textY, s8 *text, int palette)
{
    ScreenVertex *lowerRightKept;
    ScreenVertex *theUpperRight;
    ScreenVertex *lowerLeft;
    ScreenVertex *theUpperLeft;
    int sheetRow;
    float oneLetterHeight;
    int sheetColumn;
    float widthU;
    int screenY;
    int depth;
    int theScreenX;
    float topV;
    float leftUCur;

    depth = 0x3dcccccd;
    widthU = 0.125f;
    oneLetterHeight = 0.15625f;
    while (*text != 127) {
        if (*text > 47) {
            switch (*text) {
            case 48:
                textX = creditsWidth >> 1;
            }
        } else {
            sheetColumn = *text % 8;
            sheetRow = *text / 8;
            leftUCur = (float)sheetColumn * 0.125f;
            topV = (float)sheetRow * 0.15625f;
            if (ReserveSpritePrimitives(1, (DrawingList *)creditsFontSprites[0])) {
                theScreenX = textX + creditsLeft;
                screenY = textY + creditsTop;
                theUpperLeft = (ScreenVertex *)*(int *)((char *)creditsFontSprites[0] + 112);
                theUpperLeft->x = (float)theScreenX;
                theUpperLeft->y = (float)screenY;
                theUpperLeft->z = depth;
                theUpperLeft->rhw = 0x3f800000;
                theUpperLeft->colour = -0x7f000001;
                theUpperLeft->specular = -0x1000000;
                theUpperLeft->u = *(int *)&leftUCur;
                theUpperLeft->v = *(int *)&topV;
                lowerLeft = (ScreenVertex *)(*(int *)((char *)creditsFontSprites[0] + 112) + 32);
                lowerLeft->x = (float)theScreenX;
                lowerLeft->y = (float)screenY + 40.0f;
                lowerLeft->z = depth;
                lowerLeft->rhw = 0x3f800000;
                lowerLeft->colour = -0x7f000001;
                lowerLeft->specular = -0x1000000;
                lowerLeft->u = *(int *)&leftUCur;
                *(float *)&lowerLeft->v = topV + oneLetterHeight;
                theUpperRight = (ScreenVertex *)(*(int *)((char *)creditsFontSprites[0] + 112) + 64);
                theUpperRight->x = (float)theScreenX + 32.0f;
                theUpperRight->y = (float)screenY;
                theUpperRight->z = depth;
                theUpperRight->rhw = 0x3f800000;
                theUpperRight->colour = -0x7f000001;
                theUpperRight->specular = -0x1000000;
                *(float *)&theUpperRight->u = leftUCur + widthU;
                theUpperRight->v = *(int *)&topV;
                lowerRightKept = (ScreenVertex *)(*(int *)((char *)creditsFontSprites[0] + 112) + 96);
                lowerRightKept->x = (float)theScreenX + 32.0f;
                lowerRightKept->y = (float)screenY + 40.0f;
                lowerRightKept->z = depth;
                lowerRightKept->rhw = 0x3f800000;
                lowerRightKept->colour = -0x7f000001;
                lowerRightKept->specular = -0x1000000;
                *(float *)&lowerRightKept->u = leftUCur + widthU;
                *(float *)&lowerRightKept->v = topV + oneLetterHeight;
                *(u8 *)*(int *)((char *)creditsFontSprites[0] + 120) = palette;
                *(int *)((char *)creditsFontSprites[0] + 124) = palette;
            }
            textX += creditsLetterWidths[sheetColumn + sheetRow * 8];
        }
        text++;
    }
}

/* WHAT IT DOES: Draws a line of the rolling names with large letters from the third font file.
 * HOW: Letters lie 8 to a row on the sheet and are 32 by 40 in size; each moves the place on by
 *      its width from the table. 127 ends the line, and the mark 48 goes on at the middle of
 *      the picture. The table of letter drawers calls it for font 1 in the large size.
 * Entry: the place from the left and from above, the line and the palette.
 * Exit: nothing. */
/* @implements 0x0079E619 ff7 DrawCreditsLargeText2 */
void DrawCreditsLargeText2(int textX, int textY, s8 *text, int palette)
{
    ScreenVertex *lowerRightKept;
    ScreenVertex *theUpperRight;
    ScreenVertex *lowerLeft;
    ScreenVertex *theUpperLeft;
    int sheetRow;
    float oneLetterHeight;
    int sheetColumn;
    float widthU;
    int screenY;
    int depth;
    int theScreenX;
    float topV;
    float leftUCur;

    depth = 0x3dcccccd;
    widthU = 0.125f;
    oneLetterHeight = 0.15625f;
    while (*text != 127) {
        if (*text > 47) {
            switch (*text) {
            case 48:
                textX = creditsWidth >> 1;
            }
        } else {
            sheetColumn = *text % 8;
            sheetRow = *text / 8;
            leftUCur = (float)sheetColumn * 0.125f;
            topV = (float)sheetRow * 0.15625f;
            if (ReserveSpritePrimitives(1, creditsFontSprite3)) {
                theScreenX = textX + creditsLeft;
                screenY = textY + creditsTop;
                theUpperLeft = creditsFontSprite3->currentVertices;
                theUpperLeft->x = (float)theScreenX;
                theUpperLeft->y = (float)screenY;
                theUpperLeft->z = depth;
                theUpperLeft->rhw = 0x3f800000;
                theUpperLeft->colour = -0x7f000001;
                theUpperLeft->specular = -0x1000000;
                theUpperLeft->u = *(int *)&leftUCur;
                theUpperLeft->v = *(int *)&topV;
                lowerLeft = creditsFontSprite3->currentVertices + 1;
                lowerLeft->x = (float)theScreenX;
                lowerLeft->y = (float)screenY + 40.0f;
                lowerLeft->z = depth;
                lowerLeft->rhw = 0x3f800000;
                lowerLeft->colour = -0x7f000001;
                lowerLeft->specular = -0x1000000;
                lowerLeft->u = *(int *)&leftUCur;
                *(float *)&lowerLeft->v = topV + oneLetterHeight;
                theUpperRight = creditsFontSprite3->currentVertices + 2;
                theUpperRight->x = (float)theScreenX + 32.0f;
                theUpperRight->y = (float)screenY;
                theUpperRight->z = depth;
                theUpperRight->rhw = 0x3f800000;
                theUpperRight->colour = -0x7f000001;
                theUpperRight->specular = -0x1000000;
                *(float *)&theUpperRight->u = leftUCur + widthU;
                theUpperRight->v = *(int *)&topV;
                lowerRightKept = creditsFontSprite3->currentVertices + 3;
                lowerRightKept->x = (float)theScreenX + 32.0f;
                lowerRightKept->y = (float)screenY + 40.0f;
                lowerRightKept->z = depth;
                lowerRightKept->rhw = 0x3f800000;
                lowerRightKept->colour = -0x7f000001;
                lowerRightKept->specular = -0x1000000;
                *(float *)&lowerRightKept->u = leftUCur + widthU;
                *(float *)&lowerRightKept->v = topV + oneLetterHeight;
                *creditsFontSprite3->currentPalette = palette;
                creditsFontSprite3->lastPalette = palette;
            }
            textX += creditsLetterWidths[sheetColumn + sheetRow * 8];
        }
        text++;
    }
}

/* WHAT IT DOES: Draws a line of the rolling names with large letters from the second font file.
 * HOW: Letters lie 8 to a row on the sheet and are 32 by 40 in size; each moves the place on by
 *      its width from the table. 127 ends the line, and the mark 48 goes on at the middle of
 *      the picture. The table of letter drawers calls it for font 2 in the large size.
 * Entry: the place from the left and from above, the line and the palette.
 * Exit: nothing. */
/* @implements 0x0079E8A0 ff7 DrawCreditsLargeText3 */
void DrawCreditsLargeText3(int textX, int textY, s8 *text, int palette)
{
    ScreenVertex *lowerRightKept;
    ScreenVertex *theUpperRight;
    ScreenVertex *lowerLeft;
    ScreenVertex *theUpperLeft;
    int sheetRow;
    float oneLetterHeight;
    int sheetColumn;
    float widthU;
    int screenY;
    int depth;
    int theScreenX;
    float topV;
    float leftUCur;

    depth = 0x3dcccccd;
    widthU = 0.125f;
    oneLetterHeight = 0.15625f;
    while (*text != 127) {
        if (*text > 47) {
            switch (*text) {
            case 48:
                textX = creditsWidth >> 1;
            }
        } else {
            sheetColumn = *text % 8;
            sheetRow = *text / 8;
            leftUCur = (float)sheetColumn * 0.125f;
            topV = (float)sheetRow * 0.15625f;
            if (ReserveSpritePrimitives(1, creditsFontSprite2)) {
                theScreenX = textX + creditsLeft;
                screenY = textY + creditsTop;
                theUpperLeft = creditsFontSprite2->currentVertices;
                theUpperLeft->x = (float)theScreenX;
                theUpperLeft->y = (float)screenY;
                theUpperLeft->z = depth;
                theUpperLeft->rhw = 0x3f800000;
                theUpperLeft->colour = -0x7f000001;
                theUpperLeft->specular = -0x1000000;
                theUpperLeft->u = *(int *)&leftUCur;
                theUpperLeft->v = *(int *)&topV;
                lowerLeft = creditsFontSprite2->currentVertices + 1;
                lowerLeft->x = (float)theScreenX;
                lowerLeft->y = (float)screenY + 40.0f;
                lowerLeft->z = depth;
                lowerLeft->rhw = 0x3f800000;
                lowerLeft->colour = -0x7f000001;
                lowerLeft->specular = -0x1000000;
                lowerLeft->u = *(int *)&leftUCur;
                *(float *)&lowerLeft->v = topV + oneLetterHeight;
                theUpperRight = creditsFontSprite2->currentVertices + 2;
                theUpperRight->x = (float)theScreenX + 32.0f;
                theUpperRight->y = (float)screenY;
                theUpperRight->z = depth;
                theUpperRight->rhw = 0x3f800000;
                theUpperRight->colour = -0x7f000001;
                theUpperRight->specular = -0x1000000;
                *(float *)&theUpperRight->u = leftUCur + widthU;
                theUpperRight->v = *(int *)&topV;
                lowerRightKept = creditsFontSprite2->currentVertices + 3;
                lowerRightKept->x = (float)theScreenX + 32.0f;
                lowerRightKept->y = (float)screenY + 40.0f;
                lowerRightKept->z = depth;
                lowerRightKept->rhw = 0x3f800000;
                lowerRightKept->colour = -0x7f000001;
                lowerRightKept->specular = -0x1000000;
                *(float *)&lowerRightKept->u = leftUCur + widthU;
                *(float *)&lowerRightKept->v = topV + oneLetterHeight;
                *creditsFontSprite2->currentPalette = palette;
                creditsFontSprite2->lastPalette = palette;
            }
            textX += creditsLetterWidths[sheetColumn + sheetRow * 8];
        }
        text++;
    }
}

/* WHAT IT DOES: Draws a line of the rolling names with half as large letters from the upper
 *      left quarter of the file with the small fonts.
 * HOW: Letters lie 8 to a row on the sheet and are 16 by 20 in size; each moves the place on by
 *      its width from the table. 127 ends the line, and the mark 48 goes on at the middle of
 *      the picture. The table of letter drawers calls it for font 3 in the large size and for
 *      font 0 in the small one.
 * Entry: the place from the left and from above, the line and the palette.
 * Exit: nothing. */
/* @implements 0x0079EB27 ff7 DrawCreditsMediumText1 */
void DrawCreditsMediumText1(int textX, int textY, s8 *text, int palette)
{
    ScreenVertex *lowerRightKept;
    ScreenVertex *theUpperRight;
    ScreenVertex *lowerLeft;
    ScreenVertex *theUpperLeft;
    int sheetRow;
    float oneLetterHeight;
    int sheetColumn;
    float widthU;
    int screenY;
    int depth;
    int theScreenX;
    float topV;
    float leftUCur;

    depth = 0x3dcccccd;
    widthU = 0.0625f;
    oneLetterHeight = 0.078125f;
    while (*text != 127) {
        if (*text > 47) {
            switch (*text) {
            case 48:
                textX = creditsWidth >> 1;
            }
        } else {
            sheetColumn = *text % 8;
            sheetRow = *text / 8;
            leftUCur = (float)sheetColumn * 0.0625f;
            topV = (float)sheetRow * 0.078125f;
            if (ReserveSpritePrimitives(1, creditsSmallFontSprite)) {
                theScreenX = textX + creditsLeft;
                screenY = textY + creditsTop;
                theUpperLeft = creditsSmallFontSprite->currentVertices;
                theUpperLeft->x = (float)theScreenX;
                theUpperLeft->y = (float)screenY;
                theUpperLeft->z = depth;
                theUpperLeft->rhw = 0x3f800000;
                theUpperLeft->colour = -0x7f000001;
                theUpperLeft->specular = -0x1000000;
                theUpperLeft->u = *(int *)&leftUCur;
                theUpperLeft->v = *(int *)&topV;
                lowerLeft = creditsSmallFontSprite->currentVertices + 1;
                lowerLeft->x = (float)theScreenX;
                lowerLeft->y = (float)screenY + 20.0f;
                lowerLeft->z = depth;
                lowerLeft->rhw = 0x3f800000;
                lowerLeft->colour = -0x7f000001;
                lowerLeft->specular = -0x1000000;
                lowerLeft->u = *(int *)&leftUCur;
                *(float *)&lowerLeft->v = topV + oneLetterHeight;
                theUpperRight = creditsSmallFontSprite->currentVertices + 2;
                theUpperRight->x = (float)theScreenX + 16.0f;
                theUpperRight->y = (float)screenY;
                theUpperRight->z = depth;
                theUpperRight->rhw = 0x3f800000;
                theUpperRight->colour = -0x7f000001;
                theUpperRight->specular = -0x1000000;
                *(float *)&theUpperRight->u = leftUCur + widthU;
                theUpperRight->v = *(int *)&topV;
                lowerRightKept = creditsSmallFontSprite->currentVertices + 3;
                lowerRightKept->x = (float)theScreenX + 16.0f;
                lowerRightKept->y = (float)screenY + 20.0f;
                lowerRightKept->z = depth;
                lowerRightKept->rhw = 0x3f800000;
                lowerRightKept->colour = -0x7f000001;
                lowerRightKept->specular = -0x1000000;
                *(float *)&lowerRightKept->u = leftUCur + widthU;
                *(float *)&lowerRightKept->v = topV + oneLetterHeight;
                *creditsSmallFontSprite->currentPalette = palette;
                creditsSmallFontSprite->lastPalette = palette;
            }
            textX += creditsLetterWidths[sheetColumn + sheetRow * 8] >> 1;
        }
        text++;
    }
}

/* WHAT IT DOES: Draws a line of the rolling names with half as large letters from the lower
 *      left quarter of the file with the small fonts.
 * HOW: Letters lie 8 to a row on the sheet and are 16 by 20 in size; each moves the place on by
 *      its width from the table. 127 ends the line, and the mark 48 goes on at the middle of
 *      the picture. The table of letter drawers calls it for font 4 in the large size and for
 *      font 1 in the small one.
 * Entry: the place from the left and from above, the line and the palette.
 * Exit: nothing. */
/* @implements 0x0079EDB2 ff7 DrawCreditsMediumText2 */
void DrawCreditsMediumText2(int textX, int textY, s8 *text, int palette)
{
    ScreenVertex *lowerRightKept;
    ScreenVertex *theUpperRight;
    ScreenVertex *lowerLeft;
    ScreenVertex *theUpperLeft;
    int sheetRow;
    float oneLetterHeight;
    int sheetColumn;
    float widthU;
    int screenY;
    int depth;
    int theScreenX;
    float topV;
    float leftUCur;

    depth = 0x3dcccccd;
    widthU = 0.0625f;
    oneLetterHeight = 0.078125f;
    while (*text != 127) {
        if (*text > 47) {
            switch (*text) {
            case 48:
                textX = creditsWidth >> 1;
            }
        } else {
            sheetColumn = *text % 8;
            sheetRow = *text / 8;
            leftUCur = (float)sheetColumn * 0.0625f;
            topV = (float)sheetRow * 0.078125f + 0.5f;
            if (ReserveSpritePrimitives(1, creditsSmallFontSprite)) {
                theScreenX = textX + creditsLeft;
                screenY = textY + creditsTop;
                theUpperLeft = creditsSmallFontSprite->currentVertices;
                theUpperLeft->x = (float)theScreenX;
                theUpperLeft->y = (float)screenY;
                theUpperLeft->z = depth;
                theUpperLeft->rhw = 0x3f800000;
                theUpperLeft->colour = -0x7f000001;
                theUpperLeft->specular = -0x1000000;
                theUpperLeft->u = *(int *)&leftUCur;
                theUpperLeft->v = *(int *)&topV;
                lowerLeft = creditsSmallFontSprite->currentVertices + 1;
                lowerLeft->x = (float)theScreenX;
                lowerLeft->y = (float)screenY + 20.0f;
                lowerLeft->z = depth;
                lowerLeft->rhw = 0x3f800000;
                lowerLeft->colour = -0x7f000001;
                lowerLeft->specular = -0x1000000;
                lowerLeft->u = *(int *)&leftUCur;
                *(float *)&lowerLeft->v = topV + oneLetterHeight;
                theUpperRight = creditsSmallFontSprite->currentVertices + 2;
                theUpperRight->x = (float)theScreenX + 16.0f;
                theUpperRight->y = (float)screenY;
                theUpperRight->z = depth;
                theUpperRight->rhw = 0x3f800000;
                theUpperRight->colour = -0x7f000001;
                theUpperRight->specular = -0x1000000;
                *(float *)&theUpperRight->u = leftUCur + widthU;
                theUpperRight->v = *(int *)&topV;
                lowerRightKept = creditsSmallFontSprite->currentVertices + 3;
                lowerRightKept->x = (float)theScreenX + 16.0f;
                lowerRightKept->y = (float)screenY + 20.0f;
                lowerRightKept->z = depth;
                lowerRightKept->rhw = 0x3f800000;
                lowerRightKept->colour = -0x7f000001;
                lowerRightKept->specular = -0x1000000;
                *(float *)&lowerRightKept->u = leftUCur + widthU;
                *(float *)&lowerRightKept->v = topV + oneLetterHeight;
                *creditsSmallFontSprite->currentPalette = palette;
                creditsSmallFontSprite->lastPalette = palette;
            }
            textX += creditsLetterWidths[sheetColumn + sheetRow * 8] >> 1;
        }
        text++;
    }
}

/* WHAT IT DOES: Draws a line of the rolling names with half as large letters from the upper
 *      right quarter of the file with the small fonts.
 * HOW: Letters lie 8 to a row on the sheet and are 16 by 20 in size; each moves the place on by
 *      its width from the table. 127 ends the line, and the mark 48 goes on at the middle of
 *      the picture. The table of letter drawers calls it for font 5 in the large size and for
 *      font 2 in the small one.
 * Entry: the place from the left and from above, the line and the palette.
 * Exit: nothing. */
/* @implements 0x0079F043 ff7 DrawCreditsMediumText3 */
void DrawCreditsMediumText3(int textX, int textY, s8 *text, int palette)
{
    ScreenVertex *lowerRightKept;
    ScreenVertex *theUpperRight;
    ScreenVertex *lowerLeft;
    ScreenVertex *theUpperLeft;
    int sheetRow;
    float oneLetterHeight;
    int sheetColumn;
    float widthU;
    int screenY;
    int depth;
    int theScreenX;
    float topV;
    float leftUCur;

    depth = 0x3dcccccd;
    widthU = 0.0625f;
    oneLetterHeight = 0.078125f;
    while (*text != 127) {
        if (*text > 47) {
            switch (*text) {
            case 48:
                textX = creditsWidth >> 1;
            }
        } else {
            sheetColumn = *text % 8;
            sheetRow = *text / 8;
            leftUCur = (float)sheetColumn * 0.0625f + 0.5f;
            topV = (float)sheetRow * 0.078125f;
            if (ReserveSpritePrimitives(1, creditsSmallFontSprite)) {
                theScreenX = textX + creditsLeft;
                screenY = textY + creditsTop;
                theUpperLeft = creditsSmallFontSprite->currentVertices;
                theUpperLeft->x = (float)theScreenX;
                theUpperLeft->y = (float)screenY;
                theUpperLeft->z = depth;
                theUpperLeft->rhw = 0x3f800000;
                theUpperLeft->colour = -0x7f000001;
                theUpperLeft->specular = -0x1000000;
                theUpperLeft->u = *(int *)&leftUCur;
                theUpperLeft->v = *(int *)&topV;
                lowerLeft = creditsSmallFontSprite->currentVertices + 1;
                lowerLeft->x = (float)theScreenX;
                lowerLeft->y = (float)screenY + 20.0f;
                lowerLeft->z = depth;
                lowerLeft->rhw = 0x3f800000;
                lowerLeft->colour = -0x7f000001;
                lowerLeft->specular = -0x1000000;
                lowerLeft->u = *(int *)&leftUCur;
                *(float *)&lowerLeft->v = topV + oneLetterHeight;
                theUpperRight = creditsSmallFontSprite->currentVertices + 2;
                theUpperRight->x = (float)theScreenX + 16.0f;
                theUpperRight->y = (float)screenY;
                theUpperRight->z = depth;
                theUpperRight->rhw = 0x3f800000;
                theUpperRight->colour = -0x7f000001;
                theUpperRight->specular = -0x1000000;
                *(float *)&theUpperRight->u = leftUCur + widthU;
                theUpperRight->v = *(int *)&topV;
                lowerRightKept = creditsSmallFontSprite->currentVertices + 3;
                lowerRightKept->x = (float)theScreenX + 16.0f;
                lowerRightKept->y = (float)screenY + 20.0f;
                lowerRightKept->z = depth;
                lowerRightKept->rhw = 0x3f800000;
                lowerRightKept->colour = -0x7f000001;
                lowerRightKept->specular = -0x1000000;
                *(float *)&lowerRightKept->u = leftUCur + widthU;
                *(float *)&lowerRightKept->v = topV + oneLetterHeight;
                *creditsSmallFontSprite->currentPalette = palette;
                creditsSmallFontSprite->lastPalette = palette;
            }
            textX += creditsLetterWidths[sheetColumn + sheetRow * 8] >> 1;
        }
        text++;
    }
}

/* WHAT IT DOES: Draws a line of the rolling names with small letters from the lower right
 *      quarter of the file with the small fonts.
 * HOW: Letters lie 8 to a row on the sheet and are 8 by 10 in size; each moves the place on by
 *      its width from the table. 127 ends the line, and the mark 48 goes on at the middle of
 *      the picture. The table of letter drawers calls it for font 3 in the small size.
 * Entry: the place from the left and from above, the line and the palette.
 * Exit: nothing. */
/* @implements 0x0079F2D4 ff7 DrawCreditsSmallText1 */
void DrawCreditsSmallText1(int textX, int textY, s8 *text, int palette)
{
    ScreenVertex *lowerRightKept;
    ScreenVertex *theUpperRight;
    ScreenVertex *lowerLeft;
    ScreenVertex *theUpperLeft;
    int sheetRow;
    float oneLetterHeight;
    int sheetColumn;
    float widthU;
    int screenY;
    int depth;
    int theScreenX;
    float topV;
    float leftUCur;

    depth = 0x3dcccccd;
    widthU = 0.03125f;
    oneLetterHeight = 0.0390625f;
    while (*text != 127) {
        if (*text > 47) {
            switch (*text) {
            case 48:
                textX = creditsWidth >> 1;
            }
        } else {
            sheetColumn = *text % 8;
            sheetRow = *text / 8;
            leftUCur = (float)sheetColumn * 0.03125f + 0.5f;
            topV = (float)sheetRow * 0.0390625f + 0.5f;
            if (ReserveSpritePrimitives(1, creditsSmallFontSprite)) {
                theScreenX = textX + creditsLeft;
                screenY = textY + creditsTop;
                theUpperLeft = creditsSmallFontSprite->currentVertices;
                theUpperLeft->x = (float)theScreenX;
                theUpperLeft->y = (float)screenY;
                theUpperLeft->z = depth;
                theUpperLeft->rhw = 0x3f800000;
                theUpperLeft->colour = -0x7f000001;
                theUpperLeft->specular = -0x1000000;
                theUpperLeft->u = *(int *)&leftUCur;
                theUpperLeft->v = *(int *)&topV;
                lowerLeft = creditsSmallFontSprite->currentVertices + 1;
                lowerLeft->x = (float)theScreenX;
                lowerLeft->y = (float)screenY + 10.0f;
                lowerLeft->z = depth;
                lowerLeft->rhw = 0x3f800000;
                lowerLeft->colour = -0x7f000001;
                lowerLeft->specular = -0x1000000;
                lowerLeft->u = *(int *)&leftUCur;
                *(float *)&lowerLeft->v = topV + oneLetterHeight;
                theUpperRight = creditsSmallFontSprite->currentVertices + 2;
                theUpperRight->x = (float)theScreenX + 8.0f;
                theUpperRight->y = (float)screenY;
                theUpperRight->z = depth;
                theUpperRight->rhw = 0x3f800000;
                theUpperRight->colour = -0x7f000001;
                theUpperRight->specular = -0x1000000;
                *(float *)&theUpperRight->u = leftUCur + widthU;
                theUpperRight->v = *(int *)&topV;
                lowerRightKept = creditsSmallFontSprite->currentVertices + 3;
                lowerRightKept->x = (float)theScreenX + 8.0f;
                lowerRightKept->y = (float)screenY + 10.0f;
                lowerRightKept->z = depth;
                lowerRightKept->rhw = 0x3f800000;
                lowerRightKept->colour = -0x7f000001;
                lowerRightKept->specular = -0x1000000;
                *(float *)&lowerRightKept->u = leftUCur + widthU;
                *(float *)&lowerRightKept->v = topV + oneLetterHeight;
                *creditsSmallFontSprite->currentPalette = palette;
                creditsSmallFontSprite->lastPalette = palette;
            }
            textX += creditsLetterWidths[sheetColumn + sheetRow * 8] >> 2;
        }
        text++;
    }
}

/* WHAT IT DOES: Draws a line of the rolling names with small letters from the lower edge of the
 *      last quarter of the file with the small fonts.
 * HOW: Letters lie 8 to a row on the sheet and are 8 by 10 in size; each moves the place on by
 *      its width from the table. 127 ends the line, and the mark 48 goes on at the middle of
 *      the picture. The table of letter drawers calls it for font 4 in the small size.
 * Entry: the place from the left and from above, the line and the palette.
 * Exit: nothing. */
/* @implements 0x0079F56C ff7 DrawCreditsSmallText2 */
void DrawCreditsSmallText2(int textX, int textY, s8 *text, int palette)
{
    ScreenVertex *lowerRightKept;
    ScreenVertex *theUpperRight;
    ScreenVertex *lowerLeft;
    ScreenVertex *theUpperLeft;
    int sheetRow;
    float oneLetterHeight;
    int sheetColumn;
    float widthU;
    int screenY;
    int depth;
    int theScreenX;
    float topV;
    float leftUCur;

    depth = 0x3dcccccd;
    widthU = 0.03125f;
    oneLetterHeight = 0.0390625f;
    while (*text != 127) {
        if (*text > 47) {
            switch (*text) {
            case 48:
                textX = creditsWidth >> 1;
            }
        } else {
            sheetColumn = *text % 8;
            sheetRow = *text / 8;
            leftUCur = (float)sheetColumn * 0.03125f + 0.5f;
            topV = (float)sheetRow * 0.0390625f + 0.75f;
            if (ReserveSpritePrimitives(1, creditsSmallFontSprite)) {
                theScreenX = textX + creditsLeft;
                screenY = textY + creditsTop;
                theUpperLeft = creditsSmallFontSprite->currentVertices;
                theUpperLeft->x = (float)theScreenX;
                theUpperLeft->y = (float)screenY;
                theUpperLeft->z = depth;
                theUpperLeft->rhw = 0x3f800000;
                theUpperLeft->colour = -0x7f000001;
                theUpperLeft->specular = -0x1000000;
                theUpperLeft->u = *(int *)&leftUCur;
                theUpperLeft->v = *(int *)&topV;
                lowerLeft = creditsSmallFontSprite->currentVertices + 1;
                lowerLeft->x = (float)theScreenX;
                lowerLeft->y = (float)screenY + 10.0f;
                lowerLeft->z = depth;
                lowerLeft->rhw = 0x3f800000;
                lowerLeft->colour = -0x7f000001;
                lowerLeft->specular = -0x1000000;
                lowerLeft->u = *(int *)&leftUCur;
                *(float *)&lowerLeft->v = topV + oneLetterHeight;
                theUpperRight = creditsSmallFontSprite->currentVertices + 2;
                theUpperRight->x = (float)theScreenX + 8.0f;
                theUpperRight->y = (float)screenY;
                theUpperRight->z = depth;
                theUpperRight->rhw = 0x3f800000;
                theUpperRight->colour = -0x7f000001;
                theUpperRight->specular = -0x1000000;
                *(float *)&theUpperRight->u = leftUCur + widthU;
                theUpperRight->v = *(int *)&topV;
                lowerRightKept = creditsSmallFontSprite->currentVertices + 3;
                lowerRightKept->x = (float)theScreenX + 8.0f;
                lowerRightKept->y = (float)screenY + 10.0f;
                lowerRightKept->z = depth;
                lowerRightKept->rhw = 0x3f800000;
                lowerRightKept->colour = -0x7f000001;
                lowerRightKept->specular = -0x1000000;
                *(float *)&lowerRightKept->u = leftUCur + widthU;
                *(float *)&lowerRightKept->v = topV + oneLetterHeight;
                *creditsSmallFontSprite->currentPalette = palette;
                creditsSmallFontSprite->lastPalette = palette;
            }
            textX += creditsLetterWidths[sheetColumn + sheetRow * 8] >> 2;
        }
        text++;
    }
}

/* WHAT IT DOES: Draws a line of the rolling names with small letters from the right edge of the
 *      last quarter of the file with the small fonts.
 * HOW: Letters lie 8 to a row on the sheet and are 8 by 10 in size; each moves the place on by
 *      its width from the table. 127 ends the line, and the mark 48 goes on at the middle of
 *      the picture. The table of letter drawers calls it for font 5 in the small size.
 * Entry: the place from the left and from above, the line and the palette.
 * Exit: nothing. */
/* @implements 0x0079F804 ff7 DrawCreditsSmallText3 */
void DrawCreditsSmallText3(int textX, int textY, s8 *text, int palette)
{
    ScreenVertex *lowerRightKept;
    ScreenVertex *theUpperRight;
    ScreenVertex *lowerLeft;
    ScreenVertex *theUpperLeft;
    int sheetRow;
    float oneLetterHeight;
    int sheetColumn;
    float widthU;
    int screenY;
    int depth;
    int theScreenX;
    float topV;
    float leftUCur;

    depth = 0x3dcccccd;
    widthU = 0.03125f;
    oneLetterHeight = 0.0390625f;
    while (*text != 127) {
        if (*text > 47) {
            switch (*text) {
            case 48:
                textX = creditsWidth >> 1;
            }
        } else {
            sheetColumn = *text % 8;
            sheetRow = *text / 8;
            leftUCur = (float)sheetColumn * 0.03125f + 0.75f;
            topV = (float)sheetRow * 0.0390625f + 0.5f;
            if (ReserveSpritePrimitives(1, creditsSmallFontSprite)) {
                theScreenX = textX + creditsLeft;
                screenY = textY + creditsTop;
                theUpperLeft = creditsSmallFontSprite->currentVertices;
                theUpperLeft->x = (float)theScreenX;
                theUpperLeft->y = (float)screenY;
                theUpperLeft->z = depth;
                theUpperLeft->rhw = 0x3f800000;
                theUpperLeft->colour = -0x7f000001;
                theUpperLeft->specular = -0x1000000;
                theUpperLeft->u = *(int *)&leftUCur;
                theUpperLeft->v = *(int *)&topV;
                lowerLeft = creditsSmallFontSprite->currentVertices + 1;
                lowerLeft->x = (float)theScreenX;
                lowerLeft->y = (float)screenY + 10.0f;
                lowerLeft->z = depth;
                lowerLeft->rhw = 0x3f800000;
                lowerLeft->colour = -0x7f000001;
                lowerLeft->specular = -0x1000000;
                lowerLeft->u = *(int *)&leftUCur;
                *(float *)&lowerLeft->v = topV + oneLetterHeight;
                theUpperRight = creditsSmallFontSprite->currentVertices + 2;
                theUpperRight->x = (float)theScreenX + 8.0f;
                theUpperRight->y = (float)screenY;
                theUpperRight->z = depth;
                theUpperRight->rhw = 0x3f800000;
                theUpperRight->colour = -0x7f000001;
                theUpperRight->specular = -0x1000000;
                *(float *)&theUpperRight->u = leftUCur + widthU;
                theUpperRight->v = *(int *)&topV;
                lowerRightKept = creditsSmallFontSprite->currentVertices + 3;
                lowerRightKept->x = (float)theScreenX + 8.0f;
                lowerRightKept->y = (float)screenY + 10.0f;
                lowerRightKept->z = depth;
                lowerRightKept->rhw = 0x3f800000;
                lowerRightKept->colour = -0x7f000001;
                lowerRightKept->specular = -0x1000000;
                *(float *)&lowerRightKept->u = leftUCur + widthU;
                *(float *)&lowerRightKept->v = topV + oneLetterHeight;
                *creditsSmallFontSprite->currentPalette = palette;
                creditsSmallFontSprite->lastPalette = palette;
            }
            textX += creditsLetterWidths[sheetColumn + sheetRow * 8] >> 2;
        }
        text++;
    }
}
