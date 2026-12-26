/* The opening names and the ending, picture after picture. */
#include "ff7.h"
#include "ending.h"

#define WIDTH 320
#define HEIGHT 240
#define DISC_HAS_MOVIE_PICTURE 10       /* state of the disc: a picture of the movie waits */

extern s16 opening_script[];
extern s16 ending_script[];
extern u32 dark_lists[];                /* a drawing list, a tile and its mode for each picture */
extern TILE dark_tiles[];
extern DR_MODE dark_modes[];
extern u32 drawing_lists[];

void MoviePlay(void);

/*
 * @routine ending 800A04C4 EndingRun
 * WHAT IT DOES: Runs the script of the opening or of the ending.
 * HOW: Each picture is cleared, then the script goes on and the tasks draw. When the script ends all begins again. In
 *      the opening a button ends it: the music fades and the picture gets dark in 64 steps. The ending never
 *      comes back. While a movie with 24 bits a point is shown, the area to be cleared is wider.
 * Entry: 0 the opening, 1 the ending. Exit: nothing.
 */
void EndingRun(s32 ending)
{
    u8 unused[256];
    RECT area;
    s16 level;

    while (1) {
        ScreenSet(WIDTH, HEIGHT, 512, 0, 0, 0);
        if (ending) {
            setRECT(&area, 0, 0, 960, 480);
        } else {
            setRECT(&area, 0, 0, 480, 480);
        }
        ClearImage(&area, 0, 0, 0);
        while (DrawSync(1) != 0) {
        }
        TasksClear();
        picture_time = 0;
        next_figure_packet = (POLY_FT4 *)PACKET_BUFFER;
        if (ending) {
            ScriptSet(ending_script);
        } else {
            ScriptSet(opening_script);
        }
        script_runs = 1;
        do {
            VSync(1);
            DrawSync(0);
            VSync(1);
            drawn_picture = ScreenShowNext(picture_time);
            if (drawn_picture) {
                next_figure_packet = (POLY_FT4 *)PACKET_BUFFER;
            }
            area.x = shown_scene_area->clip.x;
            area.y = shown_scene_area->clip.y;
            if (shown_display->isrgb24 == 0) {
                area.w = shown_scene_area->clip.w;
            } else {
                area.w = shown_scene_area->clip.w * 3 / 2;
            }
            area.h = shown_scene_area->clip.h;
            ClearImage(&area, 0, 0, 0);
            DrawSync(0);
            VSync(1);
            if (DiscStep() == DISC_HAS_MOVIE_PICTURE) {
                MoviePlay();
            }
            ClearOTagR(&drawing_lists[drawn_picture], 1);
            drawing_list = &drawing_lists[drawn_picture];
            ScriptStep();
            TasksRun();
            DrawOTag(&drawing_lists[drawn_picture]);
            VSync(1);
            if (!ending && (first_pad_pressed & ANY_BUTTON)) {
                goto pressed;
            }
        } while (script_runs);
    }
pressed:
    sound_command = SOUND_MUSIC_VOLUME;
    sound_first_value = 60;
    sound_second_value = 0;
    RunSoundCommand();
    for (level = 0; level < 255; level += 4) {
        drawn_picture = ScreenShowNext(picture_time);
        area.x = shown_scene_area->clip.x;
        area.y = shown_scene_area->clip.y;
        area.w = shown_scene_area->clip.w;
        area.h = shown_scene_area->clip.h;
        ClearImage(&area, 0, 0, 0);
        DrawSync(0);
        if (DiscStep() == DISC_HAS_MOVIE_PICTURE) {
            MoviePlay();
        }
        ClearOTagR(&drawing_lists[drawn_picture], 1);
        drawing_list = &drawing_lists[drawn_picture];
        TasksRun();
        DrawOTag(&drawing_lists[drawn_picture]);
        ClearOTagR(&dark_lists[drawn_picture], 1);
        SetTile(&dark_tiles[drawn_picture]);
        SetSemiTrans(&dark_tiles[drawn_picture], 1);
        setRGB0(&dark_tiles[drawn_picture], level, level, level);
        setXY0(&dark_tiles[drawn_picture], 0, 0);
        setWH(&dark_tiles[drawn_picture], WIDTH, HEIGHT);
        AddPrim(&dark_lists[drawn_picture], &dark_tiles[drawn_picture]);
        SetDrawMode(&dark_modes[drawn_picture], 0, 0, GetTPage(2, 2, 0, 0), 0);
        AddPrim(&dark_lists[drawn_picture], &dark_modes[drawn_picture]);
        DrawOTag(&dark_lists[drawn_picture]);
    }
    VSync(4);
    ResetGraph(1);
}
