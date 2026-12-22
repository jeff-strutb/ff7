#include "game.h"

/* WHAT IT DOES: Rounds a float to the nearest integer, and to the even one when it lies in the
 *      middle.
 * HOW: Hand-written assembly in the original: the processor stores the number as an integer in its
 *      own rounding.
 * Entry: the number.
 * Exit: the integer. */
/* @draft 0x006B2510 ff7 func_006B2510 */
int func_006B2510(float value)
{
    int whole;
    double rest;

    whole = (int)value;
    rest = value - whole;
    if (rest > 0.5 || (rest == 0.5 && (whole & 1))) {
        whole++;
    } else if (rest < -0.5 || (rest == -0.5 && (whole & 1))) {
        whole--;
    }
    return whole;
}

/* WHAT IT DOES: Draws a sprite with a palette, texel 0 left out.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Copies
 *      the texels row by row from the place that the whole parts of u and v name.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *      through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @draft 0x006B2527 ff7 func_006B2527 */
void func_006B2527(int width, int height, int sourcePitch, SpanState *s)
{
    u16 *pixel;
    u8 *sourceRow;
    u8 *source;
    int texel;
    int count;

    s->row = s->target + (s->y << 12) + s->left.whole * 2;
    sourceRow = (u8 *)(s->texture + s->u.whole + (s->v.whole << s->vShift));
    do {
        pixel = (u16 *)s->row;
        source = sourceRow;
        s->pixels += width;
        count = width;
        do {
            texel = *source;
            if (texel) {
                *pixel = (u16)s->palette[texel];
            }
            pixel++;
            source++;
            count--;
        } while (count > 0);
        sourceRow += sourcePitch;
        s->row += s->pitch;
        s->rows--;
        height--;
    } while (height > 0);
}

/* WHAT IT DOES: Draws a sprite with a palette.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Copies
 *      the texels row by row from the place that the whole parts of u and v name.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *      through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @draft 0x006B25CC ff7 func_006B25CC */
void func_006B25CC(int width, int height, int sourcePitch, SpanState *s)
{
    u16 *pixel;
    u8 *sourceRow;
    u8 *source;
    int texel;
    int count;

    s->row = s->target + (s->y << 12) + s->left.whole * 2;
    sourceRow = (u8 *)(s->texture + s->u.whole + (s->v.whole << s->vShift));
    do {
        pixel = (u16 *)s->row;
        source = sourceRow;
        s->pixels += width;
        count = width;
        do {
            texel = *source;
            *pixel = (u16)s->palette[texel];
            pixel++;
            source++;
            count--;
        } while (count > 0);
        sourceRow += sourcePitch;
        s->row += s->pitch;
        s->rows--;
        height--;
    } while (height > 0);
}

/* WHAT IT DOES: Draws a sprite with a palette, texel 0 left out, behind the depth test.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Copies
 *      the texels row by row from the place that the whole parts of u and v name. A pixel is drawn
 *      where the depth of the sprite is not above the stored one, which then takes the depth of
 *      the sprite.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *      through a table of sprite routines.
 * Exit: nothing; the colour buffer, the depth buffer and the record are changed. */
/* @draft 0x006B266C ff7 func_006B266C */
void func_006B266C(int width, int height, int sourcePitch, SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    u8 *sourceRow;
    u8 *source;
    int texel;
    int count;

    s->row = s->target + (s->y << 12) + s->left.whole * 2;
    s->zRow = s->zTarget + (s->y << 12) + s->left.whole * 4;
    sourceRow = (u8 *)(s->texture + s->u.whole + (s->v.whole << s->vShift));
    do {
        pixel = (u16 *)s->row;
        depth = (u32 *)s->zRow;
        source = sourceRow;
        s->pixels += width;
        count = width;
        do {
            texel = *source;
            if (texel && s->depth <= *depth) {
                *depth = s->depth;
                *pixel = (u16)s->palette[texel];
            }
            pixel++;
            depth++;
            source++;
            count--;
        } while (count > 0);
        s->zRow += s->zPitch;
        sourceRow += sourcePitch;
        s->row += s->pitch;
        s->rows--;
        height--;
    } while (height > 0);
}

/* WHAT IT DOES: Draws a sprite with a palette, behind the depth test.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Copies
 *      the texels row by row from the place that the whole parts of u and v name. A pixel is drawn
 *      where the depth of the sprite is not above the stored one, which then takes the depth of
 *      the sprite.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *      through a table of sprite routines.
 * Exit: nothing; the colour buffer, the depth buffer and the record are changed. */
/* @draft 0x006B2746 ff7 func_006B2746 */
void func_006B2746(int width, int height, int sourcePitch, SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    u8 *sourceRow;
    u8 *source;
    int texel;
    int count;

    s->row = s->target + (s->y << 12) + s->left.whole * 2;
    s->zRow = s->zTarget + (s->y << 12) + s->left.whole * 4;
    sourceRow = (u8 *)(s->texture + s->u.whole + (s->v.whole << s->vShift));
    do {
        pixel = (u16 *)s->row;
        depth = (u32 *)s->zRow;
        source = sourceRow;
        s->pixels += width;
        count = width;
        do {
            texel = *source;
            if (s->depth <= *depth) {
                *depth = s->depth;
                *pixel = (u16)s->palette[texel];
            }
            pixel++;
            depth++;
            source++;
            count--;
        } while (count > 0);
        s->zRow += s->zPitch;
        sourceRow += sourcePitch;
        s->row += s->pitch;
        s->rows--;
        height--;
    } while (height > 0);
}

