/* host_posix.c: time, threads and files for POSIX systems (macOS, Linux). */
#define _GNU_SOURCE
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#include "host_common.h"
#if defined(__ANDROID__)
#include "../android/apk.h"             /* (files inside the package, beside the system's) */
#endif

/* ---- time --------------------------------------------------------------- */
static uint64_t ticks(void)
{
#ifdef __APPLE__
    return clock_gettime_nsec_np(CLOCK_UPTIME_RAW);      /* (its CLOCK_MONOTONIC has microseconds only) */
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000u + (uint64_t)ts.tv_nsec;
#endif
}

/* (without the time the game stood still while a phone's player was elsewhere) */
uint64_t host_ticks_ns(void) { return ticks() - (HOST_PHONE ? hostc_stood_ns() : 0); }

void host_sleep_ms(uint32_t ms)
{
    struct timespec ts;
    ts.tv_sec = ms / 1000;
    ts.tv_nsec = (long)(ms % 1000) * 1000000L;
    while (nanosleep(&ts, &ts) != 0 && errno == EINTR)
        ;
}

/* ---- threads -------------------------------------------------------------- */
struct host_mutex { pthread_mutex_t m; };
struct host_cond  { pthread_cond_t c; };
struct host_thread { pthread_t t; };

host_mutex *host_mutex_new(void)
{
    host_mutex *m = (host_mutex *)calloc(1, sizeof *m);
    pthread_mutexattr_t a;
    pthread_mutexattr_init(&a);
    pthread_mutexattr_settype(&a, PTHREAD_MUTEX_RECURSIVE);
    pthread_mutex_init(&m->m, &a);
    pthread_mutexattr_destroy(&a);
    return m;
}
void host_mutex_lock(host_mutex *m)   { pthread_mutex_lock(&m->m); }
void host_mutex_unlock(host_mutex *m) { pthread_mutex_unlock(&m->m); }
void host_mutex_free(host_mutex *m)
{
    if (m) {
        pthread_mutex_destroy(&m->m);
        free(m);
    }
}

host_cond *host_cond_new(void)
{
    host_cond *c = (host_cond *)calloc(1, sizeof *c);
#ifdef __APPLE__
    pthread_cond_init(&c->c, NULL);
#else
    {   /* a wait must not move with the wall clock */
        pthread_condattr_t a;
        pthread_condattr_init(&a);
        pthread_condattr_setclock(&a, CLOCK_MONOTONIC);
        pthread_cond_init(&c->c, &a);
        pthread_condattr_destroy(&a);
    }
#endif
    return c;
}

int host_cond_wait(host_cond *c, host_mutex *m, uint32_t timeout_ms)
{
    struct timespec ts;
    if (timeout_ms == 0xFFFFFFFFu) {
        pthread_cond_wait(&c->c, &m->m);
        return 0;
    }
#ifdef __APPLE__
    ts.tv_sec = timeout_ms / 1000;
    ts.tv_nsec = (long)(timeout_ms % 1000) * 1000000L;
    return pthread_cond_timedwait_relative_np(&c->c, &m->m, &ts) == ETIMEDOUT;
#else
    clock_gettime(CLOCK_MONOTONIC, &ts);
    ts.tv_sec += timeout_ms / 1000;
    ts.tv_nsec += (long)(timeout_ms % 1000) * 1000000L;
    if (ts.tv_nsec >= 1000000000L) {
        ts.tv_sec++;
        ts.tv_nsec -= 1000000000L;
    }
    return pthread_cond_timedwait(&c->c, &m->m, &ts) == ETIMEDOUT;
#endif
}

void host_cond_broadcast(host_cond *c) { pthread_cond_broadcast(&c->c); }
void host_cond_free(host_cond *c)
{
    if (c) {
        pthread_cond_destroy(&c->c);
        free(c);
    }
}

host_thread *host_thread_start(void *(*fn)(void *), void *arg)
{
    host_thread *t = (host_thread *)calloc(1, sizeof *t);
    if (pthread_create(&t->t, NULL, fn, arg) != 0) {
        free(t);
        return NULL;
    }
    pthread_detach(t->t);
    return t;
}

void host_thread_exit(void) { pthread_exit(NULL); }
uintptr_t host_thread_self(void) { return (uintptr_t)pthread_self(); }

void host_thread_interactive(void)
{
#ifdef __APPLE__
    pthread_set_qos_class_self_np(QOS_CLASS_USER_INTERACTIVE, 0);
#endif
}

uint64_t host_memory(void)
{
    const long pages = sysconf(_SC_PHYS_PAGES), size = sysconf(_SC_PAGESIZE);
    return pages > 0 && size > 0 ? (uint64_t)pages * (uint64_t)size : 0;
}

/* ---- files ------------------------------------------------------------------- */
struct host_dir { DIR *d; char path[1024]; int at; char name[256]; };

host_dir *host_dir_open(const char *path)
{
    DIR *d = opendir(path);
    host_dir *h;
#if defined(__ANDROID__)
    if (!d && !apk_is_dir(path))
        return NULL;
#else
    if (!d)
        return NULL;
#endif
    h = (host_dir *)calloc(1, sizeof *h);
    h->d = d;
    strncpy(h->path, path, sizeof h->path - 1);
    return h;
}

const char *host_dir_next(host_dir *h, int *is_dir, uint64_t *size)
{
    struct dirent *e;
    struct stat st;
    char full[2048];
#if defined(__ANDROID__)
    if (!h->d)
        return apk_next(h->path, &h->at, h->name, sizeof h->name, is_dir, size);
#endif
    while ((e = readdir(h->d)) != NULL) {
        snprintf(full, sizeof full, "%s/%s", h->path, e->d_name);
        if (stat(full, &st) != 0)
            continue;
        if (is_dir)
            *is_dir = S_ISDIR(st.st_mode);
        if (size)
            *size = (uint64_t)st.st_size;
        return e->d_name;
    }
    return NULL;
}

void host_dir_close(host_dir *h)
{
    if (h) {
        if (h->d)
            closedir(h->d);
        free(h);
    }
}

int host_mkdir(const char *path) { return mkdir(path, 0755) == 0 || errno == EEXIST; }
int host_rename(const char *from, const char *to) { return rename(from, to) == 0; }
