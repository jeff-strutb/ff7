/* os_int.h: what the files of platform/os share. */
#ifndef FF7_OS_INT_H
#define FF7_OS_INT_H
#include <stddef.h>
#include "host.h"
#ifdef __cplusplus
extern "C" {
#endif
/* mem.c: a thread whose stack lies in the window (0: none could be made), and its early end */
int  os_thread(int (*fn)(void *), void *arg, size_t stack);
void os_thread_end(void);

/* crt.cpp: what the game asked for at its end (atexit) */
void os_atexit_run(void);

/* path.c: the game's current folder, always one that is there */
int         os_chdir(const char *game_path);      /* 0 when there is no such folder */
const char *os_cwd(void);                         /* C:\FF7\DATA\BATTLE */
/* the file in the save folder that a write goes to. keep: one that is only in the install is copied
 * there first, since the game means to change part of it. */
int         os_path_out(const char *game_path, int keep, char *out, size_t cap);
/* the same place, and nothing made there: to take a file away, or give it another name */
int         os_path_save(const char *game_path, char *out, size_t cap);
/* one if a file or folder is there, *dir set for a folder */
int         os_there(const char *path, int *dir);
/* a game path cut into its folder and its last part */
void        os_split(const char *game_path, char *dir, size_t cap, const char **last);

/* input.cpp */
void os_keys_up(void);                            /* the focus went: nothing is held any more */
int  os_vk(int vk);                               /* 1 while the key is held */
#ifdef __cplusplus
}
#endif
#endif
