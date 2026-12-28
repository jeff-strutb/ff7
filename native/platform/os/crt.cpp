/* crt.cpp: the C library as the game knew it, Visual C++ 5's: the same random numbers, the same order
 * from qsort, the same digits in print, text files with \r\n in them. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "crt.h"
#include "ahead.h"
#include "os.h"
#include "os_int.h"
#include "quick_io.h"

#ifdef _WIN32
#define seek64 _fseeki64
#define tell64 _ftelli64
#else
#include <sys/types.h>
#define seek64 fseeko
#define tell64 ftello
#endif

static inline unsigned char *bytes(const crt_ptr &p) { return (unsigned char *)p.p; }

/* ---- printing --------------------------------------------------------------------------------- */
struct sink {
    char  *to;
    size_t cap, n;                        /* n counts on past cap */
};

static inline void put(sink *s, char c)
{
    if (s->n < s->cap)
        s->to[s->n] = c;
    s->n++;
}

static void put_n(sink *s, char c, int n)
{
    while (n-- > 0)
        put(s, c);
}

/* sign and digits, w wide */
static void put_field(sink *s, const char *sign, const char *text, int len, int wide, int left, int zero)
{
    int pad = wide - (int)strlen(sign) - len;
    if (!left && !zero)
        put_n(s, ' ', pad);
    while (*sign)
        put(s, *sign++);
    if (!left && zero)
        put_n(s, '0', pad);
    while (len-- > 0)
        put(s, *text++);
    if (left)
        put_n(s, ' ', pad);
}

/* Visual C++ takes 17 digits of a number, rounds a half up at the place asked for and fills with
 * noughts from there on; today's libraries carry on with the binary fraction's own digits. */
struct digits {
    char d[18];
    int  exp;                             /* d[0] . d[1] d[2] ... x 10 ^ exp */
};

static void digits_of(digits *g, double v)
{
    char t[40];
    snprintf(t, sizeof t, "%.16e", v);
    g->d[0] = t[0];
    memcpy(g->d + 1, t + 2, 16);
    g->d[17] = 0;
    g->exp = atoi(t + 19);
    if (v == 0)
        g->exp = 0;
}

static void round_at(digits *g, int keep)      /* the first keep digits */
{
    int i, up;
    if (keep >= 17)
        return;
    if (keep < 0) {
        memset(g->d, '0', 17);
        return;
    }
    up = g->d[keep] >= '5';
    memset(g->d + keep, '0', (size_t)(17 - keep));
    for (i = keep - 1; up && i >= 0; i--) {
        up = g->d[i] == '9';
        g->d[i] = up ? '0' : (char)(g->d[i] + 1);
    }
    if (up) {
        memmove(g->d + 1, g->d, 16);
        g->d[0] = '1';
        g->exp++;
    }
}

static int float_text(char *out, size_t cap, double v, char kind, int prec, int alt)
{
    digits g;
    size_t n = 0;
    int i, low = kind | 0x20, strip = 0;
#define ADD(c) do { if (n + 1 < cap) out[n++] = (char)(c); } while (0)
    if (prec < 0)
        prec = 6;
    if (isnan(v) || isinf(v)) {
        const char *t = isinf(v) ? "1.#INF" : signbit(v) ? "1.#IND" : "1.#QNAN";
        for (i = 0; t[i]; i++)
            ADD(t[i]);
        for (; low != 'g' && i < prec + 2; i++)
            ADD('0');
        out[n] = 0;
        return (int)n;
    }
    digits_of(&g, fabs(v));
    if (low == 'g') {
        if (!prec)
            prec = 1;
        round_at(&g, prec);
        strip = !alt;
        if (g.exp < -4 || g.exp >= prec) {
            prec--;
            low = 'e';
        } else {
            prec = prec - 1 - g.exp;
            low = 'f';
        }
    } else if (low == 'e') {
        round_at(&g, prec + 1);
    } else {
        int had = g.exp;
        round_at(&g, g.exp + 1 + prec);
        if (had + 1 + prec < 0)
            g.exp = 0;
    }
#define DIGIT(k) ((k) >= 0 && (k) < 17 ? g.d[k] : '0')
    if (low == 'e') {
        ADD(g.d[0]);
        i = 1;
    } else {
        for (i = 0; i <= g.exp; i++)
            ADD(DIGIT(i));
        if (g.exp < 0)
            ADD('0');
        i = g.exp + 1;
    }
    if (prec > 0 || alt)
        ADD('.');
    for (; prec > 0; prec--, i++)
        ADD(DIGIT(i));
    if (strip && memchr(out, '.', n)) {
        while (out[n - 1] == '0')
            n--;
        if (out[n - 1] == '.')
            n--;
    }
    if (low == 'e') {
        int e = g.exp < 0 ? -g.exp : g.exp;
        ADD(kind == 'E' || kind == 'G' ? 'E' : 'e');
        ADD(g.exp < 0 ? '-' : '+');
        ADD('0' + e / 100);
        ADD('0' + e / 10 % 10);
        ADD('0' + e % 10);
    }
#undef DIGIT
#undef ADD
    out[n] = 0;
    return (int)n;
}

