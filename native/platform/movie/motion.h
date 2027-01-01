/* motion.h: where the parts of a film's picture lie in another picture of the film (motion.c). For movie/ only. */
#ifndef FF7_MOV_MOTION_H
#define FF7_MOV_MOTION_H
#include <stdbool.h>
#include <stdint.h>

/* what the net is given of a point: its light as it was and cleaned, and its colour, blue and red, in parts of white */
enum { MOTION_PARTS = 4, MOTION_CELL = 4, MOTION_NOWHERE = 32767 };
typedef struct motion_dot { float part[MOTION_PARTS]; } motion_dot;
typedef struct motion_way { int16_t x, y; } motion_way;      /* in quarters of a point */
typedef struct motion motion;

/* What a search needs, for pictures of this size. Searches that go on at the same time need one each. 0: no memory */
motion *motion_new(int width, int height);
void motion_free(motion *m);
/* For each cell of MOTION_CELL x MOTION_CELL points of a picture's light where in the other picture it lies from here,
 * or MOTION_NOWHERE. */
void motion_find(motion *m, const float *now, const float *other, motion_way *ways);
/* And the other picture laid over this one by that, this one's own points where it is nowhere. A point's parts go to
 * every `stride`th float. */
void motion_lay_over(const motion_dot *now, const motion_dot *other, const motion_way *ways, int width, int height,
                     float *to, unsigned stride);
#endif
