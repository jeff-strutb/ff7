/* Compare every output channel of the packaged models on deterministic inputs.
 *   compute OUT          the outputs, for compare.py
 *   compute time NET [20]   how long a picture takes, and with a pause of so many ms before each
 * Compile with FILM_TEST_VK for headless Vulkan. */
#include "../film_gpu.h"
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "../../host/host.h"
#ifdef FILM_TEST_VK
#include "../../render/rdr.h"
#ifdef __linux__
int host_linux_vk_extensions(const char *const **names, uint32_t *n) { return 0; }
int host_linux_vk_surface(void *window, void *instance, void *surface) { return 0; }
#endif
int host_window_visible(void) { return 0; }
void *host_window_take(void) { return NULL; }
void host_window_give(void) {}
void host_window_pixels(int *w, int *h) { *w=640; *h=480; }
#endif
enum { RUNS = 30 };
#ifdef FILM_TEST_D3D
extern double film_gpu_ms;
#endif
static int smaller(const void *a, const void *b)
{
    double x = *(const double *)a, y = *(const double *)b;
    return (x>y)-(x<y);
}
int main(int argc, char **argv)
{
    const int sizes[][2] = {{320,128},{320,224},{640,192}};
    int timed = argc>=3 ? atoi(argv[2]) : 0, longest = argc>3 ? atoi(argv[3]) : 0;
    if (argc!=2 && !timed) return 1;
    FILE *f = timed ? NULL : fopen(argv[1],"wb");
    if (!f && !timed) return 1;
#ifdef FILM_TEST_VK
    if (!rdr_open(NULL,640,480,0)) return 2;
#endif
    for (int net=FILM_LIGHT; net<=FILM_FULL; net++) {
        for (int s=timed ? 1 : 0; s<3 && (!timed || timed==net); s++) {
            int w=sizes[s][0], h=sizes[s][1];
            float *x;
            const float *colour;
            void *model = film_gpu_new(NULL,w,h,net,&x);
            if (!model) return 3;
            void *instance = film_gpu_instance(model,&x);
            film_gpu_free(model);
            if (!instance) return 4;
            for (int frame=0; frame<2; frame++) {
                unsigned seed=1234+frame;
                for (int i=0; i<w*h*(int)film_gpu_inputs(instance); i++) {
                    seed=seed*1664525u+1013904223u;
                    x[i]=(float)(seed>>8)/16777216.f-(i%4>=2 ? .5f : 0.f);
                }
                const float *y = film_gpu_run(instance,&colour);
                if (!y) return 5;
                for (int i=0; i<w*h*24; i++)
                    if (!isfinite(y[i])) return 6;
                if (f && fwrite(y,4,w*h*24,f)!=(size_t)w*h*24) return 7;
            }
            /* and how long it takes, one after another and with the pause a film leaves between two */
            for (int pause=0; timed && pause<=longest; pause+=20) {
                double ms[RUNS];
                for (int i=0; i<RUNS; i++) {
                    if (pause) host_sleep_ms(pause);
                    uint64_t begin = host_ticks_ns();
                    if (!film_gpu_run(instance,&colour)) return 5;
                    ms[i] = (host_ticks_ns()-begin)*1.e-6;
                }
                qsort(ms,RUNS,sizeof *ms,smaller);
                fprintf(stderr,"net %d %dx%d, pause %2d ms: best %.2f, median %.2f, worst %.2f ms",
                    net,w,h,pause,ms[0],ms[RUNS/2],ms[RUNS-1]);
#ifdef FILM_TEST_D3D
                fprintf(stderr,"; on the GPU %.2f",film_gpu_ms);
#endif
                fprintf(stderr,"\n");
            }
            film_gpu_free(instance);
        }
    }
#ifdef FILM_TEST_VK
    rdr_close();
#endif
    return f && fclose(f)!=0;
}
