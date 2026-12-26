/* What the motorcycle chase begins with: the fast RAM, the things far away, the values of a new chase, the files. */
#include "ff7.h"
#include "highway.h"
#include "chase_more.h"

#define FAST_RAM 0x1F800000
#define PICTURE_ROOM 0x80120000
#define MODEL_ROOM 0x801A0000

/*
 * @routine highway 800AD0A4 ShareChaseFastRam
 * WHAT IT DOES: gives out the fast RAM and sets up the camera's matrices.
 * HOW: a place for each thing that is worked out there. All matrices begin without turn and move.
 * Entry: nothing. Exit: the pointers into the fast RAM, chase_camera and its matrices, unit_matrix.
 */
void ShareChaseFastRam(void)
{
    chase_camera = &chase_camera_room;
    chase_work_ram = (WorkRam *)FAST_RAM;
    chase_fast_ram_copy = (WorkRam *)FAST_RAM;
    chase_unread_matrix = (MATRIX *)(FAST_RAM + 0xA8);
    chase_work_matrix = (MATRIX *)(FAST_RAM + 0xC8);
    split_points[0] = &chase_work_ram->mids[0];
    split_points[1] = &chase_work_ram->mids[1];
    split_points[2] = &chase_work_ram->mids[2];
    split_points[3] = &chase_work_ram->mids[3];
    split_points[4] = &chase_work_ram->mids[4];
    split_points[5] = &chase_work_ram->mids[5];
    split_points[6] = &chase_work_ram->mids[6];
    split_points[7] = &chase_work_ram->mids[7];
    split_points[8] = &chase_work_ram->mids[8];
    split_points[9] = &chase_work_ram->mids[9];
    split_points[10] = &chase_work_ram->mids[10];
    split_points_xy[0] = &chase_work_ram->midXy[0];
    split_points_xy[1] = &chase_work_ram->midXy[1];
    split_points_xy[2] = &chase_work_ram->midXy[2];
    split_points_xy[3] = &chase_work_ram->midXy[3];
    split_points_xy[4] = &chase_work_ram->midXy[4];
    split_points_xy[5] = &chase_work_ram->midXy[5];
    split_points_xy[6] = &chase_work_ram->midXy[6];
    split_points_xy[7] = &chase_work_ram->midXy[7];
    split_points_xy[8] = &chase_work_ram->midXy[8];
    split_points_xy[9] = &chase_work_ram->midXy[9];
    split_points_xy[10] = &chase_work_ram->midXy[10];
    RotMatrix(&chase_no_turn, &chase_camera->matrix);
    RotMatrix(&chase_no_turn, &chase_camera->offsetMatrix);
    RotMatrix(&chase_no_turn, &chase_camera->turnMatrix);
    TransMatrix(&chase_camera->matrix, &chase_no_move);
    TransMatrix(&chase_camera->offsetMatrix, &chase_no_move);
    TransMatrix(&chase_camera->turnMatrix, &chase_no_move);
    TransMatrix(&chase_camera->rollMatrix, &chase_no_move);
    RotMatrix(&chase_no_turn, &unit_matrix);
    TransMatrix(&unit_matrix, &chase_no_move);
}

/*
 * @routine highway 800AD374 MakeHighwayBackdrop
 * WHAT IT DOES: makes the four things that stand far away.
 * HOW: four objects of the models 174, 165, 163 and 167 at the root's own place.
 * Entry: nothing. Exit: backdrop_first, backdrop_second, backdrop_third, backdrop_fourth.
 */
void MakeHighwayBackdrop(void)
{
    backdrop_first = MakeChaseObject(174, 0, 0, 1, &chase_root_object, 0, 0, 0, 0, 0, 0);
    backdrop_second = MakeChaseObject(165, 0, 0, 1, &chase_root_object, 0, 0, 0, 0, 0, 0);
    backdrop_third = MakeChaseObject(163, 0, 0, 1, &chase_root_object, 0, 0, 0, 0, 0, 0);
    backdrop_fourth = MakeChaseObject(167, 0, 0, 1, &chase_root_object, 0, 0, 0, 0, 0, 0);
}

