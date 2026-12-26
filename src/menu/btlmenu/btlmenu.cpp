#include "game.h"

/* WHAT IT DOES: Does nothing. Nobody calls it.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C5780 ff7 BattleMenuNothing */
void BattleMenuNothing(void)
{
}

/* WHAT IT DOES: Draws the hand that points at the entry chosen in the open window of the battle
 *      menu, on the 640 by 480 screen.
 * HOW: First covers the lower part of the screen, from line 332 down, with black while the
 *      closing fade runs. Then works out the place of the hand from the window that has the
 *      input: each list has its own spacing and its own place in the cursors of the member. A
 *      window that is still opening or closing shows no hand, and neither does the arena window
 *      while its reels are up. The hand comes from the second quarter of the window pictures,
 *      its shadow from the half transparent first quarter. While button 128 is held the windows
 *      are hidden and so is the hand.
 * Entry: a draw place that is not used.
 * Exit: nothing; the place of the hand is kept. */
/* @implements 0x006C5785 ff7 DrawBattleMenuHand */
void DrawBattleMenuHand(int drawPlace)
{
    ScreenVertex *shadowLowerRight;
    ScreenVertex *topRightShadow;
    ScreenVertex *myShadowLowerLeft;
    ScreenVertex *upperLeftShadow;
    ScreenVertex *bottomRightHand;
    ScreenVertex *topRightHand;
    ScreenVertex *bottomLeftHand;
    ScreenVertex *hand_upper_left_now;
    float sizeV;
    float sizeU;
    float texV;
    float texU;
    ScreenVertex *bottomRightCover;
    ScreenVertex *coverUpperRight;
    ScreenVertex *coverLowerLeftAt;
    ScreenVertex *coverUpperLeft;
    int oneCoverColour[1];

    if (screenFlashOn && IsMenuDrawing()) {
        *(u8 *)oneCoverColour = 0;
        *(u8 *)((char *)oneCoverColour + 1) = oneCoverColour[0];
        *(u8 *)((char *)oneCoverColour + 2) = *(u8 *)((char *)oneCoverColour + 1);
        *(u8 *)((char *)oneCoverColour + 3) = screenFadeRed;
        if (ReserveSpritePrimitives(1, fadeBoxes)) {
            coverUpperLeft = fadeBoxes->currentVertices;
            coverUpperLeft->x = 0.0f;
            coverUpperLeft->y = 332.0f;
            coverUpperLeft->z = 0;
            coverUpperLeft->rhw = 0x3f800000;
            coverUpperLeft->colour = oneCoverColour[0];
            coverUpperLeft->specular = -0x1000000;
            coverLowerLeftAt = fadeBoxes->currentVertices + 1;
            *(int *)&coverLowerLeftAt->x = 0;
            *(int *)&coverLowerLeftAt->y = 0x43f00000;
            coverLowerLeftAt->z = 0;
            coverLowerLeftAt->rhw = 0x3f800000;
            coverLowerLeftAt->colour = oneCoverColour[0];
            coverLowerLeftAt->specular = -0x1000000;
            coverUpperRight = fadeBoxes->currentVertices + 2;
            *(int *)&coverUpperRight->x = 0x44200000;
            *(int *)&coverUpperRight->y = 0x43a60000;
            coverUpperRight->z = 0;
            coverUpperRight->rhw = 0x3f800000;
            coverUpperRight->colour = oneCoverColour[0];
            coverUpperRight->specular = -0x1000000;
            bottomRightCover = fadeBoxes->currentVertices + 3;
            *(int *)&bottomRightCover->x = 0x44200000;
            *(int *)&bottomRightCover->y = 0x43f00000;
            bottomRightCover->z = 0;
            bottomRightCover->rhw = 0x3f800000;
            bottomRightCover->colour = oneCoverColour[0];
            bottomRightCover->specular = -0x1000000;
        }
    }
    switch (battleInputWindow) {
    case 0:
        return;
    case 1:
        if (commandWindowState != 2) {
            return;
        }
        menuHandX = battleWindows->commandX + battleMenuCursors[commandMember].column * 88 + (battleMenuCursors[commandMember].column ? 16 : 0) + (-36);
        menuHandY = battleWindows->commandY + battleMenuCursors[commandMember].row * 24 + 14;
        break;
    case 24:
        if (limitWindowState != 2 || limitHandHidden) {
            return;
        }
        menuHandX = battleWindows->limitX - 36;
        menuHandY = battleWindows->limitY + battleMenuCursors[battleLimitMember].limitRow * 30 + 22;
        break;
    case 2:
    case 3:
        menuHandX = *(s16 *)((char *)battleWindows + battleInputWindow * 152) - 36;
        menuHandY = *(s16 *)((char *)battleWindows + battleInputWindow * 152 + 2) + 16;
        break;
    case 5:
        if (itemWindowState != 2) {
            return;
        }
        menuHandX = 40;
        menuHandY = battleMenuCursors[commandMember].itemRow * 32 + 364;
        break;
    case 6:
        if (magicWindowState != 2) {
            return;
        }
        menuHandX = battleMenuCursors[commandMember].magicColumn * 156 - 6;
        menuHandY = battleMenuCursors[commandMember].magicRow * 32 + 364;
        break;
    case 7:
        if (summonWindowState != 2) {
            return;
        }
        menuHandX = 60;
        menuHandY = battleMenuCursors[commandMember].summonRow * 32 + 364;
        break;
    case 4:
        if (enemySkillWindowState != 2) {
            return;
        }
        menuHandX = battleMenuCursors[commandMember].enemySkillColumn ? 240 : 0;
        menuHandY = battleMenuCursors[commandMember].enemySkillRow * 32 + 364;
        break;
    case 20:
        if (coinWindowState != 2) {
            return;
        }
        menuHandX = battleWindows->coinX - 36;
        menuHandY = battleWindows->coinY + battleMenuCursors[commandMember].coinRow * 24 + 14;
        break;
    case 19:
        if (manipulateWindowState != 2) {
            return;
        }
        menuHandX = battleWindows->manipulateX - 36;
        menuHandY = battleWindows->manipulateY + battleMenuCursors[0].manipulateRow * 32 + 16;
        break;
    case 28:
        if (arenaWindowState != 2) {
            return;
        }
        if (!arenaStep) {
            menuHandX = battleWindows->arenaX + battleMenuCursors[0].arenaColumn * 144 + 40;
            menuHandY = battleWindows->arenaY + 62;
        } else {
            return;
        }
        break;
    case 9:
        if (worryWindowState != 2) {
            return;
        }
        menuHandX = battleWindows->worryX + battleMenuCursors[0].worryColumn * (GetWorryAnswerWidth() + 64) + 20;
        menuHandY = battleWindows->worryY + 62;
        break;
    default:
        return;
    }
    if (!AreButtonsHeld(128) && IsMenuDrawing()) {
        if (ReserveSpritePrimitives(1, windowTextureB)) {
            texU = 0.75f;
            texV = 0.0625f;
            sizeU = 0.1875f;
            sizeV = 0.1015625f;
            hand_upper_left_now = windowTextureB->currentVertices;
            hand_upper_left_now->x = (float)menuHandX;
            hand_upper_left_now->y = (float)menuHandY;
            hand_upper_left_now->z = 0x3c1374bc;
            hand_upper_left_now->rhw = 0x3f800000;
            hand_upper_left_now->colour = -0x7f000001;
            hand_upper_left_now->specular = -0x1000000;
            hand_upper_left_now->u = *(int *)&texU;
            hand_upper_left_now->v = *(int *)&texV;
            bottomLeftHand = windowTextureB->currentVertices + 1;
            bottomLeftHand->x = (float)menuHandX;
            bottomLeftHand->y = (float)menuHandY + 26.0f;
            bottomLeftHand->z = 0x3c1374bc;
            bottomLeftHand->rhw = 0x3f800000;
            bottomLeftHand->colour = -0x7f000001;
            bottomLeftHand->specular = -0x1000000;
            bottomLeftHand->u = *(int *)&texU;
            *(float *)&bottomLeftHand->v = texV + sizeV;
            topRightHand = windowTextureB->currentVertices + 2;
            topRightHand->x = (float)menuHandX + 48.0f;
            topRightHand->y = (float)menuHandY;
            topRightHand->z = 0x3c1374bc;
            topRightHand->rhw = 0x3f800000;
            topRightHand->colour = -0x7f000001;
            topRightHand->specular = -0x1000000;
            *(float *)&topRightHand->u = texU + sizeU;
            topRightHand->v = *(int *)&texV;
            bottomRightHand = windowTextureB->currentVertices + 3;
            bottomRightHand->x = (float)menuHandX + 48.0f;
            bottomRightHand->y = (float)menuHandY + 26.0f;
            bottomRightHand->z = 0x3c1374bc;
            bottomRightHand->rhw = 0x3f800000;
            bottomRightHand->colour = -0x7f000001;
            bottomRightHand->specular = -0x1000000;
            *(float *)&bottomRightHand->u = texU + sizeU;
            *(float *)&bottomRightHand->v = texV + sizeV;
            *windowTextureB->currentPalette = 1;
            windowTextureB->lastPalette = 1;
        }
        if (ReserveSpritePrimitives(1, windowTextureAHalf)) {
            texU = 0.1875f;
            texV = 0.59375f;
            sizeV = 0.03125f;
            upperLeftShadow = windowTextureAHalf->currentVertices;
            upperLeftShadow->x = (float)menuHandX;
            upperLeftShadow->y = (float)menuHandY + 24.0f;
            upperLeftShadow->z = 0x3c1374bc;
            upperLeftShadow->rhw = 0x3f800000;
            upperLeftShadow->colour = -0x7f000001;
            upperLeftShadow->specular = -0x1000000;
            upperLeftShadow->u = *(int *)&texU;
            upperLeftShadow->v = *(int *)&texV;
            myShadowLowerLeft = windowTextureAHalf->currentVertices + 1;
            myShadowLowerLeft->x = (float)menuHandX;
            myShadowLowerLeft->y = (float)menuHandY + 24.0f + 8.0f;
            myShadowLowerLeft->z = 0x3c1374bc;
            myShadowLowerLeft->rhw = 0x3f800000;
            myShadowLowerLeft->colour = -0x7f000001;
            myShadowLowerLeft->specular = -0x1000000;
            myShadowLowerLeft->u = *(int *)&texU;
            *(float *)&myShadowLowerLeft->v = texV + sizeV;
            topRightShadow = windowTextureAHalf->currentVertices + 2;
            topRightShadow->x = (float)menuHandX + 48.0f;
            topRightShadow->y = (float)menuHandY + 24.0f;
            topRightShadow->z = 0x3c1374bc;
            topRightShadow->rhw = 0x3f800000;
            topRightShadow->colour = -0x7f000001;
            topRightShadow->specular = -0x1000000;
            *(float *)&topRightShadow->u = texU + sizeU;
            topRightShadow->v = *(int *)&texV;
            shadowLowerRight = windowTextureAHalf->currentVertices + 3;
            shadowLowerRight->x = (float)menuHandX + 48.0f;
            shadowLowerRight->y = (float)menuHandY + 24.0f + 8.0f;
            shadowLowerRight->z = 0x3c1374bc;
            shadowLowerRight->rhw = 0x3f800000;
            shadowLowerRight->colour = -0x7f000001;
            shadowLowerRight->specular = -0x1000000;
            *(float *)&shadowLowerRight->u = texU + sizeU;
            *(float *)&shadowLowerRight->v = texV + sizeV;
            *windowTextureAHalf->currentPalette = 1;
            windowTextureAHalf->lastPalette = 1;
        }
    }
}

/* WHAT IT DOES: Draws the hand that points at the entry chosen in the open window of the battle
 *      menu, on the 320 by 240 screen.
 * HOW: The same as for the larger screen with half the distances, and the left and upper edge
 *      of the menu picture added. Hand and shadow come from the one window picture. The hand of
 *      the coin window moves by 16 lines here, though it never leaves its first row.
 * Entry: a draw place that is not used.
 * Exit: nothing; the place of the hand is kept. */
/* @implements 0x006C61E2 ff7 DrawBattleMenuHandLow */
void DrawBattleMenuHandLow(int drawPlace)
{
    ScreenVertex *shadowLowerRight;
    ScreenVertex *topRightShadow;
    ScreenVertex *myShadowLowerLeft;
    ScreenVertex *upperLeftShadow;
    ScreenVertex *bottomRightHand;
    ScreenVertex *topRightHand;
    ScreenVertex *bottomLeftHand;
    ScreenVertex *hand_upper_left_now;
    float sizeV;
    float sizeU;
    float texV;
    float texU;
    ScreenVertex *bottomRightCover;
    ScreenVertex *coverUpperRight;
    ScreenVertex *coverLowerLeftAt;
    ScreenVertex *coverUpperLeft;
    int ownCoverTop;
    int coverColourKept[1];

    if (screenFlashOn && IsMenuDrawing()) {
        ownCoverTop = menuOriginY + 166;
        *(u8 *)coverColourKept = 0;
        *(u8 *)((char *)coverColourKept + 1) = coverColourKept[0];
        *(u8 *)((char *)coverColourKept + 2) = *(u8 *)((char *)coverColourKept + 1);
        *(u8 *)((char *)coverColourKept + 3) = screenFadeRed;
        if (ReserveSpritePrimitives(1, fadeBoxes)) {
            coverUpperLeft = fadeBoxes->currentVertices;
            coverUpperLeft->x = (float)menuOriginX + 0.0f;
            coverUpperLeft->y = (float)ownCoverTop;
            coverUpperLeft->z = 0;
            coverUpperLeft->rhw = 0x3f800000;
            coverUpperLeft->colour = coverColourKept[0];
            coverUpperLeft->specular = -0x1000000;
            coverLowerLeftAt = fadeBoxes->currentVertices + 1;
            coverLowerLeftAt->x = (float)menuOriginX + 0.0f;
            coverLowerLeftAt->y = (float)menuOriginY + 240.0f;
            coverLowerLeftAt->z = 0;
            coverLowerLeftAt->rhw = 0x3f800000;
            coverLowerLeftAt->colour = coverColourKept[0];
            coverLowerLeftAt->specular = -0x1000000;
            coverUpperRight = fadeBoxes->currentVertices + 2;
            coverUpperRight->x = (float)menuOriginX + 320.0f;
            coverUpperRight->y = (float)ownCoverTop;
            coverUpperRight->z = 0;
            coverUpperRight->rhw = 0x3f800000;
            coverUpperRight->colour = coverColourKept[0];
            coverUpperRight->specular = -0x1000000;
            bottomRightCover = fadeBoxes->currentVertices + 3;
            bottomRightCover->x = (float)menuOriginX + 320.0f;
            bottomRightCover->y = (float)menuOriginY + 240.0f;
            bottomRightCover->z = 0;
            bottomRightCover->rhw = 0x3f800000;
            bottomRightCover->colour = coverColourKept[0];
            bottomRightCover->specular = -0x1000000;
        }
    }
    switch (battleInputWindow) {
    case 0:
        return;
    case 1:
        if (commandWindowState != 2) {
            return;
        }
        menuHandX = battleWindows->commandX + battleMenuCursors[commandMember].column * 44 + (battleMenuCursors[commandMember].column ? 8 : 0) + (-18);
        menuHandY = battleWindows->commandY + battleMenuCursors[commandMember].row * 12 + 7;
        break;
    case 24:
        if (limitWindowState != 2 || limitHandHidden) {
            return;
        }
        menuHandX = battleWindows->limitX - 18;
        menuHandY = battleWindows->limitY + battleMenuCursors[battleLimitMember].limitRow * 15 + 11;
        break;
    case 2:
    case 3:
        menuHandX = *(s16 *)((char *)battleWindows + battleInputWindow * 152) - 18;
        menuHandY = *(s16 *)((char *)battleWindows + battleInputWindow * 152 + 2) + 8;
        break;
    case 5:
        if (itemWindowState != 2) {
            return;
        }
        menuHandX = 20;
        menuHandY = battleMenuCursors[commandMember].itemRow * 16 + 182;
        break;
    case 6:
        if (magicWindowState != 2) {
            return;
        }
        menuHandX = battleMenuCursors[commandMember].magicColumn * 78 - 3;
        menuHandY = battleMenuCursors[commandMember].magicRow * 16 + 182;
        break;
    case 7:
        if (summonWindowState != 2) {
            return;
        }
        menuHandX = 30;
        menuHandY = battleMenuCursors[commandMember].summonRow * 16 + 182;
        break;
    case 4:
        if (enemySkillWindowState != 2) {
            return;
        }
        menuHandX = battleMenuCursors[commandMember].enemySkillColumn ? 120 : 0;
        menuHandY = battleMenuCursors[commandMember].enemySkillRow * 16 + 182;
        break;
    case 20:
        if (coinWindowState != 2) {
            return;
        }
        menuHandX = battleWindows->coinX - 18;
        menuHandY = battleWindows->coinY + battleMenuCursors[commandMember].coinRow * 16 + 8;
        break;
    case 19:
        if (manipulateWindowState != 2) {
            return;
        }
        menuHandX = battleWindows->manipulateX - 18;
        menuHandY = battleWindows->manipulateY + battleMenuCursors[0].manipulateRow * 16 + 8;
        break;
    case 28:
        if (arenaWindowState != 2) {
            return;
        }
        if (!arenaStep) {
            menuHandX = battleWindows->arenaX + battleMenuCursors[0].arenaColumn * 72 + 20;
            menuHandY = battleWindows->arenaY + 31;
        } else {
            return;
        }
        break;
    case 9:
        if (worryWindowState != 2) {
            return;
        }
        menuHandX = battleWindows->worryX + battleMenuCursors[0].worryColumn * (GetWorryAnswerWidthLow() + 32) + 10;
        menuHandY = battleWindows->worryY + 31;
        break;
    default:
        return;
    }
    if (!AreButtonsHeld(128) && IsMenuDrawing()) {
        menuHandX += menuOriginX;
        menuHandY += menuOriginY;
        if (ReserveSpritePrimitives(1, windowTextureLow)) {
            texU = 0.875f;
            texV = 0.03125f;
            sizeU = 0.09375f;
            sizeV = 0.05078125f;
            hand_upper_left_now = windowTextureLow->currentVertices;
            hand_upper_left_now->x = (float)menuHandX;
            hand_upper_left_now->y = (float)menuHandY;
            hand_upper_left_now->z = 0x3c1374bc;
            hand_upper_left_now->rhw = 0x3f800000;
            hand_upper_left_now->colour = -0x7f000001;
            hand_upper_left_now->specular = -0x1000000;
            hand_upper_left_now->u = *(int *)&texU;
            hand_upper_left_now->v = *(int *)&texV;
            bottomLeftHand = windowTextureLow->currentVertices + 1;
            bottomLeftHand->x = (float)menuHandX;
            bottomLeftHand->y = (float)menuHandY + 13.0f;
            bottomLeftHand->z = 0x3c1374bc;
            bottomLeftHand->rhw = 0x3f800000;
            bottomLeftHand->colour = -0x7f000001;
            bottomLeftHand->specular = -0x1000000;
            bottomLeftHand->u = *(int *)&texU;
            *(float *)&bottomLeftHand->v = texV + sizeV;
            topRightHand = windowTextureLow->currentVertices + 2;
            topRightHand->x = (float)menuHandX + 24.0f;
            topRightHand->y = (float)menuHandY;
            topRightHand->z = 0x3c1374bc;
            topRightHand->rhw = 0x3f800000;
            topRightHand->colour = -0x7f000001;
            topRightHand->specular = -0x1000000;
            *(float *)&topRightHand->u = texU + sizeU;
            topRightHand->v = *(int *)&texV;
            bottomRightHand = windowTextureLow->currentVertices + 3;
            bottomRightHand->x = (float)menuHandX + 24.0f;
            bottomRightHand->y = (float)menuHandY + 13.0f;
            bottomRightHand->z = 0x3c1374bc;
            bottomRightHand->rhw = 0x3f800000;
            bottomRightHand->colour = -0x7f000001;
            bottomRightHand->specular = -0x1000000;
            *(float *)&bottomRightHand->u = texU + sizeU;
            *(float *)&bottomRightHand->v = texV + sizeV;
            *windowTextureLow->currentPalette = 1;
            windowTextureLow->lastPalette = 1;
        }
        if (ReserveSpritePrimitives(1, windowTextureLowHalf)) {
            texU = 0.1015625f;
            texV = 0.296875f;
            sizeV = 0.015625f;
            upperLeftShadow = windowTextureLowHalf->currentVertices;
            upperLeftShadow->x = (float)menuHandX;
            upperLeftShadow->y = (float)menuHandY + 12.0f;
            upperLeftShadow->z = 0x3c1374bc;
            upperLeftShadow->rhw = 0x3f800000;
            upperLeftShadow->colour = -0x7f000001;
            upperLeftShadow->specular = -0x1000000;
            upperLeftShadow->u = *(int *)&texU;
            upperLeftShadow->v = *(int *)&texV;
            myShadowLowerLeft = windowTextureLowHalf->currentVertices + 1;
            myShadowLowerLeft->x = (float)menuHandX;
            myShadowLowerLeft->y = (float)menuHandY + 12.0f + 4.0f;
            myShadowLowerLeft->z = 0x3c1374bc;
            myShadowLowerLeft->rhw = 0x3f800000;
            myShadowLowerLeft->colour = -0x7f000001;
            myShadowLowerLeft->specular = -0x1000000;
            myShadowLowerLeft->u = *(int *)&texU;
            *(float *)&myShadowLowerLeft->v = texV + sizeV;
            topRightShadow = windowTextureLowHalf->currentVertices + 2;
            topRightShadow->x = (float)menuHandX + 24.0f;
            topRightShadow->y = (float)menuHandY + 12.0f;
            topRightShadow->z = 0x3c1374bc;
            topRightShadow->rhw = 0x3f800000;
            topRightShadow->colour = -0x7f000001;
            topRightShadow->specular = -0x1000000;
            *(float *)&topRightShadow->u = texU + sizeU;
            topRightShadow->v = *(int *)&texV;
            shadowLowerRight = windowTextureLowHalf->currentVertices + 3;
            shadowLowerRight->x = (float)menuHandX + 24.0f;
            shadowLowerRight->y = (float)menuHandY + 12.0f + 4.0f;
            shadowLowerRight->z = 0x3c1374bc;
            shadowLowerRight->rhw = 0x3f800000;
            shadowLowerRight->colour = -0x7f000001;
            shadowLowerRight->specular = -0x1000000;
            *(float *)&shadowLowerRight->u = texU + sizeU;
            *(float *)&shadowLowerRight->v = texV + sizeV;
            *windowTextureLowHalf->currentPalette = 1;
            windowTextureLowHalf->lastPalette = 1;
        }
    }
}

/* WHAT IT DOES: Does nothing. Called before the entries of a list are drawn in a window.
 * HOW: Empty. On this machine the clipping of the list is not done here.
 * Entry: the number of the window.
 * Exit: nothing. */
/* @implements 0x006C6C9E ff7 BeginBattleWindowList */
void BeginBattleWindowList(int window)
{
}

/* WHAT IT DOES: Does nothing. Called after the entries of a list are drawn in a window.
 * HOW: Empty.
 * Entry: the number of the window.
 * Exit: nothing. */
/* @implements 0x006C6CA3 ff7 EndBattleWindowList */
void EndBattleWindowList(int window)
{
}

/* WHAT IT DOES: Gives the state of one window of the battle menu.
 * HOW: Reads the table of states: 0 closed, 1 opening, 2 running, 3 closing.
 * Entry: the number of the window.
 * Exit: the state. */
/* @implements 0x006C6CA8 ff7 GetBattleWindowState */
s16 GetBattleWindowState(s16 window)
{
    return battleWindowStates[window];
}

/* WHAT IT DOES: Starts to open one window of the battle menu.
 * HOW: Sets the state to opening and takes a new place unless one of the two values is -1. The
 *      window starts as a 2 by 2 opening in its middle, from where it grows. Then runs the
 *      start routine of the window.
 * Entry: x, y, the number of the window.
 * Exit: nothing; the window is opening. */
/* @implements 0x006C6CB9 ff7 OpenBattleWindow */
void OpenBattleWindow(s16 x, s16 y, s16 window)
{
    battleWindowStates[window] = 1;
    if (x != -1 && y != -1) {
        *(s16 *)((char *)battleWindows + window * 152) = x;
        *(s16 *)((char *)battleWindows + window * 152 + 2) = y;
    }
    *(s16 *)((char *)battleWindows + window * 152 + 8) = *(s16 *)((char *)battleWindows + window * 152 + 4) / 2;
    *(s16 *)((char *)battleWindows + window * 152 + 10) = *(s16 *)((char *)battleWindows + window * 152 + 6) / 2;
    *(s16 *)((char *)battleWindows + window * 152 + 12) = 2;
    *(s16 *)((char *)battleWindows + window * 152 + 14) = 2;
    ((int (*)())battleWindowStarters[window])();
}

/* WHAT IT DOES: Starts to close one window of the battle menu.
 * HOW: Sets its state to 3; the window then shrinks by a quarter each step.
 * Entry: the number of the window.
 * Exit: nothing. */
/* @implements 0x006C6DA1 ff7 CloseBattleWindow */
void CloseBattleWindow(s16 window)
{
    battleWindowStates[window] = 3;
}

/* WHAT IT DOES: Moves the pointer over the battlefield off the screen.
 * HOW: Clears the mark that it was drawn and sets its last place to -256, -256.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C6DB1 ff7 HideBattlePointer */
void HideBattlePointer(void)
{
    battlePointerDrawn = 0;
    lastPointerX = -256;
    lastPointerY = -256;
}

/* WHAT IT DOES: Draws the hand that points at a target on the battlefield, with its shadow, on
 *      the 640 by 480 screen.
 * HOW: Takes one of three pictures by the look of the pointer: 0 the hand that stands to the
 *      right of the target, 1 the one to its left, 2 another picture that alternates with the
 *      hand while the target cannot be aimed at. The last one is taller, has palette 7 and lies
 *      a little in front.
 * Entry: a draw place that is not used, x, y.
 * Exit: nothing; two shapes are added to the drawing lists. */
/* @implements 0x006C6DD4 ff7 DrawBattlefieldHand */
void DrawBattlefieldHand(int drawPlace, s16 xArg, s16 yArg)
{
    ScreenVertex *shadowLowerRight;
    ScreenVertex *topRightShadow;
    ScreenVertex *myShadowLowerLeft;
    ScreenVertex *upperLeftShadow;
    ScreenVertex *bottomRightHand;
    ScreenVertex *topRightHand;
    ScreenVertex *bottomLeftHand;
    ScreenVertex *hand_upper_left_now;
    int oneSpare;
    int oneShadowDepth;
    float sizeV;
    float sizeU;
    int myPalette;
    float texV;
    int notUsed;
    float texU;
    float shadowV;
    int depth;
    float shadowUNow;
    DrawingList *thisHandList;
    int oneHandHeight;

    if (battlePointerLook) {
        if (battlePointerLook == 2) {
            texU = 0.3125f;
            texV = 0.125f;
            myPalette = 7;
            thisHandList = (DrawingList *)windowTextureA;
            sizeV = 0.125f;
            oneHandHeight = 32;
            shadowUNow = 0.1875f;
            shadowV = 0.59375f;
            depth = 0x3c23d70a;
            oneShadowDepth = 0x3c257a78;
        } else {
            texU = 0.75f;
            texV = 0.0625f;
            myPalette = 1;
            thisHandList = windowTextureB;
            sizeV = 0.1015625f;
            oneHandHeight = 26;
            shadowUNow = 0.1875f;
            shadowV = 0.59375f;
            oneShadowDepth = 0x3c257a78;
            depth = oneShadowDepth;
        }
    } else {
        texU = 0.5625f;
        texV = 0.0625f;
        myPalette = 1;
        thisHandList = windowTextureB;
        sizeV = 0.1015625f;
        oneHandHeight = 26;
        shadowUNow = 0.0f;
        shadowV = 0.59375f;
        oneShadowDepth = 0x3c257a78;
        depth = oneShadowDepth;
    }
    if (IsMenuDrawing()) {
        if (ReserveSpritePrimitives(1, thisHandList)) {
            sizeU = 0.1875f;
            hand_upper_left_now = thisHandList->currentVertices;
            hand_upper_left_now->x = (float)xArg;
            hand_upper_left_now->y = (float)yArg;
            hand_upper_left_now->z = depth;
            hand_upper_left_now->rhw = 0x3f800000;
            hand_upper_left_now->colour = -0x7f000001;
            hand_upper_left_now->specular = -0x1000000;
            hand_upper_left_now->u = *(int *)&texU;
            hand_upper_left_now->v = *(int *)&texV;
            bottomLeftHand = thisHandList->currentVertices + 1;
            bottomLeftHand->x = (float)xArg;
            bottomLeftHand->y = (float)yArg + (float)oneHandHeight;
            bottomLeftHand->z = depth;
            bottomLeftHand->rhw = 0x3f800000;
            bottomLeftHand->colour = -0x7f000001;
            bottomLeftHand->specular = -0x1000000;
            bottomLeftHand->u = *(int *)&texU;
            *(float *)&bottomLeftHand->v = texV + sizeV;
            topRightHand = thisHandList->currentVertices + 2;
            topRightHand->x = (float)xArg + 48.0f;
            topRightHand->y = (float)yArg;
            topRightHand->z = depth;
            topRightHand->rhw = 0x3f800000;
            topRightHand->colour = -0x7f000001;
            topRightHand->specular = -0x1000000;
            *(float *)&topRightHand->u = texU + sizeU;
            topRightHand->v = *(int *)&texV;
            bottomRightHand = thisHandList->currentVertices + 3;
            bottomRightHand->x = (float)xArg + 48.0f;
            bottomRightHand->y = (float)yArg + (float)oneHandHeight;
            bottomRightHand->z = depth;
            bottomRightHand->rhw = 0x3f800000;
            bottomRightHand->colour = -0x7f000001;
            bottomRightHand->specular = -0x1000000;
            *(float *)&bottomRightHand->u = texU + sizeU;
            *(float *)&bottomRightHand->v = texV + sizeV;
            *thisHandList->currentPalette = myPalette;
            thisHandList->lastPalette = myPalette;
        }
        if (ReserveSpritePrimitives(1, windowTextureAHalf)) {
            sizeV = 0.03125f;
            upperLeftShadow = windowTextureAHalf->currentVertices;
            upperLeftShadow->x = (float)xArg;
            upperLeftShadow->y = (float)yArg + 24.0f;
            upperLeftShadow->z = oneShadowDepth;
            upperLeftShadow->rhw = 0x3f800000;
            upperLeftShadow->colour = -0x7f000001;
            upperLeftShadow->specular = -0x1000000;
            upperLeftShadow->u = *(int *)&shadowUNow;
            upperLeftShadow->v = *(int *)&shadowV;
            myShadowLowerLeft = windowTextureAHalf->currentVertices + 1;
            myShadowLowerLeft->x = (float)xArg;
            myShadowLowerLeft->y = (float)yArg + 24.0f + 8.0f;
            myShadowLowerLeft->z = oneShadowDepth;
            myShadowLowerLeft->rhw = 0x3f800000;
            myShadowLowerLeft->colour = -0x7f000001;
            myShadowLowerLeft->specular = -0x1000000;
            myShadowLowerLeft->u = *(int *)&shadowUNow;
            *(float *)&myShadowLowerLeft->v = shadowV + sizeV;
            topRightShadow = windowTextureAHalf->currentVertices + 2;
            topRightShadow->x = (float)xArg + 48.0f;
            topRightShadow->y = (float)yArg + 24.0f;
            topRightShadow->z = oneShadowDepth;
            topRightShadow->rhw = 0x3f800000;
            topRightShadow->colour = -0x7f000001;
            topRightShadow->specular = -0x1000000;
            *(float *)&topRightShadow->u = shadowUNow + sizeU;
            topRightShadow->v = *(int *)&shadowV;
            shadowLowerRight = windowTextureAHalf->currentVertices + 3;
            shadowLowerRight->x = (float)xArg + 48.0f;
            shadowLowerRight->y = (float)yArg + 24.0f + 8.0f;
            shadowLowerRight->z = oneShadowDepth;
            shadowLowerRight->rhw = 0x3f800000;
            shadowLowerRight->colour = -0x7f000001;
            shadowLowerRight->specular = -0x1000000;
            *(float *)&shadowLowerRight->u = shadowUNow + sizeU;
            *(float *)&shadowLowerRight->v = shadowV + sizeV;
            *windowTextureAHalf->currentPalette = 1;
            windowTextureAHalf->lastPalette = 1;
        }
    }
}

