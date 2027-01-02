/* setup_android.c: the first launch's work (setup.c) for release/android's LaunchActivity.java and SetupActivity.java, which
 * have the screens and run it in a process of its own. The data is in the app's files that are left out of backups
 * (getNoBackupFilesDir), so that the saves, which are in its other files, still fit in one. */
#include <jni.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "files.h"
#include "setup.h"

#define JAVA(ret, name) JNIEXPORT ret JNICALL Java_com_strutb_ff7_##name

static char home[SU_PATH];
static JavaVM *vm;

bool setup_host_beside(char *out, size_t bytes) { (void)out, (void)bytes; return false; }

/* In the game's own process LaunchActivity has said it. Where the system brought the game back by itself, it is where every
 * app's is: the package's name is the process's. */
bool setup_host_system(char *out, size_t bytes)
{
    if (!home[0]) {
        char name[256] = "";
        FILE *f = fopen("/proc/self/cmdline", "rb");
        size_t n = f != NULL ? fread(name, 1, sizeof name - 1, f) : 0;

        if (f != NULL)
            fclose(f);
        name[n] = 0;
        if (!name[0])
            return false;
        snprintf(home, sizeof home, "/data/data/%s/no_backup", name);
    }
    snprintf(out, bytes, "%s", home);
    return true;
}

void setup_host_playing(void) {}

static void again(void *ok)
{
    char error[1024];

    *(bool *)ok = setup_work(NULL, false, NULL, NULL, NULL, error, sizeof error);
}

/* The game was started without its data being as it should: LaunchActivity sees to that, but the system can bring the game
 * back by itself after an update. Then it is made again; what needs the player waits for the next start. */
bool setup_host_screens(int todo)
{
    bool ok = todo == SETUP_ASK && setup_asked_for();

    if (todo == SETUP_RENEW)
        setup_thread(again, &ok, true);
    return ok;
}

static void take(JNIEnv *env, jstring j, char *out, size_t n)
{
    const char *s = j ? (*env)->GetStringUTFChars(env, j, NULL) : NULL;

    snprintf(out, n, "%s", s ? s : "");
    if (s)
        (*env)->ReleaseStringUTFChars(env, j, s);
}

static jobjectArray strings(JNIEnv *env, const char *const *s, int n)
{
    jobjectArray a = (*env)->NewObjectArray(env, n, (*env)->FindClass(env, "java/lang/String"), NULL);
    int i;

    for (i = 0; i < n; i++) {
        jstring one = (*env)->NewStringUTF(env, s[i]);

        (*env)->SetObjectArrayElement(env, a, i, one);
        (*env)->DeleteLocalRef(env, one);
    }
    return a;
}

/* what is to be done (setup.h: SETUP_ASK...); in: the app's folder for such files */
JAVA(jint, LaunchActivity_look)(JNIEnv *env, jclass cls, jstring in)
{
    (void)cls;
    take(env, in, home, sizeof home);
    setup_begin_phone(home);
    return setup_look();
}

/* the pages' words, the same as on the other systems, in the order that SetupActivity has them */
JAVA(jobjectArray, SetupActivity_words)(JNIEnv *env, jclass cls)
{
    char saves[1024];
    const char *k[] = { setup_ask_title(), setup_ask_text(), SETUP_WORK_TITLE, SETUP_AGAIN_TITLE, SETUP_OPEN_TEXT, SETUP_DONE_TITLE,
                        SETUP_DONE_TEXT, saves, setup_more_text(), SETUP_FAIL_TITLE,
                        SETUP_HERE_TEXT, setup_differs() ? SETUP_ANYWAY : "" };

    (void)cls;
    setup_saves_text(saves, sizeof saves);
    return strings(env, k, (int)(sizeof k / sizeof *k));
}

JAVA(jobjectArray, SetupActivity_file)(JNIEnv *env, jclass cls, jint row)
{
    const char *k[] = { setup_file_title(row), setup_file_adds(row), setup_file_md5(row) };

    (void)cls;
    return strings(env, k, 3);
}

JAVA(jboolean, SetupActivity_here)(JNIEnv *env, jclass cls, jint row) { (void)env, (void)cls; return setup_has(row); }
JAVA(jboolean, SetupActivity_adding)(JNIEnv *env, jclass cls) { (void)env, (void)cls; return setup_asked_for(); }
JAVA(void, SetupActivity_addNothing)(JNIEnv *env, jclass cls) { (void)env, (void)cls; setup_want_no_files(); }

JAVA(jint, SetupActivity_of)(JNIEnv *env, jclass cls, jstring path)
{
    char p[64];

    (void)cls;
    take(env, path, p, sizeof p);
    return setup_file_of(p);
}