/* WHAT IT DOES: Blends a sprite with a palette, texel 0 left out.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Copies
 *      the texels row by row from the place that the whole parts of u and v name. The sum of the
 *      two blend entries is stored as it is.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *      through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @draft 0x006B281B ff7 func_006B281B */
void func_006B281B(int width, int height, int sourcePitch, SpanState *s)
{
    u16 *pixel;
    u8 *sourceRow;
    u8 *source;
    int texel;
    int count;

    s->row = s->target + (s->y << 12) + s->left.whole * 2;
    sourceRow = (u8 *)(s->texture + s->u.whole + (s->v.whole << s->vShift));
    do {
        pixel = (u16 *)s->row;
        source = sourceRow;
        s->pixels += width;
        count = width;
        do {
            texel = *source;
            if (texel) {
                *pixel = (u16)(s->blendIn[*pixel] + s->blendIn[s->palette[texel]]);
            }
            pixel++;
            source++;
            count--;
        } while (count > 0);
        sourceRow += sourcePitch;
        s->row += s->pitch;
        s->rows--;
        height--;
    } while (height > 0);
}

/* WHAT IT DOES: Blends a sprite with a palette.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Copies
 *      the texels row by row from the place that the whole parts of u and v name. The sum of the
 *      two blend entries is stored as it is.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *      through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @draft 0x006B28DC ff7 func_006B28DC */
void func_006B28DC(int width, int height, int sourcePitch, SpanState *s)
{
    u16 *pixel;
    u8 *sourceRow;
    u8 *source;
    int texel;
    int count;

    s->row = s->target + (s->y << 12) + s->left.whole * 2;
    sourceRow = (u8 *)(s->texture + s->u.whole + (s->v.whole << s->vShift));
    do {
        pixel = (u16 *)s->row;
        source = sourceRow;
        s->pixels += width;
        count = width;
        do {
            texel = *source;
            *pixel = (u16)(s->blendIn[*pixel] + s->blendIn[s->palette[texel]]);
            pixel++;
            source++;
            count--;
        } while (count > 0);
        sourceRow += sourcePitch;
        s->row += s->pitch;
        s->rows--;
        height--;
    } while (height > 0);
}

/* WHAT IT DOES: Blends a sprite with a palette, texel 0 left out, behind the depth test.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Copies
 *      the texels row by row from the place that the whole parts of u and v name. A pixel is drawn
 *      where the depth of the sprite is not above the stored one. The depth buffer keeps its
 *      values. The sum of the two blend entries is stored as it is.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *      through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @draft 0x006B2998 ff7 func_006B2998 */
void func_006B2998(int width, int height, int sourcePitch, SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    u8 *sourceRow;
    u8 *source;
    int texel;
    int count;

    s->row = s->target + (s->y << 12) + s->left.whole * 2;
    s->zRow = s->zTarget + (s->y << 12) + s->left.whole * 4;
    sourceRow = (u8 *)(s->texture + s->u.whole + (s->v.whole << s->vShift));
    do {
        pixel = (u16 *)s->row;
        depth = (u32 *)s->zRow;
        source = sourceRow;
        s->pixels += width;
        count = width;
        do {
            texel = *source;
            if (texel && s->depth <= *depth) {
                *pixel = (u16)(s->blendIn[*pixel] + s->blendIn[s->palette[texel]]);
            }
            pixel++;
            depth++;
            source++;
            count--;
        } while (count > 0);
        s->zRow += s->zPitch;
        sourceRow += sourcePitch;
        s->row += s->pitch;
        s->rows--;
        height--;
    } while (height > 0);
}

/* WHAT IT DOES: Blends a sprite with a palette, behind the depth test.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Copies
 *      the texels row by row from the place that the whole parts of u and v name. A pixel is drawn
 *      where the depth of the sprite is not above the stored one. The depth buffer keeps its
 *      values. The sum of the two blend entries is stored as it is.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *      through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @draft 0x006B2A8F ff7 func_006B2A8F */
void func_006B2A8F(int width, int height, int sourcePitch, SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    u8 *sourceRow;
    u8 *source;
    int texel;
    int count;

    s->row = s->target + (s->y << 12) + s->left.whole * 2;
    s->zRow = s->zTarget + (s->y << 12) + s->left.whole * 4;
    sourceRow = (u8 *)(s->texture + s->u.whole + (s->v.whole << s->vShift));
    do {
        pixel = (u16 *)s->row;
        depth = (u32 *)s->zRow;
        source = sourceRow;
        s->pixels += width;
        count = width;
        do {
            texel = *source;
            if (s->depth <= *depth) {
                *pixel = (u16)(s->blendIn[*pixel] + s->blendIn[s->palette[texel]]);
            }
            pixel++;
            depth++;
            source++;
            count--;
        } while (count > 0);
        s->zRow += s->zPitch;
        sourceRow += sourcePitch;
        s->row += s->pitch;
        s->rows--;
        height--;
    } while (height > 0);
}

/* WHAT IT DOES: Blends a sprite with a palette, texel 0 left out.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Copies
 *      the texels row by row from the place that the whole parts of u and v name. The sum of the
 *      two blend entries is an index to a second table, which gives the colour.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *      through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @draft 0x006B2B7D ff7 func_006B2B7D */
