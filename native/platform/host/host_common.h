/* host_common.h: what the hosts share (host_common.c). For the files in host/ only. */
#ifndef FF7_HOST_COMMON_H
#define FF7_HOST_COMMON_H

#include "host.h"

/* host_init's first step: the calling thread is the main one */
void hostc_init(void);
int  hostc_on_main(void);

/* the event queue. Full, it drops its oldest: what a key did last is what counts. */
void hostc_push(const host_event *e);
void hostc_key(int vk, int scan, int down);
int  hostc_writes(int ch);
void hostc_char(int ch);
void hostc_focus(int gained);
void hostc_close(void);
void hostc_touch(int id, int phase, float x, float y);
void hostc_text(int ch);
void hostc_back(void);
/* the mouse, while host_cursor shows it: hostc_cursor says so */
void hostc_point(float x, float y, int pressed);
void hostc_cursor(int on);
int  hostc_cursor_on(void);
/* a phone's: the game's thread is to wait in host_poll_event, or to go on */
void hostc_stand(int on);
uint64_t hostc_stood_ns(void);        /* how long it has waited so, in all */

/* host_pad's pov from its buttons */
int  hostc_pov(unsigned buttons);

/* what the window is now, told by the main thread and read from any: host_window_handle,
 * host_window_visible, host_is_fullscreen and host_refresh_hz answer from here.
 * hostc_size keeps the last size that was not empty. */
void hostc_handle(void *h);
void hostc_size(int w, int h);
void hostc_get_size(int *w, int *h);
void hostc_visible(int on);
void hostc_full(int on);
void hostc_refresh(double hz);        /* 0 or less: not known, taken as 60 */

/* the window's first drawing area, from the room the display has for it (same units) */
void hostc_first_size(int room_w, int room_h, int *w, int *h);
/* FF7_WINDOW; 0 when it is not set */
int  hostc_env_size(int *w, int *h);
int  hostc_env_on(const char *name);  /* 1 when it is set to 1 */

/* where a release's setup (native/setup) has put the data and the saves, before host_init: then neither of the next two
 * looks anywhere else. saves "": the host's own place, as on a phone */
void hostc_places(const char *data, const char *saves);

/* finds the data folder for host_game_dir; the folders are looked in for one named data */
void hostc_find_data(const char *const *beside, int n);

/* makes the save folder, save, the game's own. A new one gets a copy of what is in old, the system's folder for
 * the player's files, where versions up to 1.3 kept the saves; old stays as it is. Where the game may not write in
 * its own folder, save (n bytes) becomes old. */
void hostc_make_saves(char *save, size_t n, const char *old);
void hostc_mkdirs(const char *path);  /* every folder of it made, as mkdir -p */

#endif
