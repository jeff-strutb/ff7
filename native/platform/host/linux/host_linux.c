/* host_linux.c: the Linux host: a window, the keyboard and game controllers, and sound out, over
 * SDL 3 (linked statically; X11, Wayland, PipeWire, PulseAudio and ALSA are each loaded at run time
 * when the machine has them). host/posix under it supplies time, threads and files.
 *
 * platform/main.c keeps host_pump running on the main thread, which owns the window; the game
 * draws from a thread of its own. What that thread may ask of the window is kept in
 * host_common.c.
 *
 *   keys      SDL's scan codes (the key's place, whatever the layout) to the DirectInput code and
 *             Win32 virtual key
 *   sound     SDL's audio stream: PipeWire, PulseAudio or ALSA, 32-bit float
 *   pads      every game controller SDL knows, the Steam Deck's own among them
 *             (host/sdl/sdl_pads.c)
 *   Alt+Enter, F11: full screen
 *
 * The window is in the display's true pixels: SDL gives a high-density drawing area on Wayland,
 * fractional scales too, and X11 windows are in pixels already.
 *
 * -DHOST_LINUX_VULKAN (build.sh, RENDER=vulkan) makes it a window that Vulkan can draw into.
 *
 * Saves and settings: the folder save beside the program; where that cannot be written,
 * $XDG_DATA_HOME/Final Fantasy VII, else ~/.local/share/... (FF7_SAVE). */
#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "host_common.h"
#include "sdl_pads.h"

static char s_save[1024], s_here[1024];

/* ---- process -------------------------------------------------------------------- */
static void exe_dir(char *out, size_t n)
{
    ssize_t k = readlink("/proc/self/exe", out, n - 1);
    char *s;
    if (k <= 0) {
        snprintf(out, n, ".");
        return;
    }
    out[k] = 0;
    if ((s = strrchr(out, '/')) != NULL)
        *s = 0;
}

void host_init(int argc, char **argv)
{
    const char *e, *beside[2];
    char up[sizeof s_here + 4];
    (void)argc;
    (void)argv;
    hostc_init();
    exe_dir(s_here, sizeof s_here);
    snprintf(up, sizeof up, "%s/..", s_here);
    beside[0] = s_here;
    beside[1] = up;                    /* (build/native/data, from build/native/linux-vulkan) */
    hostc_find_data(beside, 2);

    e = getenv("FF7_SAVE");
    if (e && e[0]) {
        snprintf(s_save, sizeof s_save, "%s", e);
        hostc_mkdirs(s_save);
    } else {
        char old[1024] = "";
        if ((e = getenv("XDG_DATA_HOME")) && e[0] == '/')
            snprintf(old, sizeof old, "%s/" HOST_APP_NAME, e);
        else if ((e = getenv("HOME")) && e[0])
            snprintf(old, sizeof old, "%s/.local/share/" HOST_APP_NAME, e);
        snprintf(s_save, sizeof s_save, "%.1000s/save", s_here);
        hostc_make_saves(s_save, sizeof s_save, old);
    }

    /* the name, and the window's class, which a .desktop file's StartupWMClass gives */
    SDL_SetAppMetadata(HOST_APP_NAME, NULL, "final-fantasy-vii");
    /* text typed is the game's; never Steam's on-screen keyboard */
    SDL_SetHint(SDL_HINT_ENABLE_SCREEN_KEYBOARD, "0");
    if (!SDL_Init(SDL_INIT_VIDEO))     /* (which keeps the display from sleeping) */
        fprintf(stderr, "host: SDL: %s\n", SDL_GetError());
    sdl_pads_init(0);
}

void host_shutdown(void)
{
    host_audio_close();
    host_window_close();
    sdl_pads_quit();
    SDL_Quit();
}

const char *host_save_dir(void) { return s_save; }

const char *host_resource_dir(void)
{
    const char *e = getenv("FF7_RESDIR");
    return e ? e : s_here;
}