/* WHAT IT DOES: Draws the hand that points at a target on the battlefield, with its shadow, on
 *      the 320 by 240 screen.
 * HOW: The same as for the larger screen, with the parts of the one window picture and half the
 *      size.
 * Entry: a draw place that is not used, x, y.
 * Exit: nothing; two shapes are added to the drawing lists. */
/* @implements 0x006C72E7 ff7 DrawBattlefieldHandLow */
void DrawBattlefieldHandLow(int drawPlace, s16 xArg, s16 yArg)
{
    ScreenVertex *shadowLowerRight;
    ScreenVertex *topRightShadow;
    ScreenVertex *myShadowLowerLeft;
    ScreenVertex *upperLeftShadow;
    ScreenVertex *bottomRightHand;
    ScreenVertex *topRightHand;
    ScreenVertex *bottomLeftHand;
    ScreenVertex *hand_upper_left_now;
    int oneSpare;
    int oneShadowDepth;
    float sizeV;
    float sizeU;
    int myPalette;
    float texV;
    int notUsed;
    float texU;
    float shadowV;
    int depth;
    float shadowUNow;
    int oneHandHeight;

    if (battlePointerLook) {
        if (battlePointerLook == 2) {
            texU = 0.15625f;
            texV = 0.0625f;
            myPalette = 7;
            sizeV = 0.0625f;
            oneHandHeight = 16;
            shadowUNow = 0.1015625f;
            shadowV = 0.296875f;
            depth = 0x3c23d70a;
            oneShadowDepth = 0x3c257a78;
        } else {
            texU = 0.875f;
            texV = 0.03125f;
            myPalette = 1;
            sizeV = 0.05078125f;
            oneHandHeight = 13;
            shadowUNow = 0.1015625f;
            shadowV = 0.296875f;
            oneShadowDepth = 0x3c257a78;
            depth = oneShadowDepth;
        }
    } else {
        texU = 0.78125f;
        texV = 0.03125f;
        myPalette = 1;
        sizeV = 0.05078125f;
        oneHandHeight = 13;
        shadowUNow = 0.0f;
        shadowV = 0.296875f;
        oneShadowDepth = 0x3c257a78;
        depth = oneShadowDepth;
    }
    if (IsMenuDrawing()) {
        if (ReserveSpritePrimitives(1, windowTextureLow)) {
            sizeU = 0.09375f;
            hand_upper_left_now = windowTextureLow->currentVertices;
            hand_upper_left_now->x = (float)xArg;
            hand_upper_left_now->y = (float)yArg;
            hand_upper_left_now->z = depth;
            hand_upper_left_now->rhw = 0x3f800000;
            hand_upper_left_now->colour = -0x7f000001;
            hand_upper_left_now->specular = -0x1000000;
            hand_upper_left_now->u = *(int *)&texU;
            hand_upper_left_now->v = *(int *)&texV;
            bottomLeftHand = windowTextureLow->currentVertices + 1;
            bottomLeftHand->x = (float)xArg;
            bottomLeftHand->y = (float)yArg + (float)oneHandHeight;
            bottomLeftHand->z = depth;
            bottomLeftHand->rhw = 0x3f800000;
            bottomLeftHand->colour = -0x7f000001;
            bottomLeftHand->specular = -0x1000000;
            bottomLeftHand->u = *(int *)&texU;
            *(float *)&bottomLeftHand->v = texV + sizeV;
            topRightHand = windowTextureLow->currentVertices + 2;
            topRightHand->x = (float)xArg + 24.0f;
            topRightHand->y = (float)yArg;
            topRightHand->z = depth;
            topRightHand->rhw = 0x3f800000;
            topRightHand->colour = -0x7f000001;
            topRightHand->specular = -0x1000000;
            *(float *)&topRightHand->u = texU + sizeU;
            topRightHand->v = *(int *)&texV;
            bottomRightHand = windowTextureLow->currentVertices + 3;
            bottomRightHand->x = (float)xArg + 24.0f;
            bottomRightHand->y = (float)yArg + (float)oneHandHeight;
            bottomRightHand->z = depth;
            bottomRightHand->rhw = 0x3f800000;
            bottomRightHand->colour = -0x7f000001;
            bottomRightHand->specular = -0x1000000;
            *(float *)&bottomRightHand->u = texU + sizeU;
            *(float *)&bottomRightHand->v = texV + sizeV;
            *windowTextureLow->currentPalette = myPalette;
            windowTextureLow->lastPalette = myPalette;
        }
        if (ReserveSpritePrimitives(1, windowTextureLowHalf)) {
            sizeV = 0.015625f;
            upperLeftShadow = windowTextureLowHalf->currentVertices;
            upperLeftShadow->x = (float)xArg;
            upperLeftShadow->y = (float)yArg + 12.0f;
            upperLeftShadow->z = oneShadowDepth;
            upperLeftShadow->rhw = 0x3f800000;
            upperLeftShadow->colour = -0x7f000001;
            upperLeftShadow->specular = -0x1000000;
            upperLeftShadow->u = *(int *)&shadowUNow;
            upperLeftShadow->v = *(int *)&shadowV;
            myShadowLowerLeft = windowTextureLowHalf->currentVertices + 1;
            myShadowLowerLeft->x = (float)xArg;
            myShadowLowerLeft->y = (float)yArg + 12.0f + 4.0f;
            myShadowLowerLeft->z = oneShadowDepth;
            myShadowLowerLeft->rhw = 0x3f800000;
            myShadowLowerLeft->colour = -0x7f000001;
            myShadowLowerLeft->specular = -0x1000000;
            myShadowLowerLeft->u = *(int *)&shadowUNow;
            *(float *)&myShadowLowerLeft->v = shadowV + sizeV;
            topRightShadow = windowTextureLowHalf->currentVertices + 2;
            topRightShadow->x = (float)xArg + 24.0f;
            topRightShadow->y = (float)yArg + 12.0f;
            topRightShadow->z = oneShadowDepth;
            topRightShadow->rhw = 0x3f800000;
            topRightShadow->colour = -0x7f000001;
            topRightShadow->specular = -0x1000000;
            *(float *)&topRightShadow->u = shadowUNow + sizeU;
            topRightShadow->v = *(int *)&shadowV;
            shadowLowerRight = windowTextureLowHalf->currentVertices + 3;
            shadowLowerRight->x = (float)xArg + 24.0f;
            shadowLowerRight->y = (float)yArg + 12.0f + 4.0f;
            shadowLowerRight->z = oneShadowDepth;
            shadowLowerRight->rhw = 0x3f800000;
            shadowLowerRight->colour = -0x7f000001;
            shadowLowerRight->specular = -0x1000000;
            *(float *)&shadowLowerRight->u = shadowUNow + sizeU;
            *(float *)&shadowLowerRight->v = shadowV + sizeV;
            *windowTextureLowHalf->currentPalette = 1;
            windowTextureLowHalf->lastPalette = 1;
        }
    }
}

/* WHAT IT DOES: Does nothing. Called after the hand over the battlefield is drawn.
 * HOW: Empty but for two values it keeps room for.
 * Entry: a draw place, x, y; none is used.
 * Exit: nothing. */
/* @implements 0x006C77EE ff7 FinishBattlefieldHand */
void FinishBattlefieldHand(int drawPlace, s16 x, s16 y)
{
    int unused[2];
}

/* WHAT IT DOES: Does nothing. Called with the last place of the hand over the battlefield, as
 *      if to wipe it.
 * HOW: Empty.
 * Entry: a draw place, x, y; none is used.
 * Exit: nothing. */
/* @implements 0x006C77F8 ff7 EraseBattlefieldHand */
void EraseBattlefieldHand(int drawPlace, s16 x, s16 y)
{
}

/* WHAT IT DOES: Puts the pointer hand beside an actor of the battle, on the 640 by 480 screen.
 * HOW: An actor whose resting facing is 0 gets the hand 48 to the left of its place, any other
 *      the hand on its right. The place is made even. While an effect has the camera, or the
 *      target cannot be aimed at, the hand stands at 64, 268 and its look changes every eight
 *      steps. The hand is drawn only inside the battlefield: x 0 to 591, y 32 to 331.
 * Entry: a draw place, the number of the actor.
 * Exit: nothing; the place is kept as the last one. */
/* @implements 0x006C77FD ff7 PointAtActor */
void PointAtActor(int drawPlace, s16 actor)
{
    int spareUsed[3];
    s16 y;
    int notUsed[2];
    s16 handX;
    int unused;
    s16 unusedSize[2];
    s16 curUnusedPlace[2];

    unusedSize[0] = 0;
    unusedSize[1] = 0;
    curUnusedPlace[0] = 0;
    curUnusedPlace[1] = 0;
    if (!battleActorStates[actor].homeFacing) {
        battlePointerLook = 1;
        handX = actorScreenPlaces[actor].screenX - 48;
    } else {
        battlePointerLook = 0;
        handX = actorScreenPlaces[actor].screenX;
    }
    y = actorScreenPlaces[actor].screenY;
    handX &= 0xfffe;
    y &= 0xfffe;
    if (cinematicEffectActive || targetNotAllowed) {
        handX = 64;
        y = 268;
        if (battleMenuFrame & 8) {
            battlePointerLook = 2;
        } else {
            battlePointerLook = 1;
        }
    }
    if (!battlePointerDrawn) {
        if (handX >= 0 && (handX < 592 && (y >= 32 && y < 332))) {
            DrawBattlefieldHand(drawPlace, handX, y);
        }
        if (handX >= 0 && (handX < 592 && (y >= 32 && y < 332))) {
            FinishBattlefieldHand(drawPlace, handX, y);
        }
        lastPointerX = handX;
        lastPointerY = y;
        battlePointerDrawn = 1;
    } else {
        if (handX >= 0 && (handX < 592 && (y >= 32 && y < 332))) {
            DrawBattlefieldHand(drawPlace, handX, y);
        }
        if (handX >= 0 && (handX < 592 && (y >= 32 && y < 332))) {
            FinishBattlefieldHand(drawPlace, handX, y);
        }
        if (lastPointerX >= 0 && (lastPointerX < 592 && (lastPointerY >= 32 && lastPointerY < 332))) {
            EraseBattlefieldHand(drawPlace, lastPointerX, lastPointerY);
        }
        lastPointerX = handX;
        lastPointerY = y;
    }
}

/* WHAT IT DOES: Puts the pointer hand beside an actor of the battle, on the 320 by 240 screen.
 * HOW: The same as for the larger screen with half the distances, measured from the edge of the
 *      menu picture.
 * Entry: a draw place, the number of the actor.
 * Exit: nothing; the place is kept as the last one. */
/* @implements 0x006C7A54 ff7 PointAtActorLow */
void PointAtActorLow(int drawPlace, s16 actor)
{
    int originY;
    int ownOriginX;
    int spareUsed[3];
    s16 y;
    int notUsed[2];
    s16 handX;
    int unused;
    s16 unusedSize[2];
    s16 curUnusedPlace[2];

    unusedSize[0] = 0;
    unusedSize[1] = 0;
    curUnusedPlace[0] = 0;
    curUnusedPlace[1] = 0;
    ownOriginX = menuOriginX;
    originY = menuOriginY;
    if (!battleActorStates[actor].homeFacing) {
        battlePointerLook = 1;
        handX = actorScreenPlaces[actor].screenX - 24;
    } else {
        battlePointerLook = 0;
        handX = actorScreenPlaces[actor].screenX;
    }
    y = actorScreenPlaces[actor].screenY;
    handX &= 0xfffe;
    y &= 0xfffe;
    if (cinematicEffectActive || targetNotAllowed) {
        handX = menuOriginX + 32;
        y = menuOriginY + 134;
        if (battleMenuFrame & 8) {
            battlePointerLook = 2;
        } else {
            battlePointerLook = 1;
        }
    }
    if (!battlePointerDrawn) {
        if (handX >= ownOriginX && (handX < ownOriginX + 296 && (y >= originY + 16 && y < originY + 166))) {
            DrawBattlefieldHandLow(drawPlace, handX, y);
        }
        if (handX >= ownOriginX && (handX < ownOriginX + 296 && (y >= originY + 16 && y < originY + 166))) {
            FinishBattlefieldHand(drawPlace, handX, y);
        }
        lastPointerX = handX;
        lastPointerY = y;
        battlePointerDrawn = 1;
    } else {
        if (handX >= ownOriginX && (handX < ownOriginX + 296 && (y >= originY + 16 && y < originY + 166))) {
            DrawBattlefieldHandLow(drawPlace, handX, y);
        }
        if (handX >= ownOriginX && (handX < ownOriginX + 296 && (y >= originY + 16 && y < originY + 166))) {
            FinishBattlefieldHand(drawPlace, handX, y);
        }
        if (lastPointerX >= ownOriginX && (lastPointerX < ownOriginX + 296 && (lastPointerY >= originY + 16 && lastPointerY < originY + 166))) {
            EraseBattlefieldHand(drawPlace, lastPointerX, lastPointerY);
        }
        lastPointerX = handX;
        lastPointerY = y;
    }
}

/* WHAT IT DOES: Draws the hand at an actor, on the 640 by 480 screen.
 * HOW: Only passes on to the routine that places it.
 * Entry: a draw place, the number of the actor.
 * Exit: nothing. */
/* @implements 0x006C7D1C ff7 DrawTargetHand */
void DrawTargetHand(int drawPlace, s16 actor)
{
    PointAtActor(drawPlace, actor);
}

/* WHAT IT DOES: Draws the hand at an actor, on the 320 by 240 screen.
 * HOW: Only passes on to the routine that places it.
 * Entry: a draw place, the number of the actor.
 * Exit: nothing. */
/* @implements 0x006C7D32 ff7 DrawTargetHandLow */
void DrawTargetHandLow(int drawPlace, s16 actor)
{
    PointAtActorLow(drawPlace, actor);
}

/* WHAT IT DOES: Draws the hand at the target that is chosen, on the 640 by 480 screen.
 * HOW: Draws it only while no window has the input, which is when a target is chosen. Else it
 *      asks to wipe the last hand, which does nothing here.
 * Entry: a draw place that is only passed on.
 * Exit: nothing. */
/* @implements 0x006C7D48 ff7 DrawBattleTargetPointer */
void DrawBattleTargetPointer(int drawPlace)
{
    if (!battleInputWindow) {
        DrawTargetHand(drawPlace, pointedActor);
    } else if (pointerNeedsErase && (lastPointerX >= 0 && (lastPointerX < 592 && (lastPointerY >= 32 && lastPointerY < 332)))) {
        EraseBattlefieldHand(drawPlace, lastPointerX, lastPointerY);
    }
}

/* WHAT IT DOES: Draws the hand at the target that is chosen, on the 320 by 240 screen.
 * HOW: The same as for the larger screen with half the distances.
 * Entry: a draw place that is only passed on.
 * Exit: nothing. */
/* @implements 0x006C7DC0 ff7 DrawBattleTargetPointerLow */
void DrawBattleTargetPointerLow(int drawPlace)
{
    if (!battleInputWindow) {
        DrawTargetHandLow(drawPlace, pointedActor);
    } else if (pointerNeedsErase && (lastPointerX >= 0 && (lastPointerX < 296 && (lastPointerY >= 16 && lastPointerY < 166)))) {
        EraseBattlefieldHand(drawPlace, lastPointerX, lastPointerY);
    }
}

/* WHAT IT DOES: Does nothing. Called before the battle menu is drawn.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C7E38 ff7 BattleMenuPrepareDraw */
void BattleMenuPrepareDraw(void)
{
}

/* WHAT IT DOES: Clears a value of the battle menu that nothing reads. Nobody calls it.
 * HOW: Sets it to 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C7E3D ff7 ClearBattlePointerValue */
void ClearBattlePointerValue(void)
{
    clearedMenuValueH = 0;
}

/* WHAT IT DOES: Counts the letters of a text in the game's own code. Nobody calls it.
 * HOW: Goes on to the end mark 255.
 * Entry: the text.
 * Exit: the number of letters. */
/* @implements 0x006C7E4B ff7 CountBattleTextLetters */
int CountBattleTextLetters(u8 *text)
{
    int count;

    count = 0;
    while (*text != 255) {
        text++;
        count++;
    }
    return count;
}

/* WHAT IT DOES: Draws a window with one centred line of text: the name of an action, a message
 *      or the help text. It serves both screen sizes.
 * HOW: Windows 23 and 25 show the text that was set. For window 22 the name is looked up by the
 *      command, and the line appears in the place of window 25: magic for commands 0 and 2, the
 *      attack of a summon for 3, an item for 4 and 8, an amount of gil for 7, an enemy skill
 *      for 13, a limit break for 20, an enemy's attack for 32. Adds up the widths of the
 *      letters to centre the line, draws the letters, then the four corners and four edges of
 *      the frame and the shaded ground. The codes 250, 251 and 252 choose further sets of
 *      letters with the letter that follows. Code 248 is skipped with its value; when it is
 *      there a half transparent cover is laid over the window. The letters use palette 14,
 *      twice 7. All of it is drawn with the pictures of the battle, and not while the battle is
 *      paused.
 * Entry: a draw place that is not used, the number of the window, the command, the number of
 *        the action, and a value that is not used.
 * Exit: nothing; the shapes are added to the drawing lists. */