static size_t format(char *out, size_t cap, const char *fmt, const uint32_t *w, int n)
{
    sink s = { out, cap, 0 };
    const uint32_t *end = n < 0 ? 0 : w + n;
#define WORD() (end && w >= end ? 0u : *w++)
    while (*fmt) {
        int left = 0, plus = 0, space = 0, alt = 0, zero = 0, wide = 0, prec = -1, shrt = 0, wide64 = 0;
        char text[512], sign[3] = "", c;
        if (*fmt != '%') {
            put(&s, *fmt++);
            continue;
        }
        fmt++;
        for (;; fmt++) {
            if (*fmt == '-')
                left = 1;
            else if (*fmt == '+')
                plus = 1;
            else if (*fmt == ' ')
                space = 1;
            else if (*fmt == '#')
                alt = 1;
            else if (*fmt == '0')
                zero = 1;
            else
                break;
        }
        if (*fmt == '*') {
            wide = (int)WORD();
            if (wide < 0) {
                left = 1;
                wide = -wide;
            }
            fmt++;
        } else {
            while (*fmt >= '0' && *fmt <= '9')
                wide = wide * 10 + (*fmt++ - '0');
        }
        if (*fmt == '.') {
            fmt++;
            prec = 0;
            if (*fmt == '*') {
                prec = (int)WORD();
                fmt++;
            } else {
                while (*fmt >= '0' && *fmt <= '9')
                    prec = prec * 10 + (*fmt++ - '0');
            }
        }
        for (;; fmt++) {
            if (*fmt == 'h')
                shrt = 1;
            else if (fmt[0] == 'I' && fmt[1] == '6' && fmt[2] == '4') {
                wide64 = 1;
                fmt += 2;
            } else if (*fmt != 'l' && *fmt != 'L')
                break;
        }
        c = *fmt;
        if (!c)
            break;
        fmt++;
        switch (c) {
        case 'd': case 'i': case 'u': case 'x': case 'X': case 'o': case 'p': {
            unsigned long long v;
            int len, isneg = 0, base = c == 'x' || c == 'X' || c == 'p' ? 16 : c == 'o' ? 8 : 10;
            const char *set = c == 'x' ? "0123456789abcdef" : "0123456789ABCDEF";
            char *t = text + sizeof text;
            v = WORD();
            if (wide64)
                v |= (unsigned long long)WORD() << 32;
            if (c == 'd' || c == 'i') {
                long long q = wide64 ? (long long)v : shrt ? (short)v : (int)(uint32_t)v;
                isneg = q < 0;
                v = isneg ? 0ull - (unsigned long long)q : (unsigned long long)q;
                strcpy(sign, isneg ? "-" : plus ? "+" : space ? " " : "");
            } else if (shrt) {
                v &= 0xffff;
            }
            if (c == 'p')
                prec = 8;
            if (alt && v && base == 16)
                strcpy(sign, c == 'x' ? "0x" : "0X");
            if (prec >= 0)
                zero = 0;
            for (len = 0; v; v /= (unsigned)base, len++)
                *--t = set[v % (unsigned)base];
            for (; len < (prec < 0 ? 1 : prec) && t > text; len++)
                *--t = '0';
            if (alt && base == 8 && (!len || *t != '0')) {
                *--t = '0';
                len++;
            }
            put_field(&s, sign, t, len, wide, left, zero);
            break;
        }
        case 'c':
            text[0] = (char)WORD();
            put_field(&s, "", text, 1, wide, left, zero);
            break;
        case 's': {
            const char *t = (const char *)ref_ptr(WORD());
            int len = 0;
            if (!t)
                t = "(null)";
            while ((prec < 0 || len < prec) && t[len])
                len++;
            put_field(&s, "", t, len, wide, left, zero);
            break;
        }
        case 'e': case 'E': case 'f': case 'g': case 'G': {
            uint32_t h[2];
            double v;
            int len;
            h[0] = WORD();
            h[1] = WORD();
            memcpy(&v, h, 8);
            strcpy(sign, signbit(v) ? "-" : plus ? "+" : space ? " " : "");
            len = float_text(text, sizeof text, v, c, prec, alt);
            put_field(&s, sign, text, len, wide, left, zero);
            break;
        }
        case 'n':
            *(int *)ref_ptr(WORD()) = (int)s.n;
            break;
        default:                          /* %% and anything else stands for itself */
            put(&s, c);
        }
    }
#undef WORD
    if (s.n < s.cap)
        s.to[s.n] = 0;
    return s.n;
}

int crt_format(char *out, const char *fmt, const uint32_t *words, int n)
{
    return (int)format(out, (size_t)-1, fmt, words, n);
}

