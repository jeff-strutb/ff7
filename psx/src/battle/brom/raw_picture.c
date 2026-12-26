/* Pictures of a plain kind: a mark, the size, and pixels, with the high byte first and blue below red. */
#include "ff7.h"

#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240
#define SCREEN_TOP 232
#define SWAPPED(x) ((x) >> 8 | (x) << 8)

typedef struct {
    u16 mark[4];                        /* 0x0  "RAW RGB " */
    u16 width;                          /* 0x8 */
    u16 height;                         /* 0xA */
    u16 pixels[1];                      /* 0xC */
} RawPicture;

extern s32 LoadImage(RECT *place, u32 *data);

/*
 * @routine brom 800A0514 SwapPixelRedBlue
 * WHAT IT DOES: Changes the red and the blue of a pixel over.
 * HOW: Five bits each; the green stays between them.
 * Entry: the pixel. Exit: the new one.
 */
s32 SwapPixelRedBlue(u32 pixel)
{
    s32 green;
    s32 low;
    s32 high;

    green = pixel & 0x3E0;
    low = pixel & 0x1F;
    high = (pixel & 0x7C00) >> 10;
    return low << 10 | (high | green);
}

/*
 * @routine brom 800A0534 ConvertRawPicture
 * WHAT IT DOES: Turns all pixels of a picture into the video memory's form.
 * HOW: Swaps the two bytes of each and changes red and blue over.
 * Entry: the picture. Exit: nothing; the size stays as it was.
 */
void ConvertRawPicture(RawPicture *picture)
{
    u16 width;
    u16 height;
    u16 pixel;
    s32 i;

    width = SWAPPED(picture->width);
    height = SWAPPED(picture->height);
    for (i = 0; i < width * height; i++) {
        pixel = SWAPPED(picture->pixels[i]);
        picture->pixels[i] = SwapPixelRedBlue(pixel);
    }
}

/*
 * @routine brom 800A05D4 SendRawPicture
 * WHAT IT DOES: Sends a picture to the screen.
 * HOW: Does nothing when the mark is not there.
 * Entry: the picture, where its corner goes; -1 puts it in the middle. Exit: 0, or the part of the mark that
 *        was wrong.
 */
s32 SendRawPicture(RawPicture *picture, s32 x, s32 y)
{
    RECT place;
    u16 width;
    u16 height;

    if (picture->mark[0] != 0x4152) {
        return picture->mark[0];
    }
    if (picture->mark[1] != 0x2057) {
        return picture->mark[1];
    }
    if (picture->mark[2] != 0x4752) {
        return picture->mark[2];
    }
    if (picture->mark[3] != 0x2042) {
        return picture->mark[3];
    }
    width = SWAPPED(picture->width);
    height = SWAPPED(picture->height);
    if (x == -1) {
        x = (SCREEN_WIDTH - width) / 2;
    }
    if (y == -1) {
        y = (SCREEN_HEIGHT - height) / 2;
    }
    place.w = width;
    place.x = x;
    place.y = y + SCREEN_TOP;
    place.h = height;
    LoadImage(&place, (u32 *)picture->pixels);
    return 0;
}