/* @implements 0x006C7E80 ff7 DrawBattleTextWindow */
void DrawBattleTextWindow(int drawPlace, s16 window, u8 command, u16 action, int notUsed)
{
    ScreenVertex *bottomRightSmallGround;
    ScreenVertex *smallGroundUpperRight;
    ScreenVertex *smallGroundLowerLeftAt;
    ScreenVertex *myUpperLeftSmallGround;
    ScreenVertex *smallCoverLowerRight;
    ScreenVertex *smallCoverUpperRight;
    ScreenVertex *smallCoverLowerLeftNow;
    ScreenVertex *smallCoverUpperLeftKept;
    ScreenVertex *smallLeftLowerRightHere;
    ScreenVertex *smallLeftUpperRightNow;
    ScreenVertex *smallLeftCorner;
    ScreenVertex *topLeftSmallLeft;
    ScreenVertex *thisLowerRightSmallRight;
    ScreenVertex *mySmallRightUpperRight;
    ScreenVertex *curBottomLeftSmallRight;
    ScreenVertex *smallRightUpperLeftHere;
    ScreenVertex *smallBottomLowerRightUsed;
    ScreenVertex *oneSmallBottomUpperRight;
    ScreenVertex *thisSmallBottomLowerLeft;
    ScreenVertex *smallBottomUpperLeft;
    ScreenVertex *theBottomRightSmallTop;
    ScreenVertex *oneTopRightSmallTop;
    ScreenVertex *myBottomLeftSmallTop;
    ScreenVertex *smallTopUpperLeftUsed;
    ScreenVertex *ownSmallCornerDLowerRight;
    ScreenVertex *upperRightSmallCornerD;
    ScreenVertex *lowerLeftSmallCornerD;
    ScreenVertex *smallCornerDUpperLeftHeld;
    ScreenVertex *smallCornerCLowerRightRef;
    ScreenVertex *smallCornerCUpperRightHere;
    ScreenVertex *oneSmallCornerCLowerLeft;
    ScreenVertex *upperLeftSmallCornerC;
    ScreenVertex *smallCornerBLowerRightPointer;
    ScreenVertex *topRightSmallCornerB;
    ScreenVertex *smallCornerBLowerLeftPtr;
    ScreenVertex *upperLeftSmallCornerBRef;
    ScreenVertex *smallCornerALowerRight;
    ScreenVertex *myTopRightSmallCornerA;
    ScreenVertex *bottomLeftSmallCornerAKept;
    ScreenVertex *curSmallCornerAUpperLeft;
    ScreenVertex *theGroundLowerRight;
    ScreenVertex *groundUpperRight;
    ScreenVertex *groundLowerLeftAt;
    ScreenVertex *groundUpperLeftUsed;
    ScreenVertex *theCoverLowerRight;
    ScreenVertex *upperRightCover;
    ScreenVertex *bottomLeftCoverHeld;
    ScreenVertex *coverCorner;
    ScreenVertex *bottomRightLeftEdgePtr;
    ScreenVertex *theLeftEdgeUpperRight;
    ScreenVertex *leftEdgeLowerLeftHere;
    ScreenVertex *leftEdgeCorner;
    ScreenVertex *curRightEdgeLowerRight;
    ScreenVertex *rightEdgeUpperRightPointer;
    ScreenVertex *bottomLeftRightEdge;
    ScreenVertex *theRightEdgeUpperLeft;
    ScreenVertex *oneBottomEdgeLowerRight;
    ScreenVertex *myBottomEdgeUpperRight;
    ScreenVertex *myBottomEdgeLowerLeft;
    ScreenVertex *bottomEdgeUpperLeftPtr;
    ScreenVertex *theTopEdgeLowerRight;
    ScreenVertex *topRightTopEdge;
    ScreenVertex *lowerLeftTopEdge;
    ScreenVertex *theTopEdgeUpperLeft;
    ScreenVertex *myCornerDCorner;
    ScreenVertex *thisCornerDUpperRight;
    ScreenVertex *cornerDLowerLeft;
    ScreenVertex *cornerDCorner;
    ScreenVertex *bottomRightCornerCKept;
    ScreenVertex *theCornerCUpperRight;
    ScreenVertex *bottomLeftCornerC;
    ScreenVertex *myCornerCUpperLeft;
    ScreenVertex *oneBottomRightCornerB;
    ScreenVertex *thisCornerBUpperRight;
    ScreenVertex *curCornerBLowerLeft;
    ScreenVertex *cornerBCorner;
    ScreenVertex *cornerALowerRight;
    ScreenVertex *cornerAUpperRight;
    ScreenVertex *bottomLeftCornerAHeld;
    ScreenVertex *cornerACorner;
    ScreenVertex *thisBottomRightSmallLetter;
    ScreenVertex *smallLetterUpperRight;
    ScreenVertex *lowerLeftSmallLetter;
    ScreenVertex *ownSmallLetterUpperLeft;
    int theLetterCountLow;
    ScreenVertex *lowerRightLetter;
    ScreenVertex *topRightLetterKept;
    ScreenVertex *oneBottomLeftLetter;
    ScreenVertex *upperLeftLetter;
    int count;
    int not_used_word;
    s16 ownLetterWidth;
    int oneNotUsed;
    float thisSizeV;
    float widthU;
    int spare[2];
    float pictureVNow;
    int oneWindowY;
    float onePictureU;
    int oneWindowX;
    int unusedValue;
    int depthUsed;
    s16 myPenY;
    int thisUnused[2];
    s16 letterCode;
    s16 theTextX;
    s16 windowHeight;
    s16 windowWidthNow;
    u8 isCoveredNow;
    s16 indexValue;
    GameText *myTextStart;
    DrawingList *myFontList;
    s16 drawnWidthUsed;
    int unused[3];
    s16 pictureX;
    int theOriginY;
    s16 curLetterY;
    s16 longestText;
    int unusedNow[64];
    int originXHeld;
    s16 oneLetterX;
    GameText *theText;
    int unusedKept[2];
    s16 theTextColour;
    float cellWidth;

    originXHeld = menuOriginX;
    theOriginY = menuOriginY;
    theTextColour = 7;
    isCoveredNow = 0;
    oneWindowX = *(s16 *)((char *)battleWindows + window * 152);
    oneWindowY = *(s16 *)((char *)battleWindows + window * 152 + 2);
    switch (window) {
    case 23:
        theText = battleTopText;
        longestText = 26;
        break;
    case 22:
        window = 25;
        oneWindowX = *(s16 *)((char *)battleWindows + window * 152);
        oneWindowY = *(s16 *)((char *)battleWindows + window * 152 + 2);
        switch ((u32)command) {
        case 0:
        case 2:
            longestText = 4;
            theText = GetKernelText(0, action, 8);
            break;
        case 3:
            longestText = 8;
            theText = GetKernelText(6, action, 8);
            break;
        case 4:
            longestText = 8;
            theText = GetKernelText(4, action, 8);
            break;
        case 20:
            longestText = 9;
            theText = GetKernelText(3, action, 8);
            break;
        case 13:
            longestText = 9;
            theText = GetKernelText(2, action, 8);
            break;
        case 32:
            longestText = 9;
            theText = GetKernelText(9, action, 8);
            break;
        case 7:
            WriteThrownGilText(action);
            theText = (GameText *)&thrownGilText[0];
            break;
        case 8:
            theText = GetKernelText(4, action, 8);
            break;
        default:
            longestText = 4;
            theText = GetKernelText(0, 0, 8);
        }
        break;
    case 25:
        theText = battleTopText;
        longestText = 26;
    }
    if (isLowResolution != 1) {
        count = 0;
        myTextStart = theText;
        theTextX = 0;
        for (indexValue = 0; indexValue < 256; indexValue++) {
            if (theText->letter == 255) {
                break;
            }
            if (theText->letter == 250) {
                (*(int *)&theText)++;
                theTextX += (letterWidths[theText->letter + 231] >> 5) * 2;
                theTextX += (letterWidths[theText->letter + 231] & 0x1f) * 2;
                count++;
            } else if (theText->letter == 251) {
                (*(int *)&theText)++;
                theTextX += (letterWidths[theText->letter + 441] >> 5) * 2;
                theTextX += (letterWidths[theText->letter + 441] & 0x1f) * 2;
                count++;
            } else if (theText->letter == 252) {
                (*(int *)&theText)++;
                theTextX += (letterWidths[theText->letter + 672] >> 5) * 2;
                theTextX += (letterWidths[theText->letter + 672] & 0x1f) * 2;
                count++;
            } else if (theText->letter == 248) {
                isCoveredNow = 1;
                (*(int *)&theText)++;
            } else {
                theTextX += (letterWidths[theText->letter] >> 5) * 2;
                theTextX += (letterWidths[theText->letter] & 0x1f) * 2;
                count++;
            }
            (*(int *)&theText)++;
        }
        theText = myTextStart;
        theTextX = *(s16 *)((char *)battleWindows + window * 152 + 4) / 2 - theTextX / 2;
        myPenY = 12;
        for (indexValue = 0; indexValue < 256; indexValue++) {
            if (theText->letter == 255) {
                break;
            }
            switch ((u32)theText->letter) {
            case 250:
                (*(int *)&theText)++;
                oneLetterX = theText->letter % 21 * 12;
                curLetterY = theText->letter / 21 * 12 + 132;
                theTextX += (letterWidths[theText->letter + 231] >> 5) * 2;
                ownLetterWidth = (letterWidths[theText->letter + 231] & 0x1f) * 2;
                break;
            case 251:
                (*(int *)&theText)++;
                oneLetterX = theText->letter % 21 * 12;
                curLetterY = theText->letter / 21 * 12;
                theTextX += (letterWidths[theText->letter + 441] >> 5) * 2;
                ownLetterWidth = (letterWidths[theText->letter + 441] & 0x1f) * 2;
                break;
            case 252:
                (*(int *)&theText)++;
                oneLetterX = theText->letter % 21 * 12;
                curLetterY = theText->letter / 21 * 12 + 132;
                theTextX += (letterWidths[theText->letter + 672] >> 5) * 2;
                ownLetterWidth = (letterWidths[theText->letter + 672] & 0x1f) * 2;
                break;
            case 248:
                theText++;
                continue;
            default:
                letterCode = theText->letter;
                if (letterCode == 210 || letterCode == 211) {
                    letterCode -= 78;
                }
                oneLetterX = letterCode % 21 * 24;
                curLetterY = letterCode / 21 * 24;
                if (oneLetterX > 240) {
                    pictureX = oneLetterX - 256;
                    cellWidth = 24.0f;
                    drawnWidthUsed = 24;
                    myFontList = battleResources->letterPictureB;
                } else {
                    if (oneLetterX == 240) {
                        pictureX = oneLetterX;
                        cellWidth = 16.0f;
                        drawnWidthUsed = 16;
                    } else {
                        pictureX = oneLetterX;
                        cellWidth = 24.0f;
                        drawnWidthUsed = 24;
                    }
                    myFontList = battleResources->letterPictureA;
                }
                theTextX += (letterWidths[theText->letter] >> 5) * 2;
                ownLetterWidth = (letterWidths[theText->letter] & 0x1f) * 2;
            }
            if (IsMenuDrawing() && (!battlePaused && ReserveSpritePrimitives(1, myFontList))) {
                onePictureU = (float)pictureX / 256.0f;
                pictureVNow = (float)curLetterY / 256.0f;
                widthU = cellWidth / 256.0f;
                thisSizeV = 0.09375f;
                upperLeftLetter = myFontList->currentVertices;
                upperLeftLetter->x = (float)oneWindowX + (float)theTextX;
                upperLeftLetter->y = (float)oneWindowY + (float)myPenY;
                upperLeftLetter->z = 0;
                upperLeftLetter->rhw = 0x3f800000;
                upperLeftLetter->colour = -0x7f000001;
                upperLeftLetter->specular = -0x1000000;
                upperLeftLetter->u = *(int *)&onePictureU;
                upperLeftLetter->v = *(int *)&pictureVNow;
                oneBottomLeftLetter = myFontList->currentVertices + 1;
                oneBottomLeftLetter->x = (float)oneWindowX + (float)theTextX;
                oneBottomLeftLetter->y = (float)oneWindowY + (float)myPenY + 24.0f;
                oneBottomLeftLetter->z = 0;
                oneBottomLeftLetter->rhw = 0x3f800000;
                oneBottomLeftLetter->colour = -0x7f000001;
                oneBottomLeftLetter->specular = -0x1000000;
                oneBottomLeftLetter->u = *(int *)&onePictureU;
                *(float *)&oneBottomLeftLetter->v = pictureVNow + thisSizeV;
                topRightLetterKept = myFontList->currentVertices + 2;
                topRightLetterKept->x = (float)oneWindowX + (float)theTextX + (float)drawnWidthUsed;
                topRightLetterKept->y = (float)oneWindowY + (float)myPenY;
                topRightLetterKept->z = 0;
                topRightLetterKept->rhw = 0x3f800000;
                topRightLetterKept->colour = -0x7f000001;
                topRightLetterKept->specular = -0x1000000;
                *(float *)&topRightLetterKept->u = onePictureU + widthU;
                topRightLetterKept->v = *(int *)&pictureVNow;
                lowerRightLetter = myFontList->currentVertices + 3;
                lowerRightLetter->x = (float)oneWindowX + (float)theTextX + (float)drawnWidthUsed;
                lowerRightLetter->y = (float)oneWindowY + (float)myPenY + 24.0f;
                lowerRightLetter->z = 0;
                lowerRightLetter->rhw = 0x3f800000;
                lowerRightLetter->colour = -0x7f000001;
                lowerRightLetter->specular = -0x1000000;
                *(float *)&lowerRightLetter->u = onePictureU + widthU;
                *(float *)&lowerRightLetter->v = pictureVNow + thisSizeV;
                *myFontList->currentPalette = (*(int *)&theTextColour & 0xff) * 2;
                myFontList->lastPalette = theTextColour * 2;
            }
            (*(int *)&theText)++;
            theTextX += ownLetterWidth;
        }
    } else {
        theLetterCountLow = 0;
        myTextStart = theText;
        theTextX = 0;
        for (indexValue = 0; indexValue < 256; indexValue++) {
            if (theText->letter == 255) {
                break;
            }
            if (theText->letter == 250) {
                (*(int *)&theText)++;
                theTextX += letterWidths[theText->letter + 231] >> 5;
                theTextX += letterWidths[theText->letter + 231] & 0x1f;
                theLetterCountLow++;
            } else if (theText->letter == 251) {
                (*(int *)&theText)++;
                theTextX += letterWidths[theText->letter + 441] >> 5;
                theTextX += letterWidths[theText->letter + 441] & 0x1f;
                theLetterCountLow++;
            } else if (theText->letter == 252) {
                (*(int *)&theText)++;
                theTextX += letterWidths[theText->letter + 672] >> 5;
                theTextX += letterWidths[theText->letter + 672] & 0x1f;
                theLetterCountLow++;
            } else if (theText->letter == 248) {
                isCoveredNow = 1;
                (*(int *)&theText)++;
            } else {
                theTextX += letterWidths[theText->letter] >> 5;
                theTextX += letterWidths[theText->letter] & 0x1f;
                theLetterCountLow++;
            }
            (*(int *)&theText)++;
        }
        theText = myTextStart;
        theTextX = *(s16 *)((char *)battleWindows + window * 152 + 4) / 2 - theTextX / 2;
        myPenY = 6;
        for (indexValue = 0; indexValue < 256; indexValue++) {
            if (theText->letter == 255) {
                break;
            }
            switch ((u32)theText->letter) {
            case 250:
                (*(int *)&theText)++;
                oneLetterX = theText->letter % 21 * 12;
                curLetterY = theText->letter / 21 * 12 + 132;
                theTextX += letterWidths[theText->letter + 231] >> 5;
                ownLetterWidth = letterWidths[theText->letter + 231] & 0x1f;
                break;
            case 251:
                (*(int *)&theText)++;
                oneLetterX = theText->letter % 21 * 12;
                curLetterY = theText->letter / 21 * 12;
                theTextX += letterWidths[theText->letter + 441] >> 5;
                ownLetterWidth = letterWidths[theText->letter + 441] & 0x1f;
                break;
            case 252:
                (*(int *)&theText)++;
                oneLetterX = theText->letter % 21 * 12;
                curLetterY = theText->letter / 21 * 12 + 132;
                theTextX += letterWidths[theText->letter + 672] >> 5;
                ownLetterWidth = letterWidths[theText->letter + 672] & 0x1f;
                break;
            case 248:
                theText++;
                continue;
            default:
                oneLetterX = theText->letter % 21 * 12;
                curLetterY = theText->letter / 21 * 12;
                theTextX += letterWidths[theText->letter] >> 5;
                ownLetterWidth = letterWidths[theText->letter] & 0x1f;
            }
            if (IsMenuDrawing() && (!battlePaused && ReserveSpritePrimitives(1, battleResources->letterPictureA))) {
                onePictureU = (float)oneLetterX * 0.00390625f;
                pictureVNow = (float)curLetterY * 0.00390625f;
                thisSizeV = 0.046875f;
                widthU = thisSizeV;
                ownSmallLetterUpperLeft = battleResources->letterPictureA->currentVertices;
                ownSmallLetterUpperLeft->x = (float)oneWindowX + (float)theTextX + (float)originXHeld;
                ownSmallLetterUpperLeft->y = (float)oneWindowY + (float)myPenY + (float)theOriginY;
                ownSmallLetterUpperLeft->z = 0;
                ownSmallLetterUpperLeft->rhw = 0x3f800000;
                ownSmallLetterUpperLeft->colour = -0x7f000001;
                ownSmallLetterUpperLeft->specular = -0x1000000;
                ownSmallLetterUpperLeft->u = *(int *)&onePictureU;
                ownSmallLetterUpperLeft->v = *(int *)&pictureVNow;
                lowerLeftSmallLetter = battleResources->letterPictureA->currentVertices + 1;
                lowerLeftSmallLetter->x = (float)oneWindowX + (float)theTextX + (float)originXHeld;
                lowerLeftSmallLetter->y = (float)oneWindowY + (float)myPenY + 12.0f + (float)theOriginY;
                lowerLeftSmallLetter->z = 0;
                lowerLeftSmallLetter->rhw = 0x3f800000;
                lowerLeftSmallLetter->colour = -0x7f000001;
                lowerLeftSmallLetter->specular = -0x1000000;
                lowerLeftSmallLetter->u = *(int *)&onePictureU;
                *(float *)&lowerLeftSmallLetter->v = pictureVNow + thisSizeV;
                smallLetterUpperRight = battleResources->letterPictureA->currentVertices + 2;
                smallLetterUpperRight->x = (float)oneWindowX + (float)theTextX + 12.0f + (float)originXHeld;
                smallLetterUpperRight->y = (float)oneWindowY + (float)myPenY + (float)theOriginY;
                smallLetterUpperRight->z = 0;
                smallLetterUpperRight->rhw = 0x3f800000;
                smallLetterUpperRight->colour = -0x7f000001;
                smallLetterUpperRight->specular = -0x1000000;
                *(float *)&smallLetterUpperRight->u = onePictureU + widthU;
                smallLetterUpperRight->v = *(int *)&pictureVNow;
                thisBottomRightSmallLetter = battleResources->letterPictureA->currentVertices + 3;
                thisBottomRightSmallLetter->x = (float)oneWindowX + (float)theTextX + 12.0f + (float)originXHeld;
                thisBottomRightSmallLetter->y = (float)oneWindowY + (float)myPenY + 12.0f + (float)theOriginY;
                thisBottomRightSmallLetter->z = 0;
                thisBottomRightSmallLetter->rhw = 0x3f800000;
                thisBottomRightSmallLetter->colour = -0x7f000001;
                thisBottomRightSmallLetter->specular = -0x1000000;
                *(float *)&thisBottomRightSmallLetter->u = onePictureU + widthU;
                *(float *)&thisBottomRightSmallLetter->v = pictureVNow + thisSizeV;
                *battleResources->letterPictureA->currentPalette = (*(int *)&theTextColour & 0xff) * 2;
                battleResources->letterPictureA->lastPalette = theTextColour * 2;
            }
            (*(int *)&theText)++;
            theTextX += ownLetterWidth;
        }
    }
    windowWidthNow = *(s16 *)((char *)battleWindows + window * 152 + 4);
    windowHeight = *(s16 *)((char *)battleWindows + window * 152 + 6);
    depthUsed = 0x3c257a78;
    if (isLowResolution != 1) {
        if (IsMenuDrawing() && (!battlePaused && ReserveSpritePrimitives(8, battleResources->windowPictureC))) {
            thisSizeV = 0.03125f;
            widthU = thisSizeV;
            onePictureU = 0.0f;
            pictureVNow = 0.8125f;
            cornerACorner = battleResources->windowPictureC->currentVertices;
            cornerACorner->x = (float)oneWindowX;
            cornerACorner->y = (float)oneWindowY;
            cornerACorner->z = depthUsed;
            cornerACorner->rhw = 0x3f800000;
            cornerACorner->colour = -0x7f000001;
            cornerACorner->specular = -0x1000000;
            cornerACorner->u = *(int *)&onePictureU;
            cornerACorner->v = *(int *)&pictureVNow;
            bottomLeftCornerAHeld = battleResources->windowPictureC->currentVertices + 1;
            bottomLeftCornerAHeld->x = (float)oneWindowX;
            bottomLeftCornerAHeld->y = (float)oneWindowY + 8.0f;
            bottomLeftCornerAHeld->z = depthUsed;
            bottomLeftCornerAHeld->rhw = 0x3f800000;
            bottomLeftCornerAHeld->colour = -0x7f000001;
            bottomLeftCornerAHeld->specular = -0x1000000;
            bottomLeftCornerAHeld->u = *(int *)&onePictureU;
            *(float *)&bottomLeftCornerAHeld->v = pictureVNow + thisSizeV;
            cornerAUpperRight = battleResources->windowPictureC->currentVertices + 2;
            cornerAUpperRight->x = (float)oneWindowX + 8.0f;
            cornerAUpperRight->y = (float)oneWindowY;
            cornerAUpperRight->z = depthUsed;
            cornerAUpperRight->rhw = 0x3f800000;
            cornerAUpperRight->colour = -0x7f000001;
            cornerAUpperRight->specular = -0x1000000;
            *(float *)&cornerAUpperRight->u = onePictureU + widthU;
            cornerAUpperRight->v = *(int *)&pictureVNow;
            cornerALowerRight = battleResources->windowPictureC->currentVertices + 3;
            cornerALowerRight->x = (float)oneWindowX + 8.0f;
            cornerALowerRight->y = (float)oneWindowY + 8.0f;
            cornerALowerRight->z = depthUsed;
            cornerALowerRight->rhw = 0x3f800000;
            cornerALowerRight->colour = -0x7f000001;
            cornerALowerRight->specular = -0x1000000;
            *(float *)&cornerALowerRight->u = onePictureU + widthU;
            *(float *)&cornerALowerRight->v = pictureVNow + thisSizeV;
            *battleResources->windowPictureC->currentPalette = 0;
            battleResources->windowPictureC->lastPalette = 0;
            *(int *)((char *)battleResources->windowPictureC + 112) += battleResources->windowPictureC->vertexBytes;
            battleResources->windowPictureC->currentPalette++;
            onePictureU = 0.09375f;
            cornerBCorner = battleResources->windowPictureC->currentVertices;
            cornerBCorner->x = (float)oneWindowX + (float)windowWidthNow - 8.0f;
            cornerBCorner->y = (float)oneWindowY;
            cornerBCorner->z = depthUsed;
            cornerBCorner->rhw = 0x3f800000;
            cornerBCorner->colour = -0x7f000001;
            cornerBCorner->specular = -0x1000000;
            cornerBCorner->u = *(int *)&onePictureU;
            cornerBCorner->v = *(int *)&pictureVNow;
            curCornerBLowerLeft = battleResources->windowPictureC->currentVertices + 1;
            curCornerBLowerLeft->x = (float)oneWindowX + (float)windowWidthNow - 8.0f;
            curCornerBLowerLeft->y = (float)oneWindowY + 8.0f;
            curCornerBLowerLeft->z = depthUsed;
            curCornerBLowerLeft->rhw = 0x3f800000;
            curCornerBLowerLeft->colour = -0x7f000001;
            curCornerBLowerLeft->specular = -0x1000000;
            curCornerBLowerLeft->u = *(int *)&onePictureU;
            *(float *)&curCornerBLowerLeft->v = pictureVNow + thisSizeV;
            thisCornerBUpperRight = battleResources->windowPictureC->currentVertices + 2;
            thisCornerBUpperRight->x = (float)oneWindowX + (float)windowWidthNow - 8.0f + 8.0f;
            thisCornerBUpperRight->y = (float)oneWindowY;
            thisCornerBUpperRight->z = depthUsed;
            thisCornerBUpperRight->rhw = 0x3f800000;
            thisCornerBUpperRight->colour = -0x7f000001;
            thisCornerBUpperRight->specular = -0x1000000;
            *(float *)&thisCornerBUpperRight->u = onePictureU + widthU;
            thisCornerBUpperRight->v = *(int *)&pictureVNow;
            oneBottomRightCornerB = battleResources->windowPictureC->currentVertices + 3;
            oneBottomRightCornerB->x = (float)oneWindowX + (float)windowWidthNow - 8.0f + 8.0f;
            oneBottomRightCornerB->y = (float)oneWindowY + 8.0f;
            oneBottomRightCornerB->z = depthUsed;
            oneBottomRightCornerB->rhw = 0x3f800000;
            oneBottomRightCornerB->colour = -0x7f000001;
            oneBottomRightCornerB->specular = -0x1000000;
            *(float *)&oneBottomRightCornerB->u = onePictureU + widthU;
            *(float *)&oneBottomRightCornerB->v = pictureVNow + thisSizeV;
            *battleResources->windowPictureC->currentPalette = 0;
            battleResources->windowPictureC->lastPalette = 0;
            *(int *)((char *)battleResources->windowPictureC + 112) += battleResources->windowPictureC->vertexBytes;
            battleResources->windowPictureC->currentPalette++;
            onePictureU = 0.125f;
            pictureVNow = 0.78125f;
            myCornerCUpperLeft = battleResources->windowPictureC->currentVertices;
            myCornerCUpperLeft->x = (float)oneWindowX;
            myCornerCUpperLeft->y = (float)oneWindowY + (float)windowHeight - 8.0f;
            myCornerCUpperLeft->z = depthUsed;
            myCornerCUpperLeft->rhw = 0x3f800000;
            myCornerCUpperLeft->colour = -0x7f000001;
            myCornerCUpperLeft->specular = -0x1000000;
            myCornerCUpperLeft->u = *(int *)&onePictureU;
            myCornerCUpperLeft->v = *(int *)&pictureVNow;
            bottomLeftCornerC = battleResources->windowPictureC->currentVertices + 1;
            bottomLeftCornerC->x = (float)oneWindowX;
            bottomLeftCornerC->y = (float)oneWindowY + (float)windowHeight - 8.0f + 8.0f;
            bottomLeftCornerC->z = depthUsed;
            bottomLeftCornerC->rhw = 0x3f800000;
            bottomLeftCornerC->colour = -0x7f000001;
            bottomLeftCornerC->specular = -0x1000000;
            bottomLeftCornerC->u = *(int *)&onePictureU;
            *(float *)&bottomLeftCornerC->v = pictureVNow + thisSizeV;
            theCornerCUpperRight = battleResources->windowPictureC->currentVertices + 2;
            theCornerCUpperRight->x = (float)oneWindowX + 8.0f;
            theCornerCUpperRight->y = (float)oneWindowY + (float)windowHeight - 8.0f;
            theCornerCUpperRight->z = depthUsed;
            theCornerCUpperRight->rhw = 0x3f800000;
            theCornerCUpperRight->colour = -0x7f000001;
            theCornerCUpperRight->specular = -0x1000000;
            *(float *)&theCornerCUpperRight->u = onePictureU + widthU;
            theCornerCUpperRight->v = *(int *)&pictureVNow;
            bottomRightCornerCKept = battleResources->windowPictureC->currentVertices + 3;
            bottomRightCornerCKept->x = (float)oneWindowX + 8.0f;
            bottomRightCornerCKept->y = (float)oneWindowY + (float)windowHeight - 8.0f + 8.0f;
            bottomRightCornerCKept->z = depthUsed;
            bottomRightCornerCKept->rhw = 0x3f800000;
            bottomRightCornerCKept->colour = -0x7f000001;
            bottomRightCornerCKept->specular = -0x1000000;
            *(float *)&bottomRightCornerCKept->u = onePictureU + widthU;
            *(float *)&bottomRightCornerCKept->v = pictureVNow + thisSizeV;
            *battleResources->windowPictureC->currentPalette = 0;
            battleResources->windowPictureC->lastPalette = 0;
            *(int *)((char *)battleResources->windowPictureC + 112) += battleResources->windowPictureC->vertexBytes;
            battleResources->windowPictureC->currentPalette++;
            onePictureU = 0.21875f;
            cornerDCorner = battleResources->windowPictureC->currentVertices;
            cornerDCorner->x = (float)oneWindowX + (float)windowWidthNow - 8.0f;
            cornerDCorner->y = (float)oneWindowY + (float)windowHeight - 8.0f;
            cornerDCorner->z = depthUsed;
            cornerDCorner->rhw = 0x3f800000;
            cornerDCorner->colour = -0x7f000001;
            cornerDCorner->specular = -0x1000000;
            cornerDCorner->u = *(int *)&onePictureU;
            cornerDCorner->v = *(int *)&pictureVNow;
            cornerDLowerLeft = battleResources->windowPictureC->currentVertices + 1;
            cornerDLowerLeft->x = (float)oneWindowX + (float)windowWidthNow - 8.0f;
            cornerDLowerLeft->y = (float)oneWindowY + (float)windowHeight - 8.0f + 8.0f;
            cornerDLowerLeft->z = depthUsed;
            cornerDLowerLeft->rhw = 0x3f800000;
            cornerDLowerLeft->colour = -0x7f000001;
            cornerDLowerLeft->specular = -0x1000000;
            cornerDLowerLeft->u = *(int *)&onePictureU;
            *(float *)&cornerDLowerLeft->v = pictureVNow + thisSizeV;
            thisCornerDUpperRight = battleResources->windowPictureC->currentVertices + 2;
            thisCornerDUpperRight->x = (float)oneWindowX + (float)windowWidthNow - 8.0f + 8.0f;
            thisCornerDUpperRight->y = (float)oneWindowY + (float)windowHeight - 8.0f;
            thisCornerDUpperRight->z = depthUsed;
            thisCornerDUpperRight->rhw = 0x3f800000;
            thisCornerDUpperRight->colour = -0x7f000001;
            thisCornerDUpperRight->specular = -0x1000000;
            *(float *)&thisCornerDUpperRight->u = onePictureU + widthU;
            thisCornerDUpperRight->v = *(int *)&pictureVNow;
            myCornerDCorner = battleResources->windowPictureC->currentVertices + 3;
            myCornerDCorner->x = (float)oneWindowX + (float)windowWidthNow - 8.0f + 8.0f;
            myCornerDCorner->y = (float)oneWindowY + (float)windowHeight - 8.0f + 8.0f;
            myCornerDCorner->z = depthUsed;
            myCornerDCorner->rhw = 0x3f800000;
            myCornerDCorner->colour = -0x7f000001;
            myCornerDCorner->specular = -0x1000000;
            *(float *)&myCornerDCorner->u = onePictureU + widthU;
            *(float *)&myCornerDCorner->v = pictureVNow + thisSizeV;
            *battleResources->windowPictureC->currentPalette = 0;
            battleResources->windowPictureC->lastPalette = 0;
            *(int *)((char *)battleResources->windowPictureC + 112) += battleResources->windowPictureC->vertexBytes;
            battleResources->windowPictureC->currentPalette++;
            onePictureU = 0.0f;
            pictureVNow = 0.75f;
            widthU = 0.0625f;
            thisSizeV = 0.03125f;
            theTopEdgeUpperLeft = battleResources->windowPictureC->currentVertices;
            theTopEdgeUpperLeft->x = (float)oneWindowX + 8.0f;
            theTopEdgeUpperLeft->y = (float)oneWindowY;
            theTopEdgeUpperLeft->z = depthUsed;
            theTopEdgeUpperLeft->rhw = 0x3f800000;
            theTopEdgeUpperLeft->colour = -0x7f000001;
            theTopEdgeUpperLeft->specular = -0x1000000;
            theTopEdgeUpperLeft->u = *(int *)&onePictureU;
            theTopEdgeUpperLeft->v = *(int *)&pictureVNow;
            lowerLeftTopEdge = battleResources->windowPictureC->currentVertices + 1;
            lowerLeftTopEdge->x = (float)oneWindowX + 8.0f;
            lowerLeftTopEdge->y = (float)oneWindowY + 8.0f;
            lowerLeftTopEdge->z = depthUsed;
            lowerLeftTopEdge->rhw = 0x3f800000;
            lowerLeftTopEdge->colour = -0x7f000001;
            lowerLeftTopEdge->specular = -0x1000000;
            lowerLeftTopEdge->u = *(int *)&onePictureU;
            *(float *)&lowerLeftTopEdge->v = pictureVNow + thisSizeV;
            topRightTopEdge = battleResources->windowPictureC->currentVertices + 2;
            topRightTopEdge->x = (float)oneWindowX + 8.0f + (float)windowWidthNow - 16.0f;
            topRightTopEdge->y = (float)oneWindowY;
            topRightTopEdge->z = depthUsed;
            topRightTopEdge->rhw = 0x3f800000;
            topRightTopEdge->colour = -0x7f000001;
            topRightTopEdge->specular = -0x1000000;
            *(float *)&topRightTopEdge->u = onePictureU + widthU;
            topRightTopEdge->v = *(int *)&pictureVNow;
            theTopEdgeLowerRight = battleResources->windowPictureC->currentVertices + 3;
            theTopEdgeLowerRight->x = (float)oneWindowX + 8.0f + (float)windowWidthNow - 16.0f;
            theTopEdgeLowerRight->y = (float)oneWindowY + 8.0f;
            theTopEdgeLowerRight->z = depthUsed;
            theTopEdgeLowerRight->rhw = 0x3f800000;
            theTopEdgeLowerRight->colour = -0x7f000001;
            theTopEdgeLowerRight->specular = -0x1000000;
            *(float *)&theTopEdgeLowerRight->u = onePictureU + widthU;
            *(float *)&theTopEdgeLowerRight->v = pictureVNow + thisSizeV;
            *battleResources->windowPictureC->currentPalette = 0;
            battleResources->windowPictureC->lastPalette = 0;
            *(int *)((char *)battleResources->windowPictureC + 112) += battleResources->windowPictureC->vertexBytes;
            battleResources->windowPictureC->currentPalette++;
            onePictureU = 0.125f;
            pictureVNow = 0.84375f;
            bottomEdgeUpperLeftPtr = battleResources->windowPictureC->currentVertices;
            bottomEdgeUpperLeftPtr->x = (float)oneWindowX + 8.0f;
            bottomEdgeUpperLeftPtr->y = (float)oneWindowY + (float)windowHeight - 8.0f;
            bottomEdgeUpperLeftPtr->z = depthUsed;
            bottomEdgeUpperLeftPtr->rhw = 0x3f800000;
            bottomEdgeUpperLeftPtr->colour = -0x7f000001;
            bottomEdgeUpperLeftPtr->specular = -0x1000000;
            bottomEdgeUpperLeftPtr->u = *(int *)&onePictureU;
            bottomEdgeUpperLeftPtr->v = *(int *)&pictureVNow;
            myBottomEdgeLowerLeft = battleResources->windowPictureC->currentVertices + 1;
            myBottomEdgeLowerLeft->x = (float)oneWindowX + 8.0f;
            myBottomEdgeLowerLeft->y = (float)oneWindowY + (float)windowHeight - 8.0f + 8.0f;
            myBottomEdgeLowerLeft->z = depthUsed;
            myBottomEdgeLowerLeft->rhw = 0x3f800000;
            myBottomEdgeLowerLeft->colour = -0x7f000001;
            myBottomEdgeLowerLeft->specular = -0x1000000;
            myBottomEdgeLowerLeft->u = *(int *)&onePictureU;
            *(float *)&myBottomEdgeLowerLeft->v = pictureVNow + thisSizeV;
            myBottomEdgeUpperRight = battleResources->windowPictureC->currentVertices + 2;
            myBottomEdgeUpperRight->x = (float)oneWindowX + 8.0f + (float)windowWidthNow - 16.0f;
            myBottomEdgeUpperRight->y = (float)oneWindowY + (float)windowHeight - 8.0f;
            myBottomEdgeUpperRight->z = depthUsed;
            myBottomEdgeUpperRight->rhw = 0x3f800000;
            myBottomEdgeUpperRight->colour = -0x7f000001;
            myBottomEdgeUpperRight->specular = -0x1000000;
            *(float *)&myBottomEdgeUpperRight->u = onePictureU + widthU;
            myBottomEdgeUpperRight->v = *(int *)&pictureVNow;
            oneBottomEdgeLowerRight = battleResources->windowPictureC->currentVertices + 3;
            oneBottomEdgeLowerRight->x = (float)oneWindowX + 8.0f + (float)windowWidthNow - 16.0f;
            oneBottomEdgeLowerRight->y = (float)oneWindowY + (float)windowHeight - 8.0f + 8.0f;
            oneBottomEdgeLowerRight->z = depthUsed;
            oneBottomEdgeLowerRight->rhw = 0x3f800000;
            oneBottomEdgeLowerRight->colour = -0x7f000001;
            oneBottomEdgeLowerRight->specular = -0x1000000;
            *(float *)&oneBottomEdgeLowerRight->u = onePictureU + widthU;
            *(float *)&oneBottomEdgeLowerRight->v = pictureVNow + thisSizeV;
            *battleResources->windowPictureC->currentPalette = 0;
            battleResources->windowPictureC->lastPalette = 0;
            *(int *)((char *)battleResources->windowPictureC + 112) += battleResources->windowPictureC->vertexBytes;
            battleResources->windowPictureC->currentPalette++;
            onePictureU = 0.21875f;
            pictureVNow = 0.875f;
            widthU = 0.03125f;
            thisSizeV = 0.0625f;
            theRightEdgeUpperLeft = battleResources->windowPictureC->currentVertices;
            theRightEdgeUpperLeft->x = (float)oneWindowX + (float)windowWidthNow - 8.0f;
            theRightEdgeUpperLeft->y = (float)oneWindowY + 8.0f;
            theRightEdgeUpperLeft->z = depthUsed;
            theRightEdgeUpperLeft->rhw = 0x3f800000;
            theRightEdgeUpperLeft->colour = -0x7f000001;
            theRightEdgeUpperLeft->specular = -0x1000000;
            theRightEdgeUpperLeft->u = *(int *)&onePictureU;
            theRightEdgeUpperLeft->v = *(int *)&pictureVNow;
            bottomLeftRightEdge = battleResources->windowPictureC->currentVertices + 1;
            bottomLeftRightEdge->x = (float)oneWindowX + (float)windowWidthNow - 8.0f;
            bottomLeftRightEdge->y = (float)oneWindowY + 8.0f + (float)windowHeight - 16.0f;
            bottomLeftRightEdge->z = depthUsed;
            bottomLeftRightEdge->rhw = 0x3f800000;
            bottomLeftRightEdge->colour = -0x7f000001;
            bottomLeftRightEdge->specular = -0x1000000;
            bottomLeftRightEdge->u = *(int *)&onePictureU;
            *(float *)&bottomLeftRightEdge->v = pictureVNow + thisSizeV;
            rightEdgeUpperRightPointer = battleResources->windowPictureC->currentVertices + 2;
            rightEdgeUpperRightPointer->x = (float)oneWindowX + (float)windowWidthNow - 8.0f + 8.0f;
            rightEdgeUpperRightPointer->y = (float)oneWindowY + 8.0f;
            rightEdgeUpperRightPointer->z = depthUsed;
            rightEdgeUpperRightPointer->rhw = 0x3f800000;
            rightEdgeUpperRightPointer->colour = -0x7f000001;
            rightEdgeUpperRightPointer->specular = -0x1000000;
            *(float *)&rightEdgeUpperRightPointer->u = onePictureU + widthU;
            rightEdgeUpperRightPointer->v = *(int *)&pictureVNow;
            curRightEdgeLowerRight = battleResources->windowPictureC->currentVertices + 3;
            curRightEdgeLowerRight->x = (float)oneWindowX + (float)windowWidthNow - 8.0f + 8.0f;
            curRightEdgeLowerRight->y = (float)oneWindowY + 8.0f + (float)windowHeight - 16.0f;
            curRightEdgeLowerRight->z = depthUsed;
            curRightEdgeLowerRight->rhw = 0x3f800000;
            curRightEdgeLowerRight->colour = -0x7f000001;
            curRightEdgeLowerRight->specular = -0x1000000;
            *(float *)&curRightEdgeLowerRight->u = onePictureU + widthU;
            *(float *)&curRightEdgeLowerRight->v = pictureVNow + thisSizeV;
            *battleResources->windowPictureC->currentPalette = 0;
            battleResources->windowPictureC->lastPalette = 0;
            *(int *)((char *)battleResources->windowPictureC + 112) += battleResources->windowPictureC->vertexBytes;
            battleResources->windowPictureC->currentPalette++;
            onePictureU = 0.0f;
            pictureVNow = 0.875f;
            leftEdgeCorner = battleResources->windowPictureC->currentVertices;
            leftEdgeCorner->x = (float)oneWindowX;
            leftEdgeCorner->y = (float)oneWindowY + 8.0f;
            leftEdgeCorner->z = depthUsed;
            leftEdgeCorner->rhw = 0x3f800000;
            leftEdgeCorner->colour = -0x7f000001;
            leftEdgeCorner->specular = -0x1000000;
            leftEdgeCorner->u = *(int *)&onePictureU;
            leftEdgeCorner->v = *(int *)&pictureVNow;
            leftEdgeLowerLeftHere = battleResources->windowPictureC->currentVertices + 1;
            leftEdgeLowerLeftHere->x = (float)oneWindowX;
            leftEdgeLowerLeftHere->y = (float)oneWindowY + 8.0f + (float)windowHeight - 16.0f;
            leftEdgeLowerLeftHere->z = depthUsed;
            leftEdgeLowerLeftHere->rhw = 0x3f800000;
            leftEdgeLowerLeftHere->colour = -0x7f000001;
            leftEdgeLowerLeftHere->specular = -0x1000000;
            leftEdgeLowerLeftHere->u = *(int *)&onePictureU;
            *(float *)&leftEdgeLowerLeftHere->v = pictureVNow + thisSizeV;
            theLeftEdgeUpperRight = battleResources->windowPictureC->currentVertices + 2;
            theLeftEdgeUpperRight->x = (float)oneWindowX + 8.0f;
            theLeftEdgeUpperRight->y = (float)oneWindowY + 8.0f;
            theLeftEdgeUpperRight->z = depthUsed;
            theLeftEdgeUpperRight->rhw = 0x3f800000;
            theLeftEdgeUpperRight->colour = -0x7f000001;
            theLeftEdgeUpperRight->specular = -0x1000000;
            *(float *)&theLeftEdgeUpperRight->u = onePictureU + widthU;
            theLeftEdgeUpperRight->v = *(int *)&pictureVNow;
            bottomRightLeftEdgePtr = battleResources->windowPictureC->currentVertices + 3;
            bottomRightLeftEdgePtr->x = (float)oneWindowX + 8.0f;
            bottomRightLeftEdgePtr->y = (float)oneWindowY + 8.0f + (float)windowHeight - 16.0f;
            bottomRightLeftEdgePtr->z = depthUsed;
            bottomRightLeftEdgePtr->rhw = 0x3f800000;
            bottomRightLeftEdgePtr->colour = -0x7f000001;
            bottomRightLeftEdgePtr->specular = -0x1000000;
            *(float *)&bottomRightLeftEdgePtr->u = onePictureU + widthU;
            *(float *)&bottomRightLeftEdgePtr->v = pictureVNow + thisSizeV;
            *battleResources->windowPictureC->currentPalette = 0;
            battleResources->windowPictureC->lastPalette = 0;
        }
        windowWidthNow = *(s16 *)((char *)battleWindows + window * 152 + 4) - 12;
        windowHeight = *(s16 *)((char *)battleWindows + window * 152 + 6) - 12;
        if (isCoveredNow && (IsMenuDrawing() && (!battlePaused && ReserveSpritePrimitives(1, battleResources->glowMenuFaces)))) {
            coverCorner = battleResources->glowMenuFaces->currentVertices;
            coverCorner->x = (float)oneWindowX + 6.0f;
            coverCorner->y = (float)oneWindowY + 6.0f;
            coverCorner->z = depthUsed;
            coverCorner->rhw = 0x3f800000;
            coverCorner->colour = -0x6f900000;
            coverCorner->specular = -0x1000000;
            bottomLeftCoverHeld = battleResources->glowMenuFaces->currentVertices + 1;
            bottomLeftCoverHeld->x = (float)oneWindowX + 6.0f;
            bottomLeftCoverHeld->y = (float)oneWindowY + 6.0f + (float)*(s16 *)((char *)battleWindows + window * 152 + 6) - 12.0f;
            bottomLeftCoverHeld->z = depthUsed;
            bottomLeftCoverHeld->rhw = 0x3f800000;
            bottomLeftCoverHeld->colour = -0x6f900000;
            bottomLeftCoverHeld->specular = -0x1000000;
            upperRightCover = battleResources->glowMenuFaces->currentVertices + 2;
            upperRightCover->x = (float)oneWindowX + 6.0f + (float)*(s16 *)((char *)battleWindows + window * 152 + 4) - 12.0f;
            upperRightCover->y = (float)oneWindowY + 6.0f;
            upperRightCover->z = depthUsed;
            upperRightCover->rhw = 0x3f800000;
            upperRightCover->colour = -0x6f900000;
            upperRightCover->specular = -0x1000000;
            theCoverLowerRight = battleResources->glowMenuFaces->currentVertices + 3;
            theCoverLowerRight->x = (float)oneWindowX + 6.0f + (float)*(s16 *)((char *)battleWindows + window * 152 + 4) - 12.0f;
            theCoverLowerRight->y = (float)oneWindowY + 6.0f + (float)*(s16 *)((char *)battleWindows + window * 152 + 6) - 12.0f;
            theCoverLowerRight->z = depthUsed;
            theCoverLowerRight->rhw = 0x3f800000;
            theCoverLowerRight->colour = -0x6f900000;
            theCoverLowerRight->specular = -0x1000000;
        }
        if (IsMenuDrawing() && (!battlePaused && ReserveSpritePrimitives(1, (DrawingList *)battleResources->plainMenuFaces))) {
            groundUpperLeftUsed = (ScreenVertex *)*(int *)((char *)battleResources->plainMenuFaces + 112);
            groundUpperLeftUsed->x = (float)oneWindowX + 6.0f;
            groundUpperLeftUsed->y = (float)oneWindowY + 6.0f;
            groundUpperLeftUsed->z = depthUsed;
            groundUpperLeftUsed->rhw = 0x3f800000;
            groundUpperLeftUsed->colour = windowColours[0];
            groundUpperLeftUsed->specular = -0x1000000;
            groundLowerLeftAt = (ScreenVertex *)(*(int *)((char *)battleResources->plainMenuFaces + 112) + 32);
            groundLowerLeftAt->x = (float)oneWindowX + 6.0f;
            groundLowerLeftAt->y = (float)oneWindowY + (float)windowHeight + 6.0f;
            groundLowerLeftAt->z = depthUsed;
            groundLowerLeftAt->rhw = 0x3f800000;
            groundLowerLeftAt->colour = windowColourLowerLeft;
            groundLowerLeftAt->specular = -0x1000000;
            groundUpperRight = (ScreenVertex *)(*(int *)((char *)battleResources->plainMenuFaces + 112) + 64);
            groundUpperRight->x = (float)oneWindowX + (float)windowWidthNow + 6.0f;
            groundUpperRight->y = (float)oneWindowY + 6.0f;
            groundUpperRight->z = depthUsed;
            groundUpperRight->rhw = 0x3f800000;
            groundUpperRight->colour = windowColourUpperRight;
            groundUpperRight->specular = -0x1000000;
            theGroundLowerRight = (ScreenVertex *)(*(int *)((char *)battleResources->plainMenuFaces + 112) + 96);
            theGroundLowerRight->x = (float)oneWindowX + (float)windowWidthNow + 6.0f;
            theGroundLowerRight->y = (float)oneWindowY + (float)windowHeight + 6.0f;
            theGroundLowerRight->z = depthUsed;
            theGroundLowerRight->rhw = 0x3f800000;
            theGroundLowerRight->colour = windowColourLowerRight;
            theGroundLowerRight->specular = -0x1000000;
        }
    } else {
        if (IsMenuDrawing() && (!battlePaused && ReserveSpritePrimitives(8, (DrawingList *)*(int *)((char *)battleResources + 44)))) {
            thisSizeV = 0.015625f;
            widthU = thisSizeV;
            onePictureU = 0.0f;
            pictureVNow = 0.90625f;
            curSmallCornerAUpperLeft = (ScreenVertex *)*(int *)((char *)*(int *)((char *)battleResources + 44) + 112);
            curSmallCornerAUpperLeft->x = (float)oneWindowX + (float)originXHeld;
            curSmallCornerAUpperLeft->y = (float)oneWindowY + (float)theOriginY;
            curSmallCornerAUpperLeft->z = depthUsed;
            curSmallCornerAUpperLeft->rhw = 0x3f800000;
            curSmallCornerAUpperLeft->colour = -0x7f000001;
            curSmallCornerAUpperLeft->specular = -0x1000000;
            curSmallCornerAUpperLeft->u = *(int *)&onePictureU;
            curSmallCornerAUpperLeft->v = *(int *)&pictureVNow;
            bottomLeftSmallCornerAKept = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 32);
            bottomLeftSmallCornerAKept->x = (float)oneWindowX + (float)originXHeld;
            bottomLeftSmallCornerAKept->y = (float)oneWindowY + 4.0f + (float)theOriginY;
            bottomLeftSmallCornerAKept->z = depthUsed;
            bottomLeftSmallCornerAKept->rhw = 0x3f800000;
            bottomLeftSmallCornerAKept->colour = -0x7f000001;
            bottomLeftSmallCornerAKept->specular = -0x1000000;
            bottomLeftSmallCornerAKept->u = *(int *)&onePictureU;
            *(float *)&bottomLeftSmallCornerAKept->v = pictureVNow + thisSizeV;
            myTopRightSmallCornerA = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 64);
            myTopRightSmallCornerA->x = (float)oneWindowX + 4.0f + (float)originXHeld;
            myTopRightSmallCornerA->y = (float)oneWindowY + (float)theOriginY;
            myTopRightSmallCornerA->z = depthUsed;
            myTopRightSmallCornerA->rhw = 0x3f800000;
            myTopRightSmallCornerA->colour = -0x7f000001;
            myTopRightSmallCornerA->specular = -0x1000000;
            *(float *)&myTopRightSmallCornerA->u = onePictureU + widthU;
            myTopRightSmallCornerA->v = *(int *)&pictureVNow;
            smallCornerALowerRight = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 96);
            smallCornerALowerRight->x = (float)oneWindowX + 4.0f + (float)originXHeld;
            smallCornerALowerRight->y = (float)oneWindowY + 4.0f + (float)theOriginY;
            smallCornerALowerRight->z = depthUsed;
            smallCornerALowerRight->rhw = 0x3f800000;
            smallCornerALowerRight->colour = -0x7f000001;
            smallCornerALowerRight->specular = -0x1000000;
            *(float *)&smallCornerALowerRight->u = onePictureU + widthU;
            *(float *)&smallCornerALowerRight->v = pictureVNow + thisSizeV;
            *(u8 *)*(int *)((char *)*(int *)((char *)battleResources + 44) + 120) = 0;
            *(int *)((char *)*(int *)((char *)battleResources + 44) + 124) = 0;
            *(int *)((char *)*(int *)((char *)battleResources + 44) + 112) += *(int *)((char *)*(int *)((char *)battleResources + 44) + 64);
            (*(int *)((char *)*(int *)((char *)battleResources + 44) + 120))++;
            onePictureU = 0.046875f;
            upperLeftSmallCornerBRef = (ScreenVertex *)*(int *)((char *)*(int *)((char *)battleResources + 44) + 112);
            upperLeftSmallCornerBRef->x = (float)oneWindowX + (float)windowWidthNow - 4.0f + (float)originXHeld;
            upperLeftSmallCornerBRef->y = (float)oneWindowY + (float)theOriginY;
            upperLeftSmallCornerBRef->z = depthUsed;
            upperLeftSmallCornerBRef->rhw = 0x3f800000;
            upperLeftSmallCornerBRef->colour = -0x7f000001;
            upperLeftSmallCornerBRef->specular = -0x1000000;
            upperLeftSmallCornerBRef->u = *(int *)&onePictureU;
            upperLeftSmallCornerBRef->v = *(int *)&pictureVNow;
            smallCornerBLowerLeftPtr = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 32);
            smallCornerBLowerLeftPtr->x = (float)oneWindowX + (float)windowWidthNow - 4.0f + (float)originXHeld;
            smallCornerBLowerLeftPtr->y = (float)oneWindowY + 4.0f + (float)theOriginY;
            smallCornerBLowerLeftPtr->z = depthUsed;
            smallCornerBLowerLeftPtr->rhw = 0x3f800000;
            smallCornerBLowerLeftPtr->colour = -0x7f000001;
            smallCornerBLowerLeftPtr->specular = -0x1000000;
            smallCornerBLowerLeftPtr->u = *(int *)&onePictureU;
            *(float *)&smallCornerBLowerLeftPtr->v = pictureVNow + thisSizeV;
            topRightSmallCornerB = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 64);
            topRightSmallCornerB->x = (float)oneWindowX + (float)windowWidthNow - 4.0f + 4.0f + (float)originXHeld;
            topRightSmallCornerB->y = (float)oneWindowY + (float)theOriginY;
            topRightSmallCornerB->z = depthUsed;
            topRightSmallCornerB->rhw = 0x3f800000;
            topRightSmallCornerB->colour = -0x7f000001;
            topRightSmallCornerB->specular = -0x1000000;
            *(float *)&topRightSmallCornerB->u = onePictureU + widthU;
            topRightSmallCornerB->v = *(int *)&pictureVNow;
            smallCornerBLowerRightPointer = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 96);
            smallCornerBLowerRightPointer->x = (float)oneWindowX + (float)windowWidthNow - 4.0f + 4.0f + (float)originXHeld;
            smallCornerBLowerRightPointer->y = (float)oneWindowY + 4.0f + (float)theOriginY;
            smallCornerBLowerRightPointer->z = depthUsed;
            smallCornerBLowerRightPointer->rhw = 0x3f800000;
            smallCornerBLowerRightPointer->colour = -0x7f000001;
            smallCornerBLowerRightPointer->specular = -0x1000000;
            *(float *)&smallCornerBLowerRightPointer->u = onePictureU + widthU;
            *(float *)&smallCornerBLowerRightPointer->v = pictureVNow + thisSizeV;
            *(u8 *)*(int *)((char *)*(int *)((char *)battleResources + 44) + 120) = 0;
            *(int *)((char *)*(int *)((char *)battleResources + 44) + 124) = 0;
            *(int *)((char *)*(int *)((char *)battleResources + 44) + 112) += *(int *)((char *)*(int *)((char *)battleResources + 44) + 64);
            (*(int *)((char *)*(int *)((char *)battleResources + 44) + 120))++;
            onePictureU = 0.0625f;
            pictureVNow = 0.890625f;
            upperLeftSmallCornerC = (ScreenVertex *)*(int *)((char *)*(int *)((char *)battleResources + 44) + 112);
            upperLeftSmallCornerC->x = (float)oneWindowX + (float)originXHeld;
            upperLeftSmallCornerC->y = (float)oneWindowY + (float)windowHeight - 4.0f + (float)theOriginY;
            upperLeftSmallCornerC->z = depthUsed;
            upperLeftSmallCornerC->rhw = 0x3f800000;
            upperLeftSmallCornerC->colour = -0x7f000001;
            upperLeftSmallCornerC->specular = -0x1000000;
            upperLeftSmallCornerC->u = *(int *)&onePictureU;
            upperLeftSmallCornerC->v = *(int *)&pictureVNow;
            oneSmallCornerCLowerLeft = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 32);
            oneSmallCornerCLowerLeft->x = (float)oneWindowX + (float)originXHeld;
            oneSmallCornerCLowerLeft->y = (float)oneWindowY + (float)windowHeight - 4.0f + 4.0f + (float)theOriginY;
            oneSmallCornerCLowerLeft->z = depthUsed;
            oneSmallCornerCLowerLeft->rhw = 0x3f800000;
            oneSmallCornerCLowerLeft->colour = -0x7f000001;
            oneSmallCornerCLowerLeft->specular = -0x1000000;
            oneSmallCornerCLowerLeft->u = *(int *)&onePictureU;
            *(float *)&oneSmallCornerCLowerLeft->v = pictureVNow + thisSizeV;
            smallCornerCUpperRightHere = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 64);
            smallCornerCUpperRightHere->x = (float)oneWindowX + 4.0f + (float)originXHeld;
            smallCornerCUpperRightHere->y = (float)oneWindowY + (float)windowHeight - 4.0f + (float)theOriginY;
            smallCornerCUpperRightHere->z = depthUsed;
            smallCornerCUpperRightHere->rhw = 0x3f800000;
            smallCornerCUpperRightHere->colour = -0x7f000001;
            smallCornerCUpperRightHere->specular = -0x1000000;
            *(float *)&smallCornerCUpperRightHere->u = onePictureU + widthU;
            smallCornerCUpperRightHere->v = *(int *)&pictureVNow;
            smallCornerCLowerRightRef = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 96);
            smallCornerCLowerRightRef->x = (float)oneWindowX + 4.0f + (float)originXHeld;
            smallCornerCLowerRightRef->y = (float)oneWindowY + (float)windowHeight - 4.0f + 4.0f + (float)theOriginY;
            smallCornerCLowerRightRef->z = depthUsed;
            smallCornerCLowerRightRef->rhw = 0x3f800000;
            smallCornerCLowerRightRef->colour = -0x7f000001;
            smallCornerCLowerRightRef->specular = -0x1000000;
            *(float *)&smallCornerCLowerRightRef->u = onePictureU + widthU;
            *(float *)&smallCornerCLowerRightRef->v = pictureVNow + thisSizeV;
            *(u8 *)*(int *)((char *)*(int *)((char *)battleResources + 44) + 120) = 0;
            *(int *)((char *)*(int *)((char *)battleResources + 44) + 124) = 0;
            *(int *)((char *)*(int *)((char *)battleResources + 44) + 112) += *(int *)((char *)*(int *)((char *)battleResources + 44) + 64);
            (*(int *)((char *)*(int *)((char *)battleResources + 44) + 120))++;
            onePictureU = 0.109375f;
            smallCornerDUpperLeftHeld = (ScreenVertex *)*(int *)((char *)*(int *)((char *)battleResources + 44) + 112);
            smallCornerDUpperLeftHeld->x = (float)oneWindowX + (float)windowWidthNow - 4.0f + (float)originXHeld;
            smallCornerDUpperLeftHeld->y = (float)oneWindowY + (float)windowHeight - 4.0f + (float)theOriginY;
            smallCornerDUpperLeftHeld->z = depthUsed;
            smallCornerDUpperLeftHeld->rhw = 0x3f800000;
            smallCornerDUpperLeftHeld->colour = -0x7f000001;
            smallCornerDUpperLeftHeld->specular = -0x1000000;
            smallCornerDUpperLeftHeld->u = *(int *)&onePictureU;
            smallCornerDUpperLeftHeld->v = *(int *)&pictureVNow;
            lowerLeftSmallCornerD = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 32);
            lowerLeftSmallCornerD->x = (float)oneWindowX + (float)windowWidthNow - 4.0f + (float)originXHeld;
            lowerLeftSmallCornerD->y = (float)oneWindowY + (float)windowHeight - 4.0f + 4.0f + (float)theOriginY;
            lowerLeftSmallCornerD->z = depthUsed;
            lowerLeftSmallCornerD->rhw = 0x3f800000;
            lowerLeftSmallCornerD->colour = -0x7f000001;
            lowerLeftSmallCornerD->specular = -0x1000000;
            lowerLeftSmallCornerD->u = *(int *)&onePictureU;
            *(float *)&lowerLeftSmallCornerD->v = pictureVNow + thisSizeV;
            upperRightSmallCornerD = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 64);
            upperRightSmallCornerD->x = (float)oneWindowX + (float)windowWidthNow - 4.0f + 4.0f + (float)originXHeld;
            upperRightSmallCornerD->y = (float)oneWindowY + (float)windowHeight - 4.0f + (float)theOriginY;
            upperRightSmallCornerD->z = depthUsed;
            upperRightSmallCornerD->rhw = 0x3f800000;
            upperRightSmallCornerD->colour = -0x7f000001;
            upperRightSmallCornerD->specular = -0x1000000;
            *(float *)&upperRightSmallCornerD->u = onePictureU + widthU;
            upperRightSmallCornerD->v = *(int *)&pictureVNow;
            ownSmallCornerDLowerRight = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 96);
            ownSmallCornerDLowerRight->x = (float)oneWindowX + (float)windowWidthNow - 4.0f + 4.0f + (float)originXHeld;
            ownSmallCornerDLowerRight->y = (float)oneWindowY + (float)windowHeight - 4.0f + 4.0f + (float)theOriginY;
            ownSmallCornerDLowerRight->z = depthUsed;
            ownSmallCornerDLowerRight->rhw = 0x3f800000;
            ownSmallCornerDLowerRight->colour = -0x7f000001;
            ownSmallCornerDLowerRight->specular = -0x1000000;
            *(float *)&ownSmallCornerDLowerRight->u = onePictureU + widthU;
            *(float *)&ownSmallCornerDLowerRight->v = pictureVNow + thisSizeV;
            *(u8 *)*(int *)((char *)*(int *)((char *)battleResources + 44) + 120) = 0;
            *(int *)((char *)*(int *)((char *)battleResources + 44) + 124) = 0;
            *(int *)((char *)*(int *)((char *)battleResources + 44) + 112) += *(int *)((char *)*(int *)((char *)battleResources + 44) + 64);
            (*(int *)((char *)*(int *)((char *)battleResources + 44) + 120))++;
            onePictureU = 0.0f;
            pictureVNow = 0.875f;
            widthU = 0.03125f;
            thisSizeV = 0.015625f;
            smallTopUpperLeftUsed = (ScreenVertex *)*(int *)((char *)*(int *)((char *)battleResources + 44) + 112);
            smallTopUpperLeftUsed->x = (float)oneWindowX + 4.0f + (float)originXHeld;
            smallTopUpperLeftUsed->y = (float)oneWindowY + (float)theOriginY;
            smallTopUpperLeftUsed->z = depthUsed;
            smallTopUpperLeftUsed->rhw = 0x3f800000;
            smallTopUpperLeftUsed->colour = -0x7f000001;
            smallTopUpperLeftUsed->specular = -0x1000000;
            smallTopUpperLeftUsed->u = *(int *)&onePictureU;
            smallTopUpperLeftUsed->v = *(int *)&pictureVNow;
            myBottomLeftSmallTop = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 32);
            myBottomLeftSmallTop->x = (float)oneWindowX + 4.0f + (float)originXHeld;
            myBottomLeftSmallTop->y = (float)oneWindowY + 4.0f + (float)theOriginY;
            myBottomLeftSmallTop->z = depthUsed;
            myBottomLeftSmallTop->rhw = 0x3f800000;
            myBottomLeftSmallTop->colour = -0x7f000001;
            myBottomLeftSmallTop->specular = -0x1000000;
            myBottomLeftSmallTop->u = *(int *)&onePictureU;
            *(float *)&myBottomLeftSmallTop->v = pictureVNow + thisSizeV;
            oneTopRightSmallTop = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 64);
            oneTopRightSmallTop->x = (float)oneWindowX + 4.0f + (float)windowWidthNow - 8.0f + (float)originXHeld;
            oneTopRightSmallTop->y = (float)oneWindowY + (float)theOriginY;
            oneTopRightSmallTop->z = depthUsed;
            oneTopRightSmallTop->rhw = 0x3f800000;
            oneTopRightSmallTop->colour = -0x7f000001;
            oneTopRightSmallTop->specular = -0x1000000;
            *(float *)&oneTopRightSmallTop->u = onePictureU + widthU;
            oneTopRightSmallTop->v = *(int *)&pictureVNow;
            theBottomRightSmallTop = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 96);
            theBottomRightSmallTop->x = (float)oneWindowX + 4.0f + (float)windowWidthNow - 8.0f + (float)originXHeld;
            theBottomRightSmallTop->y = (float)oneWindowY + 4.0f + (float)theOriginY;
            theBottomRightSmallTop->z = depthUsed;
            theBottomRightSmallTop->rhw = 0x3f800000;
            theBottomRightSmallTop->colour = -0x7f000001;
            theBottomRightSmallTop->specular = -0x1000000;
            *(float *)&theBottomRightSmallTop->u = onePictureU + widthU;
            *(float *)&theBottomRightSmallTop->v = pictureVNow + thisSizeV;
            *(u8 *)*(int *)((char *)*(int *)((char *)battleResources + 44) + 120) = 0;
            *(int *)((char *)*(int *)((char *)battleResources + 44) + 124) = 0;
            *(int *)((char *)*(int *)((char *)battleResources + 44) + 112) += *(int *)((char *)*(int *)((char *)battleResources + 44) + 64);
            (*(int *)((char *)*(int *)((char *)battleResources + 44) + 120))++;
            onePictureU = 0.0625f;
            pictureVNow = 0.921875f;
            smallBottomUpperLeft = (ScreenVertex *)*(int *)((char *)*(int *)((char *)battleResources + 44) + 112);
            smallBottomUpperLeft->x = (float)oneWindowX + 4.0f + (float)originXHeld;
            smallBottomUpperLeft->y = (float)oneWindowY + (float)windowHeight - 4.0f + (float)theOriginY;
            smallBottomUpperLeft->z = depthUsed;
            smallBottomUpperLeft->rhw = 0x3f800000;
            smallBottomUpperLeft->colour = -0x7f000001;
            smallBottomUpperLeft->specular = -0x1000000;
            smallBottomUpperLeft->u = *(int *)&onePictureU;
            smallBottomUpperLeft->v = *(int *)&pictureVNow;
            thisSmallBottomLowerLeft = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 32);
            thisSmallBottomLowerLeft->x = (float)oneWindowX + 4.0f + (float)originXHeld;
            thisSmallBottomLowerLeft->y = (float)oneWindowY + (float)windowHeight - 4.0f + 4.0f + (float)theOriginY;
            thisSmallBottomLowerLeft->z = depthUsed;
            thisSmallBottomLowerLeft->rhw = 0x3f800000;
            thisSmallBottomLowerLeft->colour = -0x7f000001;
            thisSmallBottomLowerLeft->specular = -0x1000000;
            thisSmallBottomLowerLeft->u = *(int *)&onePictureU;
            *(float *)&thisSmallBottomLowerLeft->v = pictureVNow + thisSizeV;
            oneSmallBottomUpperRight = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 64);
            oneSmallBottomUpperRight->x = (float)oneWindowX + 4.0f + (float)windowWidthNow - 8.0f + (float)originXHeld;
            oneSmallBottomUpperRight->y = (float)oneWindowY + (float)windowHeight - 4.0f + (float)theOriginY;
            oneSmallBottomUpperRight->z = depthUsed;
            oneSmallBottomUpperRight->rhw = 0x3f800000;
            oneSmallBottomUpperRight->colour = -0x7f000001;
            oneSmallBottomUpperRight->specular = -0x1000000;
            *(float *)&oneSmallBottomUpperRight->u = onePictureU + widthU;
            oneSmallBottomUpperRight->v = *(int *)&pictureVNow;
            smallBottomLowerRightUsed = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 96);
            smallBottomLowerRightUsed->x = (float)oneWindowX + 4.0f + (float)windowWidthNow - 8.0f + (float)originXHeld;
            smallBottomLowerRightUsed->y = (float)oneWindowY + (float)windowHeight - 4.0f + 4.0f + (float)theOriginY;
            smallBottomLowerRightUsed->z = depthUsed;
            smallBottomLowerRightUsed->rhw = 0x3f800000;
            smallBottomLowerRightUsed->colour = -0x7f000001;
            smallBottomLowerRightUsed->specular = -0x1000000;
            *(float *)&smallBottomLowerRightUsed->u = onePictureU + widthU;
            *(float *)&smallBottomLowerRightUsed->v = pictureVNow + thisSizeV;
            *(u8 *)*(int *)((char *)*(int *)((char *)battleResources + 44) + 120) = 0;
            *(int *)((char *)*(int *)((char *)battleResources + 44) + 124) = 0;
            *(int *)((char *)*(int *)((char *)battleResources + 44) + 112) += *(int *)((char *)*(int *)((char *)battleResources + 44) + 64);
            (*(int *)((char *)*(int *)((char *)battleResources + 44) + 120))++;
            onePictureU = 0.109375f;
            pictureVNow = 0.9375f;
            widthU = 0.015625f;
            thisSizeV = 0.03125f;
            smallRightUpperLeftHere = (ScreenVertex *)*(int *)((char *)*(int *)((char *)battleResources + 44) + 112);
            smallRightUpperLeftHere->x = (float)oneWindowX + (float)windowWidthNow - 4.0f + (float)originXHeld;
            smallRightUpperLeftHere->y = (float)oneWindowY + 4.0f + (float)theOriginY;
            smallRightUpperLeftHere->z = depthUsed;
            smallRightUpperLeftHere->rhw = 0x3f800000;
            smallRightUpperLeftHere->colour = -0x7f000001;
            smallRightUpperLeftHere->specular = -0x1000000;
            smallRightUpperLeftHere->u = *(int *)&onePictureU;
            smallRightUpperLeftHere->v = *(int *)&pictureVNow;
            curBottomLeftSmallRight = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 32);
            curBottomLeftSmallRight->x = (float)oneWindowX + (float)windowWidthNow - 4.0f + (float)originXHeld;
            curBottomLeftSmallRight->y = (float)oneWindowY + 4.0f + (float)windowHeight - 8.0f + (float)theOriginY;
            curBottomLeftSmallRight->z = depthUsed;
            curBottomLeftSmallRight->rhw = 0x3f800000;
            curBottomLeftSmallRight->colour = -0x7f000001;
            curBottomLeftSmallRight->specular = -0x1000000;
            curBottomLeftSmallRight->u = *(int *)&onePictureU;
            *(float *)&curBottomLeftSmallRight->v = pictureVNow + thisSizeV;
            mySmallRightUpperRight = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 64);
            mySmallRightUpperRight->x = (float)oneWindowX + (float)windowWidthNow - 4.0f + 4.0f + (float)originXHeld;
            mySmallRightUpperRight->y = (float)oneWindowY + 4.0f + (float)theOriginY;
            mySmallRightUpperRight->z = depthUsed;
            mySmallRightUpperRight->rhw = 0x3f800000;
            mySmallRightUpperRight->colour = -0x7f000001;
            mySmallRightUpperRight->specular = -0x1000000;
            *(float *)&mySmallRightUpperRight->u = onePictureU + widthU;
            mySmallRightUpperRight->v = *(int *)&pictureVNow;
            thisLowerRightSmallRight = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 96);
            thisLowerRightSmallRight->x = (float)oneWindowX + (float)windowWidthNow - 4.0f + 4.0f + (float)originXHeld;
            thisLowerRightSmallRight->y = (float)oneWindowY + 4.0f + (float)windowHeight - 8.0f + (float)theOriginY;
            thisLowerRightSmallRight->z = depthUsed;
            thisLowerRightSmallRight->rhw = 0x3f800000;
            thisLowerRightSmallRight->colour = -0x7f000001;
            thisLowerRightSmallRight->specular = -0x1000000;
            *(float *)&thisLowerRightSmallRight->u = onePictureU + widthU;
            *(float *)&thisLowerRightSmallRight->v = pictureVNow + thisSizeV;
            *(u8 *)*(int *)((char *)*(int *)((char *)battleResources + 44) + 120) = 0;
            *(int *)((char *)*(int *)((char *)battleResources + 44) + 124) = 0;
            *(int *)((char *)*(int *)((char *)battleResources + 44) + 112) += *(int *)((char *)*(int *)((char *)battleResources + 44) + 64);
            (*(int *)((char *)*(int *)((char *)battleResources + 44) + 120))++;
            onePictureU = 0.0f;
            pictureVNow = 0.921875f;
            topLeftSmallLeft = (ScreenVertex *)*(int *)((char *)*(int *)((char *)battleResources + 44) + 112);
            topLeftSmallLeft->x = (float)oneWindowX + (float)originXHeld;
            topLeftSmallLeft->y = (float)oneWindowY + 4.0f + (float)theOriginY;
            topLeftSmallLeft->z = depthUsed;
            topLeftSmallLeft->rhw = 0x3f800000;
            topLeftSmallLeft->colour = -0x7f000001;
            topLeftSmallLeft->specular = -0x1000000;
            topLeftSmallLeft->u = *(int *)&onePictureU;
            topLeftSmallLeft->v = *(int *)&pictureVNow;
            smallLeftCorner = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 32);
            smallLeftCorner->x = (float)oneWindowX + (float)originXHeld;
            smallLeftCorner->y = (float)oneWindowY + 4.0f + (float)windowHeight - 8.0f + (float)theOriginY;
            smallLeftCorner->z = depthUsed;
            smallLeftCorner->rhw = 0x3f800000;
            smallLeftCorner->colour = -0x7f000001;
            smallLeftCorner->specular = -0x1000000;
            smallLeftCorner->u = *(int *)&onePictureU;
            *(float *)&smallLeftCorner->v = pictureVNow + thisSizeV;
            smallLeftUpperRightNow = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 64);
            smallLeftUpperRightNow->x = (float)oneWindowX + 4.0f + (float)originXHeld;
            smallLeftUpperRightNow->y = (float)oneWindowY + 4.0f + (float)theOriginY;
            smallLeftUpperRightNow->z = depthUsed;
            smallLeftUpperRightNow->rhw = 0x3f800000;
            smallLeftUpperRightNow->colour = -0x7f000001;
            smallLeftUpperRightNow->specular = -0x1000000;
            *(float *)&smallLeftUpperRightNow->u = onePictureU + widthU;
            smallLeftUpperRightNow->v = *(int *)&pictureVNow;
            smallLeftLowerRightHere = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 96);
            smallLeftLowerRightHere->x = (float)oneWindowX + 4.0f + (float)originXHeld;
            smallLeftLowerRightHere->y = (float)oneWindowY + 4.0f + (float)windowHeight - 8.0f + (float)theOriginY;
            smallLeftLowerRightHere->z = depthUsed;
            smallLeftLowerRightHere->rhw = 0x3f800000;
            smallLeftLowerRightHere->colour = -0x7f000001;
            smallLeftLowerRightHere->specular = -0x1000000;
            *(float *)&smallLeftLowerRightHere->u = onePictureU + widthU;
            *(float *)&smallLeftLowerRightHere->v = pictureVNow + thisSizeV;
            *(u8 *)*(int *)((char *)*(int *)((char *)battleResources + 44) + 120) = 0;
            *(int *)((char *)*(int *)((char *)battleResources + 44) + 124) = 0;
        }
        windowWidthNow = *(s16 *)((char *)battleWindows + window * 152 + 4) - 6;
        windowHeight = *(s16 *)((char *)battleWindows + window * 152 + 6) - 6;
        if (isCoveredNow && (IsMenuDrawing() && (!battlePaused && ReserveSpritePrimitives(1, battleResources->glowMenuFaces)))) {
            smallCoverUpperLeftKept = battleResources->glowMenuFaces->currentVertices;
            smallCoverUpperLeftKept->x = (float)oneWindowX + 3.0f + (float)originXHeld;
            smallCoverUpperLeftKept->y = (float)oneWindowY + 3.0f + (float)theOriginY;
            smallCoverUpperLeftKept->z = depthUsed;
            smallCoverUpperLeftKept->rhw = 0x3f800000;
            smallCoverUpperLeftKept->colour = -0x6f900000;
            smallCoverUpperLeftKept->specular = -0x1000000;
            smallCoverLowerLeftNow = battleResources->glowMenuFaces->currentVertices + 1;
            smallCoverLowerLeftNow->x = (float)oneWindowX + 3.0f + (float)originXHeld;
            smallCoverLowerLeftNow->y = (float)oneWindowY + 3.0f + (float)*(s16 *)((char *)battleWindows + window * 152 + 6) - 6.0f + (float)theOriginY;
            smallCoverLowerLeftNow->z = depthUsed;
            smallCoverLowerLeftNow->rhw = 0x3f800000;
            smallCoverLowerLeftNow->colour = -0x6f900000;
            smallCoverLowerLeftNow->specular = -0x1000000;
            smallCoverUpperRight = battleResources->glowMenuFaces->currentVertices + 2;
            smallCoverUpperRight->x = (float)oneWindowX + 3.0f + (float)*(s16 *)((char *)battleWindows + window * 152 + 4) - 6.0f + (float)originXHeld;
            smallCoverUpperRight->y = (float)oneWindowY + 3.0f + (float)theOriginY;
            smallCoverUpperRight->z = depthUsed;
            smallCoverUpperRight->rhw = 0x3f800000;
            smallCoverUpperRight->colour = -0x6f900000;
            smallCoverUpperRight->specular = -0x1000000;
            smallCoverLowerRight = battleResources->glowMenuFaces->currentVertices + 3;
            smallCoverLowerRight->x = (float)oneWindowX + 3.0f + (float)*(s16 *)((char *)battleWindows + window * 152 + 4) - 6.0f + (float)originXHeld;
            smallCoverLowerRight->y = (float)oneWindowY + 3.0f + (float)*(s16 *)((char *)battleWindows + window * 152 + 6) - 6.0f + (float)theOriginY;
            smallCoverLowerRight->z = depthUsed;
            smallCoverLowerRight->rhw = 0x3f800000;
            smallCoverLowerRight->colour = -0x6f900000;
            smallCoverLowerRight->specular = -0x1000000;
        }
        if (IsMenuDrawing() && (!battlePaused && ReserveSpritePrimitives(1, (DrawingList *)battleResources->plainMenuFaces))) {
            myUpperLeftSmallGround = (ScreenVertex *)*(int *)((char *)battleResources->plainMenuFaces + 112);
            myUpperLeftSmallGround->x = (float)oneWindowX + 3.0f + (float)originXHeld;
            myUpperLeftSmallGround->y = (float)oneWindowY + 3.0f + (float)theOriginY;
            myUpperLeftSmallGround->z = depthUsed;
            myUpperLeftSmallGround->rhw = 0x3f800000;
            myUpperLeftSmallGround->colour = windowColours[0];
            myUpperLeftSmallGround->specular = -0x1000000;
            smallGroundLowerLeftAt = (ScreenVertex *)(*(int *)((char *)battleResources->plainMenuFaces + 112) + 32);
            smallGroundLowerLeftAt->x = (float)oneWindowX + 3.0f + (float)originXHeld;
            smallGroundLowerLeftAt->y = (float)oneWindowY + (float)windowHeight + 3.0f + (float)theOriginY;
            smallGroundLowerLeftAt->z = depthUsed;
            smallGroundLowerLeftAt->rhw = 0x3f800000;
            smallGroundLowerLeftAt->colour = windowColourLowerLeft;
            smallGroundLowerLeftAt->specular = -0x1000000;
            smallGroundUpperRight = (ScreenVertex *)(*(int *)((char *)battleResources->plainMenuFaces + 112) + 64);
            smallGroundUpperRight->x = (float)oneWindowX + (float)windowWidthNow + 3.0f + (float)originXHeld;
            smallGroundUpperRight->y = (float)oneWindowY + 3.0f + (float)theOriginY;
            smallGroundUpperRight->z = depthUsed;
            smallGroundUpperRight->rhw = 0x3f800000;
            smallGroundUpperRight->colour = windowColourUpperRight;
            smallGroundUpperRight->specular = -0x1000000;
            bottomRightSmallGround = (ScreenVertex *)(*(int *)((char *)battleResources->plainMenuFaces + 112) + 96);
            bottomRightSmallGround->x = (float)oneWindowX + (float)windowWidthNow + 3.0f + (float)originXHeld;
            bottomRightSmallGround->y = (float)oneWindowY + (float)windowHeight + 3.0f + (float)theOriginY;
            bottomRightSmallGround->z = depthUsed;
            bottomRightSmallGround->rhw = 0x3f800000;
            bottomRightSmallGround->colour = windowColourLowerRight;
            bottomRightSmallGround->specular = -0x1000000;
        }
    }
}