int ff7_vsprintf(crt_ptr out, crt_ptr fmt, crt_ptr args)
{
    return (int)format(out, (size_t)-1, fmt, (const uint32_t *)args.p, -1);
}

int crt_fprint(int file, const char *fmt, const uint32_t *words, int n)
{
    size_t len = format(NULL, 0, fmt, words, n);
    char *t = (char *)malloc(len + 1);
    int r;
    format(t, len + 1, fmt, words, n);
    r = ff7_fwrite((const void *)t, 1, (int)len, file);
    free(t);
    return r;
}

/* ---- memory and strings ------------------------------------------------------------------------ */
int ff7_malloc(int n)
{
    void *p = n < 0 ? NULL : ff7_alloc((size_t)n);
    if (p)
        memset(p, 0, (size_t)n);
    return ref_bits(p);
}

int crt_calloc(int n, int size)
{
    return n < 0 || size < 0 ? 0 : ref_bits(::ff7_calloc((size_t)n, (size_t)size));
}

int ff7_free(int p)
{
    ::ff7_free(ref_ptr((uint32_t)p));
    return 0;
}

int ff7_memcpy(crt_ptr to, crt_ptr from, unsigned n)
{
    memmove(to.p, from.p, n);
    return ref_bits(to.p);
}

int ff7_memset(crt_ptr to, int v, unsigned n)
{
    memset(to.p, v, n);
    return ref_bits(to.p);
}

static int sign_of(int v) { return v < 0 ? -1 : v > 0; }

int ff7_memcmp(crt_ptr a, crt_ptr b, unsigned n) { return sign_of(memcmp(a.p, b.p, n)); }
unsigned ff7_strlen(crt_ptr s) { return (unsigned)strlen(s); }

int ff7_strcpy(crt_ptr to, crt_ptr from)
{
    memmove(to.p, from.p, strlen(from) + 1);
    return ref_bits(to.p);
}

int ff7_strcat(crt_ptr to, crt_ptr from)
{
    memmove((char *)to.p + strlen(to), from.p, strlen(from) + 1);
    return ref_bits(to.p);
}

int ff7_strcmp(crt_ptr a, crt_ptr b) { return sign_of(strcmp(a, b)); }

int ff7_strncpy(crt_ptr to, crt_ptr from, int n)
{
    char *t = to;
    const char *f = from;
    for (; n > 0 && *f; n--)
        *t++ = *f++;
    for (; n > 0; n--)
        *t++ = 0;
    return ref_bits(to.p);
}

int ff7_strncmp(crt_ptr a, crt_ptr b, int n) { return n <= 0 ? 0 : sign_of(strncmp(a, b, (size_t)n)); }

int ff7_tolower(int c) { return c >= 'A' && c <= 'Z' ? c + 32 : c; }
int ff7_toupper(int c) { return c >= 'a' && c <= 'z' ? c - 32 : c; }
int ff7_isdigit(int c) { return c >= '0' && c <= '9' ? 4 : 0; }
int ff7_isspace(int c) { return c == ' ' || (c >= 9 && c <= 13) ? 8 : 0; }

int ff7__strcmpi(crt_ptr a, crt_ptr b)
{
    const unsigned char *p = bytes(a), *q = bytes(b);
    int c, d;
    do {
        c = ff7_tolower(*p++);
        d = ff7_tolower(*q++);
    } while (c && c == d);
    return c - d;
}

int ff7_atoi(crt_ptr s)
{
    const char *p = s;
    unsigned v = 0;
    int neg = 0;
    while (ff7_isspace((unsigned char)*p))
        p++;
    if (*p == '-' || *p == '+')
        neg = *p++ == '-';
    while (*p >= '0' && *p <= '9')
        v = v * 10 + (unsigned)(*p++ - '0');
    return (int)(neg ? 0u - v : v);
}

double ff7_atof(crt_ptr s)
{
    const char *p = s, *q;
    while (ff7_isspace((unsigned char)*p))
        p++;
    q = p + (*p == '-' || *p == '+');
    /* strtod also knows hexadecimal and "inf"; the original's did not */
    if (!((*q >= '0' && *q <= '9') || *q == '.') || (q[0] == '0' && (q[1] | 0x20) == 'x'))
        return 0;
    return strtod(p, NULL);
}

int ff7__itoa(int v, crt_ptr out, int radix)
{
    char t[40], *p = t + sizeof t, *o = out;
    unsigned u = radix == 10 && v < 0 ? 0u - (unsigned)v : (unsigned)v;
    if (radix < 2 || radix > 36)
        radix = 10;
    do {
        *--p = "0123456789abcdefghijklmnopqrstuvwxyz"[u % (unsigned)radix];
        u /= (unsigned)radix;
    } while (u);
    if (radix == 10 && v < 0)
        *o++ = '-';
    memcpy(o, p, (size_t)(t + sizeof t - p));
    o[t + sizeof t - p] = 0;
    return ref_bits(out.p);
}

