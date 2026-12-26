/* The packets of the battle's picture: all that stays the same from frame to frame is set here once. */
#include "fort_battle.h"

#define MAP_ROWS 14
#define MAP_COLUMNS 21
#define MODEL_FACES 52
#define SHADED_MODELS 3
#define PANEL_SPRITES 300

extern s32 SetSprt16();
extern s32 SetPolyG3();
extern s32 SetPolyGT3();
extern s32 SetPolyF3();
extern s32 SetPolyF4();
extern s32 SetPolyFT4();
extern s32 SetLineF2();
extern s32 SetShadeTex();

/*
 * @routine condor 800B18E0 SetupFortPackets
 * WHAT IT DOES: Sets up the packets of one of the two buffers.
 * HOW: The map, the models of all units, the shaded models, the sprites of the panels, the explosions, the back of the
 *      ring, the shade behind the list, the line the player cannot cross and the four marks on the ground, in this
 *      order. It also takes all units, explosions and damage numbers away.
 * Entry: the buffer, a texture page and a palette that are not used, and which half of the models belongs to it.
 * Exit: nothing.
 */
void SetupFortPackets(FortBuffer *buffer, u16 page, u16 palette, s16 half)
{
    s32 row;
    s32 column;
    SPRT_16 *sprite;
    FortFace *faces;
    FortShadedFace *shadedFaces;
    POLY_G3 *face;
    POLY_GT3 *shaded;
    POLY_FT4 *poly;
    POLY_F4 *back;
    FortShade *shade;
    FortUnit *unit;
    FortExplosion *explosion;

    fort_view_x = 96;
    fort_view_y = 0;
    fort_brightness = 0;
    SetDrawMode(&buffer->tileModes[0], 0, 0, (u16)GetTPage(1, 0, 320, 0), 0);
    SetDrawMode(&buffer->tileModes[1], 0, 0, (u16)GetTPage(1, 0, 448, 0), 0);
    SetDrawMode(&buffer->tileModes[2], 0, 0, (u16)GetTPage(1, 0, 320, 256), 0);
    SetDrawMode(&buffer->tileModes[3], 0, 0, (u16)GetTPage(1, 0, 448, 256), 0);
    SetDrawMode(&buffer->tileModes[4], 0, 0, (u16)GetTPage(1, 0, 576, 0), 0);
    SetDrawMode(&buffer->tileModes[5], 0, 0, (u16)GetTPage(1, 0, 704, 0), 0);
    SetDrawMode(&buffer->tileModes[6], 0, 0, (u16)GetTPage(1, 0, 576, 256), 0);
    SetDrawMode(&buffer->tileModes[7], 0, 0, (u16)GetTPage(1, 0, 704, 256), 0);
    sprite = buffer->tiles;
    for (row = 0; row < MAP_ROWS; row++) {
        for (column = 0; column < MAP_COLUMNS; column++) {
            SetSprt16(sprite);
            SetSemiTrans(sprite, 0);
            sprite->clut = GetClut(0, 496);
            sprite->u0 = 0;
            sprite->v0 = 0;
            sprite->r0 = 0;
            sprite->g0 = 0;
            sprite->b0 = 0;
            sprite++;
        }
    }
    unit = fort_units;
    for (row = 0; row < UNIT_SLOTS; row++) {
        faces = fort_models[row].faces;
        for (column = 0; column < MODEL_FACES; column++) {
            face = &faces->polys[half];
            SetPolyG3(face);
            SetSemiTrans(face, 0);
            faces++;
        }
        unit->flags = 0;
        unit++;
    }
    for (row = 0; row < SHADED_MODELS; row++) {
        shadedFaces = (&fort_fading_model)[row].faces;
        for (column = 0; column < MODEL_FACES; column++) {
            shaded = &shadedFaces->polys[half];
            SetPolyGT3(shaded);
            SetSemiTrans(shaded, 1);
            shaded->u0 = shaded->u1 = shaded->u2 = 32;
            shaded->v0 = shaded->v1 = shaded->v2 = 16;
            shaded->tpage = GetTPage(0, 1, 832, 0);
            shaded->clut = GetClut(832, 241);
            shadedFaces++;
        }
    }
    sprite = buffer->sprites;
    for (column = 0; column < PANEL_SPRITES; column++) {
        SetSprt16(sprite);
        SetShadeTex(sprite, 1);
        sprite->r0 = 255;
        sprite->g0 = 255;
        sprite->b0 = 255;
        sprite++;
    }
    poly = buffer->explosions;
    explosion = fort_explosions;
    for (column = 0; column < 8; column++) {
        explosion->frame = 255;
        explosion->frameTime = 0;
        SetPolyFT4(poly);
        SetShadeTex(poly, 0);
        SetSemiTrans(poly, 0);
        poly->r0 = 128;
        poly->g0 = 128;
        poly->b0 = 128;
        poly->tpage = GetTPage(0, 0, 832, 0);
        poly->clut = GetClut(832, 241);
        poly->u0 = 0;
        poly->v0 = 0;
        poly->u1 = 63;
        poly->v1 = 0;
        poly->u2 = 0;
        poly->v2 = 32;
        poly->u3 = 63;
        poly->v3 = 32;
        poly++;
        explosion++;
    }
    poly = &buffer->ringBack;
    SetPolyFT4(poly);
    SetShadeTex(poly, 0);
    SetSemiTrans(poly, 1);
    poly->r0 = 128;
    poly->g0 = 128;
    poly->b0 = 128;
    poly->tpage = GetTPage(0, 0, 896, 0);
    poly->clut = GetClut(896, 242);
    poly->u0 = 0;
    poly->v0 = 48;
    poly->u1 = 95;
    poly->v1 = 48;
    poly->u2 = 0;
    poly->v2 = 112;
    poly->u3 = 95;
    poly->v3 = 112;
    shade = &buffer->shade;
    back = &shade->polys[half];
    SetPolyF4(back);
    SetShadeTex(back, 0);
    SetSemiTrans(back, 1);
    back->r0 = 64;
    back->g0 = 64;
    back->b0 = 64;
    buffer->shadeCorners[0].vx = -32;
    buffer->shadeCorners[0].vy = -8;
    buffer->shadeCorners[0].vz = fort_camera_distance;
    buffer->shadeCorners[1].vx = 32;
    buffer->shadeCorners[1].vy = -8;
    buffer->shadeCorners[1].vz = fort_camera_distance;
    buffer->shadeCorners[2].vx = -32;
    buffer->shadeCorners[2].vy = 8;
    buffer->shadeCorners[2].vz = fort_camera_distance;
    buffer->shadeCorners[3].vx = 32;
    buffer->shadeCorners[3].vy = 8;
    buffer->shadeCorners[3].vz = fort_camera_distance;
    SetDrawMode(&shade->mode, 0, 0, (u16)GetTPage(0, 2, 848, 16), 0);
    for (column = DAMAGE_NUMBERS - 1; column >= 0; column--) {
        damage_numbers[column].frame = 0;
    }
    SetLineF2(&buffer->limitLine);
    SetShadeTex(&buffer->limitLine, 0);
    SetSemiTrans(&buffer->limitLine, 1);
    buffer->limitLine.r0 = 0;
    buffer->limitLine.g0 = 0;
    buffer->limitLine.b0 = 0;
    buffer->limitLine.x0 = 0;
    buffer->limitLine.x1 = 512;
    buffer->limitLine.y0 = buffer->limitLine.y1 = 512;
    for (column = 0; column < 4; column++) {
        SetPolyF3(&buffer->marks[column]);
        SetShadeTex(&buffer->marks[column], 0);
        SetSemiTrans(&buffer->marks[column], 1);
        switch (column) {
        case 0:
            buffer->marks[0].r0 = 192;
            buffer->marks[0].g0 = 192;
            buffer->marks[0].b0 = 192;
            break;
        case 1:
            buffer->marks[1].r0 = 96;
            buffer->marks[1].g0 = 16;
            buffer->marks[1].b0 = 16;
            break;
        case 2:
            buffer->marks[2].r0 = 16;
            buffer->marks[2].g0 = 96;
            buffer->marks[2].b0 = 16;
            break;
        case 3:
            buffer->marks[3].r0 = 16;
            buffer->marks[3].g0 = 96;
            buffer->marks[3].b0 = 96;
            break;
        }
    }
}
