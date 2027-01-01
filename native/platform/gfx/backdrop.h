/* backdrop.h: the fields' backdrops, drawn anew or as they were: Backdrops in the pause menu (native/PORT.md, Backdrops).
 *
 * A thread draws the backdrop of the field that is shown (backdrop_draw.c), then those of the fields one can go to from
 * it. dev.c takes the new pages in place of the game's. All of this is for the game's thread. */
#ifndef FF7_BACKDROP_H
#define FF7_BACKDROP_H
#include "backdrop_draw.h"
#ifdef __cplusplus
extern "C" {
#endif
enum { BACKDROP_ALL = 16 };
#ifdef FF7_FILM_COMPUTE
void backdrop_open(void);
void backdrop_close(void);
/* 1: they are drawn anew, 0: as they were, -1: this machine cannot draw them */
int  backdrops(void);
void backdrop_choose(int on);                    /* it is kept */
void backdrop_field(const char *name);           /* this field's will be shown */
void backdrop_wait(void);                        /* it is shown now: waits a little if it is not there yet */
void backdrop_film(int plays);                   /* a film needs the graphics card, too */
/* the new page for the game's page of this name, and how much of it shows, up to BACKDROP_ALL: one that came late comes in
 * softly. NULL: there is none. Good until the next backdrop_field */
const backdrop_page *backdrop_look(uint64_t name, int *share);
#else
static inline int  backdrops(void) { return -1; }
static inline void backdrop_field(const char *name) { (void)name; }
static inline void backdrop_wait(void) {}
static inline const backdrop_page *backdrop_look(uint64_t name, int *share) { (void)name; (void)share; return 0; }
#endif
#ifdef __cplusplus
}
#endif
#endif