static void part(const crt_ptr &to, const char *from, const char *end, size_t cap)
{
    size_t n = (size_t)(end - from);
    if (!to.p)
        return;
    if (n > cap)
        n = cap;
    memmove(to.p, from, n);
    ((char *)to.p)[n] = 0;
}

int ff7__splitpath(crt_ptr path, crt_ptr drive, crt_ptr dir, crt_ptr name, crt_ptr ext)
{
    const char *p = path, *q, *cut, *dot = 0;
    const char *d = p;
    if (p[0] && p[1] == ':')
        d = p + 2;
    part(drive, p, d, 2);
    for (cut = q = d; *q; q++) {
        if (*q == '/' || *q == '\\') {
            cut = q + 1;
            dot = 0;
        } else if (*q == '.')
            dot = q;
    }
    if (!dot)
        dot = q;
    part(dir, d, cut, 255);
    part(name, cut, dot, 255);
    part(ext, dot, q, 255);
    return 0;
}

int ff7__makepath(crt_ptr out, crt_ptr drive, crt_ptr dir, crt_ptr name, crt_ptr ext)
{
    char *o = out;
    const char *t;
    if ((t = drive) != 0 && *t) {
        *o++ = *t;
        *o++ = ':';
    }
    if ((t = dir) != 0 && *t) {
        while (*t)
            *o++ = *t++;
        if (o[-1] != '/' && o[-1] != '\\')
            *o++ = '\\';
    }
    if ((t = name) != 0)
        while (*t)
            *o++ = *t++;
    if ((t = ext) != 0 && *t) {
        if (*t != '.')
            *o++ = '.';
        while (*t)
            *o++ = *t++;
    }
    *o = 0;
    return 0;
}

/* ---- numbers ------------------------------------------------------------------------------------- */
static uint32_t s_seed = 1;

int ff7_srand(int seed)
{
    s_seed = (uint32_t)seed;
    return 0;
}

int ff7_rand(void)
{
    s_seed = s_seed * 214013u + 2531011u;
    return (int)(s_seed >> 16 & 0x7fff);
}

/* the scene of a battle draws between two of its steps without changing the row (gfx/scene_tick.cpp) */
extern "C" uint32_t os_rand_state(void) { return s_seed; }
extern "C" void os_files_ahead(ahead_part *part) { part(&s_seed, sizeof s_seed); }
extern "C" void os_rand_set(uint32_t seed) { s_seed = seed; }

typedef int (*compare_fn)(int, int);           /* called by its address: it takes refs */

static void swap(char *a, char *b, size_t n)
{
    if (a != b)
        while (n--) {
            char t = *a;
            *a++ = *b;
            *b++ = t;
        }
}

/* Visual C++'s own: what is equal ends up in the order the original drew it in */
int ff7_qsort(crt_ptr base, int n, int size, int compare)
{
    compare_fn cmp = (compare_fn)ref_ptr((uint32_t)compare);
    char *lo, *hi, *a, *b, *lows[32], *highs[32];
    size_t w = (size_t)size;
    int sp = 0;
    if (n < 2 || size <= 0)
        return 0;
    lo = base;
    hi = lo + w * (size_t)(n - 1);
    for (;;) {
        size_t count = (size_t)(hi - lo) / w + 1;
        if (count <= 8) {
            char *h, *p, *top;
            for (h = hi; h > lo; h -= w) {
                top = lo;
                for (p = lo + w; p <= h; p += w)
                    if (cmp(REF(p), REF(top)) > 0)
                        top = p;
                swap(top, h, w);
            }
        } else {
            swap(lo + count / 2 * w, lo, w);
            a = lo;
            b = hi + w;
            for (;;) {
                do
                    a += w;
                while (a <= hi && cmp(REF(a), REF(lo)) <= 0);
                do
                    b -= w;
                while (b > lo && cmp(REF(b), REF(lo)) >= 0);
                if (b < a)
                    break;
                swap(a, b, w);
            }
            swap(lo, b, w);
            if (b - 1 - lo >= hi - a) {
                if (lo + w < b) {
                    lows[sp] = lo;
                    highs[sp++] = b - w;
                }
                if (a < hi) {
                    lo = a;
                    continue;
                }
            } else {
                if (a < hi) {
                    lows[sp] = a;
                    highs[sp++] = hi;
                }
                if (lo + w < b) {
                    hi = b - w;
                    continue;
                }
            }
        }
        if (!sp--)
            return 0;
        lo = lows[sp];
        hi = highs[sp];
    }
}

