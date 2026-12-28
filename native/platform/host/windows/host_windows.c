/* host_windows.c: the Windows host: a window, the keyboard and game controllers, and sound out.
 * host/win32 under it supplies time, threads and files.
 *
 * platform/main.c keeps host_pump running on the main thread, which owns the window; the game
 * draws from a thread of its own, so moving or resizing the window does not stop it. What that
 * thread may ask of the window is kept in host_common.c.
 *
 *   keys      a key message carries the virtual key, and its scan code is the DirectInput code
 *             (an extended key adds 0x80)
 *   sound     WASAPI, shared mode, 32-bit float, on its own thread, which moves to the new
 *             device when the default one changes and keeps the mixer's time when there is none
 *   pads      every game controller SDL 3 knows (host/sdl/sdl_pads.c, SDL for the controllers
 *             alone, read on a thread of its own)
 *   Alt+Enter, F11: full screen, the window without its frame over its monitor
 *
 * Saves and settings: the folder save beside the program; where that cannot be written, %APPDATA%\Final Fantasy VII
 * (FF7_SAVE). */
#define WIN32_LEAN_AND_MEAN
#define COBJMACROS
#define CINTERFACE
#define _WIN32_WINNT 0x0A00
#include <windows.h>
#include <initguid.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <shlobj.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "host_common.h"
#include "sdl_pads.h"

#ifndef WM_DPICHANGED
#define WM_DPICHANGED 0x02E0
#endif
#define WM_APP_FULL (WM_APP + 1)       /* wParam: full screen on or off, asked from any thread */
#define WM_APP_ARROW (WM_APP + 2)      /* the arrow is wanted, or no longer */

static char s_save[MAX_PATH * 3], s_here[MAX_PATH * 3];
static HWND s_win;

/* ---- process -------------------------------------------------------------------- */
static WCHAR *wide(const char *s, WCHAR *out, int cap)
{
    if (!MultiByteToWideChar(CP_UTF8, 0, s, -1, out, cap))
        out[cap - 1] = 0;
    return out;
}

static void utf8(const WCHAR *s, char *out, int cap)
{
    if (!WideCharToMultiByte(CP_UTF8, 0, s, -1, out, cap, NULL, NULL))
        out[0] = 0;
}

/* A program with a window has no console, so what it reports goes to log.txt in the save
 * folder, new each run. */
static void log_open(void)
{
    char path[sizeof s_save + 16];
    const char *e = getenv("FF7_LOGFILE");
    OSVERSIONINFOW v;
    LONG (WINAPI *ver)(OSVERSIONINFOW *);
    if (e && e[0] == '0')
        return;
    if (e)
        snprintf(path, sizeof path, "%s", e);
    else
        snprintf(path, sizeof path, "%s\\log.txt", s_save);
    if (!freopen(path, "w", stderr))
        return;
    setvbuf(stderr, NULL, _IONBF, 0);
    memset(&v, 0, sizeof v);
    v.dwOSVersionInfoSize = sizeof v;
    ver = (LONG (WINAPI *)(OSVERSIONINFOW *))(void *)GetProcAddress(GetModuleHandleA("ntdll.dll"), "RtlGetVersion");
    if (ver)
        ver(&v);
    fprintf(stderr, "host: Windows %lu.%lu.%lu, %lu logical processors\n", v.dwMajorVersion, v.dwMinorVersion,
            v.dwBuildNumber, (unsigned long)GetActiveProcessorCount(ALL_PROCESSOR_GROUPS));
}

/* true pixels on every monitor. The manifest says so too; this is for a build without it. */
static void dpi_aware(void)
{
    BOOL (WINAPI *set)(HANDLE) =
        (BOOL (WINAPI *)(HANDLE))(void *)GetProcAddress(GetModuleHandleA("user32.dll"), "SetProcessDpiAwarenessContext");
    if (!set || !set((HANDLE)-4))          /* per monitor, version 2 */
        SetProcessDPIAware();
}

