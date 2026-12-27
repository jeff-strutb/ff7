/* The lens of a battle in a wide window. The original showed a battle in 640 by 332 above its menu, a picture nearly
 * twice as wide as high. A wide window sees more to the sides and, under the menu, more below. Most stages have real
 * ground, walls and sky there. The ones listed here end just outside the original's picture: their floors stop, or a wall
 * is seen from behind. Those are shown nearer, so that the window is filled by what the original showed, from edge to
 * edge, and nothing has to be made up. The middle of the picture stays where it is; the menu lies over the rest.
 * A window of the original's shape shows a battle as large as it was. */
#include "game.h"
#include "gfx.h"
#include "battle_lens.h"

/* found by drawing three battles on every stage in 20 moments each, and marking where nothing was drawn */
static const u8 s_short[] = { 1, 12, 13, 15, 16, 17, 18, 19, 20, 22, 26, 27, 28, 30, 31, 32, 35, 37, 38, 41, 43, 45, 46, 49,
                              51, 52, 53, 63, 64, 68, 69, 71, 72, 73, 75, 83 };
static const float MOST = 1.5f;                  /* nearer than that the menu would lie over the actors */
enum { NEAR_GROUND = 900 };                      /* the camera's height; y goes down */

int BattleLens(int distance)
{
    const float wide = (gfx_view.x1 - gfx_view.x0) / 640;
    const float full = wide < 1 ? 1 : wide > MOST ? MOST : wide;
    float share = 0;
    int i;

    for (i = 0; i < (int)sizeof s_short; i++) {
        if (s_short[i] == battleSetup) {
            share = 1;
        }
    }
    /* Some attacks take the camera under the ground, where there is nothing below the hills around the stage. */
    if (cameraEyeY > -NEAR_GROUND && share < 1) {
        share = cameraEyeY > 0 ? 1 : 1 + (float)cameraEyeY / NEAR_GROUND;
    }
    return (int)(distance * (1 + (full - 1) * share) + 0.5f);
}