double ff7_acos(double x) { return acos(x); }
double ff7_asin(double x) { return asin(x); }
double ff7_atan(double x) { return atan(x); }
double ff7_atan2(double y, double x) { return atan2(y, x); }
double ff7_cos(double x) { return cos(x); }
double ff7_cosh(double x) { return cosh(x); }
double ff7_exp(double x) { return exp(x); }
double ff7_fabs(double x) { return fabs(x); }
double ff7_fmod(double x, double y) { return fmod(x, y); }
double ff7_log10(double x) { return log10(x); }
double ff7_pow(double x, double y) { return pow(x, y); }
double ff7_sin(double x) { return sin(x); }
double ff7_sinh(double x) { return sinh(x); }
double ff7_sqrt(double x) { return sqrt(x); }
double ff7_tan(double x) { return tan(x); }
double ff7_tanh(double x) { return tanh(x); }

/* ---- files ------------------------------------------------------------------------------------------ */
#define FIRST 16                          /* 0, 1 and 2 are not files here, and the game closes 0 */
#define FILES 64

struct file {
    FILE *f;
    char *path;                           /* what was opened, and whether to write, for a quick save */
    int   writes;
    int   text, end;                      /* end: a text file's Ctrl-Z was read */
    int   last;                           /* 'r' or 'w': C wants a seek between the two */
};
static file s_file[FILES];
static int  s_lock;                       /* the table's: two of the game's threads open files */

static void table_lock(void)
{
    while (__atomic_exchange_n(&s_lock, 1, __ATOMIC_ACQUIRE))
        host_sleep_ms(0);
}
static void table_unlock(void) { __atomic_store_n(&s_lock, 0, __ATOMIC_RELEASE); }

static file *file_at(int h)
{
    ahead_bar();
    return h >= FIRST && h < FIRST + FILES && s_file[h - FIRST].f ? &s_file[h - FIRST] : 0;
}

static int file_new(const char *path, const char *mode, int text)
{
    int i, dir = 0;
    FILE *f;
    ahead_bar();
    if (os_there(path, &dir) && dir)
        return -1;
    f = fopen(path, mode);
    if (!f)
        return -1;
    table_lock();
    for (i = 0; i < FILES && s_file[i].f; i++)
        ;
    if (i < FILES) {
        file g = { f, strdup(path), mode[0] != 'r' || strchr(mode, '+') != 0, text, 0, 0 };
        s_file[i] = g;
    }
    table_unlock();
    if (i == FILES) {
        fclose(f);
        ff7_log("files: %d are open already; %s is not", FILES, path);
        return -1;
    }
    return FIRST + i;
}

static void turn(file *f, int to)
{
    if (f->last && f->last != to)
        seek64(f->f, 0, SEEK_CUR);
    f->last = to;
}

static int text_char(file *f)
{
    int c, d;
    if (f->end)
        return -1;
    c = getc(f->f);
    if (c == 26) {
        f->end = 1;
        return -1;
    }
    if (c == '\r') {
        d = getc(f->f);
        if (d == '\n')
            return d;
        if (d != EOF)
            ungetc(d, f->f);
    }
    return c;
}

static size_t file_write(file *f, const unsigned char *p, size_t n)
{
    size_t i;
    turn(f, 'w');
    if (!f->text)
        return fwrite(p, 1, n, f->f);
    for (i = 0; i < n; i++)
        if ((p[i] == '\n' && putc('\r', f->f) == EOF) || putc(p[i], f->f) == EOF)
            break;
    return i;
}

static int file_close(int h)
{
    file *f = file_at(h);
    FILE *c;
    if (!f)
        return -1;
    c = f->f;
    table_lock();
    f->f = 0;
    free(f->path);
    f->path = 0;
    table_unlock();
    return fclose(c) ? -1 : 0;
}

int ff7_fopen(crt_ptr path, crt_ptr mode)
{
    const char *m = mode;
    char real[1100], native[4] = "";
    int text = !strchr(m, 'b'), plus = strchr(m, '+') != 0, h;
    if (m[0] == 'r' && !plus) {
        if (!ff7_path(path, 0, real, sizeof real))
            return 0;
    } else if (!os_path_out(path, m[0] != 'w', real, sizeof real))
        return 0;
    snprintf(native, sizeof native, "%cb%s", m[0], plus ? "+" : "");
    h = file_new(real, native, text);
    return h < 0 ? 0 : h;
}

int ff7_fclose(int h) { return file_close(h); }

int ff7_fread(crt_ptr to, int size, int n, int h)
{
    file *f = file_at(h);
    size_t all = (size_t)(size > 0 ? size : 0) * (size_t)(n > 0 ? n : 0), i;
    unsigned char *t = bytes(to);
    if (!f || !all)
        return 0;
    turn(f, 'r');
    if (!f->text)
        return (int)(fread(t, 1, all, f->f) / (size_t)size);
    for (i = 0; i < all; i++) {
        int c = text_char(f);
        if (c < 0)
            break;
        t[i] = (unsigned char)c;
    }
    return (int)(i / (size_t)size);
}

int ff7_fwrite(crt_ptr from, int size, int n, int h)
{
    file *f = file_at(h);
    size_t all = (size_t)(size > 0 ? size : 0) * (size_t)(n > 0 ? n : 0);
    if (!f || !all)
        return 0;
    return (int)(file_write(f, bytes(from), all) / (size_t)size);
}

