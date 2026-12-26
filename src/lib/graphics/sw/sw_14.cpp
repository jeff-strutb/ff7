#include "game.h"

/* WHAT IT DOES: Rounds a float to the nearest integer, and to the even one when it lies in the
 *      middle.
 * HOW: Hand-written assembly in the original: the processor stores the number as an integer in
 *      its own rounding. What does not fit gives 0x80000000, as from the processor.
 * Entry: the number.
 * Exit: the integer. */
/* @behaves 0x006B2510 ff7 RoundFloatToInt */
int RoundFloatToInt(float value)
{
    int whole;
    double rest;

    if (!(value >= -2147483648.0f) || !(value < 2147483648.0f)) {
        return 0x80000000;
    }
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
 *      the texels row by row from the place that the whole parts of u and v name. The case: a
 *      texture of 8 bits with a palette, size as it is, one texel left out, no blending, no
 *      depth test.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *        through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @behaves 0x006B2527 ff7 DrawKeyTexelSprite */
void DrawKeyTexelSprite(int width, int height, int sourcePitch, SpanState *s)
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
 *      the texels row by row from the place that the whole parts of u and v name. The case: a
 *      texture of 8 bits with a palette, size as it is, every texel drawn, no blending, no
 *      depth test.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *        through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @behaves 0x006B25CC ff7 DrawWholeTexelSprite */
void DrawWholeTexelSprite(int width, int height, int sourcePitch, SpanState *s)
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
 *      the texels row by row from the place that the whole parts of u and v name. A pixel is
 *      drawn where the depth of the sprite is not above the stored one, which then takes the
 *      depth of the sprite. The case: a texture of 8 bits with a palette, size as it is, one
 *      texel left out, no blending, depth test.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *        through a table of sprite routines.
 * Exit: nothing; the colour buffer, the depth buffer and the record are changed. */
/* @behaves 0x006B266C ff7 DrawKeyDepthSprite */
void DrawKeyDepthSprite(int width, int height, int sourcePitch, SpanState *s)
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
 *      the texels row by row from the place that the whole parts of u and v name. A pixel is
 *      drawn where the depth of the sprite is not above the stored one, which then takes the
 *      depth of the sprite. The case: a texture of 8 bits with a palette, size as it is, every
 *      texel drawn, no blending, depth test.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *        through a table of sprite routines.
 * Exit: nothing; the colour buffer, the depth buffer and the record are changed. */
/* @behaves 0x006B2746 ff7 DrawWholeDepthSprite */
void DrawWholeDepthSprite(int width, int height, int sourcePitch, SpanState *s)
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
 *      the texels row by row from the place that the whole parts of u and v name. The sum of
 *      the two blend entries is stored as it is. The case: a texture of 8 bits with a palette,
 *      size as it is, one texel left out, blending half and half, no depth test. The table
 *      holds every colour at half its light, so the plain sum is the mean of both.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *        through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @behaves 0x006B281B ff7 MixKeyTexelSprite */
void MixKeyTexelSprite(int width, int height, int sourcePitch, SpanState *s)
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
 *      the texels row by row from the place that the whole parts of u and v name. The sum of
 *      the two blend entries is stored as it is. The case: a texture of 8 bits with a palette,
 *      size as it is, every texel drawn, blending half and half, no depth test. The table holds
 *      every colour at half its light, so the plain sum is the mean of both.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *        through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @behaves 0x006B28DC ff7 MixWholeTexelSprite */
void MixWholeTexelSprite(int width, int height, int sourcePitch, SpanState *s)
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
 *      the texels row by row from the place that the whole parts of u and v name. A pixel is
 *      drawn where the depth of the sprite is not above the stored one. The depth buffer keeps
 *      its values. The sum of the two blend entries is stored as it is. The case: a texture of
 *      8 bits with a palette, size as it is, one texel left out, blending half and half, depth
 *      test. The table holds every colour at half its light, so the plain sum is the mean of
 *      both.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *        through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @behaves 0x006B2998 ff7 MixKeyDepthSprite */
void MixKeyDepthSprite(int width, int height, int sourcePitch, SpanState *s)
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
 *      the texels row by row from the place that the whole parts of u and v name. A pixel is
 *      drawn where the depth of the sprite is not above the stored one. The depth buffer keeps
 *      its values. The sum of the two blend entries is stored as it is. The case: a texture of
 *      8 bits with a palette, size as it is, every texel drawn, blending half and half, depth
 *      test. The table holds every colour at half its light, so the plain sum is the mean of
 *      both.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *        through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @behaves 0x006B2A8F ff7 MixWholeDepthSprite */
void MixWholeDepthSprite(int width, int height, int sourcePitch, SpanState *s)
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
 *      the texels row by row from the place that the whole parts of u and v name. The sum of
 *      the two blend entries is an index to a second table, which gives the colour. The case: a
 *      texture of 8 bits with a palette, size as it is, one texel left out, the sprite added to
 *      the picture, no depth test. The first table holds every colour at half its light, the
 *      second every colour at twice its light, held at the brightest; so both colours are
 *      added.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *        through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @behaves 0x006B2B7D ff7 AddKeyTexelSprite */
void AddKeyTexelSprite(int width, int height, int sourcePitch, SpanState *s)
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
 *      the texels row by row from the place that the whole parts of u and v name. The sum of
 *      the two blend entries is an index to a second table, which gives the colour. The case: a
 *      texture of 8 bits with a palette, size as it is, every texel drawn, the sprite added to
 *      the picture, no depth test. The first table holds every colour at half its light, the
 *      second every colour at twice its light, held at the brightest; so both colours are
 *      added.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *        through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @behaves 0x006B2C48 ff7 AddWholeTexelSprite */
void AddWholeTexelSprite(int width, int height, int sourcePitch, SpanState *s)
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
 *      the texels row by row from the place that the whole parts of u and v name. A pixel is
 *      drawn where the depth of the sprite is not above the stored one. The depth buffer keeps
 *      its values. The sum of the two blend entries is an index to a second table, which gives
 *      the colour. The case: a texture of 8 bits with a palette, size as it is, one texel left
 *      out, the sprite added to the picture, depth test. The first table holds every colour at
 *      half its light, the second every colour at twice its light, held at the brightest; so
 *      both colours are added.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *        through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @behaves 0x006B2D0E ff7 AddKeyDepthSprite */
void AddKeyDepthSprite(int width, int height, int sourcePitch, SpanState *s)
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
 *      the texels row by row from the place that the whole parts of u and v name. A pixel is
 *      drawn where the depth of the sprite is not above the stored one. The depth buffer keeps
 *      its values. The sum of the two blend entries is an index to a second table, which gives
 *      the colour. The case: a texture of 8 bits with a palette, size as it is, every texel
 *      drawn, the sprite added to the picture, depth test. The first table holds every colour
 *      at half its light, the second every colour at twice its light, held at the brightest; so
 *      both colours are added.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *        through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @behaves 0x006B2E0F ff7 AddWholeDepthSprite */
void AddWholeDepthSprite(int width, int height, int sourcePitch, SpanState *s)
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
 *      the texels row by row from the place that the whole parts of u and v name, every texel
 *      to two pixels in two rows, after the size has been halved. The case: a texture of 8 bits
 *      with a palette, twice the size, one texel left out, no blending, no depth test.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *        through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @behaves 0x006B2F0B ff7 DrawDoubleKeyTexelSprite */
void DrawDoubleKeyTexelSprite(int width, int height, int sourcePitch, SpanState *s)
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
 *      the texels row by row from the place that the whole parts of u and v name, every texel
 *      to two pixels in two rows, after the size has been halved. The case: a texture of 8 bits
 *      with a palette, twice the size, every texel drawn, no blending, no depth test.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *        through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @behaves 0x006B2FE4 ff7 DrawDoubleWholeTexelSprite */
void DrawDoubleWholeTexelSprite(int width, int height, int sourcePitch, SpanState *s)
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
 *      the texels row by row from the place that the whole parts of u and v name, every texel
 *      to two pixels in two rows, after the size has been halved. A pixel is drawn where the
 *      depth of the sprite is not above the stored one, which then takes the depth of the
 *      sprite. The case: a texture of 8 bits with a palette, twice the size, one texel left
 *      out, no blending, depth test.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *        through a table of sprite routines.
 * Exit: nothing; the colour buffer, the depth buffer and the record are changed. */
/* @behaves 0x006B30B8 ff7 DrawDoubleKeyDepthSprite */
void DrawDoubleKeyDepthSprite(int width, int height, int sourcePitch, SpanState *s)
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
 *      the texels row by row from the place that the whole parts of u and v name, every texel
 *      to two pixels in two rows, after the size has been halved. A pixel is drawn where the
 *      depth of the sprite is not above the stored one, which then takes the depth of the
 *      sprite. The case: a texture of 8 bits with a palette, twice the size, every texel drawn,
 *      no blending, depth test.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *        through a table of sprite routines.
 * Exit: nothing; the colour buffer, the depth buffer and the record are changed. */
/* @behaves 0x006B31DD ff7 DrawDoubleWholeDepthSprite */
void DrawDoubleWholeDepthSprite(int width, int height, int sourcePitch, SpanState *s)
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
 *      the texels row by row from the place that the whole parts of u and v name, every texel
 *      to two pixels in two rows, after the size has been halved. The sum of the two blend
 *      entries is an index to a second table, which gives the colour. All four pixels take the
 *      colour that the first of them gives. The case: a texture of 8 bits with a palette, twice
 *      the size, one texel left out, the sprite added to the picture, no depth test. The first
 *      table holds every colour at half its light, the second every colour at twice its light,
 *      held at the brightest; so both colours are added. DrawSoftwareSprites never takes the
 *      table it stands in, so nothing is known to use it.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *        through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @behaves 0x006B32FD ff7 AddDoubleKeyTexelSprite */
void AddDoubleKeyTexelSprite(int width, int height, int sourcePitch, SpanState *s)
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
 *      the texels row by row from the place that the whole parts of u and v name, every texel
 *      to two pixels in two rows, after the size has been halved. The sum of the two blend
 *      entries is an index to a second table, which gives the colour. All four pixels take the
 *      colour that the first of them gives. The case: a texture of 8 bits with a palette, twice
 *      the size, every texel drawn, the sprite added to the picture, no depth test. The first
 *      table holds every colour at half its light, the second every colour at twice its light,
 *      held at the brightest; so both colours are added. DrawSoftwareSprites never takes the
 *      table it stands in, so nothing is known to use it.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *        through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @behaves 0x006B33FC ff7 AddDoubleWholeTexelSprite */
void AddDoubleWholeTexelSprite(int width, int height, int sourcePitch, SpanState *s)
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
 *      the texels row by row from the place that the whole parts of u and v name, every texel
 *      to two pixels in two rows, after the size has been halved. A pixel is drawn where the
 *      depth of the sprite is not above the stored one. The depth buffer keeps its values. The
 *      sum of the two blend entries is an index to a second table, which gives the colour. All
 *      four pixels take the colour that the first of them gives. The case: a texture of 8 bits
 *      with a palette, twice the size, one texel left out, the sprite added to the picture,
 *      depth test. The first table holds every colour at half its light, the second every
 *      colour at twice its light, held at the brightest; so both colours are added.
 *      DrawSoftwareSprites never takes the table it stands in, so nothing is known to use it.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *        through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @behaves 0x006B34F6 ff7 AddDoubleKeyDepthSprite */
void AddDoubleKeyDepthSprite(int width, int height, int sourcePitch, SpanState *s)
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
 *      the texels row by row from the place that the whole parts of u and v name, every texel
 *      to two pixels in two rows, after the size has been halved. A pixel is drawn where the
 *      depth of the sprite is not above the stored one. The depth buffer keeps its values. The
 *      sum of the two blend entries is an index to a second table, which gives the colour. All
 *      four pixels take the colour that the first of them gives. The case: a texture of 8 bits
 *      with a palette, twice the size, every texel drawn, the sprite added to the picture,
 *      depth test. The first table holds every colour at half its light, the second every
 *      colour at twice its light, held at the brightest; so both colours are added.
 *      DrawSoftwareSprites never takes the table it stands in, so nothing is known to use it.
 * Entry: size in pixels, bytes from one row of texels to the next, the span record. Reached
 *        through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @behaves 0x006B362F ff7 AddDoubleWholeDepthSprite */
void AddDoubleWholeDepthSprite(int width, int height, int sourcePitch, SpanState *s)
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
 * HOW: Hand-written assembly in the original. Steps u once for every column and v once for
 *      every row and stores the whole parts, those of v as the start of a row of texels.
 * Entry: number of columns and rows, the tables for them, the span record with the start and
 *        the steps.
 * Exit: nothing; the tables are filled. */
/* @behaves 0x006B3766 ff7 FillScaledSpriteOffsets */
void FillScaledSpriteOffsets(int columns, int rows, int uTable, int vTable, int state)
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
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. One
 *      table gives the offset of the texel for every column, the other for every row. The case:
 *      a texture of 8 bits with a palette, any size, one texel left out, no blending, no depth
 *      test.
 * Entry: size in pixels, the offsets of the columns and of the rows, the span record. Reached
 *        through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @behaves 0x006B37BD ff7 DrawScaledKeyTexelSprite */
void DrawScaledKeyTexelSprite(int width, int height, int *uTable, int *vTable, SpanState *s)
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
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. One
 *      table gives the offset of the texel for every column, the other for every row. The case:
 *      a texture of 8 bits with a palette, any size, every texel drawn, no blending, no depth
 *      test.
 * Entry: size in pixels, the offsets of the columns and of the rows, the span record. Reached
 *        through a table of sprite routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @behaves 0x006B385A ff7 DrawScaledWholeTexelSprite */
void DrawScaledWholeTexelSprite(int width, int height, int *uTable, int *vTable, SpanState *s)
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
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. One
 *      table gives the offset of the texel for every column, the other for every row. A pixel
 *      is drawn where the depth of the sprite is not above the stored one, which then takes the
 *      depth of the sprite. The case: a texture of 8 bits with a palette, any size, one texel
 *      left out, no blending, depth test.
 * Entry: size in pixels, the offsets of the columns and of the rows, the span record. Reached
 *        through a table of sprite routines.
 * Exit: nothing; the colour buffer, the depth buffer and the record are changed. */
/* @behaves 0x006B38F2 ff7 DrawScaledKeyDepthSprite */
void DrawScaledKeyDepthSprite(int width, int height, int *uTable, int *vTable, SpanState *s)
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
 * HOW: Hand-written assembly in the original, with the record in the place of the stack. One
 *      table gives the offset of the texel for every column, the other for every row. A pixel
 *      is drawn where the depth of the sprite is not above the stored one, which then takes the
 *      depth of the sprite. The case: a texture of 8 bits with a palette, any size, every texel
 *      drawn, no blending, depth test.
 * Entry: size in pixels, the offsets of the columns and of the rows, the span record. Reached
 *        through a table of sprite routines.
 * Exit: nothing; the colour buffer, the depth buffer and the record are changed. */
/* @behaves 0x006B39BC ff7 DrawScaledWholeDepthSprite */
void DrawScaledWholeDepthSprite(int width, int height, int *uTable, int *vTable, SpanState *s)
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

/* WHAT IT DOES: Draws shapes that stand upright on the screen as sprites, texel by texel in
 *      place of triangles.
 * HOW: The routine is chosen by the flags and the drawing state: is a texel left out, is the
 *      depth compared (not with the flag 0x400), and which size. Flag 0x20 stands for the size
 *      as it is and has routines for all blend modes, where 1, 2 and 3 all add; 0x40 for twice
 *      the size and 0x80 for any size, both without blending only. Each sprite has four
 *      vertices; the first and the last give its corners. The whole sprite has the depth of its
 *      first vertex plus the depth offset of the frame. A sprite that the viewport cuts loses
 *      the columns and rows outside, and the texture place moves on by as many texels, or by
 *      half of them at twice the size. For a scaled sprite two tables, for up to 640 columns
 *      and rows, give the texel of each column and row.
 * Entry: the flags, number of sprites, the corner numbers, which are not used, the vertices,
 *        and the graphics record.
 * Exit: returns 1 when there is a routine for the case and the sprites are drawn, 0 when they
 *        have to be drawn as triangles. */
/* @implements 0x006B3A81 ff7 DrawSoftwareSprites */
int DrawSoftwareSprites(int drawFlags, int spriteCount, int cornerNumbers, DrawVertex *vertices, GraphicsState *graphics)
{
    int wholeWidthNow;
    int ownWholeHeight;
    float ownSpriteDepth;
    DrawVertex *firstCorner;
    float stepVHere;
    float oneTexelsAcross;
    float uPerColumnHeld;
    float startUKept;
    float lastU;
    float myStartV;
    int depthFraction;
    int depthWhole;
    int texelRowHere;
    int thisTexelColumn;
    float texelsDown;
    float widthFloat;
    DrawVertex *lastCorner;
    float exactHeight;
    float lastVVar;
    int i;
    SpriteRaster *rasterStateHeld;
    int ownSpriteCut;
    int theCutLeft;
    int theRightCut;
    int topCut;
    int cutBottom;
    int routineSet;
    SpriteVertexData *vertexData;
    int columnOffsetsHeld[640];
    int cutKind;
    int theTableIndex;
    int routineFound;
    int rows;
    SoftwareRenderState *drawingState;
    int mySpriteRoutine;
    int curTop;
    int width;
    int thisLeft;
    DrawVertex *corners;
    int vertexTable;
    SpriteDrawData *thisDrawData;
    int scaledRoutineNow;
    int thisRowOffsets[640];

    thisDrawData = (SpriteDrawData *)((int)graphics->softwareRenderer + 56);
    routineSet = (int)thisDrawData + 340;
    rasterStateHeld = thisDrawData->raster;
    vertexData = thisDrawData->vertexData;
    vertexTable = vertexData->screenVertices;
    drawingState = graphics->featureStates;
    corners = vertices;
    routineFound = 0;
    theTableIndex = drawingState->colourKey;
    if (drawFlags & 0x400) {
    } else {
        theTableIndex += 2;
    }
    if (drawFlags & 0x20) {
        switch (drawingState->blendMode) {
        case 0:
            mySpriteRoutine = mixedSpriteRoutines[theTableIndex];
            routineFound = 1;
            break;
        case 1:
        case 2:
        case 3:
            mySpriteRoutine = addedSpriteRoutines[theTableIndex];
            routineFound = 1;
            break;
        case 4:
            mySpriteRoutine = solidSpriteRoutines[theTableIndex];
            routineFound = 1;
        }
    } else if (drawFlags & 0x40) {
        switch (drawingState->blendMode) {
        case 0:
            break;
        case 4:
            mySpriteRoutine = doubleSpriteRoutines[theTableIndex];
            routineFound = 1;
        }
    } else if (drawFlags & 0x80) {
        switch (drawingState->blendMode) {
        case 0:
            break;
        case 4:
            scaledRoutineNow = scaledSpriteRoutines[theTableIndex];
            routineFound = 1;
        }
    }
    if (routineFound) {
        for (i = 0; i < spriteCount; i++) {
            firstCorner = corners;
            lastCorner = corners + 3;
            corners += 4;
            thisLeft = ((int (*)(int))RoundFloatToInt)(*(int *)firstCorner);
            curTop = ((int (*)(int))RoundFloatToInt)(*(int *)((char *)firstCorner + 4));
            widthFloat = lastCorner->positionX - firstCorner->positionX;
            exactHeight = lastCorner->positionY - firstCorner->positionY;
            width = ((int (*)(int))RoundFloatToInt)(*(int *)&widthFloat);
            rows = ((int (*)(int))RoundFloatToInt)(*(int *)&exactHeight);
            if (width > 0 && rows > 0) {
                cutKind = CutSpriteToViewport(thisLeft, curTop, width, rows, (SpriteCut *)&ownSpriteCut, graphics);
                switch (cutKind) {
                case 0:
                    if (drawFlags & 0x80) {
                        rasterStateHeld->leftX = thisLeft;
                        rasterStateHeld->firstRow = curTop;
                        ownSpriteDepth = firstCorner->positionZ * vertexData->depthScale;
                        FloatToFixed64(*(int *)&ownSpriteDepth, (int)&depthFraction);
                        rasterStateHeld->constantDepth = depthWhole + vertexData->wholeDepthOffset;
                        startUKept = firstCorner->textureU * vertexData->textureWidth;
                        myStartV = firstCorner->textureV * vertexData->textureHeight;
                        lastU = lastCorner->textureU * vertexData->textureWidth;
                        lastVVar = lastCorner->textureV * vertexData->textureHeight;
                        oneTexelsAcross = lastU - startUKept;
                        texelsDown = lastVVar - myStartV;
                        uPerColumnHeld = oneTexelsAcross / (float)width;
                        stepVHere = texelsDown / (float)rows;
                        FloatToFixed64(*(int *)&startUKept, (int)rasterStateHeld + 108);
                        FloatToFixed64(*(int *)&myStartV, (int)rasterStateHeld + 124);
                        FloatToFixed64(*(int *)&uPerColumnHeld, (int)rasterStateHeld + 116);
                        FloatToFixed64(*(int *)&stepVHere, (int)rasterStateHeld + 132);
                        FillScaledSpriteOffsets(width, rows, (int)columnOffsetsHeld, (int)thisRowOffsets, (int)rasterStateHeld);
                        ((int (*)(int, int, int, int, int))scaledRoutineNow)(width, rows, (int)columnOffsetsHeld, (int)thisRowOffsets, (int)rasterStateHeld);
                    } else {
                        rasterStateHeld->leftX = thisLeft;
                        rasterStateHeld->firstRow = curTop;
                        thisTexelColumn = RoundFloatToInt(firstCorner->textureU * vertexData->textureWidth);
                        texelRowHere = RoundFloatToInt(firstCorner->textureV * vertexData->textureHeight);
                        rasterStateHeld->texelU = thisTexelColumn;
                        rasterStateHeld->texelV = texelRowHere;
                        ownSpriteDepth = firstCorner->positionZ * vertexData->depthScale;
                        FloatToFixed64(*(int *)&ownSpriteDepth, (int)&depthFraction);
                        rasterStateHeld->constantDepth = depthWhole + vertexData->wholeDepthOffset;
                        ((int (*)(int, int, int, int))mySpriteRoutine)(width, rows, vertexData->texelRowLength, (int)rasterStateHeld);
                    }
                    break;
                case 1:
                case 2:
                case 3:
                    wholeWidthNow = width;
                    ownWholeHeight = rows;
                    thisLeft += theCutLeft;
                    width -= theCutLeft + theRightCut;
                    curTop += topCut;
                    rows -= topCut + cutBottom;
                    if (width > 0 && rows > 0) {
                        if (drawFlags & 0x80) {
                            rasterStateHeld->leftX = thisLeft;
                            rasterStateHeld->firstRow = curTop;
                            ownSpriteDepth = firstCorner->positionZ * vertexData->depthScale;
                            FloatToFixed64(*(int *)&ownSpriteDepth, (int)&depthFraction);
                            rasterStateHeld->constantDepth = depthWhole + vertexData->wholeDepthOffset;
                            startUKept = firstCorner->textureU * vertexData->textureWidth;
                            myStartV = firstCorner->textureV * vertexData->textureHeight;
                            lastU = lastCorner->textureU * vertexData->textureWidth;
                            lastVVar = lastCorner->textureV * vertexData->textureHeight;
                            oneTexelsAcross = lastU - startUKept;
                            texelsDown = lastVVar - myStartV;
                            uPerColumnHeld = oneTexelsAcross / (float)wholeWidthNow;
                            stepVHere = texelsDown / (float)ownWholeHeight;
                            startUKept = (float)theCutLeft * uPerColumnHeld + startUKept;
                            myStartV = (float)topCut * stepVHere + myStartV;
                            FloatToFixed64(*(int *)&startUKept, (int)rasterStateHeld + 108);
                            FloatToFixed64(*(int *)&myStartV, (int)rasterStateHeld + 124);
                            FloatToFixed64(*(int *)&uPerColumnHeld, (int)rasterStateHeld + 116);
                            FloatToFixed64(*(int *)&stepVHere, (int)rasterStateHeld + 132);
                            FillScaledSpriteOffsets(width, rows, (int)columnOffsetsHeld, (int)thisRowOffsets, (int)rasterStateHeld);
                            ((int (*)(int, int, int, int, int))scaledRoutineNow)(width, rows, (int)columnOffsetsHeld, (int)thisRowOffsets, (int)rasterStateHeld);
                        } else {
                            rasterStateHeld->leftX = thisLeft;
                            rasterStateHeld->firstRow = curTop;
                            thisTexelColumn = RoundFloatToInt(firstCorner->textureU * vertexData->textureWidth);
                            texelRowHere = RoundFloatToInt(firstCorner->textureV * vertexData->textureHeight);
                            if (drawFlags & 0x20) {
                                rasterStateHeld->texelU = thisTexelColumn + theCutLeft;
                                rasterStateHeld->texelV = texelRowHere + topCut;
                            } else {
                                rasterStateHeld->texelU = thisTexelColumn + (theCutLeft >> 1);
                                rasterStateHeld->texelV = texelRowHere + (topCut >> 1);
                            }
                            ownSpriteDepth = firstCorner->positionZ * vertexData->depthScale;
                            FloatToFixed64(*(int *)&ownSpriteDepth, (int)&depthFraction);
                            rasterStateHeld->constantDepth = depthWhole + vertexData->wholeDepthOffset;
                            ((int (*)(int, int, int, int))mySpriteRoutine)(width, rows, vertexData->texelRowLength, (int)rasterStateHeld);
                        }
                    }
                }
            }
        }
    }
    return routineFound;
}
