#include "game.h"

/* WHAT IT DOES: Draws nothing. It stands in the tables of span routines for the cases that have
 *      no routine.
 * HOW: The function is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006AF3C0 ff7 DrawNoSpans */
void DrawNoSpans(void)
{
}

/* WHAT IT DOES: Fills a trapezoid with one colour.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Walks
 *      the left and the right edge down row by row; every pixel between them takes the colour.
 *      The case: no texture, one colour, no blending, no depth test.
 * Entry: the span record, set up by the caller. Reached through a table of span routines.
 * Exit: nothing; the colour buffer and the running values of the record are changed. */
/* @behaves 0x006AF3C5 ff7 FillFlatSpans */
void FillFlatSpans(SpanState *s)
{
    u16 *pixel;
    int left;
    int right;
    int count;

    s->row = s->target + (s->y << 12);
    left = s->left.whole;
    right = s->right.whole;
    do {
        count = right - left;
        if (count > 0) {
            s->pixels += count;
            pixel = (u16 *)s->row + left;
            do {
                *pixel = (u16)s->color;
                pixel++;
                count--;
            } while (count > 0);
        }
        s->left.all += s->leftStep.all;
        left = s->left.whole;
        s->right.all += s->rightStep.all;
        right = s->right.whole;
        s->row += s->pitch;
        s->rows--;
    } while (s->rows > 0);
}

/* WHAT IT DOES: Fills a trapezoid with one colour behind the depth test.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Walks
 *      the left and the right edge down row by row; a pixel is drawn where its depth is not
 *      above the stored one, which then takes the new depth. The case: no texture, one colour,
 *      no blending, depth test.
 * Entry: the span record, set up by the caller. Reached through a table of span routines.
 * Exit: nothing; the colour buffer and the depth buffer and the running values of the record
 *        are changed. */
/* @behaves 0x006AF45B ff7 FillFlatDepthSpans */
void FillFlatDepthSpans(SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    int left;
    int right;
    int count;
    u32 z;

    s->row = s->target + (s->y << 12);
    s->zRow = s->zTarget + (s->y << 12);
    left = s->left.whole;
    right = s->right.whole;
    do {
        count = right - left;
        if (count > 0) {
            s->pixels += count;
            pixel = (u16 *)s->row + left;
            depth = (u32 *)s->zRow + left;
            z = s->z;
            do {
                if (z <= *depth) {
                    *depth = z;
                    *pixel = (u16)s->color;
                }
                pixel++;
                depth++;
                z += s->zStep;
                count--;
            } while (count > 0);
        }
        s->zRow += s->zPitch;
        s->zLeft += s->zLeftStep;
        s->z = s->zLeft;
        s->left.all += s->leftStep.all;
        left = s->left.whole;
        s->right.all += s->rightStep.all;
        right = s->right.whole;
        s->row += s->pitch;
        s->rows--;
    } while (s->rows > 0);
}

/* WHAT IT DOES: Blends one colour into a trapezoid behind the depth test.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Walks
 *      the left and the right edge down row by row; a pixel is drawn where its depth is not
 *      above the stored one. The sum of the two entries of the blend table is stored as it is.
 *      The depth buffer keeps its values. The case: no texture, one colour, blending with half
 *      and half, depth test. The table holds every colour at half its light, so the plain sum
 *      is the mean of both.
 * Entry: the span record, set up by the caller. Reached through a table of span routines.
 * Exit: nothing; the colour buffer and the running values of the record are changed. */
/* @behaves 0x006AF537 ff7 MixFlatDepthSpans */
void MixFlatDepthSpans(SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    int left;
    int right;
    int count;

    s->row = s->target + (s->y << 12);
    s->zRow = s->zTarget + (s->y << 12);
    left = s->left.whole;
    right = s->right.whole;
    do {
        count = right - left;
        if (count > 0) {
            s->pixels += count;
            pixel = (u16 *)s->row + left;
            depth = (u32 *)s->zRow + left;
            do {
                if (s->z <= *depth) {
                    *pixel = (u16)(s->blendIn[*pixel] + s->blendIn[s->color]);
                }
                pixel++;
                depth++;
                s->z += s->zStep;
                count--;
            } while (count > 0);
        }
        s->zRow += s->zPitch;
        s->zLeft += s->zLeftStep;
        s->z = s->zLeft;
        s->left.all += s->leftStep.all;
        left = s->left.whole;
        s->right.all += s->rightStep.all;
        right = s->right.whole;
        s->row += s->pitch;
        s->rows--;
    } while (s->rows > 0);
}

/* WHAT IT DOES: Blends one colour into a trapezoid behind the depth test, with the sum looked
 *      up.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Walks
 *      the left and the right edge down row by row; a pixel is drawn where its depth is not
 *      above the stored one. The sum of the two blend entries is an index to a second table,
 *      which gives the colour. The depth buffer keeps its values. The case: no texture, one
 *      colour, blending with the face added to the picture, depth test. The first table holds
 *      every colour at half its light, the second every colour at twice its light, held at the
 *      brightest; so both colours are added.
 * Entry: the span record, set up by the caller. Reached through a table of span routines.
 * Exit: nothing; the colour buffer and the running values of the record are changed. */
/* @behaves 0x006AF62F ff7 AddFlatDepthSpans */
void AddFlatDepthSpans(SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    int left;
    int right;
    int count;

    s->row = s->target + (s->y << 12);
    s->zRow = s->zTarget + (s->y << 12);
    left = s->left.whole;
    right = s->right.whole;
    do {
        count = right - left;
        if (count > 0) {
            s->pixels += count;
            pixel = (u16 *)s->row + left;
            depth = (u32 *)s->zRow + left;
            do {
                if (s->z <= *depth) {
                    *pixel = (u16)s->blendOut[s->blendIn[*pixel] + s->blendIn[s->color]];
                }
                pixel++;
                depth++;
                s->z += s->zStep;
                count--;
            } while (count > 0);
        }
        s->zRow += s->zPitch;
        s->zLeft += s->zLeftStep;
        s->z = s->zLeft;
        s->left.all += s->leftStep.all;
        left = s->left.whole;
        s->right.all += s->rightStep.all;
        right = s->right.whole;
        s->row += s->pitch;
        s->rows--;
    } while (s->rows > 0);
}

/* WHAT IT DOES: Fills a trapezoid with one colour for every row, behind the depth test.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Walks
 *      the left and the right edge down row by row; the colour of a row is made of the three
 *      parts at the left edge. A pixel is drawn where its depth is not above the stored one,
 *      which then takes the new depth. The case: no texture, smooth shading that changes only
 *      from row to row, no blending, depth test.
 * Entry: the span record, set up by the caller. Reached through a table of span routines.
 * Exit: nothing; the colour buffer and the depth buffer and the running values of the record
 *        are changed. */