/* ---- keys: SDL scan code -> DirectInput scan code and Win32 virtual key ------------ */
static const struct { uint16_t sc; uint8_t dik; uint8_t vk; } k_keys[] = {
    { SDL_SCANCODE_ESCAPE, 0x01, 0x1B }, { SDL_SCANCODE_RETURN, 0x1C, 0x0D }, { SDL_SCANCODE_KP_ENTER, 0x9C, 0x0D },
    { SDL_SCANCODE_SPACE, 0x39, 0x20 }, { SDL_SCANCODE_TAB, 0x0F, 0x09 }, { SDL_SCANCODE_BACKSPACE, 0x0E, 0x08 },
    { SDL_SCANCODE_LEFT, 0xCB, 0x25 }, { SDL_SCANCODE_RIGHT, 0xCD, 0x27 }, { SDL_SCANCODE_UP, 0xC8, 0x26 },
    { SDL_SCANCODE_DOWN, 0xD0, 0x28 },
    { SDL_SCANCODE_LSHIFT, 0x2A, 0x10 }, { SDL_SCANCODE_RSHIFT, 0x36, 0x10 }, { SDL_SCANCODE_LCTRL, 0x1D, 0x11 },
    { SDL_SCANCODE_RCTRL, 0x9D, 0x11 }, { SDL_SCANCODE_LALT, 0x38, 0x12 }, { SDL_SCANCODE_RALT, 0xB8, 0x12 },
    { SDL_SCANCODE_A, 0x1E, 'A' }, { SDL_SCANCODE_B, 0x30, 'B' }, { SDL_SCANCODE_C, 0x2E, 'C' }, { SDL_SCANCODE_D, 0x20, 'D' },
    { SDL_SCANCODE_E, 0x12, 'E' }, { SDL_SCANCODE_F, 0x21, 'F' }, { SDL_SCANCODE_G, 0x22, 'G' }, { SDL_SCANCODE_H, 0x23, 'H' },
    { SDL_SCANCODE_I, 0x17, 'I' }, { SDL_SCANCODE_J, 0x24, 'J' }, { SDL_SCANCODE_K, 0x25, 'K' }, { SDL_SCANCODE_L, 0x26, 'L' },
    { SDL_SCANCODE_M, 0x32, 'M' }, { SDL_SCANCODE_N, 0x31, 'N' }, { SDL_SCANCODE_O, 0x18, 'O' }, { SDL_SCANCODE_P, 0x19, 'P' },
    { SDL_SCANCODE_Q, 0x10, 'Q' }, { SDL_SCANCODE_R, 0x13, 'R' }, { SDL_SCANCODE_S, 0x1F, 'S' }, { SDL_SCANCODE_T, 0x14, 'T' },
    { SDL_SCANCODE_U, 0x16, 'U' }, { SDL_SCANCODE_V, 0x2F, 'V' }, { SDL_SCANCODE_W, 0x11, 'W' }, { SDL_SCANCODE_X, 0x2D, 'X' },
    { SDL_SCANCODE_Y, 0x15, 'Y' }, { SDL_SCANCODE_Z, 0x2C, 'Z' },
    { SDL_SCANCODE_1, 0x02, '1' }, { SDL_SCANCODE_2, 0x03, '2' }, { SDL_SCANCODE_3, 0x04, '3' }, { SDL_SCANCODE_4, 0x05, '4' },
    { SDL_SCANCODE_5, 0x06, '5' }, { SDL_SCANCODE_6, 0x07, '6' }, { SDL_SCANCODE_7, 0x08, '7' }, { SDL_SCANCODE_8, 0x09, '8' },
    { SDL_SCANCODE_9, 0x0A, '9' }, { SDL_SCANCODE_0, 0x0B, '0' },
    { SDL_SCANCODE_F1, 0x3B, 0x70 }, { SDL_SCANCODE_F2, 0x3C, 0x71 }, { SDL_SCANCODE_F3, 0x3D, 0x72 },
    { SDL_SCANCODE_F4, 0x3E, 0x73 }, { SDL_SCANCODE_F5, 0x3F, 0x74 }, { SDL_SCANCODE_F6, 0x40, 0x75 },
    { SDL_SCANCODE_F7, 0x41, 0x76 }, { SDL_SCANCODE_F8, 0x42, 0x77 }, { SDL_SCANCODE_F9, 0x43, 0x78 },
    { SDL_SCANCODE_F10, 0x44, 0x79 }, { SDL_SCANCODE_F11, 0x57, 0x7A }, { SDL_SCANCODE_F12, 0x58, 0x7B },
    { SDL_SCANCODE_GRAVE, 0x29, 0xC0 }, { SDL_SCANCODE_MINUS, 0x0C, 0xBD }, { SDL_SCANCODE_EQUALS, 0x0D, 0xBB },
    { SDL_SCANCODE_LEFTBRACKET, 0x1A, 0xDB }, { SDL_SCANCODE_RIGHTBRACKET, 0x1B, 0xDD },
    { SDL_SCANCODE_BACKSLASH, 0x2B, 0xDC }, { SDL_SCANCODE_SEMICOLON, 0x27, 0xBA },
    { SDL_SCANCODE_APOSTROPHE, 0x28, 0xDE }, { SDL_SCANCODE_COMMA, 0x33, 0xBC }, { SDL_SCANCODE_PERIOD, 0x34, 0xBE },
    { SDL_SCANCODE_SLASH, 0x35, 0xBF },
    { SDL_SCANCODE_HOME, 0xC7, 0x24 }, { SDL_SCANCODE_PAGEUP, 0xC9, 0x21 }, { SDL_SCANCODE_END, 0xCF, 0x23 },
    { SDL_SCANCODE_PAGEDOWN, 0xD1, 0x22 }, { SDL_SCANCODE_INSERT, 0xD2, 0x2D }, { SDL_SCANCODE_DELETE, 0xD3, 0x2E },
    { SDL_SCANCODE_KP_0, 0x52, 0x60 }, { SDL_SCANCODE_KP_1, 0x4F, 0x61 }, { SDL_SCANCODE_KP_2, 0x50, 0x62 },
    { SDL_SCANCODE_KP_3, 0x51, 0x63 }, { SDL_SCANCODE_KP_4, 0x4B, 0x64 }, { SDL_SCANCODE_KP_5, 0x4C, 0x65 },
    { SDL_SCANCODE_KP_6, 0x4D, 0x66 }, { SDL_SCANCODE_KP_7, 0x47, 0x67 }, { SDL_SCANCODE_KP_8, 0x48, 0x68 },
    { SDL_SCANCODE_KP_9, 0x49, 0x69 }, { SDL_SCANCODE_KP_PERIOD, 0x53, 0x6E }, { SDL_SCANCODE_KP_MULTIPLY, 0x37, 0x6A },
    { SDL_SCANCODE_KP_PLUS, 0x4E, 0x6B }, { SDL_SCANCODE_KP_MINUS, 0x4A, 0x6D }, { SDL_SCANCODE_KP_DIVIDE, 0xB5, 0x6F },
};

