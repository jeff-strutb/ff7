#include "game.h"

/* WHAT IT DOES: Chooses how the rectangle of the field's fade is mixed with the picture.
 * HOW: 1 adds the colour to the picture; every other value, 2 included, becomes 0, which covers
 *      the picture by its opacity.
 * Entry: the wanted way.
 * Exit: nothing; fadeBlendMode is set. */
/* @implements 0x0063AA10 ff7 SetFadeBlendMode */
void SetFadeBlendMode(int wantedMode)
{
    if (wantedMode == 1) {
        fadeBlendMode = wantedMode;
    } else {
        fadeBlendMode = 0;
    }
}

/* WHAT IT DOES: Sets the part of the screen that the field's fade covers.
 * HOW: Stores the four numbers as they are.
 * Entry: left edge, upper edge, width, height.
 * Exit: nothing. */
/* @implements 0x0063AA2F ff7 SetFadeRectangle */
void SetFadeRectangle(int left, int top, int width, int height)
{
    fadeRectLeft = left;
    fadeRectTop = top;
    fadeRectWidth = width;
    fadeRectHeight = height;
}

/* WHAT IT DOES: Makes the sprites that draw the fade of the field, one for each of three blend
 *      modes.
 * HOW: Each sprite takes one rectangle and is made with blend mode 0, 1 or 2; mode 0 gets one
 *      more flag in its options. The rectangle is set to the picture of the field.
 * Entry: the graphics record.
 * Exit: nothing; the three sprites are made and marked as empty. */
/* @implements 0x0063AA56 ff7 CreateFieldFadeQuads */
void CreateFieldFadeQuads(GraphicsState *graphics)
{
    int loadOptions[28];
    int loadFlags;

    InitBlendLoadOptions(0, (GraphicsLoadOptions *)loadOptions);
    loadFlags |= 0x4000;
    fadeSprites[0] = (int)CreateSprite(1, 8, (GraphicsLoadOptions *)loadOptions, 0, (SoftwareRenderer *)graphics->spriteKit);
    fadeSpritesUsed[0] = 0;
    InitBlendLoadOptions(1, (GraphicsLoadOptions *)loadOptions);
    fadeSpriteAdding = (int)CreateSprite(1, 8, (GraphicsLoadOptions *)loadOptions, 0, (SoftwareRenderer *)graphics->spriteKit);
    fadeSpriteAddingUsed = 0;
    InitBlendLoadOptions(2, (GraphicsLoadOptions *)loadOptions);
    fadeSpriteThird = (int)CreateSprite(1, 8, (GraphicsLoadOptions *)loadOptions, 0, (SoftwareRenderer *)graphics->spriteKit);
    fadeSpriteThirdUsed = 0;
    SetFadeRectangle(fieldViewX, fieldViewY, fieldViewWidth, fieldViewHeight);
}

/* WHAT IT DOES: Gives back the sprites of the field's fade.
 * HOW: Frees each of the three that was made and forgets it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0063AB37 ff7 FreeFieldFadeQuads */
void FreeFieldFadeQuads(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (fadeSprites[i]) {
            FreeSprite((DrawingList *)fadeSprites[i]);
            fadeSprites[i] = 0;
        }
    }
}

/* WHAT IT DOES: Draws the fade over the field when there is one in this frame.
 * HOW: Only the sprite of the present blend mode is looked at. Its mark is taken away before it
 *      is drawn.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x0063AB87 ff7 DrawFieldFade */
void DrawFieldFade(GraphicsState *graphics)
{
    if (fadeSpritesUsed[fadeBlendMode]) {
        fadeSpritesUsed[fadeBlendMode] = 0;
        DrawSprite(fadeSprites[fadeBlendMode], graphics);
    }
}

/* WHAT IT DOES: Lays black of a given strength over the field and darkens the message windows
 *      as much.
 * HOW: The rectangle gets the opacity it is told; the colour of the fade is set to black.
 * Entry: opacity, 0 to 255.
 * Exit: nothing; the rectangle waits to be drawn. */