int ff7_fgets(crt_ptr to, int n, int h)
{
    file *f = file_at(h);
    char *t = to;
    int i = 0;
    if (!f || n <= 0)
        return 0;
    turn(f, 'r');
    while (i < n - 1) {
        int c = f->text ? text_char(f) : getc(f->f);
        if (c < 0)
            break;
        t[i++] = (char)c;
        if (c == '\n')
            break;
    }
    if (!i && n > 1)
        return 0;
    t[i] = 0;
    return ref_bits(to.p);
}

int ff7_fseek(int h, int at, int from)
{
    file *f = file_at(h);
    if (!f || from < 0 || from > 2)
        return -1;
    f->end = 0;
    f->last = 0;
    return seek64(f->f, at, from == 0 ? SEEK_SET : from == 1 ? SEEK_CUR : SEEK_END) ? -1 : 0;
}

int ff7_ftell(int h)
{
    file *f = file_at(h);
    return f ? (int)tell64(f->f) : -1;
}

/* the flags as Visual C++ numbers them */
#define O_WRITE  3                        /* _O_WRONLY or _O_RDWR */
#define O_APPEND_ 8
#define O_CREATE 0x100
#define O_CUT    0x200
#define O_NEW    0x400
#define O_TEXT_  0x4000

int ff7__open(crt_ptr path, int flags, int)
{
    char real[1100];
    const char *mode = "rb";
    int text = !!(flags & O_TEXT_), dir = 0;
    if (!(flags & O_WRITE)) {
        if (!ff7_path(path, 0, real, sizeof real))
            return -1;
    } else {
        if (!os_path_out(path, !(flags & O_CUT), real, sizeof real))
            return -1;
        if (os_there(real, &dir)) {
            if (dir || (flags & (O_CREATE | O_NEW)) == (O_CREATE | O_NEW))
                return -1;
            mode = flags & O_CUT ? "w+b" : flags & O_APPEND_ ? "a+b" : "r+b";
        } else if (flags & O_CREATE)
            mode = "w+b";
        else
            return -1;
    }
    return file_new(real, mode, text);
}

int ff7__close(int fd) { return file_close(fd); }

int ff7__read(int fd, crt_ptr to, unsigned n)
{
    file *f = file_at(fd);
    unsigned char *t = bytes(to);
    size_t got, i, o;
    if (!f)
        return -1;
    turn(f, 'r');
    if (f->end)
        return 0;
    got = fread(t, 1, n, f->f);
    if (!got && ferror(f->f)) {
        clearerr(f->f);
        return -1;
    }
    if (!f->text)
        return (int)got;
    for (i = o = 0; i < got; i++) {       /* n counts the file's bytes, before \r\n becomes \n */
        if (t[i] == 26) {
            f->end = 1;
            break;
        }
        if (t[i] == '\r') {
            if (i + 1 < got) {
                if (t[i + 1] == '\n')
                    continue;
            } else {
                int c = getc(f->f);
                if (c == '\n') {
                    t[o++] = '\n';
                    continue;
                }
                if (c != EOF)
                    ungetc(c, f->f);
            }
        }
        t[o++] = t[i];
    }
    return (int)o;
}

int ff7__write(int fd, crt_ptr from, unsigned n)
{
    file *f = file_at(fd);
    size_t k;
    if (!f)
        return -1;
    if (n && !bytes(from)) {              /* the sprite shapes' missing colours: the original writes nothing, */
        static const unsigned char none[256] = {0};    /* so what follows is read back 8 bytes out of step. Zeros keep it in step */
        for (k = 0; k < n; k += sizeof none)
            if (!file_write(f, none, n - k < sizeof none ? n - k : sizeof none))
                return -1;
        return (int)n;
    }
    k = file_write(f, bytes(from), n);
    return !k && n ? -1 : (int)k;
}

int ff7__lseek(int fd, int at, int from) { return ff7_fseek(fd, at, from) ? -1 : ff7_ftell(fd); }
int ff7__tell(int fd) { return ff7_ftell(fd); }

int ff7__filelength(int fd)
{
    file *f = file_at(fd);
    long long at, end;
    if (!f)
        return -1;
    at = tell64(f->f);
    seek64(f->f, 0, SEEK_END);
    end = tell64(f->f);
    seek64(f->f, at, SEEK_SET);
    f->last = 0;
    return (int)end;
}

/* the install is never changed: only what is in the save folder can be taken away or renamed */
int ff7__unlink(crt_ptr path)
{
    ahead_bar();
    char real[1100];
    int dir;
    return os_path_save(path, real, sizeof real) && os_there(real, &dir) && !dir && !remove(real) ? 0 : -1;
}

