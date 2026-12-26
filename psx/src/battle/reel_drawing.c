/* The reels of the limit breaks, Cait Sith's slots and Tifa's reels: how they start, turn, stop and are drawn.
 * Then how the newest reel of the Battle Square starts. */
#include "command_windows.h"

#define CAIT_REELS 3
#define CAIT_REELS_X 108
#define TIFA_REELS 7
#define TIFA 2
#define PICTURES 16                     /* on a reel */
#define PICTURE_W 32
#define PICTURE_H 48                    /* Tifa's are 16 high */
#define BUTTON_WAITS 10
#define MOST_SLIPS 4                    /* pictures a reel turns on to find the right one */
#define ARENA_PICTURES 3                /* on each of the arena's seven reels */

#define REEL_STEPS reelStepsPerPicture[reelSpeedShift]

/* Where Cait Sith's pictures are on the sheet, for each reel. */
extern struct { u8 u, v; } caitPicturePlaces[][8];

/* The handicaps of the arena, a row of 21 for each start value. */
#define ARENA_REEL_DATA ((s32 *)0x801B0000)

/*
 * @routine battle 800E4B88 StartCaitSlots
 * WHAT IT DOES: Sets Cait Sith's three reels turning.
 * HOW: Clears the marks of stopped reels, ignores the button for ten steps and sets the speed to eight steps for
 *      a picture.
 * Entry: nothing. Exit: nothing.
 */
void StartCaitSlots(void)
{
    s32 reel;

    for (reel = 0; reel < CAIT_REELS; reel++) {
        reelsStopped[reel] = 0;
    }
    stoppedReelCount = 0;
    reelButtonDelay = BUTTON_WAITS;
    reelSpeedShift = 2;
}

/*
 * @routine battle 800E4BCC GetCaitSlotState
 * WHAT IT DOES: Tells how far Cait Sith's slots are.
 * HOW: Looks at the first reel and at the count of stopped ones.
 * Entry: nothing. Exit: 0 all reels turn, 1 some stand, 2 all three stand.
 */
s32 GetCaitSlotState(void)
{
    if (!reelsStopped[0]) {
        return REELS_ALL_TURN;
    }
    if (stoppedReelCount == CAIT_REELS) {
        return REELS_ALL_STAND;
    }
    return REELS_SOME_STAND;
}

/*
 * @routine battle 800E4C08 DrawCaitSlotsLow
 * WHAT IT DOES: Turns, stops and draws Cait Sith's three reels.
 * HOW: A stopped reel turns on until a picture stands in its place. When the first is stopped, its picture and
 *      the clock decide whether three of a kind can come. If so, the second and the third reel slip up to four
 *      pictures further to match the first; if not, the third slips on when it would make the three equal.
 * Entry: nothing. Exit: reelsStopped and stoppedReelCount, the stopped reels; caitMiddlePictures, the pictures in the middle.
 */