void func_006B2B7D(int width, int height, int sourcePitch, SpanState *s)
{
    u16 *pixel;
    u8 *sourceRow;
    u8 *source;
    int texel;
    int count;

    s->row = s->target + (s->y << 12) + s->left.whole * 2;
    sourceRow = (u8 *)(s->texture + s->u.whole + (s->v.whole << s->vShift));
    do {
        pixel = (u16 *)s->row;
        source = sourceRow;
        s->pixels += width;
        count = width;
        do {
            texel = *source;
            if (texel) {
                *pixel = (u16)s->blendOut[s->blendIn[*pixel] + s->blendIn[s->palette[texel]]];
            }
            pixel++;
            source++;
            count--;
        } while (count > 0);
        sourceRow += sourcePitch;
        s->row += s->pitch;
        s->rows--;
        height--;
    } while (height > 0);
}

/* WHAT IT DOES: Blends a sprite with a palette.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Copies
 *      the texels row by row from the place that the whole parts of u and v name. The sum of the
 *      two blend entries is an index to a second table, which gives the colour.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *      through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @draft 0x006B2C48 ff7 func_006B2C48 */
void func_006B2C48(int width, int height, int sourcePitch, SpanState *s)
{
    u16 *pixel;
    u8 *sourceRow;
    u8 *source;
    int texel;
    int count;

    s->row = s->target + (s->y << 12) + s->left.whole * 2;
    sourceRow = (u8 *)(s->texture + s->u.whole + (s->v.whole << s->vShift));
    do {
        pixel = (u16 *)s->row;
        source = sourceRow;
        s->pixels += width;
        count = width;
        do {
            texel = *source;
            *pixel = (u16)s->blendOut[s->blendIn[*pixel] + s->blendIn[s->palette[texel]]];
            pixel++;
            source++;
            count--;
        } while (count > 0);
        sourceRow += sourcePitch;
        s->row += s->pitch;
        s->rows--;
        height--;
    } while (height > 0);
}

/* WHAT IT DOES: Blends a sprite with a palette, texel 0 left out, behind the depth test.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Copies
 *      the texels row by row from the place that the whole parts of u and v name. A pixel is drawn
 *      where the depth of the sprite is not above the stored one. The depth buffer keeps its
 *      values. The sum of the two blend entries is an index to a second table, which gives the
 *      colour.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *      through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @draft 0x006B2D0E ff7 func_006B2D0E */
void func_006B2D0E(int width, int height, int sourcePitch, SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    u8 *sourceRow;
    u8 *source;
    int texel;
    int count;

    s->row = s->target + (s->y << 12) + s->left.whole * 2;
    s->zRow = s->zTarget + (s->y << 12) + s->left.whole * 4;
    sourceRow = (u8 *)(s->texture + s->u.whole + (s->v.whole << s->vShift));
    do {
        pixel = (u16 *)s->row;
        depth = (u32 *)s->zRow;
        source = sourceRow;
        s->pixels += width;
        count = width;
        do {
            texel = *source;
            if (texel && s->depth <= *depth) {
                *pixel = (u16)s->blendOut[s->blendIn[*pixel] + s->blendIn[s->palette[texel]]];
            }
            pixel++;
            depth++;
            source++;
            count--;
        } while (count > 0);
        s->zRow += s->zPitch;
        sourceRow += sourcePitch;
        s->row += s->pitch;
        s->rows--;
        height--;
    } while (height > 0);
}

/* WHAT IT DOES: Blends a sprite with a palette, behind the depth test.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Copies
 *      the texels row by row from the place that the whole parts of u and v name. A pixel is drawn
 *      where the depth of the sprite is not above the stored one. The depth buffer keeps its
 *      values. The sum of the two blend entries is an index to a second table, which gives the
 *      colour.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *      through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @draft 0x006B2E0F ff7 func_006B2E0F */
void func_006B2E0F(int width, int height, int sourcePitch, SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    u8 *sourceRow;
    u8 *source;
    int texel;
    int count;

    s->row = s->target + (s->y << 12) + s->left.whole * 2;
    s->zRow = s->zTarget + (s->y << 12) + s->left.whole * 4;
    sourceRow = (u8 *)(s->texture + s->u.whole + (s->v.whole << s->vShift));
    do {
        pixel = (u16 *)s->row;
        depth = (u32 *)s->zRow;
        source = sourceRow;
        s->pixels += width;
        count = width;
        do {
            texel = *source;
            if (s->depth <= *depth) {
                *pixel = (u16)s->blendOut[s->blendIn[*pixel] + s->blendIn[s->palette[texel]]];
            }
            pixel++;
            depth++;
            source++;
            count--;
        } while (count > 0);
        s->zRow += s->zPitch;
        sourceRow += sourcePitch;
        s->row += s->pitch;
        s->rows--;
        height--;
    } while (height > 0);
}

/* WHAT IT DOES: Draws a sprite with a palette at twice its size, texel 0 left out.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Copies
 *      the texels row by row from the place that the whole parts of u and v name, every texel to
 *      two pixels in two rows, after the size has been halved.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *      through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @draft 0x006B2F0B ff7 func_006B2F0B */
void func_006B2F0B(int width, int height, int sourcePitch, SpanState *s)
{
    u16 *pixel;
    u8 *sourceRow;
    u8 *source;
    int texel;
    int count;
    u32 pair;

    width >>= 1;
    height >>= 1;
    if (width > 0 && height > 0) {
        s->row = s->target + (s->y << 12) + s->left.whole * 2;
        sourceRow = (u8 *)(s->texture + s->u.whole + (s->v.whole << s->vShift));
        do {
            pixel = (u16 *)s->row;
            source = sourceRow;
            s->pixels += width;
            count = width;
            do {
                texel = *source;
                if (texel) {
                    pair = s->palette[texel];
                    pair |= pair << 16;
                    *(u32 *)pixel = pair;
                    *(u32 *)(pixel + 2048) = pair;
                }
                pixel += 2;
                source++;
                count--;
            } while (count > 0);
            sourceRow += sourcePitch;
            s->row += s->pitch * 2;
            s->rows--;
            height--;
        } while (height > 0);
    }
}

