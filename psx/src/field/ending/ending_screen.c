/* The screen of the ending's program: setting it up, changing over from picture to picture, and loading pictures. */
#include "ff7.h"
#include "ending.h"

/* What Sony's library finds in a picture file. */
typedef struct {
    u32 mode;
    RECT *clutArea;
    u32 *clut;
    RECT *area;
    u32 *data;
} TimImage;

extern DRAWENV draw_areas[];
extern DISPENV display_areas[];
extern u32 first_pad_up;
extern u32 second_pad_up;
extern u32 second_pad_pressed;
extern u32 second_pad_held;

u32 PadReadBoth(void);
void DiscStart(void);
s32 StopCallback(void);
s32 ResetCallback(void);
void PadInit(s32 mode);
void InitGeom(void);
void SpuInit(void);
s32 SetGraphDebug(s32 level);
void SetGeomOffset(s32 x, s32 y);
void SetGeomScreen(s32 distance);
DRAWENV *SetDefDrawEnv(DRAWENV *env, s32 x, s32 y, s32 w, s32 h);
DISPENV *SetDefDispEnv(DISPENV *env, s32 x, s32 y, s32 w, s32 h);
DRAWENV *PutDrawEnv(DRAWENV *env);
DISPENV *PutDispEnv(DISPENV *env);
s32 OpenTIM(u32 *file);
TimImage *ReadTIM(TimImage *image);
u16 GetClut(s32 x, s32 y);

/*
 * @routine ending 800A2458 ConsoleStart
 * WHAT IT DOES: Starts the console's parts: the pictures, the pads, the geometry, the sound and the disc.
 * HOW: Calls the libraries one after the other. Nothing is known to reach it: the kernel has done all this before.
 * Entry: nothing. Exit: nothing.
 */
void ConsoleStart(void)
{
    StopCallback();
    ResetCallback();
    ResetGraph(0);
    PadInit(0);
    InitGeom();
    SpuInit();
    DiscStart();
}

/*
 * @routine ending 800A24A8 DrawingStop
 * WHAT IT DOES: Stops what the graphics processor is drawing and waits until it is still.
 * HOW: Tries once a screen time until the library can break the list. Nothing is known to reach it: the next routine
 *      has the same code in place.
 * Entry: nothing. Exit: nothing.
 */
void DrawingStop(void)
{
    s32 left;

    while ((left = BreakDraw()) == -1) {
        VSync(0);
    }
    if (left != 0) {
        while (IsIdleGPU(1) != 0) {
        }
    }
}

/*
 * @routine ending 800A2504 ScreenSet
 * WHAT IT DOES: Sets up the screen for a size and switches it off.
 * HOW: A picture of 480 lines has one place in video memory; lower ones have two, one above the other. The middle of
 *      the screen is the middle of the view. The memory of both is cleared, half as wide again, as pictures with 24
 *      bits a point are.
 * Entry: the width, the height, the distance of the view, the colour behind everything. Exit: the first picture is
 *      next.
 */
void ScreenSet(s32 width, s32 height, s32 distance, u8 red, u8 green, u8 blue)
{
    RECT area;
    s32 second;
    s32 left;

    second = height != 480 ? 240 : 0;
    while ((left = BreakDraw()) == -1) {
        VSync(0);
    }
    if (left != 0) {
        while (IsIdleGPU(1) != 0) {
        }
    }
    ResetGraph(1);
    SetDispMask(0);
    SetGraphDebug(0);
    SetGeomOffset(width / 2, height / 2);
    SetGeomScreen(distance);
    SetDefDrawEnv(&draw_areas[0], 0, 0, width, height);
    SetDefDispEnv(&display_areas[0], 0, second, width, height);
    SetDefDrawEnv(&draw_areas[1], 0, second, width, height);
    SetDefDispEnv(&display_areas[1], 0, 0, width, height);
    display_areas[0].isrgb24 = display_areas[1].isrgb24 = 0;
    draw_areas[0].isbg = draw_areas[1].isbg = 0;
    draw_areas[0].dfe = draw_areas[1].dfe = 0;
    draw_areas[0].dtd = draw_areas[1].dtd = 0;
    draw_areas[0].tpage = draw_areas[1].tpage = 0;
    setRGB0(&draw_areas[0], red, green, blue);
    setRGB0(&draw_areas[1], red, green, blue);
    drawn_picture = 1;
    setRECT(&area, 0, 0, width * 3 / 2, 480);
    ClearImage(&area, 0, 0, 0);
    ScreenShowNext(0);
}

/*
 * @routine ending 800A273C ScreenShowNext
 * WHAT IT DOES: Waits for the next picture, changes over to it and reads both pads.
 * HOW: A button counts as pressed when it was up in the last picture.
 * Entry: the library's wait. Exit: the number of the picture that is drawn now, 0 or 1; the buttons.
 */
s32 ScreenShowNext(s32 wait)
{
    u32 held;
    u32 heldToo;
    u32 up;
    u32 upToo;

    drawn_picture ^= 1;
    DrawSync(0);
    VSync(wait);
    PutDispEnv(&display_areas[drawn_picture]);
    PutDrawEnv(&draw_areas[drawn_picture]);
    shown_display = &display_areas[drawn_picture];
    shown_scene_area = &draw_areas[drawn_picture];
    held = PadReadBoth();
    heldToo = held >> 16;
    up = first_pad_up;
    upToo = second_pad_up;
    first_pad_pressed = up & held;
    second_pad_pressed = upToo & heldToo;
    first_pad_held = held;
    second_pad_held = heldToo;
    first_pad_up = ~held;
    second_pad_up = ~heldToo;
    return drawn_picture;
}

/*
 * @routine ending 800A2888 ScreenPictureLoad
 * WHAT IT DOES: Puts a picture file and its colours into video memory.
 * HOW: The library finds the parts of the file, which say where they go.
 * Entry: the file, two places for the results. Exit: the picture's page and its colour table, when it has them.
 */
void ScreenPictureLoad(u32 *file, s16 *page, s16 *clut)
{
    TimImage image;

    OpenTIM(file);
    ReadTIM(&image);
    if (image.data) {
        LoadImage(image.area, image.data);
        *page = GetTPage(image.mode, 0, image.area->x, image.area->y);
    }
    if (image.clut) {
        LoadImage(image.clutArea, image.clut);
        *clut = GetClut(image.clutArea->x, image.clutArea->y);
    }
}
