/* The fades of the whole screen: two tiles over the picture that add a colour or take one away. */
#include "ff7.h"

/* What is drawn over one picture: how it is blended, then its left and its right half. */
typedef struct {
    /* 0x00 */ DR_MODE mode;
    /* 0x0C */ TILE half[2];
    /* 0x2C */ s32 unk2C;
} FadeCover;                                        /* 0x30 bytes */

/* A colour, written part by part. */
#define SET_RGB(p, red, green, blue) (p)->r0 = (red), (p)->g0 = (green), (p)->b0 = (blue)
#define SET_SIZE(p, wide, high) (p)->w = (wide), (p)->h = (high)

/* The blends: what is behind plus the colour, or less the colour. */
enum { BLEND_ADD = 1, BLEND_SUBTRACT = 2 };

/* The field's fade. It is read again at every use. */
extern u8 field_state[];
#define FADE8(at) (*(volatile u8 *)&field_state[(at) - 0x8009ABF4])
#define FADE16(at) (*(volatile s16 *)&field_state[(at) - 0x8009ABF4])
#define FADE_HIDDEN FADE8(0x8009AC2C)               /* 1: the screen is left black */
#define FADE_KIND FADE16(0x8009AC40)
#define FADE_LEVEL FADE16(0x8009AC42)               /* 0 to 256, or the step */
#define FADE_SPEED FADE16(0x8009AC44)               /* or how many steps there are */
#define FADE_RED FADE16(0x8009AC46)
#define FADE_GREEN FADE16(0x8009AC48)
#define FADE_BLUE FADE16(0x8009AC4A)
#define FROM_RED FADE16(0x8009AC4C)
#define FROM_GREEN FADE16(0x8009AC4E)
#define FROM_BLUE FADE16(0x8009AC50)
#define TO_RED FADE16(0x8009AC52)
#define TO_GREEN FADE16(0x8009AC54)
#define TO_BLUE FADE16(0x8009AC56)

extern volatile s16 screen_buffer;
extern volatile s16 blank_picture;
extern volatile s16 moviePlaying;
extern volatile s16 field_fade_mode;
extern volatile s16 field_fade_amount;
extern volatile s16 field_fade_speed;
extern u8 field_map_hidden;
extern u8 loading_fade;
extern u32 fade_lists[];
extern DISPENV display_settings[];
extern FadeCover fade_covers[];

extern s32 DrawSync(s32 mode);
extern void MoveImage(RECT *area, s32 x, s32 y);
extern void ClearOTagR(u32 *ot, s32 n);
extern void SetDrawMode(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, RECT *tw);
extern s32 GetTPage(s32 tp, s32 abr, s32 x, s32 y);
extern void SetSemiTrans(void *p, s32 on);
extern void SetShadeTex(void *p, s32 on);
extern void SetTile(TILE *p);

/*
 * @routine main 80012840 FadeSetBlend
 * WHAT IT DOES: Sets how the fade's colour is blended with the picture.
 * HOW: Writes the blend into the drawing mode that stands in front of each picture's tiles.
 * Entry: 1 to add the colour, 2 to take it away. Exit: fade_covers.
 */
void FadeSetBlend(s32 blend)
{
    u16 tpage = GetTPage(0, blend, 0, 0);

    SetDrawMode(&fade_covers[0].mode, 0, 0, tpage, 0);
    SetDrawMode(&fade_covers[1].mode, 0, 0, tpage, 0);
}

/*
 * @routine main 800128B8 FadeInit
 * WHAT IT DOES: Sets up the tiles of the fade.
 * HOW: Two tiles for each of the two pictures, 160 by 224, black, side by side.
 * Entry: nothing. Exit: fade_covers.
 */
void FadeInit(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            SetTile(&fade_covers[i].half[j]);
            SetSemiTrans(&fade_covers[i].half[j], 1);
            SetShadeTex(&fade_covers[i].half[j], 1);
            SET_RGB(&fade_covers[i].half[j], 0, 0, 0);
            SET_SIZE(&fade_covers[i].half[j], 160, 224);
        }
    }
    fade_covers[0].half[0].x0 = 0;
    fade_covers[0].half[0].y0 = 0;
    fade_covers[0].half[1].x0 = 160;
    fade_covers[0].half[1].y0 = 0;
    fade_covers[1].half[0].x0 = 0;
    fade_covers[1].half[0].y0 = 0;
    fade_covers[1].half[1].x0 = 160;
    fade_covers[1].half[1].y0 = 0;
}

/*
 * @routine main 800129D0 ScreenCopyToOther
 * WHAT IT DOES: Copies the picture that is shown to the place of the other one.
 * HOW: Moves it inside the picture memory and waits until that is done.
 * Entry: screen_buffer says which is shown. Exit: nothing.
 */
void ScreenCopyToOther(void)
{
    MoveImage(&display_settings[screen_buffer].disp, display_settings[(screen_buffer + 1) & 1].disp.x,
                  display_settings[(screen_buffer + 1) & 1].disp.y);
    while (DrawSync(1) != 0) {
    }
}

