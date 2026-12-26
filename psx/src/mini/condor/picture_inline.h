/* The routines for pictures made of tiles, as the original copied them into the panels. DrawFortPicture and
 * SetFortPicturePalette also exist by themselves, as DrawFortPicture and SetFortPicturePalette, with the same bodies as here.
 * Include this after condor.h. */
#ifndef PICTURE_INLINE_H
#define PICTURE_INLINE_H

#define KEEP_PLACE 0xFFFF            /* instead of a place: the picture stays where its record says */

/* Puts a picture at a place of the map. */
#define PLACE_PICTURE(index, left, top) \
    fort_pictures[index].x = (left), fort_pictures[index].y = (top)

/* DrawFortPicture: draws a picture relative to the view. */
extern __inline__ void DrawFortPicture(u16 index, u16 x, u16 y)
{
    u32 *ot;
    FortPicture *picture;
    FortCursor *shift;
    SPRT_16 *sprite;
    s32 row;
    s32 column;

    ot = fort_current_buffer->ot;
    picture = &fort_pictures[index];
    if (x != 0xFFFF) {
        picture->x = x;
        picture->y = y;
    }
    shift = picture->shift;
    if (shift) {
        picture->x += shift->x;
        picture->y += shift->y;
    }
    sprite = &fort_current_buffer->sprites[picture->first];
    for (row = 0; row < picture->rows * 16; row += 16) {
        for (column = 0; column < picture->columns * 16; column += 16) {
            sprite->x0 = picture->x + column - fort_view_x;
            sprite->y0 = picture->y + row - fort_view_y;
            addPrim(ot, sprite);
            sprite++;
        }
    }
    AddPrim(ot, &picture->mode);
}

/* SetFortPicturePalette: gives a picture another palette. */
extern __inline__ void SetFortPicturePalette(u16 index, u16 palette)
{
    FortPicture *picture;
    SPRT_16 *first;
    SPRT_16 *second;
    s32 count;
    s32 i;
    u16 clut;

    picture = &fort_pictures[index];
    count = picture->columns * picture->rows;
    first = &fort_buffers[0].sprites[picture->first];
    second = &fort_buffers[1].sprites[picture->first];
    clut = GetClut(896, palette + 240);
    for (i = 0; i < count; i++) {
        first->clut = second->clut = clut;
        first++;
        second++;
    }
}

/* Gives a picture another part of its texture page. */
extern __inline__ void SetFortPictureSource(u16 index, u16 u, u16 v)
{
    FortPicture *picture;
    SPRT_16 *first;
    SPRT_16 *second;
    s32 row;
    s32 column;

    picture = &fort_pictures[index];
    first = &fort_buffers[0].sprites[picture->first];
    second = &fort_buffers[1].sprites[picture->first];
    for (row = 0; row < picture->rows * 16; row += 16) {
        for (column = 0; column < picture->columns * 16; column += 16) {
            first->u0 = second->u0 = u + column;
            first->v0 = second->v0 = v + row;
            first++;
            second++;
        }
    }
}

#endif
