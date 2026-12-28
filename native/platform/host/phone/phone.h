/* phone.h: what host/ios and host/android share (phone.c). For those two only. */
#ifndef FF7_PHONE_H
#define FF7_PHONE_H

#include "host_common.h"

/* platform/main.c: the program. The host has the system's main, and runs this on a thread of its own */
int ff7_program(int argc, char **argv);

void phone_init(void);                    /* before any other, on the system's main thread */

/* the window that is there now; phone_window_go waits, ms at most, until the thread that draws has let
 * go of it: 0 when it has not */
void phone_window_come(void *w);
int  phone_window_go(uint32_t ms);
void phone_end(void);                     /* the window will not come again: who waits for it goes on */
/* the app is in front, or not: the game hears of it, and stands still when it is not */
void phone_front(int on);
int  phone_in_front(void);

/* pixels to a point, and what a camera or a corner takes: left, top, right, bottom */
void phone_measure(float scale, const int inset[4]);

/* a key by its Win32 virtual key; dik 0: the usual DirectInput number for it */
void phone_key(int vk, int dik, int down);
void phone_keys_up(void);                 /* what is held goes up */

/* what goes out to the speaker, two channels: for checks FF7_SILENT=1 makes silence of it and tells on
 * standard error, every five seconds or so, how loud it was */
void phone_sound(float *to, int frames);

#endif
