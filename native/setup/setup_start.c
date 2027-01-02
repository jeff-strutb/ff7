/* setup_start.c: the start of the program: everything in place, the screens, or neither for a script (setup.h). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "files.h"
#include "setup.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <pthread.h>
#endif

typedef struct Thread { void (*work)(void *); void *ctx; } Thread;

#ifdef _WIN32
static DWORD WINAPI run(LPVOID p)
{
    Thread t = *(Thread *)p;

    free(p);
    t.work(t.ctx);
    return 0;
}

bool setup_thread(void (*work)(void *), void *ctx, bool wait)
{
    Thread *t = malloc(sizeof *t);
    HANDLE thread;

    if (t == NULL) {
        return false;
    }
    *t = (Thread){ work, ctx };
    thread = CreateThread(NULL, SETUP_STACK, run, t, STACK_SIZE_PARAM_IS_A_RESERVATION, NULL);
    if (thread == NULL) {
        free(t);
        return false;
    }
    if (wait) {
        WaitForSingleObject(thread, INFINITE);
    }
    CloseHandle(thread);
    return true;
}
#else
static void *run(void *p)
{
    Thread t = *(Thread *)p;

    free(p);
    t.work(t.ctx);
    return NULL;
}

bool setup_thread(void (*work)(void *), void *ctx, bool wait)
{
    Thread *t = malloc(sizeof *t);
    pthread_attr_t room;
    pthread_t thread;
    bool ok;

    if (t == NULL) {
        return false;
    }
    *t = (Thread){ work, ctx };
    pthread_attr_init(&room);
    pthread_attr_setstacksize(&room, SETUP_STACK);
    ok = pthread_create(&thread, &room, run, t) == 0;
    pthread_attr_destroy(&room);
    if (!ok) {
        free(t);
    } else if (wait) {
        pthread_join(thread, NULL);
    } else {
        pthread_detach(thread);
    }
    return ok;
}
#endif

/* ---- a script's run ---- */
typedef struct Plain { const char *const *files; int percent; bool ok; char error[1024]; } Plain;

static bool anyway;

bool setup_told_anyway(void) { return anyway; }

static void say(void *ctx, double f, const char *what)
{
    Plain *p = ctx;

    if (what != NULL) {
        printf("%s\n", what);
    }
    if ((int)(f * 10) != p->percent) {
        p->percent = (int)(f * 10);
        printf("%d%%\n", p->percent * 10);
    }
    fflush(stdout);
}

static void plain_work(void *ctx)
{
    Plain *p = ctx;

    p->ok = setup_work(p->files, anyway, say, p, NULL, p->error, sizeof p->error);
}

static bool plain(const char *const given[SETUP_FILES], bool any)
{
    static const char *const words[] = { "ask", "renew", "ready", "stuck" };
    int todo = setup_look(), file;
    Plain p = { todo == SETUP_RENEW && !any ? NULL : given, -1, false, "" };
    SetupChoice choice = { 0 };

    printf("folder %s\nsaves %s\ntodo %s\n", setup_folder(), setup_saves(), words[todo]);
    if (todo == SETUP_STUCK) {
        printf("error %s\n", setup_trouble());
        return false;
    }
    if (todo == SETUP_READY && !any) {
        return true;
    }
    if (todo == SETUP_ASK && !any) {
        printf("error files are asked for\n");
        return false;
    }
    for (file = 0; any && file < SETUP_FILES; file++) {
        SetupCheck *check = &choice.check[file];
        char line[1024];

        if (given[file] != NULL) {
            setup_check(given[file], file, check, NULL, NULL, NULL);
            setup_check_text(file, setup_file_title(file), check, line, sizeof line);
            printf("%s\n", line);
            if (!check->ok && !(check->may && anyway)) {
                return false;
            }
            choice.chosen[file] = true;
        }
    }
    if (todo == SETUP_READY && !setup_can_go(&choice)) {
        printf("error this adds nothing by itself\n");
        return false;
    }
    if (!setup_thread(plain_work, &p, true) || !p.ok) {
        printf("error %s\n", p.error);
        return false;
    }
    printf("done\n");
    return true;
}

/* ---- */
bool setup_start(int argc, char **argv, int *status)
{
    const char *files[SETUP_FILES] = { NULL };
    char beside[SU_PATH], system[SU_PATH];
    bool script = false, any = false;
    int i, todo;

    for (i = 1; i < argc; i++) {
        script |= strcmp(argv[i], "--setup") == 0;
        anyway |= strcmp(argv[i], "--anyway") == 0;
        if (strcmp(argv[i], "--file") == 0 && i + 1 < argc) {
            int file = setup_file_of(argv[++i]);

            if (file >= 0) {
                files[file] = argv[i];
                any = true;
            } else if (script) {
                printf("error %s is none of the files\n", argv[i]);
                *status = 1;
                return false;
            }
        }
    }
    if (!setup_host_system(system, sizeof system) || strlen(system) >= sizeof system - 256) {
        printf("error the system names no folder of the player's own\n");
        *status = 1;
        return false;
    }
#ifdef SETUP_PHONE
    (void)beside;
    setup_begin_phone(system);
#else
    setup_begin(setup_host_beside(beside, sizeof beside) ? beside : NULL, system);
#endif
    if (script) {
        *status = plain(files, any) ? 0 : 1;
        fflush(stdout);
        return false;
    }
    todo = setup_look();
    if (todo != SETUP_READY && !setup_host_screens(todo)) {
        *status = 0;
        return false;
    }
    setup_playing();
    setup_host_playing();
    return true;
}
