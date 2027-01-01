/* files.c: files and folders by UTF-8 path, on POSIX and Windows (files.h). */
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

#include "files.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <dirent.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <unistd.h>
#endif

void su_err(char *err, size_t errlen, const char *fmt, ...)
{
    va_list ap;
    if (!err || !errlen)
        return;
    va_start(ap, fmt);
    vsnprintf(err, errlen, fmt, ap);
    va_end(ap);
}

void su_join(char *out, size_t n, const char *a, const char *b)
{
    size_t la = strlen(a);
    if (la && (a[la - 1] == '/' || a[la - 1] == '\\'))
        snprintf(out, n, "%s%s", a, b);
    else
        snprintf(out, n, "%s%c%s", a, SU_SEP, b);
}

#ifdef _WIN32
static wchar_t *wide(const char *s)
{
    int n = MultiByteToWideChar(CP_UTF8, 0, s, -1, NULL, 0);
    wchar_t *w = malloc(sizeof(wchar_t) * (size_t)(n > 0 ? n : 1));
    if (w)
        MultiByteToWideChar(CP_UTF8, 0, s, -1, w, n > 0 ? n : 1);
    return w;
}

FILE *su_fopen(const char *path, const char *mode)
{
    wchar_t *wp = wide(path), *wm = wide(mode);
    FILE *f = wp && wm ? _wfopen(wp, wm) : NULL;
    free(wp);
    free(wm);
    return f;
}

int su_seek(FILE *f, uint64_t off) { return _fseeki64(f, (long long)off, SEEK_SET) == 0; }

uint64_t su_file_size(const char *path)
{
    WIN32_FILE_ATTRIBUTE_DATA a;
    wchar_t *w = wide(path);
    int ok = w && GetFileAttributesExW(w, GetFileExInfoStandard, &a);
    free(w);
    return ok && !(a.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
        ? ((uint64_t)a.nFileSizeHigh << 32 | a.nFileSizeLow) : 0;
}

static DWORD attrs(const char *path)
{
    wchar_t *w = wide(path);
    DWORD a = w ? GetFileAttributesW(w) : INVALID_FILE_ATTRIBUTES;
    free(w);
    return a;
}

int su_is_dir(const char *path)
{
    DWORD a = attrs(path);
    return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY);
}

int su_exists(const char *path) { return attrs(path) != INVALID_FILE_ATTRIBUTES; }

static int mkdir1(const char *path)
{
    wchar_t *w = wide(path);
    int ok = w && (CreateDirectoryW(w, NULL) || GetLastError() == ERROR_ALREADY_EXISTS);
    free(w);
    return ok;
}

int su_rename(const char *from, const char *to)
{
    wchar_t *a = wide(from), *b = wide(to);
    int ok = 0;
    /* (a virus scanner may still be reading what was just written: it has three seconds for it) */
    for (int i = 0; a && b && !ok && i < 15; i++) {
        DWORD e;
        ok = MoveFileExW(a, b, MOVEFILE_REPLACE_EXISTING) != 0;
        e = ok ? 0 : GetLastError();
        if (!ok && e != ERROR_ACCESS_DENIED && e != ERROR_SHARING_VIOLATION)
            break;
        if (!ok)
            Sleep(200);
    }
    free(a);
    free(b);
    return ok;
}

void su_abspath(char *out, size_t n, const char *path)
{
    wchar_t *w = wide(path), full[2048];
    DWORD k = w ? GetFullPathNameW(w, 2048, full, NULL) : 0;
    free(w);
    if (!k || k >= 2048 || !WideCharToMultiByte(CP_UTF8, 0, full, -1, out, (int)n, NULL, NULL))
        snprintf(out, n, "%s", path);
}

int su_same_place(const char *a, const char *b)
{
    char x[SU_PATH], y[SU_PATH];
    wchar_t *p, *q;
    int same;
    su_abspath(x, sizeof x, a);
    su_abspath(y, sizeof y, b);
    p = wide(x);
    q = wide(y);
    same = p && q && _wcsicmp(p, q) == 0;
    free(p);
    free(q);
    return same;
}

int su_rmtree(const char *path)
{
    char pat[2048], child[2048];
    WIN32_FIND_DATAW fd;
    HANDLE h;
    wchar_t *w;
    int ok = 1;
    DWORD a = attrs(path);
    if (a == INVALID_FILE_ATTRIBUTES)
        return 1;
    if (!(a & FILE_ATTRIBUTE_DIRECTORY)) {
        w = wide(path);
        SetFileAttributesW(w, FILE_ATTRIBUTE_NORMAL);
        ok = DeleteFileW(w) != 0;
        free(w);
        return ok;
    }
    su_join(pat, sizeof pat, path, "*");
    w = wide(pat);
    h = FindFirstFileW(w, &fd);
    free(w);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            char name[1024];
            if (!wcscmp(fd.cFileName, L".") || !wcscmp(fd.cFileName, L".."))
                continue;
            WideCharToMultiByte(CP_UTF8, 0, fd.cFileName, -1, name, sizeof name, NULL, NULL);
            su_join(child, sizeof child, path, name);
            ok &= su_rmtree(child);
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    w = wide(path);
    ok &= RemoveDirectoryW(w) != 0;
    free(w);
    return ok;
}

uint64_t su_free_space(const char *dir)
{
    ULARGE_INTEGER n;
    wchar_t *w = wide(dir);
    int ok = w && GetDiskFreeSpaceExW(w, &n, NULL, NULL);
    free(w);
    return ok ? n.QuadPart : 0;
}

