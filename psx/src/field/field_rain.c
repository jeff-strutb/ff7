/* The rain of a field: 64 lines around the player. */
#include "ff7.h"
#include "field_models.h"

typedef struct {
    s16 top_x, top_y, top_z, unk06;
    s16 end_x, end_y, end_z, unk0E;
    s16 life;               /* 0x10 */
    s16 seed;               /* 0x12 */
    s16 height;             /* 0x14 */
    s16 on;                 /* 0x16 */
} RainDrop;

extern RainDrop rain_drops[];
extern u8 rain_level;
extern u8 rainSetting;
extern u8 random_numbers[];
extern FieldModel field_models[];
extern s16 player_model;

void SetLineF2(LINE_F2 *line);                  /* SetLineF2 */
void SetSemiTrans(void *primitive, s32 on);        /* SetSemiTrans */
void AddPrim(void *ot, void *primitive);      /* AddPrim */
u16 GetTPage(s32 depth, s32 blend, s32 x, s32 y);              /* GetTPage */
void SetDrawMode(DR_MODE *mode, s32 dfe, s32 dtd, s32 tpage, RECT *window);      /* SetDrawMode */
void PushMatrix(void);                           /* PushMatrix */
void PopMatrix(void);                           /* PopMatrix */
void SetRotMatrix(MATRIX *m);                      /* SetRotMatrix */
void SetTransMatrix(MATRIX *m);                      /* SetTransMatrix */
s32 RotTransPers(SVECTOR *v, s32 *xy, s32 *p, s32 *flag);          /* RotTransPers */

/*
 * @routine field 800AB4AC RainInit
 * WHAT IT DOES: Makes the rain's drops and lines ready in one buffer.
 * HOW: Every drop starts off, with a life of 0 to 7 so that they do not all fall at once. The lines are dark and
 *      are added to the picture behind them.
 * Entry: the buffer. Exit: nothing.
 */
void RainInit(FieldBuffer *buffer)
{
    s32 i;

    for (i = 0; i < 64; i++) {
        rain_drops[i].on = 0;
        rain_drops[i].seed = i * 4;
        rain_drops[i].life = i % 8;
        SetLineF2(&buffer->rain[i]);
        SetSemiTrans(&buffer->rain[i], 1);
        buffer->rain[i].r0 = 16;
        buffer->rain[i].g0 = 16;
        buffer->rain[i].b0 = 16;
    }
    SetDrawMode(&buffer->rain_mode, 0, 0, GetTPage(0, 1, 0, 0), 0);
}

/*
 * @routine field 800AB5E8 RainDraw
 * WHAT IT DOES: Draws the rain.
 * HOW: Projects both ends of every drop that falls and links its line, then the drawing mode before them all.
 * Entry: the ordering table's entry, the first line, the view's matrix, the drawing mode. Exit: nothing.
 */
void RainDraw(u32 *ot, LINE_F2 *line, MATRIX *view, DR_MODE *mode)
{
    s32 depth, flag;
    s32 i;

    PushMatrix();
    SetRotMatrix(view);
    SetTransMatrix(view);
    for (i = 0; i < 64; i++) {
        if (rain_drops[i].on == 1) {
            RotTransPers((SVECTOR *)&rain_drops[i].top_x, (s32 *)&line->x0, &depth, &flag);
            RotTransPers((SVECTOR *)&rain_drops[i].end_x, (s32 *)&line->x1, &depth, &flag);
            AddPrim(ot, line);
        }
        line++;
    }
    PopMatrix();
    addPrim(ot, mode);
}

/*
 * @routine field 800AB728 RainMove
 * WHAT IT DOES: Lets the rain fall for one picture.
 * HOW: The rain grows or fades by one step a picture, and a quarter of that many drops may fall. A drop that is
 *      done gets a new place around the player from the table of chance numbers and falls for 8 pictures.
 * Entry: nothing. Exit: nothing.
 */
void RainMove(void)
{
    s32 i;
    s32 rise;

    if (!(rainSetting & 0x80)) {
        if (rain_level != 0) {
            rain_level--;
        }
    } else if (rain_level != 255) {
        rain_level++;
    }
    for (i = 0; i < 64; i++) {
        if (rain_drops[i].life == 0) {
            if (i < rain_level >> 2) {
                rain_drops[i].on = 1;
                rain_drops[i].seed++;
                rain_drops[i].life = 7;
                rain_drops[i].end_x = (field_models[player_model].x >> 12) + random_numbers[(u8)rain_drops[i].seed] * 12 - 0x600;
                rain_drops[i].end_y = (field_models[player_model].y >> 12) + random_numbers[(u8)(rain_drops[i].seed * 3)] * 12 - 0x600;
                rain_drops[i].top_x = rain_drops[i].end_x;
                rain_drops[i].top_y = rain_drops[i].end_y;
                rain_drops[i].height = (field_models[player_model].z >> 12) - 0x300;
            } else {
                rain_drops[i].life = 1;
                rain_drops[i].on = 0;
            }
        }
        rain_drops[i].end_z = rain_drops[i].height + (rain_drops[i].life & 7) * 128;
        rise = (rain_drops[i].life & 7) * 128 + 256;
        rain_drops[i].top_z = rain_drops[i].height + rise;
        rain_drops[i].life--;
    }
}
