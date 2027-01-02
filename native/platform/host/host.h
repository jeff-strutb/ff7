/* host.h: what each operating system supplies under the platform layer.
 *
 *   host/host_common.c  the event queue between the threads, and where the game's data is
 *   host/posix          time, threads, files (macOS, Linux)
 *   host/win32          the same on Windows
 *   host/null           a headless window, input and audio (checks)
 *   host/macos          a Cocoa window and input, Core Audio
 *   host/windows        a Win32 window and input, WASAPI
 *   host/linux          a window, input and audio over SDL 3
 *   host/sdl            game controllers through SDL 3 (host/windows, host/linux)
 *   host/phone          the window that comes and goes, and the game that waits for it (host/ios, host/android)
 *   host/desktop        what a phone has and these do not: no touch, a window that stays
 *   host/ios            the app and its scene, touch, keyboard, Core Audio (iPhone, iPad)
 *   host/android        a native activity, touch, keyboard, controllers, AAudio, the data in the package
 *   host/apple          game controllers through GameController (host/macos, host/ios)
 *
 * Two threads matter. The main one owns the window: platform/main.c keeps host_pump running on
 * it, as macOS requires. The game runs on another, and draws, reads events and controllers from
 * there. (A phone's system keeps the main thread for itself: main.c's part runs on one more, which is
 * the main one to all of this.) A function here may be called from any thread unless it says "main thread".
 *
 * The environment, for checks and odd set-ups:
 *   FF7_DATA        the game's data folder
 *   FF7_SAVE        the folder for saves and settings, in place of the game's own
 *   FF7_RESDIR      the program's own files
 *   FF7_WINDOW      WxH: the window's drawing area when it opens, in pixels
 *   FF7_FULLSCREEN  1: start with the whole screen
 *   FF7_NOACTIVATE  1: the window opens without taking the focus (macOS)
 *   FF7_LOGFILE     where the Windows build's messages go (0: standard error)
 *   FF7_PAD_LOG     1: name each controller as it is found (Windows, Linux) */
#ifndef FF7_HOST_H
#define FF7_HOST_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define HOST_APP_NAME "Final Fantasy VII"     /* the window, the menus and the app */

/* A phone or a tablet. The app comes and goes there: while the player is elsewhere the game's thread
 * stays in host_poll_event, once it has had what was queued (HOST_EV_FOCUS 0 among it), the sound is
 * off, and host_ticks_ns stands still, so that the game never knows of the time between. */
#if defined(__APPLE__)
#include <TargetConditionals.h>
#define HOST_PHONE TARGET_OS_IPHONE
#elif defined(__ANDROID__)
#define HOST_PHONE 1
#else
#define HOST_PHONE 0
#endif

/* ---- time ----------------------------------------------------------------- */
uint64_t host_ticks_ns(void);                 /* monotonic, arbitrary origin */
void     host_sleep_ms(uint32_t ms);

/* ---- threads and synchronisation ------------------------------------------ */
typedef struct host_mutex  host_mutex;        /* recursive */
typedef struct host_cond   host_cond;
typedef struct host_thread host_thread;

host_mutex  *host_mutex_new(void);
void         host_mutex_lock(host_mutex *m);
void         host_mutex_unlock(host_mutex *m);
void         host_mutex_free(host_mutex *m);
host_cond   *host_cond_new(void);
/* 0 when signalled, 1 on timeout; timeout_ms 0xFFFFFFFF waits forever */
int          host_cond_wait(host_cond *c, host_mutex *m, uint32_t timeout_ms);
void         host_cond_broadcast(host_cond *c);
void         host_cond_free(host_cond *c);
host_thread *host_thread_start(void *(*fn)(void *), void *arg);
void         host_thread_exit(void);
uintptr_t    host_thread_self(void);
/* the calling thread keeps time for the game (paces frames, feeds audio):
   ask the OS to wake it on time (no timer coalescing) */
void         host_thread_interactive(void);
uint64_t     host_memory(void);          /* how many bytes of memory the machine has */

