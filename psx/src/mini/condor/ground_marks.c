/* The lines drawn on the ground: the limit for new units, and the outlines of the pieces it is made of. */
#include "condor.h"

/*
 * @routine condor 800A1A80 DrawFortLimitLine
 * WHAT IT DOES: Draws the red line behind which units can be placed, while it fades.
 * HOW: The line gets two steps darker each frame. In the first part of the battle it lies at a fixed height, later at
 *      the limit. A packet with the draw mode goes in front of it.
 * Entry: nothing. Exit: fort_limit_glow is the brightness that is left.
 */
void DrawFortLimitLine(void)
{
    if (fort_limit_glow) {
        fort_limit_glow -= 2;
        fort_current_buffer->limitLine.x0 = -96;
        fort_current_buffer->limitLine.x1 = 512;
        if (fort_phase == 1) {
            fort_current_buffer->limitLine.y0 = fort_current_buffer->limitLine.y1 = 278;
        } else {
            fort_current_buffer->limitLine.y0 = fort_current_buffer->limitLine.y1 = fort_place_limit - 394;
        }
        fort_current_buffer->limitLine.r0 = fort_limit_glow;
        fort_current_buffer->limitLine.g0 = 0;
        fort_current_buffer->limitLine.b0 = 0;
        AddPrim(&fort_current_buffer->ot[4094], &fort_current_buffer->limitLine);
        SetDrawMode(&fort_current_buffer->limitMode, 0, 0, (u16)GetTPage(0, 1, 832, 0), 0);
        AddPrim(&fort_current_buffer->ot[4094], &fort_current_buffer->limitMode);
    }
}

/*
 * @routine condor 800A1B94 DrawFortGroundMarks
 * WHAT IT DOES: Draws the outlines of the pieces of ground, and fills the chosen piece and the ones beside it.
 * HOW: Each outline is a closed line of three corners, drawn when it faces the camera and is near enough. The chosen
 *      piece and its three neighbours have a triangle each in the draw buffer.
 * Entry: the place in the list of packets, the draw buffer's number. Exit: nothing.
 */
void DrawFortGroundMarks(u32 *ot, s32 buffer)
{
    s32 p;
    s32 depth;
    s32 flag;
    LINE_F4 *outline;
    FortGroundPiece *piece;
    POLY_F3 *mark;
    s32 i;

    outline = fort_ground_outlines[buffer];
    piece = fort_ground;
    for (i = 0; i < fort_ground_count; i++, piece++, outline++) {
        if (RotAverageNclip4(&piece->corners[0], &piece->corners[1], &piece->corners[2], &piece->corners[0], &outline->x0,
                             &outline->x1, &outline->x2, &outline->x3, &p, &depth, &flag) > 0 &&
            depth > 0 && depth < 4096) {
            AddPrim(ot, outline);
        }
    }
    if (fort_chosen_ground != NO_PIECE) {
        mark = fort_current_buffer->marks;
        piece = &fort_ground[fort_chosen_ground];
        RotAverageNclip3(&piece->corners[0], &piece->corners[1], &piece->corners[2], &mark->x0, &mark->x1, &mark->x2, &p,
                         &depth, &flag);
        AddPrim(ot, mark);
        mark++;
        if (fort_ground[fort_chosen_ground].neighbours[0] != NO_PIECE) {
            piece = &fort_ground[fort_ground[fort_chosen_ground].neighbours[0]];
            RotAverageNclip3(&piece->corners[0], &piece->corners[1], &piece->corners[2], &mark->x0, &mark->x1, &mark->x2,
                             &p, &depth, &flag);
            AddPrim(ot, mark);
        }
        mark++;
        if (fort_ground[fort_chosen_ground].neighbours[1] != NO_PIECE) {
            piece = &fort_ground[fort_ground[fort_chosen_ground].neighbours[1]];
            RotAverageNclip3(&piece->corners[0], &piece->corners[1], &piece->corners[2], &mark->x0, &mark->x1, &mark->x2,
                             &p, &depth, &flag);
            AddPrim(ot, mark);
        }
        mark++;
        if (fort_ground[fort_chosen_ground].neighbours[2] != NO_PIECE) {
            piece = &fort_ground[fort_ground[fort_chosen_ground].neighbours[2]];
            RotAverageNclip3(&piece->corners[0], &piece->corners[1], &piece->corners[2], &mark->x0, &mark->x1, &mark->x2,
                             &p, &depth, &flag);
            AddPrim(ot, mark);
        }
    }
}