/*
 * @routine highway 800AD47C DrawChaseBackdrop
 * WHAT IT DOES: draws the things far away that are to be seen.
 * HOW: a switch for each. Three have textures, the last has none.
 * Entry: frame = the frame. Exit: their packets.
 */
void DrawChaseBackdrop(Frame *frame)
{
    if (backdrop_first_shown == 1) {
        DrawChaseTown(frame, backdrop_first, -500);
    }
    if (backdrop_second_shown == 1) {
        DrawChaseTown(frame, backdrop_second, -300);
    }
    if (backdrop_third_shown == 1) {
        DrawChaseTown(frame, backdrop_third, 0);
    }
    if (backdrop_fourth_shown == 1) {
        DrawChaseSky(frame, backdrop_fourth, -500);
    }
}

/*
 * @routine highway 800AD534 ResetHighwayGame
 * WHAT IT DOES: sets the values a new chase begins with.
 * HOW: the light, the mist, the speed, the counters, full strength for all five, the switches, the list of events.
 *      The mist is set from the values before they are written.
 * Entry: chase_in_arcade = the kind of chase. Exit: the values.
 */
void ResetHighwayGame(void)
{
    MATRIX light = { { { 0x1000, 0, 0 }, { 0, 0x1000, 0 }, { 0, 0, 0x1000 } }, { 0, 0, 0 } };
    s32 i;

    SetLightMatrix(&light);
    SetFogNearFar(mist_start, chase_view_reach, 300);
    mist_start = 6500;
    chase_view_reach = 11500;
    chase_unread_near = 16800;
    chase_unread_far = 20300;
    chase_speed = 122;
    chase_unread_128 = 128;
    chase_over = 0;
    chase_start_zero_byte = 0;
    enemies_stopped = 0;
    chase_way_ridden = 0;
    road_pieces_passed = 0;
    piece_part_passed = 0;
    pieces_this_frame = 0;
    chase_start_zero_word = 0;
    motorcycle_volume = 0;
    chase_unread_volume = 0;
    nearest_enemy_volume = 0;
    motorcycle_volume_copy = 0;
    sound_first_kept = 0;
    sound_second_kept = 0;
    chase_strengths[0].full = 0xFFFF;
    chase_strengths[2].full = 0xFFFF;
    chase_strengths[4].full = 0xFFFF;
    chase_strengths[1].full = 0xFFFF;
    chase_strengths[3].full = 0xFFFF;
    for (i = 0; i < 5; i++) {
        chase_strengths[i].damageTaken = 0;
        chase_strengths[i].clearedAtStart = 0;
        chase_strengths[i].flash = 0;
        chase_strengths[i].face = 1;
        chase_strengths[i].left = chase_strengths[i].full;
    }
    story_end_going = 0;
    arcade_end_going = 0;
    backdrop_first_shown = 0;
    backdrop_second_shown = 0;
    backdrop_third_shown = 0;
    backdrop_fourth_shown = 0;
    chase_camera_way = 0;
    chase_fade_level = 0;
    chase_fade = 1;
    rider_order_shift = 0;
    if (chase_in_arcade == 0) {
        chase_events = story_chase_events;
    }
    if (chase_in_arcade == 1) {
        chase_events = arcade_chase_events;
    }
}

/*
 * @routine highway 800AD7AC LoadChaseFiles
 * WHAT IT DOES: loads the chase's three files.
 * HOW: the first holds the pictures; they are taken into the picture memory before the last file comes to the same
 *      place. The second holds the models that move.
 * Entry: nothing. Exit: the models at 801A0000 and the last file at 80120000.
 */
void LoadChaseFiles(void)
{
    DiscRead(chase_pictures_sector, chase_pictures_size, PICTURE_ROOM, 0);
    do {
    } while (DiscStep() != 0);
    LoadChasePictures();
    PlaceRoadPictures();
    DiscRead(rider_models_sector, rider_models_size, MODEL_ROOM, 0);
    do {
    } while (DiscStep() != 0);
    DiscRead(chase_last_file_sector, chase_last_file_size, PICTURE_ROOM, 0);
    do {
    } while (DiscStep() != 0);
}
