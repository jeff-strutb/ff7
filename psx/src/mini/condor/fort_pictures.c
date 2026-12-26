/* The pictures made of sprites, and the numbers of damage that rise from the units. */
#include "condor.h"

#define SET_UV(p, u, v) (p)->u0 = (u), (p)->v0 = (v)

/*
 * @routine condor 800A2640 DrawDamageNumbers
 * WHAT IT DOES: Moves and draws the numbers of damage and healing.
 * HOW: A number lives for 35 frames and rises one line every two frames. In its second frame its picture gets the
 *      colours: palette 0 for damage, 4 for healing.
 * Entry: nothing. Exit: nothing.
 */
void DrawDamageNumbers(void)
{
    s16 frame;
    s32 i;

    for (i = 0; i < DAMAGE_NUMBERS; i++) {
        if (damage_numbers[i].frame) {
            damage_numbers[i].frame++;
            frame = damage_numbers[i].frame & 0x7FFF;
            if ((frame & 0x7FFF) == 2) {
                if (!(damage_numbers[i].frame & 0x8000)) {
                    SetFortPicturePalette(i + DAMAGE_PICTURES, 0);
                } else {
                    SetFortPicturePalette(i + DAMAGE_PICTURES, 4);
                }
            }
            if (frame >= 36) {
                damage_numbers[i].frame = 0;
            } else {
                fort_pictures[i + DAMAGE_PICTURES].x = damage_numbers[i].x;
                fort_pictures[i + DAMAGE_PICTURES].y = damage_numbers[i].y - (frame >> 1);
                DrawFortPicture(i + DAMAGE_PICTURES, 0xFFFF, 0);
            }
        }
    }
}

/*
 * @routine condor 800A2798 SetDamageNumber
 * WHAT IT DOES: Writes a number of damage as its two last digits.
 * HOW: Copies the digits into the sheet of damage numbers, which has room for sixteen side by side. The tens are left
 *      blank for a number below 10.
 * Entry: the damage number's slot, the number. Exit: damage_number_added counts the numbers that were written.
 */
void SetDamageNumber(s32 slot, s32 amount)
{
    s32 digit;
    s32 row;
    s32 *to;

    digit = amount % 100 / 10;
    to = &damage_number_pixels[0][slot * 2];
    if (digit || amount >= 100) {
        for (row = 0; row < 8; row++) {
            *to = FORT_GLYPHS[row][digit];
            to += 32;
        }
    } else {
        for (row = 0; row < 8; row++) {
            *to = 0;
            to += 32;
        }
    }
    digit = amount % 10;
    to = &damage_number_pixels[0][slot * 2];
    for (row = 0; row < 8; row++) {
        to[1] = FORT_GLYPHS[row][digit];
        to += 32;
    }
    damage_number_added++;
}

/*
 * @routine condor 800A28E4 SetupFortPicture
 * WHAT IT DOES: Sets a picture up that is made of tiles.
 * HOW: Takes the next free sprites of both draw buffers, one for each tile, and gives them their place on the
 *      texture page. Palettes from line 256 on stand 64 to the left and 256 further up.
 * Entry: the picture's number, its size in tiles, its place on the page, the page's depth, the kind of blending plus 1
 *      or 0 for none, the page's place, the palette's place, the place it is drawn relative to. Exit: fort_next_sprite is the
 *      next free sprite.
 */
void SetupFortPicture(u16 index, u16 columns, u16 rows, u16 u, u16 v, u16 depth, u16 blend, u16 pageX, u16 pageY,
                   u16 clutX, u16 clutY, FortCursor *shift)
{
    FortPicture *picture;
    u16 rate;
    u16 clut;
    s32 row;
    s32 column;

    if (!blend) {
        rate = 0;
    } else {
        rate = blend - 1;
    }
    picture = &fort_pictures[index];
    picture->first = fort_next_sprite;
    picture->columns = columns;
    picture->rows = rows;
    picture->x = 0;
    picture->y = 0;
    picture->shift = shift;
    if (clutY >= 256) {
        clut = GetClut(clutX - 64, clutY - 256);
    } else {
        clut = GetClut(clutX, clutY);
    }
    SetDrawMode(&picture->mode, 0, 0, (u16)GetTPage(depth, rate, pageX, pageY), 0);
    for (row = 0; row < picture->rows; row++) {
        for (column = 0; column < picture->columns; column++) {
            if (blend) {
                SetSemiTrans(&fort_buffers[0].sprites[fort_next_sprite], 1);
                SetSemiTrans(&fort_buffers[1].sprites[fort_next_sprite], 1);
            }
            fort_buffers[0].sprites[fort_next_sprite].clut = clut;
            fort_buffers[1].sprites[fort_next_sprite].clut = clut;
            SET_UV(&fort_buffers[0].sprites[fort_next_sprite], u + column * 16, v + row * 16);
            SET_UV(&fort_buffers[1].sprites[fort_next_sprite], u + column * 16, v + row * 16);
            fort_next_sprite++;
        }
    }
}

/*
 * @routine condor 800A2B40 DrawFortPicture
 * WHAT IT DOES: Draws a picture that is made of tiles.
 * HOW: Adds the picture's shift to its place, puts its sprites side by side relative to the view and adds the draw mode
 *      last, so that it comes first.
 * Entry: the picture's number, its place, or 65535 to keep the place it has. Exit: nothing.
 */
void DrawFortPicture(u16 index, u16 x, u16 y)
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

/*
 * @routine condor 800A2CB4 SetFortPicturePalette
 * WHAT IT DOES: Gives a picture another palette.
 * HOW: Sets it in the picture's sprites in both draw buffers. The palettes stand from line 240 on.
 * Entry: the picture's number, the palette's number. Exit: nothing.
 */
void SetFortPicturePalette(u16 index, u16 palette)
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