static uint8_t s_down[SDL_SCANCODE_COUNT];   /* held, so focus loss lets them go */

static void key_event(SDL_Scancode sc, int down)
{
    size_t i;
    if ((unsigned)sc < SDL_SCANCODE_COUNT) {
        if (s_down[sc] == down)
            return;                   /* auto-repeat */
        s_down[sc] = (uint8_t)down;
    }
    for (i = 0; i < sizeof k_keys / sizeof k_keys[0]; i++)
        if (k_keys[i].sc == sc) {
            hostc_key(k_keys[i].vk, k_keys[i].dik, down);
            return;
        }
}

/* ---- the window ----------------------------------------------------------------- */
static SDL_Window *s_win;

/* gamescope (the Steam Deck's game mode) fills the screen when it is asked to, but older ones never say so. SDL waits for
 * that word: it goes on taking the window for a small one, and will not leave what it does not know it is in. So there
 * the window itself is made as large as the screen, and gets its old size back. */
static int s_by_size, s_filled;
static SDL_Rect s_small;

static void full_put(int on)
{
    SDL_Rect all;
    if (!s_by_size) {
        SDL_SetWindowFullscreen(s_win, on != 0);
        return;
    }
    if (on == s_filled)
        return;
    if (on) {
        if (!SDL_GetDisplayBounds(SDL_GetDisplayForWindow(s_win), &all))
            return;
        SDL_GetWindowPosition(s_win, &s_small.x, &s_small.y);
        SDL_GetWindowSize(s_win, &s_small.w, &s_small.h);
    } else
        all = s_small;
    SDL_SetWindowPosition(s_win, all.x, all.y);
    SDL_SetWindowSize(s_win, all.w, all.h);
    s_filled = on;
    hostc_full(on);
}

