/* apk.h: the files inside the app's package, read where they lie (apk.c). */
#ifndef FF7_APK_H
#define FF7_APK_H

#include <stddef.h>
#include <stdint.h>

/* the package's assets folder, to every fopen and stat of the program and to host_dir_open */
#define APK_ROOT "/apk"

int apk_open(const char *package);            /* the .apk itself; how many files there are */

/* a folder's entries: *at goes on from 0; NULL at the end */
int         apk_is_dir(const char *path);
const char *apk_next(const char *path, int *at, char *name, size_t cap, int *is_dir, uint64_t *size);

#endif