void host_init(int argc, char **argv)
{
    const char *e, *beside[2];
    char up[sizeof s_here + 4];
    WCHAR w[MAX_PATH], *s;
    (void)argc;
    (void)argv;
    hostc_init();
    dpi_aware();
    w[0] = 0;
    GetModuleFileNameW(NULL, w, MAX_PATH);
    w[MAX_PATH - 1] = 0;
    if ((s = wcsrchr(w, L'\\')) != NULL)
        *s = 0;
    utf8(w, s_here, sizeof s_here);
    snprintf(up, sizeof up, "%s\\..", s_here);
    beside[0] = s_here;
    beside[1] = up;                        /* (build/native/data, from build/native/windows-d3d) */
    hostc_find_data(beside, 2);

    e = getenv("FF7_SAVE");
    if (e && e[0]) {
        snprintf(s_save, sizeof s_save, "%s", e);
        host_mkdir(s_save);
    } else {
        char app[MAX_PATH * 3], old[sizeof app + 32] = "";
        if (SHGetFolderPathW(NULL, CSIDL_APPDATA, NULL, 0, w) == S_OK) {
            utf8(w, app, sizeof app);
            snprintf(old, sizeof old, "%s\\" HOST_APP_NAME, app);
        }
        snprintf(s_save, sizeof s_save, "%.700s\\save", s_here);
        hostc_make_saves(s_save, sizeof s_save, old);
    }
    log_open();
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    /* a game played with a controller must not let the display sleep */
    SetThreadExecutionState(ES_CONTINUOUS | ES_DISPLAY_REQUIRED | ES_SYSTEM_REQUIRED);
    sdl_pads_init(1);
}

void host_shutdown(void)
{
    host_audio_close();
    host_window_close();
    sdl_pads_quit();
    SetThreadExecutionState(ES_CONTINUOUS);
    CoUninitialize();
}

const char *host_save_dir(void) { return s_save; }

const char *host_resource_dir(void)
{
    const char *e = getenv("FF7_RESDIR");
    return e ? e : s_here;
}

/* ---- keys -------------------------------------------------------------------------- */
static uint8_t s_held[256];          /* by DirectInput code: the virtual key it went down with */

static void key_event(WPARAM vk, LPARAM lp, int down)
{
    int sc = (int)((lp >> 16) & 0xFF), dik = sc | ((lp & (1 << 24)) ? 0x80 : 0);
    /* Windows marks the right Shift extended in some messages; its DirectInput code is not */
    if (vk == VK_SHIFT)
        dik = sc;
    /* Pause comes as Num Lock's code and Num Lock as an extended one: DirectInput has them so */
    if (vk == VK_PAUSE)
        dik = 0xC5;
    else if (vk == VK_NUMLOCK)
        dik = 0x45;
    if (dik == 0)
        return;
    if (!!s_held[dik] == down)
        return;                       /* auto-repeat */
    s_held[dik] = down ? (uint8_t)vk : 0;
    hostc_key((int)vk, dik, down);
}

static void keys_up(void)
{
    int i;
    for (i = 0; i < 256; i++)
        if (s_held[i]) {
            hostc_key(s_held[i], i, 0);
            s_held[i] = 0;
        }
}

/* ---- the window ----------------------------------------------------------------- */
static HMONITOR s_mon;
static int s_full;
static LONG_PTR s_full_style;
static WINDOWPLACEMENT s_full_place;

/* the rate of the monitor the window is on: the exact one the display is driven at (59.94), or
 * the whole number its mode has */
