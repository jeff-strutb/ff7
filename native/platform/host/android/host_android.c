/* host_android.c: the Android host: a native activity, its surface for Vulkan, touch, a keyboard when
 * there is one, the game controllers, and AAudio out. Time, threads and files are host/posix's, what is
 * the same on iOS host/phone's, and the game's data, inside the package, apk.c's.
 *
 * Three threads: the system calls the activity on its own (only what is under "the activity's thread"
 * and "a message to the player" here runs there); the NDK's glue gives this host one that takes the
 * commands and the input (android_main); and the program (platform/main.c, ff7_program) has one, started
 * with the first surface.
 *
 * What no C interface gives is asked of the system's Java classes: the controllers' names and motors,
 * the bars hidden, the camera's cutout, the display's rate, what a key writes. The app has no Java of
 * its own.
 *
 * environment.txt in the app's own folder, where only the app itself and a debugger can write, may hold
 * lines NAME=VALUE for the environment: there is no other way to give them.
 *
 * Saves and settings: the app's own folder (FF7_SAVE). */
#include <aaudio/AAudio.h>
#include <android/asset_manager.h>
#include <android/configuration.h>
#include <android/log.h>
#include <android/native_activity.h>
#include <android/native_window.h>
#include <android/window.h>
#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <jni.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#define VK_NO_PROTOTYPES
#define VK_USE_PLATFORM_ANDROID_KHR
#include <vulkan/vulkan.h>

/* the glue is part of this file: the system's way in is ours, below, and goes on to the glue's */
#define ANativeActivity_onCreate glue_on_create
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wstrict-prototypes"
#include <android_native_app_glue.c>
#pragma clang diagnostic pop
#undef ANativeActivity_onCreate

#include "apk.h"
#include "../phone/phone.h"

#define TAG "ff7"

static struct android_app *s_app;
static char s_dir[1024];                /* the app's own folder */

/* ---- the system's Java classes --------------------------------------------------------- */
/* this thread's way to them: it stays joined until it ends, and has to leave then, or the system ends the
 * whole program as a crash */
static pthread_key_t s_joined;
static pthread_once_t s_join_once = PTHREAD_ONCE_INIT;
static void leave(void *vm) { (*(JavaVM *)vm)->DetachCurrentThread((JavaVM *)vm); }
static void join_init(void) { pthread_key_create(&s_joined, leave); }

static JNIEnv *java(void)
{
    JavaVM *vm = s_app->activity->vm;
    JNIEnv *e = NULL;
    if ((*vm)->GetEnv(vm, (void **)&e, JNI_VERSION_1_6) == JNI_OK)
        return e;
    if ((*vm)->AttachCurrentThread(vm, &e, NULL) != JNI_OK)
        return NULL;
    pthread_once(&s_join_once, join_init);
    pthread_setspecific(s_joined, vm);
    return e;
}

/* what was called may have thrown: 1, and forgotten */
static int threw(JNIEnv *e)
{
    if (!(*e)->ExceptionCheck(e))
        return 0;
    (*e)->ExceptionClear(e);
    return 1;
}

/* o's method called, by name: an object, a number, a float or nothing; 0 when it cannot be */
static jmethodID method(JNIEnv *e, jobject o, const char *name, const char *sig)
{
    jclass c = (*e)->GetObjectClass(e, o);
    jmethodID m = (*e)->GetMethodID(e, c, name, sig);
    (*e)->DeleteLocalRef(e, c);
    return threw(e) ? NULL : m;
}
static jobject call_object(JNIEnv *e, jobject o, const char *name, const char *sig, ...)
{
    jmethodID m = o ? method(e, o, name, sig) : NULL;
    jobject r;
    va_list ap;
    if (!m)
        return NULL;
    va_start(ap, sig);
    r = (*e)->CallObjectMethodV(e, o, m, ap);
    va_end(ap);
    return threw(e) ? NULL : r;
}
static int call_int(JNIEnv *e, jobject o, const char *name, const char *sig, ...)
{
    jmethodID m = o ? method(e, o, name, sig) : NULL;
    int r;
    va_list ap;
    if (!m)
        return 0;
    va_start(ap, sig);
    if (sig[strlen(sig) - 1] == 'Z')
        r = (*e)->CallBooleanMethodV(e, o, m, ap);
    else
        r = (*e)->CallIntMethodV(e, o, m, ap);
    va_end(ap);
    return threw(e) ? 0 : r;
}
static void call_void(JNIEnv *e, jobject o, const char *name, const char *sig, ...)
{
    jmethodID m = o ? method(e, o, name, sig) : NULL;
    va_list ap;
    if (!m)
        return;
    va_start(ap, sig);
    (*e)->CallVoidMethodV(e, o, m, ap);
    va_end(ap);
    threw(e);
}
static float call_float(JNIEnv *e, jobject o, const char *name)
{
    jmethodID m = o ? method(e, o, name, "()F") : NULL;
    float r = m ? (*e)->CallFloatMethod(e, o, m) : 0;
    return threw(e) ? 0 : r;
}

/* ---- a message to the player ------------------------------------------------------------- */
/* A dialog belongs to the activity's thread: that one shows it when something comes down this pipe */
static int s_ui[2] = { -1, -1 };
static const char *s_say, *s_title;
static _Atomic int s_asked;             /* 1: to be shown; 2: it is there; 3: there is none any more */
static jobject s_dialog;