/*
 * @routine main 80012A8C FadeDrawGrey
 * WHAT IT DOES: Lays one grey over the picture.
 * HOW: Empties the picture's list, colours its two tiles and links them behind the drawing mode.
 * Entry: the grey. Exit: the list at fade_lists.
 */
void FadeDrawGrey(u8 grey)
{
    ClearOTagR(&fade_lists[screen_buffer], 1);
    SET_RGB(&fade_covers[screen_buffer].half[0], grey, grey, grey);
    SET_RGB(&fade_covers[screen_buffer].half[1], grey, grey, grey);
    addPrim(&fade_lists[screen_buffer], &fade_covers[screen_buffer].half[0]);
    addPrim(&fade_lists[screen_buffer], &fade_covers[screen_buffer].half[1]);
    addPrim(&fade_lists[screen_buffer], &fade_covers[screen_buffer].mode);
}

/*
 * @routine main 80012DB0 FadeDrawAtLevel
 * WHAT IT DOES: Lays a colour over the picture, as strong as the fade has got.
 * HOW: Each part of the colour is taken times the level by 256. Then as the routine before it.
 * Entry: red, green, blue. Exit: the list at fade_lists.
 */
void FadeDrawAtLevel(s16 r, s16 g, s16 b)
{
    ClearOTagR(&fade_lists[screen_buffer], 1);
    SET_RGB(&fade_covers[screen_buffer].half[0], FADE_LEVEL * r / 256, FADE_LEVEL * g / 256, FADE_LEVEL * b / 256);
    SET_RGB(&fade_covers[screen_buffer].half[1], FADE_LEVEL * r / 256, FADE_LEVEL * g / 256, FADE_LEVEL * b / 256);
    addPrim(&fade_lists[screen_buffer], &fade_covers[screen_buffer].half[0]);
    addPrim(&fade_lists[screen_buffer], &fade_covers[screen_buffer].half[1]);
    addPrim(&fade_lists[screen_buffer], &fade_covers[screen_buffer].mode);
}

/*
 * @routine main 800131B8 FadeDrawColour
 * WHAT IT DOES: Lays a colour over the picture as it is.
 * HOW: Empties the picture's list, colours its two tiles and links them behind the drawing mode.
 * Entry: red, green, blue. Exit: the list at fade_lists.
 */
void FadeDrawColour(s16 r, s16 g, s16 b)
{
    ClearOTagR(&fade_lists[screen_buffer], 1);
    SET_RGB(&fade_covers[screen_buffer].half[0], r, g, b);
    SET_RGB(&fade_covers[screen_buffer].half[1], r, g, b);
    addPrim(&fade_lists[screen_buffer], &fade_covers[screen_buffer].half[0]);
    addPrim(&fade_lists[screen_buffer], &fade_covers[screen_buffer].half[1]);
    addPrim(&fade_lists[screen_buffer], &fade_covers[screen_buffer].mode);
}

/*
 * @routine main 800134F4 LowerFadeAmount
 * WHAT IT DOES: Moves a fade towards the clear picture.
 * HOW: Takes the speed off the level. At 0, or when moviePlaying is 1, the fade is over.
 * Entry: the fade. Exit: the level; the kind is 0 at the end.
 */
void LowerFadeAmount(void)
{
    field_fade_amount -= field_fade_speed;
    field_map_hidden = 0;
    if (field_fade_amount <= 0 || moviePlaying == 1) {
        field_fade_mode = 0;
        field_fade_amount = 0;
    }
}

/*
 * @routine main 80013564 RaiseFadeAmount
 * WHAT IT DOES: Moves a fade towards the full colour.
 * HOW: Adds the speed to the level and stops at 255.
 * Entry: the fade. Exit: the level.
 */
void RaiseFadeAmount(void)
{
    FADE_HIDDEN = 0;
    FADE_LEVEL += FADE_SPEED;
    if (FADE_LEVEL >= 256) {
        FADE_LEVEL = 255;
    }
}

/*
 * @routine main 800135C0 GetFadeStepValue
 * WHAT IT DOES: Finds a value on the way from one to another.
 * HOW: The distance times the step by the number of steps, added to the first.
 * Entry: the first and the last value, the step, how many steps. Exit: the value.
 */
s16 GetFadeStepValue(s16 from, s16 to, s16 step, s16 steps)
{
    s16 distance = to - from;

    from += distance * step / steps;
    return from;
}

/*
 * @routine main 80013624 FadeStepColour
 * WHAT IT DOES: Moves a fade from one colour to another on by one step.
 * HOW: Each part of the colour goes from its start to its goal by the count of steps. At the end the
 *      goal becomes the start, so the colour stays.
 * Entry: the fade. Exit: the colour now, and the tiles in the list.
 */
