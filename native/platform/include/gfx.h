/* gfx.h: what the graphics part offers the rest of the platform layer.
 *
 * The game draws in a space of 640 x 480 with y down. The window shows that space at its own
 * shape: a wide window sees past 0 and 640, a tall one past 0 and 480 (gfx_view). */
#ifndef FF7_GFX_H
#define FF7_GFX_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

/* The part of the game's space the window shows now. It changes only between two steps. */
typedef struct gfx_view_t {
    float x0, y0, x1, y1;                        /* x0 <= 0, x1 >= 640, y0 <= 0, y1 >= 480 */
} gfx_view_t;
extern gfx_view_t gfx_view;
/* how much larger something must be to fill the window, that fills wide x high of the game's space; 1: it does */
static inline float gfx_larger(float wide, float high)
{
    float across = (gfx_view.x1 - gfx_view.x0) / wide, down = (gfx_view.y1 - gfx_view.y0) / high;
    float most = across > down ? across : down;
    return most > 1 ? most : 1;
}

/* What is drawn now belongs to a field: its 448 rows stand in the middle of the 480, and what is drawn is seen
 * inside these borders of its picture only, never less than the 640 x 448 the game shows.
 * fill: how it fills a window wider than the original's, or NULL when it stays as it is. A picture as wide as the
 * window is shown so that neither of its sides comes into sight, and a narrower one is shown larger. */
typedef struct gfx_fill {
    float x0, x1;                                /* the sides of the painted picture */
    float most;                                  /* no more of its width is shown at once */
    float share;                                 /* 0: not larger at all, 1: so large that it fills the window */
    float down;                                  /* the middle of the rows that are left, below that of the 448 */
} gfx_fill;
void gfx_field(const gfx_view_t *borders, const gfx_fill *fill);
/* The next gfx_field shows what lies between: 0 is this part of the field's space, 1 what it would show. */
void gfx_field_from(const gfx_view_t *was, float part);
/* how much larger a picture so wide is shown then: never more than twice, or too few rows would be left */
float gfx_field_zoom(float wide);
/* the part of the field's own space that the window shows, since the last gfx_field */
extern gfx_view_t gfx_seen;
/* its message windows come now: no borders any more */
void gfx_field_windows(void);

/* A battle's scene ends at this row of the game's space, and its menu stands below. Here the scene goes on to the
 * window's edge under the menu, and so does what covers all of it. 0 when no battle is shown. */
extern int gfx_floor;

/* What is drawn from here to the end of the step is this much larger, about the middle, and fills all rows of the window,
 * also those the viewport leaves out. */
void gfx_whole(float zoom);

/* The present step lasts this many ticks. Each mode's own frame limiter says so; 1 when none does. */
void gfx_step(int ticks);
/* What was drawn in this step so far is a scene that lasts this many ticks. What is drawn from here on lies over it
 * and has steps of its own: this one lasts as long as gfx_step says, and more may follow, each begun with
 * gfx_over again. The scene goes on under them. Returns 1 when its camera has cut. */
int  gfx_over(int ticks);
/* In a scene: what is drawn over it between gfx_in_gap(gap) and gfx_in_gap(0) comes here, under what follows. */
void gfx_gap(int gap);                           /* from 1 */
void gfx_in_gap(int gap);
/* ticks shown since the start; the game's clock for things that move by time */
uint32_t gfx_ticks(void);
/* waits this many ticks with the last picture on the screen. Here and while a step is shown the
 * window's events go to the game at every frame of the display (ff7_pump). */
void gfx_wait(int ticks);

/* asks the game to end, as closing the window does: what SendMessageA(window, WM_CLOSE) was for */
void gfx_quit(void);
/* 1 once the player or the game has asked for the end */
int  gfx_quitting(void);

#ifdef __cplusplus
}
#endif
#endif