/* @implements 0x0063ABC5 ff7 CoverFieldWithBlack */
void CoverFieldWithBlack(u8 opacity)
{
    int colour[1];

    fadeColourRed = 0;
    fadeColourGreen = 0;
    fadeColourBlue = 0;
    *(u8 *)colour = 0;
    *(u8 *)((char *)colour + 1) = 0;
    *(u8 *)((char *)colour + 2) = 0;
    *(u8 *)((char *)colour + 3) = opacity;
    lastFadeColour = colour[0];
    SetFieldWindowFade(1, opacity);
    AddPlainRect(fadeRectLeft, fadeRectTop, fadeRectWidth, fadeRectHeight, colour[0], 0, 0x358637bd, (DrawingList *)fadeSprites[fadeBlendMode]);
    fadeSpritesUsed[fadeBlendMode] = 1;
}

/* WHAT IT DOES: Makes this frame's fade out of a colour and the strength the fade has reached.
 * HOW: A colour of 256 in all three parts covers the field and does not tint it. When the field
 *      was just entered black is laid over it with an opacity from a table. Without a tint the
 *      rectangle gets the colour, either with the strength as its opacity or, when colours are
 *      added, with each part multiplied by the strength. With a tint fieldTintColour gets the
 *      colour the other way round, where red is counted with half the strength and the other
 *      two with 16 more; the one driver that knows no tint gets nothing.
 * Entry: red, green and blue, 0 to 256.
 * Exit: nothing; a rectangle waits to be drawn or the tint of the field is set. */
/* @implements 0x0063AC56 ff7 AddScaledFieldFade */
void AddScaledFieldFade(s16 red, s16 green, s16 blue)
{
    u8 colour[8];

    if (red == 256 && (green == 256 && blue == 256)) {
        fadeTintsField = 0;
    }
    if (fadeFromBlackOnEntry) {
        colour[0] = 0;
        colour[1] = 0;
        colour[2] = 0;
        colour[3] = fadeOpacityTable[fadeAmount];
        lastFadeColour = *(int *)colour;
        AddPlainRect(fadeRectLeft, fadeRectTop, fadeRectWidth, fadeRectHeight, *(int *)colour, 0, 0x358637bd, (DrawingList *)fadeSprites[fadeBlendMode]);
        fadeSpritesUsed[0] = 1;
    } else if (!fadeTintsField) {
        fadeColourRed = red;
        fadeColourGreen = green;
        fadeColourBlue = blue;
        if (!fadeBlendMode) {
            colour[0] = blue;
            colour[1] = green;
            colour[2] = red;
            colour[3] = fadeAmount > 255 ? 255 : fadeAmount;
            SetFieldWindowFade(1, fadeAmount);
            lastFadeColour = *(int *)colour;
            AddPlainRect(fadeRectLeft, fadeRectTop, fadeRectWidth, fadeRectHeight, *(int *)colour, 0, 0x358637bd, (DrawingList *)fadeSprites[fadeBlendMode]);
            fadeSpritesUsed[fadeBlendMode] = 1;
        } else {
            colour[0] = fadeAmount * blue / 256;
            colour[1] = fadeAmount * green / 256;
            colour[2] = fadeAmount * red / 256;
            colour[3] = 128;
            lastFadeColour = *(int *)colour;
            AddPlainRect(fadeRectLeft, fadeRectTop, fadeRectWidth, fadeRectHeight, *(int *)colour, 0, 0x358637bd, (DrawingList *)fadeSprites[fadeBlendMode]);
            fadeSpritesUsed[fadeBlendMode] = 1;
        }
    } else {
        if (fadeBlendMode != 1) {
            blue = 256 - blue;
            green = 256 - green;
            red = 256 - red;
            colour[0] = (256 - fadeAmount + 16) * blue / 256;
            colour[1] = (256 - fadeAmount + 16) * green / 256;
            colour[2] = (256 - fadeAmount / 2) * red / 256;
            if (fieldDriverKind) {
                return;
            }
            fieldTintColour = colour[2] << 16 | ~0x7fffffff | colour[1] * 256 | colour[0];
        } else {
            fadeColourRed = red;
            fadeColourGreen = green;
            fadeColourBlue = blue;
            colour[0] = fadeAmount * blue / 256;
            colour[1] = fadeAmount * green / 256;
            colour[2] = fadeAmount * red / 256;
            AddPlainRect(fadeRectLeft, fadeRectTop, fadeRectWidth, fadeRectHeight, *(int *)colour, 0, 0x358637bd, (DrawingList *)fadeSprites[fadeBlendMode]);
            fadeSpritesUsed[fadeBlendMode] = 1;
        }
        lastFadeColour = *(int *)colour;
    }
}