/* WHAT IT DOES: Draws a sprite with a palette at twice its size.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Copies
 *      the texels row by row from the place that the whole parts of u and v name, every texel to
 *      two pixels in two rows, after the size has been halved.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *      through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @draft 0x006B2FE4 ff7 func_006B2FE4 */
void func_006B2FE4(int width, int height, int sourcePitch, SpanState *s)
{
    u16 *pixel;
    u8 *sourceRow;
    u8 *source;
    int texel;
    int count;
    u32 pair;

    width >>= 1;
    height >>= 1;
    if (width > 0 && height > 0) {
        s->row = s->target + (s->y << 12) + s->left.whole * 2;
        sourceRow = (u8 *)(s->texture + s->u.whole + (s->v.whole << s->vShift));
        do {
            pixel = (u16 *)s->row;
            source = sourceRow;
            s->pixels += width;
            count = width;
            do {
                texel = *source;
                pair = s->palette[texel];
                pair |= pair << 16;
                *(u32 *)pixel = pair;
                *(u32 *)(pixel + 2048) = pair;
                pixel += 2;
                source++;
                count--;
            } while (count > 0);
            sourceRow += sourcePitch;
            s->row += s->pitch * 2;
            s->rows--;
            height--;
        } while (height > 0);
    }
}

/* WHAT IT DOES: Draws a sprite with a palette at twice its size, texel 0 left out, behind the
 *      depth test.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Copies
 *      the texels row by row from the place that the whole parts of u and v name, every texel to
 *      two pixels in two rows, after the size has been halved. A pixel is drawn where the depth of
 *      the sprite is not above the stored one, which then takes the depth of the sprite.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *      through a table of sprite routines.
 * Exit: nothing; the colour buffer, the depth buffer and the record are changed. */
/* @draft 0x006B30B8 ff7 func_006B30B8 */
void func_006B30B8(int width, int height, int sourcePitch, SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    u8 *sourceRow;
    u8 *source;
    int texel;
    int count;
    u32 pair;

    width >>= 1;
    height >>= 1;
    if (width > 0 && height > 0) {
        s->row = s->target + (s->y << 12) + s->left.whole * 2;
        s->zRow = s->zTarget + (s->y << 12) + s->left.whole * 4;
        sourceRow = (u8 *)(s->texture + s->u.whole + (s->v.whole << s->vShift));
        do {
            pixel = (u16 *)s->row;
            depth = (u32 *)s->zRow;
            source = sourceRow;
            s->pixels += width;
            count = width;
            do {
                texel = *source;
                if (texel && s->depth <= *depth) {
                    depth[0] = s->depth;
                    depth[1] = s->depth;
                    depth[1024] = s->depth;
                    depth[1025] = s->depth;
                    pair = s->palette[texel];
                    pair |= pair << 16;
                    *(u32 *)pixel = pair;
                    *(u32 *)(pixel + 2048) = pair;
                }
                pixel += 2;
                depth += 2;
                source++;
                count--;
            } while (count > 0);
            s->zRow += s->zPitch * 2;
            sourceRow += sourcePitch;
            s->row += s->pitch * 2;
            s->rows--;
            height--;
        } while (height > 0);
    }
}

/* WHAT IT DOES: Draws a sprite with a palette at twice its size, behind the depth test.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Copies
 *      the texels row by row from the place that the whole parts of u and v name, every texel to
 *      two pixels in two rows, after the size has been halved. A pixel is drawn where the depth of
 *      the sprite is not above the stored one, which then takes the depth of the sprite.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *      through a table of sprite routines.
 * Exit: nothing; the colour buffer, the depth buffer and the record are changed. */
/* @draft 0x006B31DD ff7 func_006B31DD */
void func_006B31DD(int width, int height, int sourcePitch, SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    u8 *sourceRow;
    u8 *source;
    int texel;
    int count;
    u32 pair;

    width >>= 1;
    height >>= 1;
    if (width > 0 && height > 0) {
        s->row = s->target + (s->y << 12) + s->left.whole * 2;
        s->zRow = s->zTarget + (s->y << 12) + s->left.whole * 4;
        sourceRow = (u8 *)(s->texture + s->u.whole + (s->v.whole << s->vShift));
        do {
            pixel = (u16 *)s->row;
            depth = (u32 *)s->zRow;
            source = sourceRow;
            s->pixels += width;
            count = width;
            do {
                texel = *source;
                if (s->depth <= *depth) {
                    depth[0] = s->depth;
                    depth[1] = s->depth;
                    depth[1024] = s->depth;
                    depth[1025] = s->depth;
                    pair = s->palette[texel];
                    pair |= pair << 16;
                    *(u32 *)pixel = pair;
                    *(u32 *)(pixel + 2048) = pair;
                }
                pixel += 2;
                depth += 2;
                source++;
                count--;
            } while (count > 0);
            s->zRow += s->zPitch * 2;
            sourceRow += sourcePitch;
            s->row += s->pitch * 2;
            s->rows--;
            height--;
        } while (height > 0);
    }
}

