/* The sky that opens before the lance comes down. */
#include "lance.h"

#define BANDS 4
#define BAND_PIECES 16

extern ModelDrawRequest odin_lance_left_sky_request;
extern ModelDrawRequest odin_lance_right_sky_request;
extern MATRIX odin_lance_left_sky_matrix;
extern MATRIX odin_lance_right_sky_matrix;
extern TILE odin_lance_sky_tiles[2];
extern CVECTOR odin_lance_sky_colour;
extern s32 odin_lance_sky_side;
extern POLY_G4 odin_lance_sky_bands[BANDS][BAND_PIECES];

/*
 * @routine m_odin1 801B3DC0 DrawOdinLanceSky
 * WHAT IT DOES: Draws the two halves of the sky, which part in the end, for 35 frames.
 * HOW: The halves are meshes. For 20 frames one of them moves sideways and both are a quarter bright. Then they get bright in five frames, turn
 *      away from each other round the upright axis and go over to their other shapes, as far as the summon's timetable says. A clear tile over
 *      the whole view gives the picture a colour. In its first frame the task also fills four bands of chained quads; nothing here draws them.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawOdinLanceSky(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;
    s32 frame;
    s32 part;
    s32 i;
    s32 j;

    task = &effect_tasks[current_effect_task];
    matrix = (MATRIX *)FAST_RAM;
    if (!battle_paused && !task->frame) {
        for (i = 0; i < BANDS; i++) {
            for (j = 0; j < BAND_PIECES; j++) {
                odin_lance_sky_bands[i][j].tag = 0x08000000;
                setColour0(&odin_lance_sky_bands[i][j], 0x3AFFC040);
                setColour1(&odin_lance_sky_bands[i][j], 0);
                setColour2(&odin_lance_sky_bands[i][j], 0x3AFFC040);
                setColour3(&odin_lance_sky_bands[i][j], 0);
                if (j > 0) {
                    CatPrim(&odin_lance_sky_bands[i][j - 1], &odin_lance_sky_bands[i][j]);
                }
            }
        }
    }
    frame = task->frame;
    if (frame < 20) {
        odin_lance_right_sky_matrix.t[0] += 5;
        odin_lance_left_sky_request.fade = odin_lance_right_sky_request.fade = 0xC00;
    } else {
        frame -= 20;
        if (frame < 15) {
            part = (frame << 12) / 15;
            if (frame < 5) {
                part = (frame << 12) / 5;
                odin_lance_left_sky_request.fade = odin_lance_right_sky_request.fade = (part * -0xC00 >> 12) + 0xC00;
            } else {
                odin_lance_left_sky_request.fade = 0;
                odin_lance_right_sky_request.fade = 0;
            }
            if (!battle_paused) {
                RotMatrixY(8, &odin_lance_left_sky_matrix);
                RotMatrixY(-8, &odin_lance_right_sky_matrix);
                *(u32 *)&odin_lance_sky_colour = 0xFF8000;
                MoveOdinLanceSky(odin_lance_left_sky_mesh, odin_lance_left_sky_shape, odin_lance_left_sky_ways, odin_lance_sky_opening);
                MoveOdinLanceSky(odin_lance_right_sky_mesh, odin_lance_right_sky_shape, odin_lance_right_sky_ways, odin_lance_sky_opening);
            }
        } else {
            task->state = -1;
            return;
        }
    }
    SetFarColor(0, 0, 0);
    CompMatrix(&odin_lance_view_matrix, &odin_lance_left_sky_matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    battle_packet_pointer = DrawEffectModel(&odin_lance_left_sky_request, battle_frame->depths, 12, battle_packet_pointer);
    CompMatrix(&odin_lance_view_matrix, &odin_lance_right_sky_matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    battle_packet_pointer = DrawEffectModel(&odin_lance_right_sky_request, battle_frame->depths, 12, battle_packet_pointer);
    odin_lance_sky_colour.cd = 0x60;
    setColour0(&odin_lance_sky_tiles[odin_lance_sky_side], *(u32 *)&odin_lance_sky_colour);
    AddPrim(&battle_frame->depths[FARTHEST_DEPTH], &odin_lance_sky_tiles[odin_lance_sky_side]);
    odin_lance_sky_side ^= 1;
    if (!battle_paused) {
        task->frame++;
    }
}