static int ui_come(int fd, int events, void *user)
{
    JNIEnv *e = java();
    jobject b, d;
    jclass c;
    jmethodID make;
    char x[16];
    (void)events;
    (void)user;
    while (read(fd, x, sizeof x) > 0)
        ;
    if (atomic_load(&s_asked) != 1)
        return 1;
    if (!e || (*e)->PushLocalFrame(e, 32) != 0) {
        atomic_store(&s_asked, 3);
        return 1;
    }
    c = (*e)->FindClass(e, "android/app/AlertDialog$Builder");
    make = c ? (*e)->GetMethodID(e, c, "<init>", "(Landroid/content/Context;)V") : NULL;
    b = make ? (*e)->NewObject(e, c, make, s_app->activity->clazz) : NULL;
    if (threw(e))
        b = NULL;
    call_object(e, b, "setTitle", "(Ljava/lang/CharSequence;)Landroid/app/AlertDialog$Builder;", (*e)->NewStringUTF(e, s_title));
    call_object(e, b, "setMessage", "(Ljava/lang/CharSequence;)Landroid/app/AlertDialog$Builder;", (*e)->NewStringUTF(e, s_say));
    call_object(e, b, "setPositiveButton",
                "(Ljava/lang/CharSequence;Landroid/content/DialogInterface$OnClickListener;)Landroid/app/AlertDialog$Builder;",
                (*e)->NewStringUTF(e, "OK"), NULL);
    d = call_object(e, b, "show", "()Landroid/app/AlertDialog;");
    s_dialog = d ? (*e)->NewGlobalRef(e, d) : NULL;
    (*e)->PopLocalFrame(e, NULL);
    atomic_store(&s_asked, s_dialog ? 2 : 3);
    return 1;
}

static void ui_open(void)
{
    if (s_ui[0] < 0 && pipe2(s_ui, O_NONBLOCK | O_CLOEXEC) == 0)
        ALooper_addFd(ALooper_forThread(), s_ui[0], ALOOPER_POLL_CALLBACK, ALOOPER_EVENT_INPUT, ui_come, NULL);
}

static _Atomic int s_gone;              /* the activity is no more */

void host_message_box(const char *text, const char *caption)
{
    JNIEnv *e = java();
    __android_log_print(ANDROID_LOG_ERROR, TAG, "%s: %s", caption ? caption : HOST_APP_NAME, text ? text : "");
    if (!e || atomic_load(&s_gone) || s_dialog)
        return;
    s_say = text ? text : "";
    s_title = caption ? caption : HOST_APP_NAME;
    atomic_store(&s_asked, 1);
    if (write(s_ui[1], "x", 1) != 1)
        return;
    while (atomic_load(&s_asked) == 1 && !atomic_load(&s_gone))
        usleep(50000);
    while (s_dialog && !atomic_load(&s_gone) && call_int(e, s_dialog, "isShowing", "()Z"))
        usleep(100000);
    if (s_dialog)
        (*e)->DeleteGlobalRef(e, s_dialog);
    s_dialog = NULL;
}

/* ---- the activity's thread --------------------------------------------------------------- */
static _Atomic float s_rate;            /* the display's fastest, Hz */

/* the system's bars out of the way (a swipe at the edge shows them for a moment), and what it says of
 * the display */
static void dress(ANativeActivity *a)
{
    JNIEnv *e = a->env;
    jobject win, view, bars, wm, disp;
    jobjectArray modes;
    int i, n;
    if ((*e)->PushLocalFrame(e, 64) != 0) {
        threw(e);
        return;
    }
    win = call_object(e, a->clazz, "getWindow", "()Landroid/view/Window;");
    view = call_object(e, win, "getDecorView", "()Landroid/view/View;");
    if (a->sdkVersion >= 30) {
        bars = call_object(e, win, "getInsetsController", "()Landroid/view/WindowInsetsController;");
        call_void(e, bars, "setSystemBarsBehavior", "(I)V", 2);         /* shown for a moment by a swipe */
        call_void(e, bars, "hide", "(I)V", 1 | 2 | 4);                  /* status, navigation, caption */
    } else {
        call_void(e, view, "setSystemUiVisibility", "(I)V", 0x1706);    /* full screen, sticky */
    }
    wm = call_object(e, a->clazz, "getWindowManager", "()Landroid/view/WindowManager;");
    disp = call_object(e, wm, "getDefaultDisplay", "()Landroid/view/Display;");
    modes = (jobjectArray)call_object(e, disp, "getSupportedModes", "()[Landroid/view/Display$Mode;");
    n = modes ? (*e)->GetArrayLength(e, modes) : 0;
    for (i = 0; i < n; i++) {
        jobject m = (*e)->GetObjectArrayElement(e, modes, i);
        float hz = threw(e) ? 0 : call_float(e, m, "getRefreshRate");
        if (hz > atomic_load(&s_rate))
            atomic_store(&s_rate, hz);
        (*e)->DeleteLocalRef(e, m);
    }
    (*e)->PopLocalFrame(e, NULL);
}

static void (*s_glue_focus)(ANativeActivity *, int);
static void (*s_glue_resized)(ANativeActivity *, ANativeWindow *);
static void (*s_glue_config)(ANativeActivity *);

static void on_focus(ANativeActivity *a, int has)
{
    if (has)
        dress(a);
    s_glue_focus(a, has);
}
static void on_resized(ANativeActivity *a, ANativeWindow *w)
{
    dress(a);
    if (s_glue_resized)
        s_glue_resized(a, w);
}
static void on_config(ANativeActivity *a)
{
    dress(a);
    s_glue_config(a);
}

JNIEXPORT void ANativeActivity_onCreate(ANativeActivity *a, void *saved, size_t size);
JNIEXPORT void ANativeActivity_onCreate(ANativeActivity *a, void *saved, size_t size)
{
    ANativeActivity_setWindowFlags(a, AWINDOW_FLAG_KEEP_SCREEN_ON | AWINDOW_FLAG_FULLSCREEN, 0);
    phone_init();
    ui_open();
    glue_on_create(a, saved, size);
    s_glue_focus = a->callbacks->onWindowFocusChanged;
    s_glue_resized = a->callbacks->onNativeWindowResized;
    s_glue_config = a->callbacks->onConfigurationChanged;
    a->callbacks->onWindowFocusChanged = on_focus;
    a->callbacks->onNativeWindowResized = on_resized;
    a->callbacks->onConfigurationChanged = on_config;
}

/* ---- the game controllers ------------------------------------------------------------------- */
/* What they send comes with the input; which there are is asked of the system twice a second, in the
 * order of their numbers, which is the order they were connected in */
