/* apk.c: the files inside the app's package, read where they lie.
 *
 * The game's data is more than a gigabyte. Unpacked at the first start it would be on the phone twice,
 * and the player would wait for it; Android's own way to it (AAssetManager) is no FILE. But the package
 * is a zip file in which package_android.sh stores the data as it is, so a file of it is a stretch of
 * the package. This reads the zip's list at the start, and the linker (build.sh: --wrap) sends the
 * program's fopen and stat here first: what lies under APK_ROOT is a stretch of the package, and
 * everything else goes on to the system. Nothing else of the program knows of it. */
#define _GNU_SOURCE                      /* funopen */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "apk.h"

typedef struct entry {
    const char *name;                         /* without assets/ */
    uint32_t head, size;                      /* where its header is in the package; its bytes */
} entry;

static int    s_fd = -1;
static entry *s_e;                            /* by name */
static int    s_n;

FILE *__real_fopen(const char *path, const char *mode);
int   __real_stat(const char *path, struct stat *st);
FILE *__wrap_fopen(const char *path, const char *mode);
int   __wrap_stat(const char *path, struct stat *st);

static uint32_t u16(const uint8_t *p) { return p[0] | (uint32_t)p[1] << 8; }
static uint32_t u32(const uint8_t *p) { return u16(p) | u16(p + 2) << 16; }

static int whole(void *to, size_t n, off64_t at)
{
    char *p = (char *)to;
    while (n) {
        ssize_t k = pread64(s_fd, p, n, at);
        if (k < 0 && errno == EINTR)
            continue;
        if (k <= 0)
            return 0;
        p += k;
        at += k;
        n -= (size_t)k;
    }
    return 1;
}

static int by_name(const void *a, const void *b) { return strcmp(((const entry *)a)->name, ((const entry *)b)->name); }

int apk_open(const char *package)
{
    static const char assets[] = "assets/";
    const size_t na = sizeof assets - 1;
    uint8_t *tail = NULL, *list = NULL, *p, *end;
    off64_t all;
    size_t nt, i, nlist, count;
    s_fd = open(package, O_RDONLY | O_CLOEXEC);
    if (s_fd < 0 || (all = lseek64(s_fd, 0, SEEK_END)) < 22)
        return 0;
    /* the end record: the last thing in the file but for a comment */
    nt = all < 65557 ? (size_t)all : 65557;
    tail = (uint8_t *)malloc(nt);
    if (!tail || !whole(tail, nt, all - (off64_t)nt))
        goto out;
    for (i = nt - 22; u32(tail + i) != 0x06054b50u; i--)
        if (!i)
            goto out;
    count = u16(tail + i + 10);
    nlist = u32(tail + i + 12);
    list = (uint8_t *)malloc(nlist + 1);
    s_e = (entry *)calloc(count + 1, sizeof *s_e);
    if (!list || !s_e || !whole(list, nlist, u32(tail + i + 16)))
        goto out;
    /* (the names stay where they are in the list, each ended by the first byte of what follows it, which
     * has been read by then) */
    for (p = list, end = list + nlist; count-- && end - p >= 46 && u32(p) == 0x02014b50u;) {
        size_t n = u16(p + 28), more = u16(p + 30) + u16(p + 32);
        uint32_t how = u16(p + 10), size = u32(p + 24), head = u32(p + 42);
        char *name = (char *)p + 46;
        if ((size_t)(end - p) < 46 + n + more)
            break;
        p += 46 + n + more;
        if (n <= na || memcmp(name, assets, na) || name[n - 1] == '/')
            continue;
        if (how) {
            fprintf(stderr, "host: %.*s is compressed in the package and cannot be read\n", (int)n, name);
            continue;
        }
        memmove(name - 1, name, n);           /* room for its end */
        name[n - 1] = 0;
        s_e[s_n].name = name - 1 + na;
        s_e[s_n].head = head;
        s_e[s_n++].size = size;
    }
    qsort(s_e, (size_t)s_n, sizeof *s_e, by_name);
    list = NULL;                              /* (the names are in it) */
out:
    free(tail);
    free(list);
    return s_n;
}

/* path under APK_ROOT: what follows it, NULL when it is another file's */
static const char *under(const char *path)
{
    const size_t n = sizeof APK_ROOT - 1;
    if (!path || strncmp(path, APK_ROOT, n) || (path[n] && path[n] != '/'))
        return NULL;
    for (path += n; *path == '/'; path++)
        ;
    return path;
}

