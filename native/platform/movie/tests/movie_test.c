/* movie_test.c: the films' decoder without a window or a sound device.
 *
 *   movie_test all DIR                 every film films.txt names, to its last picture; how fast
 *   movie_test png FILE N OUT.png [WxH]  picture N of a film from the disc, or of one in memory with
 *                                      its size as WxH
 *   movie_test rgb FILE OUT.rgb        every picture of a film from the disc, 24 bits a point
 *   movie_test cameras FILE OUT        the 40 bytes of each picture
 *   movie_test wav FILE OUT.wav        its sound, as the drive puts it out at an even volume
 *   movie_test play DIR DISC NUMBER [SPEED] [OUT.wav]   through mov.h, with a made-up sound device
 *
 *   clang -O2 -std=gnu11 -Iplatform/include -Iplatform/host platform/movie/{str,mdec,xa,mov,sharp}.c \
 *       platform/movie/tests/movie_test.c platform/host/posix/host_posix.c -lpthread      (in native/) */
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

#include "../film.h"
#include "host.h"
#include "mov.h"
#include "os.h"
#include "snd.h"

void ff7_log(const char *fmt, ...)
{
    va_list a;
    va_start(a, fmt);
    vfprintf(stderr, fmt, a);
    va_end(a);
}

int check_on(void) { return 0; }

/* ---- a sound device that only keeps time ------------------------------------------------ */
static double speed = 1;
static _Atomic uint64_t opened, given, starved;     /* two threads ask */
static FILE *tape;

static uint64_t clock_frames(void) { return (uint64_t)((double)(host_ticks_ns() - opened) * 44100e-9 * speed); }
int snd_stream_open(int rate, int channels) { given = starved = 0; return rate == 44100 && channels == 2; }
int snd_stream_push(const int16_t *pcm, int frames)
{
    uint64_t t;
    if (!given)
        opened = host_ticks_ns();        /* it plays from the first push */
    t = clock_frames() - starved;
    if (given && t > given)
        starved += t - given;            /* nothing to play for so long */
    if (tape)
        fwrite(pcm, 4, (size_t)frames, tape);
    given += (uint64_t)frames;
    return frames;
}
uint64_t snd_stream_tell(void)
{
    uint64_t t = given ? clock_frames() - starved : 0;
    return t < given ? t : given;
}
void snd_stream_from(uint64_t frames) { (void)frames; }          /* every film here begins at its beginning */
void snd_stream_pause(int paused) { (void)paused; }
void snd_stream_close(void) {}

/* ---- files -------------------------------------------------------------------------------- */
static void be32(uint8_t *p, uint32_t v) { p[0] = v >> 24; p[1] = v >> 16; p[2] = v >> 8; p[3] = v; }
static uint32_t crc(uint32_t c, const uint8_t *p, size_t n)
{
    while (n--) {
        int i;
        c ^= *p++;
        for (i = 0; i < 8; i++)
            c = c >> 1 ^ (c & 1 ? 0xEDB88320u : 0);
    }
    return c;
}
static void chunk(FILE *f, const char *type, const uint8_t *data, size_t n)
{
    uint8_t b[4];
    uint32_t c = crc(crc(~0u, (const uint8_t *)type, 4), data, n);
    be32(b, (uint32_t)n); fwrite(b, 1, 4, f);
    fwrite(type, 1, 4, f); fwrite(data, 1, n, f);
    be32(b, ~c); fwrite(b, 1, 4, f);
}
/* not packed: the picture is for looking at */
static int write_png(const char *path, const uint8_t *rgba, int w, int h)
{
    size_t line = 1 + (size_t)w * 3, n = 0;
    uint8_t head[13] = { 0 }, *z = malloc((line + 5) * (size_t)h + 6);
    uint32_t a = 1, b = 0;
    FILE *f = fopen(path, "wb");
    int x, y;
    if (!f || !z)
        return 1;
    be32(head, (uint32_t)w); be32(head + 4, (uint32_t)h);
    head[8] = 8; head[9] = 2;
    z[n++] = 0x78; z[n++] = 1;
    for (y = 0; y < h; y++) {
        size_t from;
        z[n++] = y == h - 1;
        z[n++] = line & 255; z[n++] = line >> 8; z[n++] = ~line & 255; z[n++] = ~line >> 8 & 255;
        from = n;
        z[n++] = 0;
        for (x = 0; x < w; x++, n += 3)
            memcpy(z + n, rgba + ((size_t)y * w + x) * 4, 3);
        for (; from < n; from++) {
            a = (a + z[from]) % 65521;
            b = (b + a) % 65521;
        }
    }
    be32(z + n, b << 16 | a);
    fwrite("\x89PNG\r\n\x1a\n", 1, 8, f);
    chunk(f, "IHDR", head, 13); chunk(f, "IDAT", z, n + 4); chunk(f, "IEND", head, 0);
    free(z);
    return fclose(f);
}
static void wav_head(FILE *f, uint32_t bytes)
{
    uint32_t h[11] = { 0x46464952, 36 + bytes, 0x45564157, 0x20746D66, 16, 0x00020001, 44100, 176400, 0x00100004, 0x61746164, bytes };
    fseek(f, 0, SEEK_SET);
    fwrite(h, 4, 11, f);
}

