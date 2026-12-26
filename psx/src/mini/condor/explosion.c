/* The explosion of a shot on the map. */
#include "fort_play.h"

#define EXPLOSION_STEPS 12
#define FREE_EXPLOSION 255

/*
 * @routine condor 800AF5A8 DrawFortExplosion
 * WHAT IT DOES: Moves one explosion on, draws it, and hits the enemies in it.
 * HOW: A table gives for each of the first steps the way it is blended, the frames it stays and its picture. Blending 0 is
 *      none, 1 adds the picture and 4 adds a quarter of it. The steps after that draw nothing and only count. In
 *      step 12 all enemies in a field of 64 by 32 are hit, by a unit that is made for that alone.
 * Entry: its packet and the explosion. Exit: frame is 255 when it is over.
 */
void DrawFortExplosion(POLY_FT4 *poly, FortExplosion *explosion)
{
    FortUnit blast;
    s16 steps[EXPLOSION_STEPS * 3] = {
        4, 1, 0,  1, 1, 0,  0, 1, 0,  0, 2, 1,  0, 2, 2,  0, 2, 3,
        0, 4, 4,  0, 6, 5,  0, 6, 6,  1, 6, 7,  4, 6, 7,  4, 1, 7
    };
    FortUnit *unit;
    s16 blend;

    if (explosion->frame >= 64) {
        explosion->frame = FREE_EXPLOSION;
        explosion->frameTime = 0;
    } else if (explosion->frame <= 10) {
        if (!explosion->frameTime) {
            explosion->frame++;
            explosion->frameTime = steps[explosion->frame * 3 + 1] - 1;
            explosion->picture = steps[explosion->frame * 3 + 2];
            poly->clut = GetClut(832, 241);
        } else {
            explosion->frameTime--;
        }
        blend = steps[explosion->frame * 3];
        if (!blend) {
            SetSemiTrans(poly, 0);
        }
        if (blend == 1) {
            SetSemiTrans(poly, 1);
            poly->tpage = GetTPage(0, 1, 832, 0);
        }
        if (blend == 4) {
            SetSemiTrans(poly, 1);
            poly->tpage = GetTPage(0, 3, 832, 0);
        }
        poly->u0 = (explosion->picture & 3) * 64;
        poly->v0 = (explosion->picture & 4) * 8;
        poly->u1 = (explosion->picture & 3) * 64 + 63;
        poly->v1 = (explosion->picture & 4) * 8;
        poly->u2 = (explosion->picture & 3) * 64;
        poly->v2 = (explosion->picture & 4) * 8 + 31;
        poly->u3 = (explosion->picture & 3) * 64 + 63;
        poly->v3 = (explosion->picture & 4) * 8 + 31;
        poly->x0 = explosion->x + 128;
        poly->y0 = explosion->y + 104;
        poly->x1 = explosion->x + 192;
        poly->y1 = explosion->y + 104;
        poly->x2 = explosion->x + 128;
        poly->y2 = explosion->y + 136;
        poly->x3 = explosion->x + 192;
        poly->y3 = explosion->y + 136;
        AddPrim(&fort_current_buffer->ot[0], poly);
    } else {
        explosion->frame++;
    }
    if (explosion->frame == 12) {
        unit = &blast;
        unit->x = explosion->x + 256;
        unit->y = explosion->y + 528;
        unit->z = explosion->z;
        unit->width = 64;
        unit->height = 32;
        unit->attack = explosion->attack;
        unit->attackKind = explosion->attackKind;
        HitFortEnemies(unit);
    }
}
