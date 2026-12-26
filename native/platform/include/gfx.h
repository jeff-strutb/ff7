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

/* What is drawn now belongs to a field: its 448 rows stand in the middle of the 480, and what is drawn is seen
 * inside these borders of its picture only, never less than the 640 x 448 the game shows. */
void gfx_field(float x0, float y0, float x1, float y1);
/* its message windows come now: no borders any more */
void gfx_field_windows(void);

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