/* WHAT IT DOES: Makes this frame's fade out of a colour that is used at its full strength.
 * HOW: Works like AddScaledFieldFade but does not multiply the colour by the strength; the
 *      strength is only the opacity of the covering rectangle. When the tint is to stay,
 *      fieldTintColour gets the colour the other way round, or the colour is added to the
 *      picture.
 * Entry: red, green and blue as bytes.
 * Exit: nothing; a rectangle waits to be drawn or the tint of the field is set. */
/* @implements 0x0063B04F ff7 AddPlainFieldFade */
void AddPlainFieldFade(u8 red, u8 green, u8 blue)
{
    u8 colour[8];

    if (!fadeTintsFieldKeep) {
        fadeColourRed = red;
        fadeColourGreen = green;
        fadeColourBlue = blue;
        if (!fadeBlendMode) {
            SetFieldWindowFade(1, fadeAmount);
            colour[0] = blue;
            colour[1] = green;
            colour[2] = red;
            colour[3] = fadeAmount;
            AddPlainRect(fadeRectLeft, fadeRectTop, fadeRectWidth, fadeRectHeight, *(int *)colour, 0, 0x358637bd, (DrawingList *)fadeSprites[fadeBlendMode]);
            fadeSpritesUsed[fadeBlendMode] = 1;
        } else {
            colour[0] = blue;
            colour[1] = green;
            colour[2] = red;
            colour[3] = 128;
            AddPlainRect(fadeRectLeft, fadeRectTop, fadeRectWidth, fadeRectHeight, *(int *)colour, 0, 0x358637bd, (DrawingList *)fadeSprites[fadeBlendMode]);
            fadeSpritesUsed[fadeBlendMode] = 1;
        }
        lastFadeColour = *(int *)colour;
    } else {
        colour[0] = blue;
        colour[1] = green;
        colour[2] = red;
        colour[3] = 128;
        if (fadeBlendMode != 1) {
            if (fieldDriverKind) {
                return;
            }
            fieldTintColour = 256 - colour[2] << 16 | ~0x7fffffff | (256 - colour[1]) * 256 | 256 - colour[0];
        } else {
            fadeColourRed = red;
            fadeColourGreen = green;
            fadeColourBlue = blue;
            AddPlainRect(fadeRectLeft, fadeRectTop, fadeRectWidth, fadeRectHeight, *(int *)colour, 0, 0x358637bd, (DrawingList *)fadeSprites[fadeBlendMode]);
            fadeSpritesUsed[fadeBlendMode] = 1;
        }
        lastFadeColour = *(int *)colour;
    }
}

/* WHAT IT DOES: Moves a fade that clears the picture on by one frame.
 * HOW: Takes the speed off the strength. At 0, or as soon as a movie plays, the fade is over.
 *      The field is shown again.
 * Entry: nothing.
 * Exit: nothing; fadeAmount and fadeMode are changed. */
/* @implements 0x0063B254 ff7 LowerFadeAmount */
void LowerFadeAmount(void)
{
    fieldPictureHidden = 0;
    fadeAmount -= fadeSpeed;
    if (fadeAmount <= 0 || moviePlaying == 1) {
        fadeMode = 0;
        fadeAmount = 0;
    }
}

/* WHAT IT DOES: Moves a fade that covers the picture on by one frame.
 * HOW: Adds the speed to the strength and holds it at 255. The fade does not end by itself. The
 *      field is shown again.
 * Entry: nothing.
 * Exit: nothing; fadeAmount is changed. */
/* @implements 0x0063B29C ff7 RaiseFadeAmount */
void RaiseFadeAmount(void)
{
    fieldPictureHidden = 0;
    fadeAmount += fadeSpeed;
    if (fadeAmount >= 256) {
        fadeAmount = 255;
    }
}

/* WHAT IT DOES: Gives one part of a colour on its way from a start to a goal.
 * HOW: Start plus the difference times the step, divided by the number of steps.
 * Entry: start, goal, step, number of steps.
 * Exit: the value at that step. */
