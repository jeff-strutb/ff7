/* backdrop_test.c: every field's backdrop drawn anew, and held against the original (backdrop.sh builds it).
 *
 *   backdrop_test FLEVEL.LGP all [PART PARTS]     a line for each field; ends with 1 when one is not right
 *   backdrop_test FLEVEL.LGP FIELD OUT.ppm        the page with the most on it: the game's beside the new one
 *
 * Right is: over each tile the light and colour of the original within a few hundredths, and its shape the same but for
 * the smoothed steps, and no place to look through it where the original has none. (The original has some of its own, as in
 * md1_1: points of colour 0 in the dark. The drawing closes most of them.) */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../host/host.h"
#include "../../movie/film_gpu.h"
#include "../backdrop_draw.h"

static uint32_t u32_at(const uint8_t *p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }

enum { MOST_STRAY = 8, MOST_ODD = 10 };
typedef struct result { double mean, worst, shape; int drawn, stray; } result;

/* a point that is drawn though the original has none within two points of it. Near a tile's edge it may
 * be the next one's outline that goes on. */
static int is_stray(const uint8_t *was, const uint8_t *now, int x, int y)
{
    if (x < 2 || x > 13 || y < 2 || y > 13 || !(now[3] | now[7] | now[512 * 4 + 3] | now[512 * 4 + 7]))
        return 0;
    for (int j = -2; j <= 2; j++)
        for (int i = -2; i <= 2; i++)
            if (x + i >= 0 && x + i < 16 && y + j >= 0 && y + j < 16 && was[(j * 256 + i) * 4 + 3])
                return 0;
    return 1;
}

/* each block of 16 x 16 points of the pages, where tiles are */
static result compare(const backdrop_drawn *d)
{
    result r = { 0, 0, 0, 0, 0 };
    int blocks = 0, off = 0, points = 0;
    for (int p = 0; p < d->pages; p++)
        for (int b = 0; b < 256; b++) {
            double sum[3] = { 0, 0, 0 }, far = 0;
            int n = 0;
            for (int i = 0; i < 256; i++) {
                const int x = b % 16 * 16 + i % 16, y = b / 16 * 16 + i / 16;
                const uint8_t *was = d->page[p].was + (y * 256 + x) * 4, *now = d->page[p].art + (y * 2 * 512 + x * 2) * 4;
                int cover = 0, c[3] = { 0, 0, 0 };
                if (!was[3]) {
                    r.stray += is_stray(was, now, i % 16, i / 16);
                    continue;
                }
                for (int q = 0; q < 4; q++) {
                    const uint8_t *s = now + (q / 2 * 512 + q % 2) * 4;
                    cover += s[3] != 0;
                    for (int k = 0; k < 3; k++)
                        c[k] += s[k];
                }
                points++;
                off += (was[0] | was[1] | was[2]) && !cover;
                if (cover < 4 || (was[0] <= 8 && was[1] >= 247 && (was[2] <= 8 || was[2] >= 247)))
                    continue;            /* pure green and cyan stand for nothing: they are not drawn */
                for (int k = 0; k < 3; k++)
                    sum[k] += c[k] / 4.0 - was[k];
                n++;
            }
            if (n < 20)
                continue;
            for (int k = 0; k < 3; k++)
                far += fabs(sum[k] / n) / 3 / 255;
            r.mean += far;
            r.worst = far > r.worst ? far : r.worst;
            blocks++;
        }
    r.mean /= blocks ? blocks : 1;
    r.shape = points ? (double)off / points : 0;
    r.drawn = blocks;
    return r;
}

static void write_page(const backdrop_drawn *d, const char *name)
{
    FILE *f = fopen(name, "wb");
    if (!f)
        return;
    fprintf(f, "P6\n%d %d\n255\n", 1024, 512 * d->pages);
    for (int p = 0; p < d->pages; p++)
        for (int y = 0; y < 512; y++) {
            for (int x = 0; x < 512; x++)
                fwrite(d->page[p].was + (y / 2 * 256 + x / 2) * 4, 1, 3, f);
            for (int x = 0; x < 512; x++)
                fwrite(d->page[p].art + (y * 512 + x) * 4, 1, 3, f);
        }
    fclose(f);
}

int main(int argc, char **argv)
{
    float *input;
    void *model;
    backdrop_net net;
    FILE *f;
    uint8_t head[27];
    int bad = 0, number = 0, most = 0;
    double long_ = 0, all = 0;
    if (argc < 4 && (argc < 3 || strcmp(argv[2], "all")))
        return fprintf(stderr, "see the head of backdrop_test.c\n"), 2;
    model = film_gpu_new(getenv("NET"), 320, 224, 0, &input);
    if (!model)
        return fprintf(stderr, "no net\n"), 2;
    net = (backdrop_net){ 320, 224, input, film_gpu_run, model };
    if (strcmp(argv[2], "all")) {
        backdrop_drawn d;
        size_t size;
        uint8_t *file = backdrop_read(argv[1], argv[2], &size);
        if (!file || !backdrop_draw(file, size, &net, NULL, NULL, &d))
            return fprintf(stderr, "nothing of %s\n", argv[2]), 1;
        write_page(&d, argv[3]);
        return 0;
    }
    if (!(f = fopen(argv[1], "rb")) || fseek(f, 12, SEEK_SET) || fread(head, 1, 4, f) != 4)
        return 2;
    for (uint32_t i = u32_at(head); i && fread(head, 1, 27, f) == 27; i--) {
        backdrop_drawn d;
        result r;
        uint64_t start;
        uint8_t *file;
        size_t size = 0;
        char name[21] = { 0 };
        int ok;
        double ms;
        memcpy(name, head, 20);
        if (!strcmp(name, "maplist") || strchr(name, '.') || (argc > 4 && number++ % atoi(argv[4]) != atoi(argv[3])))
            continue;
        file = backdrop_read(argv[1], name, &size);
        start = host_ticks_ns();
        ok = file && backdrop_draw(file, size, &net, NULL, NULL, &d);
        ms = (double)(host_ticks_ns() - start) * 1e-6;
        free(file);
        if (!ok) {
            printf("%-10s NOTHING (%zu bytes)\n", name, size);
            bad++;
            continue;
        }
        r = compare(&d);
        printf("%-10s %4dx%-4d pages %2d views %4d runs %3d %6.0f ms  mean %.4f worst %.4f off %.5f stray %d odd %d empty %d%s\n", name, d.w, d.h, d.pages,
               d.views, d.frames, ms, r.mean, r.worst, r.shape, r.stray, d.odd, d.empty, r.worst > .1 || r.shape > .01 || r.stray > MOST_STRAY || d.odd > MOST_ODD || d.empty ? "  LOOK" : "");
        fflush(stdout);
        bad += r.worst > .1 || r.shape > .01 || r.stray > MOST_STRAY || d.odd > MOST_ODD || d.empty;
        all += ms;
        long_ = ms > long_ ? ms : long_;
        most = d.frames > most ? d.frames : most;
        while (d.pages)
            backdrop_page_free(&d.page[--d.pages]);
    }
    printf("slowest %.0f ms, most runs %d, all %.0f s, to look at: %d\n", long_, most, all / 1e3, bad);
    film_gpu_free(model);
    return bad != 0;
}