static double monitor_hz(HMONITOR mon)
{
    MONITORINFOEXW mi;
    DEVMODEW dm;
    DISPLAYCONFIG_PATH_INFO *path = NULL;
    DISPLAYCONFIG_MODE_INFO *mode = NULL;
    UINT32 np = 0, nm = 0, i;
    double hz = 0;
    memset(&mi, 0, sizeof mi);
    mi.cbSize = sizeof mi;
    if (!GetMonitorInfoW(mon, (MONITORINFO *)&mi))
        return 0;
    if (GetDisplayConfigBufferSizes(QDC_ONLY_ACTIVE_PATHS, &np, &nm) == ERROR_SUCCESS && np && nm) {
        path = (DISPLAYCONFIG_PATH_INFO *)calloc(np, sizeof *path);
        mode = (DISPLAYCONFIG_MODE_INFO *)calloc(nm, sizeof *mode);
        if (path && mode && QueryDisplayConfig(QDC_ONLY_ACTIVE_PATHS, &np, path, &nm, mode, NULL) == ERROR_SUCCESS)
            for (i = 0; i < np; i++) {
                DISPLAYCONFIG_SOURCE_DEVICE_NAME src;
                const DISPLAYCONFIG_RATIONAL *r = &path[i].targetInfo.refreshRate;
                memset(&src, 0, sizeof src);
                src.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME;
                src.header.size = sizeof src;
                src.header.adapterId = path[i].sourceInfo.adapterId;
                src.header.id = path[i].sourceInfo.id;
                if (DisplayConfigGetDeviceInfo(&src.header) == ERROR_SUCCESS &&
                    !wcscmp(src.viewGdiDeviceName, mi.szDevice) && r->Denominator &&
                    (double)r->Numerator / r->Denominator > hz)       /* (two that mirror: the faster) */
                    hz = (double)r->Numerator / r->Denominator;
            }
        free(path);
        free(mode);
    }
    if (hz > 1)
        return hz;
    memset(&dm, 0, sizeof dm);
    dm.dmSize = sizeof dm;
    if (EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm))
        hz = dm.dmDisplayFrequency;       /* (0 or 1: the hardware's own) */
    return hz;
}

/* the size, the monitor and whether it can be seen, looked at again */
static void window_changed(int modes)
{
    RECT r;
    HMONITOR m;
    if (!s_win)
        return;
    hostc_visible(IsWindowVisible(s_win) && !IsIconic(s_win));
    if (IsIconic(s_win))
        return;
    if (GetClientRect(s_win, &r))
        hostc_size((int)r.right, (int)r.bottom);
    m = MonitorFromWindow(s_win, MONITOR_DEFAULTTONEAREST);
    if (m != s_mon || modes) {
        s_mon = m;
        hostc_refresh(monitor_hz(m));
    }
}

static int monitor_rect(RECT *r)
{
    MONITORINFO mi;
    memset(&mi, 0, sizeof mi);
    mi.cbSize = sizeof mi;
    if (!GetMonitorInfoW(MonitorFromWindow(s_win, MONITOR_DEFAULTTONEAREST), &mi))
        return 0;
    *r = mi.rcMonitor;
    return 1;
}