/* @implements 0x0063B2D3 ff7 GetFadeStepValue */
s16 GetFadeStepValue(s16 start, s16 goal, s16 step, s16 steps)
{
    s16 difference;

    difference = goal - start;
    start += difference * step / steps;
    return start;
}

/* WHAT IT DOES: Moves the light that is laid over the field from one colour to another by one
 *      frame.
 * HOW: fadeAmount counts frames here and fadeSpeed is the number of them. At the last frame the
 *      goal becomes the new start and the count stays. The colour goes to the rectangle with
 *      full opacity.
 * Entry: nothing.
 * Exit: nothing; the rectangle waits to be drawn. */
/* @implements 0x0063B30A ff7 RunFadeBetweenColours */
void RunFadeBetweenColours(void)
{
    u8 colour[4];

    fieldPictureHidden = 0;
    fadeAmount++;
    if (fadeAmount >= fadeSpeed) {
        fadeStartRed = fadeGoalRed;
        fadeStartGreen = fadeGoalGreen;
        fadeStartBlue = fadeGoalBlue;
        fadeAmount = fadeSpeed;
    }
    fadeRed = GetFadeStepValue(fadeStartRed, fadeGoalRed, fadeAmount, fadeSpeed);
    fadeGreen = GetFadeStepValue(fadeStartGreen, fadeGoalGreen, fadeAmount, fadeSpeed);
    fadeBlue = GetFadeStepValue(fadeStartBlue, fadeGoalBlue, fadeAmount, fadeSpeed);
    colour[0] = fadeBlue;
    colour[1] = fadeGreen;
    colour[2] = fadeRed;
    colour[3] = 255;
    fadeColourRed = fadeRed;
    fadeColourGreen = fadeGreen;
    fadeColourBlue = fadeBlue;
    AddPlainRect(fadeRectLeft, fadeRectTop, fadeRectWidth, fadeRectHeight, *(int *)colour, 0, 0x358637bd, (DrawingList *)fadeSprites[fadeBlendMode]);
    fadeSpritesUsed[fadeBlendMode] = 1;
}

/* WHAT IT DOES: Moves the tint of the field from one colour to another by one frame.
 * HOW: Each of the three colours goes from its start to its goal by the step count. For the one
 *      driver that knows no tint a black rectangle over the screen gets red as its opacity; for
 *      the others fieldTintColour gets the inverse colour.
 * Entry: nothing.
 * Exit: nothing; fadeAmount, the three colours and their starts hold the state of the fade. */
/* @implements 0x0063B482 ff7 RunTintBetweenColours */
void RunTintBetweenColours(void)
{
    u8 colour[4];

    fieldPictureHidden = 0;
    fadeAmount++;
    if (fadeAmount >= fadeSpeed) {
        fadeStartRed = fadeGoalRed;
        fadeStartGreen = fadeGoalGreen;
        fadeStartBlue = fadeGoalBlue;
        fadeAmount = fadeSpeed;
    }
    fadeRed = GetFadeStepValue(fadeStartRed, fadeGoalRed, fadeAmount, fadeSpeed);
    fadeGreen = GetFadeStepValue(fadeStartGreen, fadeGoalGreen, fadeAmount, fadeSpeed);
    fadeBlue = GetFadeStepValue(fadeStartBlue, fadeGoalBlue, fadeAmount, fadeSpeed);
    colour[0] = fadeBlue;
    colour[1] = fadeGreen;
    colour[2] = fadeRed;
    colour[3] = 255;
    if (fieldDriverKind) {
        colour[0] = 0;
        colour[1] = 0;
        colour[2] = 0;
        colour[3] = fadeRed;
        AddPlainRect(fadeRectLeft, fadeRectTop, fadeRectWidth, fadeRectHeight, *(int *)colour, 0, 0x358637bd, (DrawingList *)fadeSprites[fadeBlendMode]);
        fadeSpritesUsed[fadeBlendMode] = 1;
    } else {
        fieldTintColour = 255 - colour[2] << 16 | ~0xffffff | (255 - colour[1]) * 256 | 255 - colour[0];
    }
}

