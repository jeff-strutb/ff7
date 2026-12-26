/* world.cpp: the map of the world by touch (touch.h): walking, riding, flying, diving, and turning the view. */
#include <math.h>
#include <string.h>

#include "game.h"
#include "touch.h"

enum { HIGHWIND = 3, WILD_CHOCOBO = 4, TINY_BRONCO = 5, BUGGY = 6, SUBMARINE = 13 };
enum { OVERWORLD, UNDER_WATER = 2, SNOWFIELD = 3 };                                 /* worldMapKind */
enum { FLYING = 3 };                                                                  /* worldViewMode */
enum { TURNS = 1 };                                                                   /* touch_finger.taken */

/* the vehicle or chocobo the player stands at, or 0 */
static int beside(void)
{
    WorldEntity *t = playerWorldEntity ? (WorldEntity *)playerWorldEntity->touched : 0;
    int m = t ? t->modelId : -1;
    return m == HIGHWIND || m == WILD_CHOCOBO || m == TINY_BRONCO || m == BUGGY || m == SUBMARINE || (m >= 0 && IsChocoboModel(m)) ? m : 0;
}

static int sign_of(int model)
{
    return model == HIGHWIND ? SIGN_AIRSHIP : model == TINY_BRONCO ? SIGN_PLANE : model == BUGGY ? SIGN_BUGGY :
           model == SUBMARINE ? SIGN_SUBMARINE : SIGN_CHOCOBO;
}

void touch_world(void)
{
    int model, ground, i;
    const char *off = 0;
    touch_finger *f;

    if (touch_said() || !HasWorldPlayerControl() || !playerWorldEntity || GetWorldLiftDirection() || isPositionTextHidden > 0)
        return;
    model = GetPlayerEntityModel();
    ground = GetPlayerTerrain();
    offer_stick(0);

    /* what is done here */
    if (worldViewMode == FLYING) {
        offer("Fly", ACT_OK);
        offer("Slide", ACT_SWITCH);
        if (CanPlayerDismountHere() || ground == 27)
            off = "Land";
    } else if (IsPlayerModelInMask(1 << SUBMARINE)) {
        if (worldMapKind == UNDER_WATER)
            offer("Forward", ACT_OK);
        if (ground == 3)
            offer(worldMapKind == UNDER_WATER ? "Surface" : "Dive", ACT_CANCEL);
        else if (ground == 18)
            off = "Get off";
    } else if (worldMapKind == SNOWFIELD)
        offer("Set marker", ACT_OK);
    else {
        if (beside())
        {
            offer("Get on", ACT_OK);
            offer_sign("Get on", sign_of(beside()));
        }
        if (CanPlayerDismountHere())
            off = "Get off";
    }
    if (off) {
        offer(off, 0);                           /* the game wants it pressed for a moment only */
        if (touch_control(off) == 2)
            touch_press(ACT_CANCEL);
    }

    /* what is seldom wanted */
    if (worldMapState == 1 && (model == HIGHWIND || (IsPlayerModelInMask(0x47) && ground != 14)))
        offer_above(model == HIGHWIND ? "Go inside" : "Menu", ACT_MENU);
    if (worldMapKind != SNOWFIELD)
        offer_above("Map", ACT_START);
    if (worldViewMode != FLYING && !forcedViewPitch && worldMapKind != UNDER_WATER && worldMapKind != SNOWFIELD)
        offer_above("View", ACT_CAMERA);

    /* a finger on the picture turns the view the way it is drawn, as long as it stays there */
    if (worldMapKind != SNOWFIELD)
        for (i = 0; (f = touch_on_picture(i)) != 0; i++) {
            float way = f->x - f->x0;
            if (fabsf(way) > touch_size() * 0.35f && !f->lifted) {
                f->taken = TURNS;
                touch_hold(way > 0 ? ACT_PAGE_DOWN : ACT_PAGE_UP);
            }
        }
}
