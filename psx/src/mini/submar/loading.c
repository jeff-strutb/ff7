/* The submarine game's files: its sounds, its two pictures and the stage. */
#include "ff7.h"
#include "submar.h"

/* One part of a picture file: its place in video memory, then its data. */
typedef struct {
    u32 size;
    s16 x, y, w, h;
} PictureBlock;

#define BLOCK(file) ((PictureBlock *)(file))
#define PICTURE_FILE ((u32 *)0x80100000)

/*
 * @routine submar 800A12EC StartSubNoises
 * WHAT IT DOES: Loads the two sound files and starts the sounds that run all through the game.
 * HOW: The volumes of the music and of three channels come first, then the two sounds of the engine.
 * Entry: the stage, which is not used. Exit: the sound data sub_first_sound_data and sub_second_sound_data.
 */
void StartSubNoises(s32 stage)
{
    DiscRead(sub_first_sound_file.sector, sub_first_sound_file.size, sub_first_sound_data, 0);
    while (DiscStep()) {
    }
    DiscRead(sub_second_sound_file.sector, sub_second_sound_file.size, sub_second_sound_data, 0);
    while (DiscStep()) {
    }
    sound_command.command = 192;
    sound_command.values[0] = 1;
    RunSoundCommand();
    sound_command.command = 160;
    sound_command.values[0] = 126;
    RunSoundCommand();
    sound_command.command = 161;
    sound_command.values[0] = 1;
    RunSoundCommand();
    sound_command.command = 162;
    sound_command.values[0] = 1;
    RunSoundCommand();
    sound_command.command = 163;
    sound_command.values[0] = 126;
    RunSoundCommand();
    sound_command.command = 41;
    sound_command.values[0] = 64;
    sound_command.values[1] = 568;
    RunSoundCommand();
    sound_command.command = 42;
    sound_command.values[0] = 64;
    sound_command.values[1] = 560;
    RunSoundCommand();
}

/*
 * @routine submar 800A1444 SubPictureLoad
 * WHAT IT DOES: Puts a picture file into video memory and notes where its parts went.
 * HOW: Of the palettes only one row of 256 colours is sent. A part without data is passed over.
 * Entry: the file, the record to fill. Exit: the record; it stays as it was when the file is no picture.
 */
void SubPictureLoad(u32 *file, PictureInfo *picture)
{
    RECT area;
    s32 mode;
    u16 *tpage;

    if (*(u16 *)file == 0x10) {
        mode = file[1] & 7;
        picture->mode = mode;
        if (file[1] & 8) {
            file += 2;
            if (BLOCK(file)->size > 4) {
                area.x = BLOCK(file)->x;
                area.y = BLOCK(file)->y;
                area.w = 256;
                area.h = 1;
                LoadImage(&area, file + 3);
                picture->clut = getClut(BLOCK(file)->x, BLOCK(file)->y);
                picture->palette.x = area.x;
                picture->palette.y = area.y;
                picture->palette.w = area.w;
                picture->palette.h = area.h;
            }
            file = (u32 *)((u8 *)file + BLOCK(file)->size);
        } else {
            file += 2;
        }
        if (BLOCK(file)->size > 4) {
            LoadImage(file + 1, file + 3);
            tpage = &picture->tpage;
            *tpage = getTPage(mode, 1, BLOCK(file)->x, BLOCK(file)->y);
            picture->area.x = BLOCK(file)->x;
            picture->area.y = BLOCK(file)->y;
            picture->area.w = BLOCK(file)->w;
            picture->area.h = BLOCK(file)->h;
        }
    }
}

/*
 * @routine submar 800A162C SubPanelPicturesLoad
 * WHAT IT DOES: Loads the two pictures of the panel into video memory.
 * HOW: Both go through the same place in main memory, one after the other.
 * Entry: nothing. Exit: the records sub_message_picture and sub_panel_picture.
 */
void SubPanelPicturesLoad(void)
{
    DiscReadPacked(sub_message_picture_file.sector, sub_message_picture_file.size, PICTURE_FILE, 0);
    while (DiscStep()) {
    }
    SubPictureLoad(PICTURE_FILE, &sub_message_picture);
    DiscReadPacked(sub_panel_picture_file.sector, sub_panel_picture_file.size, PICTURE_FILE, 0);
    while (DiscStep()) {
    }
    SubPictureLoad(PICTURE_FILE, &sub_panel_picture);
}

/*
 * @routine submar 800A16BC SubStageLoad
 * WHAT IT DOES: Loads a stage and brings its values into the form the game uses.
 * HOW: The routes and the enemies are set up. The least depth is given in cells and is kept to 0-15, as is the
 *      number added to every depth of the map. The torpedoes' lives follow from their ranges and speeds.
 * Entry: the stage. Exit: sub_stage, the routes and the enemies.
 */
void SubStageLoad(u8 stage)
{
    s32 floor;
    s32 shift;

    if (stage < 6) {
        DiscRead(sub_stage_files[stage * 2], sub_stage_files[stage * 2 + 1], sea_map, 0);
        while (DiscStep()) {
        }
    }
    LoadEnemyRoutes(enemy_route_points);
    PlaceEnemySubs(sub_stage.enemies);
    floor = sub_stage.floor;
    if (floor < 0 || floor > 15) {
        floor = 0;
    }
    floor = CELL_OF(floor);
    sub_stage.floor = floor;
    shift = sub_stage.heightShift;
    if (shift < 0 || shift > 15) {
        shift = 0;
    }
    sub_stage.heightShift = shift;
    sub_stage.torpedoLife = (sub_stage.torpedoRange << 12) / sub_stage.torpedoSpeed;
    sub_stage.enemyTorpedoLife = (sub_stage.enemyTorpedoRange << 12) / sub_stage.enemyTorpedoSpeed;
}
