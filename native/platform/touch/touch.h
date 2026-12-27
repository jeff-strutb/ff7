/* touch.h: the game played by touch (native/TOUCH.md).
 *
 * What the player sees, they touch: an entry of a menu, an enemy, a person. Controls are there only for what has
 * no picture of its own, named by what they do here and now; when they do nothing they are not there. None of
 * it is a console's controller, and nothing brings one up.
 *
 * touch.cpp has the fingers and draws the controls. Each part of the game has a routine that is asked before
 * every look the game takes at its buttons (touch_field, touch_battle, ...). It says what can be done now, by
 * the offer_ calls, and answers the fingers that are on the picture. The game's thread only.
 *
 * Two spaces: a place of the picture is in the game's own 640 x 480, whose sides may lie inside the window;
 * the controls lie in art.h's space, which is all that is safe of the window. */
#ifndef FF7_TOUCH_H
#define FF7_TOUCH_H
#include "../os/actions.h"
#include "../pause/art.h"
#include "signs.h"

/* ---- for the parts of the game: only within their routine -------------------------------------------- */

/* The stick: its middle is where the thumb lands in the left part of the window. It holds the directions, in
 * the game's eight ways, and further out than most of its ring also `far` (0: nothing), as running. */
void offer_stick(unsigned far);

/* A control with words on it, in the column at the lower right, the first offered lowest and nearest to the
 * thumb. It holds the buttons as long as a finger is on it. bits 0: it only tells touch_control(text). The
 * same words are the same control from look to look. */
void offer(const char *text, unsigned bits);
/* the same at the upper right, for what is seldom wanted */
void offer_above(const char *text, unsigned bits);
/* the same at a place of the picture, whose middle is x, y (a bubble over somebody) */
void offer_at(float x, float y, const char *text, unsigned bits);
/* the way back, at the lower left where there is no stick: in every menu that can be left */
void offer_back(unsigned bits);

/* 1 while a finger is on that control; 2 as it lands */
int  touch_control(const char *text);
/* Another picture for these words than signs.c has for them: SIGN_... of signs.h; after the offer. */
void offer_sign(const char *text, int sign);
/* how large a control with these words will be, in art.h's space */
void touch_control_size(const char *text, float *w, float *h);

/* Holds the buttons until the next look, by the picture's own fingers. */
void touch_hold(unsigned bits);
/* Presses and lets go: the game's next look sees them pressed, the one after it not. */
void touch_press(unsigned bits);

/* The fingers on the picture: on no control, and not on the stick. One that has been lifted is there for one
 * more look. A short tap where the stick is counts as one, too, from when it is lifted. */
typedef struct touch_finger {
    int   id;                                    /* the same while it is down */
    float x, y, x0, y0;                          /* where it is and where it landed, in the picture's space */
    float dx, dy;                                /* what it has moved since the last look */
    int   fresh, lifted;                         /* it landed, it was lifted since the last look */
    int   ticks;                                 /* sixtieths of a second since it landed */
    int   moved;                                 /* it has been further away than a tap goes */
    int   taken;                                 /* for the part's own use, 0 at first */
} touch_finger;
touch_finger *touch_on_picture(int i);           /* the i-th from 0 on, or 0 */
/* 1 when somebody has tapped, and where */
int  touch_tap(float *x, float *y);

/* what a finger needs, in the picture's space: 44 points */
float touch_size(void);

/* ---- lists ------------------------------------------------------------------------------------------- */
/* The entries of a menu that are to be seen now: `columns` x `rows` of them, the first with its upper left corner at
 * x, y, each w x h large and the next one dx, dy further. */
typedef struct touch_list {
    float x, y, w, h, dx, dy;
    int columns, rows;
    int first, total;                            /* the first row to be seen and all there are; total 0: it does not scroll */
    int column, row;                             /* where the cursor is, among those to be seen */
} touch_list;
/* A finger that lands on an entry brings the cursor there, so that its help is read; lifted there it chooses it,
 * unless it was down for long. A stroke along the list scrolls it. Call it once a look, with everything filled;
 * it changes column, row and first. Returns 0 nothing, 1 the cursor or the list has moved, 2 an entry was chosen: then
 * the caller presses what chooses, after the game has the new place. */
int  touch_list_run(touch_list *l);

/* ---- the parts ------------------------------------------------------------------------------------------ */
void touch_field(void);                          /* field.cpp */
int  touch_said(void);                           /* the same for the message windows of the world map */
void touch_world(void);                          /* world.cpp */
void touch_battle(void);                         /* battle.cpp */
void touch_menus(void);                          /* menus.cpp: what fills the screen */
void touch_title(void);                          /* menus.cpp: the opening pictures, the title and the credits */
void touch_highway(void);                        /* games.cpp */
void touch_chocobo(void);
void touch_snowboard(void);
void touch_condor(void);
void touch_submarine(void);
void touch_coaster(void);

/* ---- the texts ------------------------------------------------------------------------------------------ */
int  touch_reword(const unsigned char *in, unsigned char *out, int field);   /* words.cpp */
int  touch_reword_japanese(const unsigned char *in, unsigned char *out, int field);   /* words_ja.cpp */
const char *touch_name(unsigned bit, int field); /* field.cpp: what a control is called there, or 0 */

/* ---- for the rest of the platform ----------------------------------------------------------------------- */
#ifdef __cplusplus
extern "C" {
#endif
int  touch_there(void);                          /* the machine is worked by touch, and no controller was used last */
void touch_event(int id, int phase, float x, float y);       /* host.h's */
void touch_typed(int ch);                        /* a character of the telephone's keyboard */
void touch_look(void);                           /* before the game looks at its buttons */
void touch_let_go(void);                         /* the fingers that are down count for nothing any more */
void touch_draw(int w, int h);                   /* the controls, over the picture */
#ifdef __cplusplus
}
#endif
#endif
