/* The swirl in front of a battle: the last picture turns, grows and goes dark while the battle's
 * program is read from the disc. */
#include "ff7.h"

#define COLUMNS 10                      /* the picture is cut into 10 by 7 pieces */
#define ROWS 7
#define BRIGHT 128
#define STRIPS 4                        /* the picture is copied in strips of 74 lines */
#define STRIP_HEIGHT 74
#define STRIP_WORDS (320 * STRIP_HEIGHT / 2)
#define DRAWN_BY_BLANK 3                /* blank_picture: the blank of the screen draws the swirl */

/* One of the two lists: its start and the pieces of the picture. */
typedef struct {
    /* 0x000 */ u32 ot;
    /* 0x004 */ POLY_FT4 piece[COLUMNS][ROWS];
} SwirlList;                                        /* 0xAF4 bytes */

typedef struct {
    /* 0x0000 */ SwirlList list[2];
    /* 0x15E8 */ SwirlList *current;
    /* 0x15EC */ SVECTOR corner[COLUMNS + 1][ROWS + 1];
    /* 0x18AC */ DVECTOR onScreen[COLUMNS + 1][ROWS + 1];
    /* 0x1A0C */ SVECTOR turn;
    /* 0x1A14 */ VECTOR size;
    /* 0x1A24 */ DRAWENV draw;
    /* 0x1A80 */ DISPENV shown;
    /* 0x1A94 */ s32 frame;
    /* 0x1A98 */ s32 growth;
    /* 0x1A9C */ s32 steps;
    /* 0x1AA0 */ s32 blanks;
    /* 0x1AA4 */ s32 brightness;
} SwirlWork;

/* A colour, a place, four corners, and the part of the picture a piece shows. */
#define SET_RGB(p, red, green, blue) (p)->r0 = (red), (p)->g0 = (green), (p)->b0 = (blue)
#define SET_VECTOR(p, x, y, z) (p)->vx = (x), (p)->vy = (y), (p)->vz = (z)
#define SET_CORNERS(p, a, b, c, d) (p)->x0 = (a).vx, (p)->y0 = (a).vy, (p)->x1 = (b).vx, (p)->y1 = (b).vy, \
    (p)->x2 = (c).vx, (p)->y2 = (c).vy, (p)->x3 = (d).vx, (p)->y3 = (d).vy
#define SET_PICTURE(p, u, v, w, h) (p)->u0 = (u), (p)->v0 = (v), (p)->u1 = (u) + (w), (p)->v1 = (v), \
    (p)->u2 = (u), (p)->v2 = (v) + (h), (p)->u3 = (u) + (w), (p)->v3 = (v) + (h)

#define SWIRL ((SwirlWork *)0x8019C000)

extern RECT swirl_copy_area;
extern MATRIX swirl_matrix;
extern volatile s16 screen_buffer;
extern volatile s16 blank_picture;

extern void CopyWords(void *dest, void *source, s32 bytes);
extern void ScaleMatrix(MATRIX *m, VECTOR *scale);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern void SetGeomOffset(s32 x, s32 y);
extern void SetGeomScreen(s32 h);
extern s32 RotTransPers(SVECTOR *v, DVECTOR *xy, s32 *p, s32 *flag);
extern void RotMatrix(SVECTOR *r, MATRIX *m);
extern s32 VSync(s32 mode);
extern void SetDefDrawEnv(DRAWENV *env, s32 x, s32 y, s32 w, s32 h);
extern void SetDefDispEnv(DISPENV *env, s32 x, s32 y, s32 w, s32 h);
extern s32 DrawSync(s32 mode);
extern void LoadImage(RECT *area, u32 *pixels);
extern void StoreImage(RECT *area, u32 *pixels);
extern void MoveImage(RECT *area, s32 x, s32 y);
extern void ClearOTag(u32 *ot, s32 n);
extern void DrawOTag(u32 *ot);
extern void PutDrawEnv(DRAWENV *env);
extern void PutDispEnv(DISPENV *env);
extern void GetDispEnv(DISPENV *env);
extern s32 GetTPage(s32 tp, s32 abr, s32 x, s32 y);
extern void AddPrim(u32 *ot, void *p);
extern void SetSemiTrans(void *p, s32 on);
extern void SetShadeTex(void *p, s32 on);
extern void SetPolyFT4(POLY_FT4 *p);

/*
 * @routine main 80013C9C SwirlStep
 * WHAT IT DOES: Works out the next picture of the swirl.
 * HOW: Shows the picture drawn last. For 47 steps the pieces are laid over the old picture, each fifth
 *      time brighter. After that they grow darker, and at step 79 the swirl turns itself off. The
 *      corners are turned 3 further and made larger by an amount that grows, and the new places are
 *      written into the pieces.
 * Entry: the swirl's memory at 8019C000. Exit: the list to draw is its current one.
 */
