/* The program that asks for another disc and shows the end of a lost game. Both show a picture of the disc, line by line,
 * on a screen of 640 by 480 points. What they share stands in the places that use it. */
#ifndef DSCHANGE_H
#define DSCHANGE_H

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480
#define PICTURE 0x800B0000              /* where the picture is unpacked */
#define SOUND_MUSIC 16                  /* plays a piece from memory */
#define SOUND_MUSIC_VOLUME 193          /* lets the music go to a volume in a time */
#define BLEND_DARKER 2                  /* what is drawn is taken from what stands there */

extern s16 sound_command;
extern s32 sound_first_value;
extern s32 sound_second_value;
extern s32 disc_picture_files[];                /* pairs of a file's first sector and its size: the three discs, then nine others */
extern s32 disc_drawn_picture;                  /* the picture that is drawn: 0 or 1 */
extern DRAWENV disc_draw_areas[];
extern DISPENV disc_display_areas[];
extern DISPENV *shown_display_area;             /* the areas that are in use */
extern DRAWENV *shown_draw_area;
extern u32 disc_first_pad_up;                  /* the buttons that were up in the last picture, both pads */
extern u32 disc_second_pad_up;
extern u32 disc_first_pad_held;                  /* the buttons that are down */
extern u32 disc_second_pad_held;
extern u32 disc_first_pad_pressed;                  /* the buttons that went down */
extern u32 disc_second_pad_pressed;
extern u32 disc_dark_lists[];                /* a drawing list, a tile and its mode for each picture */
extern TILE disc_dark_tiles[];
extern DR_MODE disc_dark_modes[];

u32 PadReadBoth(void);
s32 RunSoundCommand(void);
s32 DiscReadPacked(s32 sector, s32 size, void *to, void (*done)(void));
s32 DiscReadWait(s32 sector, s32 size, void *to, void (*done)(void));
s32 DiscReadPackedWait(s32 sector, s32 size, void *to, void (*done)(void));
void DiscStopForChange(void);
s32 DiscCheckNew(void);
s32 GetDiscNumber(void);
s32 DiscStep(void);
s32 VSync(s32 mode);
s32 CdControlB(u8 command, u8 *data, u8 *result);
DRAWENV *SetDefDrawEnv(DRAWENV *env, s32 x, s32 y, s32 w, s32 h);
DISPENV *SetDefDispEnv(DISPENV *env, s32 x, s32 y, s32 w, s32 h);
s32 ResetGraph(s32 mode);
void SetDispMask(s32 on);
s32 DrawSync(s32 mode);
s32 ClearImage(RECT *area, u8 r, u8 g, u8 b);
s32 LoadImage(RECT *area, u32 *data);
u32 *ClearOTagR(u32 *ot, s32 count);
void DrawOTag(u32 *ot);
DRAWENV *PutDrawEnv(DRAWENV *env);
DISPENV *PutDispEnv(DISPENV *env);
s32 GetODE(void);
void SetDrawMode(DR_MODE *mode, s32 dfe, s32 dtd, s32 page, RECT *window);
u16 GetTPage(s32 depth, s32 blend, s32 x, s32 y);
void AddPrim(void *ot, void *packet);
void SetSemiTrans(void *packet, s32 on);
void SetTile(TILE *tile);
s32 BreakDraw(void);
s32 IsIdleGPU(s32 tries);

#define setRECT(r, left, top, width, height) (r)->x = (left), (r)->y = (top), (r)->w = (width), (r)->h = (height)
#define setRGB0(p, r, g, b) (p)->r0 = (r), (p)->g0 = (g), (p)->b0 = (b)
#define setXY0(p, x, y) (p)->x0 = (x), (p)->y0 = (y)
#define setWH(p, width, height) (p)->w = (width), (p)->h = (height)

