/* The screen that asks for the disc the game goes on with. */
#include "ff7.h"
#include "dschange.h"

#define SECOND_PICTURE 0x800C8000
#define LEAVE_BUTTONS 0x90F             /* the four shoulder buttons with start and select */
#define ANSWER_BUTTONS 0xF0
#define DISC_STATUS 1                   /* the drive's command that tells its state */
#define LID_OPEN 0x10

/*
 * @routine dschange 800A0000 DiscChangeRun
 * WHAT IT DOES: Asks for a disc until it lies in the drive.
 * HOW: Unpacks two pictures: the one that names the disc, and one of nine others by chance. Both come up out of the dark in
 *      64 steps, the drive is stopped, and the game waits until the lid has been opened and closed again or a button
 *      is pressed. Then the screen gets dark and the disc is read. When it cannot be read, or is another one, all of it
 *      begins again. The four shoulder buttons with start and select leave the game.
 * Entry: the number of the disc, 1 to 3. Exit: 0 when the disc is there, 1 when the player leaves.
 */
s32 DiscChangeRun(s32 disc)
{
    RECT area;
    u8 status[16];
    s32 leaves;
    s32 picture;
    s32 odd;
    s32 file;
    s32 other;                          /* place in the table, behind the three discs */
    s16 level;
    u8 *lines;

    file = disc - 1;
    DiscReadPackedWait(disc_picture_files[file * 2], disc_picture_files[file * 2 + 1], (void *)PICTURE, 0);
    other = VSync(-1) % 9 * 2 + 6;
    DiscReadPacked(disc_picture_files[other], disc_picture_files[other + 1], (void *)SECOND_PICTURE, 0);
    SetDispMask(0);
    SetUpPictures(SCREEN_WIDTH, SCREEN_HEIGHT);
    setRECT(&area, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    ClearImage(&area, 0, 0, 0);
    ShowNextPicture(0);
    while (DiscStep() != 0) {
    }
    ShowNextPicture(0);
    SetDispMask(1);
    while (1) {
        for (level = 255; level >= 0; level -= 4) {
            picture = ShowNextPicture(0);
            odd = GetODE() ^ 1;
            LOAD_LINES(area, PICTURE, odd, 120, 340, 400, 120);
            LOAD_LINES(area, SECOND_PICTURE, odd, 120, 32, 400, 300);
            ClearOTagR(&disc_dark_lists[picture], 1);
            DARKEN_AREA(picture, 120, 32, 400, 448, level);
            DrawOTag(&disc_dark_lists[picture]);
        }
        DiscStopForChange();
        leaves = 0;
        do {
            ShowNextPicture(0);
            if (disc_first_pad_held == LEAVE_BUTTONS) {
                leaves = 1;
                goto answered;
            }
            if (disc_first_pad_pressed & ANSWER_BUTTONS) {
                goto answered;
            }
            CdControlB(DISC_STATUS, 0, status);
        } while (!(status[0] & LID_OPEN));
        do {
            ShowNextPicture(0);
            if (disc_first_pad_held == LEAVE_BUTTONS) {
                leaves = 1;
                goto answered;
            }
            if (disc_first_pad_pressed & ANSWER_BUTTONS) {
                goto answered;
            }
            CdControlB(DISC_STATUS, 0, status);
        } while (status[0] & LID_OPEN);
answered:
        for (level = 64; level != 0; level--) {
            picture = ShowNextPicture(0);
            ClearOTagR(&disc_dark_lists[picture], 1);
            DARKEN_AREA(picture, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 8);
            DrawOTag(&disc_dark_lists[picture]);
        }
        if (DiscCheckNew() != 0) {
            continue;
        }
        if (leaves == 1) {
            return 1;
        }
        if (GetDiscNumber() == disc) {
            return 0;
        }
    }
}
