/* signs.h: the picture on a control. It is one of the game's own wherever the game has one: the leader's portrait,
 * the map of the world, the weapons and the bag from the lists of items, the arrows, the orbs and the boot of the
 * battle square, the bubble of somebody who is silenced. What it has no picture for is drawn in dots like those. */
#ifndef FF7_TOUCH_SIGNS_H
#define FF7_TOUCH_SIGNS_H
#include "../pause/art.h"
#ifdef __cplusplus
extern "C" {
#endif

enum {
    SIGN_NONE,
    /* the game's */
    SIGN_HAND, SIGN_MAP, SIGN_CHOCOBO, SIGN_BOOT, SIGN_WATCH, SIGN_POINTS, SIGN_BAG, SIGN_SWORD, SIGN_SWORD_LEFT, SIGN_GLOVE,
    SIGN_ARMLET, SIGN_UP, SIGN_DOWN, SIGN_LEFT, SIGN_RIGHT, SIGN_ALL, SIGN_TARGET, SIGN_NOTES,
    /* drawn */
    SIGN_HEART, SIGN_EYE, SIGN_TICK, SIGN_HELP, SIGN_SWAP, SIGN_FLAG, SIGN_FINISH, SIGN_SKIP, SIGN_HALT, SIGN_TURN, SIGN_TORPEDO, SIGN_CHART,
    SIGN_BUGGY, SIGN_PLANE, SIGN_AIRSHIP, SIGN_SUBMARINE,
    SIGN_CROSS, SIGN_KEYS, SIGN_NUT, SIGN_WIND, SIGN_WHEEL, SIGN_FLAME,
    /* bubbles over somebody or something: they have no window */
    SIGN_TALK, SIGN_LOOK, SIGN_CLIMB, SIGN_JUMP, SIGN_READ, SIGN_OPEN,
    SIGN_ORB, SIGN_ORB_FAR,                      /* what the thumb moves; the same when it runs */
    SIGNS,
    SIGN_FACE = 64                               /* and the character's number */
};

/* the picture for these words, SIGN_NONE when they stand alone; placed: over a place of the picture */
int   sign_for(const char *text, int placed);
int   sign_is_bubble(int sign);
/* a picture that fills its window, behind the words */
int   sign_fills(int sign);
void  sign_size(int sign, float *w, float *h);   /* as it is drawn at its own size */
void  sign_draw(int sign, float x, float y, float w, float h, int held);
#ifdef __cplusplus
}
#endif
#endif
