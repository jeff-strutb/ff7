/* menu.h: between the parts of the pause menu, and os/input.cpp. */
#ifndef FF7_PAUSE_MENU_H
#define FF7_PAUSE_MENU_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

/* ---- pause.c: what the player does while it is open (os/input.cpp calls these) ---- */
void menu_key(int vk, int key, int down);        /* key: DirectInput's number; no repeats */
void menu_pad(unsigned fresh, unsigned held);    /* host.h's bits, 16-19 the left stick, 20-23 the right one */
void menu_back(void);
void menu_point(float x, float y, int pressed);
void menu_touch(int id, int phase, float x, float y);

/* ---- os/input.cpp ---- */
void input_pause(int on);                        /* the game's time, sound and film stand still; no key is left held */
int  input_device(void);                         /* DEV_KEYS or DEV_PAD: what was used last */
int  input_pad_there(void);
int  input_pad_kind(void);                       /* host.h's kind of the controller used last */

/* ---- game.cpp: the game's own records ---- */
extern const uint8_t *game_letter_widths;        /* three bits of room before a letter, five of its width */
void game_look(uint32_t window[4]);              /* the window's colours: upper left, lower left, upper right, lower right */
int  game_volume(int effects);                   /* 0 to 100 */
void game_set_volume(int effects, int percent);
void game_to_title(void);                        /* the next round begins the title anew */
int  game_leaving(void);                         /* ... and has not come yet */

#ifdef __cplusplus
}
#endif
#endif