typedef struct Pad {
    int on, dev, kind;
    unsigned buttons;
    float x, y, rx, ry, lt, rt, hx, hy;
    char name[64];
    jobject motor;                      /* its Vibrator; NULL: it has none */
} Pad;
static Pad s_pad[HOST_PADS];
static jobject s_own;                   /* the phone's own Vibrator */
static pthread_mutex_t s_plock = PTHREAD_MUTEX_INITIALIZER;

static float larger(float a, float b) { return a > b ? a : b; }

#define SOURCE(s, kind) (((s) & (kind)) == (kind))

static int is_pad(int source) { return SOURCE(source, AINPUT_SOURCE_GAMEPAD) || SOURCE(source, AINPUT_SOURCE_JOYSTICK); }

/* v, a Vibrator, kept when there is a motor behind it */
static jobject motor_of(JNIEnv *e, jobject v)
{
    return v && call_int(e, v, "hasVibrator", "()Z") ? (*e)->NewGlobalRef(e, v) : NULL;
}

/* the places brought up to date (android_main's thread) */
static void pads_look(void)
{
    JNIEnv *e = java();
    jclass c;
    jmethodID ids, get;
    jintArray list;
    jint dev[64];
    int i, k, n;
    if (!e || (*e)->PushLocalFrame(e, 200) != 0)
        return;
    c = (*e)->FindClass(e, "android/view/InputDevice");
    ids = c ? (*e)->GetStaticMethodID(e, c, "getDeviceIds", "()[I") : NULL;
    get = c ? (*e)->GetStaticMethodID(e, c, "getDevice", "(I)Landroid/view/InputDevice;") : NULL;
    list = ids && get ? (jintArray)(*e)->CallStaticObjectMethod(e, c, ids) : NULL;
    if (threw(e) || !list) {
        (*e)->PopLocalFrame(e, NULL);
        return;
    }
    n = (*e)->GetArrayLength(e, list);
    n = n > 64 ? 64 : n;
    (*e)->GetIntArrayRegion(e, list, 0, n, dev);
    pthread_mutex_lock(&s_plock);
    for (i = 0; i < HOST_PADS; i++) {
        for (k = 0; k < n && dev[k] != s_pad[i].dev; k++)
            ;
        if (s_pad[i].on && k == n) {
            if (s_pad[i].motor)
                (*e)->DeleteGlobalRef(e, s_pad[i].motor);
            memset(&s_pad[i], 0, sizeof s_pad[i]);
        }
    }
    pthread_mutex_unlock(&s_plock);
    for (k = 0; k < n; k++) {
        jobject d;
        jstring name;
        Pad p;
        for (i = 0; i < HOST_PADS && !(s_pad[i].on && s_pad[i].dev == dev[k]); i++)
            ;                           /* (this thread alone changes which there are) */
        if (i < HOST_PADS)
            continue;
        d = (*e)->CallStaticObjectMethod(e, c, get, dev[k]);
        if (threw(e) || !d)
            continue;
        if (!call_int(e, d, "isVirtual", "()Z") && is_pad(call_int(e, d, "getSources", "()I"))) {
            memset(&p, 0, sizeof p);
            p.on = 1;
            p.dev = dev[k];
            /* (the system's tables name the buttons by where they are, Nintendo's too) */
            i = call_int(e, d, "getVendorId", "()I");
            p.kind = i == 0x054C ? HOST_PAD_PLAYSTATION : i == 0x057E ? HOST_PAD_NINTENDO : HOST_PAD_XBOX;
            name = (jstring)call_object(e, d, "getName", "()Ljava/lang/String;");
            if (name) {
                const char *s = (*e)->GetStringUTFChars(e, name, NULL);
                snprintf(p.name, sizeof p.name, "%s", s ? s : "");
                if (s)
                    (*e)->ReleaseStringUTFChars(e, name, s);
            }
            if (!p.name[0])
                strcpy(p.name, "Controller");
            for (i = 0; i < HOST_PADS && s_pad[i].on; i++)
                ;
            if (i < HOST_PADS) {
                p.motor = motor_of(e, call_object(e, d, "getVibrator", "()Landroid/os/Vibrator;"));
                pthread_mutex_lock(&s_plock);
                s_pad[i] = p;
                pthread_mutex_unlock(&s_plock);
            }
        }
        (*e)->DeleteLocalRef(e, d);
    }
    (*e)->PopLocalFrame(e, NULL);
}

/* under s_plock: device dev's place, or NULL */
static Pad *pad_of(int dev)
{
    int i;
    for (i = 0; i < HOST_PADS; i++)
        if (s_pad[i].on && s_pad[i].dev == dev)
            return &s_pad[i];
    return NULL;
}

/* the app is left: how the sticks and buttons move from now on is not told to it */
static void pads_rest(void)
{
    int i;
    pthread_mutex_lock(&s_plock);
    for (i = 0; i < HOST_PADS; i++) {
        Pad *p = &s_pad[i];
        p->buttons = 0;
        p->x = p->y = p->rx = p->ry = p->lt = p->rt = p->hx = p->hy = 0;
    }
    pthread_mutex_unlock(&s_plock);
}

static int pad_bit(int key)
{
    switch (key) {
    case AKEYCODE_BUTTON_A: return 0;
    case AKEYCODE_BUTTON_B: return 1;
    case AKEYCODE_BUTTON_X: return 2;
    case AKEYCODE_BUTTON_Y: return 3;
    case AKEYCODE_BUTTON_L1: return 4;
    case AKEYCODE_BUTTON_R1: return 5;
    case AKEYCODE_BUTTON_SELECT: return 6;
    case AKEYCODE_BUTTON_START: return 7;
    case AKEYCODE_BUTTON_THUMBL: return 8;
    case AKEYCODE_BUTTON_THUMBR: return 9;
    case AKEYCODE_BUTTON_L2: return 10;
    case AKEYCODE_BUTTON_R2: return 11;
    case AKEYCODE_DPAD_UP: return 12;
    case AKEYCODE_DPAD_RIGHT: return 13;
    case AKEYCODE_DPAD_DOWN: return 14;
    case AKEYCODE_DPAD_LEFT: return 15;
    }
    return -1;
}