/* WHAT IT DOES: Blends a sprite with a palette at twice its size, texel 0 left out.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Copies
 *      the texels row by row from the place that the whole parts of u and v name, every texel to
 *      two pixels in two rows, after the size has been halved. The sum of the two blend entries is
 *      an index to a second table, which gives the colour. All four pixels take the colour that
 *      the first of them gives.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *      through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @draft 0x006B32FD ff7 func_006B32FD */
void func_006B32FD(int width, int height, int sourcePitch, SpanState *s)
{
    u16 *pixel;
    u8 *sourceRow;
    u8 *source;
    int texel;
    int count;
    u32 pair;

    width >>= 1;
    height >>= 1;
    if (width > 0 && height > 0) {
        s->row = s->target + (s->y << 12) + s->left.whole * 2;
        sourceRow = (u8 *)(s->texture + s->u.whole + (s->v.whole << s->vShift));
        do {
            pixel = (u16 *)s->row;
            source = sourceRow;
            s->pixels += width;
            count = width;
            do {
                texel = *source;
                if (texel) {
                    pair = s->blendOut[s->blendIn[*pixel] + s->blendIn[s->palette[texel]]];
                    pair |= pair << 16;
                    *(u32 *)pixel = pair;
                    *(u32 *)(pixel + 2048) = pair;
                }
                pixel += 2;
                source++;
                count--;
            } while (count > 0);
            sourceRow += sourcePitch;
            s->row += s->pitch * 2;
            s->rows--;
            height--;
        } while (height > 0);
    }
}

/* WHAT IT DOES: Blends a sprite with a palette at twice its size.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Copies
 *      the texels row by row from the place that the whole parts of u and v name, every texel to
 *      two pixels in two rows, after the size has been halved. The sum of the two blend entries is
 *      an index to a second table, which gives the colour. All four pixels take the colour that
 *      the first of them gives.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *      through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @draft 0x006B33FC ff7 func_006B33FC */
void func_006B33FC(int width, int height, int sourcePitch, SpanState *s)
{
    u16 *pixel;
    u8 *sourceRow;
    u8 *source;
    int texel;
    int count;
    u32 pair;

    width >>= 1;
    height >>= 1;
    if (width > 0 && height > 0) {
        s->row = s->target + (s->y << 12) + s->left.whole * 2;
        sourceRow = (u8 *)(s->texture + s->u.whole + (s->v.whole << s->vShift));
        do {
            pixel = (u16 *)s->row;
            source = sourceRow;
            s->pixels += width;
            count = width;
            do {
                texel = *source;
                pair = s->blendOut[s->blendIn[*pixel] + s->blendIn[s->palette[texel]]];
                pair |= pair << 16;
                *(u32 *)pixel = pair;
                *(u32 *)(pixel + 2048) = pair;
                pixel += 2;
                source++;
                count--;
            } while (count > 0);
            sourceRow += sourcePitch;
            s->row += s->pitch * 2;
            s->rows--;
            height--;
        } while (height > 0);
    }
}

/* WHAT IT DOES: Blends a sprite with a palette at twice its size, texel 0 left out, behind the
 *      depth test.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Copies
 *      the texels row by row from the place that the whole parts of u and v name, every texel to
 *      two pixels in two rows, after the size has been halved. A pixel is drawn where the depth of
 *      the sprite is not above the stored one. The depth buffer keeps its values. The sum of the
 *      two blend entries is an index to a second table, which gives the colour. All four pixels
 *      take the colour that the first of them gives.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *      through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @draft 0x006B34F6 ff7 func_006B34F6 */
void func_006B34F6(int width, int height, int sourcePitch, SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    u8 *sourceRow;
    u8 *source;
    int texel;
    int count;
    u32 pair;

    width >>= 1;
    height >>= 1;
    if (width > 0 && height > 0) {
        s->row = s->target + (s->y << 12) + s->left.whole * 2;
        s->zRow = s->zTarget + (s->y << 12) + s->left.whole * 4;
        sourceRow = (u8 *)(s->texture + s->u.whole + (s->v.whole << s->vShift));
        do {
            pixel = (u16 *)s->row;
            depth = (u32 *)s->zRow;
            source = sourceRow;
            s->pixels += width;
            count = width;
            do {
                texel = *source;
                if (texel && s->depth <= *depth) {
                    pair = s->blendOut[s->blendIn[*pixel] + s->blendIn[s->palette[texel]]];
                    pair |= pair << 16;
                    *(u32 *)pixel = pair;
                    *(u32 *)(pixel + 2048) = pair;
                }
                pixel += 2;
                depth += 2;
                source++;
                count--;
            } while (count > 0);
            s->zRow += s->zPitch * 2;
            sourceRow += sourcePitch;
            s->row += s->pitch * 2;
            s->rows--;
            height--;
        } while (height > 0);
    }
}

/* WHAT IT DOES: Blends a sprite with a palette at twice its size, behind the depth test.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. Copies
 *      the texels row by row from the place that the whole parts of u and v name, every texel to
 *      two pixels in two rows, after the size has been halved. A pixel is drawn where the depth of
 *      the sprite is not above the stored one. The depth buffer keeps its values. The sum of the
 *      two blend entries is an index to a second table, which gives the colour. All four pixels
 *      take the colour that the first of them gives.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *      through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @draft 0x006B362F ff7 func_006B362F */
