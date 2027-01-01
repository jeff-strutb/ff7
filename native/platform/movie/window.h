/* window.h: what the restoring net is given of a film, and the picture from what it makes (window.c). For sharp.c only.
 *
 * All of a picture's work but the net's own is done in steps, and each step in WINDOW_SHARES shares that may go on at the
 * same time. A step begins when the one before it is done. */
#ifndef FF7_MOV_WINDOW_H
#define FF7_MOV_WINDOW_H
#include <stdint.h>

enum {
    WINDOW_AHEAD = 2,                            /* so many pictures before and behind it a picture is drawn from */
    WINDOW_SHARES = 4,
    WINDOW_INPUTS = 20                           /* the net's numbers for a point */
};
typedef struct window window;

window *window_new(int w, int h);                /* 0: no memory */
void window_free(window *q);

/* ---- a picture's parts, once for each picture. id counts the film's pictures; two that follow each other in the film
 * have ids that do. The colour is there for 2 x 2 points. ---- */
int  window_has(const window *q, int64_t id);
void window_take(window *q, int64_t id, const float *rough, const float *light, const float *blue, const float *red);
void window_take_share(window *q, int share);

/* ---- what goes in, to input, which has room for WINDOW_INPUTS numbers a point ---- */
void window_look(window *q, int64_t id, float *input);  /* those round it that were taken are looked at */
void window_lay_share(window *q, int share);

/* ---- and the picture, RGBA8, four times as wide and high, from what the net made: its light for every point of that,
 * and its colour, blue and red in turn, for 2 x 2 of them ---- */
void window_made(window *q, const float *light, const float *colour, uint8_t *out);
void window_miss(window *q);                     /* the net failed: the next picture has none drawn before it */
enum { WINDOW_STEPS = 5 };
void window_show_share(window *q, int step, int share);  /* the steps from 0 on, each when the one before is done */
#endif