/* @behaves 0x006AF731 ff7 FillRowShadedDepthSpans */
void FillRowShadedDepthSpans(SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    int left;
    int right;
    int count;
    u32 z;
    int color;

    s->row = s->target + (s->y << 12);
    s->zRow = s->zTarget + (s->y << 12);
    left = s->left.whole;
    right = s->right.whole;
    do {
        count = right - left;
        if (count > 0) {
            s->pixels += count;
            pixel = (u16 *)s->row + left;
            depth = (u32 *)s->zRow + left;
            z = s->z;
            color = s->redTable[s->redLeft.whole] | s->greenTable[s->greenLeft.whole] | s->blueTable[s->blueLeft.whole];
            do {
                if (z <= *depth) {
                    *depth = z;
                    *pixel = (u16)color;
                }
                pixel++;
                depth++;
                z += s->zStep;
                count--;
            } while (count > 0);
        }
        s->zRow += s->zPitch;
        s->zLeft += s->zLeftStep;
        s->z = s->zLeft;
        s->redLeft.all += s->redLeftStep.all;
        s->greenLeft.all += s->greenLeftStep.all;
        s->blueLeft.all += s->blueLeftStep.all;
        s->left.all += s->leftStep.all;
        left = s->left.whole;
        s->right.all += s->rightStep.all;
        right = s->right.whole;
        s->row += s->pitch;
        s->rows--;
    } while (s->rows > 0);
}

/* WHAT IT DOES: Fills a trapezoid with a colour that runs from pixel to pixel, behind the depth
 *      test.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Walks
 *      the left and the right edge down row by row; red, green and blue are stepped with every
 *      pixel and joined through tables in the record. A pixel is drawn where its depth is not
 *      above the stored one, which then takes the new depth. The case: no texture, smooth
 *      shading, no blending, depth test.
 * Entry: the span record, set up by the caller. Reached through a table of span routines.
 * Exit: nothing; the colour buffer and the depth buffer and the running values of the record
 *        are changed. */
/* @behaves 0x006AF8B8 ff7 FillSmoothDepthSpans */
void FillSmoothDepthSpans(SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    int left;
    int right;
    int count;
    int color;

    s->row = s->target + (s->y << 12);
    s->zRow = s->zTarget + (s->y << 12);
    left = s->left.whole;
    right = s->right.whole;
    do {
        count = right - left;
        if (count > 0) {
            s->pixels += count;
            pixel = (u16 *)s->row + left;
            depth = (u32 *)s->zRow + left;
            do {
                if (s->z <= *depth) {
                    *depth = s->z;
                    color = s->redColors[s->red.whole] | s->greenColors[s->green.whole] | s->blueColors[s->blue.whole];
                    *pixel = (u16)color;
                }
                pixel++;
                depth++;
                s->red.all += s->redStep.all;
                s->green.all += s->greenStep.all;
                s->blue.all += s->blueStep.all;
                s->z += s->zStep;
                count--;
            } while (count > 0);
        }
        s->zRow += s->zPitch;
        s->zLeft += s->zLeftStep;
        s->z = s->zLeft;
        s->redLeft.all += s->redLeftStep.all;
        s->red.all = s->redLeft.all;
        s->greenLeft.all += s->greenLeftStep.all;
        s->green.all = s->greenLeft.all;
        s->blueLeft.all += s->blueLeftStep.all;
        s->blue.all = s->blueLeft.all;
        s->left.all += s->leftStep.all;
        left = s->left.whole;
        s->right.all += s->rightStep.all;
        right = s->right.whole;
        s->row += s->pitch;
        s->rows--;
    } while (s->rows > 0);
}

/* WHAT IT DOES: Blends a running colour into a trapezoid behind the depth test.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Walks
 *      the left and the right edge down row by row; red, green and blue are stepped with every
 *      pixel. A pixel is drawn where its depth is not above the stored one. The sum of the two
 *      blend entries is stored as it is. The depth buffer keeps its values. The case: no
 *      texture, smooth shading, blending with half and half, depth test. The table holds every
 *      colour at half its light, so the plain sum is the mean of both.
 * Entry: the span record, set up by the caller. Reached through a table of span routines.
 * Exit: nothing; the colour buffer and the running values of the record are changed. */
/* @behaves 0x006AFAEE ff7 MixSmoothDepthSpans */
void MixSmoothDepthSpans(SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    int left;
    int right;
    int count;
    int color;

    s->row = s->target + (s->y << 12);
    s->zRow = s->zTarget + (s->y << 12);
    left = s->left.whole;
    right = s->right.whole;
    do {
        count = right - left;
        if (count > 0) {
            s->pixels += count;
            pixel = (u16 *)s->row + left;
            depth = (u32 *)s->zRow + left;
            do {
                if (s->z <= *depth) {
                    color = s->redColors[s->red.whole] | s->greenColors[s->green.whole] | s->blueColors[s->blue.whole];
                    *pixel = (u16)(s->blendIn[*pixel] + s->blendIn[color]);
                }
                pixel++;
                depth++;
                s->red.all += s->redStep.all;
                s->green.all += s->greenStep.all;
                s->blue.all += s->blueStep.all;
                s->z += s->zStep;
                count--;
            } while (count > 0);
        }
        s->zRow += s->zPitch;
        s->zLeft += s->zLeftStep;
        s->z = s->zLeft;
        s->redLeft.all += s->redLeftStep.all;
        s->red.all = s->redLeft.all;
        s->greenLeft.all += s->greenLeftStep.all;
        s->green.all = s->greenLeft.all;
        s->blueLeft.all += s->blueLeftStep.all;
        s->blue.all = s->blueLeft.all;
        s->left.all += s->leftStep.all;
        left = s->left.whole;
        s->right.all += s->rightStep.all;
        right = s->right.whole;
        s->row += s->pitch;
        s->rows--;
    } while (s->rows > 0);
}

/* WHAT IT DOES: Blends a running colour into a trapezoid behind the depth test, with the sum
 *      looked up.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Walks
 *      the left and the right edge down row by row; red, green and blue are stepped with every
 *      pixel. A pixel is drawn where its depth is not above the stored one. The sum of the two
 *      blend entries is an index to a second table, which gives the colour. The depth buffer
 *      keeps its values. The case: no texture, smooth shading, blending with the face added to
 *      the picture, depth test. The first table holds every colour at half its light, the
 *      second every colour at twice its light, held at the brightest; so both colours are
 *      added.
 * Entry: the span record, set up by the caller. Reached through a table of span routines.
 * Exit: nothing; the colour buffer and the running values of the record are changed. */