/* the controller in place i; i < 0: the first there is */
static int pad_read(int i, host_pad *o)
{
    Pad p;
    memset(o, 0, sizeof *o);
    o->pov = -1;
    if (i >= HOST_PADS)
        return 0;
    pthread_mutex_lock(&s_plock);
    if (i < 0)
        for (i = 0; i < HOST_PADS - 1 && !s_pad[i].on; i++)
            ;
    p = s_pad[i];
    pthread_mutex_unlock(&s_plock);
    if (!p.on)
        return 0;
    o->x = p.x;
    o->y = p.y;
    o->z = larger(p.rt, p.buttons >> 11 & 1) - larger(p.lt, p.buttons >> 10 & 1);
    o->rx = p.rx;
    o->ry = p.ry;
    o->buttons = p.buttons;
    if (p.lt > 0.5f) o->buttons |= 1u << 10;
    if (p.rt > 0.5f) o->buttons |= 1u << 11;
    if (p.hy < -0.5f) o->buttons |= 1u << 12;
    if (p.hx > 0.5f) o->buttons |= 1u << 13;
    if (p.hy > 0.5f) o->buttons |= 1u << 14;
    if (p.hx < -0.5f) o->buttons |= 1u << 15;
    o->pov = hostc_pov(o->buttons);
    return 1;
}

int host_pad_read(host_pad *o) { return pad_read(-1, o); }
int host_pad_read_at(int i, host_pad *o) { return pad_read(i < 0 ? HOST_PADS : i, o); }

int host_pad_kind(int i)
{
    int r;
    if (i < 0 || i >= HOST_PADS)
        return HOST_PAD_XBOX;
    pthread_mutex_lock(&s_plock);
    r = s_pad[i].kind;
    pthread_mutex_unlock(&s_plock);
    return r;
}

int host_pad_there(int i)
{
    int r;
    if (i < 0 || i >= HOST_PADS)
        return 0;
    pthread_mutex_lock(&s_plock);
    r = s_pad[i].on;
    pthread_mutex_unlock(&s_plock);
    return r;
}

int host_pad_name(int i, char *buf, int n)
{
    int r;
    if (i < 0 || i >= HOST_PADS || n <= 0)
        return 0;
    pthread_mutex_lock(&s_plock);
    r = s_pad[i].on;
    if (r)
        snprintf(buf, (size_t)n, "%s", s_pad[i].name);
    pthread_mutex_unlock(&s_plock);
    return r;
}

/* a Vibrator on, until it is told otherwise, or off */
static void vibrate(JNIEnv *e, jobject motor, int on)
{
    jclass c;
    jmethodID make;
    jlongArray times;
    jobject effect;
    static const jlong second[2] = { 0, 1000 };         /* no rest, a second of it, and again from there */
    if (!on) {
        call_void(e, motor, "cancel", "()V");
        return;
    }
    if ((*e)->PushLocalFrame(e, 8) != 0) {
        threw(e);
        return;
    }
    c = (*e)->FindClass(e, "android/os/VibrationEffect");
    make = c ? (*e)->GetStaticMethodID(e, c, "createWaveform", "([JI)Landroid/os/VibrationEffect;") : NULL;
    times = make ? (*e)->NewLongArray(e, 2) : NULL;
    if (times) {
        (*e)->SetLongArrayRegion(e, times, 0, 2, second);
        effect = (*e)->CallStaticObjectMethod(e, c, make, times, 0);
        if (!threw(e) && effect)
            call_void(e, motor, "vibrate", "(Landroid/os/VibrationEffect;)V", effect);
    }
    threw(e);
    (*e)->PopLocalFrame(e, NULL);
}

int host_pad_rumble(int i, int on)
{
    JNIEnv *e = java();
    jobject motor = NULL;
    if (!e || i < 0 || i >= HOST_PADS)
        return 0;
    pthread_mutex_lock(&s_plock);
    if (s_pad[i].motor)
        motor = (*e)->NewLocalRef(e, s_pad[i].motor);
    pthread_mutex_unlock(&s_plock);
    if (!motor)
        return 0;
    vibrate(e, motor, on);
    (*e)->DeleteLocalRef(e, motor);
    return 1;
}

int host_rumble(int on)
{
    JNIEnv *e = java();
    if (!e || !s_own)
        return 0;
    vibrate(e, s_own, on);
    return 1;
}

/* the phone's own motor, looked for once */
static void own_motor(void)
{
    JNIEnv *e = java();
    jstring s;
    if (!e)
        return;
    s = (*e)->NewStringUTF(e, "vibrator");
    s_own = motor_of(e, call_object(e, s_app->activity->clazz, "getSystemService",
                                    "(Ljava/lang/String;)Ljava/lang/Object;", s));
    (*e)->DeleteLocalRef(e, s);
}

/* ---- the system's keyboard ------------------------------------------------------------------ */
/* It writes to the activity's view, which takes no text, and so what is typed comes as keys (on_key) */
static _Atomic int s_text;              /* 1: asked for; 2: and it was seen */

static jobject decor(JNIEnv *e)
{
    return call_object(e, call_object(e, s_app->activity->clazz, "getWindow", "()Landroid/view/Window;"),
                       "getDecorView", "()Landroid/view/View;");
}

void host_text(int on)
{
    JNIEnv *e;
    jobject imm, token;
    if (on) {
        atomic_store(&s_text, 1);
        ANativeActivity_showSoftInput(s_app->activity, ANATIVEACTIVITY_SHOW_SOFT_INPUT_FORCED);
        return;
    }
    if (!atomic_exchange(&s_text, 0) || !(e = java()) || (*e)->PushLocalFrame(e, 16) != 0)
        return;
    imm = call_object(e, s_app->activity->clazz, "getSystemService", "(Ljava/lang/String;)Ljava/lang/Object;",
                      (*e)->NewStringUTF(e, "input_method"));
    token = call_object(e, decor(e), "getWindowToken", "()Landroid/os/IBinder;");
    if (token)
        call_int(e, imm, "hideSoftInputFromWindow", "(Landroid/os/IBinder;I)Z", token, 0);
    (*e)->PopLocalFrame(e, NULL);
}

