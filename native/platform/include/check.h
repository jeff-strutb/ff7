/* check.h: a run that plays itself, for checks (platform/gfx/check.c).
 *
 * FF7_CHECK names a text file. Each line is a tick, what to do and its words:
 *   120 key enter          a key goes down for 6 ticks
 *   120 hold up 60         the same for 60 ticks
 *   200 shot a.png         the picture the display shows then
 *   200 draws a.txt        what that picture was made of; FF7_CHECK_TEX names a folder for its textures
 *   250 ask 1 65 0 0 0     the field asks for a module as a script would: 1 field, 2 battle, 9 menu, 12 minigame;
 *                          100 ACTOR COMMAND NUMBER TARGETS has an actor of a battle act, 101 A B C FREE sets the party,
 *                          whom nothing kills; without FREE nobody acts by themselves
 *                          on the world map 102 MODEL puts a vehicle where the player is, 103 NUMBER runs one of
 *                          the map's own scripts, 104 OUT SPEED KIND one of its fades
 *                          in a field 105 ENTITY SCRIPT runs one of its scripts, 106 PLACE VALUE sets a byte they keep
 *                          110 ENTITY PLACE has a script of the field go on at that place
 *   260 wait 3000          until the asked action has been shown, at most so long; later lines are later by that
 *   270 quicksave          the quick save, at the top of the game's next round; quickload loads it
 *   275 language 1         the texts turn to Japanese, with 0 to the restored script, with 2 to English
 *   275 windows a.txt      the message windows as they are then, added to that file
 *   280 key pause          the pause menu; the lines after it go on while it is open
 *   290 padin 1            a controller is connected, of host.h's kind 1; padout pulls it out
 *   300 pad a 6            its button, as host.h names it, or walkup, walkright, walkdown, walkleft
 *   310 touch 200 300      a finger taps there (pixels); touch X Y TICKS ID stays so long, as the finger of that number
 *   310 drag 9 9 80 9 20   from there to there in 20 ticks; two more words: how long it stays there, its number
 *   310 point 200 300      the mouse goes there, click X Y presses there.
 *                          FF7_CHECK_TOUCH="3 0 141 0 102" makes it a machine worked by touch: pixels to a
 *                          point, and what is unsafe at the left, top, right and bottom
 *   400 quit
 * FF7_REFRESH=144 gives the null host a display of so many hertz.
 * A line starting with + counts from the line before it. The clock is the run's own: a frame takes a
 * sixtieth of a second of it however long the machine needs, so a run is quick and always the same. */
#ifndef FF7_CHECK_H
#define FF7_CHECK_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
int      check_on(void);
uint64_t check_now_ns(void);
uint64_t check_clock(void);                      /* the same, but no time goes by; a step that is done over sets it back */
void     check_clock_set(uint64_t ns);
void     check_pass(double ticks);               /* so much time goes by */
void     check_frame(void);                      /* after each frame is presented */
void     check_texture(uint32_t id, const uint8_t *rgba, int w, int h);
extern void (*check_passing)(double ticks);      /* the null host's sound device follows the clock */
extern int check_quick;                          /* 1 save, 2 load: for os/quick.cpp */
void     check_still(double ticks);              /* the pause menu was open so long: the script's time, not the game's */
struct host_pad;
int      check_pad(int i, struct host_pad *p);   /* the script's controller, for host_pad_read_at */
int      check_pad_kind(void);
int      check_idle(void);                       /* platform/os/app.cpp: no action of a battle is under way */
int      check_ask(const int *ask);        /* platform/os/app.cpp: 1 when the field took it */
#ifdef __cplusplus
}
#endif
#endif