/* WHAT IT DOES: Runs the fade of the field for one frame, whatever kind of fade it is.
 * HOW: Kind 0 is no fade: the tint is taken away, unless the field is being left and already
 *      black, which only tells that it is dark. 1 and 5 clear the picture, 2 and 6 cover it, 7
 *      to 10 do the same with a colour that is not scaled. 1, 2, 7, 8 and 12 take the colour
 *      the other way round, as they darken; 5, 6, 9, 10 and 11 add light. 3 goes to black in 34
 *      frames and 13 in 18, both before a change of screen. 4 does not draw the field at all.
 *      11 and 12 go from one colour to another.
 * Entry: nothing.
 * Exit: nothing; the state of the fade is changed. */
/* @implements 0x0063B63B ff7 UpdateFieldFade */
void UpdateFieldFade(void)
{
    switch (fadeMode) {
    case 0:
        fadeFromBlackOnEntry = 0;
        if (fieldRequest == 1 && fieldTintColour == -0x1000000) {
            fieldLeaveState = 3;
            break;
        }
        fadeTintsField = 0;
        fadeTintsFieldKeep = 0;
        fieldTintColour = -0x7f000001;
        lastFadeRed = 255;
        fieldPictureHidden = 0;
        fadeStartRed = 0;
        fadeStartGreen = 0;
        fadeStartBlue = 0;
        SetFieldWindowFade(0, 0);
        break;
    case 1:
        SetFadeBlendMode(2);
        LowerFadeAmount();
        AddScaledFieldFade(256 - fadeRed, 256 - fadeGreen, 256 - fadeBlue);
        break;
    case 2:
        fadeFromBlackOnEntry = 0;
        SetFadeBlendMode(2);
        RaiseFadeAmount();
        AddScaledFieldFade(256 - fadeRed, 256 - fadeGreen, 256 - fadeBlue);
        break;
    case 7:
        fadeFromBlackOnEntry = 0;
        SetFadeBlendMode(2);
        LowerFadeAmount();
        AddPlainFieldFade(256 - fadeRed, 256 - fadeGreen, 256 - fadeBlue);
        break;
    case 8:
        fadeFromBlackOnEntry = 0;
        SetFadeBlendMode(2);
        RaiseFadeAmount();
        AddPlainFieldFade(256 - fadeRed, 256 - fadeGreen, 256 - fadeBlue);
        break;
    case 3:
        fadeFromBlackOnEntry = 0;
        fadeAmount++;
        if (fadeAmount == 34) {
            fadeMode = 0;
            screenChangeStep = 0;
        } else {
            SetFadeBlendMode(2);
            CoverFieldWithBlack(fadeAmount * 255 / 34);
        }
        break;
    case 13:
        fadeFromBlackOnEntry = 0;
        fadeAmount++;
        if (fadeAmount == 18) {
            fadeMode = 0;
            screenChangeStep = 0;
        } else {
            SetFadeBlendMode(2);
            CoverFieldWithBlack(fadeAmount * 255 / 18);
        }
        break;
    case 4:
        fadeFromBlackOnEntry = 0;
        fieldPictureHidden = 1;
        break;
    case 5:
        fadeFromBlackOnEntry = 0;
        SetFadeBlendMode(1);
        LowerFadeAmount();
        AddScaledFieldFade(fadeRed, fadeGreen, fadeBlue);
        break;
    case 6:
        fadeFromBlackOnEntry = 0;
        fieldPictureHidden = 0;
        SetFadeBlendMode(1);
        RaiseFadeAmount();
        AddScaledFieldFade(fadeRed, fadeGreen, fadeBlue);
        break;
    case 9:
        fadeFromBlackOnEntry = 0;
        SetFadeBlendMode(1);
        LowerFadeAmount();
        ((int (*)(s16, s16, s16))AddPlainFieldFade)(fadeRed, fadeGreen, fadeBlue);
        break;
    case 10:
        fadeFromBlackOnEntry = 0;
        fieldPictureHidden = 0;
        SetFadeBlendMode(1);
        RaiseFadeAmount();
        ((int (*)(s16, s16, s16))AddPlainFieldFade)(fadeRed, fadeGreen, fadeBlue);
        break;
    case 11:
        fadeFromBlackOnEntry = 0;
        SetFadeBlendMode(1);
        RunFadeBetweenColours();
        break;
    case 12:
        fadeFromBlackOnEntry = 0;
        SetFadeBlendMode(2);
        RunTintBetweenColours();
    }
}