int ff7_rename(crt_ptr from, crt_ptr to)
{
    ahead_bar();
    char a[1100], b[1100];
    if (!os_path_save(from, a, sizeof a) || !os_there(a, NULL)) {
        ff7_log("files: %s is not in the save folder; not renamed", (char *)from.p);
        return -1;
    }
    return ff7_path(to, 1, b, sizeof b) && !os_there(b, NULL) && host_rename(a, b) ? 0 : -1;
}

int ff7__mkdir(crt_ptr path)
{
    ahead_bar();
    char real[1100];
    if (ff7_path(path, 0, real, sizeof real) || !ff7_path(path, 1, real, sizeof real) || os_there(real, NULL))
        return -1;
    return host_mkdir(real) ? 0 : -1;
}

int ff7__chdir(crt_ptr path)
{
    ahead_bar();
    return os_chdir(path) ? 0 : -1;
}

int ff7__getcwd(crt_ptr out, int cap)
{
    const char *c = os_cwd();
    int n = (int)strlen(c) + 1;
    if (n > cap)
        return 0;
    memcpy(out.p, c, (size_t)n);
    return ref_bits(out.p);
}

int ff7_GetCurrentDirectoryA(int cap, crt_ptr out)
{
    int n = (int)strlen(os_cwd());
    return ff7__getcwd(out, cap) ? n : n + 1;
}

/* ---- a folder's files ---------------------------------------------------------------------------- */
struct entry { char name[260]; int dir, size; };
struct finder { entry *e; int n, at; };
static finder s_find[16];

struct find_info {                        /* _finddata_t */
    int  attrib, made, read, written, size;
    char name[260];
};

static int wild(const char *p, const char *s)
{
    if (!strcmp(p, "*.*"))
        return 1;
    for (; *p; p++, s++) {
        if (*p == '*') {
            do
                if (wild(p + 1, s))
                    return 1;
            while (*s++);
            return 0;
        }
        if (!*s || (*p != '?' && ff7_tolower((unsigned char)*p) != ff7_tolower((unsigned char)*s)))
            return 0;
    }
    return !*s;
}

static int by_name(const void *a, const void *b)
{
    return ff7__strcmpi((const void *)((const entry *)a)->name, (const void *)((const entry *)b)->name);
}

int ff7__findfirst(crt_ptr pattern, crt_ptr info)
{
    ahead_bar();
    char dir[1100], real[1100];
    const char *last, *name;
    host_dir *d;
    finder f = { 0, 0, 0 };
    int is_dir = 0, h;
    uint64_t size = 0;
    os_split(pattern, dir, sizeof dir, &last);
    if (!ff7_path(dir[0] ? dir : ".", 0, real, sizeof real) || !(d = host_dir_open(real)))
        return -1;
    while ((name = host_dir_next(d, &is_dir, &size)) != 0) {
        entry *e;
        if (!strcmp(name, ".") || !strcmp(name, "..") || strlen(name) >= sizeof f.e->name || !wild(last, name))
            continue;
        if (f.n % 32 == 0)
            f.e = (entry *)realloc(f.e, ((size_t)f.n + 32) * sizeof *f.e);
        e = &f.e[f.n++];
        strcpy(e->name, name);
        e->dir = is_dir;
        e->size = (int)size;
    }
    host_dir_close(d);
    if (!f.n)
        return -1;
    qsort(f.e, (size_t)f.n, sizeof *f.e, by_name);      /* as Windows lists them */
    table_lock();
    for (h = 0; h < 16 && s_find[h].e; h++)
        ;
    if (h < 16)
        s_find[h] = f;
    table_unlock();
    if (h == 16) {
        free(f.e);
        return -1;
    }
    ff7__findnext(h + 1, info);
    return h + 1;
}

int ff7__findnext(int h, crt_ptr info)
{
    ahead_bar();
    finder *f = h >= 1 && h <= 16 ? &s_find[h - 1] : 0;
    find_info *o = (find_info *)info.p;
    entry *e;
    if (!f || !f->e || f->at >= f->n)
        return -1;
    e = &f->e[f->at++];
    o->attrib = e->dir ? 0x10 : 0x20;
    o->made = o->read = o->written = 0;
    o->size = e->size;
    strcpy(o->name, e->name);
    return 0;
}

int ff7__findclose(int h)
{
    ahead_bar();
    finder *f = h >= 1 && h <= 16 ? &s_find[h - 1] : 0;
    finder none = { 0, 0, 0 };
    if (!f || !f->e)
        return -1;
    free(f->e);
    table_lock();
    *f = none;
    table_unlock();
    return 0;
}

/* ---- open files in a quick save ----------------------------------------------------------------------
 * The archives stay open for the whole game. A phone gives the app's folders other places from one start
 * to the next, so a path is kept by the folder it is under. */
static const char *folder(int i) { return i == 0 ? ff7_data_dir() : i == 1 ? host_save_dir() : host_resource_dir(); }