/* the player may put it away: looked for twice a second, where the system tells */
static void text_look(void)
{
    JNIEnv *e;
    int up, was = atomic_load(&s_text);
    if (!was || s_app->activity->sdkVersion < 30 || !(e = java()) || (*e)->PushLocalFrame(e, 16) != 0)
        return;
    up = call_int(e, call_object(e, decor(e), "getRootWindowInsets", "()Landroid/view/WindowInsets;"), "isVisible", "(I)Z", 8);
    (*e)->PopLocalFrame(e, NULL);
    if (up && was == 1)
        atomic_compare_exchange_strong(&s_text, &was, 2);
    else if (!up && was == 2 && atomic_compare_exchange_strong(&s_text, &was, 0))
        hostc_text(0);
}

/* ---- input ---------------------------------------------------------------------------------- */
static void key_event(int k, int down)
{
    static const struct { short key; unsigned char vk, dik; } t[] = {
        { AKEYCODE_ESCAPE, 0x1B }, { AKEYCODE_ENTER, 0x0D }, { AKEYCODE_NUMPAD_ENTER, 0x0D, 0x9C }, { AKEYCODE_SPACE, 0x20 },
        { AKEYCODE_TAB, 0x09 }, { AKEYCODE_DEL, 0x08 }, { AKEYCODE_FORWARD_DEL, 0x2E }, { AKEYCODE_INSERT, 0x2D },
        { AKEYCODE_DPAD_LEFT, 0x25 }, { AKEYCODE_DPAD_UP, 0x26 }, { AKEYCODE_DPAD_RIGHT, 0x27 }, { AKEYCODE_DPAD_DOWN, 0x28 },
        { AKEYCODE_SHIFT_LEFT, 0x10 }, { AKEYCODE_SHIFT_RIGHT, 0x10, 0x36 }, { AKEYCODE_CTRL_LEFT, 0x11 },
        { AKEYCODE_CTRL_RIGHT, 0x11, 0x9D }, { AKEYCODE_ALT_LEFT, 0x12 }, { AKEYCODE_ALT_RIGHT, 0x12, 0xB8 },
        { AKEYCODE_MOVE_HOME, 0x24 }, { AKEYCODE_MOVE_END, 0x23 }, { AKEYCODE_PAGE_UP, 0x21 }, { AKEYCODE_PAGE_DOWN, 0x22 },
        { AKEYCODE_GRAVE, 0xC0 }, { AKEYCODE_MINUS, 0xBD }, { AKEYCODE_EQUALS, 0xBB }, { AKEYCODE_LEFT_BRACKET, 0xDB },
        { AKEYCODE_RIGHT_BRACKET, 0xDD }, { AKEYCODE_BACKSLASH, 0xDC }, { AKEYCODE_SEMICOLON, 0xBA },
        { AKEYCODE_APOSTROPHE, 0xDE }, { AKEYCODE_COMMA, 0xBC }, { AKEYCODE_PERIOD, 0xBE }, { AKEYCODE_SLASH, 0xBF },
        { AKEYCODE_NUMPAD_DIVIDE, 0x6F }, { AKEYCODE_NUMPAD_MULTIPLY, 0x6A }, { AKEYCODE_NUMPAD_SUBTRACT, 0x6D },
        { AKEYCODE_NUMPAD_ADD, 0x6B }, { AKEYCODE_NUMPAD_DOT, 0x6E },
    };
    size_t i;
    int vk = 0, dik = 0;
    if (k >= AKEYCODE_A && k <= AKEYCODE_Z)
        vk = 'A' + (k - AKEYCODE_A);
    else if (k >= AKEYCODE_0 && k <= AKEYCODE_9)
        vk = '0' + (k - AKEYCODE_0);
    else if (k >= AKEYCODE_F1 && k <= AKEYCODE_F12)
        vk = 0x70 + (k - AKEYCODE_F1);
    else if (k >= AKEYCODE_NUMPAD_0 && k <= AKEYCODE_NUMPAD_9)
        vk = 0x60 + (k - AKEYCODE_NUMPAD_0);
    for (i = 0; !vk && i < sizeof t / sizeof t[0]; i++)
        if (t[i].key == k) {
            vk = t[i].vk;
            dik = t[i].dik;
        }
    if (vk)
        phone_key(vk, dik, down);
}

/* what a key writes on its keyboard, 0 nothing */
static int char_of(const AInputEvent *ev)
{
    JNIEnv *e;
    jclass c;
    jmethodID load;
    jobject map;
    int key = AKeyEvent_getKeyCode(ev), r = 0;
    if (key == AKEYCODE_DEL)
        return '\b';
    if (key == AKEYCODE_ENTER || key == AKEYCODE_NUMPAD_ENTER)
        return '\r';
    if (key == AKEYCODE_ESCAPE)
        return 0x1B;
    if (!(e = java()) || (*e)->PushLocalFrame(e, 8) != 0)
        return 0;
    c = (*e)->FindClass(e, "android/view/KeyCharacterMap");
    load = c ? (*e)->GetStaticMethodID(e, c, "load", "(I)Landroid/view/KeyCharacterMap;") : NULL;
    map = load ? (*e)->CallStaticObjectMethod(e, c, load, AInputEvent_getDeviceId(ev)) : NULL;
    if (!threw(e) && map)
        r = call_int(e, map, "get", "(II)I", key, AKeyEvent_getMetaState(ev));
    (*e)->PopLocalFrame(e, NULL);
    return r < ' ' || r == 127 ? 0 : r;     /* (negative: an accent that waits for its letter) */
}

static float axis(const AInputEvent *e, int a) { return AMotionEvent_getAxisValue(e, a, 0); }