static void window_changed(void)
{
    const SDL_DisplayMode *m;
    SDL_WindowFlags f;
    int w = 0, h = 0;
    if (!s_win)
        return;
    f = SDL_GetWindowFlags(s_win);
    if (!(f & SDL_WINDOW_MINIMIZED) && SDL_GetWindowSizeInPixels(s_win, &w, &h))
        hostc_size(w, h);
    hostc_visible(!(f & (SDL_WINDOW_HIDDEN | SDL_WINDOW_MINIMIZED | SDL_WINDOW_OCCLUDED)));
    hostc_full(s_by_size ? s_filled : (f & SDL_WINDOW_FULLSCREEN) != 0);
    if ((m = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(s_win))) != NULL)
        hostc_refresh(m->refresh_rate_denominator > 0
                          ? (double)m->refresh_rate_numerator / m->refresh_rate_denominator : m->refresh_rate);
}

static void SDLCALL cursor_set(void *p)
{
    (void)p;
    if (!s_win)
        return;
    if (hostc_cursor_on())
        SDL_ShowCursor();
    else
        SDL_HideCursor();
}

int host_window_open(const char *title)
{
    SDL_WindowFlags f = SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY;
    SDL_Rect room;
    int w, h, pixels;
    if (s_win)
        return 1;
#if defined(HOST_LINUX_VULKAN)
    f |= SDL_WINDOW_VULKAN;
#endif
    s_by_size = getenv("GAMESCOPE_WAYLAND_DISPLAY") != NULL;
    s_filled = 0;
    if (hostc_env_on("FF7_FULLSCREEN") && !s_by_size)
        f |= SDL_WINDOW_FULLSCREEN;
    if (!SDL_GetDisplayUsableBounds(SDL_GetPrimaryDisplay(), &room)) {
        room.w = 1280;
        room.h = 720;
    }
    pixels = hostc_env_size(&w, &h);
    if (!pixels)
        hostc_first_size(room.w, room.h, &w, &h);
    s_win = SDL_CreateWindow(title ? title : HOST_APP_NAME, w, h, f);
    if (!s_win) {
        fprintf(stderr, "host: window: %s\n", SDL_GetError());
        return 0;
    }
    hostc_handle(s_win);               /* what host_linux_vk_surface takes */
    if (pixels) {                      /* FF7_WINDOW is in pixels; SDL's sizes are the desktop's units */
        float d = SDL_GetWindowPixelDensity(s_win);
        if (d > 0 && d != 1)
            SDL_SetWindowSize(s_win, (int)(w / d + 0.5f), (int)(h / d + 0.5f));
    }
    {   /* the window's icon: icon.png beside the game */
        char png[1100];
        SDL_Surface *ic;
        snprintf(png, sizeof png, "%s/icon.png", host_resource_dir());
        if ((ic = SDL_LoadPNG(png)) != NULL) {
            SDL_SetWindowIcon(s_win, ic);
            SDL_DestroySurface(ic);
        }
    }
    cursor_set(NULL);                  /* the game has no pointer, until a menu asks for it */
    SDL_StartTextInput(s_win);
    SDL_ShowWindow(s_win);
    SDL_RaiseWindow(s_win);
    if (hostc_env_on("FF7_FULLSCREEN") && s_by_size)
        full_put(1);
    window_changed();
    return 1;
}

void host_window_close(void)
{
    if (s_win) {
        SDL_Window *w = s_win;
        s_win = NULL;
        hostc_handle(NULL);
        hostc_visible(0);
        SDL_StopTextInput(w);
        SDL_DestroyWindow(w);
    }
}

