/* The drawing of the map under the battle. */
#include "condor.h"

/*
 * @routine condor 800A46E4 DrawFortMap
 * WHAT IT DOES: Draws the part of the map that is in view.
 * HOW: The map is a picture of 16 by 16 tiles. Four texture pages can show at once: left and right, and once more below
 *      where the view goes over the end of a page. Each part ends with the draw mode of its page. Line 496 of a page
 *      holds a palette, so the last row of tiles starts a line earlier.
 * Entry: the list of packets. Exit: always 1.
 */
s16 DrawFortMap(u32 *ot)
{
    SPRT_16 *tile;
    s32 page;
    s32 height;
    s32 top;
    s32 bottom;
    s32 end;
    s32 shiftX;
    s32 shiftY;
    s32 u;
    s32 v;
    s32 x;
    s32 y;
    s32 line;
    s32 width;

    tile = fort_current_buffer->tiles;
    page = (fort_drawn_view_y >> 8) * 2;
    height = 256 - (fort_drawn_view_y & 0xF0);
    shiftX = fort_drawn_view_x % 16;
    top = fort_drawn_view_y & ~15;
    shiftY = *(s16 *)&fort_drawn_view_y & 15;
    if (height >= 224) {
        height = 224;
    }
    bottom = height + top;
    /* The original has a limit here that nothing reads; its value is not known. 512 is the height of the texture memory. */
    end = bottom & ~15;
    if (end > 512) {
        end = 512;
    }
    for (v = top, y = -shiftY; v < bottom; v += 16, y += 16) {
        line = v;
        if (v == 496) {
            line = 495;
        }
        for (u = fort_drawn_view_x & 0xFF0, x = -shiftX; u < 256; u += 16) {
            tile->x0 = x;
            x += 16;
            tile->u0 = u;
            tile->v0 = line;
            tile->y0 = y;
            addPrim(&ot[4095], tile);
            tile++;
        }
    }
    AddPrim(&ot[4095], &fort_current_buffer->tileModes[page++]);
    for (v = top, y = -shiftY; v < bottom; v += 16, y += 16) {
        line = v;
        if (v == 496) {
            line = 495;
        }
        width = fort_drawn_view_x + 64;
        for (u = 0, x = 256 - fort_drawn_view_x; u < width; u += 16) {
            tile->x0 = x;
            x += 16;
            tile->u0 = u;
            tile->v0 = line;
            tile->y0 = y;
            addPrim(&ot[4095], tile);
            tile++;
        }
    }
    AddPrim(&ot[4095], &fort_current_buffer->tileModes[page++]);
    height = (top & 0xF0) - 32;
    if (height > 0) {
        if (height >= 224) {
            height = 224;
        }
        for (v = 0, y = 256 - (fort_drawn_view_y & 255); v < height; v += 16, y += 16) {
            line = v;
            if (v == 496) {
                line = 495;
            }
            for (u = fort_drawn_view_x & 0xFF0, x = -shiftX; u < 256; u += 16) {
                tile->x0 = x;
                x += 16;
                tile->u0 = u;
                tile->v0 = line;
                tile->y0 = y;
                addPrim(&ot[4095], tile);
                tile++;
            }
        }
        AddPrim(&ot[4095], &fort_current_buffer->tileModes[page++]);
        for (v = 0, y = 256 - (fort_drawn_view_y & 255); v < height; v += 16, y += 16) {
            line = v;
            if (v == 496) {
                line = 495;
            }
            width = fort_drawn_view_x + 64;
            for (u = 0, x = 256 - fort_drawn_view_x; u < width; u += 16) {
                tile->x0 = x;
                x += 16;
                tile->u0 = u;
                tile->v0 = line;
                tile->y0 = y;
                addPrim(&ot[4095], tile);
                tile++;
            }
        }
        AddPrim(&ot[4095], &fort_current_buffer->tileModes[page]);
    }
    return 1;
}
