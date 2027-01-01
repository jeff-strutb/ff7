/* enlarge.h: a plane of a film's picture enlarged evenly. For movie/ only. */
#ifndef FF7_MOV_ENLARGE_H
#define FF7_MOV_ENLARGE_H

/* where a row lies in a plane that is made so many times as high: between first and second */
static float between(int row, int times, int h, int *first, int *second)
{
    float at = ((float)row + 0.5f) / (float)times - 0.5f;
    if (at <= 0.0f) {
        *first = *second = 0;
        return 0.0f;
    }
    *first = (int)at;
    *second = *first + 1 < h ? *first + 1 : *first;
    return at - (float)*first;
}

/* that row, times as wide; room holds w + 2 */
static void wider(const float *a, const float *b, float part, int w, int times, float *to, float *room)
{
    int x, n;
    for (x = 0; x < w; x++)
        room[x + 1] = a[x] + part * (b[x] - a[x]);
    room[0] = room[1];
    room[w + 1] = room[w];
    for (n = 0; n < times; n++) {
        float off = ((float)n + 0.5f) / (float)times - 0.5f, way = off < 0.0f ? off + 1.0f : off;
        const float *left = off < 0.0f ? room : room + 1;
        for (x = 0; x < w; x++)
            to[x * times + n] = left[x] + way * (left[x + 1] - left[x]);
    }
}
#endif