/* Loads the lines of a picture that the beam is not drawing: the odd or the even ones, with 16 bits a point. */
#define LOAD_LINES(area, picture, odd, left, top, width, height) \
    lines = (u8 *)(picture) + (odd) * ((width) * 2); \
    setRECT(&(area), left, top, width, 1); \
    for ((area).y = (odd) + (top); (area).y < (top) + (height); (area).y += 2) { \
        LoadImage(&(area), (u32 *)lines); \
        lines += (width) * 4; \
    }

/* Stops what the graphics processor draws and sets up two pictures that show the whole height at once. */
extern __inline__ void SetUpPictures(s32 width, s32 height)
{
    s32 second;
    s32 left;

    second = height != SCREEN_HEIGHT ? 240 : 0;
    while ((left = BreakDraw()) == -1) {
        VSync(0);
    }
    if (left != 0) {
        while (IsIdleGPU(1) != 0) {
        }
    }
    ResetGraph(1);
    SetDefDrawEnv(&disc_draw_areas[0], 0, 0, width, height);
    SetDefDispEnv(&disc_display_areas[0], 0, second, width, height);
    SetDefDrawEnv(&disc_draw_areas[1], 0, second, width, height);
    SetDefDispEnv(&disc_display_areas[1], 0, 0, width, height);
    disc_display_areas[0].isrgb24 = disc_display_areas[1].isrgb24 = 0;
    disc_display_areas[0].isinter = disc_display_areas[1].isinter = 1;
    disc_draw_areas[0].isbg = disc_draw_areas[1].isbg = 0;
    disc_draw_areas[0].dfe = disc_draw_areas[1].dfe = 0;
    disc_draw_areas[0].dtd = disc_draw_areas[1].dtd = 0;
    disc_draw_areas[0].tpage = disc_draw_areas[1].tpage = 0;
    setRGB0(&disc_draw_areas[0], 0, 0, 0);
    setRGB0(&disc_draw_areas[1], 0, 0, 0);
    disc_drawn_picture = 0;
}

/* Waits for the next picture, changes over to it and reads both pads. Gives the number of the picture. */
extern __inline__ s32 ShowNextPicture(s32 wait)
{
    u32 held;
    u32 heldToo;
    u32 up;
    u32 upToo;

    DrawSync(0);
    VSync(wait);
    disc_drawn_picture = !disc_drawn_picture;
    PutDispEnv(&disc_display_areas[disc_drawn_picture]);
    PutDrawEnv(&disc_draw_areas[disc_drawn_picture]);
    shown_display_area = &disc_display_areas[disc_drawn_picture];
    shown_draw_area = &disc_draw_areas[disc_drawn_picture];
    held = PadReadBoth();
    heldToo = held >> 16;
    up = disc_first_pad_up;
    upToo = disc_second_pad_up;
    disc_first_pad_pressed = up & held;
    disc_second_pad_pressed = upToo & heldToo;
    disc_first_pad_held = held;
    disc_second_pad_held = heldToo;
    disc_first_pad_up = ~held;
    disc_second_pad_up = ~heldToo;
    return disc_drawn_picture;
}

/* Takes a colour away from an area of the picture. */
#define DARKEN_AREA(picture, left, top, width, height, level) \
    SetTile(&disc_dark_tiles[picture]); \
    SetSemiTrans(&disc_dark_tiles[picture], 1); \
    setRGB0(&disc_dark_tiles[picture], level, level, level); \
    setXY0(&disc_dark_tiles[picture], left, top); \
    setWH(&disc_dark_tiles[picture], width, height); \
    AddPrim(&disc_dark_lists[picture], &disc_dark_tiles[picture]); \
    SetDrawMode(&disc_dark_modes[picture], 0, 0, GetTPage(2, BLEND_DARKER, 0, 0), 0); \
    AddPrim(&disc_dark_lists[picture], &disc_dark_modes[picture])

s32 DiscChangeRun(s32 disc);
void GameOverRun(void);

#endif