/* WHAT IT DOES: Writes the amount of gil thrown by the coin command as text, for the window
 *      with the name of the action.
 * HOW: Takes five digits with the divisors 10000 to 1 and leaves out the zeros in front. Then
 *      adds one more 0, as the amount is kept in tens, and the word Gil.
 * Entry: the amount in tens of gil.
 * Exit: nothing; the text is in its buffer. */
/* @implements 0x006CD2B1 ff7 WriteThrownGilText */
void WriteThrownGilText(int tensOfGil)
{
    int theDigit;
    int i;
    u8 length;
    u8 theIsLeading;

    length = 0;
    theIsLeading = 1;
    for (i = 0; i < 5; i++) {
        theDigit = tensOfGil / thrownGilDivisors[i];
        if (!theDigit) {
            if (!theIsLeading) {
                thrownGilText[length] = 16;
                length++;
            }
        } else {
            theIsLeading = 0;
            thrownGilText[length] = theDigit + 16;
            length++;
        }
        tensOfGil %= thrownGilDivisors[i];
    }
    thrownGilText[length] = 16;
    length++;
    for (i = 0; i < 5; i++) {
        thrownGilText[length] = gilLabel[i];
        length++;
    }
}

/* WHAT IT DOES: Does nothing. Called for each member whose limit break has just become ready.
 * HOW: Empty.
 * Entry: the number of the character.
 * Exit: nothing. */