void func_006B362F(int width, int height, int sourcePitch, SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    u8 *sourceRow;
    u8 *source;
    int texel;
    int count;
    u32 pair;

    width >>= 1;
    height >>= 1;
    if (width > 0 && height > 0) {
        s->row = s->target + (s->y << 12) + s->left.whole * 2;
        s->zRow = s->zTarget + (s->y << 12) + s->left.whole * 4;
        sourceRow = (u8 *)(s->texture + s->u.whole + (s->v.whole << s->vShift));
        do {
            pixel = (u16 *)s->row;
            depth = (u32 *)s->zRow;
            source = sourceRow;
            s->pixels += width;
            count = width;
            do {
                texel = *source;
                if (s->depth <= *depth) {
                    pair = s->blendOut[s->blendIn[*pixel] + s->blendIn[s->palette[texel]]];
                    pair |= pair << 16;
                    *(u32 *)pixel = pair;
                    *(u32 *)(pixel + 2048) = pair;
                }
                pixel += 2;
                depth += 2;
                source++;
                count--;
            } while (count > 0);
            s->zRow += s->zPitch * 2;
            sourceRow += sourcePitch;
            s->row += s->pitch * 2;
            s->rows--;
            height--;
        } while (height > 0);
    }
}

/* WHAT IT DOES: Works out the texel offsets for a scaled sprite.
 * HOW: Hand-written assembly in the original. Steps u once for every column and v once for every
 *      row and stores the whole parts, those of v as the start of a row of texels.
 * Entry: number of columns and rows, the tables for them, the span record with the start and the
 *      steps.
 * Exit: nothing; the tables are filled. */
/* @draft 0x006B3766 ff7 func_006B3766 */
void func_006B3766(int columns, int rows, int uTable, int vTable, int state)
{
    SpanState *s;
    int *entry;
    SpanFixed value;

    s = (SpanState *)state;
    entry = (int *)uTable;
    value.all = s->u.all;
    do {
        *entry = value.whole;
        entry++;
        value.all += s->uStep.all;
        columns--;
    } while (columns > 0);
    entry = (int *)vTable;
    value.all = s->v.all;
    do {
        *entry = value.whole << s->vShift;
        entry++;
        value.all += s->vStep.all;
        rows--;
    } while (rows > 0);
}

/* WHAT IT DOES: Draws a scaled sprite with a palette, texel 0 left out.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. One table
 *      gives the offset of the texel for every column, the other for every row.
 * Entry: size in pixels, the offsets of the columns and of the rows, the span record. Reached
 *      through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @draft 0x006B37BD ff7 func_006B37BD */
void func_006B37BD(int width, int height, int *uTable, int *vTable, SpanState *s)
{
    u16 *pixel;
    int *column;
    int sourceRow;
    int texel;
    int count;

    s->row = s->target + (s->y << 12) + s->left.whole * 2;
    do {
        pixel = (u16 *)s->row;
        sourceRow = s->texture + *vTable;
        vTable++;
        column = uTable;
        s->pixels += width;
        count = width;
        do {
            texel = *(u8 *)(sourceRow + *column);
            column++;
            if (texel) {
                *pixel = (u16)s->palette[texel];
            }
            pixel++;
            count--;
        } while (count > 0);
        s->row += s->pitch;
        s->rows--;
        height--;
    } while (height > 0);
}

/* WHAT IT DOES: Draws a scaled sprite with a palette.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. One table
 *      gives the offset of the texel for every column, the other for every row.
 * Entry: size in pixels, the offsets of the columns and of the rows, the span record. Reached
 *      through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @draft 0x006B385A ff7 func_006B385A */
void func_006B385A(int width, int height, int *uTable, int *vTable, SpanState *s)
{
    u16 *pixel;
    int *column;
    int sourceRow;
    int texel;
    int count;

    s->row = s->target + (s->y << 12) + s->left.whole * 2;
    do {
        pixel = (u16 *)s->row;
        sourceRow = s->texture + *vTable;
        vTable++;
        column = uTable;
        s->pixels += width;
        count = width;
        do {
            texel = *(u8 *)(sourceRow + *column);
            column++;
            *pixel = (u16)s->palette[texel];
            pixel++;
            count--;
        } while (count > 0);
        s->row += s->pitch;
        s->rows--;
        height--;
    } while (height > 0);
}

/* WHAT IT DOES: Draws a scaled sprite with a palette, texel 0 left out, behind the depth test.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. One table
 *      gives the offset of the texel for every column, the other for every row. A pixel is drawn
 *      where the depth of the sprite is not above the stored one, which then takes the depth of
 *      the sprite.
 * Entry: size in pixels, the offsets of the columns and of the rows, the span record. Reached
 *      through a table of sprite routines.
 * Exit: nothing; the colour buffer, the depth buffer and the record are changed. */
/* @draft 0x006B38F2 ff7 func_006B38F2 */
void func_006B38F2(int width, int height, int *uTable, int *vTable, SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    int *column;
    int sourceRow;
    int texel;
    int count;

    s->row = s->target + (s->y << 12) + s->left.whole * 2;
    s->zRow = s->zTarget + (s->y << 12) + s->left.whole * 4;
    do {
        pixel = (u16 *)s->row;
        depth = (u32 *)s->zRow;
        sourceRow = s->texture + *vTable;
        vTable++;
        column = uTable;
        s->pixels += width;
        count = width;
        do {
            texel = *(u8 *)(sourceRow + *column);
            column++;
            if (texel && s->depth <= *depth) {
                *depth = s->depth;
                *pixel = (u16)s->palette[texel];
            }
            pixel++;
            depth++;
            count--;
        } while (count > 0);
        s->zRow += s->zPitch;
        s->row += s->pitch;
        s->rows--;
        height--;
    } while (height > 0);
}