/* ---- decoding ------------------------------------------------------------------------------- */
typedef struct hearing { xa x; FILE *out; uint32_t bytes; int sectors, bad, first, soft; int64_t last, gap; } hearing;
static void hear(void *user, const uint8_t *sector, int64_t at)
{
    hearing *h = user;
    int16_t pcm[XA_FRAMES * 2];
    int n = xa_sector(&h->x, sector, pcm);
    if (!h->sectors++)
        h->first = (int)at;
    else if (at - h->last > h->gap)
        h->gap = at - h->last;
    h->last = at;
    h->soft |= sector[19] & 0x40;
    h->bad += !n;
    if (h->out)
        h->bytes += 4 * (uint32_t)fwrite(pcm, 4, (size_t)n, h->out);
}

static int all(const char *dir)
{
    char path[1024], line[256], name[40], done[8192] = " ";
    int disc, number, x, y, w, h, frames, kind, films = 0, wrong = 0, pictures = 0;
    double worst = 0, seconds = 0, shown = 0;
    static uint8_t rgba[1024 * 512 * 4];
    static str s;
    FILE *f;
    snprintf(path, sizeof path, "%s/films.txt", dir);
    if (!(f = fopen(path, "r")))
        return 1;
    while (fgets(line, sizeof line, f)) {
        int n = 0, bad = 0, uneven = 0, pw = 0, ph = 0;
        hearing hr;
        uint64_t t, slow = 0;
        if (sscanf(line, "%d %d %38s %d %d %d %d %d %d", &disc, &number, name + 1, &x, &y, &w, &h, &frames, &kind) != 9 || name[1] == '-')
            continue;
        name[0] = ' ';
        strcat(name, " ");
        if (strstr(done, name))
            continue;
        strcat(done, name + 1);
        name[strlen(name) - 1] = 0;
        snprintf(path, sizeof path, "%s/%s", dir, name + 1);
        memset(&hr, 0, sizeof hr);
        xa_init(&hr.x, 128, 128);
        t = host_ticks_ns();
        if (kind == MOV_FROM_DISC) {
            str_picture p;
            if (!str_open(&s, path)) { printf("%s: cannot be read\n", path); wrong++; continue; }
            while (str_next(&s, &p, hear, &hr)) {
                uint64_t one = host_ticks_ns();
                uneven += p.number != ++n;
                pw = p.w; ph = p.h;
                bad += !mdec_picture(p.data + CAMERA, p.size - CAMERA, p.w, p.h, rgba);
                one = host_ticks_ns() - one;
                if (one > slow) slow = one;
            }
            shown += (double)s.at / DISC_RATE;
            str_close(&s);
            printf("%-13s %3dx%d %5d pictures of %4d", name + 1, pw, ph, n, frames);
        } else {
            size_t size, k, count;
            uint8_t *b = str_file(path, &size);
            uint32_t *at = (uint32_t *)(void *)b;
            for (k = 0, count = at[0] / 4; k < count; k++, n++) {
                size_t end = k + 1 < count ? at[k + 1] : size;
                if (end <= at[k] || end > size) { printf("  (entry %zu of %zu is empty)\n", k, count); break; }
                bad += !mdec_picture(b + at[k], end - at[k], w, h, rgba);
            }
            pw = w; ph = h;
            free(b);
            printf("%-13s %3dx%d %5d pictures of %4d, in memory", name + 1, pw, ph, n, frames);
        }
        t = host_ticks_ns() - t;
        seconds += (double)t * 1e-9;
        if ((double)slow * 1e-6 > worst) worst = (double)slow * 1e-6;
        printf("; damaged %d, out of order %d; sound %d sectors%s, first %d, widest step %d, unknown %d; %.2f ms a picture, worst %.2f\n",
               bad, uneven, hr.sectors, hr.soft ? " with emphasis" : "", hr.first, (int)hr.gap, hr.bad, (double)t * 1e-6 / (n ? n : 1), (double)slow * 1e-6);
        films++;
        pictures += n;
        wrong += bad || uneven || hr.bad;
    }
    printf("%d films, %d pictures, %d films with something wrong; %.1f s for %.1f s of film, worst picture %.2f ms\n",
           films, pictures, wrong, seconds, shown, worst);
    return wrong != 0;
}

