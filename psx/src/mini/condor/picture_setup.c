/* The pictures of the panels and where their tiles lie on the texture pages. */
#include "condor.h"
#include "fort_panels.h"

/*
 * @routine condor 800BDA24 SetupFortPictures
 * WHAT IT DOES: Sets up all pictures of the battle's panels and puts the cursor near the middle of the view.
 * HOW: Calls the setup for each picture in the order of their numbers; there is no picture 8. The pages stand at 896 and
 *      960, and their palettes from line 240 on. The last sixteen are the damage numbers.
 * Entry: nothing. Exit: fort_cursor is the cursor's place.
 */
void SetupFortPictures(void)
{
    s32 i;

    fort_cursor.x = fort_view_x + 152;
    fort_cursor.y = fort_view_y + 96;
    SetupFortPicture(1, 2, 2, 0, 48, 0, 0, 960, 0, 960, 246, &fort_cursor);
    SetupFortPicture(2, 6, 1, 160, 0, 0, 0, 896, 0, 896, 247, &fort_window_place);
    SetupFortPicture(3, 6, 1, 0, 208, 0, 0, 960, 0, 960, 240, &fort_window_place);
    SetupFortPicture(4, 6, 3, 0, 0, 0, 1, 896, 0, 896, 242, &fort_window_place);
    SetupFortPicture(5, 2, 2, 64, 48, 0, 0, 960, 0, 960, 246, &fort_cursor);
    SetupFortPicture(6, 1, 1, 208, 120, 0, 0, 896, 0, 896, 240, &fort_window_place);
    SetupFortPicture(7, 1, 1, 0, 48, 0, 0, 960, 0, 960, 246, &fort_target);
    SetupFortPicture(9, 2, 1, 160, 8, 0, 0, 960, 0, 960, 240, &fort_target);
    SetupFortPicture(10, 1, 2, 32, 80, 0, 0, 960, 0, 960, 246, &fort_target);
    SetupFortPicture(11, 3, 1, 0, 0, 0, 0, 960, 0, 960, 247, &fort_window_place);
    SetupFortPicture(12, 3, 1, 0, 0, 0, 0, 960, 0, 960, 247, &fort_window_place);
    SetupFortPicture(13, 3, 1, 0, 0, 0, 0, 960, 0, 960, 247, &fort_window_place);
    SetupFortPicture(14, 4, 1, 96, 0, 0, 1, 896, 0, 896, 242, &fort_window_place);
    SetupFortPicture(15, 4, 1, 96, 0, 0, 1, 896, 0, 896, 242, &fort_window_place);
    SetupFortPicture(16, 4, 1, 96, 0, 0, 1, 896, 0, 896, 242, &fort_window_place);
    SetupFortPicture(17, 16, 2, 0, 136, 0, 1, 896, 0, 896, 242, NULL);
    SetupFortPicture(18, 16, 1, 0, 224, 0, 0, 960, 0, 960, 247, NULL);
    SetupFortPicture(19, 8, 2, 0, 112, 0, 1, 896, 0, 896, 242, NULL);
    SetupFortPicture(20, 6, 1, 160, 0, 0, 0, 896, 0, 896, 247, NULL);
    SetupFortPicture(21, 1, 1, 240, 112, 0, 0, 896, 0, 896, 245, NULL);
    SetupFortPicture(22, 1, 1, 128, 120, 0, 0, 896, 0, 896, 240, &fort_window_place);
    SetupFortPicture(23, 1, 1, 144, 120, 0, 0, 896, 0, 896, 240, &fort_window_place);
    SetupFortPicture(24, 1, 1, 160, 120, 0, 0, 896, 0, 896, 240, &fort_window_place);
    SetupFortPicture(25, 1, 1, 176, 120, 0, 0, 896, 0, 896, 240, &fort_window_place);
    SetupFortPicture(26, 1, 1, 192, 120, 0, 0, 896, 0, 896, 240, &fort_window_place);
    SetupFortPicture(27, 1, 7, 0, 16, 0, 0, 960, 0, 960, 240, NULL);
    SetupFortPicture(28, 2, 1, 32, 16, 0, 0, 960, 0, 960, 240, NULL);
    SetupFortPicture(29, 2, 1, 32, 32, 0, 0, 960, 0, 960, 240, NULL);
    SetupFortPicture(30, 3, 1, 32, 0, 0, 0, 960, 0, 960, 240, NULL);
    SetupFortPicture(31, 1, 1, 16, 32, 0, 0, 960, 0, 960, 240, NULL);
    SetupFortPicture(32, 1, 1, 16, 24, 0, 0, 960, 0, 960, 240, NULL);
    SetupFortPicture(33, 1, 1, 16, 24, 0, 0, 960, 0, 960, 240, NULL);
    SetupFortPicture(34, 1, 1, 16, 24, 0, 0, 960, 0, 960, 240, NULL);
    SetupFortPicture(35, 1, 1, 16, 24, 0, 0, 960, 0, 960, 240, NULL);
    SetupFortPicture(36, 1, 1, 16, 16, 0, 0, 960, 0, 960, 240, NULL);
    SetupFortPicture(37, 6, 2, 0, 168, 0, 1, 896, 0, 896, 242, NULL);
    SetupFortPicture(38, 6, 2, 96, 168, 0, 1, 896, 0, 896, 242, NULL);
    SetupFortPicture(39, 2, 1, 96, 192, 0, 0, 960, 0, 960, 240, NULL);
    SetupFortPicture(40, 2, 1, 96, 208, 0, 0, 960, 0, 960, 240, NULL);
    SetupFortPicture(41, 2, 1, 96, 224, 0, 0, 960, 0, 960, 240, NULL);
    SetupFortPicture(42, 3, 1, 160, 0, 0, 0, 896, 0, 896, 247, NULL);
    SetupFortPicture(43, 3, 1, 208, 0, 0, 0, 896, 0, 896, 247, NULL);
    SetupFortPicture(44, 3, 1, 0, 128, 0, 0, 960, 0, 960, 247, NULL);
    SetupFortPicture(45, 4, 2, 0, 144, 0, 1, 960, 0, 960, 498, NULL);
    SetupFortPicture(46, 2, 2, 32, 80, 0, 0, 960, 0, 960, 246, &fort_target);
    SetupFortPicture(47, 6, 4, 0, 48, 0, 1, 896, 0, 896, 242, NULL);
    SetupFortPicture(48, 5, 2, 0, 192, 0, 0, 960, 0, 960, 240, NULL);
    SetupFortPicture(49, 6, 3, 96, 64, 0, 1, 896, 0, 896, 242, NULL);
    SetupFortPicture(50, 1, 1, 0, 224, 0, 0, 896, 0, 896, 240, NULL);
    SetupFortPicture(51, 1, 1, 224, 112, 0, 0, 896, 0, 896, 245, NULL);
    SetupFortPicture(52, 1, 1, 240, 120, 0, 0, 896, 0, 896, 240, NULL);
    SetupFortPicture(53, 1, 1, 240, 120, 0, 0, 896, 0, 896, 240, NULL);
    SetupFortPicture(54, 1, 1, 240, 120, 0, 0, 896, 0, 896, 240, NULL);
    SetupFortPicture(55, 1, 1, 240, 120, 0, 0, 896, 0, 896, 240, NULL);
    SetupFortPicture(56, 2, 1, 224, 80, 0, 0, 896, 0, 896, 240, NULL);
    SetupFortPicture(57, 2, 1, 224, 96, 0, 0, 896, 0, 896, 240, NULL);
    SetupFortPicture(58, 2, 2, 96, 16, 0, 0, 960, 0, 960, 246, NULL);
    for (i = 0; i < DAMAGE_NUMBERS; i++) {
        SetupFortPicture(i + DAMAGE_PICTURES, 1, 1, i * 16, 176, 0, 0, 960, 0, 960, 240, NULL);
    }
}