/* @behaves 0x006AFD36 ff7 AddSmoothDepthSpans */
void AddSmoothDepthSpans(SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    int left;
    int right;
    int count;
    int color;

    s->row = s->target + (s->y << 12);
    s->zRow = s->zTarget + (s->y << 12);
    left = s->left.whole;
    right = s->right.whole;
    do {
        count = right - left;
        if (count > 0) {
            s->pixels += count;
            pixel = (u16 *)s->row + left;
            depth = (u32 *)s->zRow + left;
            do {
                if (s->z <= *depth) {
                    color = s->redColors[s->red.whole] | s->greenColors[s->green.whole] | s->blueColors[s->blue.whole];
                    *pixel = (u16)s->blendOut[s->blendIn[*pixel] + s->blendIn[color]];
                }
                pixel++;
                depth++;
                s->red.all += s->redStep.all;
                s->green.all += s->greenStep.all;
                s->blue.all += s->blueStep.all;
                s->z += s->zStep;
                count--;
            } while (count > 0);
        }
        s->zRow += s->zPitch;
        s->zLeft += s->zLeftStep;
        s->z = s->zLeft;
        s->redLeft.all += s->redLeftStep.all;
        s->red.all = s->redLeft.all;
        s->greenLeft.all += s->greenLeftStep.all;
        s->green.all = s->greenLeft.all;
        s->blueLeft.all += s->blueLeftStep.all;
        s->blue.all = s->blueLeft.all;
        s->left.all += s->leftStep.all;
        left = s->left.whole;
        s->right.all += s->rightStep.all;
        right = s->right.whole;
        s->row += s->pitch;
        s->rows--;
    } while (s->rows > 0);
}

/* WHAT IT DOES: Draws a trapezoid with a palette texture, texel 0 left out.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Walks
 *      the left and the right edge down row by row; the texel is looked up by the masked whole
 *      parts of u and v. Texel 0 is left out. There is no depth test. The case: a texture of 8
 *      bits with a palette, one texel left out, no blending, no depth test. The colours of the
 *      corners are not used, a textured face has no shading.
 * Entry: the span record, set up by the caller. Reached through a table of span routines.
 * Exit: nothing; the colour buffer and the running values of the record are changed. */
/* @behaves 0x006AFF88 ff7 FillPaletteKeySpans */
void FillPaletteKeySpans(SpanState *s)
{
    u16 *pixel;
    int left;
    int right;
    int count;
    int texel;

    s->row = s->target + (s->y << 12);
    left = s->left.whole;
    right = s->right.whole;
    do {
        count = right - left;
        if (count > 0) {
            s->pixels += count;
            pixel = (u16 *)s->row + left;
            do {
                texel = ((u8 *)s->texture)[(s->u.whole & s->uMask) + ((s->v.whole & s->vMask) << s->vShift)];
                if (texel) {
                    *pixel = (u16)s->palette[texel];
                }
                pixel++;
                s->u.all += s->uStep.all;
                s->v.all += s->vStep.all;
                count--;
            } while (count > 0);
        }
        s->uLeft.all += s->uLeftStep.all;
        s->u.all = s->uLeft.all;
        s->vLeft.all += s->vLeftStep.all;
        s->v.all = s->vLeft.all;
        s->left.all += s->leftStep.all;
        left = s->left.whole;
        s->right.all += s->rightStep.all;
        right = s->right.whole;
        s->row += s->pitch;
        s->rows--;
    } while (s->rows > 0);
}

/* WHAT IT DOES: Draws a trapezoid with a palette texture behind the depth test, texel 0 left
 *      out.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Walks
 *      the left and the right edge down row by row; the texel is looked up by the masked whole
 *      parts of u and v. Texel 0 is left out. A pixel is drawn where its depth is not above the
 *      stored one, which then takes the new depth. The case: a texture of 8 bits with a
 *      palette, one texel left out, no blending, depth test. The colours of the corners are not
 *      used, a textured face has no shading.
 * Entry: the span record, set up by the caller. Reached through a table of span routines.
 * Exit: nothing; the colour buffer and the depth buffer and the running values of the record
 *        are changed. */
/* @behaves 0x006B010B ff7 FillPaletteKeyDepthSpans */
void FillPaletteKeyDepthSpans(SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    int left;
    int right;
    int count;
    int texel;

    s->row = s->target + (s->y << 12);
    s->zRow = s->zTarget + (s->y << 12);
    left = s->left.whole;
    right = s->right.whole;
    do {
        count = right - left;
        if (count > 0) {
            s->pixels += count;
            pixel = (u16 *)s->row + left;
            depth = (u32 *)s->zRow + left;
            do {
                texel = ((u8 *)s->texture)[(s->u.whole & s->uMask) + ((s->v.whole & s->vMask) << s->vShift)];
                if (texel && s->z <= *depth) {
                    *depth = s->z;
                    *pixel = (u16)s->palette[texel];
                }
                pixel++;
                depth++;
                s->u.all += s->uStep.all;
                s->v.all += s->vStep.all;
                s->z += s->zStep;
                count--;
            } while (count > 0);
        }
        s->zRow += s->zPitch;
        s->zLeft += s->zLeftStep;
        s->z = s->zLeft;
        s->uLeft.all += s->uLeftStep.all;
        s->u.all = s->uLeft.all;
        s->vLeft.all += s->vLeftStep.all;
        s->v.all = s->vLeft.all;
        s->left.all += s->leftStep.all;
        left = s->left.whole;
        s->right.all += s->rightStep.all;
        right = s->right.whole;
        s->row += s->pitch;
        s->rows--;
    } while (s->rows > 0);
}

/* WHAT IT DOES: Draws a trapezoid with a palette texture behind the depth test.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Walks
 *      the left and the right edge down row by row; the texel is looked up by the masked whole
 *      parts of u and v. A pixel is drawn where its depth is not above the stored one, which
 *      then takes the new depth. The case: a texture of 8 bits with a palette, every texel
 *      drawn, no blending, depth test. The colours of the corners are not used, a textured face
 *      has no shading.
 * Entry: the span record, set up by the caller. Reached through a table of span routines.
 * Exit: nothing; the colour buffer and the depth buffer and the running values of the record
 *        are changed. */
/* @behaves 0x006B02D4 ff7 FillPaletteDepthSpans */
void FillPaletteDepthSpans(SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    int left;
    int right;
    int count;
    int texel;

    s->row = s->target + (s->y << 12);
    s->zRow = s->zTarget + (s->y << 12);
    left = s->left.whole;
    right = s->right.whole;
    do {
        count = right - left;
        if (count > 0) {
            s->pixels += count;
            pixel = (u16 *)s->row + left;
            depth = (u32 *)s->zRow + left;
            do {
                texel = ((u8 *)s->texture)[(s->u.whole & s->uMask) + ((s->v.whole & s->vMask) << s->vShift)];
                if (s->z <= *depth) {
                    *depth = s->z;
                    *pixel = (u16)s->palette[texel];
                }
                pixel++;
                depth++;
                s->u.all += s->uStep.all;
                s->v.all += s->vStep.all;
                s->z += s->zStep;
                count--;
            } while (count > 0);
        }
        s->zRow += s->zPitch;
        s->zLeft += s->zLeftStep;
        s->z = s->zLeft;
        s->uLeft.all += s->uLeftStep.all;
        s->u.all = s->uLeft.all;
        s->vLeft.all += s->vLeftStep.all;
        s->v.all = s->vLeft.all;
        s->left.all += s->leftStep.all;
        left = s->left.whole;
        s->right.all += s->rightStep.all;
        right = s->right.whole;
        s->row += s->pitch;
        s->rows--;
    } while (s->rows > 0);
}