int su_each_file(const char *dir, const char *prefix, int (*fn)(void *, const char *, const char *), void *ctx)
{
    char pat[2048], path[2048], full[1024];
    WIN32_FIND_DATAW fd;
    HANDLE h;
    wchar_t *w;
    int ok = 1;
    su_join(pat, sizeof pat, dir, "*");
    w = wide(pat);
    h = FindFirstFileW(w, &fd);
    free(w);
    if (h == INVALID_HANDLE_VALUE)
        return 0;
    do {
        char name[1024];
        if (!wcscmp(fd.cFileName, L".") || !wcscmp(fd.cFileName, L".."))
            continue;
        WideCharToMultiByte(CP_UTF8, 0, fd.cFileName, -1, name, sizeof name, NULL, NULL);
        su_join(path, sizeof path, dir, name);
        snprintf(full, sizeof full, "%s%s", prefix, name);
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            strncat(full, "/", sizeof full - strlen(full) - 1);
            ok = su_each_file(path, full, fn, ctx);
        } else {
            ok = fn(ctx, path, full);
        }
    } while (ok && FindNextFileW(h, &fd));
    FindClose(h);
    return ok;
}

#else
/* "fd:12": a file that is open already, as a phone gives it; it stays open */
static int given(const char *path) { return strncmp(path, "fd:", 3) == 0 ? atoi(path + 3) : -1; }

FILE *su_fopen(const char *path, const char *mode)
{
    int fd = given(path);
    FILE *f;
    if (fd < 0)
        return fopen(path, mode);
    if ((fd = dup(fd)) < 0)
        return NULL;
    if ((f = fdopen(fd, mode)) == NULL)
        close(fd);
    else
        rewind(f);
    return f;
}

int su_seek(FILE *f, uint64_t off) { return fseeko(f, (off_t)off, SEEK_SET) == 0; }

uint64_t su_file_size(const char *path)
{
    struct stat st;
    int fd = given(path);
    return (fd < 0 ? stat(path, &st) : fstat(fd, &st)) == 0 && S_ISREG(st.st_mode) ? (uint64_t)st.st_size : 0;
}

int su_is_dir(const char *path)
{
    struct stat st;
    return stat(path, &st) == 0 && S_ISDIR(st.st_mode);
}

int su_exists(const char *path)
{
    struct stat st;
    return lstat(path, &st) == 0;
}

static int mkdir1(const char *path) { return mkdir(path, 0755) == 0 || su_is_dir(path); }
int su_rename(const char *from, const char *to) { return rename(from, to) == 0; }

void su_abspath(char *out, size_t n, const char *path)
{
    char d[2048];
    if (path[0] == '/' || !getcwd(d, sizeof d))
        snprintf(out, n, "%s", path);
    else
        su_join(out, n, d, path);
}

int su_same_place(const char *a, const char *b)
{
    struct stat x, y;
    return strcmp(a, b) == 0 || (stat(a, &x) == 0 && stat(b, &y) == 0 && x.st_dev == y.st_dev && x.st_ino == y.st_ino);
}

int su_rmtree(const char *path)
{
    struct stat st;
    DIR *d;
    struct dirent *e;
    int ok = 1;
    if (lstat(path, &st) != 0)
        return 1;
    if (!S_ISDIR(st.st_mode))
        return unlink(path) == 0;
    if ((d = opendir(path)) != NULL) {
        while ((e = readdir(d)) != NULL) {
            char child[2048];
            if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, ".."))
                continue;
            su_join(child, sizeof child, path, e->d_name);
            ok &= su_rmtree(child);
        }
        closedir(d);
    }
    return ok & (rmdir(path) == 0);
}

uint64_t su_free_space(const char *dir)
{
    struct statvfs v;
    return statvfs(dir, &v) == 0 ? (uint64_t)v.f_bavail * v.f_frsize : 0;
}

int su_each_file(const char *dir, const char *prefix, int (*fn)(void *, const char *, const char *), void *ctx)
{
    DIR *d = opendir(dir);
    struct dirent *e;
    int ok = 1;
    if (!d)
        return 0;
    while (ok && (e = readdir(d)) != NULL) {
        char path[2048], full[1024];
        if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, ".."))
            continue;
        su_join(path, sizeof path, dir, e->d_name);
        if (su_is_dir(path)) {
            snprintf(full, sizeof full, "%s%s/", prefix, e->d_name);
            ok = su_each_file(path, full, fn, ctx);
        } else {
            snprintf(full, sizeof full, "%s%s", prefix, e->d_name);
            ok = fn(ctx, path, full);
        }
    }
    closedir(d);
    return ok;
}

#endif

int su_mkdirs(const char *path)
{
    char p[2048];
    size_t i, n;
    snprintf(p, sizeof p, "%s", path);
    n = strlen(p);
    for (i = 1; i < n; i++) {
        if (p[i] == '/' || p[i] == '\\') {
            char c = p[i];
#ifdef _WIN32
            if (i == 2 && p[1] == ':')
                continue;                       /* C:\ */
#endif
            p[i] = 0;
            if (!su_is_dir(p) && !mkdir1(p))
                return 0;
            p[i] = c;
        }
    }
    return su_is_dir(p) || mkdir1(p);
}

int su_write_file(const char *path, const void *p, size_t n)
{
    FILE *f = su_fopen(path, "wb");
    int ok;
    if (!f)
        return 0;
    ok = fwrite(p, 1, n, f) == n;
    return (fclose(f) == 0) & ok;
}

void *su_read_file(const char *path, size_t *n)
{
    uint64_t sz = su_file_size(path);
    FILE *f;
    void *p;
    if (!sz || sz > ((uint64_t)1 << 31) || !(f = su_fopen(path, "rb")))
        return NULL;
    p = malloc((size_t)sz);
    if (p && fread(p, 1, (size_t)sz, f) != (size_t)sz) {
        free(p);
        p = NULL;
    }
    fclose(f);
    if (p && n)
        *n = (size_t)sz;
    return p;
}
