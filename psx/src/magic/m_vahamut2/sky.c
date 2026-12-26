/* The sky over the sea of clouds of the summon Neo Bahamut. */
#include "neo_bahamut.h"

/* A plain colour, and two areas that shade into it above and below the horizon. They use the same words as the battle's own packets. */
#define TILE_CODE 0x60000000
#define SHADED_CODE 0x3A000000

/* Working memory for the horizon, in the fast RAM. */
typedef struct {
    MATRIX matrix;              /* 00 */
    VECTOR scale;               /* 20 */
    DVECTOR screen[3];          /* 30: the horizon, and the ends of the light above and below it */
    s32 cue;                    /* 3C */
    s32 flag;                   /* 40 */
} HorizonWork;

extern TILE horizon_sky_tiles[2];
extern POLY_G4 horizon_upper_shades[2];
extern POLY_G4 horizon_lower_shades[2];
extern CVECTOR horizon_sky_colour;
extern CVECTOR horizon_light_colour;
extern s32 horizon_side;
extern SVECTOR horizon_middle;
extern SVECTOR horizon_top;
extern SVECTOR horizon_bottom;
extern HorizonWork *horizon_work;

/*
 * @routine m_vahamut2 801B4DD4 RunNeoBahamutSky
 * WHAT IT DOES: Draws the sky over the sea of clouds for 370 frames.
 * HOW: Fills the screen with one colour and lays two shaded areas over it that are brightest at the horizon. Three points far ahead tell where the
 *      horizon and their ends are on the screen; the view is made level across for that. After 218 frames the colours go three quarters of the way
 *      to black in 42 frames, come back in 15 and stay for 95.
 * Entry: nothing; the running task counts the frames. Exit: horizon_side changes sides, one set of packets for each picture.
 */
void RunNeoBahamutSky(void)
{
    MovingEffectTask *task;
    u32 sky;
    u32 light;
    s32 frame;
    s32 done;
    s32 i;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 218) {
    } else {
        frame -= 218;
        if (frame < 42) {
            done = (frame << 12) / 42;
            done = done * 0xC00 >> 12;
            SetFarColor(0, 0, 0);
            DpqColor(&horizon_sky_colour, done, (CVECTOR *)&sky);
            DpqColor(&horizon_light_colour, done, (CVECTOR *)&light);
            setColour0(&horizon_sky_tiles[horizon_side], sky & 0xFFFFFF | TILE_CODE);
            setColour2(&horizon_upper_shades[horizon_side], setColour3(&horizon_upper_shades[horizon_side], setColour0(&horizon_lower_shades[horizon_side],
                setColour1(&horizon_lower_shades[horizon_side], light & 0xFFFFFF | SHADED_CODE))));
        } else {
            frame -= 42;
            if (frame < 15) {
                done = 0x1000 - (frame << 12) / 15;
                done = done * 0xC00 >> 12;
                SetFarColor(0, 0, 0);
                DpqColor(&horizon_sky_colour, done, (CVECTOR *)&sky);
                DpqColor(&horizon_light_colour, done, (CVECTOR *)&light);
                setColour0(&horizon_sky_tiles[horizon_side], sky & 0xFFFFFF | TILE_CODE);
                setColour2(&horizon_upper_shades[horizon_side], setColour3(&horizon_upper_shades[horizon_side], setColour0(&horizon_lower_shades[horizon_side],
                    setColour1(&horizon_lower_shades[horizon_side], light & 0xFFFFFF | SHADED_CODE))));
            } else {
                frame -= 15;
                if (frame < 95) {
                    if (!frame) {
                        for (i = 0; i < 2; i++) {
                            setColour0(&horizon_sky_tiles[i], *(u32 *)&horizon_sky_colour | TILE_CODE);
                            setColour2(&horizon_upper_shades[i], setColour3(&horizon_upper_shades[i], setColour0(&horizon_lower_shades[i],
                                setColour1(&horizon_lower_shades[i], *(u32 *)&horizon_light_colour | SHADED_CODE))));
                        }
                    }
                } else {
                    task->state = -1;
                    return;
                }
            }
        }
    }
    AddPrim(&battle_frame->depths[FARTHEST_DEPTH], &horizon_sky_tiles[horizon_side]);
    horizon_work->matrix = neo_bahamut_view;
    OrthonormalizeFromSecondColumn(&horizon_work->matrix);
    horizon_work->scale.vx = horizon_work->scale.vy = horizon_work->scale.vz = 0x3800;
    ScaleMatrix(&horizon_work->matrix, &horizon_work->scale);
    SetRotMatrix(&horizon_work->matrix);
    SetTransMatrix(&horizon_work->matrix);
    RotTransPers3(&horizon_middle, &horizon_top, &horizon_bottom, (u32 *)&horizon_work->screen[0], (u32 *)&horizon_work->screen[1],
        (u32 *)&horizon_work->screen[2], &horizon_work->cue, &horizon_work->flag);
    horizon_upper_shades[horizon_side].y0 = horizon_upper_shades[horizon_side].y1 = horizon_work->screen[1].vy;
    horizon_upper_shades[horizon_side].y2 = horizon_upper_shades[horizon_side].y3 = horizon_work->screen[0].vy;
    horizon_lower_shades[horizon_side].y0 = horizon_lower_shades[horizon_side].y1 = horizon_work->screen[0].vy;
    horizon_lower_shades[horizon_side].y2 = horizon_lower_shades[horizon_side].y3 = horizon_work->screen[2].vy;
    AddPrim(&battle_frame->depths[FARTHEST_DEPTH - 3], &horizon_upper_shades[horizon_side]);
    AddPrim(&battle_frame->depths[FARTHEST_DEPTH - 3], &horizon_lower_shades[horizon_side]);
    horizon_side ^= 1;
    if (!battle_paused) {
        task->frame++;
    }
}