/* WHAT IT DOES: Draws a trapezoid with a palette texture.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Walks
 *      the left and the right edge down row by row; the texel is looked up by the masked whole
 *      parts of u and v. There is no depth test. The case: a texture of 8 bits with a palette,
 *      every texel drawn, no blending, no depth test. The colours of the corners are not used,
 *      a textured face has no shading.
 * Entry: the span record, set up by the caller. Reached through a table of span routines.
 * Exit: nothing; the colour buffer and the running values of the record are changed. */
/* @behaves 0x006B0498 ff7 FillPaletteSpans */
void FillPaletteSpans(SpanState *s)
{
    u16 *pixel;
    int left;
    int right;
    int count;
    int texel;

    s->row = s->target + (s->y << 12);
    left = s->left.whole;
    right = s->right.whole;
    do {
        count = right - left;
        if (count > 0) {
            s->pixels += count;
            pixel = (u16 *)s->row + left;
            do {
                texel = ((u8 *)s->texture)[(s->u.whole & s->uMask) + ((s->v.whole & s->vMask) << s->vShift)];
                *pixel = (u16)s->palette[texel];
                pixel++;
                s->u.all += s->uStep.all;
                s->v.all += s->vStep.all;
                count--;
            } while (count > 0);
        }
        s->uLeft.all += s->uLeftStep.all;
        s->u.all = s->uLeft.all;
        s->vLeft.all += s->vLeftStep.all;
        s->v.all = s->vLeft.all;
        s->left.all += s->leftStep.all;
        left = s->left.whole;
        s->right.all += s->rightStep.all;
        right = s->right.whole;
        s->row += s->pitch;
        s->rows--;
    } while (s->rows > 0);
}

/* WHAT IT DOES: Draws a trapezoid with a palette texture behind the depth test, texels taken
 *      from a table of offsets.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Walks
 *      the left and the right edge down row by row; the first texel of a row is looked up at
 *      the left edge, and a table gives the offset of every pixel from it. A pixel is drawn
 *      where its depth is not above the stored one, which then takes the new depth. The case: a
 *      texture of 8 bits with a palette, every texel drawn, no blending, depth test. The
 *      colours of the corners are not used, a textured face has no shading. Its place in the
 *      table is never chosen.
 * Entry: the span record, set up by the caller. Reached through a table of span routines.
 * Exit: nothing; the colour buffer and the depth buffer and the running values of the record
 *        are changed. */
/* @behaves 0x006B0612 ff7 FillPaletteOffsetDepthSpans */
void FillPaletteOffsetDepthSpans(SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    int left;
    int right;
    int count;
    int texel;
    u8 *source;

    s->row = s->target + (s->y << 12);
    s->zRow = s->zTarget + (s->y << 12);
    left = s->left.whole;
    right = s->right.whole;
    do {
        count = right - left;
        if (count > 0) {
            s->pixels += count;
            pixel = (u16 *)s->row + left;
            depth = (u32 *)s->zRow + left;
            s->texRow = s->texture + (s->uLeft.whole & s->uMask) + ((s->vLeft.whole & s->vMask) << s->vShift);
            s->texOffset = s->texOffsets;
            do {
                source = (u8 *)(s->texRow + *s->texOffset);
                s->texOffset++;
                if (s->z <= *depth) {
                    *depth = s->z;
                    texel = *source;
                    *pixel = (u16)s->palette[texel];
                }
                pixel++;
                depth++;
                s->z += s->zStep;
                count--;
            } while (count > 0);
        }
        s->zRow += s->zPitch;
        s->zLeft += s->zLeftStep;
        s->z = s->zLeft;
        s->uLeft.all += s->uLeftStep.all;
        s->u.all = s->uLeft.all;
        s->vLeft.all += s->vLeftStep.all;
        s->v.all = s->vLeft.all;
        s->left.all += s->leftStep.all;
        left = s->left.whole;
        s->right.all += s->rightStep.all;
        right = s->right.whole;
        s->row += s->pitch;
        s->rows--;
    } while (s->rows > 0);
}

/* WHAT IT DOES: Blends a palette texture into a trapezoid behind the depth test, texel 0 left
 *      out.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Walks
 *      the left and the right edge down row by row; the texel is looked up by the masked whole
 *      parts of u and v. Texel 0 is left out. A pixel is drawn where its depth is not above the
 *      stored one. The sum of the two blend entries is an index to a second table, which gives
 *      the colour. The depth buffer keeps its values. The case: a texture of 8 bits with a
 *      palette, one texel left out, blending with the face added to the picture, depth test.
 *      The colours of the corners are not used, a textured face has no shading. The first table
 *      holds every colour at half its light, the second every colour at twice its light, held
 *      at the brightest; so both colours are added.
 * Entry: the span record, set up by the caller. Reached through a table of span routines.
 * Exit: nothing; the colour buffer and the running values of the record are changed. */
/* @behaves 0x006B07CA ff7 AddPaletteKeyDepthSpans */
void AddPaletteKeyDepthSpans(SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    int left;
    int right;
    int count;
    int texel;

    s->row = s->target + (s->y << 12);
    s->zRow = s->zTarget + (s->y << 12);
    left = s->left.whole;
    right = s->right.whole;
    do {
        count = right - left;
        if (count > 0) {
            s->pixels += count;
            pixel = (u16 *)s->row + left;
            depth = (u32 *)s->zRow + left;
            do {
                texel = ((u8 *)s->texture)[(s->u.whole & s->uMask) + ((s->v.whole & s->vMask) << s->vShift)];
                if (texel && s->z <= *depth) {
                    *pixel = (u16)s->blendOut[s->blendIn[*pixel] + s->blendIn[s->palette[texel]]];
                }
                pixel++;
                depth++;
                s->u.all += s->uStep.all;
                s->v.all += s->vStep.all;
                s->z += s->zStep;
                count--;
            } while (count > 0);
        }
        s->zRow += s->zPitch;
        s->zLeft += s->zLeftStep;
        s->z = s->zLeft;
        s->uLeft.all += s->uLeftStep.all;
        s->u.all = s->uLeft.all;
        s->vLeft.all += s->vLeftStep.all;
        s->v.all = s->vLeft.all;
        s->left.all += s->leftStep.all;
        left = s->left.whole;
        s->right.all += s->rightStep.all;
        right = s->right.whole;
        s->row += s->pitch;
        s->rows--;
    } while (s->rows > 0);
}

/* WHAT IT DOES: Blends a palette texture into a trapezoid behind the depth test.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Walks
 *      the left and the right edge down row by row; the texel is looked up by the masked whole
 *      parts of u and v. A pixel is drawn where its depth is not above the stored one. The sum
 *      of the two blend entries is an index to a second table, which gives the colour. The
 *      depth buffer keeps its values. The case: a texture of 8 bits with a palette, every texel
 *      drawn, blending with the face added to the picture, depth test. The colours of the
 *      corners are not used, a textured face has no shading. The first table holds every colour
 *      at half its light, the second every colour at twice its light, held at the brightest; so
 *      both colours are added.
 * Entry: the span record, set up by the caller. Reached through a table of span routines.
 * Exit: nothing; the colour buffer and the running values of the record are changed. */