/* ---- files ------------------------------------------------------------------ */
typedef struct host_dir host_dir;
host_dir   *host_dir_open(const char *path);
/* the next entry's name, NULL at the end; *is_dir and *size describe it */
const char *host_dir_next(host_dir *d, int *is_dir, uint64_t *size);
void        host_dir_close(host_dir *d);
int         host_mkdir(const char *path);
/* from takes to's name, replacing a file there (as POSIX rename does; the
 * Windows C runtime's rename will not): nonzero when done */
int         host_rename(const char *from, const char *to);
/* the game's data folder (battle, field, kernel, ... are in it), no slash at the end: FF7_DATA,
 * then data beside the program or in the app's Resources, then build/native/data.
 * "" when there is none. */
const char *host_game_dir(void);
/* the player's saves and settings, in the game's own folder: save beside the program on Windows and Linux,
 * "Final Fantasy VII Saves" beside the app on macOS (in the app it would break the signature, and go when a newer
 * app takes its place), a phone's app its own storage. Where the game may not write there, the system's folder:
 * %APPDATA%, ~/.local/share, ~/Library/Application Support. Made when it is not there */
const char *host_save_dir(void);
/* where the program's own files are: a macOS app's Resources, else the program's folder */
const char *host_resource_dir(void);
#if defined(__ANDROID__)
/* a file inside the app's package, as it lies there; NULL: there is none. It stays */
const void *host_asset(const char *name, size_t *n);
#endif

/* ---- window and input --------------------------------------------------------- */
enum {
    HOST_EV_NONE,
    HOST_EV_KEY,          /* vk (Win32 virtual key), down, scan (DirectInput DIK) */
    HOST_EV_CHAR,         /* ch: what a real keyboard writes (Unicode), 8, 13 or 27 */
    HOST_EV_FOCUS,        /* down: 1 gained, 0 lost (every held key has gone up first) */
    HOST_EV_CLOSE,        /* the player asked to quit; the window stays until the game ends */
    HOST_EV_TOUCH,        /* a finger: id (its own while it is down), phase, x, y */
    HOST_EV_TEXT,         /* ch: a character typed on the keyboard host_text shows (Unicode), 8 (back),
                             13 (return), or 0: the player has put it away */
    HOST_EV_BACK,         /* Android's Back: pressed */
    HOST_EV_POINT         /* the mouse has moved to x, y; down: and its button was pressed there. Only
                             while host_cursor shows it */
};
enum { HOST_TOUCH_DOWN, HOST_TOUCH_MOVE, HOST_TOUCH_UP };
typedef struct host_event {
    int type;
    int vk, scan, down, ch;
    int id, phase;
    float x, y;           /* the window's pixels, y down */
} host_event;

/* main thread: a window of any size and shape the player likes, opened over most of the display it
 * is on. 0: it could not be made */
int  host_window_open(const char *title);
void host_window_close(void);                 /* main thread */
/* main thread: what the system has for the window, waiting up to wait_ms for it; events go to the
 * queue that host_poll_event reads */
void host_pump(uint32_t wait_ms);
/* the next event, waiting up to wait_ms for one; 1 if *ev was filled.
 * On the main thread it pumps too. */
int  host_poll_event(host_event *ev, uint32_t wait_ms);
/* 1 while any of the window can be seen (not minimised, hidden or covered) */
int  host_window_visible(void);
/* what a renderer draws into: the window's HWND on Windows, its CAMetalLayer on macOS and iOS, its
 * SDL_Window on Linux, its ANativeWindow on Android; NULL without a window */
void *host_window_handle(void);
/* The thread that draws, around each picture: the handle as it is now, which stays good until it is
 * given back. A phone takes the window away when the app leaves the screen: NULL then, and the system
 * is held up until that thread has seen it and let go of the window. On a desktop the plain handle.
 * Each take is followed by a give, one of NULL too */
void *host_window_take(void);
void  host_window_give(void);
#if HOST_PHONE
/* A thread that gives the graphics card work of its own, not for a picture of the window (movie/): around each piece.
 * While the app is off the screen the take waits, for iOS takes no such work then. 0, with nothing to give back: the
 * app is ending */