static int on_key(const AInputEvent *e)
{
    int key = AKeyEvent_getKeyCode(e), down = AKeyEvent_getAction(e) == AKEY_EVENT_ACTION_DOWN, bit = pad_bit(key), c;
    int again = AKeyEvent_getRepeatCount(e) != 0;
    if (bit >= 0 && is_pad(AInputEvent_getSource(e))) {
        Pad *p;
        pthread_mutex_lock(&s_plock);
        if ((p = pad_of(AInputEvent_getDeviceId(e))) != NULL)
            p->buttons = down ? p->buttons | 1u << bit : p->buttons & ~(1u << bit);
        pthread_mutex_unlock(&s_plock);
        return 1;
    }
    if (key == AKEYCODE_BACK) {
        if (down && !again)
            hostc_back();
        return 1;
    }
    if (key == AKEYCODE_VOLUME_UP || key == AKEYCODE_VOLUME_DOWN || key == AKEYCODE_VOLUME_MUTE)
        return 0;                       /* the system's */
    c = down ? char_of(e) : 0;
    if (atomic_load(&s_text)) {         /* it is text now, from whichever keyboard */
        if (c && c != 0x1B)
            hostc_text(c);
        if (!down)
            key_event(key, 0);          /* (one that was held before) */
        return 1;
    }
    if (!again) {
        key_event(key, down);
        if (c)
            hostc_char(c);
    }
    return 1;
}

static int on_motion(const AInputEvent *e)
{
    int source = AInputEvent_getSource(e), act = AMotionEvent_getAction(e), kind = act & AMOTION_EVENT_ACTION_MASK;
    size_t which = (size_t)(act & AMOTION_EVENT_ACTION_POINTER_INDEX_MASK) >> AMOTION_EVENT_ACTION_POINTER_INDEX_SHIFT;
    size_t i, n = AMotionEvent_getPointerCount(e);
    if (SOURCE(source, AINPUT_SOURCE_JOYSTICK)) {
        Pad *p;
        pthread_mutex_lock(&s_plock);
        if ((p = pad_of(AInputEvent_getDeviceId(e))) != NULL) {
            p->x = axis(e, AMOTION_EVENT_AXIS_X);
            p->y = axis(e, AMOTION_EVENT_AXIS_Y);
            p->rx = axis(e, AMOTION_EVENT_AXIS_Z);
            p->ry = axis(e, AMOTION_EVENT_AXIS_RZ);
            p->hx = axis(e, AMOTION_EVENT_AXIS_HAT_X);
            p->hy = axis(e, AMOTION_EVENT_AXIS_HAT_Y);
            /* (the triggers are on one pair of axes or the other) */
            p->lt = larger(axis(e, AMOTION_EVENT_AXIS_LTRIGGER), axis(e, AMOTION_EVENT_AXIS_BRAKE));
            p->rt = larger(axis(e, AMOTION_EVENT_AXIS_RTRIGGER), axis(e, AMOTION_EVENT_AXIS_GAS));
        }
        pthread_mutex_unlock(&s_plock);
        return 1;
    }
    if (!(source & AINPUT_SOURCE_CLASS_POINTER) || kind == AMOTION_EVENT_ACTION_HOVER_MOVE || kind == AMOTION_EVENT_ACTION_SCROLL)
        return 0;
    for (i = 0; i < n; i++) {           /* fingers; and a mouse, while its button is down */
        int phase = HOST_TOUCH_MOVE;
        if (kind == AMOTION_EVENT_ACTION_CANCEL || kind == AMOTION_EVENT_ACTION_UP)
            phase = HOST_TOUCH_UP;
        else if (i == which && kind == AMOTION_EVENT_ACTION_POINTER_UP)
            phase = HOST_TOUCH_UP;
        else if (i == which && (kind == AMOTION_EVENT_ACTION_DOWN || kind == AMOTION_EVENT_ACTION_POINTER_DOWN))
            phase = HOST_TOUCH_DOWN;
        hostc_touch(AMotionEvent_getPointerId(e, i), phase, AMotionEvent_getX(e, i), AMotionEvent_getY(e, i));
    }
    return 1;
}

static int32_t on_input(struct android_app *a, AInputEvent *e)
{
    (void)a;
    return AInputEvent_getType(e) == AINPUT_EVENT_TYPE_KEY ? on_key(e) : on_motion(e);
}

/* ---- the surface ------------------------------------------------------------------------------ */
static float s_rate_asked;              /* of the window there is now; 0: nothing yet */

/* as many pictures as the display can show. The first window comes before the display's rates are known */
static void rate_ask(ANativeWindow *w)
{
    float hz = atomic_load(&s_rate);
    int32_t (*ask)(ANativeWindow *, float, int8_t);
    if (!w || hz <= 0 || hz == s_rate_asked || s_app->activity->sdkVersion < 30)
        return;
    s_rate_asked = hz;
    ask = (int32_t (*)(ANativeWindow *, float, int8_t))dlsym(RTLD_DEFAULT, "ANativeWindow_setFrameRate");
    if (ask)
        ask(w, hz, 0);
}

/* its size, the cutout and the display's rate, told to the rest (android_main's thread). Twice a second
 * too: a phone turned half round has its camera at the other side, and the system calls nothing for that */
static void measure(void)
{
    static const char *const side[4] = { "getSafeInsetLeft", "getSafeInsetTop", "getSafeInsetRight", "getSafeInsetBottom" };
    static int inset[4];                /* what the camera or a corner takes: left, top, right, bottom, pixels */
    JNIEnv *e;
    int i, d = AConfiguration_getDensity(s_app->config);
    if (s_app->window)
        hostc_size(ANativeWindow_getWidth(s_app->window), ANativeWindow_getHeight(s_app->window));
    rate_ask(s_app->window);
    if (s_app->activity->sdkVersion >= 28 && (e = java()) != NULL && (*e)->PushLocalFrame(e, 16) == 0) {
        jobject insets = call_object(e, decor(e), "getRootWindowInsets", "()Landroid/view/WindowInsets;");
        jobject cut = call_object(e, insets, "getDisplayCutout", "()Landroid/view/DisplayCutout;");
        for (i = 0; insets && i < 4; i++)
            inset[i] = cut ? call_int(e, cut, side[i], "()I") : 0;
        (*e)->PopLocalFrame(e, NULL);
    }
    phone_measure(d > 0 && d < ACONFIGURATION_DENSITY_ANY ? (float)d / 160 : 1, inset);
    if ((e = java()) != NULL && (*e)->PushLocalFrame(e, 16) == 0) {
        jobject wm = call_object(e, s_app->activity->clazz, "getWindowManager", "()Landroid/view/WindowManager;");
        float hz = 0;
        if (wm)
            hz = call_float(e, call_object(e, wm, "getDefaultDisplay", "()Landroid/view/Display;"), "getRefreshRate");
        (*e)->PopLocalFrame(e, NULL);
        hostc_refresh(hz);
    }
}