/* @behaves 0x006B09AF ff7 AddPaletteDepthSpans */
void AddPaletteDepthSpans(SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    int left;
    int right;
    int count;
    int texel;

    s->row = s->target + (s->y << 12);
    s->zRow = s->zTarget + (s->y << 12);
    left = s->left.whole;
    right = s->right.whole;
    do {
        count = right - left;
        if (count > 0) {
            s->pixels += count;
            pixel = (u16 *)s->row + left;
            depth = (u32 *)s->zRow + left;
            do {
                texel = ((u8 *)s->texture)[(s->u.whole & s->uMask) + ((s->v.whole & s->vMask) << s->vShift)];
                if (s->z <= *depth) {
                    *pixel = (u16)s->blendOut[s->blendIn[*pixel] + s->blendIn[s->palette[texel]]];
                }
                pixel++;
                depth++;
                s->u.all += s->uStep.all;
                s->v.all += s->vStep.all;
                s->z += s->zStep;
                count--;
            } while (count > 0);
        }
        s->zRow += s->zPitch;
        s->zLeft += s->zLeftStep;
        s->z = s->zLeft;
        s->uLeft.all += s->uLeftStep.all;
        s->u.all = s->uLeft.all;
        s->vLeft.all += s->vLeftStep.all;
        s->v.all = s->vLeft.all;
        s->left.all += s->leftStep.all;
        left = s->left.whole;
        s->right.all += s->rightStep.all;
        right = s->right.whole;
        s->row += s->pitch;
        s->rows--;
    } while (s->rows > 0);
}

/* WHAT IT DOES: Draws a trapezoid with a 16 bit texture behind the depth test, the key texel
 *      left out.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Walks
 *      the left and the right edge down row by row; the texel is looked up by the masked whole
 *      parts of u and v. The key texel is left out. A pixel is drawn where its depth is not
 *      above the stored one, which then takes the new depth. The case: a texture of 16 bits
 *      without a palette, one texel left out, no blending, depth test. The colours of the
 *      corners are not used, a textured face has no shading.
 * Entry: the span record, set up by the caller. Reached through a table of span routines.
 * Exit: nothing; the colour buffer and the depth buffer and the running values of the record
 *        are changed. */
/* @behaves 0x006B0B8F ff7 FillPixelKeyDepthSpans */
void FillPixelKeyDepthSpans(SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    int left;
    int right;
    int count;
    int texel;

    s->row = s->target + (s->y << 12);
    s->zRow = s->zTarget + (s->y << 12);
    left = s->left.whole;
    right = s->right.whole;
    do {
        count = right - left;
        if (count > 0) {
            s->pixels += count;
            pixel = (u16 *)s->row + left;
            depth = (u32 *)s->zRow + left;
            do {
                texel = ((u16 *)s->texture)[(s->u.whole & s->uMask) + ((s->v.whole & s->vMask) << s->vShift)];
                if (texel != s->key && s->z <= *depth) {
                    *depth = s->z;
                    *pixel = (u16)texel;
                }
                pixel++;
                depth++;
                s->u.all += s->uStep.all;
                s->v.all += s->vStep.all;
                s->z += s->zStep;
                count--;
            } while (count > 0);
        }
        s->zRow += s->zPitch;
        s->zLeft += s->zLeftStep;
        s->z = s->zLeft;
        s->uLeft.all += s->uLeftStep.all;
        s->u.all = s->uLeft.all;
        s->vLeft.all += s->vLeftStep.all;
        s->v.all = s->vLeft.all;
        s->left.all += s->leftStep.all;
        left = s->left.whole;
        s->right.all += s->rightStep.all;
        right = s->right.whole;
        s->row += s->pitch;
        s->rows--;
    } while (s->rows > 0);
}

/* WHAT IT DOES: Draws a trapezoid with a 16 bit texture behind the depth test.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Walks
 *      the left and the right edge down row by row; the texel is looked up by the masked whole
 *      parts of u and v. A pixel is drawn where its depth is not above the stored one, which
 *      then takes the new depth. The case: a texture of 16 bits without a palette, every texel
 *      drawn, no blending, depth test. The colours of the corners are not used, a textured face
 *      has no shading.
 * Entry: the span record, set up by the caller. Reached through a table of span routines.
 * Exit: nothing; the colour buffer and the depth buffer and the running values of the record
 *        are changed. */
/* @behaves 0x006B0D53 ff7 FillPixelDepthSpans */
void FillPixelDepthSpans(SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    int left;
    int right;
    int count;
    int texel;

    s->row = s->target + (s->y << 12);
    s->zRow = s->zTarget + (s->y << 12);
    left = s->left.whole;
    right = s->right.whole;
    do {
        count = right - left;
        if (count > 0) {
            s->pixels += count;
            pixel = (u16 *)s->row + left;
            depth = (u32 *)s->zRow + left;
            do {
                texel = ((u16 *)s->texture)[(s->u.whole & s->uMask) + ((s->v.whole & s->vMask) << s->vShift)];
                if (s->z <= *depth) {
                    *depth = s->z;
                    *pixel = (u16)texel;
                }
                pixel++;
                depth++;
                s->u.all += s->uStep.all;
                s->v.all += s->vStep.all;
                s->z += s->zStep;
                count--;
            } while (count > 0);
        }
        s->zRow += s->zPitch;
        s->zLeft += s->zLeftStep;
        s->z = s->zLeft;
        s->uLeft.all += s->uLeftStep.all;
        s->u.all = s->uLeft.all;
        s->vLeft.all += s->vLeftStep.all;
        s->v.all = s->vLeft.all;
        s->left.all += s->leftStep.all;
        left = s->left.whole;
        s->right.all += s->rightStep.all;
        right = s->right.whole;
        s->row += s->pitch;
        s->rows--;
    } while (s->rows > 0);
}

/* WHAT IT DOES: Blends a palette texture into a trapezoid behind the depth test, texel 0 left
 *      out, with the plain sum.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Walks
 *      the left and the right edge down row by row; the texel is looked up by the masked whole
 *      parts of u and v. Texel 0 is left out. A pixel is drawn where its depth is not above the
 *      stored one. The sum of the two blend entries is stored as it is. The depth buffer keeps
 *      its values. The case: a texture of 8 bits with a palette, one texel left out, blending
 *      with half and half, depth test. The colours of the corners are not used, a textured face
 *      has no shading. The table holds every colour at half its light, so the plain sum is the
 *      mean of both.
 * Entry: the span record, set up by the caller. Reached through a table of span routines.
 * Exit: nothing; the colour buffer and the running values of the record are changed. */