void host_window_pixels(int *w, int *h)
{
    *w = *h = 0;
    if (host_window_handle())
        hostc_get_size(w, h);
}

static void SDLCALL full_set(void *on)
{
    if (s_win)
        full_put(on != NULL);
}

void host_fullscreen(int on) { SDL_RunOnMainThread(full_set, on ? &s_win : NULL, false); }

void host_cursor(int on)
{
    hostc_cursor(on);
    SDL_RunOnMainThread(cursor_set, NULL, false);
}

/* what the renderer asks of SDL's Vulkan, done by the main thread, which owns the window */
typedef struct vk_ask {
    const char *const *names;
    Uint32 n;
    void *window, *instance, *surface;
    int ok;
} vk_ask;

static void SDLCALL vk_extensions(void *p)
{
    vk_ask *a = (vk_ask *)p;
    static int loaded;
    if (!loaded)                       /* (a Vulkan window has loaded it already) */
        loaded = SDL_Vulkan_LoadLibrary(NULL) ? 1 : -1;
    a->names = loaded > 0 ? SDL_Vulkan_GetInstanceExtensions(&a->n) : NULL;
}

static void SDLCALL vk_surface(void *p)
{
    vk_ask *a = (vk_ask *)p;
    a->ok = SDL_Vulkan_CreateSurface((SDL_Window *)a->window, (VkInstance)a->instance, NULL, (VkSurfaceKHR *)a->surface);
    if (!a->ok)
        fprintf(stderr, "host: vulkan surface: %s\n", SDL_GetError());
}

int host_linux_vk_extensions(const char *const **names, uint32_t *n)
{
    vk_ask a;
    memset(&a, 0, sizeof a);
    SDL_RunOnMainThread(vk_extensions, &a, true);
    *names = a.names;
    *n = a.names ? a.n : 0;
    return a.names != NULL;
}

int host_linux_vk_surface(void *window, void *instance, void *surface)
{
    vk_ask a;
    memset(&a, 0, sizeof a);
    if (!window || !instance)
        return 0;
    a.window = window;
    a.instance = instance;
    a.surface = surface;
    SDL_RunOnMainThread(vk_surface, &a, true);
    return a.ok;
}

static void translate(const SDL_Event *ev)
{
    size_t i;
    float d;
    if (ev->type >= SDL_EVENT_WINDOW_FIRST && ev->type <= SDL_EVENT_WINDOW_LAST)
        window_changed();
    else if (ev->type >= SDL_EVENT_DISPLAY_FIRST && ev->type <= SDL_EVENT_DISPLAY_LAST)
        window_changed();
    switch (ev->type) {
    case SDL_EVENT_KEY_DOWN:
    case SDL_EVENT_KEY_UP:
        /* the full-screen keys: not the game's */
        if (ev->type == SDL_EVENT_KEY_DOWN &&
            (ev->key.scancode == SDL_SCANCODE_F11 ||
             (ev->key.scancode == SDL_SCANCODE_RETURN && (ev->key.mod & SDL_KMOD_ALT)))) {
            if (!ev->key.repeat)
                full_put(s_by_size ? !s_filled : !(SDL_GetWindowFlags(s_win) & SDL_WINDOW_FULLSCREEN));
            break;
        }
        key_event(ev->key.scancode, ev->type == SDL_EVENT_KEY_DOWN);
        /* Enter, Backspace and Escape are characters too (text input gives none) */
        if (ev->type == SDL_EVENT_KEY_DOWN && !ev->key.repeat) {
            if (ev->key.scancode == SDL_SCANCODE_RETURN || ev->key.scancode == SDL_SCANCODE_KP_ENTER)
                hostc_char(0x0D);
            else if (ev->key.scancode == SDL_SCANCODE_BACKSPACE)
                hostc_char(0x08);
            else if (ev->key.scancode == SDL_SCANCODE_ESCAPE)
                hostc_char(0x1B);
        }
        break;
    case SDL_EVENT_TEXT_INPUT:
        for (i = 0; ev->text.text[i];) {
            const unsigned char *t = (const unsigned char *)ev->text.text + i;
            int c = t[0], n = c < 0xC0 ? 1 : c < 0xE0 ? 2 : c < 0xF0 ? 3 : 4, k;
            c = n == 1 ? c : c & 0x7F >> n;
            for (k = 1; k < n && (t[k] & 0xC0) == 0x80; k++)
                c = c << 6 | (t[k] & 63);
            i += k;
            if (k == n && hostc_writes(c))
                hostc_char(c);
        }
        break;
    case SDL_EVENT_MOUSE_MOTION:
        d = SDL_GetWindowPixelDensity(s_win);
        hostc_point(ev->motion.x * d, ev->motion.y * d, 0);
        break;
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
        d = SDL_GetWindowPixelDensity(s_win);
        if (ev->button.button == SDL_BUTTON_LEFT)
            hostc_point(ev->button.x * d, ev->button.y * d, 1);
        break;
    case SDL_EVENT_WINDOW_FOCUS_GAINED:
        hostc_focus(1);
        break;
    case SDL_EVENT_WINDOW_FOCUS_LOST:
        /* keys held when focus leaves go up, or they stay down for good */
        for (i = 0; i < SDL_SCANCODE_COUNT; i++)
            if (s_down[i])
                key_event((SDL_Scancode)i, 0);
        hostc_focus(0);
        break;
    case SDL_EVENT_QUIT:               /* (closing the only window sends this as well) */
        hostc_close();                 /* the window goes when the game has ended */
        break;
    default:
        break;
    }
}