/* WHAT IT DOES: Draws a scaled sprite with a palette, behind the depth test.
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. One table
 *      gives the offset of the texel for every column, the other for every row. A pixel is drawn
 *      where the depth of the sprite is not above the stored one, which then takes the depth of
 *      the sprite.
 * Entry: size in pixels, the offsets of the columns and of the rows, the span record. Reached
 *      through a table of sprite routines.
 * Exit: nothing; the colour buffer, the depth buffer and the record are changed. */
/* @draft 0x006B39BC ff7 func_006B39BC */
void func_006B39BC(int width, int height, int *uTable, int *vTable, SpanState *s)
{
    u16 *pixel;
    u32 *depth;
    int *column;
    int sourceRow;
    int texel;
    int count;

    s->row = s->target + (s->y << 12) + s->left.whole * 2;
    s->zRow = s->zTarget + (s->y << 12) + s->left.whole * 4;
    do {
        pixel = (u16 *)s->row;
        depth = (u32 *)s->zRow;
        sourceRow = s->texture + *vTable;
        vTable++;
        column = uTable;
        s->pixels += width;
        count = width;
        do {
            texel = *(u8 *)(sourceRow + *column);
            column++;
            if (s->depth <= *depth) {
                *depth = s->depth;
                *pixel = (u16)s->palette[texel];
            }
            pixel++;
            depth++;
            count--;
        } while (count > 0);
        s->zRow += s->zPitch;
        s->row += s->pitch;
        s->rows--;
        height--;
    } while (height > 0);
}