void SwirlStep(void)
{
    CVECTOR colour;
    s32 p;
    s32 flag;
    s32 x;
    s32 y;
    s32 growth;
    SwirlList *list;

    MoveImage(&swirl_copy_area, 0, 8);
    SWIRL->frame++;
    list = &SWIRL->list[SWIRL->frame & 1];
    SWIRL->current = list;
    if (SWIRL->steps++ >= 47) {
        if (SWIRL->brightness != 0) {
            SWIRL->brightness--;
        }
        colour.cd = SWIRL->list[SWIRL->frame & 1].piece[0][0].code;
        colour.r = SWIRL->brightness;
        colour.g = SWIRL->brightness;
        colour.b = SWIRL->brightness;
        for (y = 0; y < ROWS; y++) {
            for (x = 0; x < COLUMNS; x++) {
                *(CVECTOR *)&list->piece[x][y].r0 = colour;
            }
        }
        if (SWIRL->steps >= 79) {
            blank_picture = 0;
        }
    } else {
        for (y = 0; y < ROWS; y++) {
            for (x = 0; x < COLUMNS; x++) {
                list->piece[x][y].tpage = GetTPage(2, SWIRL->steps % 5 == 0 ? 3 : 0, (x * 32) & -64, 0);
            }
        }
    }
    RotMatrix(&SWIRL->turn, &swirl_matrix);
    ScaleMatrix(&swirl_matrix, &SWIRL->size);
    SetRotMatrix(&swirl_matrix);
    SetTransMatrix(&swirl_matrix);
    growth = SWIRL->growth;
    SWIRL->turn.vz -= 3;
    SWIRL->growth += 10;
    SWIRL->size.vx += growth >> 4;
    SWIRL->size.vy += growth >> 4;
    for (y = 0; y < ROWS + 1; y++) {
        for (x = 0; x < COLUMNS + 1; x++) {
            RotTransPers(&SWIRL->corner[x][y], &SWIRL->onScreen[x][y], &p, &flag);
        }
    }
    ClearOTag(&list->ot, 1);
    for (y = 0; y < ROWS; y++) {
        for (x = 0; x < COLUMNS; x++) {
            SET_CORNERS(&list->piece[x][y], SWIRL->onScreen[x][y], SWIRL->onScreen[x + 1][y],
                        SWIRL->onScreen[x][y + 1], SWIRL->onScreen[x + 1][y + 1]);
            AddPrim(&list->ot, &list->piece[x][y]);
        }
    }
}

/*
 * @routine main 800140A4 SwirlDraw
 * WHAT IT DOES: Goes on with the swirl. The blank of the screen calls it.
 * HOW: At each second blank it draws the list that is ready and works out the next one.
 * Entry: nothing. Exit: nothing.
 */
void SwirlDraw(void)
{
    if ((++SWIRL->blanks & 1) == 0) {
        DrawOTag(&SWIRL->current->ot);
        SwirlStep();
    }
}

/*
 * @routine main 800140F4 SwirlStart
 * WHAT IT DOES: Starts the swirl.
 * HOW: Sets the screen to one picture, with the drawing going straight to the other. Copies the old
 *      picture strip by strip with the bit set that lets it be blended. Then it sets up the corners,
 *      the pieces and the numbers of the turn, and leaves the rest to the blank of the screen.
 * Entry: screen_buffer says which picture is shown. Exit: blank_picture is 3.
 */
void SwirlStart(void)
{
    RECT area;
    RECT previous;
    s32 i;
    s32 j;
    s32 top;
    u32 *last;
    u32 *pixels;
    SwirlList *list;

    blank_picture = 0;
    VSync(0);
    GetDispEnv(&SWIRL->shown);
    top = SWIRL->shown.screen.y >= 17 ? 24 : 0;
    SetDefDispEnv(&SWIRL->shown, 0, 232, 320, 240);
    SetDefDrawEnv(&SWIRL->draw, 0, 240, 320, 224);
    SWIRL->shown.screen.y = top;
    SWIRL->shown.isrgb24 = 0;
    SWIRL->draw.dtd = 0;
    SWIRL->draw.dfe = 1;
    SWIRL->draw.isbg = 0;
    SWIRL->draw.tpage = 0;
    PutDispEnv(&SWIRL->shown);
    PutDrawEnv(&SWIRL->draw);
    SetGeomOffset(159, 119);
    SetGeomScreen(480);
    SWIRL->blanks = 0;
    if (screen_buffer == 0) {
        area.x = 0;
        area.y = 8;
        area.w = 320;
        area.h = 224;
        MoveImage(&area, 0, 240);
    }
    for (i = 0; i < STRIPS; i++) {
        previous = area;
        last = pixels;
        area.x = 0;
        area.y = 240 + i * STRIP_HEIGHT;
        area.w = 320;
        area.h = STRIP_HEIGHT;
        pixels = (i & 1) ? (u32 *)0x801B0000 : (u32 *)0x801B8000;
        DrawSync(0);
        if (i > 0) {
            for (j = 0; j < STRIP_WORDS; j++) {
                last[j] |= 0x80008000;
            }
            LoadImage(&previous, last);
        }
        if (i < STRIPS - 1) {
            StoreImage(&area, pixels);
        }
    }
    SWIRL->size.vx = 2080;
    SWIRL->size.vy = 2080;
    SWIRL->size.vz = 4096;
    SWIRL->growth = 4;
    SWIRL->turn.vx = 0;
    SWIRL->turn.vy = 0;
    SWIRL->turn.vz = 0;
    SWIRL->steps = 0;
    SWIRL->brightness = BRIGHT;
    for (j = 0; j < ROWS + 1; j++) {
        for (i = 0; i < COLUMNS + 1; i++) {
            SET_VECTOR(&SWIRL->corner[i][j], i * 32 - 160, j * 32 - 112, 0);
        }
    }
    list = &SWIRL->list[0];
    for (j = 0; j < ROWS; j++) {
        for (i = 0; i < COLUMNS; i++) {
            SetPolyFT4(&list->piece[i][j]);
            SetSemiTrans(&list->piece[i][j], 1);
            SetShadeTex(&list->piece[i][j], 0);
            SET_RGB(&list->piece[i][j], BRIGHT, BRIGHT, BRIGHT);
            SET_PICTURE(&list->piece[i][j], (i * 32) & 0x3F, j * 32 + 8, 31, 31);
        }
    }
    CopyWords(&SWIRL->list[1], &SWIRL->list[0], sizeof(SwirlList));
    SwirlStep();
    blank_picture = DRAWN_BY_BLANK;
}
