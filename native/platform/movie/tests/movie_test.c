/* movie_test.c: the films' decoder without a window or a sound device.
 *
 *   movie_test all DIR                 every film films.txt names, to its last picture; how fast
 *   movie_test png FILE N OUT.png [WxH]  picture N of a film from the disc, or of one in memory with
 *                                      its size as WxH
 *   movie_test rgb FILE OUT.rgb        every picture of a film from the disc, 24 bits a point
 *   movie_test cameras FILE OUT        the 40 bytes of each picture
 *   movie_test wav FILE OUT.wav        its sound, as the drive puts it out at an even volume
 *   movie_test shutter OPENINGE.MOV ENDING2E.MOV   time the opening shutter at normal speed
 *   movie_test bench FILE NET FIRST COUNT   decode as fast as it goes; where the time went (FILM_TEST_TIMING).
 *       FILM_DUMP=FILE keeps the pictures, RGBA8
 *   movie_test library DIR NET   open every film and check one decoded frame per film
 *   movie_test whole FILE VOLUME SECONDS | play DIR DISC NUMBER [SPEED] [OUT.wav]   through mov.h, with a made-up sound device
 *
 *   clang -O2 -std=gnu11 -Iplatform/include -Iplatform/host platform/movie/{str,mdec,xa,mov,sharp,window,motion}.c \
 *       platform/movie/tests/movie_test.c platform/host/posix/host_posix.c -lpthread      (in native/) */
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

#include "../film.h"
#include "../sharp.h"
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
static _Atomic uint64_t opened, given, starved, origin;     /* two threads ask */
static FILE *tape;

static uint64_t clock_frames(void) { return (uint64_t)((double)(host_ticks_ns() - opened) * 44100e-9 * speed); }
int snd_stream_open(int rate, int channels) { given = starved = origin = 0; return rate == 44100 && channels == 2; }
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
    return origin + (t < given ? t : given);
}
void snd_stream_from(uint64_t frames) { origin = frames; }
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

/* Play across the opening shutter sequence. A skipped number,
 * downshift to plain frames or simulated audio underrun fails the test. */
static int shutter(const char *path, const char *ending)
{
    mov_setup how = { .kind = MOV_FROM_DISC, .frames = 1789, .left = 152, .right = 152 };
    int expected_plain = 0;
#ifdef FF7_FILM_COMPUTE
    uint64_t probe = host_ticks_ns();
    if (!getenv("FILM_NET") || !sharp_select(atoi(getenv("FILM_NET"))))
        sharp_calibrate(path, ending);
    int selected = sharp_quality();
    printf("startup net %d in %.1f ms\n", selected, (host_ticks_ns()-probe)*1e-6);
    if (selected == 0)
        expected_plain = 125;
#endif
    mov *m = mov_open_at(path, &how, 934);
    if (!m)
        return 1;
    mov_start(m);
    uint64_t start = host_ticks_ns();
    int seen = 0, plain = 0, previous = 934, skipped = 0;
    while (!mov_done(m) && previous < 1080 && host_ticks_ns() - start < 15000000000ull) {
        int n = mov_advance(m);
        if (n != previous) {
            int w, h;
            mov_picture_size(m, &w, &h);
            skipped += n != previous + 1;
            if (n >= 946 && n <= 1070) {
                seen++;
                plain += w != 1280 || h != 896;
            }
            previous = n;
            mov_picture(m);
        }
        host_sleep_ms(16);
    }
    mov_close(m);
    printf("shutter: %d frames, %d plain, %d jumps, %d starved audio frames, %.2f s\n",
           seen, plain, skipped, (int)starved, (host_ticks_ns() - start) * 1e-9);
    int bad_size = plain != expected_plain;
#ifdef FF7_FILM_COMPUTE
    bad_size |= sharp_quality() != selected;
    sharp_shutdown();
#endif
    return previous != 1080 || seen != 125 || bad_size || skipped || starved;
}

/* A film from its start in its own time, for so many seconds: is any picture passed over, late or plain, or the sound short? */
static int whole(const char *path, int volume, int seconds)
{
    mov_setup how = { .kind = MOV_FROM_DISC, .frames = 100000, .left = volume, .right = volume };
    int of = 0, late = 0, seen = 0, plain = 0, skipped = 0, previous = -1, w = 0, h = 0, most = 0;
#ifdef FF7_FILM_COMPUTE
    if (getenv("FILM_NET") && !sharp_select(atoi(getenv("FILM_NET"))))
        return 1;
#endif
    mov *m = mov_open_at(path, &how, 0);
    if (!m)
        return 1;
    mov_start(m);
    uint64_t start = host_ticks_ns();
    while (!mov_done(m) && host_ticks_ns() - start < (uint64_t)seconds * 1000000000u) {
        int n = mov_advance(m);
        if (n != previous) {
            mov_picture_size(m, &w, &h);
            if (previous >= 0)
                skipped += n - previous - 1;
            most = w > most ? w : most;
            plain += w < most;
            seen++;
            previous = n;
            mov_picture(m);
        }
        host_sleep_ms(4);
    }
#ifdef FF7_FILM_COMPUTE
    late = mov_late(m, &of);
#endif
    mov_close(m);
    printf("%s: %d x %d, %d pictures in %.1f s, %d passed over, %d plain, %d of %d made late, %d starved audio frames\n", path, w, h,
           seen, (host_ticks_ns() - start) * 1e-9, skipped, plain, late, of, (int)starved);
#ifdef FF7_FILM_COMPUTE
    sharp_shutdown();
#endif
    return skipped || plain || late || starved;
}