static void full_set(int on)
{
    RECT m;
    if (!s_win || on == s_full)
        return;
    if (on) {
        s_full_place.length = sizeof s_full_place;
        if (!GetWindowPlacement(s_win, &s_full_place) || !monitor_rect(&m))
            return;
        s_full = 1;
        s_full_style = GetWindowLongPtrW(s_win, GWL_STYLE);
        SetWindowLongPtrW(s_win, GWL_STYLE,
                          (s_full_style & ~(LONG_PTR)(WS_OVERLAPPEDWINDOW | WS_MAXIMIZE | WS_MINIMIZE)) | WS_POPUP);
        SetWindowPos(s_win, HWND_TOP, m.left, m.top, m.right - m.left, m.bottom - m.top,
                     SWP_NOOWNERZORDER | SWP_FRAMECHANGED | SWP_SHOWWINDOW);
    } else {
        s_full = 0;
        SetWindowLongPtrW(s_win, GWL_STYLE, s_full_style & ~(LONG_PTR)(WS_MAXIMIZE | WS_MINIMIZE));
        SetWindowPos(s_win, NULL, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
        if (s_full_place.showCmd == SW_SHOWMINIMIZED)
            s_full_place.showCmd = SW_SHOWNORMAL;
        SetWindowPlacement(s_win, &s_full_place);
    }
    hostc_full(s_full);
    window_changed(0);
}

static LRESULT CALLBACK wnd_proc(HWND h, UINT m, WPARAM wp, LPARAM lp)
{
    switch (m) {
    case WM_KEYDOWN:
    case WM_SYSKEYDOWN:
        /* the full-screen keys: not the game's */
        if ((m == WM_SYSKEYDOWN && wp == VK_RETURN) || wp == VK_F11) {
            if (!(lp & (1 << 30)))         /* (not held down: auto-repeat) */
                full_set(!s_full);
            return 0;
        }
        key_event(wp, lp, 1);
        if (m == WM_SYSKEYDOWN && wp == VK_F4)
            break;                    /* Alt+F4 closes the window */
        return 0;                     /* Alt or F10 alone must not open the window menu */
    case WM_KEYUP:
    case WM_SYSKEYUP:
        key_event(wp, lp, 0);
        return 0;
    case WM_CHAR:
        if (!(lp & (1 << 30)) && (hostc_writes((int)wp) || wp == 0x0D || wp == 0x08 || wp == 0x1B))
            hostc_char((int)wp);
        return 0;
    case WM_SYSCHAR:
        return 0;                     /* (no menu to find: no beep) */
    case WM_SETFOCUS:
        hostc_focus(1);
        return 0;
    case WM_KILLFOCUS:
        keys_up();                    /* or they stay down for good */
        hostc_focus(0);
        return 0;
    case WM_CLOSE:
        hostc_close();
        return 0;                     /* the window goes when the game has ended */
    case WM_ERASEBKGND:
        return 1;
    case WM_PAINT:
        ValidateRect(h, NULL);        /* the renderer covers all of it, every frame */
        return 0;
    case WM_SETCURSOR:
        if (LOWORD(lp) == HTCLIENT) {     /* the game has no pointer, until a menu asks for it */
            SetCursor(hostc_cursor_on() ? LoadCursorW(NULL, (LPCWSTR)IDC_ARROW) : NULL);
            return TRUE;
        }
        break;
    case WM_APP_ARROW: {
        POINT at;
        if (GetCursorPos(&at) && WindowFromPoint(at) == h &&
            SendMessageW(h, WM_NCHITTEST, 0, MAKELPARAM(at.x, at.y)) == HTCLIENT)
            SetCursor(hostc_cursor_on() ? LoadCursorW(NULL, (LPCWSTR)IDC_ARROW) : NULL);
        return 0;
    }
    case WM_MOUSEMOVE:
    case WM_LBUTTONDOWN:
        hostc_point((float)(short)LOWORD(lp), (float)(short)HIWORD(lp), m == WM_LBUTTONDOWN);
        return 0;
    case WM_GETMINMAXINFO: {          /* any size: down to nothing, and past one monitor's */
        MINMAXINFO *i = (MINMAXINFO *)lp;
        i->ptMinTrackSize.x = i->ptMinTrackSize.y = 1;
        i->ptMaxTrackSize.x = i->ptMaxTrackSize.y = 32767;
        return 0;
    }
    case WM_WINDOWPOSCHANGED:
        window_changed(0);
        return 0;
    case WM_DPICHANGED:               /* another monitor's scale: the same size to the eye */
        if (!s_full) {
            const RECT *r = (const RECT *)lp;
            SetWindowPos(h, NULL, r->left, r->top, r->right - r->left, r->bottom - r->top,
                         SWP_NOZORDER | SWP_NOACTIVATE);
        }
        window_changed(1);
        return 0;
    case WM_DISPLAYCHANGE:
        if (s_full) {
            RECT r;
            if (monitor_rect(&r))
                SetWindowPos(h, NULL, r.left, r.top, r.right - r.left, r.bottom - r.top,
                             SWP_NOZORDER | SWP_NOACTIVATE);
        }
        window_changed(1);
        break;
    case WM_APP_FULL:
        full_set((int)wp);
        return 0;
    }
    return DefWindowProcW(h, m, wp, lp);
}

int host_window_open(const char *title)
{
    WNDCLASSEXW wc;
    MONITORINFO mi;
    RECT r;
    WCHAR name[256];
    POINT zero = { 0, 0 };
    DWORD style = WS_OVERLAPPEDWINDOW;
    int w, h, fw, fh;
    if (s_win)
        return 1;
    memset(&wc, 0, sizeof wc);
    wc.cbSize = sizeof wc;
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = wnd_proc;
    wc.hInstance = GetModuleHandleW(NULL);
    wc.hCursor = LoadCursorW(NULL, (LPCWSTR)IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.lpszClassName = L"FinalFantasyVII";
    /* icon 1 of the program's resources (game.rc), when the build had one */
    wc.hIcon = (HICON)LoadImageW(wc.hInstance, MAKEINTRESOURCEW(1), IMAGE_ICON, GetSystemMetrics(SM_CXICON),
                                 GetSystemMetrics(SM_CYICON), 0);
    wc.hIconSm = (HICON)LoadImageW(wc.hInstance, MAKEINTRESOURCEW(1), IMAGE_ICON, GetSystemMetrics(SM_CXSMICON),
                                   GetSystemMetrics(SM_CYSMICON), 0);
    RegisterClassExW(&wc);

    memset(&mi, 0, sizeof mi);
    mi.cbSize = sizeof mi;
    if (!GetMonitorInfoW(MonitorFromPoint(zero, MONITOR_DEFAULTTOPRIMARY), &mi))
        SetRect(&mi.rcWork, 0, 0, 1280, 720);
    if (!hostc_env_size(&w, &h))
        hostc_first_size((int)(mi.rcWork.right - mi.rcWork.left), (int)(mi.rcWork.bottom - mi.rcWork.top), &w, &h);
    s_win = CreateWindowExW(0, wc.lpszClassName, wide(title ? title : HOST_APP_NAME, name, 256), style,
                            mi.rcWork.left, mi.rcWork.top, 100, 100, NULL, NULL, wc.hInstance, NULL);
    if (!s_win)
        return 0;
    hostc_handle(s_win);
    /* the frame's size at this monitor's scale, from the window itself */
    fw = fh = 0;
    {
        RECT o, c;
        if (GetWindowRect(s_win, &o) && GetClientRect(s_win, &c)) {
            fw = (int)(o.right - o.left - c.right);
            fh = (int)(o.bottom - o.top - c.bottom);
        }
    }
    r.left = mi.rcWork.left + (mi.rcWork.right - mi.rcWork.left - (w + fw)) / 2;
    r.top = mi.rcWork.top + (mi.rcWork.bottom - mi.rcWork.top - (h + fh)) / 2;
    if (r.top < mi.rcWork.top)
        r.top = mi.rcWork.top;                /* the title bar stays in reach */
    SetWindowPos(s_win, NULL, r.left, r.top, w + fw, h + fh, SWP_NOZORDER | SWP_NOACTIVATE);
    ShowWindow(s_win, SW_SHOW);
    window_changed(1);
    if (hostc_env_on("FF7_FULLSCREEN"))
        full_set(1);
    SetForegroundWindow(s_win);
    return 1;
}

void host_window_close(void)
{
    if (s_win) {
        HWND w = s_win;
        s_win = NULL;
        hostc_handle(NULL);
        hostc_visible(0);
        DestroyWindow(w);
    }
}

void *host_win32_instance(void) { return GetModuleHandleW(NULL); }

void host_window_pixels(int *w, int *h)
{
    *w = *h = 0;
    if (host_window_handle())
        hostc_get_size(w, h);
}

void host_fullscreen(int on)
{
    HWND w = (HWND)host_window_handle();
    if (w)
        PostMessageW(w, WM_APP_FULL, on != 0, 0);
}

void host_cursor(int on)
{
    HWND w = (HWND)host_window_handle();
    hostc_cursor(on);
    if (w)
        PostMessageW(w, WM_APP_ARROW, 0, 0);
}

void host_pump(uint32_t wait_ms)
{
    MSG m;
    if (wait_ms)
        MsgWaitForMultipleObjectsEx(0, NULL, wait_ms == 0xFFFFFFFFu ? INFINITE : wait_ms, QS_ALLINPUT,
                                    MWMO_INPUTAVAILABLE);
    while (PeekMessageW(&m, NULL, 0, 0, PM_REMOVE)) {
        if (m.message == WM_QUIT) {
            hostc_close();
            continue;
        }
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }
}

void host_message_box(const char *text, const char *caption)
{
    WCHAR c[256];
    int n = MultiByteToWideChar(CP_UTF8, 0, text ? text : "", -1, NULL, 0);
    WCHAR *t = (WCHAR *)calloc((size_t)n + 1, sizeof *t);
    if (t)
        MultiByteToWideChar(CP_UTF8, 0, text ? text : "", -1, t, n);
    fprintf(stderr, "%s: %s\n", caption ? caption : HOST_APP_NAME, text ? text : "");
    MessageBoxW((HWND)host_window_handle(), t ? t : L"", wide(caption ? caption : HOST_APP_NAME, c, 256), MB_OK | MB_SETFOREGROUND);
    free(t);
}

/* ---- audio out: WASAPI ------------------------------------------------------------ */
/* KSDATAFORMAT_SUBTYPE_IEEE_FLOAT (ksmedia.h), spelled here */
static const GUID k_subtype_float = { 0x00000003, 0x0000, 0x0010, { 0x80, 0x00, 0x00, 0xAA, 0x00, 0x38, 0x9B, 0x71 } };

typedef struct out_dev {
    IAudioClient       *ac;
    IAudioRenderClient *rc;
    WCHAR              *id;               /* the endpoint's name, to see the default change */
    UINT32              frames;
    int                 ch;
} out_dev;

static HANDLE         s_aev, s_athread;
static volatile LONG  s_astop;
static host_audio_fn  s_afn;
static void          *s_auser;
static int            s_arate;

static void out_close(out_dev *d)
{
    if (d->ac)
        IAudioClient_Stop(d->ac);
    if (d->rc)
        IAudioRenderClient_Release(d->rc);
    if (d->ac)
        IAudioClient_Release(d->ac);
    CoTaskMemFree(d->id);
    memset(d, 0, sizeof *d);
}

static int out_open(out_dev *d, IMMDeviceEnumerator *en)
{
    IMMDevice *dev = NULL;
    WAVEFORMATEXTENSIBLE wf;
    WAVEFORMATEX *mix = NULL;
    HRESULT hr;
    memset(d, 0, sizeof *d);
    if (FAILED(IMMDeviceEnumerator_GetDefaultAudioEndpoint(en, eRender, eConsole, &dev)))
        return 0;
    IMMDevice_GetId(dev, &d->id);
    hr = IMMDevice_Activate(dev, &IID_IAudioClient, CLSCTX_ALL, NULL, (void **)&d->ac);
    IMMDevice_Release(dev);
    if (FAILED(hr)) {
        d->ac = NULL;
        out_close(d);
        return 0;
    }
    IAudioClient_GetMixFormat(d->ac, &mix);
    /* float at the mixer's rate; the shared-mode engine converts */
    memset(&wf, 0, sizeof wf);
    wf.Format.wFormatTag = WAVE_FORMAT_EXTENSIBLE;
    wf.Format.nChannels = (WORD)(mix && mix->nChannels ? mix->nChannels : 2);
    wf.Format.nSamplesPerSec = (DWORD)s_arate;
    wf.Format.wBitsPerSample = 32;
    wf.Format.nBlockAlign = (WORD)(wf.Format.nChannels * 4);
    wf.Format.nAvgBytesPerSec = wf.Format.nSamplesPerSec * wf.Format.nBlockAlign;
    wf.Format.cbSize = 22;
    wf.Samples.wValidBitsPerSample = 32;
    wf.dwChannelMask = wf.Format.nChannels == 2 ? (SPEAKER_FRONT_LEFT | SPEAKER_FRONT_RIGHT)
                       : mix && mix->wFormatTag == WAVE_FORMAT_EXTENSIBLE ? ((WAVEFORMATEXTENSIBLE *)mix)->dwChannelMask : 0;
    wf.SubFormat = k_subtype_float;
    CoTaskMemFree(mix);
    d->ch = wf.Format.nChannels;
    if (FAILED(IAudioClient_Initialize(d->ac, AUDCLNT_SHAREMODE_SHARED,
                                       AUDCLNT_STREAMFLAGS_EVENTCALLBACK | AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM |
                                       AUDCLNT_STREAMFLAGS_SRC_DEFAULT_QUALITY,
                                       300000, 0, (WAVEFORMATEX *)&wf, NULL)) ||
        FAILED(IAudioClient_GetBufferSize(d->ac, &d->frames)) ||
        FAILED(IAudioClient_GetService(d->ac, &IID_IAudioRenderClient, (void **)&d->rc)) ||
        FAILED(IAudioClient_SetEventHandle(d->ac, s_aev)) || FAILED(IAudioClient_Start(d->ac))) {
        out_close(d);
        return 0;
    }
    return 1;
}

/* 1 when the default device is no longer the one that plays */
static int out_moved(const out_dev *d, IMMDeviceEnumerator *en)
{
    IMMDevice *dev = NULL;
    WCHAR *id = NULL;
    int moved = 0;
    if (FAILED(IMMDeviceEnumerator_GetDefaultAudioEndpoint(en, eRender, eConsole, &dev)))
        return 0;
    if (SUCCEEDED(IMMDevice_GetId(dev, &id)) && d->id)
        moved = wcscmp(id, d->id) != 0;
    CoTaskMemFree(id);
    IMMDevice_Release(dev);
    return moved;
}

/* what the device has room for; 0 when it has gone */
static int out_fill(out_dev *d)
{
    static float tmp[2 * 4096];
    UINT32 pad = 0, n, k;
    BYTE *buf;
    if (FAILED(IAudioClient_GetCurrentPadding(d->ac, &pad)))
        return 0;
    for (n = d->frames - pad; n > 0;) {
        UINT32 m = n > 4096 ? 4096 : n;
        if (FAILED(IAudioRenderClient_GetBuffer(d->rc, m, &buf)))
            return 0;
        s_afn(tmp, (int)m, s_auser);
        /* the mixer is stereo; the device may have more channels, or one */
        for (k = 0; k < m; k++) {
            float *o = (float *)buf + (size_t)k * (size_t)d->ch;
            int c;
            if (d->ch == 1) {
                o[0] = (tmp[2 * k] + tmp[2 * k + 1]) * 0.5f;
                continue;
            }
            o[0] = tmp[2 * k];
            o[1] = tmp[2 * k + 1];
            for (c = 2; c < d->ch; c++)
                o[c] = 0;
        }
        IAudioRenderClient_ReleaseBuffer(d->rc, m, 0);
        n -= m;
    }
    return 1;
}

static DWORD WINAPI audio_main(LPVOID p)
{
    IMMDeviceEnumerator *en = NULL;
    out_dev d;
    int have;
    uint64_t looked = host_ticks_ns(), heard = looked;
    (void)p;
    CoInitializeEx(NULL, COINIT_MULTITHREADED);
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);
    CoCreateInstance(&CLSID_MMDeviceEnumerator, NULL, CLSCTX_ALL, &IID_IMMDeviceEnumerator, (void **)&en);
    memset(&d, 0, sizeof d);
    have = en && out_open(&d, en);
    while (!s_astop) {
        uint64_t now;
        if (have) {
            WaitForSingleObject(s_aev, 100);
            if (!s_astop && !out_fill(&d)) {
                out_close(&d);
                have = 0;
            }
            heard = now = host_ticks_ns();
        } else {
            /* no device: the mixer is still asked for sound, for the game keeps time by it */
            static float quiet[2 * 1024];
            WaitForSingleObject(s_aev, 10);
            now = host_ticks_ns();
            if (now - heard > 500000000u)
                heard = now - 500000000u;      /* (the machine slept) */
            while (now - heard >= 1000000000u / (unsigned)s_arate * 256) {
                s_afn(quiet, 256, s_auser);
                heard += (uint64_t)256 * 1000000000u / (unsigned)s_arate;
            }
        }
        if (en && now - looked > 1000000000u) {      /* once a second: is the default still ours */
            looked = now;
            if (have && out_moved(&d, en)) {
                out_close(&d);
                have = 0;
            }
            if (!have)
                have = out_open(&d, en);
        }
    }
    out_close(&d);
    if (en)
        IMMDeviceEnumerator_Release(en);
    CoUninitialize();
    return 0;
}

int host_audio_open(int rate, host_audio_fn fn, void *user)
{
    if (s_athread)
        return 1;
    s_aev = CreateEventW(NULL, FALSE, FALSE, NULL);
    s_afn = fn;
    s_auser = user;
    s_arate = rate;
    s_astop = 0;
    s_athread = CreateThread(NULL, 0, audio_main, NULL, 0, NULL);
    if (!s_athread) {
        CloseHandle(s_aev);
        return 0;
    }
    return 1;
}

void host_audio_close(void)
{
    if (!s_athread)
        return;
    InterlockedExchange(&s_astop, 1);
    SetEvent(s_aev);
    WaitForSingleObject(s_athread, INFINITE);
    CloseHandle(s_athread);
    CloseHandle(s_aev);
    s_athread = s_aev = NULL;
}
