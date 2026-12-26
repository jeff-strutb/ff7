/* The screen at the end of a lost game. */
#include "ff7.h"
#include "dschange.h"

#define FILE_MUSIC 0x1F480              /* sectors */
#define FILE_PICTURE 0x1F400
#define ANY_BUTTON 0x9F0

/*
 * @routine dschange 800A0C58 GameOverRun
 * WHAT IT DOES: Shows that the game is over and waits for a button.
 * HOW: Starts the music, unpacks the picture and brings it up out of the dark in 64 steps. A button ends that too. Then
 *      the music fades and the screen gets dark over 64 pictures.
 * Entry: nothing. Exit: nothing.
 */
void GameOverRun(void)
{
    RECT area;
    u8 unused[8];
    s32 picture;
    s32 odd;
    s16 level;
    u8 *lines;

    SetDispMask(0);
    SetUpPictures(SCREEN_WIDTH, SCREEN_HEIGHT);
    DiscReadWait(FILE_MUSIC, 0x800, (void *)PICTURE, 0);
    sound_command = SOUND_MUSIC;
    sound_first_value = PICTURE;
    RunSoundCommand();
    DiscReadPackedWait(FILE_PICTURE, 0x40000, (void *)PICTURE, 0);
    setRECT(&area, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    ClearImage(&area, 0, 0, 0);
    ShowNextPicture(0);
    while (DiscStep() != 0) {
    }
    SetDispMask(1);
    for (level = 255; level >= 0; level -= 4) {
        picture = ShowNextPicture(0);
        odd = GetODE() ^ 1;
        LOAD_LINES(area, PICTURE, odd, 32, 32, 576, 416);
        ClearOTagR(&disc_dark_lists[picture], 1);
        DARKEN_AREA(picture, 32, 32, 576, 416, level);
        DrawOTag(&disc_dark_lists[picture]);
        if (disc_first_pad_pressed & ANY_BUTTON) {
            goto pressed;
        }
    }
    do {
        ShowNextPicture(0);
    } while (!(disc_first_pad_pressed & ANY_BUTTON));
pressed:
    sound_command = SOUND_MUSIC_VOLUME;
    sound_first_value = 60;
    sound_second_value = 0;
    RunSoundCommand();
    for (level = 64; level != 0; level--) {
        picture = ShowNextPicture(0);
        ClearOTagR(&disc_dark_lists[picture], 1);
        DARKEN_AREA(picture, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 8);
        DrawOTag(&disc_dark_lists[picture]);
    }
}