void DrawCaitSlotsLow(void)
{
    s32 place;
    s32 sheetX;
    s32 sheetY;
    s32 row;
    s32 reel;
    s32 u;
    s32 v;
    s32 x;
    s32 y;
    s32 shift;

    DrawReelShadingLow(CAIT_REELS_X, 3, CAIT_REELS * PICTURE_W, 50);
    for (reel = 0; reel < CAIT_REELS; reel++) {
        if (!reelsStopped[reel]) {
            reelPositions[reel]++;
        } else if (reelPositions[reel] & REEL_STEPS - 1) {
            reelPositions[reel]++;
        } else {
            switch (reel) {
            case 1:
                if (caitTripleAllowed && caitMiddlePictures[0] != caitMiddlePictures[1] && caitReelSlips[0]) {
                    reelPositions[1]++;
                    caitReelSlips[0]--;
                }
                break;
            case 2:
                if (caitTripleAllowed) {
                    if (caitMiddlePictures[1] != caitMiddlePictures[2] && caitReelSlips[1]) {
                        reelPositions[2]++;
                        caitReelSlips[1]--;
                    }
                } else if (caitMiddlePictures[0] == caitMiddlePictures[1] && caitMiddlePictures[1] == caitMiddlePictures[2]) {
                    reelPositions[2]++;
                }
                break;
            }
        }
    }
    switch (limitMember) {
    case 0:
        sheetX = 320;
        sheetY = 0;
        break;
    case 1:
        sheetX = 320;
        sheetY = 256;
        break;
    case 2:
        sheetX = 384;
        sheetY = 256;
        break;
    }
    for (reel = 0; reel < CAIT_REELS; reel++) {
        shift = PICTURE_H / REEL_STEPS * (reelPositions[reel] & REEL_STEPS - 1);
        place = reelPositions[reel] >> reelSpeedShift + 1 & PICTURES - 1;
        for (row = 0; row < 3; row++) {
            x = reel * PICTURE_W + CAIT_REELS_X;
            y = shift + row * PICTURE_H - 44;
            u = caitPicturePlaces[reel][caitReelPictures[reel][row - place & PICTURES - 1]].u;
            v = caitPicturePlaces[reel][caitReelPictures[reel][row - place & PICTURES - 1]].v;
            SetPolyFT4(next_packet.ft4);
            SetShadeTex(next_packet.ft4, 1);
            next_packet.ft4->x0 = x;
            next_packet.ft4->y0 = y;
            next_packet.ft4->x1 = x + PICTURE_W;
            next_packet.ft4->y1 = y;
            next_packet.ft4->x2 = x;
            next_packet.ft4->y2 = y + PICTURE_H;
            next_packet.ft4->x3 = x + PICTURE_W;
            next_packet.ft4->y3 = y + PICTURE_H;
            next_packet.ft4->u0 = u;
            next_packet.ft4->v0 = v;
            next_packet.ft4->u1 = u + PICTURE_W;
            next_packet.ft4->v1 = v;
            next_packet.ft4->u2 = u;
            next_packet.ft4->v2 = v + PICTURE_H;
            next_packet.ft4->u3 = u + PICTURE_W;
            next_packet.ft4->v3 = v + PICTURE_H;
            next_packet.ft4->clut = GetClut(16, !caitReelPictures[reel][row - place & PICTURES - 1] ? 481 : 482);
            next_packet.ft4->tpage = GetTPage(0, 2, sheetX, sheetY);
            AddPrim(menu_draw_list, next_packet.ft4);
            next_packet.ft4++;
        }
    }
    if (reelButtonDelay) {
        reelButtonDelay--;
    }
    if (menu_pad_pressed & BUTTON_CIRCLE && !reelButtonDelay && !isBattlePaused) {
        switch (stoppedReelCount) {
        case 1:
            if (caitTripleAllowed) {
                caitReelSlips[0] = MOST_SLIPS;
            }
            break;
        case 2:
            if (caitTripleAllowed) {
                caitReelSlips[1] = MOST_SLIPS;
            }
            break;
        }
        if (!stoppedReelCount) {
            caitTripleAllowed = 0;
            switch (caitMiddlePictures[0]) {
            case 0:
                if (!(savedGame.playSeconds & 0x3F)) {
                    caitTripleAllowed = 1;
                }
                break;
            case 1:
            case 5:
                if (!(savedGame.playSeconds & 1)) {
                    caitTripleAllowed = 1;
                }
                break;
            case 3:
                if (!(savedGame.playSeconds & 3)) {
                    caitTripleAllowed = 1;
                }
                break;
            case 2:
            case 4:
                caitTripleAllowed = 1;
                break;
            }
        }
        reelsStopped[stoppedReelCount] = 1;
        if (stoppedReelCount < 4) {
            if (stoppedReelCount == 2) {
                PlayBattleSoundVoice4(SOUND_REELS_END);
            }
            stoppedReelCount++;
        }
    }
    for (reel = 0; reel < CAIT_REELS; reel++) {
        place = (reelPositions[reel] >> reelSpeedShift + 1 & PICTURES - 1) + (reelPositions[reel] & REEL_STEPS - 1 ? 1 : 0);
        caitMiddlePictures[reel] = caitReelPictures[reel][1 - place & PICTURES - 1];
    }
    LimitDrawingToBattleWindow(WINDOW_CAIT_SLOTS);
}

/*
 * @routine battle 800E5358 StoreCaitSlotResults
 * WHAT IT DOES: Keeps the pictures on which Cait Sith's reels have stopped, for the limit break.
 * HOW: Reads the picture in the middle row of each reel.
 * Entry: nothing. Exit: slotResults.
 */
void StoreCaitSlotResults(void)
{
    s32 place;
    s32 reel;

    for (reel = 0; reel < CAIT_REELS; reel++) {
        place = reelPositions[reel] >> reelSpeedShift + 1 & PICTURES - 1;
        slotResults[reel] = caitReelPictures[reel][1 - place & PICTURES - 1];
    }
}

/*
 * @routine battle 800E53C8 StartTifaReels
 * WHAT IT DOES: Sets Tifa's reels turning, one for each limit break she has learned.
 * HOW: The limit level sets how many of the bits of the learned limits count: 3, 6, 9 or 10. Each bit that is
 *      set gives a reel. Clears the marks of stopped reels and ignores the button for ten steps.
 * Entry: nothing. Exit: tifaReelCount, how many reels; tifaReelLimits, their limits.
 */
void StartTifaReels(void)
{
    s32 count;
    s32 limit;

    for (limit = 0; limit < TIFA_REELS; limit++) {
        reelsStopped[limit] = 0;
    }
    stoppedReelCount = 0;
    reelButtonDelay = BUTTON_WAITS;
    reelSpeedShift = 2;
    switch (character_records[TIFA].limitLevel) {
    case 1:
        count = 3;
        break;
    case 2:
        count = 6;
        break;
    case 3:
        count = 9;
        break;
    case 4:
        count = 10;
        break;
    }
    tifaReelCount = 0;
    for (limit = 0; limit < count; limit++) {
        if (character_records[TIFA].limitsLearned >> limit & 1) {
            tifaReelLimits[tifaReelCount] = limit;
            tifaReelCount++;
        }
    }
}

