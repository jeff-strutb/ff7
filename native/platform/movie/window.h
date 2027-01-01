/* window.h: the picture from what the restoring net makes of it (window.c). For sharp.c only.
 *
 * It is done in steps, and each step in WINDOW_SHARES shares that may go on at the same time. A step begins when the one
 * before it is done. */
#ifndef FF7_MOV_WINDOW_H
#define FF7_MOV_WINDOW_H
#include <stdint.h>

enum { WINDOW_SHARES = 4 };
typedef struct window window;

window *window_new(int w, int h);                /* 0: no memory */
void window_free(window *q);

/* The next picture's light, which is kept, and how it moved since the one before. id counts the film's pictures; two that
 * follow each other in the film have ids that do. */
void window_next(window *q, int64_t id, const float *light);

/* and the picture, RGBA8, four times as wide and high, from what the net made: its light for every point of that, and its
 * colour, blue and red in turn, for 2 x 2 of them */
void window_made(window *q, const float *light, const float *colour, uint8_t *out);
void window_miss(window *q);                     /* the net failed: the next picture has none drawn before it */
enum { WINDOW_STEPS = 5 };
void window_show_share(window *q, int step, int share);  /* the steps from 0 on, each when the one before is done */
#endif