static void quick_path(quick_io *q, char *path, size_t cap)
{
    char rest[1100];
    int in = 3, n;
    if (q->saving)
        for (in = 0; in < 3; in++) {
            const char *d = folder(in);
            size_t k = d ? strlen(d) : 0;
            if (k && !strncmp(path, d, k)) {
                snprintf(rest, sizeof rest, "%s", path + k);
                break;
            }
        }
    if (q->saving && in == 3)
        snprintf(rest, sizeof rest, "%s", path);
    in = quick_int(q, in);
    n = quick_int(q, (int)strlen(rest));
    if (n < 0 || n >= (int)sizeof rest) {
        q->bad = 1;
        return;
    }
    quick_bytes(q, rest, (size_t)n);
    if (!q->saving) {
        rest[n] = 0;
        snprintf(path, cap, "%s%s", in < 3 && folder(in) ? folder(in) : "", rest);
    }
}

extern "C" void os_files_quick(quick_io *q)
{
    char path[1100];
    int i;
    snprintf(path, sizeof path, "%s", os_cwd());
    quick_bytes(q, path, sizeof path);
    if (!q->saving) {
        os_chdir(path);
        for (i = 0; i < 16; i++)
            ff7__findclose(i + 1);
    }
    quick_bytes(q, &s_seed, sizeof s_seed);
    for (i = 0; i < FILES; i++) {
        file *f = &s_file[i];
        long long at = f->f ? (long long)tell64(f->f) : 0;
        int there, text, end, writes;
        if (q->saving && f->f && f->writes)
            fflush(f->f);
        else if (!q->saving && f->f)
            file_close(FIRST + i);
        there = quick_int(q, f->f != 0);
        if (!there)
            continue;
        text = quick_int(q, f->text);
        end = quick_int(q, f->end);
        writes = quick_int(q, f->writes);
        quick_bytes(q, &at, sizeof at);
        if (q->saving)
            snprintf(path, sizeof path, "%s", f->path ? f->path : "");
        quick_path(q, path, sizeof path);
        if (q->saving || q->bad)
            continue;
        file g = { fopen(path, writes ? "r+b" : "rb"), strdup(path), writes, text, end, 0 };
        if (!g.f) {
            ff7_log("files: %s was open in the quick save and is not there now", path);
            free(g.path);
            continue;
        }
        seek64(g.f, at, SEEK_SET);
        *f = g;
    }
}

/* ---- time, threads, the end ---------------------------------------------------------------------- */
int ff7_time(crt_ptr out)
{
    const char *fixed = getenv("FF7_TIME");      /* for checks: the rolls begin the same in each run */
    int t = fixed ? atoi(fixed) : (int)time(NULL);
    if (out.p)
        *(int *)out.p = t;
    return t;
}

int ff7_clock(void) { return ff7_timeGetTime(); }
int ff7_timeGetTime(void) { return (int)(ff7_game_ns() / 1000000u); }

int ff7_Sleep(int ms)
{
    ahead_must_show();
    host_sleep_ms((uint32_t)ms);
    return 0;
}

struct thread_start { void (*fn)(int); int arg; };

static int thread_main(void *p)
{
    thread_start s = *(thread_start *)p;
    free(p);
    s.fn(s.arg);
    return 0;
}

int ff7__beginthread(int fn, int stack, int arg)
{
    ahead_must_show();
    static int s_count;
    thread_start *s = (thread_start *)malloc(sizeof *s);
    s->fn = (void (*)(int))ref_ptr((uint32_t)fn);
    s->arg = arg;
    if (os_thread(thread_main, s, (size_t)(unsigned)stack))
        return __atomic_add_fetch(&s_count, 1, __ATOMIC_RELAXED);
    free(s);
    return -1;
}

int ff7__endthread(void)
{
    os_thread_end();
    return 0;
}

static void (*s_last[32])();
static int s_lasts;

int ff7_atexit(void (*fn)())
{
    if (s_lasts == 32)
        return -1;
    s_last[s_lasts++] = fn;
    return 0;
}

extern "C" void os_atexit_run(void)       /* the last given goes first */
{
    while (s_lasts)
        s_last[--s_lasts]();
}

/* ---- Windows ---------------------------------------------------------------------------------------- */
int ff7_lstrlenA(crt_ptr s) { return s.p ? (int)strlen(s) : 0; }

int ff7_SetRect(crt_ptr rect, int left, int top, int right, int bottom)
{
    int r[4] = { left, top, right, bottom };
    memcpy(rect.p, r, sizeof r);
    return 1;
}

int ff7_OutputDebugStringA(crt_ptr s)
{
    ff7_log("%s", (char *)s.p);
    return 0;
}

int ff7_MessageBoxA(int, crt_ptr text, crt_ptr caption, int)
{
    host_message_box(text, caption.p ? (const char *)caption : HOST_APP_NAME);
    return 1;
}

int ff7_LoadLibraryA(crt_ptr) { return 0; }
int ff7_GetProcAddress(int, crt_ptr) { return 0; }
