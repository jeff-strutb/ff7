/* main.c: the program's start and end.
 *
 * The main thread owns the window: it opens it, then does nothing but pump the system's
 * events (host_pump) until the game is over. The game runs beside it, on the thread
 * ff7_run_game makes, and every call of the renderer is made there. */
#include <stdio.h>
#include <string.h>

#include "data.h"
#include "host.h"
#include "language.h"
#include "os.h"
#include "rdr.h"
#ifdef FF7_BARE
#include <stdlib.h>
#include "host_common.h"
#include "../setup/setup.h"
#endif
#ifdef FF7_FILM_COMPUTE
#include "movie/sharp.h"
#include "gfx/backdrop.h"
void film_calibrate(void);
#endif

int ff7_main(void);                    /* platform/os/app.cpp: the game, from start to end */

static host_mutex *s_m;
static int s_over, s_code;

static int game(void *arg)
{
    int w, h, code, open;
    void *window;
    (void)arg;
    host_thread_interactive();
    while (!(window = host_window_take()) && HOST_PHONE) {      /* left again already: until it is back */
        host_window_give();
        host_sleep_ms(50);
    }
    host_window_pixels(&w, &h);
    open = rdr_open(window, w, h, 1);
    host_window_give();
    if (!open) {
        host_message_box("No graphics device here can draw the game.\n\n"
#if defined(__APPLE__)
                         "It needs Metal.",
#elif defined(_WIN32)
                         "It needs Direct3D 12, or Direct3D 11 at feature level 11.0 or later.",
#else
                         "It needs a Vulkan driver.",
#endif
                         HOST_APP_NAME);
        return 1;
    }
    ff7_log("renderer: %s, %d x %d at %.2f Hz\n", rdr_name(), w, h, host_refresh_hz());
    ff7_data_start();                  /* the addresses in the game's data, then its global objects */
    ff7_data_construct();
    language_start();
#ifdef FF7_FILM_COMPUTE
    film_calibrate();
    backdrop_open();
#endif
    code = ff7_main();
#ifdef FF7_FILM_COMPUTE
    backdrop_close();
    sharp_shutdown();
#endif
    rdr_close();
    return code;
}

/* ff7_run_game returns when the game is over, so it waits on a thread that is not the main one */
static void *keeper(void *arg)
{
    int code = ff7_run_game(game, arg);
    host_mutex_lock(s_m);
    s_code = code;
    s_over = 1;
    host_mutex_unlock(s_m);
    return NULL;
}

static int over(void)
{
    int o;
    host_mutex_lock(s_m);
    o = s_over;
    host_mutex_unlock(s_m);
    return o;
}

/* what the game cannot start without; the films are not among them */
static int data_there(void)
{
    static const char *const need[] = {
        "battle\\battle.lgp", "battle\\magic.lgp", "battle\\scene.bin", "field\\char.lgp", "field\\flevel.lgp",
        "kernel\\KERNEL.BIN", "kernel\\kernel2.bin", "kernel\\WINDOW.BIN", "menu\\menu_us.lgp",
        "wm\\world_us.lgp",
#ifdef FF7_BARE
        "program.bin"                  /* (the last: it is read when it is there) */
#endif
    };
    const char *dir = host_game_dir();
    char text[4096], path[2048], name[64];
    size_t i, n = 0;
    int missing = 0;
    if (!dir[0]) {
        host_message_box("The game's data was not found.\n\n"
                         "Copy the data folder from your Final Fantasy VII disc or install (the one with battle, "
                         "field, kernel, menu and the rest in it) to the folder this program is in, "
                         "or name it in the environment variable FF7_DATA.", HOST_APP_NAME);
        return 0;
    }
    text[0] = 0;
    for (i = 0; i < sizeof need / sizeof need[0]; i++) {
        snprintf(name, sizeof name, "data\\%s", need[i]);
        if (!ff7_path(name, 0, path, sizeof path)) {
            if (!missing++)
                n = (size_t)snprintf(text, sizeof text, "The game's data is not all there.\n\nIn %.2000s "
                                     "these are missing or cannot be read:\n", dir);
            n += (size_t)snprintf(text + n, sizeof text - n, "\n%s", need[i]);
        }
    }
#ifdef FF7_BARE
    if (!missing && !ff7_data_read(path)) {
        host_message_box("The game's data is damaged: data/program.bin is not whole.\n\nQuit the game, delete its data folder, and start it again: it asks for your discs and makes the data anew.", HOST_APP_NAME);
        return 0;
    }
#endif
    if (missing)
        host_message_box(text, HOST_APP_NAME);
    return !missing;
}

/* A player whose saves can go neither to the game's folder nor to the system's is told before playing */
static void saves_there(void)
{
    char path[2048], text[4096];
    FILE *f;
    snprintf(path, sizeof path, "%s/write.tmp", host_save_dir());
    if ((f = fopen(path, "wb")) != NULL) {
        fclose(f);
        remove(path);
        return;
    }
    snprintf(text, sizeof text, "The game cannot save: it may write neither in its own folder nor in this one:\n\n%.2000s\n\n"
             "Quit, move the game to a folder of your own, and start it there.", host_save_dir());
    host_message_box(text, HOST_APP_NAME);
}

#if HOST_PHONE                         /* (host/ios and host/android have the system's) */
int ff7_program(int argc, char **argv);
int ff7_program(int argc, char **argv)
#else
int main(int argc, char **argv)
#endif
{
    int code = 1;
#ifdef FF7_BARE
    /* a release: it makes its data of the player's own discs, the first time (native/setup) */
    if (!getenv("FF7_DATA")) {
        if (!setup_start(argc, argv, &code))
            return code;
        hostc_places(setup_data(), setup_saves());
    }
#endif
    host_init(argc, argv);
    ff7_mem_init();
    if (!data_there()) {
        host_shutdown();
        return 1;
    }
    saves_there();
    if (!host_window_open(HOST_APP_NAME)) {
        host_message_box("The window could not be opened.", HOST_APP_NAME);
        host_shutdown();
        return 1;
    }
    s_m = host_mutex_new();
    if (host_thread_start(keeper, NULL)) {
        while (!over())
            host_pump(HOST_PHONE ? 100 : 20);
        code = s_code;
    }
    host_shutdown();
    return code;
}
