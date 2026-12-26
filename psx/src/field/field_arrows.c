/* The hands and arrows that show where a field can be left. */
#include "ff7.h"
#include "field_models.h"

extern FieldState field_state;
extern FieldLines *field_lines;
extern u8 pointerSetting;
extern u16 arrow_frame;

void SetSprt16(SPRT_16 *sprite);                /* SetSprt16 */
void SetShadeTex(void *primitive, s32 on);        /* SetShadeTex */
void SetSemiTrans(void *primitive, s32 on);        /* SetSemiTrans */
u16 GetClut(s32 x, s32 y);                    /* GetClut */
u16 GetTPage(s32 depth, s32 blend, s32 x, s32 y);              /* GetTPage */
void SetDrawMode(DR_MODE *mode, s32 dfe, s32 dtd, s32 tpage, RECT *window);      /* SetDrawMode */
void PushMatrix(void);                           /* PushMatrix */
void PopMatrix(void);                           /* PopMatrix */
void SetRotMatrix(MATRIX *m);                      /* SetRotMatrix */
void SetTransMatrix(MATRIX *m);                      /* SetTransMatrix */
s32 RotTransPers(SVECTOR *v, void *xy, s32 *p, s32 *flag);         /* RotTransPers */

/*
 * @routine field 800ABF0C ArrowSpritesInit
 * WHAT IT DOES: Makes the 24 sprites of the arrows ready in one buffer.
 * HOW: All are 16 by 16, solid and of even light, and share a palette; one drawing mode serves them.
 * Entry: the first sprite, the drawing mode. Exit: nothing.
 */
void ArrowSpritesInit(SPRT_16 *sprite, DR_MODE *mode)
{
    s16 i;

    for (i = 0; i < 24; i++, sprite++) {
        SetSprt16(sprite);
        SetShadeTex(sprite, 1);
        SetSemiTrans(sprite, 0);
        sprite->r0 = 128;
        sprite->g0 = 128;
        sprite->b0 = 128;
        sprite->clut = GetClut(256, 489);
    }
    SetDrawMode(mode, 0, 1, GetTPage(0, 0, 960, 256), 0);
}

/*
 * @routine field 800ABFE8 ArrowsDraw
 * WHAT IT DOES: Draws the arrows over the gateways and over the places the field marks itself.
 * HOW: Projects the middle of a gateway, or the marked place, and puts a sprite there; its picture is one of four and
 *      changes every four calls. They show while the setting is 1 and the player can move, or always when it is 2.
 * Entry: the buffer, the view's matrix, the gateways. Exit: nothing.
 */
void ArrowsDraw(FieldBuffer *buffer, MATRIX *view, Gateway *gateways)
{
    SVECTOR place;
    s32 depth, flag;
    s16 i;

    if ((pointerSetting == 1 && field_state.player_locked == 0) || pointerSetting == 2) {
        PushMatrix();
        SetRotMatrix(view);
        SetTransMatrix(view);
        for (i = 0; i < 12; i++) {
            if (field_lines->gateway_arrows[i] == 1) {
                place.vx = (gateways[i].ax + gateways[i].bx) / 2;
                place.vy = (gateways[i].ay + gateways[i].by) / 2;
                place.vz = (gateways[i].az + gateways[i].bz) / 2;
                if (place.vx != 0 || place.vy != 0) {
                    RotTransPers(&place, &place, &depth, &flag);
                    (buffer->gateway_sprites + i)->u0 = (arrow_frame >> 2 & 3) * 16 + 48;
                    (buffer->gateway_sprites + i)->v0 = 208;
                    buffer->gateway_sprites[i].x0 = place.vx - 7;
                    buffer->gateway_sprites[i].y0 = place.vy - 8;
                    addPrim(buffer->ot, &buffer->gateway_sprites[i]);
                }
            }
        }
        for (i = 0; i < 12; i++) {
            if (field_lines->arrows[i].kind != 0) {
                place.vx = field_lines->arrows[i].x;
                place.vy = field_lines->arrows[i].y;
                place.vz = field_lines->arrows[i].z;
                RotTransPers(&place, &place, &depth, &flag);
                (buffer->arrow_sprites + i)->u0 = (arrow_frame >> 2 & 3) * 16 + 48;
                (buffer->arrow_sprites + i)->v0 = 208;
                buffer->gateway_sprites[i + 12].x0 = place.vx - 7;
                buffer->gateway_sprites[i + 12].y0 = place.vy - 8;
                if (field_lines->arrows[i].kind == 2) {
                    buffer->gateway_sprites[i + 12].clut = GetClut(256, 488);
                }
                addPrim(buffer->ot, &buffer->arrow_sprites[i]);
            }
        }
        PopMatrix();
        addPrim(buffer->ot, &buffer->arrow_mode);
        arrow_frame++;
    }
}