static void window_come(ANativeWindow *w)
{
    if (!w)
        return;
    s_rate_asked = 0;
    measure();
    phone_window_come(w);
}

/* the surface goes when this returns: not before the thread that draws has let go of it. One that hangs is
 * waited for less long than the system waits for the app */
static void window_go(void)
{
    if (!phone_window_go(2000))
        fprintf(stderr, "host: the renderer has not let go of the surface\n");
}

void host_window_pixels(int *w, int *h) { hostc_get_size(w, h); }

int host_linux_vk_extensions(const char *const **names, uint32_t *n)
{
    static const char *const ext[2] = { VK_KHR_SURFACE_EXTENSION_NAME, VK_KHR_ANDROID_SURFACE_EXTENSION_NAME };
    *names = ext;
    *n = 2;
    return 1;
}

int host_linux_vk_surface(void *window, void *instance, void *surface)
{
    VkAndroidSurfaceCreateInfoKHR ci = { VK_STRUCTURE_TYPE_ANDROID_SURFACE_CREATE_INFO_KHR };
    PFN_vkGetInstanceProcAddr get;
    PFN_vkCreateAndroidSurfaceKHR make;
    VkResult r;
    void *lib = dlopen("libvulkan.so", RTLD_NOW);
    if (!window || !instance || !lib)
        return 0;
    get = (PFN_vkGetInstanceProcAddr)dlsym(lib, "vkGetInstanceProcAddr");
    make = get ? (PFN_vkCreateAndroidSurfaceKHR)get((VkInstance)instance, "vkCreateAndroidSurfaceKHR") : NULL;
    if (!make)
        return 0;
    ci.window = (ANativeWindow *)window;
    r = make((VkInstance)instance, &ci, NULL, (VkSurfaceKHR *)surface);
    if (r != VK_SUCCESS)
        fprintf(stderr, "host: vulkan surface: %d\n", (int)r);
    return r == VK_SUCCESS;
}

/* ---- sound out ------------------------------------------------------------------------------------ */
static AAudioStream *s_out;
static host_audio_fn s_afn;
static void *s_auser;
static int s_rate_out, s_quiet;         /* 0: no sound is wanted; quiet: the app is not in front */
static pthread_mutex_t s_alock = PTHREAD_MUTEX_INITIALIZER;

static aaudio_data_callback_result_t pull(AAudioStream *s, void *user, void *data, int32_t frames)
{
    (void)s;
    (void)user;
    s_afn((float *)data, frames, s_auser);
    phone_sound((float *)data, frames);
    return AAUDIO_CALLBACK_RESULT_CONTINUE;
}

static void lost(AAudioStream *s, void *user, aaudio_result_t why);

/* under s_alock */
static int out_open(void)
{
    AAudioStreamBuilder *b;
    aaudio_result_t r;
    if (AAudio_createStreamBuilder(&b) != AAUDIO_OK)
        return 0;
    AAudioStreamBuilder_setFormat(b, AAUDIO_FORMAT_PCM_FLOAT);
    AAudioStreamBuilder_setChannelCount(b, 2);
    AAudioStreamBuilder_setSampleRate(b, s_rate_out);
    AAudioStreamBuilder_setPerformanceMode(b, AAUDIO_PERFORMANCE_MODE_LOW_LATENCY);
    AAudioStreamBuilder_setDataCallback(b, pull, NULL);
    AAudioStreamBuilder_setErrorCallback(b, lost, NULL);
    r = AAudioStreamBuilder_openStream(b, &s_out);
    AAudioStreamBuilder_delete(b);
    if (r != AAUDIO_OK) {
        fprintf(stderr, "host: audio: %s\n", AAudio_convertResultToText(r));
        s_out = NULL;
        return 0;
    }
    /* room for two of the device's bursts: one is played while the next is made */
    AAudioStream_setBufferSizeInFrames(s_out, 2 * AAudioStream_getFramesPerBurst(s_out));
    if (!s_quiet)
        AAudioStream_requestStart(s_out);
    return 1;
}

static void out_shut(void)
{
    if (s_out) {
        AAudioStream_requestStop(s_out);
        AAudioStream_close(s_out);
        s_out = NULL;
    }
}

/* the device went (headphones pulled, another chosen): the sound goes on where the system has it now.
 * Not on the stream's own thread, which may not close it */
static void *again(void *gone)
{
    pthread_mutex_lock(&s_alock);
    if (s_out && s_out == (AAudioStream *)gone) {
        out_shut();
        out_open();
    }
    pthread_mutex_unlock(&s_alock);
    return NULL;
}

static void lost(AAudioStream *s, void *user, aaudio_result_t why)
{
    pthread_t t;
    (void)user;
    (void)why;
    if (pthread_create(&t, NULL, again, s) == 0)
        pthread_detach(t);
}

int host_audio_open(int rate, host_audio_fn fn, void *user)
{
    int r;
    pthread_mutex_lock(&s_alock);
    s_afn = fn;
    s_auser = user;
    s_rate_out = rate;
    r = s_out || out_open();
    if (!r)
        s_rate_out = 0;
    pthread_mutex_unlock(&s_alock);
    return r;
}

void host_audio_close(void)
{
    pthread_mutex_lock(&s_alock);
    out_shut();
    s_rate_out = 0;
    pthread_mutex_unlock(&s_alock);
}

static void audio_quiet(int on)
{
    pthread_mutex_lock(&s_alock);
    s_quiet = on;
    if (s_out && on)
        AAudioStream_requestPause(s_out);
    else if (!on && s_rate_out && (!s_out || AAudioStream_requestStart(s_out) != AAUDIO_OK)) {
        out_shut();                     /* its device went while it was paused, which nobody is told: another */
        out_open();
    }
    pthread_mutex_unlock(&s_alock);
}

/* ---- the app: its commands, and its end -------------------------------------------------------------- */
static int s_resumed, s_focused;