/* @behaves 0x006B0F0E ff7 MixPaletteKeyDepthSpans */
void MixPaletteKeyDepthSpans(SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    int left;
    int right;
    int count;
    int texel;

    s->row = s->target + (s->y << 12);
    s->zRow = s->zTarget + (s->y << 12);
    left = s->left.whole;
    right = s->right.whole;
    do {
        count = right - left;
        if (count > 0) {
            s->pixels += count;
            pixel = (u16 *)s->row + left;
            depth = (u32 *)s->zRow + left;
            do {
                texel = ((u8 *)s->texture)[(s->u.whole & s->uMask) + ((s->v.whole & s->vMask) << s->vShift)];
                if (texel && s->z <= *depth) {
                    *pixel = (u16)(s->blendIn[*pixel] + s->blendIn[s->palette[texel]]);
                }
                pixel++;
                depth++;
                s->u.all += s->uStep.all;
                s->v.all += s->vStep.all;
                s->z += s->zStep;
                count--;
            } while (count > 0);
        }
        s->zRow += s->zPitch;
        s->zLeft += s->zLeftStep;
        s->z = s->zLeft;
        s->uLeft.all += s->uLeftStep.all;
        s->u.all = s->uLeft.all;
        s->vLeft.all += s->vLeftStep.all;
        s->v.all = s->vLeft.all;
        s->left.all += s->leftStep.all;
        left = s->left.whole;
        s->right.all += s->rightStep.all;
        right = s->right.whole;
        s->row += s->pitch;
        s->rows--;
    } while (s->rows > 0);
}

/* WHAT IT DOES: Blends a palette texture into a trapezoid behind the depth test, with the plain
 *      sum.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Walks
 *      the left and the right edge down row by row; the texel is looked up by the masked whole
 *      parts of u and v. A pixel is drawn where its depth is not above the stored one. The sum
 *      of the two blend entries is stored as it is. The depth buffer keeps its values. The
 *      case: a texture of 8 bits with a palette, every texel drawn, blending with half and
 *      half, depth test. The colours of the corners are not used, a textured face has no
 *      shading. The table holds every colour at half its light, so the plain sum is the mean of
 *      both.
 * Entry: the span record, set up by the caller. Reached through a table of span routines.
 * Exit: nothing; the colour buffer and the running values of the record are changed. */
/* @behaves 0x006B10E9 ff7 MixPaletteDepthSpans */
void MixPaletteDepthSpans(SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    int left;
    int right;
    int count;
    int texel;

    s->row = s->target + (s->y << 12);
    s->zRow = s->zTarget + (s->y << 12);
    left = s->left.whole;
    right = s->right.whole;
    do {
        count = right - left;
        if (count > 0) {
            s->pixels += count;
            pixel = (u16 *)s->row + left;
            depth = (u32 *)s->zRow + left;
            do {
                texel = ((u8 *)s->texture)[(s->u.whole & s->uMask) + ((s->v.whole & s->vMask) << s->vShift)];
                if (s->z <= *depth) {
                    *pixel = (u16)(s->blendIn[*pixel] + s->blendIn[s->palette[texel]]);
                }
                pixel++;
                depth++;
                s->u.all += s->uStep.all;
                s->v.all += s->vStep.all;
                s->z += s->zStep;
                count--;
            } while (count > 0);
        }
        s->zRow += s->zPitch;
        s->zLeft += s->zLeftStep;
        s->z = s->zLeft;
        s->uLeft.all += s->uLeftStep.all;
        s->u.all = s->uLeft.all;
        s->vLeft.all += s->vLeftStep.all;
        s->v.all = s->vLeft.all;
        s->left.all += s->leftStep.all;
        left = s->left.whole;
        s->right.all += s->rightStep.all;
        right = s->right.whole;
        s->row += s->pitch;
        s->rows--;
    } while (s->rows > 0);
}

/* WHAT IT DOES: Blends a 16 bit texture into a trapezoid behind the depth test, the key texel
 *      left out, with the plain sum.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Walks
 *      the left and the right edge down row by row; the texel is looked up by the masked whole
 *      parts of u and v. The key texel is left out. A pixel is drawn where its depth is not
 *      above the stored one. The sum of the two blend entries is stored as it is. The depth
 *      buffer keeps its values. The case: a texture of 16 bits without a palette, one texel
 *      left out, blending with half and half, depth test. The colours of the corners are not
 *      used, a textured face has no shading. The table holds every colour at half its light, so
 *      the plain sum is the mean of both.
 * Entry: the span record, set up by the caller. Reached through a table of span routines.
 * Exit: nothing; the colour buffer and the running values of the record are changed. */
/* @behaves 0x006B12BF ff7 MixPixelKeyDepthSpans */
void MixPixelKeyDepthSpans(SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    int left;
    int right;
    int count;
    int texel;

    s->row = s->target + (s->y << 12);
    s->zRow = s->zTarget + (s->y << 12);
    left = s->left.whole;
    right = s->right.whole;
    do {
        count = right - left;
        if (count > 0) {
            s->pixels += count;
            pixel = (u16 *)s->row + left;
            depth = (u32 *)s->zRow + left;
            do {
                texel = ((u16 *)s->texture)[(s->u.whole & s->uMask) + ((s->v.whole & s->vMask) << s->vShift)];
                if (texel != s->key && s->z <= *depth) {
                    *pixel = (u16)(s->blendIn[*pixel] + s->blendIn[texel]);
                }
                pixel++;
                depth++;
                s->u.all += s->uStep.all;
                s->v.all += s->vStep.all;
                s->z += s->zStep;
                count--;
            } while (count > 0);
        }
        s->zRow += s->zPitch;
        s->zLeft += s->zLeftStep;
        s->z = s->zLeft;
        s->uLeft.all += s->uLeftStep.all;
        s->u.all = s->uLeft.all;
        s->vLeft.all += s->vLeftStep.all;
        s->v.all = s->vLeft.all;
        s->left.all += s->leftStep.all;
        left = s->left.whole;
        s->right.all += s->rightStep.all;
        right = s->right.whole;
        s->row += s->pitch;
        s->rows--;
    } while (s->rows > 0);
}

/* WHAT IT DOES: Blends a 16 bit texture into a trapezoid behind the depth test, with the plain
 *      sum.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Walks
 *      the left and the right edge down row by row; the texel is looked up by the masked whole
 *      parts of u and v. A pixel is drawn where its depth is not above the stored one. The sum
 *      of the two blend entries is stored as it is. The depth buffer keeps its values. The
 *      case: a texture of 16 bits without a palette, every texel drawn, blending with half and
 *      half, depth test. The colours of the corners are not used, a textured face has no
 *      shading. The table holds every colour at half its light, so the plain sum is the mean of
 *      both.
 * Entry: the span record, set up by the caller. Reached through a table of span routines.
 * Exit: nothing; the colour buffer and the running values of the record are changed. */
