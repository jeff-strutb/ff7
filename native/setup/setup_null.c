/* setup_null.c: the first launch where there is no window: for checks. Only --setup works (setup_start.c).
 *
 * FF7_BESIDE is the folder that the program is taken to be in, FF7_HOMEDIR the one with the system's place for a program's
 * files; without them both are under build/native/null-setup. */
#include <stdio.h>
#include <stdlib.h>

#include "files.h"
#include "setup.h"

static bool folder(const char *name, const char *without, char *out, size_t bytes)
{
    const char *e = getenv(name);

    su_abspath(out, bytes, e != NULL && e[0] ? e : without);
    return true;
}

bool setup_host_beside(char *out, size_t bytes) { return folder("FF7_BESIDE", "build/native/null-setup/game", out, bytes); }

bool setup_host_system(char *out, size_t bytes)
{
    char home[SU_PATH];

    folder("FF7_HOMEDIR", "build/native/null-setup/home", home, sizeof home);
    su_join(out, bytes, home, SETUP_ID);
    return true;
}

bool setup_host_screens(int todo)
{
    (void)todo;
    printf("error the game's data is not there, and there is no window to ask for it in: --setup --file FILE for each disc\n");
    return false;
}

void setup_host_playing(void) {}
