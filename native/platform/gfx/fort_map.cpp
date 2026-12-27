/* The war at Fort Condor in a window that is not of the original's shape. The map is 512 points wide and 1024 high, the
 * original showed 320 by 220 of them between two black strips. Here the window is full of map: what the game calls its
 * view still lies in the middle, with all panels, and there is more of the map around it. So the view does not go as
 * near to the ends of the map as the original's did, and where it stops the pointer goes on alone, as it always has.
 * A window of the original's shape shows what the original did. */
#include "game.h"
#include <math.h>
#include "gfx.h"
#include "fort_map.h"

enum { MAP_WIDE = 512, MAP_HIGH = 1024, WIDE = 320, HIGH = 220, STRIP = 20 };

static int least(int a, int b) { return a < b ? a : b; }
static int most(int a, int b) { return a > b ? a : b; }

static int is_filled(void) { return gfx_view.x0 < 0 || gfx_view.y0 < 0; }

/* The map can be too narrow for the window. Then all is larger, until the panels reach the edges above and below. */
float FortZoom(void)
{
    const float zoom = (gfx_view.x1 - gfx_view.x0) / (2 * MAP_WIDE);
    return fmaxf(1, fminf(zoom, 480.0f / (2 * HIGH)));
}

/* how many points of the map are seen to each side of the view, or above and below it */
int FortMargin(int down)
{
    const float zoom = FortZoom();
    if (!is_filled())
        return 0;
    if (down)
        return least((int)ceilf(((240 - gfx_view.y0) / zoom - 240 + STRIP) / 2), (MAP_HIGH - HIGH) / 2);
    return least((int)ceilf(((320 - gfx_view.x0) / zoom - 320) / 2), (MAP_WIDE - WIDE) / 2);
}

int FortViewLeast(int down) { return FortMargin(down); }
int FortViewMost(int down) { return (down ? MAP_HIGH - HIGH : MAP_WIDE - WIDE) - FortMargin(down); }

/* the window may have got another shape, and the game begins at the upper end */
void KeepFortViewOnMap(void)
{
    if (fortState == 14)                      /* the help: that is not the map */
        return;
    fortViewX = (u16)most(FortViewLeast(0), least((int)fortViewX, FortViewMost(0)));
    fortViewY = (u16)most(FortViewLeast(1), least((int)fortViewY, FortViewMost(1)));
}

void BeginFortPicture(void)
{
    if (is_filled())
        gfx_whole(FortZoom());
}