/* in front: on the screen, and what the player's input goes to */
static void in_front(void)
{
    int now = s_resumed && s_focused;
    if (now != phone_in_front()) {
        if (!now)
            pads_rest();
        phone_front(now);
        audio_quiet(!now);
    }
}

static void on_cmd(struct android_app *a, int32_t cmd)
{
    switch (cmd) {
    case APP_CMD_INIT_WINDOW: window_come(a->window); break;
    case APP_CMD_TERM_WINDOW: window_go(); break;
    case APP_CMD_WINDOW_RESIZED:
    case APP_CMD_CONFIG_CHANGED: measure(); break;
    case APP_CMD_RESUME: s_resumed = 1; in_front(); break;
    case APP_CMD_PAUSE: s_resumed = 0; in_front(); break;
    case APP_CMD_GAINED_FOCUS: s_focused = 1; in_front(); break;
    case APP_CMD_LOST_FOCUS: s_focused = 0; in_front(); break;
    }
}

/* the game's own words, on standard error, go to the system's log */
static void *log_main(void *arg)
{
    FILE *f = fdopen((int)(intptr_t)arg, "r");
    char line[1024];
    while (f && fgets(line, sizeof line, f)) {
        line[strcspn(line, "\n")] = 0;
        __android_log_write(ANDROID_LOG_INFO, TAG, line);
    }
    return NULL;
}

static void log_open(void)
{
    int fd[2];
    pthread_t t;
    if (pipe(fd) != 0)
        return;
    dup2(fd[1], STDERR_FILENO);
    close(fd[1]);
    setvbuf(stderr, NULL, _IOLBF, 1024);
    if (pthread_create(&t, NULL, log_main, (void *)(intptr_t)fd[0]) == 0)
        pthread_detach(t);
}

/* environment.txt */
static void environment(void)
{
    char line[1024], path[1100], *v;
    FILE *f;
    snprintf(path, sizeof path, "%s/environment.txt", s_dir);
    if (!(f = fopen(path, "r")))
        return;
    while (fgets(line, sizeof line, f)) {
        line[strcspn(line, "\r\n")] = 0;
        if (line[0] != '#' && (v = strchr(line, '=')) != NULL) {
            *v = 0;
            setenv(line, v + 1, 1);
        }
    }
    fclose(f);
}

/* the package's own path, and its list of files read */
static void package(void)
{
    JNIEnv *e = java();
    jstring s;
    const char *p;
    if (!e || (*e)->PushLocalFrame(e, 8) != 0)
        return;
    s = (jstring)call_object(e, s_app->activity->clazz, "getPackageCodePath", "()Ljava/lang/String;");
    if (s && (p = (*e)->GetStringUTFChars(e, s, NULL)) != NULL) {
        fprintf(stderr, "host: %d files in %s\n", apk_open(p), p);
        (*e)->ReleaseStringUTFChars(e, s, p);
    }
    (*e)->PopLocalFrame(e, NULL);
}

static void *program(void *arg)
{
    static char name[] = "ff7";
    char *argv[2] = { name, NULL };
    (void)arg;
    ff7_program(1, argv);               /* (host_shutdown is its last step) */
    fflush(NULL);
    _exit(0);
}

void android_main(struct android_app *a)
{
    int started = 0;
    s_app = a;
    if (s_dir[0])                       /* a second activity while the first one's game is coming to its end */
        _exit(0);
    snprintf(s_dir, sizeof s_dir, "%s", a->activity->internalDataPath);
    host_mkdir(s_dir);
    hostc_init();
    log_open();
    environment();
    package();
    own_motor();
    a->onAppCmd = on_cmd;
    a->onInputEvent = on_input;
    for (;;) {
        struct android_poll_source *src = NULL;
        int events;
        ALooper_pollOnce(500, NULL, &events, (void **)&src);
        if (src)
            src->process(a, src);
        if (a->destroyRequested) {
            atomic_store(&s_gone, 1);
            hostc_close();
            hostc_stand(0);             /* (the game comes out of its wait to end) */
            phone_end();
            if (started)
                usleep(3000000);        /* (the program's end is the process's, and comes sooner) */
            fflush(NULL);
            _exit(0);
        }
        if (s_resumed) {
            static uint64_t looked;
            uint64_t now = host_ticks_ns();
            if (!looked || now - looked > 500000000ull) {
                looked = now;
                pads_look();
                text_look();
                measure();
            }
        }
        if (a->window && !started) {
            pthread_attr_t at;
            pthread_t t;
            started = 1;
            pthread_attr_init(&at);
            pthread_attr_setstacksize(&at, 8u << 20);
            pthread_attr_setdetachstate(&at, PTHREAD_CREATE_DETACHED);
            pthread_create(&t, &at, program, NULL);
            pthread_attr_destroy(&at);
        }
    }
}

void host_init(int argc, char **argv)
{
    static const char *const beside[] = { APK_ROOT, s_dir };
    (void)argc;
    (void)argv;
    hostc_find_data(beside, 2);
}

/* the game is over: the activity is ended before the process is, or the system would take it for a crash */
void host_shutdown(void)
{
    int i;
    host_audio_close();
    if (!atomic_load(&s_gone))
        ANativeActivity_finish(s_app->activity);
    for (i = 0; i < 100 && !atomic_load(&s_gone); i++)
        usleep(20000);
}

int host_can_quit(void) { return 1; }

const char *host_save_dir(void)
{
    const char *e = getenv("FF7_SAVE");
    return e && e[0] ? e : s_dir;
}

const char *host_resource_dir(void)
{
    const char *e = getenv("FF7_RESDIR");
    return e && e[0] ? e : APK_ROOT;
}

const void *host_asset(const char *name, size_t *n)
{
    AAsset *f = AAssetManager_open(s_app->activity->assetManager, name, AASSET_MODE_BUFFER);
    const void *p = f ? AAsset_getBuffer(f) : NULL;    /* (stored as it is, so mapped from the package) */
    if (p)
        *n = (size_t)AAsset_getLength64(f);
    else if (f)
        AAsset_close(f);
    return p;
}