/* @draft 0x006B3A81 ff7 func_006B3A81 */
int func_006B3A81(int arg0, int arg1, int arg2, S_006B3A81_m1498 *arg3, S_0040AA70_m8 *arg4)
{
    int local_14A4j;
    int local_14A0j;
    float local_149Cb;
    S_006B3A81_m1498 *local_1498o;
    float local_1494o;
    float local_1490n;
    float local_148Ca;
    float local_1488n;
    float local_1484m;
    float local_1480m;
    int local_147Co;
    int local_1478l;
    int local_1474l;
    int local_1470l;
    float local_146Co;
    float local_1468k;
    S_006B3A81_m1464 *local_1464k;
    float local_1460k;
    float local_145Cm;
    int local_1458j;
    S_006B3A81_m1454 *local_1454;
    int local_1450i;
    int local_144Cl;
    int local_1448i;
    int local_1444h;
    int local_1440h;
    int local_143Cj;
    S_006B3A81_m1438 *local_1438g;
    int local_1434g[640];
    int local_A34d;
    int local_A30d;
    int local_A2Cg;
    int local_A28a;
    S_00680F57_m8 *local_A24a;
    int local_A20b;
    int local_A1C;
    int local_A18b;
    int local_A14o;
    S_006B3A81_m1498 *local_A10;
    int local_A0Cc;
    S_006B3A81_mA08 *local_A08p;
    int local_A04p;
    int local_A00a[640];

    local_A08p = (S_006B3A81_mA08 *)((int)arg4->f930 + 56);
    local_143Cj = (int)local_A08p + 340;
    local_1454 = local_A08p->f188;
    local_1438g = local_A08p->f18C;
    local_A0Cc = local_1438g->f0C;
    local_A24a = arg4->f944;
    local_A10 = arg3;
    local_A2Cg = 0;
    local_A30d = local_A24a->f08;
    if (arg0 & 0x400) {
    } else {
        local_A30d += 2;
    }
    if (arg0 & 0x20) {
        switch ((int)local_A24a->f20) {
        case 0:
            local_A20b = D_0090AF50[local_A30d];
            local_A2Cg = 1;
            break;
        case 1:
        case 2:
        case 3:
            local_A20b = D_0090AF60[local_A30d];
            local_A2Cg = 1;
            break;
        case 4:
            local_A20b = D_0090AF40[local_A30d];
            local_A2Cg = 1;
        }
    } else if (arg0 & 0x40) {
        switch ((int)local_A24a->f20) {
        case 0:
            break;
        case 4:
            local_A20b = D_0090AF70[local_A30d];
            local_A2Cg = 1;
        }
    } else if (arg0 & 0x80) {
        switch ((int)local_A24a->f20) {
        case 0:
            break;
        case 4:
            local_A04p = D_0090AF90[local_A30d];
            local_A2Cg = 1;
        }
    }
    if (local_A2Cg) {
        for (local_1458j = 0; local_1458j < arg1; local_1458j++) {
            local_1498o = local_A10;
            local_1464k = (S_006B3A81_m1464 *)((int)local_A10 + 96);
            local_A10 += 4;
            local_A14o = ((int (*)(int))func_006B2510)(*(int *)local_1498o);
            local_A1C = ((int (*)(int))func_006B2510)(*(int *)((char *)local_1498o + 4));
            local_1468k = local_1464k->f00 - local_1498o->f00;
            local_1460k = local_1464k->f04 - local_1498o->f04;
            local_A18b = ((int (*)(int))func_006B2510)(*(int *)&local_1468k);
            local_A28a = ((int (*)(int))func_006B2510)(*(int *)&local_1460k);
            if (local_A18b > 0 && local_A28a > 0) {
                local_A34d = func_006B53E0(local_A14o, local_A1C, local_A18b, local_A28a, (S_006B53E0_18 *)(int)&local_1450i, arg4);
                switch (local_A34d) {
                case 0:
                    if (arg0 & 0x80) {
                        local_1454->f1C = local_A14o;
                        local_1454->f0C = local_A1C;
                        local_149Cb = local_1498o->f08 * local_1438g->f38;
                        func_006B1DE4(*(int *)&local_149Cb, (int)&local_147Co);
                        local_1454->f144 = local_1478l + local_1438g->f4C;
                        local_1488n = local_1498o->f18 * local_1438g->f3C;
                        local_1480m = local_1498o->f1C * local_1438g->f40;
                        local_1484m = local_1464k->f18 * local_1438g->f3C;
                        local_145Cm = local_1464k->f1C * local_1438g->f40;
                        local_1490n = local_1484m - local_1488n;
                        local_146Co = local_145Cm - local_1480m;
                        local_148Ca = local_1490n / (float)local_A18b;
                        local_1494o = local_146Co / (float)local_A28a;
                        func_006B1DE4(*(int *)&local_1488n, (int)local_1454 + 108);
                        func_006B1DE4(*(int *)&local_1480m, (int)local_1454 + 124);
                        func_006B1DE4(*(int *)&local_148Ca, (int)local_1454 + 116);
                        func_006B1DE4(*(int *)&local_1494o, (int)local_1454 + 132);
                        func_006B3766(local_A18b, local_A28a, (int)local_1434g, (int)local_A00a, (int)local_1454);
                        ((int (*)(int, int, int, int, int))local_A04p)(local_A18b, local_A28a, (int)local_1434g, (int)local_A00a, (int)local_1454);
                    } else {
                        local_1454->f1C = local_A14o;
                        local_1454->f0C = local_A1C;
                        local_1470l = func_006B2510(local_1498o->f18 * local_1438g->f3C);
                        local_1474l = func_006B2510(local_1498o->f1C * local_1438g->f40);
                        local_1454->f70 = local_1470l;
                        local_1454->f80 = local_1474l;
                        local_149Cb = local_1498o->f08 * local_1438g->f38;
                        func_006B1DE4(*(int *)&local_149Cb, (int)&local_147Co);
                        local_1454->f144 = local_1478l + local_1438g->f4C;
                        ((int (*)(int, int, int, int))local_A20b)(local_A18b, local_A28a, local_1438g->f44, (int)local_1454);
                    }
                    break;
                case 1:
                case 2:
                case 3:
                    local_14A4j = local_A18b;
                    local_14A0j = local_A28a;
                    local_A14o += local_144Cl;
                    local_A18b -= local_144Cl + local_1448i;
                    local_A1C += local_1444h;
                    local_A28a -= local_1444h + local_1440h;
                    if (local_A18b > 0 && local_A28a > 0) {
                        if (arg0 & 0x80) {
                            local_1454->f1C = local_A14o;
                            local_1454->f0C = local_A1C;
                            local_149Cb = local_1498o->f08 * local_1438g->f38;
                            func_006B1DE4(*(int *)&local_149Cb, (int)&local_147Co);
                            local_1454->f144 = local_1478l + local_1438g->f4C;
                            local_1488n = local_1498o->f18 * local_1438g->f3C;
                            local_1480m = local_1498o->f1C * local_1438g->f40;
                            local_1484m = local_1464k->f18 * local_1438g->f3C;
                            local_145Cm = local_1464k->f1C * local_1438g->f40;
                            local_1490n = local_1484m - local_1488n;
                            local_146Co = local_145Cm - local_1480m;
                            local_148Ca = local_1490n / (float)local_14A4j;
                            local_1494o = local_146Co / (float)local_14A0j;
                            local_1488n = (float)local_144Cl * local_148Ca + local_1488n;
                            local_1480m = (float)local_1444h * local_1494o + local_1480m;
                            func_006B1DE4(*(int *)&local_1488n, (int)local_1454 + 108);
                            func_006B1DE4(*(int *)&local_1480m, (int)local_1454 + 124);
                            func_006B1DE4(*(int *)&local_148Ca, (int)local_1454 + 116);
                            func_006B1DE4(*(int *)&local_1494o, (int)local_1454 + 132);
                            func_006B3766(local_A18b, local_A28a, (int)local_1434g, (int)local_A00a, (int)local_1454);
                            ((int (*)(int, int, int, int, int))local_A04p)(local_A18b, local_A28a, (int)local_1434g, (int)local_A00a, (int)local_1454);
                        } else {
                            local_1454->f1C = local_A14o;
                            local_1454->f0C = local_A1C;
                            local_1470l = func_006B2510(local_1498o->f18 * local_1438g->f3C);
                            local_1474l = func_006B2510(local_1498o->f1C * local_1438g->f40);
                            if (arg0 & 0x20) {
                                local_1454->f70 = local_1470l + local_144Cl;
                                local_1454->f80 = local_1474l + local_1444h;
                            } else {
                                local_1454->f70 = local_1470l + (local_144Cl >> 1);
                                local_1454->f80 = local_1474l + (local_1444h >> 1);
                            }
                            local_149Cb = local_1498o->f08 * local_1438g->f38;
                            func_006B1DE4(*(int *)&local_149Cb, (int)&local_147Co);
                            local_1454->f144 = local_1478l + local_1438g->f4C;
                            ((int (*)(int, int, int, int))local_A20b)(local_A18b, local_A28a, local_1438g->f44, (int)local_1454);
                        }
                    }
                }
            }
        }
    }
    return local_A2Cg;
}