/* @behaves 0x006B1497 ff7 MixPixelDepthSpans */
void MixPixelDepthSpans(SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    int left;
    int right;
    int count;
    int texel;

    s->row = s->target + (s->y << 12);
    s->zRow = s->zTarget + (s->y << 12);
    left = s->left.whole;
    right = s->right.whole;
    do {
        count = right - left;
        if (count > 0) {
            s->pixels += count;
            pixel = (u16 *)s->row + left;
            depth = (u32 *)s->zRow + left;
            do {
                texel = ((u16 *)s->texture)[(s->u.whole & s->uMask) + ((s->v.whole & s->vMask) << s->vShift)];
                if (s->z <= *depth) {
                    *pixel = (u16)(s->blendIn[*pixel] + s->blendIn[texel]);
                }
                pixel++;
                depth++;
                s->u.all += s->uStep.all;
                s->v.all += s->vStep.all;
                s->z += s->zStep;
                count--;
            } while (count > 0);
        }
        s->zRow += s->zPitch;
        s->zLeft += s->zLeftStep;
        s->z = s->zLeft;
        s->uLeft.all += s->uLeftStep.all;
        s->u.all = s->uLeft.all;
        s->vLeft.all += s->vLeftStep.all;
        s->v.all = s->vLeft.all;
        s->left.all += s->leftStep.all;
        left = s->left.whole;
        s->right.all += s->rightStep.all;
        right = s->right.whole;
        s->row += s->pitch;
        s->rows--;
    } while (s->rows > 0);
}

/* WHAT IT DOES: Blends a 16 bit texture into a trapezoid behind the depth test, the key texel
 *      left out.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Walks
 *      the left and the right edge down row by row; the texel is looked up by the masked whole
 *      parts of u and v. The key texel is left out. A pixel is drawn where its depth is not
 *      above the stored one. The sum of the two blend entries is an index to a second table,
 *      which gives the colour. The depth buffer keeps its values. The case: a texture of 16
 *      bits without a palette, one texel left out, blending with the face added to the picture,
 *      depth test. The colours of the corners are not used, a textured face has no shading. The
 *      first table holds every colour at half its light, the second every colour at twice its
 *      light, held at the brightest; so both colours are added.
 * Entry: the span record, set up by the caller. Reached through a table of span routines.
 * Exit: nothing; the colour buffer and the running values of the record are changed. */
/* @behaves 0x006B1666 ff7 AddPixelKeyDepthSpans */
void AddPixelKeyDepthSpans(SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    int left;
    int right;
    int count;
    int texel;

    s->row = s->target + (s->y << 12);
    s->zRow = s->zTarget + (s->y << 12);
    left = s->left.whole;
    right = s->right.whole;
    do {
        count = right - left;
        if (count > 0) {
            s->pixels += count;
            pixel = (u16 *)s->row + left;
            depth = (u32 *)s->zRow + left;
            do {
                texel = ((u16 *)s->texture)[(s->u.whole & s->uMask) + ((s->v.whole & s->vMask) << s->vShift)];
                if (texel != s->key && s->z <= *depth) {
                    *pixel = (u16)s->blendOut[s->blendIn[*pixel] + s->blendIn[texel]];
                }
                pixel++;
                depth++;
                s->u.all += s->uStep.all;
                s->v.all += s->vStep.all;
                s->z += s->zStep;
                count--;
            } while (count > 0);
        }
        s->zRow += s->zPitch;
        s->zLeft += s->zLeftStep;
        s->z = s->zLeft;
        s->uLeft.all += s->uLeftStep.all;
        s->u.all = s->uLeft.all;
        s->vLeft.all += s->vLeftStep.all;
        s->v.all = s->vLeft.all;
        s->left.all += s->leftStep.all;
        left = s->left.whole;
        s->right.all += s->rightStep.all;
        right = s->right.whole;
        s->row += s->pitch;
        s->rows--;
    } while (s->rows > 0);
}

/* WHAT IT DOES: Blends a 16 bit texture into a trapezoid behind the depth test.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Walks
 *      the left and the right edge down row by row; the texel is looked up by the masked whole
 *      parts of u and v. A pixel is drawn where its depth is not above the stored one. The sum
 *      of the two blend entries is an index to a second table, which gives the colour. The
 *      depth buffer keeps its values. The case: a texture of 16 bits without a palette, every
 *      texel drawn, blending with the face added to the picture, depth test. The colours of the
 *      corners are not used, a textured face has no shading. The first table holds every colour
 *      at half its light, the second every colour at twice its light, held at the brightest; so
 *      both colours are added.
 * Entry: the span record, set up by the caller. Reached through a table of span routines.
 * Exit: nothing; the colour buffer and the running values of the record are changed. */
/* @behaves 0x006B1848 ff7 AddPixelDepthSpans */
void AddPixelDepthSpans(SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    int left;
    int right;
    int count;
    int texel;

    s->row = s->target + (s->y << 12);
    s->zRow = s->zTarget + (s->y << 12);
    left = s->left.whole;
    right = s->right.whole;
    do {
        count = right - left;
        if (count > 0) {
            s->pixels += count;
            pixel = (u16 *)s->row + left;
            depth = (u32 *)s->zRow + left;
            do {
                texel = ((u16 *)s->texture)[(s->u.whole & s->uMask) + ((s->v.whole & s->vMask) << s->vShift)];
                if (s->z <= *depth) {
                    *pixel = (u16)s->blendOut[s->blendIn[*pixel] + s->blendIn[texel]];
                }
                pixel++;
                depth++;
                s->u.all += s->uStep.all;
                s->v.all += s->vStep.all;
                s->z += s->zStep;
                count--;
            } while (count > 0);
        }
        s->zRow += s->zPitch;
        s->zLeft += s->zLeftStep;
        s->z = s->zLeft;
        s->uLeft.all += s->uLeftStep.all;
        s->u.all = s->uLeft.all;
        s->vLeft.all += s->vLeftStep.all;
        s->v.all = s->vLeft.all;
        s->left.all += s->leftStep.all;
        left = s->left.whole;
        s->right.all += s->rightStep.all;
        right = s->right.whole;
        s->row += s->pitch;
        s->rows--;
    } while (s->rows > 0);
}

/* WHAT IT DOES: Shades what a trapezoid covers and adds one colour, behind the depth test.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Walks
 *      the left and the right edge down row by row; the colour in the buffer is split into
 *      bytes, every byte goes through the table of the shade that the whole part of u names,
 *      and the three are joined again. A pixel is drawn where its depth is not above the stored
 *      one. The depth buffer keeps its values. The case: no texture, one colour, blending with
 *      the opacity of the colour, depth test.
 * Entry: the span record, set up by the caller. Reached through a table of span routines.
 * Exit: nothing; the colour buffer and the running values of the record are changed. */