/* @implements 0x006CD3B5 ff7 AnnounceLimitReady */
void AnnounceLimitReady(s16 character)
{
}

/* WHAT IT DOES: Asks for the name of an action in the window at the top.
 * HOW: Keeps command and number; the name is drawn once and then forgotten, so this is called
 *      every frame.
 * Entry: the command, the number of the action.
 * Exit: nothing. */
/* @implements 0x006CD3BA ff7 ShowBattleActionName */
void ShowBattleActionName(s16 command, s16 action)
{
    actionNameShown = 1;
    shownActionCommand = command;
    shownActionNumber = action;
}

/* WHAT IT DOES: Keeps a battle text in the window at the top, or takes it away.
 * HOW: -1 takes the text away; any other number stays until then.
 * Entry: the number of the text, or -1.
 * Exit: nothing. */
/* @implements 0x006CD3DC ff7 ShowBattleMessage */
void ShowBattleMessage(s16 message)
{
    if (message == -1) {
        battleMessageShown = 0;
    } else {
        battleMessageShown = 1;
        battleMessageNumber = message;
    }
}

/* WHAT IT DOES: Draws the window at the top of the battle, with a message or the name of an
 *      action, and the help window above the menu.
 * HOW: When the marks over enemies are on, draws one over each living enemy. A message comes
 *      before the name of an action. With the help option on, looks up the text for the window
 *      that has the input: the description of the command, item, magic, summon, enemy skill or
 *      limit under the cursor. While a target is chosen it is the name of the enemy or member,
 *      or battle text 5 or 6 when a whole side is aimed at.
 * Entry: a draw place that is only passed on.
 * Exit: nothing; the request for the name of an action is cleared. */
/* @implements 0x006CD405 ff7 DrawBattleTopWindow */
void DrawBattleTopWindow(int drawPlace)
{
    u8 *magicList;
    u8 *limits;
    int unusedWord;
    u16 *itemPlacesLocal;
    int notUsed;
    int i;
    int unused[70];
    BattleMemberRecord *battleRecords;

    if (partyFieldFlags & 0x40) {
        for (i = 4; i < 12; i++) {
            if (livingEnemies & 1 << i) {
                DrawActorTurnMarker(i);
            }
        }
    }
    if (battleMessageShown) {
        battleTopText = GetKernelText(8, battleMessageNumber, 8);
        DrawBattleTextWindow(drawPlace, 25, 0, 0, 0);
    } else if (actionNameShown) {
        DrawBattleTextWindow(drawPlace, 22, shownActionCommand, shownActionNumber, 0);
        actionNameShown = 0;
    }
    if (optionFlags & 0x4000) {
        battleTopText = (GameText *)emptyBattleHelp;
        switch ((u32)battleInputWindow) {
        case 1:
            if (commandWindowState != 2) {
                break;
            }
            battleRecords = (BattleMemberRecord *)memberBattleRecords;
            battleTopText = GetKernelText(5, *(u8 *)((char *)battleRecords + commandMember * 1088 + (battleMenuCursors[commandMember].column * 4 + battleMenuCursors[commandMember].row) * 6 + 76), 0);
            break;
        case 2:
            if (changeWindowState != 2) {
                break;
            }
            battleTopText = GetKernelText(5, 18, 0);
            break;
        case 3:
            if (defendWindowState != 2) {
                break;
            }
            battleTopText = GetKernelText(5, 19, 0);
            break;
        case 5:
            if (itemWindowState != 2) {
                break;
            }
            itemPlacesLocal = &battleItems[0].item;
            if (*(u16 *)((char *)itemPlacesLocal + (battleMenuCursors[commandMember].itemRow + battleMenuCursors[commandMember].itemFirstRow) * 6) != 0xffff) {
                battleTopText = GetKernelText(4, *(u16 *)((char *)itemPlacesLocal + (battleMenuCursors[commandMember].itemRow + battleMenuCursors[commandMember].itemFirstRow) * 6), 0);
            }
            break;
        case 6:
            if (magicWindowState != 2) {
                break;
            }
            magicList = (u8 *)(commandMember * 0x440 + (int)memberMagicLists);
            if (*(u8 *)((char *)magicList + (battleMenuCursors[commandMember].magicColumn + battleMenuCursors[commandMember].magicRow * 3 + battleMenuCursors[commandMember].magicFirstRow * 3) * 8) != 255) {
                battleTopText = GetKernelText(0, *(u8 *)((char *)magicList + (battleMenuCursors[commandMember].magicColumn + battleMenuCursors[commandMember].magicRow * 3 + battleMenuCursors[commandMember].magicFirstRow * 3) * 8), 0);
            }
            break;
        case 7:
            if (summonWindowState != 2) {
                break;
            }
            magicList = (u8 *)(commandMember * 0x440 + (int)memberSummonLists);
            if (*(u8 *)((char *)magicList + (battleMenuCursors[commandMember].summonColumn + battleMenuCursors[commandMember].summonRow + battleMenuCursors[commandMember].summonFirstRow) * 8) != 255) {
                battleTopText = GetKernelText(1, *(u8 *)((char *)magicList + (battleMenuCursors[commandMember].summonColumn + battleMenuCursors[commandMember].summonRow + battleMenuCursors[commandMember].summonFirstRow) * 8), 0);
            }
            break;
        case 4:
            if (enemySkillWindowState != 2) {
                break;
            }
            magicList = (u8 *)(commandMember * 0x440 + (int)memberEnemySkillLists);
            if (*(u8 *)((char *)magicList + (battleMenuCursors[commandMember].enemySkillColumn + battleMenuCursors[commandMember].enemySkillRow * 2 + battleMenuCursors[commandMember].enemySkillFirstRow * 2) * 8) != 255) {
                battleTopText = GetKernelText(2, *(u8 *)((char *)magicList + (battleMenuCursors[commandMember].enemySkillColumn + battleMenuCursors[commandMember].enemySkillRow * 2 + battleMenuCursors[commandMember].enemySkillFirstRow * 2) * 8), 0);
            }
            break;
        case 24:
            if (limitWindowState != 2) {
                break;
            }
            limits = (u8 *)(battleLimitMember * 0x440 + (int)&memberStats[0].limitBreaks);
            battleTopText = GetKernelText(3, limits[battleMenuCursors[battleLimitMember].limitRow], 0);
            break;
        case 20:
            if (coinWindowState != 2) {
                break;
            }
            battleRecords = (BattleMemberRecord *)memberBattleRecords;
            battleTopText = GetKernelText(5, *(u8 *)((char *)battleRecords + commandMember * 1088 + (battleMenuCursors[commandMember].column * 4 + battleMenuCursors[commandMember].row) * 6 + 76), 0);
            break;
        case 0:
            if (!targetNotAllowed && !cinematicEffectActive) {
                if (targetMode & 4) {
                    if (pointedActor > 2) {
                        battleTopText = GetKernelText(8, 6, 8);
                    } else if (pointedActor < 3) {
                        battleTopText = GetKernelText(8, 5, 8);
                    }
                } else if (pointedActor > 2) {
                    battleTopText = GetKernelText(7, pointedActor - 4, 8);
                } else if (pointedActor < 3) {
                    battleTopText = (GameText *)(characterRecordNumbers[partyMembers[pointedActor]] * 132 + (int)&characterRecords[0].name);
                }
            }
        }
        DrawBattleTextWindow(drawPlace, 23, 0, 0, 0);
    }
}

/* WHAT IT DOES: Draws what stands in one window of the battle menu, on the 640 by 480 screen.
 * HOW: Calls the drawing routine of the window. The words Change and Defend are drawn here;
 *      Change is grey in the battle formations 3 to 8. Then all shapes are sent to the screen.
 * Entry: a draw place that is not used, the number of the window.
 * Exit: nothing. */
/* @implements 0x006CDB3C ff7 DrawBattleWindowContents */
void DrawBattleWindowContents(int drawPlace, s16 window)
{
    int textColour;

    switch (window) {
    case 0:
        DrawBattleStatusWindow();
        break;
    case 1:
        DrawBattleCommands(commandMember * 0x700 + (int)&battleMenuCursors[0].column);
        break;
    case 5:
        DrawBattleItems();
        break;
    case 6:
        DrawBattleMagic();
        break;
    case 4:
        DrawBattleEnemySkills();
        break;
    case 7:
        DrawBattleSummons();
        break;
    case 2:
        switch (battleFormation) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            textColour = 0;
            break;
        default:
            textColour = 7;
        }
        DrawMenuText(*(s16 *)((char *)battleWindows + window * 152) + *(s16 *)((char *)battleWindows + window * 152 + 18) + 16, *(s16 *)((char *)battleWindows + window * 152 + 2) + *(s16 *)((char *)battleWindows + window * 152 + 20) + 14, (char *)GetKernelText(5, 18, 8), textColour, 0x3ecd4fdf);
        break;
    case 3:
        DrawMenuText(*(s16 *)((char *)battleWindows + window * 152) + *(s16 *)((char *)battleWindows + window * 152 + 18) + 18, *(s16 *)((char *)battleWindows + window * 152 + 2) + *(s16 *)((char *)battleWindows + window * 152 + 20) + 14, (char *)GetKernelText(5, 19, 8), 7, 0x3ecd4fdf);
        break;
    case 24:
        DrawBattleLimits();
        break;
    case 20:
        DrawBattleCoinWindow();
        break;
    case 21:
        DrawTargetInfoWindow();
        break;
    case 19:
        DrawManipulateCommands();
        break;
    case 26:
        DrawCaitSlots();
        break;
    case 27:
        DrawTifaReels();
        break;
    case 28:
        DrawArenaWindow();
        break;
    case 9:
        DrawWorryWindow();
    }
    FlushBattleWindowShapes();
}

/* WHAT IT DOES: Draws what stands in one window of the battle menu, on the 320 by 240 screen.
 * HOW: Calls the drawing routine of the window. The words Change and Defend are drawn here;
 *      Change is grey in the battle formations 3 to 8. Then all shapes are sent to the screen.
 * Entry: a draw place that is not used, the number of the window.
 * Exit: nothing. */
/* @implements 0x006CDD7B ff7 DrawBattleWindowContentsLow */
void DrawBattleWindowContentsLow(int drawPlace, s16 window)
{
    int textColour;

    switch (window) {
    case 0:
        DrawBattleStatusWindowLow();
        break;
    case 1:
        DrawBattleCommandsLow(commandMember * 0x700 + (int)&battleMenuCursors[0].column);
        break;
    case 5:
        DrawBattleItemsLow();
        break;
    case 6:
        DrawBattleMagicLow();
        break;
    case 4:
        DrawBattleEnemySkillsLow();
        break;
    case 7:
        DrawBattleSummonsLow();
        break;
    case 2:
        switch (battleFormation) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            textColour = 0;
            break;
        default:
            textColour = 7;
        }
        DrawMenuTextLow(*(s16 *)((char *)battleWindows + window * 152) + *(s16 *)((char *)battleWindows + window * 152 + 18) + 8, *(s16 *)((char *)battleWindows + window * 152 + 2) + *(s16 *)((char *)battleWindows + window * 152 + 20) + 7, (char *)GetKernelText(5, 18, 8), textColour, 0x3ecd4fdf);
        break;
    case 3:
        DrawMenuTextLow(*(s16 *)((char *)battleWindows + window * 152) + *(s16 *)((char *)battleWindows + window * 152 + 18) + 9, *(s16 *)((char *)battleWindows + window * 152 + 2) + *(s16 *)((char *)battleWindows + window * 152 + 20) + 7, (char *)GetKernelText(5, 19, 8), 7, 0x3ecd4fdf);
        break;
    case 24:
        DrawBattleLimitsLow();
        break;
    case 20:
        DrawBattleCoinWindowLow();
        break;
    case 21:
        DrawTargetInfoWindowLow();
        break;
    case 19:
        DrawManipulateCommandsLow();
        break;
    case 26:
        DrawCaitSlotsLow();
        break;
    case 27:
        DrawTifaReelsLow();
        break;
    case 28:
        DrawArenaWindowLow();
        break;
    case 9:
        DrawWorryWindowLow();
    }
    FlushBattleWindowShapesLow();
}

/* WHAT IT DOES: Limits drawing to the part of a window that is open so far, on the 640 by 480
 *      screen.
 * HOW: Sends the shapes that wait to the screen, then sets the viewport to the opening of the
 *      window. Of the status window only the upper 20 lines are left while an item, magic,
 *      summon or enemy skill list stands over it, unless button 128 is held.
 * Entry: a draw place that is not used, the number of the window.
 * Exit: nothing. */
/* @implements 0x006CDFBA ff7 SetBattleWindowView */
void SetBattleWindowView(int drawPlace, s16 window)
{
    GraphicsState *graphics;
    int viewHeight;

    graphics = GetGraphicsState();
    FlushBattleWindowShapes();
    if (window || AreButtonsHeld(128)) {
        viewHeight = *(s16 *)((char *)battleWindows + window * 152 + 14);
    } else if (itemWindowState == 2 || (magicWindowState == 2 || (summonWindowState == 2 || enemySkillWindowState == 2))) {
        viewHeight = 20;
    } else {
        viewHeight = *(s16 *)((char *)battleWindows + window * 152 + 14);
    }
    SetViewport(*(s16 *)((char *)battleWindows + window * 152 + 8) + *(s16 *)((char *)battleWindows + window * 152) + menuOriginX, *(s16 *)((char *)battleWindows + window * 152 + 10) + *(s16 *)((char *)battleWindows + window * 152 + 2) + menuOriginY, *(s16 *)((char *)battleWindows + window * 152 + 12), viewHeight, graphics);
}

/* WHAT IT DOES: Limits drawing to the part of a window that is open so far, on the 320 by 240
 *      screen.
 * HOW: The same as for the larger screen; 10 lines of the status window are left under a list.
 * Entry: a draw place that is not used, the number of the window.
 * Exit: nothing. */
/* @implements 0x006CE0E6 ff7 SetBattleWindowViewLow */
void SetBattleWindowViewLow(int drawPlace, s16 window)
{
    GraphicsState *graphics;
    int viewHeight;

    graphics = GetGraphicsState();
    FlushBattleWindowShapesLow();
    if (window || AreButtonsHeld(128)) {
        viewHeight = *(s16 *)((char *)battleWindows + window * 152 + 14);
    } else if (itemWindowState == 2 || (magicWindowState == 2 || (summonWindowState == 2 || enemySkillWindowState == 2))) {
        viewHeight = 10;
    } else {
        viewHeight = *(s16 *)((char *)battleWindows + window * 152 + 14);
    }
    SetViewport(*(s16 *)((char *)battleWindows + window * 152 + 8) + *(s16 *)((char *)battleWindows + window * 152) + menuOriginX, *(s16 *)((char *)battleWindows + window * 152 + 10) + *(s16 *)((char *)battleWindows + window * 152 + 2) + menuOriginY, *(s16 *)((char *)battleWindows + window * 152 + 12), viewHeight, graphics);
}

/* WHAT IT DOES: Draws the frames of one window of the battle menu, on the 640 by 480 screen.
 * HOW: A window is made of one or two pieces side by side, each with its own frame, given by
 *      their edges inside the window. Each window has its own depth.
 * Entry: a draw place that is not used, the number of the window.
 * Exit: nothing. */
/* @implements 0x006CE212 ff7 DrawBattleWindowFrames */
void DrawBattleWindowFrames(int drawPlace, s16 window)
{
    s16 pieceHeight;
    s16 width;
    s16 piece;
    int frameRect[6];

    for (piece = 0; piece < *(s16 *)((char *)battleWindows + window * 152 + 16); piece++) {
        width = *(s16 *)((char *)battleWindows + window * 152 + piece * 8 + 22) - *(s16 *)((char *)battleWindows + window * 152 + piece * 8 + 18);
        pieceHeight = *(s16 *)((char *)battleWindows + window * 152 + piece * 8 + 24) - *(s16 *)((char *)battleWindows + window * 152 + piece * 8 + 20);
        SetMenuRect((MenuRects *)frameRect, *(s16 *)((char *)battleWindows + window * 152) + *(s16 *)((char *)battleWindows + window * 152 + piece * 8 + 18), *(s16 *)((char *)battleWindows + window * 152 + 2) + *(s16 *)((char *)battleWindows + window * 152 + piece * 8 + 20), width, pieceHeight);
        ((int (*)(int, int))DrawMenuWindow)((int)frameRect, battleWindowDepths[window]);
    }
}