int   host_gpu_take(void);
void  host_gpu_give(void);
#endif
/* the window's drawing area in its true pixels, whatever the display's scale. On macOS the layer's
 * drawable is made that size here, so the thread that draws should be the one to call it.
 * 0 x 0 without a window; a minimised one keeps its last size. */
void host_window_pixels(int *w, int *h);
/* the refresh rate of the display the window is on now, in hertz (59.94, 120, ...) */
double host_refresh_hz(void);
/* the whole screen, or back to the window. The player has the system's own keys for it too:
 * Control-Command-F, the green button; Alt+Enter and F11 on Windows and Linux. */
void host_fullscreen(int on);
int  host_is_fullscreen(void);
/* the mouse's arrow over the window, which is not there to begin with, and HOST_EV_POINT with it */
void host_cursor(int on);
/* 1 when the machine is worked by touch; scale: the pixels to a point (1/160 of an inch or so), inset:
 * what of the window's left, top, right and bottom, in pixels, a corner or a camera takes. Either may
 * be NULL */
int  host_touch(float *scale, int inset[4]);
/* the system's keyboard on the screen: shown (or shown again), or put away. While it is there what is
 * typed comes as HOST_EV_TEXT, from a real keyboard too, and not as keys. 2: one with Japanese letters will do, 1: only
 * one with Latin letters. Nothing where there is no touch */
void host_text(int on);
/* a message the player must answer; before the window is open too */
void host_message_box(const char *text, const char *caption);

/* for a renderer that needs more than the handle */
#if defined(_WIN32)
void *host_win32_instance(void);              /* the HINSTANCE of the window */
#elif defined(__linux__)          /* and Android, which is one */
/* the instance extensions a Vulkan surface on the window needs; 0: no Vulkan on the machine */
int   host_linux_vk_extensions(const char *const **names, uint32_t *n);
/* a VkSurfaceKHR for window made in instance (a VkInstance), into *surface; 1 when made */
int   host_linux_vk_surface(void *window, void *instance, void *surface);
#endif

/* ---- audio out ------------------------------------------------------------------ */
/* the mixer callback fills frames of interleaved stereo float, on a thread of the host's */
typedef void (*host_audio_fn)(float *lr, int frames, void *user);
int  host_audio_open(int rate, host_audio_fn fn, void *user);     /* 0: no sound here */
void host_audio_close(void);

/* ---- game controllers ------------------------------------------------------------- */
/* Up to four, in the order they were connected: each keeps its place until it is pulled, and one that
 * comes takes the first free place. Their state is in the layout DirectInput gives an XInput pad:
 *   x, y     left stick, -1..1, y positive downward
 *   rx, ry   right stick, likewise
 *   z        right trigger minus left trigger
 *   buttons  0 A  1 B  2 X  3 Y  4 LB  5 RB  6 view  7 menu  8 L3  9 R3
 *            10 LT  11 RT (past half)  12-15 d-pad up/right/down/left
 *   pov      the d-pad in hundredths of a degree clockwise from up, -1 centred
 * The buttons are named by where they are on an Xbox pad: A is the lowest of the four. */
#define HOST_PADS 4
typedef struct host_pad {
    float    x, y, z;
    float    rx, ry;
    unsigned buttons;
    int      pov;
} host_pad;
int host_pad_read(host_pad *p);               /* the first that is there; 0 (at rest) when none is */
int host_pad_read_at(int i, host_pad *p);     /* the one in place i, likewise */
int host_pad_there(int i);                    /* 1 while place i has one */
int host_pad_name(int i, char *buf, int n);   /* its maker's name for it; 0 when there is none */
enum { HOST_PAD_XBOX, HOST_PAD_PLAYSTATION, HOST_PAD_NINTENDO };
int host_pad_kind(int i);                     /* what is printed on its buttons */
int host_pad_rumble(int i, int on);           /* its motor, held until changed; 1 when it has one */
int host_rumble(int on);                      /* the machine's own (a phone's), likewise */

/* ---- process ---------------------------------------------------------------------- */
void host_init(int argc, char **argv);        /* main thread, first of all */
void host_shutdown(void);                     /* main thread, last of all */
int  host_can_quit(void);                     /* 1 where programs end themselves (on iOS they do not) */

#ifdef __cplusplus
}
#endif
#endif
