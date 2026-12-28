/* ahead.h: runahead (platform/os/ahead.cpp). The game shows an answer to a button one step late in many places: it
 * reads the buttons, and what they do is drawn in the step after. When a button changes, the last step is taken back
 * and done over with it, unseen, and the next one is done at once and shown: the answer is there a step earlier. */
#ifndef FF7_AHEAD_H
#define FF7_AHEAD_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
extern int ahead_hidden;                         /* this step is done over: nothing of it is shown */
extern uint32_t ahead_ticks, ahead_step;         /* the ticks and the number of the step it had the first time */
/* This step does something that cannot be taken back: a file, a texture, a song. It is never done over. */
void ahead_bar(void);
/* The same, and its picture must be seen even when it is done over: a film, a wait, a picture taken of the screen. */
void ahead_must_show(void);
void ahead_round(void);                          /* the top of the game's round */
void ahead_drop(void);                           /* the game's memory is another now: a quick load, the pause menu */
/* gfx_present asks whether to show the step. 0: it is done over and the next one follows at once */
int  ahead_shows(void);
/* A command for the sound. 1: the step gave it already when it was done the first time */
int  ahead_heard(const int command[6]);
int  ahead_wanted(void);                         /* FF7_RUNAHEAD: 0 off, 1 on, 2 every step is done over (a check) */

/* what a step may change: each part names its own (as in quick_io.h) */
typedef void ahead_part(void *p, size_t n);
void os_data_ahead(ahead_part *part);            /* data.cpp */
void os_mem_ahead(ahead_part *part);             /* mem.c */
void os_files_ahead(ahead_part *part);           /* crt.cpp: chance */
void os_input_ahead(ahead_part *part);           /* input.cpp: the 60 Hz timer */
void gfx_frame_ahead(ahead_part *part);          /* frame.c */
void field_picture_ahead(ahead_part *part);      /* field_picture.cpp */
void gfx_driver_ahead(ahead_part *part);         /* driver.cpp */
void snd_seam_ahead(ahead_part *part);           /* sound_seam.cpp */
void gfx_palettes_ahead(int back);               /* dev.c: forgets the palettes of the last step, or puts them back */
void os_clock_ahead(uint64_t ns);                /* sys.c: the game's clock stands there; 0: it goes on */

/* the player's buttons (input.cpp) */
int  input_ahead_ok(void);                       /* 0: a name is typed, or the glass is what the player plays on */
int  input_news(void);                           /* reads them for the coming round; 1: another than was foreseen */
void input_foresee(void);                        /* the coming round has what is held, and no taps */
void input_live(void);                           /* they are read whenever the game asks, as without runahead */
#ifdef __cplusplus
}
#endif
#endif
