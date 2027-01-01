/* files.h: files and folders by UTF-8 path on every system (files.c), and MD5 (md5.c). */
#ifndef SETUP_FILES_H
#define SETUP_FILES_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#ifdef _WIN32
#define SU_SEP '\\'
#else
#define SU_SEP '/'
#endif
enum { SU_PATH = 2048 };

/* These give 1 when it is done, else 0. */
FILE    *su_fopen(const char *path, const char *mode);
int      su_seek(FILE *f, uint64_t off);
uint64_t su_file_size(const char *path);                /* 0 when missing */
int      su_is_dir(const char *path);
int      su_exists(const char *path);
int      su_mkdirs(const char *path);                   /* and those it is in */
int      su_rmtree(const char *path);                   /* a file, or a folder with all in it */
int      su_rename(const char *from, const char *to);   /* over a file that is there */
int      su_write_file(const char *path, const void *p, size_t n);
void    *su_read_file(const char *path, size_t *n);     /* free() it; NULL when it is empty or cannot be read */
void     su_join(char *out, size_t n, const char *a, const char *b);
void     su_abspath(char *out, size_t n, const char *path);
int      su_same_place(const char *a, const char *b);   /* two paths of one folder */
/* fn for every file under dir: its path, and its name from dir on with '/' between; stops at the first 0 */
int      su_each_file(const char *dir, const char *prefix, int (*fn)(void *ctx, const char *path, const char *name),
                      void *ctx);
uint64_t su_free_space(const char *dir);                /* bytes; 0 when unknown */

#if defined(__MINGW32__) && !defined(__clang__)
void su_err(char *err, size_t errlen, const char *fmt, ...) __attribute__((format(gnu_printf, 3, 4)));
#else
void su_err(char *err, size_t errlen, const char *fmt, ...) __attribute__((format(printf, 3, 4)));
#endif

typedef struct su_md5 { uint32_t a, b, c, d; uint64_t len; uint8_t buf[64]; } su_md5;
void su_md5_init(su_md5 *m);
void su_md5_update(su_md5 *m, const void *p, size_t n);
void su_md5_final(su_md5 *m, uint8_t out[16]);
void su_md5_hex(const uint8_t d[16], char out[33]);
void su_md5_of(const void *p, size_t n, char out[33]);

#endif