void host_pump(uint32_t wait_ms)
{
    SDL_Event e;
    if (wait_ms) {
        if (!SDL_WaitEventTimeout(&e, wait_ms == 0xFFFFFFFFu ? -1 : (Sint32)wait_ms))
            return;
        translate(&e);
    }
    while (SDL_PollEvent(&e))
        translate(&e);
}

typedef struct box { const char *text, *caption; } box;

static void SDLCALL message(void *p)
{
    const box *b = (const box *)p;
    if (!SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, b->caption, b->text, s_win))
        fprintf(stderr, "host: message box: %s\n", SDL_GetError());
}

void host_message_box(const char *text, const char *caption)
{
    box b;
    b.text = text ? text : "";
    b.caption = caption ? caption : HOST_APP_NAME;
    fprintf(stderr, "%s: %s\n", b.caption, b.text);
    if (hostc_on_main())
        message(&b);
    else
        SDL_RunOnMainThread(message, &b, true);
}

/* ---- audio out: an SDL audio stream pulling the platform's mixer ------------------- */
static SDL_AudioStream *s_out;
static host_audio_fn s_afn;
static void *s_auser;

static void SDLCALL pull(void *user, SDL_AudioStream *st, int want, int total)
{
    float buf[2 * 1024];
    (void)user;
    (void)total;
    while (want > 0) {
        int frames = want / 8;
        if (frames > 1024)
            frames = 1024;
        if (frames <= 0)
            frames = 1;
        if (s_afn)
            s_afn(buf, frames, s_auser);
        else
            memset(buf, 0, (size_t)frames * 8);
        SDL_PutAudioStreamData(st, buf, frames * 8);
        want -= frames * 8;
    }
}

int host_audio_open(int rate, host_audio_fn fn, void *user)
{
    SDL_AudioSpec spec;
    if (s_out)
        return 1;
    if (!SDL_InitSubSystem(SDL_INIT_AUDIO)) {
        fprintf(stderr, "host: audio: %s\n", SDL_GetError());
        return 0;
    }
    spec.format = SDL_AUDIO_F32;
    spec.channels = 2;
    spec.freq = rate;
    s_afn = fn;
    s_auser = user;
    SDL_SetHint(SDL_HINT_AUDIO_DEVICE_SAMPLE_FRAMES, "512");
    s_out = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, pull, NULL);
    if (!s_out) {
        fprintf(stderr, "host: audio: %s\n", SDL_GetError());
        return 0;
    }
    SDL_ResumeAudioStreamDevice(s_out);
    return 1;
}

void host_audio_close(void)
{
    if (s_out) {
        SDL_DestroyAudioStream(s_out);
        s_out = NULL;
    }
}
