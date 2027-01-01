/* pictures.c: the films' pictures for the scripts here, by the game's own decoder. Built and called by kit.py. */
#include <stdlib.h>

#include "clean.h"
#include "film.h"

static size_t u32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (size_t)p[3] << 24; }
static int coarse_of(const uint8_t *codes) { return codes[4] | codes[5] << 8; }

static void keep(FILE *codes, FILE *table, int number, const uint8_t *data, size_t size, int w, int h)
{
    fprintf(table, "%d %ld %zu %d %d %d\n", number, ftell(codes), size, coarse_of(data), w, h);
    fwrite(data, 1, size, codes);
}

/* The codes of all pictures of a film, one after the other, and a line for each: its number, where it begins, its size,
 * how coarsely it was rounded, width and height. w is 0 for a film from the disc; one in memory has its size and
 * count from films.txt. 0: it could not be done */
int film_unpack(const char *path, int w, int h, int count, const char *codes_path, const char *table_path)
{
    static str s;
    str_picture p;
    FILE *codes = fopen(codes_path, "wb"), *table = fopen(table_path, "w");
    int kept = 0;
    if (!codes || !table)
        return 0;
    if (!w) {
        if (!str_open(&s, path))
            return 0;
        for (; str_next(&s, &p, 0, 0); kept++)
            keep(codes, table, p.number, p.data + CAMERA, p.size - CAMERA, p.w, p.h);
        str_close(&s);
    } else {
        size_t size;
        uint8_t *all = str_file(path, &size);
        for (; all && kept < count; kept++) {
            size_t from = u32(all + 4 * kept), to = kept + 1 < (int)(u32(all) / 4) ? u32(all + 4 * kept + 4) : size;
            if (to <= from || to > size)
                break;
            keep(codes, table, kept + 1, all + from, to - from, w, h);
        }
        free(all);
    }
    return !fclose(codes) & !fclose(table) & (kept > 0);
}

static void clean_all(float *v, int w, int h, const float weakest[64])
{
    size_t lines = (size_t)(w + 2 * ROUND) * (size_t)(h + 2 * ROUND);
    float *room = (float *)malloc(3 * lines * sizeof(float));
    with_edges(v, w, h, room);
    clean_rows(room, v, w, h, 0, h, weakest, room + lines, room + 2 * lines);
    free(room);
}

/* A picture's light as it was, the same cleaned, and blue and red at half the size, as sharp.c takes it apart. cleaned
 * may be 0: then the colour is not cleaned either. 0: it is damaged */
int film_picture(const uint8_t *data, size_t size, int w, int h, float *rough, float *cleaned, float *blue, float *red)
{
    uint8_t *rgba = (uint8_t *)calloc((size_t)w * (size_t)h, 4), *at = rgba;
    float weakest[64];
    static int ready;
    int x, y, half = w / 2, ok;
    if (!ready) {
        mdec_init();
        make_waves();
        ready = 1;
    }
    ok = mdec_picture(data, size, w, h, rgba);
    memset(blue, 0, (size_t)(half * (h / 2)) * sizeof(float));
    memset(red, 0, (size_t)(half * (h / 2)) * sizeof(float));
    for (y = 0; y < h; y++)
        for (x = 0; x < w; x++, at += 4) {
            float l = 0.299f * at[0] + 0.587f * at[1] + 0.114f * at[2];
            rough[y * w + x] = l;
            red[y / 2 * half + x / 2] += ((float)at[0] - l) / (4.0f * 1.402f);
            blue[y / 2 * half + x / 2] += ((float)at[2] - l) / (4.0f * 1.772f);
        }
    free(rgba);
    if (!cleaned)
        return ok;
    find_weakest(coarse_of(data), weakest);
    memcpy(cleaned, rough, (size_t)(w * h) * sizeof(float));
    clean_all(cleaned, w, h, weakest);
    clean_all(blue, half, h / 2, weakest);
    clean_all(red, half, h / 2, weakest);
    return ok;
}
