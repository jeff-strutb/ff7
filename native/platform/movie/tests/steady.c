/* From native/
 clang -O3 -std=gnu11 -Iplatform/include -Iplatform/host platform/movie/{str,mdec,sharp,window,motion}.c \
 platform/movie/tests/steady.c platform/host/posix/host_posix.c -lpthread -lm -o /tmp/steady
 /tmp/steady ../build/native/data/psx/movies/OPENINGE.MOV 980 90
 */
#include "../film.h"
#include "../sharp.h"
#include "../steady.h"
#include "host.h"
#include <math.h>
#include <assert.h>

static int compare(const void *a, const void *b)
{
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

int main(int argc, char **argv)
{
    str stream;
    str_picture p;
#ifdef FF7_FILM_COMPUTE
    /* Optional final argument selects a full-library model in FF7_FILM_AUTO. */
    if (argc == 5) {
        if (!sharp_select(atoi(argv[4])) || sharp_quality() <= 0)
            return 7;
        argc--;
    }
#endif
    if (argc != 4 || getenv("FF7_STEADY_FILMS") || !str_open(&stream, argv[1])) return 1;
    int start = atoi(argv[2]), count = atoi(argv[3]), n = 0;
    if (count < 3 || count > 10000) return 1;
    const char *name = strrchr(argv[1], '/');
    sharp *net = NULL;
    uint8_t *raw[3], *frames[2][3], *history = NULL;
    double cost[2][10000], err[2] = {0}, edge[2] = {0}, vertical[2] = {0}, samples = 0;
    int w = 0, h = 0, previous = 0;
    mdec_init();
    while (n < count && str_next(&stream, &p, NULL, NULL)) {
        if (p.number < start) continue;
        if (!net) {
            w = p.w; h = p.h;
#ifdef FILM_TEST_REQUIRE_GPU
            uint64_t setup = host_ticks_ns();
#endif
            net = sharp_new(name ? name+1 : argv[1], w, h, 15);
#ifdef FILM_TEST_REQUIRE_GPU
            fprintf(stderr, "Model setup %.2f ms\n", (host_ticks_ns()-setup)*1e-6);
#endif
            if (!net) return 2;
            history = malloc(69u*w*h);
            for (int j = 0; j < 3; j++) {
                raw[j] = malloc(4u*w*h);
                for (int k = 0; k < 2; k++) {
                    frames[k][j] = malloc(64u*w*h);
                    if (!history || !raw[j] || !frames[k][j]) return 3;
                }
            }
        }
        int a = n%3, b = (n+2)%3, c = (n+1)%3;
        if (w != p.w || h != p.h || (n && p.number != previous+1) || p.size < CAMERA+6) return 4;
        const uint8_t *data = p.data+CAMERA;
        uint64_t t = host_ticks_ns();
        if (!mdec_picture(data, p.size-CAMERA, w, h, raw[a])) return 5;
        const sharp_seen near[2*SHARP_AHEAD+1] = {[SHARP_AHEAD] = {raw[a], data[4] | data[5]<<8}};
        sharp_picture(net, near+SHARP_AHEAD, p.number, p.number, frames[0][a]);
        cost[0][n] = (host_ticks_ns()-t)*1e-6;
#ifdef FILM_TEST_RGBA
        fwrite(frames[0][a],64,w*h,stdout);
#endif
        memcpy(frames[1][a], frames[0][a], 64u*w*h);
        t = host_ticks_ns();
        steady_picture(history, n != 0, w, h, raw[a], frames[1][a]);
        cost[1][n] = cost[0][n] + (host_ticks_ns()-t)*1e-6;
        if (n >= 2) for (int i = 0; i < w*h; i++) {
            int r = 4*i+1;
            if (raw[b][r] <= 16 || abs(raw[a][r]-raw[b][r]) > 2 || abs(raw[c][r]-raw[b][r]) > 2) continue;
            for (int j = 0; j < 4; j++) {
                int q = 16*(i+(3*(i/w)+j)*w)+4*j+1;
                samples++;
                for (int k = 0; k < 2; k++) {
                    uint8_t **f = frames[k];
                    double d = f[b][q] - .5*(f[a][q]+f[c][q]);
                    err[k] += d*d;
                    edge[k] += abs(f[b][q]-f[b][q+(j==3 ? -4 : 4)]);
                    vertical[k] += abs(f[b][q]-f[b][q+(j==3 ? -16 : 16)*w]);
                    assert(abs(f[a][q]-frames[0][a][q]) <= 4);
                }
            }
        }
        previous = p.number;
        n++;
    }
    if (n != count || !samples) return 6;
    printf("%s %dx%d %d..%d, %.0f samples\n", name ? name+1 : argv[1], w,h,start,previous,samples);
    for (int k = 0; k < 2; k++) {
        qsort(cost[k], n, sizeof(double), compare);
        printf("%s green RMS %.4f horizontal difference %.4f vertical %.4f ms median %.2f p95 %.2f max %.2f\n",
               k ? "steady" : "base", sqrt(err[k]/samples), edge[k]/samples, vertical[k]/samples,
               cost[k][n/2], cost[k][(95*n-1)/100], cost[k][n-1]);
    }
    sharp_free(net);
#ifdef FF7_FILM_COMPUTE
    sharp_shutdown();
#endif
    str_close(&stream);
    free(history);
    for (int j = 0; j < 3; j++) {
        free(raw[j]);
        for (int k = 0; k < 2; k++) free(frames[k][j]);
    }
}