static int each(const char *what, const char *path, const char *out)
{
    static uint8_t rgba[1024 * 512 * 4];
    static str s;
    str_picture p;
    hearing h;
    FILE *f = fopen(out, "wb");
    size_t i;
    memset(&h, 0, sizeof h);
    xa_init(&h.x, 128, 128);
    if (!f || !str_open(&s, path))
        return 1;
    if (*what == 'w') {
        h.out = f;
        wav_head(f, 0);
    }
    while (str_next(&s, &p, hear, &h)) {
        if (*what == 'c')
            fwrite(p.data, 1, CAMERA, f);
        if (*what != 'r')
            continue;
        mdec_picture(p.data + CAMERA, p.size - CAMERA, p.w, p.h, rgba);
        for (i = 0; i < (size_t)p.w * p.h; i++)
            memmove(rgba + i * 3, rgba + i * 4, 3);
        fwrite(rgba, 3, (size_t)p.w * p.h, f);
    }
    if (*what == 'w')
        wav_head(f, h.bytes);
    str_close(&s);
    return fclose(f);
}

static int png(const char *path, int number, const char *out, const char *shape)
{
    static uint8_t rgba[1024 * 512 * 4];
    static str s;
    str_picture p;
    int w, h, ok = 0;
    if (shape && sscanf(shape, "%dx%d", &w, &h) == 2) {
        size_t size;
        uint8_t *b = str_file(path, &size);
        uint32_t at = ((uint32_t *)(void *)b)[number];
        ok = mdec_picture(b + at, size - at, w, h, rgba);
    } else {
        if (!str_open(&s, path))
            return 1;
        while (str_next(&s, &p, 0, 0) && p.number < number) {}
        w = p.w; h = p.h;
        ok = p.data && mdec_picture(p.data + CAMERA, p.size - CAMERA, w, h, rgba);
        str_close(&s);
    }
    printf("%s %d: %dx%d %s\n", path, number, w, h, ok ? "whole" : "not whole");
    return write_png(out, rgba, w, h);
}

static int play(const char *dir, int disc, int number, const char *out)
{
    char path[1024], line[256], name[40];
    int d, n, x, y, w, h, frames, kind, found = 0, was = 0, skipped = 0, steps = 0;
    mov_setup how;
    mov *m;
    FILE *f;
    uint64_t t;
    snprintf(path, sizeof path, "%s/films.txt", dir);
    if (!(f = fopen(path, "r")))
        return 1;
    while (!found && fgets(line, sizeof line, f))
        found = sscanf(line, "%d %d %38s %d %d %d %d %d %d", &d, &n, name, &x, &y, &w, &h, &frames, &kind) == 9 && d == disc && n == number;
    snprintf(path, sizeof path, "%s/%s", dir, name);
    memset(&how, 0, sizeof how);
    how.kind = kind; how.frames = frames; how.w = w; how.h = h; how.rate = 30;
    how.left = w & 255; how.right = h & 255;
    if (out && (tape = fopen(out, "wb")) != 0)
        wav_head(tape, 0);
    if (!found || !(m = mov_open(path, &how)))
        return 1;
    mov_start(m);
    t = host_ticks_ns();
    while (!mov_done(m) && (kind != MOV_ENDLESS || steps < 300)) {
        host_sleep_ms((uint32_t)(33 / speed) + 1);
        n = mov_advance(m);
        skipped += n > was + 1;
        was = n;
        mov_picture(m);
        steps++;
    }
    printf("%s: number %d at the end, table %d; %d steps, %d numbers passed over; %.2f s of film in %.2f; starved %d frames\n", name,
           mov_frame(m), frames, steps, skipped, (double)snd_stream_tell() / 44100, (double)(host_ticks_ns() - t) * 1e-9, (int)starved);
    mov_close(m);
    if (tape) {
        wav_head(tape, (uint32_t)given * 4);
        fclose(tape);
    }
    return 0;
}

int main(int argc, char **argv)
{
    const char *what = argc > 2 ? argv[1] : "";
    mdec_init();
    if (!strcmp(what, "all"))
        return all(argv[2]);
    if (!strcmp(what, "png") && argc > 4)
        return png(argv[2], atoi(argv[3]), argv[4], argc > 5 ? argv[5] : 0);
    if ((!strcmp(what, "rgb") || !strcmp(what, "wav") || !strcmp(what, "cameras")) && argc > 3)
        return each(what, argv[2], argv[3]);
    if (!strcmp(what, "play") && argc > 4) {
        if (argc > 5)
            speed = atof(argv[5]);
        return play(argv[2], atoi(argv[3]), atoi(argv[4]), argc > 6 ? argv[6] : 0);
    }
    fprintf(stderr, "movie_test all DIR | png FILE N OUT [WxH] | rgb|wav|cameras FILE OUT | play DIR DISC NUMBER [SPEED] [OUT.wav]\n");
    return 2;
}