void FadeStepColour(void)
{
    FADE_HIDDEN = 0;
    FADE_LEVEL++;
    if (FADE_LEVEL >= FADE_SPEED) {
        FROM_RED = TO_RED;
        FROM_GREEN = TO_GREEN;
        FROM_BLUE = TO_BLUE;
        FADE_LEVEL = FADE_SPEED;
    }
    FADE_RED = GetFadeStepValue(FROM_RED, TO_RED, FADE_LEVEL, FADE_SPEED);
    FADE_GREEN = GetFadeStepValue(FROM_GREEN, TO_GREEN, FADE_LEVEL, FADE_SPEED);
    FADE_BLUE = GetFadeStepValue(FROM_BLUE, TO_BLUE, FADE_LEVEL, FADE_SPEED);
    FadeDrawColour(FADE_RED, FADE_GREEN, FADE_BLUE);
}

/*
 * @routine main 80013800 LoadingFadeStep
 * WHAT IT DOES: Goes on darkening the screen while the next program is loaded.
 * HOW: Takes a grey away from the picture at each blank: 16 up to step 34, or 32 up to step 18. At the
 *      last step nothing is left to draw and it turns itself off.
 * Entry: loading_fade is 3 for the slow one. Exit: the tiles in the list.
 */
void LoadingFadeStep(void)
{
    if (loading_fade == 3) {
        FADE_LEVEL++;
        if (FADE_LEVEL == 34) {
            FADE_KIND = 0;
            blank_picture = 0;
            loading_fade = 0;
        }
        FadeSetBlend(BLEND_SUBTRACT);
        FadeDrawGrey(16);
    } else {
        FADE_LEVEL++;
        if (FADE_LEVEL == 18) {
            FADE_KIND = 0;
            blank_picture = 0;
            loading_fade = 0;
        }
        FadeSetBlend(BLEND_SUBTRACT);
        FadeDrawGrey(32);
    }
}

/*
 * @routine main 800138EC UpdateFieldFade
 * WHAT IT DOES: Draws one step of the field's fade.
 * HOW: The kind says which: 0 none, 1, 2, 7 and 8 take a colour away, 5, 6, 9 and 10 add one. Of these 1, 2, 5
 *      and 6 are as strong as the level, and 1, 5, 7 and 9 grow weaker, the others stronger. 3 and 13 darken
 *      the picture at two speeds. 4 leaves it black. 11 and 12 go from one colour to another.
 * Entry: the fade. Exit: the tiles in the list.
 */
void UpdateFieldFade(void)
{
    switch (FADE_KIND) {
    case 0:
        FADE_HIDDEN = 0;
        FROM_RED = 0;
        FROM_GREEN = 0;
        FROM_BLUE = 0;
        break;
    case 1:
        FadeSetBlend(BLEND_SUBTRACT);
        LowerFadeAmount();
        FadeDrawAtLevel(256 - FADE_RED, 256 - FADE_GREEN, 256 - FADE_BLUE);
        break;
    case 2:
        FadeSetBlend(BLEND_SUBTRACT);
        RaiseFadeAmount();
        FadeDrawAtLevel(256 - FADE_RED, 256 - FADE_GREEN, 256 - FADE_BLUE);
        break;
    case 7:
        FadeSetBlend(BLEND_SUBTRACT);
        LowerFadeAmount();
        FadeDrawColour(256 - FADE_RED, 256 - FADE_GREEN, 256 - FADE_BLUE);
        break;
    case 8:
        FadeSetBlend(BLEND_SUBTRACT);
        RaiseFadeAmount();
        FadeDrawColour(256 - FADE_RED, 256 - FADE_GREEN, 256 - FADE_BLUE);
        break;
    case 3:
        FADE_LEVEL++;
        if (FADE_LEVEL == 34) {
            FADE_KIND = 0;
            blank_picture = 0;
        } else {
            FadeSetBlend(BLEND_SUBTRACT);
            FadeDrawGrey(16);
        }
        break;
    case 13:
        FADE_LEVEL++;
        if (FADE_LEVEL == 18) {
            FADE_KIND = 0;
            blank_picture = 0;
        } else {
            FadeSetBlend(BLEND_SUBTRACT);
            FadeDrawGrey(32);
        }
        break;
    case 4:
        FADE_HIDDEN = 1;
        break;
    case 5:
        FadeSetBlend(BLEND_ADD);
        LowerFadeAmount();
        FadeDrawAtLevel(FADE_RED, FADE_GREEN, FADE_BLUE);
        break;
    case 6:
        FADE_HIDDEN = 0;
        FadeSetBlend(BLEND_ADD);
        RaiseFadeAmount();
        FadeDrawAtLevel(FADE_RED, FADE_GREEN, FADE_BLUE);
        break;
    case 9:
        FadeSetBlend(BLEND_ADD);
        LowerFadeAmount();
        FadeDrawColour(FADE_RED, FADE_GREEN, FADE_BLUE);
        break;
    case 10:
        FADE_HIDDEN = 0;
        FadeSetBlend(BLEND_ADD);
        RaiseFadeAmount();
        FadeDrawColour(FADE_RED, FADE_GREEN, FADE_BLUE);
        break;
    case 11:
        FadeSetBlend(BLEND_ADD);
        FadeStepColour();
        break;
    case 12:
        FadeSetBlend(BLEND_SUBTRACT);
        FadeStepColour();
        break;
    }
}