/* the first entry whose name is not before the n letters of name */
static int first(const char *name, size_t n)
{
    int a = 0, b = s_n;
    while (a < b) {
        int m = (a + b) / 2;
        if (strncmp(s_e[m].name, name, n) < 0)
            a = m + 1;
        else
            b = m;
    }
    return a;
}

static const entry *file(const char *name)
{
    int i = first(name, strlen(name) + 1);
    return i < s_n && !strcmp(s_e[i].name, name) ? &s_e[i] : NULL;
}

/* the folder's first entry, or -1; *n is the length of its name with the slash. */
static int folder(const char *name, size_t *n)
{
    char with[1100];
    size_t k = strlen(name);
    int i;
    while (k && name[k - 1] == '/')
        k--;
    if (k + 2 > sizeof with)
        return -1;
    memcpy(with, name, k);
    if (k)
        with[k++] = '/';
    with[k] = 0;
    *n = k;
    i = first(with, k);
    return i < s_n && !strncmp(s_e[i].name, with, k) ? i : -1;
}

int apk_is_dir(const char *path)
{
    size_t n;
    path = under(path);
    return path && folder(path, &n) >= 0;
}

const char *apk_next(const char *path, int *at, char *name, size_t cap, int *is_dir, uint64_t *size)
{
    size_t n, k;
    int from, i;
    const char *rest, *slash;
    path = under(path);
    if (!path || (from = folder(path, &n)) < 0)
        return NULL;
    i = from + *at;
    if (i >= s_n || strncmp(s_e[i].name, s_e[from].name, n))
        return NULL;
    rest = s_e[i].name + n;
    slash = strchr(rest, '/');
    k = slash ? (size_t)(slash - rest) : strlen(rest);
    if (k >= cap)
        k = cap - 1;
    memcpy(name, rest, k);
    name[k] = 0;
    if (is_dir)
        *is_dir = slash != NULL;
    if (size)
        *size = slash ? 0 : s_e[i].size;
    i++;
    if (slash)                                /* past all that is in it */
        while (i < s_n && !strncmp(s_e[i].name, s_e[from].name, n) && !strncmp(s_e[i].name + n, rest, k + 1))
            i++;
    *at = i - from;
    return name;
}

/* ---- a stretch of the package as a FILE ------------------------------------------------- */
typedef struct part { off64_t from, size, at; } part;

static int part_read(void *c, char *to, int n)
{
    part *p = (part *)c;
    ssize_t k;
    if (n > p->size - p->at)
        n = (int)(p->size - p->at);
    if (n <= 0)
        return 0;
    do
        k = pread64(s_fd, to, (size_t)n, p->from + p->at);
    while (k < 0 && errno == EINTR);
    if (k > 0)
        p->at += k;
    return (int)k;
}

static fpos_t part_seek(void *c, fpos_t to, int from)
{
    part *p = (part *)c;
    to += from == SEEK_CUR ? p->at : from == SEEK_END ? p->size : 0;
    if (to < 0) {
        errno = EINVAL;
        return -1;
    }
    return p->at = to;
}

static int part_close(void *c)
{
    free(c);
    return 0;
}

FILE *__wrap_fopen(const char *path, const char *mode)
{
    const char *name = under(path);
    const entry *e;
    uint8_t head[30];
    part *p;
    FILE *f;
    if (!name)
        return __real_fopen(path, mode);
    if (mode[0] != 'r' || strchr(mode, '+')) {
        errno = EROFS;
        return NULL;
    }
    if (!(e = file(name))) {
        errno = ENOENT;
        return NULL;
    }
    if (!whole(head, sizeof head, e->head) || u32(head) != 0x04034b50u || !(p = (part *)calloc(1, sizeof *p))) {
        errno = EIO;
        return NULL;
    }
    p->from = (off64_t)e->head + 30 + u16(head + 26) + u16(head + 28);
    p->size = e->size;
    f = funopen(p, part_read, NULL, part_seek, part_close);
    if (!f)
        free(p);
    else
        setvbuf(f, NULL, _IOFBF, 32768);
    return f;
}

int __wrap_stat(const char *path, struct stat *st)
{
    const char *name = under(path);
    const entry *e;
    size_t n;
    if (!name)
        return __real_stat(path, st);
    memset(st, 0, sizeof *st);
    if ((e = file(name)) != NULL) {
        st->st_mode = S_IFREG | 0444;
        st->st_size = e->size;
        return 0;
    }
    if (folder(name, &n) >= 0) {
        st->st_mode = S_IFDIR | 0555;
        return 0;
    }
    errno = ENOENT;
    return -1;
}
