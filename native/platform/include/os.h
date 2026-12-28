/* os.h: what the game asks of the machine. */
#ifndef FF7_OS_H
#define FF7_OS_H
#include <stdint.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
/* the game's heap, inside the program (include/ref.h). Any thread may use it. Addresses are
 * multiples of 16; ff7_alloc does not clear the memory, ff7_calloc does. 0 when there is no room. */
void  ff7_mem_init(void);
void *ff7_alloc(size_t n);
void *ff7_calloc(size_t n, size_t size);
void *ff7_realloc(void *p, size_t n);
void  ff7_free(void *p);
char *ff7_strdup(const char *s);
size_t ff7_mem_used(void);                       /* bytes the game holds now */
/* runs the game on a thread whose stack lies in the program; returns when it is done */
int   ff7_run_game(int (*game)(void *), void *arg);
/* a path the game made (C:\..., data\field\flevel.lgp, any case) as a file or folder of this system.
 * write: a save or a setting, in the save folder. Returns 0 when there is no such file.
 * Reading looks in the save folder first, for what the game keeps outside its data folder. */
int   ff7_path(const char *game_path, int write, char *out, size_t cap);
const char *ff7_data_dir(void);                  /* the install's data folder, with its slash */
/* settings the original kept in the registry: ff7.cfg in the save folder */
int   ff7_setting(const char *name, int fallback);
void  ff7_setting_put(const char *name, int value);
/* 60 ticks a second against the host's clock */
#define FF7_HZ 60
uint64_t ff7_now_ns(void);
/* the clock the game itself reads: it stands still while it is held (the pause menu) */
uint64_t ff7_game_ns(void);
void  ff7_clock_hold(int on);
void  ff7_log(const char *fmt, ...);             /* FF7_LOG=1 */
void  ff7_die(const char *fmt, ...);

/* ---- events -------------------------------------------------------------------------------
 * The game's thread only. ff7_pump takes what the player did since the last call, gives it to the
 * game as its window procedure did (keys, focus, closing), and counts the game's 60 Hz timer. It
 * does not wait. Reading the keyboard, the controller or the clock pumps too, so a loop of the
 * game's own cannot starve it. Returns 0 once the player has closed the window: the game's loop
 * then ends, as the application record says in f00.
 * Whoever else calls host_poll_event gives each event to ff7_event, or the game never sees it. */
int   ff7_pump(void);
int   ff7_late_input(void);
void  ff7_input_presented(void);
struct host_event;
void  ff7_event(const struct host_event *e);
/* the game's 60 Hz timer (gameTimerTicks, the play clock and the countdown) brought up to now */
void  ff7_tick(void);
#ifdef __cplusplus
}
#endif
#endif
