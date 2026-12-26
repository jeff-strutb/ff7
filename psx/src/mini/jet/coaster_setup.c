/* Setting the shooting coaster up: files, pictures, first values and the music. */
#include "ff7.h"
#include "coaster.h"

#define FAST_RAM 0x1F800000

/*
 * @routine jet 800A2214 SetUpCoasterGame
 * WHAT IT DOES: Sets everything up for a new ride.
 * HOW: Lays the work places out in the fast RAM, among them a matrix that turns nothing. Then it sets the displays,
 *      loads the files, empties the lists, makes the 100 models from the loaded table and gives the counters, the speed
 *      and the fog their first values.
 * Entry: nothing. Exit: the globals of the game.
 */
void SetUpCoasterGame(void)
{
    s32 i;

    coaster_load_stage = 0;
    coaster_fast_ram = coaster_fast_ram_copy = (u8 *)FAST_RAM;
    coaster_is_paused = 0;
    coaster_work_matrix = (MATRIX *)(FAST_RAM + 0x10);
    coaster_plain_matrix = (MATRIX *)(FAST_RAM + 0x30);
    coaster_work_vector = (SVECTOR *)(FAST_RAM + 0x50);
    coaster_second_work_vector = (SVECTOR *)(FAST_RAM + 0x58);
    coaster_work_point = (s16 *)(FAST_RAM + 0x60);
    coaster_second_work_point = (s16 *)(FAST_RAM + 0x64);
    ((MATRIX *)(FAST_RAM + 0x30))->m[0][0] = 0x1000;
    ((MATRIX *)(FAST_RAM + 0x30))->m[0][1] = 0;
    ((MATRIX *)(FAST_RAM + 0x30))->m[0][2] = 0;
    ((MATRIX *)(FAST_RAM + 0x30))->m[1][0] = 0;
    ((MATRIX *)(FAST_RAM + 0x30))->m[1][1] = 0x1000;
    ((MATRIX *)(FAST_RAM + 0x30))->m[1][2] = 0;
    ((MATRIX *)(FAST_RAM + 0x30))->m[2][0] = 0;
    ((MATRIX *)(FAST_RAM + 0x30))->m[2][1] = 0;
    ((MATRIX *)(FAST_RAM + 0x30))->m[2][2] = 0x1000;
    CoasterSetUpDisplays();
    CoasterLoadFiles();
    coaster_load_stage = 153;
    SetUpCoasterScenery();
    SetUpCoasterInstances();
    SetUpCoasterModels();
    CoasterSetUpCamera();
    SetUpCoasterTargets();
    CoasterMakeViewPlanes();
    for (i = 0; i < 100; i++) {
        coaster_model_by_number[i] = CreateCoasterModel(i);
    }
    coaster_speed = 10000;
    coaster_fog_near = 10410;
    coaster_fog_far = 14300;
    coaster_step = 0;
    coaster_car_position = 0;
    coaster_score = 0;
    coaster_picture_is_on = 0;
    coaster_is_over = 0;
    coaster_shot_model = 0;
    coaster_shot_is_shown = 0;
    coaster_shot_turn.vx = 0;
    coaster_shot_turn.vy = 0;
    coaster_shot_turn.vz = 0;
    coaster_sound_channel = 0;
    coaster_unread_volume = 127;
    coaster_second_unread_volume = 127;
    coaster_car_volume = 0;
    coaster_beam_volume = 0;
    coaster_shot_frames = 0;
}

/*
 * @routine jet 800A2420 CoasterLoadFiles
 * WHAT IT DOES: Loads the four files of the ride from the disc.
 * HOW: Two of them are tables of addresses, which say where the parts of the file behind them lie. The first pair are
 *      the pictures, which go to the graphics memory before the second pair, the track and its targets, takes their
 *      place at 800F0000. The last file is packed.
 * Entry: nothing. Exit: coaster_picture_files and the pointers from coaster_song on are set.
 */
void CoasterLoadFiles(void)
{
    RECT screen = { 0, 0, 320, 200 };

    DiscRead(coaster_files[0].sector, coaster_files[0].size, coaster_picture_files, 0);
    do {
    } while (DiscStep() != 0);
    DiscRead(coaster_files[1].sector, coaster_files[1].size, (void *)0x800F0000, 0);
    do {
    } while (DiscStep() != 0);
    CoasterLoadPictures();
    DiscRead(coaster_files[2].sector, coaster_files[2].size, &coaster_song, 0);
    do {
    } while (DiscStep() != 0);
    DiscReadPacked(coaster_files[3].sector, coaster_files[3].size, (void *)0x800F0000, 0);
    do {
    } while (DiscStep() != 0);
}

/*
 * @routine jet 800A2518 CoasterLoadPictures
 * WHAT IT DOES: Puts the nine loaded pictures into the graphics memory and notes where each picture of the screen is
 *      found there.
 * HOW: The texture pages go to coaster_picture_pages and the places of the colours to coaster_picture_colours, by the number the drawing
 *      routines use: 0 the sight, 1 the beams, 7 and 9 to 11 words and frames, 8 the digits.
 * Entry: nothing. Exit: both tables, and coaster_fade_page and coaster_fade_colours for the picture's fading.
 */
void CoasterLoadPictures(void)
{
    PictureFile picture;
    s32 i;
    u32 **files;
    u32 *file;

    i = 0;
    files = coaster_picture_files;
    do {
        file = *files;
        files++;
        i++;
        LoadCoasterPictureFile(file);
        OpenTIM(file);
        ReadTIM(&picture);
    } while (i < 9);
    coaster_fade_page = GetTPage(0, 2, 640, 0);
    coaster_fade_colours = GetClut(0, 480);
    coaster_picture_pages[0] = GetTPage(0, 1, 640, 0);
    coaster_picture_colours[0] = GetClut(0, 480);
    coaster_picture_pages[1] = GetTPage(1, 1, 704, 0);
    coaster_picture_colours[1] = GetClut(0, 481);
    coaster_picture_pages[2] = GetTPage(1, 1, 720, 0);
    coaster_picture_colours[2] = GetClut(0, 481);
    coaster_picture_pages[3] = GetTPage(1, 1, 736, 0);
    coaster_picture_colours[3] = GetClut(0, 481);
    coaster_picture_pages[4] = GetTPage(0, 1, 640, 256);
    coaster_picture_colours[4] = GetClut(0, 511);
    coaster_picture_pages[5] = GetTPage(0, 1, 640, 256);
    coaster_picture_colours[5] = GetClut(0, 510);
    coaster_picture_pages[6] = GetTPage(0, 1, 768, 0);
    coaster_picture_colours[6] = GetClut(16, 480);
    coaster_picture_pages[7] = GetTPage(0, 1, 576, 0);
    coaster_picture_colours[7] = GetClut(64, 480);
    coaster_picture_pages[8] = GetTPage(0, 1, 576, 24);
    coaster_picture_colours[8] = GetClut(48, 480);
    coaster_picture_pages[9] = GetTPage(0, 1, 576, 80);
    coaster_picture_colours[9] = GetClut(80, 480);
    coaster_picture_pages[10] = GetTPage(0, 1, 576, 48);
    coaster_picture_colours[10] = GetClut(32, 480);
    coaster_picture_pages[11] = GetTPage(0, 1, 576, 0);
    coaster_picture_colours[11] = GetClut(96, 480);
}