/* @behaves 0x006B1A21 ff7 MixOpacityDepthSpans */
void MixOpacityDepthSpans(SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    int left;
    int right;
    int count;
    int color;
    u8 *shade;
    u8 *part;

    s->row = s->target + (s->y << 12);
    s->zRow = s->zTarget + (s->y << 12);
    s->u.frac = s->shadeTables + (s->u.whole << 8);
    shade = (u8 *)s->u.frac;
    part = (u8 *)&s->key;
    left = s->left.whole;
    right = s->right.whole;
    do {
        count = right - left;
        if (count > 0) {
            s->pixels += count;
            pixel = (u16 *)s->row + left;
            depth = (u32 *)s->zRow + left;
            do {
                if (s->z <= *depth) {
                    s->key = s->unpack[*pixel];
                    part[2] = shade[part[2]];
                    part[1] = shade[part[1]];
                    part[0] = shade[part[0]];
                    color = s->redTable[part[2]] | s->greenTable[part[1]] | s->blueTable[part[0]];
                    *pixel = (u16)(color + s->color);
                }
                pixel++;
                depth++;
                s->z += s->zStep;
                count--;
            } while (count > 0);
        }
        s->zRow += s->zPitch;
        s->zLeft += s->zLeftStep;
        s->z = s->zLeft;
        s->left.all += s->leftStep.all;
        left = s->left.whole;
        s->right.all += s->rightStep.all;
        right = s->right.whole;
        s->row += s->pitch;
        s->rows--;
    } while (s->rows > 0);
}

/* WHAT IT DOES: Blends a 16 bit texture into a trapezoid behind the depth test, with a table
 *      for each side.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Walks
 *      the left and the right edge down row by row; the texel is looked up by the masked whole
 *      parts of u and v. The key texel is left out. A pixel is drawn where its depth is not
 *      above the stored one. The colour in the buffer goes through the second table, the texel
 *      through the first, and the sum is stored as it is. The depth buffer keeps its values.
 *      The case: a texture of 16 bits without a palette, one texel left out, blending with the
 *      share of the texture and that of the picture from a table each, one quarter and three
 *      quarters in the one use of it, depth test. The colours of the corners are not used, a
 *      textured face has no shading.
 * Entry: the span record, set up by the caller. Reached through a table of span routines.
 * Exit: nothing; the colour buffer and the running values of the record are changed. */
/* @behaves 0x006B1BB1 ff7 MixQuarterPixelKeyDepthSpans */
void MixQuarterPixelKeyDepthSpans(SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    int left;
    int right;
    int count;
    int texel;

    s->row = s->target + (s->y << 12);
    s->zRow = s->zTarget + (s->y << 12);
    left = s->left.whole;
    right = s->right.whole;
    do {
        count = right - left;
        if (count > 0) {
            s->pixels += count;
            pixel = (u16 *)s->row + left;
            depth = (u32 *)s->zRow + left;
            do {
                texel = ((u16 *)s->texture)[(s->u.whole & s->uMask) + ((s->v.whole & s->vMask) << s->vShift)];
                if (texel != s->key && s->z <= *depth) {
                    *pixel = (u16)(s->blendOut[*pixel] + s->blendIn[texel]);
                }
                pixel++;
                depth++;
                s->u.all += s->uStep.all;
                s->v.all += s->vStep.all;
                s->z += s->zStep;
                count--;
            } while (count > 0);
        }
        s->zRow += s->zPitch;
        s->zLeft += s->zLeftStep;
        s->z = s->zLeft;
        s->uLeft.all += s->uLeftStep.all;
        s->u.all = s->uLeft.all;
        s->vLeft.all += s->vLeftStep.all;
        s->v.all = s->vLeft.all;
        s->left.all += s->leftStep.all;
        left = s->left.whole;
        s->right.all += s->rightStep.all;
        right = s->right.whole;
        s->row += s->pitch;
        s->rows--;
    } while (s->rows > 0);
}

/* WHAT IT DOES: Turns a float into a 32.32 fixed point number with 16 bits behind the point.
 *      Nothing is known to reach it.
 * HOW: The rounding is hand-written assembly in the original. The number times 65536 is rounded
 *      to the nearest integer and stored two bytes into the result, and the sign is spread over
 *      the upper half.
 * Entry: the number and the address of the two words of the result.
 * Exit: nothing; the result is stored. */
/* @behaves 0x006B1D90 ff7 FloatToFixedByRounding */
void FloatToFixedByRounding(float value, int *result)
{
    int fixed;

    result[1] = 0;
    result[0] = 0;
    value *= 65536.0f;
    fixed = RoundFloatToInt(value);
    *(int *)((char *)result + 2) = fixed;
    if (fixed < 0) {
        result[1] |= 0xffff0000;
    }
}

/* WHAT IT DOES: Turns a float into a 32.32 fixed point number.
 * HOW: Hand-written assembly in the original. Shifts the mantissa by the exponent, to the left
 *      or to the right, and changes the sign at the end. What does not fit is 0.
 * Entry: the bits of the float and the address of the 64 bit result.
 * Exit: nothing; the result is stored. */
/* @behaves 0x006B1DE4 ff7 FloatToFixed64 */
void FloatToFixed64(int bits, int result)
{
    __int64 fixed;
    int shift;

    fixed = (bits & 0x7fffff) | 0x800000;
    shift = (int)((u32)(bits & 0x7f800000) >> 23) - 118;
    if (shift < 0) {
        shift = -shift;
        if (shift < 32) {
            fixed >>= shift;
        } else {
            fixed = 0;
        }
    } else if (shift < 64) {
        fixed <<= shift;
    } else {
        fixed = 0;
    }
    if (bits & 0x80000000) {
        fixed = -fixed;
    }
    *(__int64 *)result = fixed;
}

/* WHAT IT DOES: Turns a float into a 32.32 fixed point number, the same as FloatToFixed64.
 *      Nothing is known to reach it.
 * HOW: The shifts and the change of sign are hand-written assembly in the original. Shifts the
 *      mantissa by the exponent, to the left or to the right. What does not fit is 0.
 * Entry: the float and the address of the 64 bit result.
 * Exit: nothing; the result is stored. */
/* @behaves 0x006B1E5C ff7 FloatToFixed64Unused */
void FloatToFixed64Unused(float value, __int64 *result)
{
    int bits;
    __int64 fixed;
    int shift;

    bits = *(int *)&value;
    fixed = (bits & 0x7fffff) | 0x800000;
    shift = (int)((u32)(bits & 0x7f800000) >> 23) - 118;
    if (shift < 0) {
        shift = -shift;
        if (shift < 32) {
            fixed >>= shift;
        } else {
            fixed = 0;
        }
    } else if (shift < 32) {
        fixed <<= shift;
    } else {
        shift -= 32;
        if (shift < 32) {
            fixed <<= shift + 32;
        } else {
            fixed = 0;
        }
    }
    if (bits & 0x80000000) {
        fixed = -fixed;
    }
    *result = fixed;
}

/* WHAT IT DOES: Changes the sign of a 64 bit number in its place.
 * HOW: Hand-written assembly in the original.
 * Entry: the address of the number.
 * Exit: nothing; the number is changed. */
/* @behaves 0x006B1F54 ff7 NegateFixed64 */
void NegateFixed64(int number)
{
    *(__int64 *)number = -*(__int64 *)number;
}