/*
 * @routine battle 800E54EC GetTifaReelState
 * WHAT IT DOES: Tells how far Tifa's reels are.
 * HOW: Looks at the first reel and at the count of stopped ones.
 * Entry: nothing. Exit: 0 all reels turn, 1 some stand, 2 all stand.
 */
s32 GetTifaReelState(void)
{
    if (!reelsStopped[0]) {
        return REELS_ALL_TURN;
    }
    if (stoppedReelCount == tifaReelCount) {
        return REELS_ALL_STAND;
    }
    return REELS_SOME_STAND;
}

/*
 * @routine battle 800E5530 DrawTifaReelsLow
 * WHAT IT DOES: Turns, stops and draws Tifa's reels.
 * HOW: The reels stand in the middle of the screen, five pictures of each; four steps turn one by a picture. The
 *      button stops the first that turns; it goes on until a picture stands in its place.
 * Entry: nothing. Exit: reelsStopped and stoppedReelCount, the stopped reels.
 */
void DrawTifaReelsLow(void)
{
    s32 left;
    s32 row;
    s32 u;
    s32 reel;

    left = 160 - tifaReelCount * PICTURE_W / 2;
    DrawReelShadingLow(left, 3, tifaReelCount * PICTURE_W, 50);
    for (reel = 0; reel < tifaReelCount; reel++) {
        for (row = 0; row < 5; row++) {
            switch (tifaReelPictures[tifaReelLimits[reel]][row - reelPositions[reel] / 4 & PICTURES - 1]) {
            case 2:
                u = 160;
                break;
            case 1:
                u = 192;
                break;
            case 0:
                u = 224;
                break;
            }
            DrawMenuSpriteLow(left + reel * PICTURE_W, row * 16 - 12 + (reelPositions[reel] & 3) * 4, u, 64, PICTURE_W, 16,
                          11, 0);
        }
    }
    DrawModeAdd(0, 1, PAGE(2, 960), NULL);
    LimitDrawingToBattleWindow(WINDOW_TIFA_REELS);
    for (reel = 0; reel < tifaReelCount; reel++) {
        if (!reelsStopped[reel]) {
            reelPositions[reel]++;
        } else if (reelPositions[reel] & 3) {
            reelPositions[reel]++;
        }
    }
    if (reelButtonDelay) {
        reelButtonDelay--;
    }
    if (menu_pad_pressed & BUTTON_CIRCLE && !reelButtonDelay && !isBattlePaused) {
        reelsStopped[stoppedReelCount] = 1;
        if (stoppedReelCount < tifaReelCount) {
            stoppedReelCount++;
            if (stoppedReelCount == tifaReelCount) {
                PlayBattleSoundVoice4(SOUND_REELS_END);
            }
        }
    }
}

/*
 * @routine battle 800E5814 StoreTifaReelResults
 * WHAT IT DOES: Keeps the pictures on which Tifa's reels have stopped, for the limit break.
 * HOW: Reads the picture in the middle row of each reel.
 * Entry: nothing. Exit: tifaReelResults.
 */
void StoreTifaReelResults(void)
{
    s32 reel;

    for (reel = 0; reel < tifaReelCount; reel++) {
        tifaReelResults[reel] = tifaReelPictures[tifaReelLimits[reel]][2 - reelPositions[reel] / 4 & PICTURES - 1];
    }
}

/*
 * @routine battle 800E58B0 StartArenaReel
 * WHAT IT DOES: Lets the newest reel of the Battle Square turn.
 * HOW: Clears a value that nothing reads and ignores the button for ten steps.
 * Entry: nothing. Exit: nothing.
 */
void StartArenaReel(void)
{
    arenaReelCleared = 0;
    reelButtonDelay = BUTTON_WAITS;
}

/*
 * @routine battle 800E58CC LoadArenaReel
 * WHAT IT DOES: Takes the three handicaps for the next reel of the Battle Square.
 * HOW: The loaded data has a row of 21 entries for each start value; the entries of a reel stand seven apart
 *      in it.
 * Entry: arenaReelRow is the row, arenaFightsWon the reel. Exit: three entries of arenaReels.
 */
void LoadArenaReel(void)
{
    s32 picture;
    s32 *data;

    data = ARENA_REEL_DATA;
    for (picture = 0; picture < ARENA_PICTURES; picture++) {
        arenaReels[arenaFightsWon * ARENA_PICTURES + picture] = data[arenaReelRow * 7 * 3 + picture * 7 + arenaFightsWon];
    }
}

/*
 * @routine battle 800E593C IsArenaReelStopped
 * WHAT IT DOES: Tells whether the newest reel of the Battle Square is stopped.
 * HOW: Reads its mark.
 * Entry: nothing. Exit: 1 when it is stopped.
 */
s32 IsArenaReelStopped(void)
{
    return arenaReelsStopped[arenaFightsWon];
}
