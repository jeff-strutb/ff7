/* The film tests run outside a package on Android: every file is a plain one. */
#include <stddef.h>
#include <stdint.h>

int apk_is_dir(const char *path) { (void)path; return 0; }
const char *apk_next(const char *path, int *at, char *name, size_t cap, int *is_dir, uint64_t *size)
{
    (void)path; (void)at; (void)name; (void)cap; (void)is_dir; (void)size;
    return NULL;
}
/* its screen is always there, */
int  host_gpu_take(void) { return 1; }
void host_gpu_give(void) {}
/* nor does a test ever stand in the background (host_common.c) */
uint64_t hostc_stood_ns(void) { return 0; }