#ifdef FF7_FILM_COMPUTE
#ifdef FILM_TEST_TIMING
extern double sharp_stage_ms[5];
static int bench(const char *path, int width, int first, int count)
{
    str stream;
    str_picture p;
    const char *name = path, *c;
    double decode = 0, all = 0, worst = 0;
    int seen = 0;
    sharp *s = NULL;
    enum { NEAR = 2 * SHARP_AHEAD + 1 };
    sharp_seen near[NEAR] = {{0}};
    int at = 0, held = 0;
    uint8_t *raw = NULL, *out = NULL;
    for (c = path; *c; c++)
        if (*c == '/' || *c == '\\')
            name = c + 1;
    if (!sharp_select(width) || !str_open(&stream, path))
        return 1;
    FILE *dump = getenv("FILM_DUMP") ? fopen(getenv("FILM_DUMP"), "wb") : NULL;
    while (seen < count + 1 && str_next(&stream, &p, NULL, NULL)) {
        uint64_t t = host_ticks_ns(), half;
        double ms;
        if (p.number < first)
            continue;
        if (!s) {
            s = sharp_new(name, p.w, p.h, 15);
            raw = malloc(NEAR * p.w * p.h * 4);
            out = malloc(p.w * p.h * 64);
            if (!s || !raw || !out)
                return 1;
            t = host_ticks_ns();
        }
        if (!mdec_picture(p.data + CAMERA, p.size - CAMERA, p.w, p.h, raw + at * p.w * p.h * 4))
            return 1;
        half = host_ticks_ns();
        /* drawn SHARP_AHEAD pictures after it was read, from those round it */
        memmove(near, near + 1, (NEAR - 1) * sizeof *near);
        near[NEAR - 1] = (sharp_seen){ raw + at * p.w * p.h * 4, p.data[CAMERA + 4] | p.data[CAMERA + 5] << 8 };
        at = (at + 1) % NEAR;
        if (++held <= SHARP_AHEAD)
            continue;
        sharp_picture(s, near + SHARP_AHEAD, p.number - SHARP_AHEAD, p.number - SHARP_AHEAD, out);
        ms = (host_ticks_ns() - t) * 1e-6;
        if (dump)
            fwrite(out, 64, (size_t)p.w * p.h, dump);
        if (!seen++) {                   /* the first one warms it up */
            memset(sharp_stage_ms, 0, sizeof sharp_stage_ms);
            continue;
        }
        decode += (half - t) * 1e-6;
        all += ms;
        worst = ms > worst ? ms : worst;
    }
    printf("%s %d: %d pictures, %.1f ms each, worst %.1f: mdec %.1f clean %.1f in %.1f net %.1f draw %.1f show %.1f\n", name, width,
           seen - 1, all / (seen - 1), worst, decode / (seen - 1), sharp_stage_ms[0] / (seen - 1), sharp_stage_ms[1] / (seen - 1),
           sharp_stage_ms[2] / (seen - 1), sharp_stage_ms[3] / (seen - 1), sharp_stage_ms[4] / (seen - 1));
    if (dump)
        fclose(dump);
    free(raw);
    free(out);
    sharp_free(s);
    sharp_shutdown();
    str_close(&stream);
    return 0;
}
#endif

static int library(const char *dir, int width)
{
    char line[256], path[4096], name[64], names[104][64];
    int count = 0, disc, number, x, y;
    mov_setup how = {0};
    if (!sharp_select(width))
        return 1;
    snprintf(path, sizeof path, "%s/films.txt", dir);
    FILE *f = fopen(path, "r");
    if (!f)
        return 1;
    while (fgets(line, sizeof line, f)) {
        if (sscanf(line, "%d %d %63s %d %d %d %d %d %d", &disc, &number, name, &x, &y,
                   &how.w, &how.h, &how.frames, &how.kind) != 9 || name[0] == '-')
            continue;
        int i = 0;
        while (i < count && strcmp(name, names[i]))
            i++;
        if (i < count)
            continue;
        if (count >= 104)
            return 1;
        strcpy(names[count++], name);
        how.rate = number == 19 ? 15 : 30;
        how.left = how.w & 255;
        how.right = how.h & 255;
        snprintf(path, sizeof path, "%s/%s", dir, name);
        mov *m = mov_open_at(path, &how, how.frames / 2);
        if (!m)
            return 1;
        int w, h, pw, ph, scale = width ? 4 : 1;
        mov_size(m, &w, &h);
        mov_picture_size(m, &pw, &ph);
        if (pw != scale*w || ph != scale*h || !mov_picture(m))
            return 1;
        mov_close(m);
    }
    fclose(f);
    sharp_shutdown();
    printf("net %d: %d films checked\n", width, count);
    return count != 104;
}
#endif

int main(int argc, char **argv)
{
    const char *what = argc > 2 ? argv[1] : "";
    mdec_init();
#ifdef FF7_FILM_COMPUTE
#ifdef FILM_TEST_TIMING
    if (argc == 6 && !strcmp(what, "bench"))
        return bench(argv[2], atoi(argv[3]), atoi(argv[4]), atoi(argv[5]));
#endif
    if (argc == 4 && !strcmp(what, "library"))
        return library(argv[2], atoi(argv[3]));
#endif
    if (!strcmp(what, "shutter"))
        return shutter(argv[2], argc > 3 ? argv[3] : NULL);
    if (!strcmp(what, "whole") && argc > 4)
        return whole(argv[2], atoi(argv[3]), atoi(argv[4]));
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