/* WHAT IT DOES: Draws the frames of one window of the battle menu, on the 320 by 240 screen.
 * HOW: A window is made of one or two pieces side by side, each with its own frame, given by
 *      their edges inside the window. Each window has its own depth.
 * Entry: a draw place that is not used, the number of the window.
 * Exit: nothing. */
/* @implements 0x006CE35E ff7 DrawBattleWindowFramesLow */
void DrawBattleWindowFramesLow(int drawPlace, s16 window)
{
    s16 pieceHeight;
    s16 width;
    s16 piece;
    int frameRect[6];

    for (piece = 0; piece < *(s16 *)((char *)battleWindows + window * 152 + 16); piece++) {
        width = *(s16 *)((char *)battleWindows + window * 152 + piece * 8 + 22) - *(s16 *)((char *)battleWindows + window * 152 + piece * 8 + 18);
        pieceHeight = *(s16 *)((char *)battleWindows + window * 152 + piece * 8 + 24) - *(s16 *)((char *)battleWindows + window * 152 + piece * 8 + 20);
        SetMenuRect((MenuRects *)frameRect, *(s16 *)((char *)battleWindows + window * 152) + *(s16 *)((char *)battleWindows + window * 152 + piece * 8 + 18), *(s16 *)((char *)battleWindows + window * 152 + 2) + *(s16 *)((char *)battleWindows + window * 152 + piece * 8 + 20), width, pieceHeight);
        ((int (*)(int, int))DrawMenuWindowLow)((int)frameRect, battleWindowDepths[window]);
    }
}

/* WHAT IT DOES: Draws one window of the battle menu, on the 640 by 480 screen.
 * HOW: Sets the view, then draws the frames and the contents. Each gets its own draw place of
 *      twenty bytes a window, which nothing uses any more.
 * Entry: the first draw place, the number of the window.
 * Exit: nothing; the count of drawn windows goes up. */
/* @implements 0x006CE4AA ff7 DrawBattleWindow */
void DrawBattleWindow(int drawPlaces, s16 window)
{
    SetBattleWindowView(drawPlaces + drawnWindowCount * 5 * 4, window);
    DrawBattleWindowFrames(drawPlaces + drawnWindowCount * 5 * 4 + 8, window);
    DrawBattleWindowContents(drawPlaces + drawnWindowCount * 5 * 4 + 16, window);
    drawnWindowCount++;
}

/* WHAT IT DOES: Draws one window of the battle menu, on the 320 by 240 screen.
 * HOW: Sets the view, then draws the frames and the contents. Each gets its own draw place of
 *      twenty bytes a window, which nothing uses any more.
 * Entry: the first draw place, the number of the window.
 * Exit: nothing; the count of drawn windows goes up. */
/* @implements 0x006CE519 ff7 DrawBattleWindowLow */
void DrawBattleWindowLow(int drawPlaces, s16 window)
{
    SetBattleWindowViewLow(drawPlaces + drawnWindowCount * 5 * 4, window);
    DrawBattleWindowFramesLow(drawPlaces + drawnWindowCount * 5 * 4 + 8, window);
    DrawBattleWindowContentsLow(drawPlaces + drawnWindowCount * 5 * 4 + 16, window);
    drawnWindowCount++;
}

/* WHAT IT DOES: Draws every open window of the battle menu, on the 640 by 480 screen.
 * HOW: Draws the word Pause first while the battle is paused. When the member of the command
 *      window has left the party, closes all windows. While button 128 is held only the status
 *      window is drawn. The hand comes last.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CE588 ff7 DrawBattleWindows */
void DrawBattleWindows(void)
{
    int unused[2];
    s16 window;

    if (battlePaused) {
        DrawBattlePause();
    }
    if (commandWindowState && partyMembers[commandMember] == 255) {
        for (window = 1; window < 32; window++) {
            if (battleWindowStates[window]) {
                CloseBattleWindow(window);
            }
        }
    }
    drawnWindowCount = 0;
    for (window = 0; window < 32; window++) {
        if (window && (battleWindowStates[window] && AreButtonsHeld(128))) {
            continue;
        }
        if (battleWindowStates[window]) {
            DrawBattleWindow(battleDrawPlaces, window);
        }
    }
    DrawBattleMenuHand(battleDrawPlaces);
}

/* WHAT IT DOES: Draws the word Pause in a small window in the middle, on the 640 by 480 screen.
 * HOW: The window is as wide as the word needs. The word blinks between white and grey every 32
 *      steps.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CE684 ff7 DrawBattlePause */
void DrawBattlePause(void)
{
    int textWidth;
    int pauseRect[2];

    textWidth = GetTextWidth(battlePauseText);
    DrawMenuText(320 - textWidth / 2 + 8, 178, battlePauseText, battleMenuFrame & 0x20 ? 7 : 0, 0);
    SetMenuRect((MenuRects *)pauseRect, 320 - textWidth / 2 - 4, 166, textWidth + 20, 48);
    DrawMenuWindow((MenuRects *)pauseRect, 0.0f);
}

/* WHAT IT DOES: Draws every open window of the battle menu, on the 320 by 240 screen.
 * HOW: Draws the word Pause first while the battle is paused. When the member of the command
 *      window has left the party, closes all windows. While button 128 is held only the status
 *      window is drawn. The hand comes last.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CE710 ff7 DrawBattleWindowsLow */
void DrawBattleWindowsLow(void)
{
    int unused[2];
    s16 window;

    if (battlePaused) {
        DrawBattlePauseLow();
    }
    if (commandWindowState && partyMembers[commandMember] == 255) {
        for (window = 1; window < 32; window++) {
            if (battleWindowStates[window]) {
                CloseBattleWindow(window);
            }
        }
    }
    drawnWindowCount = 0;
    for (window = 0; window < 32; window++) {
        if (window && (battleWindowStates[window] && AreButtonsHeld(128))) {
            continue;
        }
        if (battleWindowStates[window]) {
            DrawBattleWindowLow(battleDrawPlaces, window);
        }
    }
    DrawBattleMenuHandLow(battleDrawPlaces);
}

/* WHAT IT DOES: Draws the word Pause in a small window in the middle, on the 320 by 240 screen.
 * HOW: The window is as wide as the word needs. The word blinks between white and grey every 32
 *      steps.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CE80C ff7 DrawBattlePauseLow */
void DrawBattlePauseLow(void)
{
    int textWidth;
    int pauseRect[2];

    textWidth = GetTextWidthLow(battlePauseText);
    DrawMenuTextLow(160 - textWidth / 2 + 4, 89, battlePauseText, battleMenuFrame & 0x20 ? 7 : 0, 0);
    SetMenuRect((MenuRects *)pauseRect, 160 - textWidth / 2 - 2, 83, textWidth + 10, 24);
    DrawMenuWindowLow((MenuRects *)pauseRect, 0.0f);
}

/* WHAT IT DOES: Puts the chosen command, with its action and target, in the line of commands
 *      that wait, and closes the menu.
 * HOW: The actor is the member of the command window, or the manipulated enemy when its window
 *      is open. All open windows are closed; the enemy skill window is asked for twice. The
 *      mask of targets depends on how the target was chosen: one actor, all, the party's side
 *      or the enemies' side. When a side stands on both ends, only the group that is aimed at
 *      is taken.
 * Entry: none; reads the choices made in the menu.
 * Exit: nothing; no window has the input any more. */
/* @implements 0x006CE892 ff7 GiveBattleCommand */
void GiveBattleCommand(void)
{
    s16 actor;

    *(int *)&actor = commandMember;
    PlaySoundEffect(1);
    battleButtonUsed = 1;
    battleInputWindow = 0xffff;
    if (manipulateWindowState == 2) {
        *(int *)&actor = manipulatedEnemy + 4;
        CloseBattleWindow(19);
    }
    if (magicWindowState == 2) {
        CloseBattleWindow(6);
    }
    if (itemWindowState == 2) {
        CloseBattleWindow(5);
    }
    if (summonWindowState == 2) {
        CloseBattleWindow(7);
    }
    if (enemySkillWindowState == 2) {
        CloseBattleWindow(4);
    }
    if (enemySkillWindowState == 2) {
        CloseBattleWindow(4);
    }
    if (commandWindowState == 2) {
        CloseBattleWindow(1);
    }
    if (coinWindowState == 2) {
        CloseBattleWindow(20);
    }
    switch (targetMode) {
    case 0:
    case 1:
    case 2:
        QueuePlayerCommand(actor, chosenCommand, chosenAction, 1 << chosenTarget);
        break;
    case 4:
        QueuePlayerCommand(actor, chosenCommand, chosenAction, selectableTargets);
        break;
    case 5:
        switch (battleFormation) {
        case 3:
        case 5:
        case 6:
        case 7:
            QueuePlayerCommand(actor, chosenCommand, chosenAction, selectableTargets & 0xf & targetGroups[chosenTargetGroup]);
            break;
        default:
            QueuePlayerCommand(actor, chosenCommand, chosenAction, selectableTargets & 0xf);
        }
        break;
    case 6:
        switch (battleFormation) {
        case 4:
            QueuePlayerCommand(actor, chosenCommand, chosenAction, selectableTargets & ~0xf & targetGroups[chosenTargetGroup]);
            break;
        default:
            QueuePlayerCommand(actor, chosenCommand, chosenAction, selectableTargets & ~0xf);
        }
    }
}

/* WHAT IT DOES: Gives both commands of W-Magic, W-Summon or W-Item, one after the other.
 * HOW: Puts the second choice aside, brings back the first and gives it, then gives the second.
 * Entry: none; reads both choices.
 * Exit: nothing. */
/* @implements 0x006CEB23 ff7 GiveDoubleBattleCommand */
void GiveDoubleBattleCommand(void)
{
    s16 theFirstMode;
    s16 secondModeValue;
    s16 ownSecondMask;
    s16 ownFirstAction;
    s16 theSecondTarget;
    s16 firstTarget;
    s16 secondEntry;
    s16 theFirstEntry;
    s16 firstMask;
    s16 thisSecondGroup;
    s16 firstGroup;
    s16 theSecondAction;

    ownFirstAction = firstChoiceAction;
    theFirstEntry = firstChoiceEntry;
    theFirstMode = firstChoiceMode;
    firstMask = firstChoiceMask;
    firstTarget = firstChoiceTarget;
    firstGroup = firstChoiceGroup;
    theSecondAction = chosenAction;
    secondEntry = chosenEntry;
    secondModeValue = targetMode;
    ownSecondMask = selectableTargets;
    theSecondTarget = chosenTarget;
    thisSecondGroup = chosenTargetGroup;
    targetMode = theFirstMode;
    selectableTargets = firstMask;
    chosenTarget = firstTarget;
    chosenAction = ownFirstAction;
    chosenEntry = theFirstEntry;
    chosenTargetGroup = firstGroup;
    GiveBattleCommand();
    targetMode = secondModeValue;
    selectableTargets = ownSecondMask;
    chosenTarget = theSecondTarget;
    chosenAction = theSecondAction;
    chosenEntry = secondEntry;
    chosenTargetGroup = thisSecondGroup;
    GiveBattleCommand();
}

/* WHAT IT DOES: Prepares the window with the commands of a manipulated enemy.
 * HOW: Clears its cursor: one column of three rows that goes round. Clears the kind of command
 *      and the double choice.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CEC31 ff7 StartManipulateWindow */
void StartManipulateWindow(void)
{
    doubleChoiceStep = 0;
    battleMenuCursors[0].manipulateColumn = 0;
    battleMenuCursors[0].manipulateRow = 0;
    battleMenuCursors[0].manipulateFirstColumn = 0;
    battleMenuCursors[0].manipulateFirstRow = 0;
    battleMenuCursors[0].manipulateVisibleColumns = 1;
    battleMenuCursors[0].manipulateTotalColumns = 1;
    battleMenuCursors[0].manipulateVisibleRows = 3;
    battleMenuCursors[0].manipulateTotalRows = 3;
    battleMenuCursors[0].manipulateColumnWrap = 0;
    battleMenuCursors[0].manipulateRowWrap = 1;
    battleMenuCursors[0].manipulateColumnStep = 0;
    battleMenuCursors[0].manipulateRowStep = 0;
    battleMenuCursors[0].manipulateScrollState = 0;
    battleMenuCursors[0].manipulateCanPage = 0;
    commandMenuKind = 0;
    ignoresCover = 1;
    commandSoundPlayed = 0;
}

/* WHAT IT DOES: Lets the player choose what a manipulated enemy does.
 * HOW: Moves the cursor in the list of the enemy. Button 32 takes an entry that is not refused
 *      as command 32, with all living enemies as targets, and goes on to the choice of a
 *      target. An entry that is refused only gives the error sound.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CECDE ff7 RunManipulateWindow */
void RunManipulateWindow(void)
{
    int entry;
    int notUsed[5];
    ManipulatedCommand *enemyCommands;
    MenuCursor *cursor;

    if (!commandSoundPlayed) {
        PlaySoundEffect(2);
        commandSoundPlayed = 1;
    }
    cursor = (MenuCursor *)&battleMenuCursors[0].manipulateColumn;
    enemyCommands = (ManipulatedCommand *)(manipulatedEnemy * 96 + (int)enemyCommandLists);
    if (battleInputWindow == 19 && !battleButtonUsed) {
        MoveMenuCursor(cursor);
        if (IsMenuButtonRepeated(32)) {
            battleButtonUsed = 1;
            entry = cursor->row + cursor->firstRow;
            if (!(enemyCommands[entry].restrictions & 2)) {
                PlaySoundEffect(1);
                chosenCommand = 32;
                chosenAction = enemyCommands[entry].action;
                selectableTargets = livingEnemies;
                switch (enemyCommands[entry].menuKind) {
                case 0:
                    targetReturnWindow = 19;
                    battleInputWindow = 0;
                    chosenTargetFlags = enemyCommands[entry].targetFlags;
                    StartTargetChoice();
                }
            } else {
                PlaySoundEffect(3);
            }
        }
    }
}

/* WHAT IT DOES: Does nothing. Stands in a table of routines for closed windows that nothing
 *      reads.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CEE0D ff7 EndManipulateWindow */
void EndManipulateWindow(void)
{
}

/* WHAT IT DOES: Does nothing. It is the start routine of the windows that need no preparation.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CEE12 ff7 StartPlainWindow */
void StartPlainWindow(void)
{
}

/* WHAT IT DOES: Does nothing. Stands in a table of routines for closed windows that nothing
 *      reads.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CEE17 ff7 EndPlainWindow */
void EndPlainWindow(void)
{
}

/* WHAT IT DOES: Does nothing. It is the routine of the windows that take no input.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CEE1C ff7 RunPlainWindow */
void RunPlainWindow(void)
{
}

/* WHAT IT DOES: Does nothing. It is the start routine of the window that shows HP, MP or status
 *      while a target is chosen.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CEE21 ff7 StartTargetInfoWindow */
void StartTargetInfoWindow(void)
{
}

/* WHAT IT DOES: Does nothing. It is the routine of the window that shows HP, MP or status while
 *      a target is chosen.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CEE26 ff7 RunTargetInfoWindow */
void RunTargetInfoWindow(void)
{
}

/* WHAT IT DOES: Does nothing. Stands in a table of routines for closed windows that nothing
 *      reads.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CEE2B ff7 EndTargetInfoWindow */
void EndTargetInfoWindow(void)
{
}

/* WHAT IT DOES: Does nothing. It is the start routine of the window with the party's HP, MP and
 *      gauges.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CEE30 ff7 StartStatusWindow */
void StartStatusWindow(void)
{
}

/* WHAT IT DOES: Runs the window that is always there: it opens the command window for the next
 *      actor and closes the windows of an actor that lost its turn.
 * HOW: Plays a sound when a limit break becomes ready. Button 2 switches the marks over the
 *      enemies, button 256 the help window. Moves the shown HP and MP on. Unless the arena
 *      window is up, asks for the first actor in line: a number from 4 on is a manipulated
 *      enemy and opens its window, any other the command window. When the first actor is
 *      another one than the open window belongs to, all windows are closed; the reels of Tifa
 *      and Cait Sith also stop their sound.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CEE35 ff7 RunStatusWindow */
void RunStatusWindow(void)
{
    s16 newlyReady;
    int notUsed[2];
    s16 i;
    int unused;
    s16 myReadyActor;

    if (limitReadyMembers != limitReadyBefore) {
        newlyReady = limitReadyMembers ^ limitReadyBefore;
        newlyReady &= limitReadyMembers;
        if (newlyReady) {
            PlaySoundEffect(2);
        }
        for (i = 0; i < 3; i++) {
            if (newlyReady & 1 << i) {
                AnnounceLimitReady(partyMembers[i]);
            }
        }
    }
    limitReadyBefore = limitReadyMembers;
    if (IsMenuButtonRepeated(2)) {
        partyFieldFlags ^= 0x40;
    }
    if (IsMenuButtonRepeated(256)) {
        optionFlags ^= 0x4000;
    }
    StepShownHpAndMp();
    if (!arenaWindowState) {
        myReadyActor = GetFirstReadyActor();
        if ((myReadyActor & 0xff) != 255 && (!commandWindowState && !manipulateWindowState)) {
            if ((myReadyActor & 0xff) >= 4) {
                manipulatedEnemy = (myReadyActor & 0xff) - 4;
                battleInputWindow = 19;
                OpenBattleWindow(-1, -1, 19);
            } else {
                commandMember = myReadyActor & 0xff;
                battleInputWindow = 1;
                OpenBattleWindow(-1, -1, 1);
            }
        }
        if (commandWindowState && ((myReadyActor & 0xff) == 255 || (myReadyActor & 0xff) != commandMember)) {
            for (i = 1; i < 32; i++) {
                if (battleWindowStates[i]) {
                    CloseBattleWindow(i);
                    if (i == 27 || i == 26) {
                        PlayBattleSoundVoice4(483);
                    }
                }
            }
            battleInputWindow = 0xffff;
        }
        if (manipulateWindowState && ((myReadyActor & 0xff) == 255 || (myReadyActor & 0xff) != manipulatedEnemy + 4)) {
            for (i = 1; i < 32; i++) {
                if (battleWindowStates[i]) {
                    CloseBattleWindow(i);
                }
            }
            battleInputWindow = 0xffff;
        }
    }
}

/* WHAT IT DOES: Does nothing. Stands in a table of routines for closed windows that nothing
 *      reads.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CF0DD ff7 EndStatusWindow */
void EndStatusWindow(void)
{
}

/* WHAT IT DOES: Prepares the window in which the player chooses how much gil to throw.
 * HOW: Starts with all the party's gil, but at most 600,000.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CF0E2 ff7 StartCoinWindow */
void StartCoinWindow(void)
{
    gilToThrow = partyGil;
    if (gilToThrow > 0x927c0) {
        gilToThrow = 0x927c0;
    }
}

/* WHAT IT DOES: Lets the player set the amount of gil to throw.
 * HOW: Right and left change it by 1,000, up and down by 10,000. It stays between 0 and 600,000
 *      and within the party's gil. Button 32 takes it, in tens of gil, and goes on to the
 *      choice of a target with targeting flags 23. Button 64 goes back to the commands.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CF107 ff7 RunCoinWindow */
void RunCoinWindow(void)
{
    int cursorPlace;

    cursorPlace = commandMember * 0x700 + (int)battleCoinCursors;
    if (battleInputWindow == 20 && !battleButtonUsed) {
        if (IsMenuButtonRepeated(32)) {
            battleButtonUsed = 1;
            battleInputWindow = 0;
            targetReturnWindow = 20;
            chosenTargetFlags = 23;
            chosenAction = gilToThrow / 10;
            StartTargetChoice();
        } else {
            if (IsMenuButtonRepeated(64)) {
                battleButtonUsed = 1;
                battleInputWindow = 1;
                CloseBattleWindow(20);
                PlaySoundEffect(4);
            } else {
                if (IsMenuButtonRepeated(0x2000)) {
                    gilToThrow += 1000;
                } else {
                    if (IsMenuButtonRepeated(0x8000)) {
                        gilToThrow -= 1000;
                    } else {
                        if (IsMenuButtonRepeated(0x1000)) {
                            gilToThrow += 0x2710;
                        } else {
                            if (IsMenuButtonRepeated(0x4000)) {
                                gilToThrow -= 0x2710;
                            }
                        }
                    }
                }
                if (gilToThrow & ~0x7fffffff) {
                    gilToThrow = 0;
                }
                if (gilToThrow > 0x927c0) {
                    gilToThrow = 0x927c0;
                }
                if (gilToThrow > partyGil) {
                    gilToThrow = partyGil;
                }
            }
        }
    }
}

/* WHAT IT DOES: Does nothing. Stands in a table of routines for closed windows that nothing
 *      reads.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CF2A3 ff7 EndCoinWindow */
void EndCoinWindow(void)
{
}

/* WHAT IT DOES: Prepares the command window of a party member.
 * HOW: Refreshes the commands of the member and makes the window as wide as its columns need,
 *      four commands to a column. Puts the cursor back on the first command unless the option
 *      to remember it is set.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CF2A8 ff7 StartCommandWindow */
void StartCommandWindow(void)
{
    s16 columnCount;
    MenuCursor *cursor;

    commandSoundPlayed = 0;
    RefreshActorMenu(commandMember, 0);
    columnCount = memberStats[commandMember].commandColumns;
    cursor = &battleMenuCursors[commandMember];
    battleWindows->commandWidth = commandWindowWidths[columnCount - 1];
    battleWindows->commandRight = commandWindowWidths[columnCount - 1];
    if (!cursorRemembered) {
        cursor->column = 0;
        cursor->row = 0;
        cursor->firstColumn = 0;
        cursor->firstRow = 0;
    }
    cursor->visibleColumns = columnCount;
    cursor->visibleRows = 4;
    cursor->totalColumns = columnCount;
    cursor->totalRows = 4;
    cursor->columnWrap = 0;
    cursor->rowWrap = 1;
    cursor->columnStep = 0;
    cursor->rowStep = 0;
    cursor->scrollState = 0;
}

/* WHAT IT DOES: Lets the player choose the command of a party member.
 * HOW: Moves the cursor and steps on over empty places, at most twenty times. Left at the first
 *      column opens Change, right at the last one Defend. Button 32 takes a command that is not
 *      refused; the kind of its menu decides what follows: a target (0, or 7 for targets that
 *      are not covered), magic (1, or 8 twice), summons (2, or 9 twice), items (3, or 10
 *      twice), enemy skills (4), throwing (5), limit breaks (6). Kind 11 is Coin and Throw in
 *      one place, which take turns every 64 steps. A limit opens the reels for Tifa and for
 *      Cait Sith's second level, else the list.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CF3BA ff7 RunCommandWindow */
