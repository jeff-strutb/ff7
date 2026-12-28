/* Run the normal decoder checks against the real Vulkan pipeline offscreen,
 * or against Direct3D, whose film device needs no renderer. */
#include "../../render/rdr.h"
#define main movie_test
#include "movie_test.c"
#undef main
int host_window_visible(void) { return 0; }
void *host_window_take(void) { return NULL; }
void host_window_give(void) {}
void host_window_pixels(int *w,int *h) { *w=640; *h=480; }
#ifdef __linux__
int host_linux_vk_extensions(const char *const **names, uint32_t *n) { return 0; }
int host_linux_vk_surface(void *window, void *instance, void *surface) { return 0; }
#endif
int main(int argc,char **argv)
{
#ifndef FILM_TEST_D3D
    if (!rdr_open(NULL,640,480,0))
        return 2;
#endif
    int result = movie_test(argc,argv);
    sharp_shutdown();
#ifndef FILM_TEST_D3D
    rdr_close();
#endif
    return result;
}