JAVA(jboolean, SetupActivity_enough)(JNIEnv *env, jclass cls, jbooleanArray right, jbooleanArray checking)
{
    jboolean is[SETUP_FILES], under_way[SETUP_FILES];
    SetupChoice c = { 0 };
    int f;

    (void)cls;
    (*env)->GetBooleanArrayRegion(env, right, 0, SETUP_FILES, is);
    (*env)->GetBooleanArrayRegion(env, checking, 0, SETUP_FILES, under_way);
    for (f = 0; f < SETUP_FILES; f++) {
        c.chosen[f] = c.check[f].ok = is[f];
        c.checking[f] = under_way[f];
    }
    return setup_can_go(&c);
}

/* the n-th question about files that do not match: title, text, yes, no; null: there is no such one. Those of them that are
 * `unsure` can be tried */
JAVA(jobjectArray, SetupActivity_doubt)(JNIEnv *env, jclass cls, jint n, jbooleanArray unsure)
{
    jboolean is[SETUP_FILES];
    SetupChoice c = { 0 };
    SetupDoubt d;
    int f;

    (void)cls;
    (*env)->GetBooleanArrayRegion(env, unsure, 0, SETUP_FILES, is);
    for (f = 0; f < SETUP_FILES; f++)
        c.chosen[f] = c.check[f].may = is[f];
    if (!setup_doubt(&c, n, &d))
        return NULL;
    {
        const char *k[] = { d.title, d.text, d.yes, d.no };

        return strings(env, k, 4);
    }
}

typedef struct Reading { JNIEnv *env; jclass cls; jmethodID m; int row, percent; } Reading;

static void reading(void *ctx, double done)
{
    Reading *r = ctx;

    if ((int)(done * 100) != r->percent) {
        r->percent = (int)(done * 100);
        (*r->env)->CallStaticVoidMethod(r->env, r->cls, r->m, (jint)r->row, (jint)r->percent);
    }
}

/* what to say of it, with a "+" before it if it is right, a "?" if it is not and can be tried anyway */
JAVA(jstring, SetupActivity_check)(JNIEnv *env, jclass cls, jint row, jstring path, jstring name)
{
    Reading r = { env, cls, (*env)->GetStaticMethodID(env, cls, "reading", "(II)V"), row, -1 };
    SetupCheck c;
    char p[64], n[1024], said[4096];

    take(env, path, p, sizeof p);
    take(env, name, n, sizeof n);
    setup_check(p, row, &c, reading, &r, NULL);
    said[0] = c.ok ? '+' : '?';
    setup_check_text(row, n, &c, said + 1, sizeof said - 1);
    return (*env)->NewStringUTF(env, c.ok || c.may ? said : said + 1);
}

/* ---- the work, on a thread with the room it needs ---- */
typedef struct Work {
    jclass cls;
    int todo;
    char path[SETUP_FILES][64], error[1024];
    bool ok, anyway;
    JNIEnv *env;
    jmethodID progress;
} Work;

static volatile int cancelled;

static void progress(void *ctx, double f, const char *s)
{
    Work *w = ctx;
    jstring j = s ? (*w->env)->NewStringUTF(w->env, s) : NULL;

    (*w->env)->CallStaticVoidMethod(w->env, w->cls, w->progress, (jdouble)f, j);
    if (j)
        (*w->env)->DeleteLocalRef(w->env, j);
}

static void work_main(void *ctx)
{
    Work *w = ctx;
    const char *files[SETUP_FILES];
    int f;

    if ((*vm)->AttachCurrentThread(vm, &w->env, NULL) != JNI_OK)
        return;
    w->progress = (*w->env)->GetStaticMethodID(w->env, w->cls, "progress", "(DLjava/lang/String;)V");
    for (f = 0; f < SETUP_FILES; f++)
        files[f] = w->path[f];
    w->ok = setup_work(w->todo == SETUP_ASK ? files : NULL, w->anyway, progress, w, &cancelled, w->error, sizeof w->error);
    (*vm)->DetachCurrentThread(vm);
}

JAVA(void, SetupActivity_cancel)(JNIEnv *env, jclass cls) { (void)env, (void)cls; cancelled = 1; }

/* null when done, else why not. paths: "" for what was not chosen */
JAVA(jstring, SetupActivity_run)(JNIEnv *env, jclass cls, jint todo, jobjectArray paths, jboolean anyway)
{
    static Work w;
    int f;

    memset(&w, 0, sizeof w);
    w.todo = todo;
    w.anyway = anyway;
    w.cls = (*env)->NewGlobalRef(env, cls);
    for (f = 0; f < SETUP_FILES; f++)
        take(env, (*env)->GetObjectArrayElement(env, paths, f), w.path[f], sizeof w.path[f]);
    cancelled = 0;
    snprintf(w.error, sizeof w.error, "The system started no thread for it.");
    (*env)->GetJavaVM(env, &vm);
    setup_thread(work_main, &w, true);
    (*env)->DeleteGlobalRef(env, w.cls);
    return w.ok ? NULL : (*env)->NewStringUTF(env, w.error);
}