void RunCommandWindow(void)
{
    s16 oldRow;
    s16 oldColumn;
    int thisTries;
    s16 curRowMove;
    s16 columnMove;
    MemberCommand *theCommands;
    MenuCursor *cursor;

    RefreshActorMenu(commandMember, 0);
    if (!commandSoundPlayed) {
        PlaySoundEffect(2);
        commandSoundPlayed = 1;
    }
    cursor = &battleMenuCursors[commandMember];
    theCommands = (MemberCommand *)(commandMember * 0x440 + (int)partyCommandMenus);
    if (battleInputWindow == 1 && !battleButtonUsed) {
        oldColumn = cursor->column;
        oldRow = cursor->row;
        MoveMenuCursor(cursor);
        columnMove = cursor->column - oldColumn;
        curRowMove = cursor->row - oldRow;
        for (thisTries = 0; thisTries < 20; thisTries++) {
            if (theCommands[cursor->row + cursor->column * 4].command != 255) {
                break;
            }
            cursor->row += curRowMove;
            cursor->column += columnMove;
            cursor->row &= 3;
            cursor->column %= memberStats[commandMember].commandColumns;
        }
        if (cursor->column == oldColumn && IsMenuButtonRepeated(0x8000)) {
            PlaySoundEffect(1);
            chosenCommand = 18;
            battleInputWindow = 2;
            if (isLowResolution != 1) {
                OpenBattleWindow(battleWindows->commandX - 96, cursor->row * 24 + 338, 2);
            } else {
                OpenBattleWindow(battleWindows->commandX - 48, cursor->row * 12 + 169, 2);
            }
            battleButtonUsed = 1;
        } else {
            if (cursor->column == oldColumn && IsMenuButtonRepeated(0x2000)) {
                PlaySoundEffect(1);
                chosenCommand = 19;
                battleInputWindow = 3;
                if (isLowResolution != 1) {
                    OpenBattleWindow(battleWindows->commandX + battleWindows->commandWidth + (-16), cursor->row * 24 + 338, 3);
                } else {
                    OpenBattleWindow(battleWindows->commandX + battleWindows->commandWidth + (-8), cursor->row * 12 + 169, 3);
                }
                battleButtonUsed = 1;
            } else {
                if (IsMenuButtonRepeated(32)) {
                    ignoresCover = 1;
                    battleButtonUsed = 1;
                    if (!(theCommands[cursor->row + cursor->column * 4].restrictions & 2)) {
                        PlaySoundEffect(1);
                        commandMenuKind = theCommands[cursor->row + cursor->column * 4].menuKind;
                        chosenCommand = theCommands[cursor->row + cursor->column * 4].command;
                        selectableTargets = livingEnemies;
                        doubleChoiceStep = 0;
                        switch (commandMenuKind) {
                        case 0:
                            ignoresCover = 1;
                            targetReturnWindow = 1;
                            battleInputWindow = 0;
                            chosenTargetFlags = theCommands[cursor->row + cursor->column * 4].targetFlags;
                            StartTargetChoice();
                            break;
                        case 7:
                            ignoresCover = 0;
                            targetReturnWindow = 1;
                            battleInputWindow = 0;
                            chosenTargetFlags = theCommands[cursor->row + cursor->column * 4].targetFlags;
                            StartTargetChoice();
                            break;
                        case 8:
                            doubleChoiceStep = 1;
                        case 1:
                            battleInputWindow = 6;
                            OpenBattleWindow(-1, -1, 6);
                            break;
                        case 10:
                            doubleChoiceStep = 1;
                        case 3:
                            battleInputWindow = 5;
                            OpenBattleWindow(-1, -1, 5);
                            break;
                        case 9:
                            doubleChoiceStep = 1;
                        case 2:
                            battleInputWindow = 7;
                            battleButtonUsed = 1;
                            OpenBattleWindow(-1, -1, 7);
                            break;
                        case 4:
                            battleInputWindow = 4;
                            battleButtonUsed = 1;
                            OpenBattleWindow(-1, -1, 4);
                            break;
                        case 11:
                            if (battleMenuFrame & 0x40) {
                                battleInputWindow = 20;
                                battleButtonUsed = 1;
                                OpenBattleWindow(-1, -1, 20);
                            } else {
                                battleInputWindow = 5;
                                battleButtonUsed = 1;
                                commandMenuKind = 5;
                                chosenCommand = 8;
                                OpenBattleWindow(-1, -1, 5);
                            }
                            break;
                        case 5:
                            battleInputWindow = 5;
                            OpenBattleWindow(-1, -1, 5);
                            break;
                        case 6:
                            battleLimitMember = commandMember;
                            battleButtonUsed = 1;
                            if (partyMembers[commandMember] == 2) {
                                battleInputWindow = 27;
                                OpenBattleWindow(-1, -1, 27);
                                PlayBattleSoundVoice4(467);
                            } else if (partyMembers[commandMember] == 6) {
                                if (caitSithLimitLevel == 2) {
                                    battleInputWindow = 26;
                                    OpenBattleWindow(-1, -1, 26);
                                    PlayBattleSoundVoice4(467);
                                } else {
                                    battleInputWindow = 24;
                                    OpenBattleWindow(-1, -1, 24);
                                }
                            } else {
                                battleInputWindow = 24;
                                OpenBattleWindow(-1, -1, 24);
                            }
                        }
                    } else {
                        PlaySoundEffect(3);
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Does nothing. Stands in a table of routines for closed windows that nothing
 *      reads.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CF9E7 ff7 EndCommandWindow */
void EndCommandWindow(void)
{
}

/* WHAT IT DOES: Prepares the item list of the battle.
 * HOW: Sets the cursor for one column with three visible rows. Keeps the place unless the
 *      cursor is not remembered.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CF9EC ff7 StartItemWindow */
void StartItemWindow(void)
{
    BattleItemCursor *itemCursor;

    itemCursor = (BattleItemCursor *)(commandMember * 0x700 + (int)battleItemCursors);
    if (!cursorRemembered) {
        itemCursor->column = 0;
        itemCursor->row = 0;
        itemCursor->firstColumn = 0;
        itemCursor->firstRow = 0;
    }
    itemCursor->visibleColumns = 1;
    itemCursor->visibleRows = 3;
    itemCursor->totalColumns = 1;
    itemCursor->totalRows = battleItemRows * 2;
    itemCursor->columnWrap = 2;
    itemCursor->rowWrap = 0;
    itemCursor->columnStep = 0;
    itemCursor->rowStep = 0;
    itemCursor->scrollState = 0;
    itemCursor->canPage = 1;
}

/* WHAT IT DOES: Lets the player choose an item to use or to throw.
 * HOW: Waits one step after the items have changed. Button 32 takes the entry unless it is
 *      empty or refused: bit 2 refuses use, bit 8 throwing. Then goes on to the choice of a
 *      target, and opens the window with HP, MP or status when the item calls for one. Button
 *      64 goes back to the commands.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CFAA3 ff7 RunItemWindow */
void RunItemWindow(void)
{
    s16 index;
    BattleItem *itemPlacesNow;
    int refused;
    MenuCursor *cursor;

    itemPlacesNow = (BattleItem *)&battleItems[0].item;
    cursor = (MenuCursor *)(commandMember * 0x700 + (int)battleItemCursors);
    if (battleInputWindow == 5) {
        if (battleItemsChanged) {
            battleItemsChanged = 0;
            battleButtonUsed = 1;
        }
        if (!battleButtonUsed) {
            MoveMenuCursor(cursor);
            if (!cursor->scrollState) {
                if (IsMenuButtonRepeated(32)) {
                    battleButtonUsed = 1;
                    index = cursor->column + cursor->row + cursor->firstRow;
                    if (commandMenuKind == 3 || commandMenuKind == 10) {
                        refused = itemPlacesNow[index].restrictions & 2;
                    } else {
                        refused = itemPlacesNow[index].restrictions & 8;
                    }
                    if (!refused && itemPlacesNow[index].item != 0xffff) {
                        PlaySoundEffect(1);
                        chosenAction = itemPlacesNow[index].item;
                        chosenTargetFlags = itemPlacesNow[index].targetFlags;
                        chosenEntry = index;
                        StartTargetChoice();
                        battleInputWindow = 0;
                        targetReturnWindow = 5;
                        targetInfoKind = GetActionTargetInfoKind(4, itemPlacesNow[index].item);
                        if (targetInfoKind != -1) {
                            OpenBattleWindow(-1, -1, 21);
                        }
                    } else {
                        PlaySoundEffect(3);
                    }
                } else {
                    if (IsMenuButtonRepeated(64)) {
                        PlaySoundEffect(4);
                        battleButtonUsed = 1;
                        battleInputWindow = 1;
                        CloseBattleWindow(5);
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Does nothing. Stands in a table of routines for closed windows that nothing
 *      reads.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CFC90 ff7 EndItemWindow */
void EndItemWindow(void)
{
}

/* WHAT IT DOES: Prepares the magic list of a party member.
 * HOW: Sets the cursor for three columns and eighteen rows, three of them visible. Keeps the
 *      place unless the cursor is not remembered. Refreshes which spells can be used.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CFC95 ff7 StartMagicWindow */
void StartMagicWindow(void)
{
    BattleMagicCursor *magicCursor;

    magicCursor = (BattleMagicCursor *)(commandMember * 0x700 + (int)&battleMenuCursors[0].magicColumn);
    if (!cursorRemembered) {
        magicCursor->column = 0;
        magicCursor->row = 0;
        magicCursor->firstColumn = 0;
        magicCursor->firstRow = 0;
    }
    magicCursor->visibleColumns = 3;
    magicCursor->visibleRows = 3;
    magicCursor->totalColumns = 3;
    magicCursor->totalRows = 18;
    magicCursor->columnWrap = 2;
    magicCursor->rowWrap = 0;
    magicCursor->columnStep = 0;
    magicCursor->rowStep = 0;
    magicCursor->scrollState = 0;
    magicCursor->canPage = 1;
    RefreshActorMenu(commandMember, 1);
}

/* WHAT IT DOES: Lets the player choose a spell.
 * HOW: Refreshes the list, moves the cursor. Button 32 takes a spell that is there and not
 *      refused, goes on to the choice of a target and opens the window with HP, MP or status
 *      when the spell calls for one. Button 64 goes back to the commands. The part under `if
 *      (0)` never runs: it would open window 20 to choose between uses on all targets and
 *      fourfold uses.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CFD58 ff7 RunMagicWindow */
void RunMagicWindow(void)
{
    int entry;
    ChosenMagicEntry *spells;
    MenuCursor *cursor;
    int battleRecords;

    RefreshActorMenu(commandMember, 1);
    battleRecords = (int)memberBattleRecords;
    spells = (ChosenMagicEntry *)(commandMember * 0x440 + (int)memberMagicLists);
    cursor = (MenuCursor *)(commandMember * 0x700 + (int)&battleMenuCursors[0].magicColumn);
    if (battleInputWindow == 6 && !battleButtonUsed) {
        MoveMenuCursor(cursor);
        if (!cursor->scrollState) {
            if (IsMenuButtonRepeated(32)) {
                battleButtonUsed = 1;
                entry = cursor->column + cursor->row * 3 + cursor->firstRow * 3;
                if (!(spells[entry].stateFlags & 2) && spells[entry].spell != 255) {
                    PlaySoundEffect(1);
                    chosenAction = spells[entry].spell;
                    chosenTargetFlags = spells[entry].targetFlags;
                    chosenEntry = entry;
                    if (0) {
                        battleInputWindow = 20;
                        coinReturnWindow = 6;
                        OpenBattleWindow(-1, -1, 20);
                        chosenMagicUses = spells[entry].usesLeft;
                        chosenMagicRepeat = spells[entry].repeatLevel;
                        chosenMagicRules = spells[entry].stateFlags >> 2 & 3;
                    } else {
                        StartTargetChoice();
                        battleInputWindow = 0;
                        targetReturnWindow = 6;
                        targetInfoKind = GetActionTargetInfoKind(0, spells[entry].spell);
                        if (targetInfoKind != -1) {
                            OpenBattleWindow(-1, -1, 21);
                        }
                    }
                } else {
                    PlaySoundEffect(3);
                }
            } else {
                if (IsMenuButtonRepeated(64)) {
                    PlaySoundEffect(4);
                    battleButtonUsed = 1;
                    battleInputWindow = 1;
                    CloseBattleWindow(6);
                }
            }
        }
    }
}

/* WHAT IT DOES: Does nothing. Stands in a table of routines for closed windows that nothing
 *      reads.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CFF74 ff7 EndMagicWindow */
void EndMagicWindow(void)
{
}

/* WHAT IT DOES: Does nothing. It is the start routine of the Change window.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CFF79 ff7 StartChangeWindow */
void StartChangeWindow(void)
{
}

/* WHAT IT DOES: Runs the window of the Change command, which moves a member to the other row.
 * HOW: Button 32 gives the command; in the battle formations 3 to 8 it is refused with the
 *      error sound. Button 64, or right, goes back to the commands.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006CFF7E ff7 RunChangeWindow */
void RunChangeWindow(void)
{
    int canChange;

    switch (battleFormation) {
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        canChange = 0;
        break;
    default:
        canChange = 1;
    }
    if (battleInputWindow == 2 && !battleButtonUsed) {
        if (IsMenuButtonRepeated(32)) {
            if (canChange) {
                PlaySoundEffect(1);
                battleButtonUsed = 1;
                battleInputWindow = 0xffff;
                QueuePlayerCommand(commandMember, chosenCommand, chosenAction, selectableTargets);
                CloseBattleWindow(1);
                CloseBattleWindow(2);
            } else {
                PlaySoundEffect(3);
            }
        } else {
            if (IsMenuButtonRepeated(64) || IsMenuButtonRepeated(0x2000)) {
                PlaySoundEffect(4);
                battleButtonUsed = 1;
                battleInputWindow = 1;
                CloseBattleWindow(2);
            }
        }
    }
}

/* WHAT IT DOES: Does nothing. Stands in a table of routines for closed windows that nothing
 *      reads.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D008D ff7 EndChangeWindow */
void EndChangeWindow(void)
{
}

/* WHAT IT DOES: Does nothing. It is the start routine of the Defend window.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D0092 ff7 StartDefendWindow */
void StartDefendWindow(void)
{
}

/* WHAT IT DOES: Runs the window of the Defend command.
 * HOW: Button 32 gives the command and closes the menu. Button 64, or left, goes back to the
 *      commands.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D0097 ff7 RunDefendWindow */
void RunDefendWindow(void)
{
    if (battleInputWindow == 3 && !battleButtonUsed) {
        if (IsMenuButtonRepeated(32)) {
            PlaySoundEffect(1);
            battleButtonUsed = 1;
            battleInputWindow = 0xffff;
            QueuePlayerCommand(commandMember, chosenCommand, chosenAction, selectableTargets);
            CloseBattleWindow(3);
            CloseBattleWindow(1);
        } else {
            if (IsMenuButtonRepeated(64) || IsMenuButtonRepeated(0x8000)) {
                PlaySoundEffect(4);
                battleButtonUsed = 1;
                battleInputWindow = 1;
                CloseBattleWindow(3);
            }
        }
    }
}

/* WHAT IT DOES: Does nothing. Stands in a table of routines for closed windows that nothing
 *      reads.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D016A ff7 EndDefendWindow */
void EndDefendWindow(void)
{
}

/* WHAT IT DOES: Prepares the summon list of a party member.
 * HOW: Sets the cursor for one column of sixteen rows, three of them visible. Keeps the place
 *      unless the cursor is not remembered. Refreshes which summons can be used.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D016F ff7 StartSummonWindow */
void StartSummonWindow(void)
{
    BattleSummonCursor *summonCursor;

    summonCursor = (BattleSummonCursor *)(commandMember * 0x700 + (int)&battleMenuCursors[0].summonColumn);
    if (!cursorRemembered) {
        summonCursor->column = 0;
        summonCursor->row = 0;
        summonCursor->firstColumn = 0;
        summonCursor->firstRow = 0;
    }
    summonCursor->visibleColumns = 1;
    summonCursor->visibleRows = 3;
    summonCursor->totalColumns = 1;
    summonCursor->totalRows = 16;
    summonCursor->columnWrap = 2;
    summonCursor->rowWrap = 0;
    summonCursor->columnStep = 0;
    summonCursor->rowStep = 0;
    summonCursor->scrollState = 0;
    summonCursor->canPage = 1;
    RefreshActorMenu(commandMember, 2);
}

/* WHAT IT DOES: Lets the player choose a summon.
 * HOW: Refreshes the list, moves the cursor. Button 32 takes a summon that is there and not
 *      refused and goes on to the choice of a target. Button 64 goes back to the commands. The
 *      part after the `if (1)` never runs: it would open window 20 to choose between uses.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D0232 ff7 RunSummonWindow */
void RunSummonWindow(void)
{
    int entry;
    ChosenSummonEntry *summons;
    MenuCursor *cursor;
    int battleRecords;

    battleRecords = (int)memberBattleRecords;
    summons = (ChosenSummonEntry *)(commandMember * 0x440 + (int)memberSummonLists);
    cursor = (MenuCursor *)(commandMember * 0x700 + (int)&battleMenuCursors[0].summonColumn);
    RefreshActorMenu(commandMember, 2);
    if (battleInputWindow == 7 && !battleButtonUsed) {
        MoveMenuCursor(cursor);
        if (!cursor->scrollState) {
            if (IsMenuButtonRepeated(32)) {
                battleButtonUsed = 1;
                entry = cursor->column + cursor->row + cursor->firstRow;
                if (!(summons[entry].stateFlags & 2) && summons[entry].spell != 255) {
                    PlaySoundEffect(1);
                    chosenAction = summons[entry].spell;
                    chosenEntry = entry;
                    chosenTargetFlags = summons[entry].targetFlags;
                    if (1) {
                        StartTargetChoice();
                        battleInputWindow = 0;
                        targetReturnWindow = 7;
                    } else {
                        chosenMagicUses = summons[entry].usesLeft;
                        chosenMagicRepeat = summons[entry].repeatLevel;
                        battleInputWindow = 20;
                        coinReturnWindow = 7;
                        OpenBattleWindow(-1, -1, 20);
                    }
                } else {
                    PlaySoundEffect(3);
                }
            } else {
                if (IsMenuButtonRepeated(64)) {
                    PlaySoundEffect(4);
                    battleButtonUsed = 1;
                    battleInputWindow = 1;
                    CloseBattleWindow(7);
                }
            }
        }
    }
}

/* WHAT IT DOES: Does nothing. Stands in a table of routines for closed windows that nothing
 *      reads.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D03F7 ff7 EndSummonWindow */
void EndSummonWindow(void)
{
}

/* WHAT IT DOES: Prepares the enemy skill list of a party member.
 * HOW: Sets the cursor for two columns and twelve rows, three of them visible. Keeps the place
 *      unless the cursor is not remembered. Refreshes which skills can be used.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D03FC ff7 StartEnemySkillWindow */
void StartEnemySkillWindow(void)
{
    if (!cursorRemembered) {
        battleMenuCursors[commandMember].enemySkillColumn = 0;
        battleMenuCursors[commandMember].enemySkillRow = 0;
        battleMenuCursors[commandMember].enemySkillFirstColumn = 0;
        battleMenuCursors[commandMember].enemySkillFirstRow = 0;
    }
    battleMenuCursors[commandMember].enemySkillVisibleColumns = 2;
    battleMenuCursors[commandMember].enemySkillVisibleRows = 3;
    battleMenuCursors[commandMember].enemySkillTotalColumns = 2;
    battleMenuCursors[commandMember].enemySkillTotalRows = 12;
    battleMenuCursors[commandMember].enemySkillColumnWrap = 2;
    battleMenuCursors[commandMember].enemySkillRowWrap = 0;
    battleMenuCursors[commandMember].enemySkillColumnStep = 0;
    battleMenuCursors[commandMember].enemySkillRowStep = 0;
    battleMenuCursors[commandMember].enemySkillScrollState = 0;
    battleMenuCursors[commandMember].enemySkillCanPage = 1;
    RefreshActorMenu(commandMember, 3);
}

/* WHAT IT DOES: Lets the player choose an enemy skill.
 * HOW: Refreshes the list, moves the cursor. Button 32 takes a skill that is there and not
 *      refused and goes on to the choice of a target. Button 64 goes back to the commands, here
 *      without a sound.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D0568 ff7 RunEnemySkillWindow */
void RunEnemySkillWindow(void)
{
    int index;
    ChosenSkillEntry *skills;
    MenuCursor *cursor;
    int battleRecords;

    RefreshActorMenu(commandMember, 3);
    battleRecords = (int)memberBattleRecords;
    skills = (ChosenSkillEntry *)(commandMember * 0x440 + (int)memberEnemySkillLists);
    cursor = (MenuCursor *)(commandMember * 0x700 + (int)&battleMenuCursors[0].enemySkillColumn);
    if (battleInputWindow == 4 && !battleButtonUsed) {
        MoveMenuCursor(cursor);
        if (!cursor->scrollState) {
            if (IsMenuButtonRepeated(32)) {
                battleButtonUsed = 1;
                index = cursor->column + cursor->row * 2 + cursor->firstRow * 2;
                if (!(skills[index].stateFlags & 2) && skills[index].spell != 255) {
                    PlaySoundEffect(1);
                    chosenAction = skills[index].spell;
                    chosenTargetFlags = skills[index].targetFlags;
                    chosenEntry = index;
                    StartTargetChoice();
                    battleInputWindow = 0;
                    targetReturnWindow = 4;
                } else {
                    PlaySoundEffect(3);
                }
            } else {
                if (IsMenuButtonRepeated(64)) {
                    battleButtonUsed = 1;
                    battleInputWindow = 1;
                    CloseBattleWindow(4);
                }
            }
        }
    }
}

/* WHAT IT DOES: Does nothing. Stands in a table of routines for closed windows that nothing
 *      reads.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D06D5 ff7 EndEnemySkillWindow */
void EndEnemySkillWindow(void)
{
}

/* WHAT IT DOES: Prepares the window with the limit breaks of a party member.
 * HOW: Takes the number of limit breaks and the window height that goes with it. The cursor
 *      goes round unless there is only one. Keeps the place unless the cursor is not
 *      remembered.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D06DA ff7 StartLimitWindow */
void StartLimitWindow(void)
{
    s16 limitCount;
    OpenedLimitList *limits;
    BattleLimitCursor *limitCursor;

    limits = (OpenedLimitList *)(commandMember * 0x440 + (int)&memberStats[0].limitBreaks);
    limitCursor = (BattleLimitCursor *)(commandMember * 0x700 + (int)battleLimitCursors);
    limitCount = limits->limitCount;
    limitBreakCount = limitCount;
    if (partyMembers[battleLimitMember] == 255) {
        limitBreakCount = 1;
    }
    limitCount--;
    battleWindows->limitHeight = limitWindowHeights[limitCount];
    battleWindows->limitBottom = limitWindowHeights[limitCount] - 3;
    if (!cursorRemembered) {
        limitCursor->column = 0;
        limitCursor->row = 0;
        limitCursor->firstColumn = 0;
        limitCursor->firstRow = 0;
    }
    limitCursor->visibleColumns = 1;
    limitCursor->visibleRows = limitBreakCount;
    limitCursor->totalColumns = 1;
    limitCursor->totalRows = limitBreakCount;
    limitCursor->columnWrap = 0;
    if (limitBreakCount == 1) {
        limitCursor->rowWrap = 0;
    } else {
        limitCursor->rowWrap = 1;
    }
    limitCursor->columnStep = 0;
    limitCursor->rowStep = 0;
    limitCursor->scrollState = 0;
    limitCursor->canPage = 0;
}

/* WHAT IT DOES: Lets the player choose a limit break.
 * HOW: Button 32 takes the limit break under the cursor with its targeting flags and goes on to
 *      the choice of a target. Button 64 goes back to the commands.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D083E ff7 RunLimitWindow */
void RunLimitWindow(void)
{
    u8 *limits;
    int unused;
    MenuCursor *cursor;

    limits = (u8 *)(battleLimitMember * 0x440 + (int)&memberStats[0].limitBreaks);
    cursor = (MenuCursor *)(battleLimitMember * 0x700 + (int)battleLimitCursors);
    if (battleInputWindow == 24 && !battleButtonUsed) {
        MoveMenuCursor(cursor);
        if (IsMenuButtonRepeated(32)) {
            PlaySoundEffect(1);
            chosenTargetFlags = limits[cursor->row + 3];
            chosenAction = limits[cursor->row];
            chosenEntry = cursor->row;
            StartTargetChoice();
            battleInputWindow = 0;
            targetReturnWindow = 24;
            battleButtonUsed = 1;
        } else {
            if (IsMenuButtonRepeated(64)) {
                PlaySoundEffect(4);
                battleButtonUsed = 1;
                battleInputWindow = 1;
                CloseBattleWindow(24);
            }
        }
    }
}

/* WHAT IT DOES: Does nothing. Stands in a table of routines for closed windows that nothing
 *      reads.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D0946 ff7 EndLimitWindow */
void EndLimitWindow(void)
{
}

/* WHAT IT DOES: Prepares the window with Tifa's reels.
 * HOW: Only starts the reels.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D094B ff7 StartTifaReelWindow */
void StartTifaReelWindow(void)
{
    StartTifaReels();
}

/* WHAT IT DOES: Runs the window of Tifa's reels: gives the limit command when all have stopped.
 * HOW: The reels are stopped where they are drawn. When all stand, button 32 gives the command,
 *      keeps the results and closes the windows. Button 64 goes back to the commands as long as
 *      no reel is stopped.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D0955 ff7 RunTifaReelWindow */
void RunTifaReelWindow(void)
{
    TifaLimitEntry *limits;
    int unused;

    limits = (TifaLimitEntry *)(battleLimitMember * 0x440 + (int)&memberStats[0].limitBreaks);
    if (battleInputWindow == 27 && !battleButtonUsed) {
        if (IsMenuButtonRepeated(32)) {
            if (GetTifaReelState() == 2) {
                battleButtonUsed = 1;
                PlaySoundEffect(1);
                chosenTargetFlags = limits->targetFlags;
                chosenAction = limits->limitBreak;
                chosenEntry = 0;
                StartTargetChoice();
                GiveBattleCommand();
                StoreTifaReelResults();
                CloseBattleWindow(27);
                CloseBattleWindow(1);
            }
        } else {
            if (IsMenuButtonRepeated(64) && !GetTifaReelState()) {
                PlaySoundOnChannel(64, 4, 4);
                battleButtonUsed = 1;
                battleInputWindow = 1;
                CloseBattleWindow(27);
            }
        }
    }
}

/* WHAT IT DOES: Does nothing. Stands in a table of routines for closed windows that nothing
 *      reads.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D0A49 ff7 EndTifaReelWindow */
void EndTifaReelWindow(void)
{
}

/* WHAT IT DOES: Prepares the window with Cait Sith's slots.
 * HOW: Only starts the reels.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D0A4E ff7 StartCaitSlotWindow */
void StartCaitSlotWindow(void)
{
    StartCaitSlots();
}

/* WHAT IT DOES: Runs the window of Cait Sith's slots: gives the limit command when all reels
 *      have stopped.
 * HOW: The reels are stopped where they are drawn. When all stand, button 32 gives the command,
 *      keeps the results and closes the windows. Button 64 goes back to the commands as long as
 *      no reel is stopped.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D0A58 ff7 RunCaitSlotWindow */
void RunCaitSlotWindow(void)
{
    CaitSlotLimitEntry *limits;
    int unused;

    limits = (CaitSlotLimitEntry *)(battleLimitMember * 0x440 + (int)&memberStats[0].limitBreaks);
    if (battleInputWindow == 26 && !battleButtonUsed) {
        if (IsMenuButtonRepeated(32)) {
            battleButtonUsed = 1;
            if (GetCaitSlotState() == 2) {
                PlaySoundEffect(1);
                chosenTargetFlags = limits->targetFlags;
                chosenAction = limits->limitBreak;
                chosenEntry = 0;
                StartTargetChoice();
                GiveBattleCommand();
                StoreCaitSlotResults();
                CloseBattleWindow(26);
                CloseBattleWindow(1);
            }
        } else {
            if (IsMenuButtonRepeated(64) && !GetCaitSlotState()) {
                PlaySoundEffect(4);
                battleButtonUsed = 1;
                battleInputWindow = 1;
                CloseBattleWindow(26);
            }
        }
    }
}

/* WHAT IT DOES: Does nothing. Stands in a table of routines for closed windows that nothing
 *      reads.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D0B48 ff7 EndCaitSlotWindow */
void EndCaitSlotWindow(void)
{
}

/* WHAT IT DOES: Prepares the window of the Battle Square that comes up between two fights.
 * HOW: Sets a cursor for two answers side by side, closes the windows 1 to 27, starts with the
 *      step that praises the player, and takes the data of the next reel.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D0B4D ff7 StartArenaWindow */
void StartArenaWindow(void)
{
    int i;
    MenuCursor *cursor;

    cursor = (MenuCursor *)&battleMenuCursors[0].arenaColumn;
    InitMenuCursor(cursor, 0, 0, 2, 1, 0, 0, 2, 1, 0, 0, 1, 0, 0, 0);
    for (i = 1; i < 28; i++) {
        if (battleWindowStates[i]) {
            CloseBattleWindow(i);
        }
    }
    arenaStep = 5;
    LoadArenaReel();
}

/* WHAT IT DOES: Runs the window of the Battle Square between two fights: go on or stop, and the
 *      reel with the handicap.
 * HOW: Works in steps, each left with button 32: 5 the praise, 0 the question whether to go on,
 *      2 the word to start the slot, 1 the turning reel, 3 what it brought, 4 the end.
 *      Answering no to the question ends the challenge. After step 3 the prompt is answered
 *      with yes, the count of won fights goes up and is kept for the saved game.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D0BC8 ff7 RunArenaWindow */
void RunArenaWindow(void)
{
    MenuCursor *cursor;

    cursor = (MenuCursor *)&battleMenuCursors[0].arenaColumn;
    if (battleInputWindow == 28) {
        switch (arenaStep) {
        case 0:
            MoveMenuCursor(cursor);
            if (AreButtonsPressed(32)) {
                if (!battleMenuCursors[0].arenaColumn) {
                    StartArenaReel();
                    arenaStep = 2;
                } else {
                    AnswerBattlePrompt(0);
                }
            }
            break;
        case 1:
            if (AreButtonsPressed(32) && IsArenaReelStopped()) {
                arenaStep = 3;
            }
            break;
        case 2:
            if (AreButtonsPressed(32)) {
                PlayBattleSoundVoice4(467);
                arenaStep = 1;
            }
            break;
        case 3:
            if (AreButtonsPressed(32)) {
                AnswerBattlePrompt(1);
                CloseBattleWindow(28);
                savedArenaFights = arenaFightsWon;
                arenaFightsWon++;
                arenaStep = 4;
            }
            break;
        case 5:
            if (AreButtonsPressed(32)) {
                arenaStep = 0;
            }
        }
    }
}

/* WHAT IT DOES: Does nothing. Stands in a table of routines for closed windows that nothing
 *      reads.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D0CFF ff7 EndArenaWindow */
void EndArenaWindow(void)
{
}

/* WHAT IT DOES: Prepares the window that asks whether the player is worried about the other
 *      members.
 * HOW: Sets a cursor for two answers side by side and closes all windows but this one and the
 *      status window.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D0D04 ff7 StartWorryWindow */
void StartWorryWindow(void)
{
    int i;
    MenuCursor *cursor;

    cursor = (MenuCursor *)&battleMenuCursors[0].worryColumn;
    InitMenuCursor(cursor, 0, 0, 2, 1, 0, 0, 2, 1, 0, 0, 1, 0, 0, 0);
    for (i = 1; i < 32; i++) {
        if (i == 9) {
            continue;
        }
        if (battleWindowStates[i]) {
            CloseBattleWindow(i);
        }
    }
    worryWindowOpen = 1;
}

/* WHAT IT DOES: Lets the player answer whether he is worried about the other members.
 * HOW: Button 32 takes the answer: 1 for the left one, "a little", 0 for the right one. Then
 *      closes the window.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D0D85 ff7 RunWorryWindow */
void RunWorryWindow(void)
{
    MenuCursor *cursor;

    cursor = (MenuCursor *)&battleMenuCursors[0].worryColumn;
    if (battleInputWindow == 9) {
        MoveMenuCursor(cursor);
        if (AreButtonsPressed(32)) {
            if (!battleMenuCursors[0].worryColumn) {
                AnswerBattlePrompt(1);
            } else {
                AnswerBattlePrompt(0);
            }
            CloseBattleWindow(9);
            worryWindowOpen = 0;
        }
    }
}

/* WHAT IT DOES: Lets a window that opens grow by one step.
 * HOW: Adds a fifth of its size each step, for the status window a 45th of the width and one
 *      line. When it is larger than its full size both ways, the window runs. The opening stays
 *      in the middle.
 * Entry: the number of the window.
 * Exit: nothing. */
/* @implements 0x006D0DED ff7 GrowBattleWindow */
void GrowBattleWindow(s16 window)
{
    if (!window) {
        *(s16 *)((char *)battleWindows + window * 152 + 12) += *(s16 *)((char *)battleWindows + window * 152 + 4) / 45;
        (*(s16 *)((char *)battleWindows + window * 152 + 14))++;
    } else {
        *(s16 *)((char *)battleWindows + window * 152 + 12) += *(s16 *)((char *)battleWindows + window * 152 + 4) / 5;
        *(s16 *)((char *)battleWindows + window * 152 + 14) += *(s16 *)((char *)battleWindows + window * 152 + 6) / 5;
    }
    if (*(s16 *)((char *)battleWindows + window * 152 + 12) > *(s16 *)((char *)battleWindows + window * 152 + 4) && *(s16 *)((char *)battleWindows + window * 152 + 14) > *(s16 *)((char *)battleWindows + window * 152 + 6)) {
        battleWindowStates[window] = 2;
    }
    if (*(s16 *)((char *)battleWindows + window * 152 + 12) > *(s16 *)((char *)battleWindows + window * 152 + 4)) {
        *(s16 *)((char *)battleWindows + window * 152 + 12) = *(s16 *)((char *)battleWindows + window * 152 + 4);
    }
    if (*(s16 *)((char *)battleWindows + window * 152 + 14) > *(s16 *)((char *)battleWindows + window * 152 + 6)) {
        *(s16 *)((char *)battleWindows + window * 152 + 14) = *(s16 *)((char *)battleWindows + window * 152 + 6);
    }
    *(s16 *)((char *)battleWindows + window * 152 + 8) = *(s16 *)((char *)battleWindows + window * 152 + 4) / 2 - *(s16 *)((char *)battleWindows + window * 152 + 12) / 2;
    *(s16 *)((char *)battleWindows + window * 152 + 10) = *(s16 *)((char *)battleWindows + window * 152 + 6) / 2 - *(s16 *)((char *)battleWindows + window * 152 + 14) / 2;
}

/* WHAT IT DOES: Lets a window that closes shrink by one step.
 * HOW: Takes a quarter of its size away each step and keeps the opening in the middle, at least
 *      1 by 1. The window is closed when nothing is left of both sides.
 * Entry: the number of the window.
 * Exit: nothing. */
/* @implements 0x006D10B0 ff7 ShrinkBattleWindow */
void ShrinkBattleWindow(s16 window)
{
    *(s16 *)((char *)battleWindows + window * 152 + 12) -= *(s16 *)((char *)battleWindows + window * 152 + 4) / 4;
    *(s16 *)((char *)battleWindows + window * 152 + 14) -= *(s16 *)((char *)battleWindows + window * 152 + 6) / 4;
    if (*(s16 *)((char *)battleWindows + window * 152 + 12) < 1 && *(s16 *)((char *)battleWindows + window * 152 + 14) < 1) {
        battleWindowStates[window] = 0;
    }
    if (*(s16 *)((char *)battleWindows + window * 152 + 12) < 1) {
        *(s16 *)((char *)battleWindows + window * 152 + 12) = 1;
    }
    if (*(s16 *)((char *)battleWindows + window * 152 + 14) < 1) {
        *(s16 *)((char *)battleWindows + window * 152 + 14) = 1;
    }
    *(s16 *)((char *)battleWindows + window * 152 + 8) = *(s16 *)((char *)battleWindows + window * 152 + 4) / 2 - *(s16 *)((char *)battleWindows + window * 152 + 12) / 2;
    *(s16 *)((char *)battleWindows + window * 152 + 10) = *(s16 *)((char *)battleWindows + window * 152 + 6) / 2 - *(s16 *)((char *)battleWindows + window * 152 + 14) / 2;
}

/* WHAT IT DOES: Marks all windows of the battle menu as closed.
 * HOW: Sets the 32 states to 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D127C ff7 ClearBattleWindows */
void ClearBattleWindows(void)
{
    s16 window;

    for (window = 0; window < 32; window++) {
        battleWindowStates[window] = 0;
    }
}

/* WHAT IT DOES: Runs the windows of the battle menu for one frame, and the choice of a target
 *      while no window takes the input.
 * HOW: Closes all windows when the member of the command window has left the party. Button 16
 *      passes the turn to the next ready actor. State 1 of a window opens it, 2 runs its own
 *      routine from battleWindowRunners, 3 closes it; 0 is a closed one. Window 28 runs always,
 *      the others only while the state of window 28 is 0. While a target is chosen, button 32
 *      confirms: with menu kind 10, and with 3 or 5 when the command is not a double one, the
 *      entry's count goes down and the entry is emptied (0xFFFF) at 0. The first of two choices
 *      is put aside and its list comes back; after the second both are given. Button 64
 *      cancels, and gives back an item that the first of two choices took.
 * Entry: nothing.
 * Exit: nothing; battleInputWindow is the window that has the input next, battleButtonUsed is
 *        set when a button was used. */
/* @implements 0x006D12AE ff7 UpdateBattleMenu */
void UpdateBattleMenu(void)
{
    int ownUnused;
    BattleItem *itemPlaces;
    s16 i;
    ConfirmedItemCursor *itemCursor;

    if (commandWindowState && partyMembers[commandMember] == 255) {
        for (i = 1; i < 32; i++) {
            if (battleWindowStates[i]) {
                CloseBattleWindow(i);
            }
        }
    }
    itemCursor = (ConfirmedItemCursor *)(commandMember * 0x700 + (int)battleItemCursors);
    itemPlaces = (BattleItem *)&battleItems[0].item;
    if (AreButtonsHeld(128)) {
        battleButtonUsed = 1;
    } else {
        battleButtonUsed = 0;
    }
    if (!battleButtonUsed && ((commandWindowState == 2 || manipulateWindowState == 2) && (caitSlotWindowState != 2 && (tifaReelWindowState != 2 && AreButtonsPressed(16))))) {
        PlaySoundEffect(1);
        MoveReadyActorToEnd();
        battleButtonUsed = 1;
        battleInputWindow = 0xffff;
        for (i = 1; i < 32; i++) {
            if (battleWindowStates[i]) {
                CloseBattleWindow(i);
            }
        }
    }
    for (i = 0; i < 32; i++) {
        switch ((u32)battleWindowStates[i]) {
        case 1:
            GrowBattleWindow(i);
            break;
        case 2:
            if (i == 28) {
                ((int (*)())battleWindowRunners[i])();
            } else if (!arenaWindowState) {
                ((int (*)())battleWindowRunners[i])();
            }
            break;
        case 3:
            ShrinkBattleWindow(i);
            break;
        case 0:
            break;
        }
    }
    if (!battleInputWindow) {
        RefreshSelectableTargets();
        UpdateTargetChoice();
        targetNotAllowed = 0;
        if (!(selectableTargets & 1 << pointedActor)) {
            targetNotAllowed = 1;
        }
        if (battleItemsChanged && (commandMenuKind == 10 || (commandMenuKind == 3 || commandMenuKind == 5))) {
            battleItemsChanged = 0;
            battleInputWindow = targetReturnWindow;
            pointerNeedsErase = 1;
            battleButtonUsed = 1;
            if (targetInfoWindowState) {
                CloseBattleWindow(21);
            }
        } else if (!battleButtonUsed) {
            if (IsMenuButtonRepeated(32)) {
                if (cinematicEffectActive || targetNotAllowed) {
                    PlaySoundEffect(3);
                    battleButtonUsed = 1;
                } else if (doubleChoiceStep) {
                    if (doubleChoiceStep == 2) {
                        if (commandMenuKind == 10) {
                            itemPlaces[itemCursor->row + itemCursor->firstRow].count--;
                            if (!itemPlaces[itemCursor->row + itemCursor->firstRow].count) {
                                itemPlaces[itemCursor->row + itemCursor->firstRow].item = 0xffff;
                            }
                        }
                        GiveDoubleBattleCommand();
                    } else {
                        if (commandMenuKind == 10) {
                            itemPlaces[itemCursor->row + itemCursor->firstRow].count--;
                            if (!itemPlaces[itemCursor->row + itemCursor->firstRow].count) {
                                itemPlaces[itemCursor->row + itemCursor->firstRow].item = 0xffff;
                            }
                        }
                        doubleChoiceStep++;
                        firstChoiceAction = chosenAction;
                        firstChoiceEntry = chosenEntry;
                        firstChoiceMode = targetMode;
                        firstChoiceMask = selectableTargets;
                        firstChoiceTarget = chosenTarget;
                        firstChoiceGroup = chosenTargetGroup;
                        battleInputWindow = targetReturnWindow;
                        pointerNeedsErase = 1;
                        battleButtonUsed = 1;
                        if (targetInfoWindowState) {
                            CloseBattleWindow(21);
                        }
                    }
                } else {
                    if (commandMenuKind == 3 || (commandMenuKind == 10 || commandMenuKind == 5)) {
                        itemPlaces[itemCursor->row + itemCursor->firstRow].count--;
                        if (!itemPlaces[itemCursor->row + itemCursor->firstRow].count) {
                            itemPlaces[itemCursor->row + itemCursor->firstRow].item = 0xffff;
                        }
                    }
                    GiveBattleCommand();
                }
            } else {
                if (IsMenuButtonRepeated(64)) {
                    if (doubleChoiceStep == 2 && commandMenuKind == 10) {
                        if (!itemPlaces[firstChoiceEntry].count) {
                            itemPlaces[firstChoiceEntry].item = firstChoiceAction;
                        }
                        itemPlaces[firstChoiceEntry].count++;
                        if (itemPlaces[firstChoiceEntry].count > 99) {
                            itemPlaces[firstChoiceEntry].count = 99;
                        }
                    }
                    PlaySoundEffect(4);
                    battleInputWindow = targetReturnWindow;
                    pointerNeedsErase = 1;
                    battleButtonUsed = 1;
                    if (targetInfoWindowState) {
                        CloseBattleWindow(21);
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Sets the start values of the battle menu for a new battle.
 * HOW: Clears the count of won arena fights and picks the row of reels of the arena from the
 *      lower seven bits of the play time. No window has the input, all are closed. Reads from
 *      the options whether the cursor is remembered.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D18D6 ff7 InitBattleMenu */
void InitBattleMenu(void)
{
    int unused;

    menuDrawFlag = 1;
    arenaFightsWon = 0;
    arenaReelRow = playSeconds & 0x7f;
    clearedMenuValueB = 0;
    StepShownHpAndMp();
    limitReadyBefore = limitReadyMembers;
    battleMenuStarting = 1;
    battleInputWindow = 0xffff;
    ClearBattleWindows();
    if (battleMenuStarting) {
        battleMenuStarting = 0;
    }
    battlePaused = 0;
    isBattlePaused = 0;
    limitReadyMembersShown = limitReadyMembers;
    cursorRemembered = optionFlags >> 4 & 3;
}

/* WHAT IT DOES: Draws a time in seconds as minutes and seconds, in the battle.
 * HOW: Draws the colon first, one of two pictures by the lowest bit of the time, so it blinks.
 *      Then takes the four digits with the divisors 600, 60, 10 and 1 and writes four vertices
 *      for each. The time stops at 5999 (99:59). One half is for the 640 by 480 screen, the
 *      other for the 320 by 240 one.
 * Entry: a value that is not used, x and y (x is doubled for the larger screen), the time in
 *        seconds.
 * Exit: nothing; the vertices are added to a list that battleResources points to. */
/* @implements 0x006D196B ff7 DrawBattleTimer */
void DrawBattleTimer(int notUsed, int xArg, int yArg, int seconds)
{
    ScreenVertex *oneSmallDigitLowerRight;
    ScreenVertex *thisSmallDigitUpperRight;
    ScreenVertex *smallDigitLowerLeft;
    ScreenVertex *thisTopLeftSmallDigit;
    ScreenVertex *bottomRightSmallColonHeld;
    ScreenVertex *theSmallColonUpperRight;
    TimerColonBottomLow *smallColonCorner;
    TimerColonTopLow *smallColonUpperLeft;
    ScreenVertex *digitLowerRight;
    ScreenVertex *topRightDigit;
    ScreenVertex *digitLowerLeft;
    ScreenVertex *thisDigitUpperLeft;
    ScreenVertex *bottomRightColon;
    ScreenVertex *colonUpperRightHere;
    TimerColonBottom *colonLowerLeft;
    TimerColonTop *topLeftColon;
    int digit;
    float colonX;
    float theSizeV;
    float widthU;
    int iNow;
    float pictureVNow;
    float onePictureU;
    int unused[4];

    if (!IsMenuDrawing()) {
        return;
    }
    if (isLowResolution != 1) {
        xArg *= 2;
        if (ReserveSpritePrimitives(5, (DrawingList *)*(int *)((char *)battleResources + 44))) {
            colonX = (float)xArg + 64.0f;
            onePictureU = seconds & 1 ? 0.3125f : 0.25f;
            pictureVNow = 0.625f;
            widthU = 0.0625f;
            theSizeV = 0.1640625f;
            topLeftColon = (TimerColonTop *)*(int *)((char *)*(int *)((char *)battleResources + 44) + 112);
            topLeftColon->x = *(int *)&colonX;
            topLeftColon->y = (float)yArg;
            topLeftColon->z = 0x3dcccccd;
            topLeftColon->rhw = 0x3f800000;
            topLeftColon->colour = -0x7f000001;
            topLeftColon->specular = -0x1000000;
            topLeftColon->u = *(int *)&onePictureU;
            topLeftColon->v = *(int *)&pictureVNow;
            colonLowerLeft = (TimerColonBottom *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 32);
            colonLowerLeft->x = *(int *)&colonX;
            colonLowerLeft->y = (float)yArg + 42.0f;
            colonLowerLeft->z = 0x3dcccccd;
            colonLowerLeft->rhw = 0x3f800000;
            colonLowerLeft->colour = -0x7f000001;
            colonLowerLeft->specular = -0x1000000;
            colonLowerLeft->u = *(int *)&onePictureU;
            colonLowerLeft->v = pictureVNow + theSizeV;
            colonUpperRightHere = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 64);
            colonUpperRightHere->x = colonX + 16.0f;
            colonUpperRightHere->y = (float)yArg;
            colonUpperRightHere->z = 0x3dcccccd;
            colonUpperRightHere->rhw = 0x3f800000;
            colonUpperRightHere->colour = -0x7f000001;
            colonUpperRightHere->specular = -0x1000000;
            *(float *)&colonUpperRightHere->u = onePictureU + widthU;
            colonUpperRightHere->v = *(int *)&pictureVNow;
            bottomRightColon = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 96);
            bottomRightColon->x = colonX + 16.0f;
            bottomRightColon->y = (float)yArg + 42.0f;
            bottomRightColon->z = 0x3dcccccd;
            bottomRightColon->rhw = 0x3f800000;
            bottomRightColon->colour = -0x7f000001;
            bottomRightColon->specular = -0x1000000;
            *(float *)&bottomRightColon->u = onePictureU + widthU;
            *(float *)&bottomRightColon->v = pictureVNow + theSizeV;
            *(u8 *)*(int *)((char *)*(int *)((char *)battleResources + 44) + 120) = 12;
            *(int *)((char *)*(int *)((char *)battleResources + 44) + 124) = 12;
            *(int *)((char *)*(int *)((char *)battleResources + 44) + 112) += *(int *)((char *)*(int *)((char *)battleResources + 44) + 64);
            (*(int *)((char *)*(int *)((char *)battleResources + 44) + 120))++;
            if (seconds > 0x176f) {
                seconds = 0x176f;
            }
            for (iNow = 0; iNow < 4; iNow++) {
                digit = seconds / battleTimerDivisors[iNow];
                onePictureU = (float)(digit % 5 * 32 + 96) * 0.00390625f;
                pictureVNow = digit > 4 ? 0.8125f : 0.625f;
                widthU = 0.125f;
                thisDigitUpperLeft = (ScreenVertex *)*(int *)((char *)*(int *)((char *)battleResources + 44) + 112);
                thisDigitUpperLeft->x = (float)xArg;
                thisDigitUpperLeft->y = (float)yArg;
                thisDigitUpperLeft->z = 0x3dcccccd;
                thisDigitUpperLeft->rhw = 0x3f800000;
                thisDigitUpperLeft->colour = -0x7f000001;
                thisDigitUpperLeft->specular = -0x1000000;
                thisDigitUpperLeft->u = *(int *)&onePictureU;
                thisDigitUpperLeft->v = *(int *)&pictureVNow;
                digitLowerLeft = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 32);
                digitLowerLeft->x = (float)xArg;
                digitLowerLeft->y = (float)yArg + 42.0f;
                digitLowerLeft->z = 0x3dcccccd;
                digitLowerLeft->rhw = 0x3f800000;
                digitLowerLeft->colour = -0x7f000001;
                digitLowerLeft->specular = -0x1000000;
                digitLowerLeft->u = *(int *)&onePictureU;
                *(float *)&digitLowerLeft->v = pictureVNow + theSizeV;
                topRightDigit = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 64);
                topRightDigit->x = (float)xArg + 32.0f;
                topRightDigit->y = (float)yArg;
                topRightDigit->z = 0x3dcccccd;
                topRightDigit->rhw = 0x3f800000;
                topRightDigit->colour = -0x7f000001;
                topRightDigit->specular = -0x1000000;
                *(float *)&topRightDigit->u = onePictureU + widthU;
                topRightDigit->v = *(int *)&pictureVNow;
                digitLowerRight = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 96);
                digitLowerRight->x = (float)xArg + 32.0f;
                digitLowerRight->y = (float)yArg + 42.0f;
                digitLowerRight->z = 0x3dcccccd;
                digitLowerRight->rhw = 0x3f800000;
                digitLowerRight->colour = -0x7f000001;
                digitLowerRight->specular = -0x1000000;
                *(float *)&digitLowerRight->u = onePictureU + widthU;
                *(float *)&digitLowerRight->v = pictureVNow + theSizeV;
                *(u8 *)*(int *)((char *)*(int *)((char *)battleResources + 44) + 120) = 12;
                *(int *)((char *)*(int *)((char *)battleResources + 44) + 124) = 12;
                *(int *)((char *)*(int *)((char *)battleResources + 44) + 112) += *(int *)((char *)*(int *)((char *)battleResources + 44) + 64);
                (*(int *)((char *)*(int *)((char *)battleResources + 44) + 120))++;
                if (iNow == 1) {
                    xArg += 16;
                }
                seconds %= battleTimerDivisors[iNow];
                xArg += 32;
            }
        }
    } else {
        if (ReserveSpritePrimitives(5, (DrawingList *)*(int *)((char *)battleResources + 44))) {
            colonX = (float)xArg + 32.0f + (float)menuOriginX;
            yArg = yArg + menuOriginY + (-8);
            onePictureU = seconds & 1 ? 0.65625f : 0.625f;
            pictureVNow = 0.3125f;
            widthU = 0.03125f;
            theSizeV = 0.08203125f;
            smallColonUpperLeft = (TimerColonTopLow *)*(int *)((char *)*(int *)((char *)battleResources + 44) + 112);
            smallColonUpperLeft->x = *(int *)&colonX;
            smallColonUpperLeft->y = (float)yArg;
            smallColonUpperLeft->z = 0x3dcccccd;
            smallColonUpperLeft->rhw = 0x3f800000;
            smallColonUpperLeft->colour = -0x7f000001;
            smallColonUpperLeft->specular = -0x1000000;
            smallColonUpperLeft->u = *(int *)&onePictureU;
            smallColonUpperLeft->v = *(int *)&pictureVNow;
            smallColonCorner = (TimerColonBottomLow *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 32);
            smallColonCorner->x = *(int *)&colonX;
            smallColonCorner->y = (float)yArg + 21.0f;
            smallColonCorner->z = 0x3dcccccd;
            smallColonCorner->rhw = 0x3f800000;
            smallColonCorner->colour = -0x7f000001;
            smallColonCorner->specular = -0x1000000;
            smallColonCorner->u = *(int *)&onePictureU;
            smallColonCorner->v = pictureVNow + theSizeV;
            theSmallColonUpperRight = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 64);
            theSmallColonUpperRight->x = colonX + 8.0f;
            theSmallColonUpperRight->y = (float)yArg;
            theSmallColonUpperRight->z = 0x3dcccccd;
            theSmallColonUpperRight->rhw = 0x3f800000;
            theSmallColonUpperRight->colour = -0x7f000001;
            theSmallColonUpperRight->specular = -0x1000000;
            *(float *)&theSmallColonUpperRight->u = onePictureU + widthU;
            theSmallColonUpperRight->v = *(int *)&pictureVNow;
            bottomRightSmallColonHeld = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 96);
            bottomRightSmallColonHeld->x = colonX + 8.0f;
            bottomRightSmallColonHeld->y = (float)yArg + 21.0f;
            bottomRightSmallColonHeld->z = 0x3dcccccd;
            bottomRightSmallColonHeld->rhw = 0x3f800000;
            bottomRightSmallColonHeld->colour = -0x7f000001;
            bottomRightSmallColonHeld->specular = -0x1000000;
            *(float *)&bottomRightSmallColonHeld->u = onePictureU + widthU;
            *(float *)&bottomRightSmallColonHeld->v = pictureVNow + theSizeV;
            *(u8 *)*(int *)((char *)*(int *)((char *)battleResources + 44) + 120) = 12;
            *(int *)((char *)*(int *)((char *)battleResources + 44) + 124) = 12;
            *(int *)((char *)*(int *)((char *)battleResources + 44) + 112) += *(int *)((char *)*(int *)((char *)battleResources + 44) + 64);
            (*(int *)((char *)*(int *)((char *)battleResources + 44) + 120))++;
            if (seconds > 0x176f) {
                seconds = 0x176f;
            }
            for (iNow = 0; iNow < 4; iNow++) {
                digit = seconds / battleTimerDivisors[iNow];
                onePictureU = (float)(digit % 5 * 16 + 176) * 0.00390625f;
                pictureVNow = digit > 4 ? 0.40625f : 0.3125f;
                widthU = 0.0625f;
                thisTopLeftSmallDigit = (ScreenVertex *)*(int *)((char *)*(int *)((char *)battleResources + 44) + 112);
                thisTopLeftSmallDigit->x = (float)xArg + (float)menuOriginX;
                thisTopLeftSmallDigit->y = (float)yArg;
                thisTopLeftSmallDigit->z = 0x3dcccccd;
                thisTopLeftSmallDigit->rhw = 0x3f800000;
                thisTopLeftSmallDigit->colour = -0x7f000001;
                thisTopLeftSmallDigit->specular = -0x1000000;
                thisTopLeftSmallDigit->u = *(int *)&onePictureU;
                thisTopLeftSmallDigit->v = *(int *)&pictureVNow;
                smallDigitLowerLeft = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 32);
                smallDigitLowerLeft->x = (float)xArg + (float)menuOriginX;
                smallDigitLowerLeft->y = (float)yArg + 21.0f;
                smallDigitLowerLeft->z = 0x3dcccccd;
                smallDigitLowerLeft->rhw = 0x3f800000;
                smallDigitLowerLeft->colour = -0x7f000001;
                smallDigitLowerLeft->specular = -0x1000000;
                smallDigitLowerLeft->u = *(int *)&onePictureU;
                *(float *)&smallDigitLowerLeft->v = pictureVNow + theSizeV;
                thisSmallDigitUpperRight = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 64);
                thisSmallDigitUpperRight->x = (float)xArg + 16.0f + (float)menuOriginX;
                thisSmallDigitUpperRight->y = (float)yArg;
                thisSmallDigitUpperRight->z = 0x3dcccccd;
                thisSmallDigitUpperRight->rhw = 0x3f800000;
                thisSmallDigitUpperRight->colour = -0x7f000001;
                thisSmallDigitUpperRight->specular = -0x1000000;
                *(float *)&thisSmallDigitUpperRight->u = onePictureU + widthU;
                thisSmallDigitUpperRight->v = *(int *)&pictureVNow;
                oneSmallDigitLowerRight = (ScreenVertex *)(*(int *)((char *)*(int *)((char *)battleResources + 44) + 112) + 96);
                oneSmallDigitLowerRight->x = (float)xArg + 16.0f + (float)menuOriginX;
                oneSmallDigitLowerRight->y = (float)yArg + 21.0f;
                oneSmallDigitLowerRight->z = 0x3dcccccd;
                oneSmallDigitLowerRight->rhw = 0x3f800000;
                oneSmallDigitLowerRight->colour = -0x7f000001;
                oneSmallDigitLowerRight->specular = -0x1000000;
                *(float *)&oneSmallDigitLowerRight->u = onePictureU + widthU;
                *(float *)&oneSmallDigitLowerRight->v = pictureVNow + theSizeV;
                *(u8 *)*(int *)((char *)*(int *)((char *)battleResources + 44) + 120) = 12;
                *(int *)((char *)*(int *)((char *)battleResources + 44) + 124) = 12;
                *(int *)((char *)*(int *)((char *)battleResources + 44) + 112) += *(int *)((char *)*(int *)((char *)battleResources + 44) + 64);
                (*(int *)((char *)*(int *)((char *)battleResources + 44) + 120))++;
                if (iNow == 1) {
                    xArg += 8;
                }
                seconds %= battleTimerDivisors[iNow];
                xArg += 16;
            }
        }
    }
}

/* WHAT IT DOES: Sends all shapes of the battle menu that wait to the screen, for the 640 by 480
 *      screen.
 * HOW: Draws the solid lists in one pass and the half transparent ones in a second, marks all
 *      of them as old, and opens the whole screen again for drawing.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D23AB ff7 FlushBattleWindowShapes */
void FlushBattleWindowShapes(void)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    StartDrawPass(0, graphics);
    SetRenderFeature(2, 0, graphics);
    DrawSpriteBlocks(opaqueShapes, graphics);
    DrawSprite(plainBoxes, graphics);
    DrawSpriteBlocks((DrawingList *)fontTextureA, graphics);
    DrawSpriteBlocks((DrawingList *)fontTextureB, graphics);
    DrawSpriteBlocks((DrawingList *)windowTextureA, graphics);
    DrawSpriteBlocks(windowTextureB, graphics);
    DrawSpriteBlocks((DrawingList *)windowTextureC, graphics);
    DrawSpriteBlocks(windowFrameTexture, graphics);
    DrawSpriteBlocks(windowTextureD, graphics);
    DrawSpriteBlocks(caitSlotTextureA, graphics);
    DrawSpriteBlocks(caitSlotTextureB, graphics);
    DrawSpriteBlocks(coinTexture, graphics);
    DrawSpriteBlocks(arenaReelTextureA, graphics);
    DrawSpriteBlocks(arenaReelTextureB, graphics);
    DrawSpriteBlocks(arenaReelTextureC, graphics);
    StartDrawPass(1, graphics);
    SetRenderFeature(2, 0, graphics);
    DrawSpriteBlocks(blendedBoxes, graphics);
    DrawSpriteBlocks(glowBoxes, graphics);
    DrawSpriteBlocks(blendedShapes, graphics);
    DrawSpriteBlocks(glowShapes, graphics);
    DrawSpriteBlocks(windowTextureAHalf, graphics);
    DrawSpriteBlocks(fadeBoxes, graphics);
    ForgetSpriteBlocks(arenaReelTextureA);
    ForgetSpriteBlocks(arenaReelTextureB);
    ForgetSpriteBlocks(arenaReelTextureC);
    ForgetSpriteBlocks(caitSlotTextureA);
    ForgetSpriteBlocks(caitSlotTextureB);
    ForgetSpriteBlocks(coinTexture);
    ForgetSpriteBlocks((DrawingList *)fontTextureA);
    ForgetSpriteBlocks((DrawingList *)fontTextureB);
    ForgetSpriteBlocks(blendedBoxes);
    ForgetSpriteBlocks(glowBoxes);
    ForgetSpriteBlocks(blendedShapes);
    ForgetSpriteBlocks(glowShapes);
    ForgetSpriteBlocks((DrawingList *)windowTextureA);
    ForgetSpriteBlocks(windowTextureB);
    ForgetSpriteBlocks((DrawingList *)windowTextureC);
    ForgetSpriteBlocks(windowFrameTexture);
    ForgetSpriteBlocks(windowTextureD);
    ForgetSpriteBlocks(windowTextureAHalf);
    ResetSprite((DrawingList *)plainBoxes);
    ForgetSpriteBlocks(opaqueShapes);
    ForgetSpriteBlocks(fadeBoxes);
    SetViewport(0, 0, 640, 480, graphics);
}

/* WHAT IT DOES: Sends all shapes of the battle menu that wait to the screen, for the 320 by 240
 *      screen.
 * HOW: Draws the solid lists in one pass and the half transparent ones in a second, marks all
 *      of them as old, and opens the whole menu picture again for drawing.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D26CD ff7 FlushBattleWindowShapesLow */
void FlushBattleWindowShapesLow(void)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    StartDrawPass(0, graphics);
    SetRenderFeature(2, 0, graphics);
    DrawSpriteBlocks(opaqueShapes, graphics);
    DrawSprite(plainBoxes, graphics);
    DrawSpriteBlocks(fontTextureLow, graphics);
    DrawSpriteBlocks(windowTextureLow, graphics);
    DrawSpriteBlocks(windowFrameTexture, graphics);
    DrawSpriteBlocks(caitSlotTextureLow, graphics);
    DrawSpriteBlocks(coinTexture, graphics);
    DrawSpriteBlocks(arenaReelTextureLow, graphics);
    StartDrawPass(1, graphics);
    SetRenderFeature(2, 0, graphics);
    DrawSpriteBlocks(blendedBoxes, graphics);
    DrawSpriteBlocks(glowBoxes, graphics);
    DrawSpriteBlocks(blendedShapes, graphics);
    DrawSpriteBlocks(glowShapes, graphics);
    DrawSpriteBlocks(windowTextureLowHalf, graphics);
    DrawSpriteBlocks(fadeBoxes, graphics);
    ForgetSpriteBlocks(arenaReelTextureLow);
    ForgetSpriteBlocks(caitSlotTextureLow);
    ForgetSpriteBlocks(coinTexture);
    ForgetSpriteBlocks(fontTextureLow);
    ForgetSpriteBlocks(blendedBoxes);
    ForgetSpriteBlocks(glowBoxes);
    ForgetSpriteBlocks(blendedShapes);
    ForgetSpriteBlocks(glowShapes);
    ForgetSpriteBlocks(windowTextureLow);
    ForgetSpriteBlocks(windowTextureLowHalf);
    ForgetSpriteBlocks(windowFrameTexture);
    ResetSprite((DrawingList *)plainBoxes);
    ForgetSpriteBlocks(opaqueShapes);
    ForgetSpriteBlocks(fadeBoxes);
    SetViewport(menuOriginX, menuOriginY, menuWidth, menuHeight, graphics);
}

/* WHAT IT DOES: Clears the values of the battle menu.
 * HOW: Sets the choices, messages, counters and the pointer to 0, and the mark that the pointer
 *      was drawn to -1.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D2912 ff7 ClearBattleMenuState */
void ClearBattleMenuState(void)
{
    limitHandHidden = 0;
    targetInfoKind = 0;
    clearedMenuValueA = 0;
    clearedMenuValueC = 0;
    clearedMenuValueD = 0;
    clearedMenuValueE = 0;
    battleMessageShown = 0;
    battleMessageNumber = 0;
    arenaReelRow = 0;
    arenaFightsWon = arenaReelRow;
    arenaStep = arenaFightsWon;
    battleButtonUsed = 0;
    chosenMagicRules = 0;
    targetNotAllowed = 0;
    battleMenuStarting = 0;
    clearedMenuValueF = 0;
    clearedMenuValueG = 0;
    battlePointerDrawn = -1;
    lastPointerY = 0;
    lastPointerX = lastPointerY;
    pointerNeedsErase = 0;
    battlePointerLook = 0;
    clearedMenuValueH = 0;
    actionNameShown = 0;
    shownActionCommand = 0;
    shownActionNumber = 0;
    drawnWindowCount = 0;
    firstChoiceAction = 0;
    firstChoiceEntry = 0;
    firstChoiceMode = 0;
    firstChoiceMask = 0;
    firstChoiceTarget = 0;
    firstChoiceGroup = 0;
    commandSoundPlayed = 0;
    clearedMenuValueB = 0;
    limitReadyBefore = 0;
    gilToThrow = 0;
}

/* WHAT IT DOES: Chooses the places of the battle menu's windows for the screen size and clears
 *      the menu.
 * HOW: Takes one of two tables of windows, of command window widths by columns, and of limit
 *      window heights by the number of limits. Then clears the gauges, the values of the menu
 *      and the cursors of the three members, 0x1500 bytes.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006D2A5A ff7 SetUpBattleMenuLayout */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void SetUpBattleMenuLayout(void)
{
    if (ReadScreenSizeMode() == 2) {
        battleWindows = (BattleWindowTable *)battleWindowsHigh;
        commandWindowWidths = (s16 *)commandWidthsHigh;
        limitWindowHeights = (u8 *)limitHeightsHigh;
    } else {
        battleWindows = (BattleWindowTable *)battleWindowsLow;
        commandWindowWidths = (s16 *)commandWidthsLow;
        limitWindowHeights = (u8 *)limitHeightsLow;
    }
    ClearBattleReels();
    ClearBattleMenuState();
    memset(&battleMenuCursors[0].column, 0, 0x1500);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
