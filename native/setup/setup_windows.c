/* setup_windows.c: the first launch's window on Windows (Win32, common controls 6: host/windows/game.manifest); the work is
 * setup.c.
 *
 *   1 the images of the player's discs: the PC release's, the three of the PlayStation release and, for those who have it,
 *     a Japanese one; each is checked by MD5
 *   2 the data made of them, with progress
 *   3 ready: the files can be put away; Play
 *
 * After an update, or in a new folder, there is only 2, and the game starts by itself. The game's own window comes after
 * this one, in the same run of the program. FF7_SNAPSHOT=DIR writes each page to DIR as a bitmap and goes on by itself. */
#define WIN32_LEAN_AND_MEAN
#define COBJMACROS
#include <windows.h>
#include <commctrl.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "files.h"
#include "setup.h"

#ifndef PW_RENDERFULLCONTENT
#define PW_RENDERFULLCONTENT 2
#endif

#define WM_SETUP_PROGRESS (WM_APP + 1)
#define WM_SETUP_CHECKED  (WM_APP + 2)
#define WM_SETUP_DONE     (WM_APP + 3)
#define WM_SETUP_READ     (WM_APP + 4)

enum { ID_BACK = 100, ID_GO, ID_CANCEL, ID_PLAY, ID_QUIT, ID_NOT_NOW, ID_ANYWAY, ID_FILE = 200 };      /* ID_FILE + each file */
enum { P_ASK = 1, P_WORK, P_RESULT };
enum { W = 588, X = 24, WIDE = 540, BOTTOM = 640, PATHS = SU_PATH };            /* BOTTOM: the buttons' row */

static HWND s_wnd, s_bar, s_status, s_go, s_red, s_line[SETUP_FILES];
static HFONT s_font, s_bold, s_title, s_mono;
static HWND s_ctl[64];
static int s_nctl, s_page, s_todo, s_leaving, s_answer;     /* s_answer: -1 while it is open */
static bool s_anyway;                                       /* data that is not as expected will do */
static UINT s_dpi = 96;
static wchar_t s_file[SETUP_FILES][PATHS];                  /* empty: not chosen */
static SetupChoice s_choice;
static volatile LONG s_read[SETUP_FILES];                   /* of the one being read, in hundredths */
static volatile int s_cancel;
static CRITICAL_SECTION s_lock;                             /* over the next two */
static wchar_t s_status_text[256];
static double s_fraction;
static char s_error[1024];
static wchar_t s_snapshots[MAX_PATH];

/* ---- UTF-8 <-> UTF-16 ---- */
static void to8(const wchar_t *w, char *out, int n) { if (!WideCharToMultiByte(CP_UTF8, 0, w, -1, out, n, NULL, NULL)) out[0] = 0; }
static const wchar_t *to16(const char *s, wchar_t *out, int n)
{
    if (!MultiByteToWideChar(CP_UTF8, 0, s, -1, out, n))
        out[0] = 0;
    return out;
}

/* ---- the folders ---- */
bool setup_host_beside(char *out, size_t bytes)
{
    wchar_t w[PATHS], *s;
    DWORD n = GetModuleFileNameW(NULL, w, PATHS);
    if (n == 0 || n >= PATHS || (s = wcsrchr(w, L'\\')) == NULL)
        return false;
    *s = 0;
    to8(w, out, (int)bytes);
    return out[0] != 0;
}

bool setup_host_system(char *out, size_t bytes)
{
    wchar_t test[PATHS];
    char base[PATHS] = "";
    PWSTR p = NULL;
    DWORD n = GetEnvironmentVariableW(L"FF7_HOMEDIR", test, PATHS);              /* (a test's own) */
    if (n != 0 && n < PATHS) {
        char home[PATHS];
        to8(test, home, sizeof home);
        su_join(base, sizeof base, home, "AppData\\Roaming");
    } else {
        if (SHGetKnownFolderPath(&FOLDERID_RoamingAppData, 0, NULL, &p) == S_OK)
            to8(p, base, sizeof base);
        CoTaskMemFree(p);
    }
    if (!base[0])
        return false;
    su_join(out, bytes, base, SETUP_ID);
    return true;
}

void setup_host_playing(void) {}

/* ---- layout ---- */
static int px(int v) { return MulDiv(v, (int)s_dpi, 96); }
static const wchar_t *base(const wchar_t *p) { return wcsrchr(p, L'\\') ? wcsrchr(p, L'\\') + 1 : p; }

static void clear_page(int page)
{
    int i;
    for (i = 0; i < s_nctl; i++)
        DestroyWindow(s_ctl[i]);
    s_nctl = 0;
    s_page = page;
    s_bar = s_status = s_go = s_red = NULL;
    memset(s_line, 0, sizeof s_line);
}

static HWND add(const wchar_t *cls, const wchar_t *text, DWORD style, int x, int y, int w, int h, int id, HFONT font)
{
    HWND c = CreateWindowExW(0, cls, text, WS_CHILD | WS_VISIBLE | style, px(x), px(y), px(w), px(h), s_wnd,
                             (HMENU)(INT_PTR)id, GetModuleHandleW(NULL), NULL);
    SendMessageW(c, WM_SETFONT, (WPARAM)font, TRUE);
    if (s_nctl < 64)
        s_ctl[s_nctl++] = c;
    return c;
}

/* a text in its own height for the width, which goes on from *y */
static HWND flow(const char *text, int *y, int w, HFONT f, int gap)
{
    static wchar_t s[4096];
    RECT r = { 0, 0, px(w), 0 };
    HDC dc = GetDC(s_wnd);
    HGDIOBJ old = SelectObject(dc, f);
    int h;
    HWND c;
    to16(text, s, 4096);
    DrawTextW(dc, s, -1, &r, DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX | DT_EDITCONTROL);
    SelectObject(dc, old);
    ReleaseDC(s_wnd, dc);
    h = MulDiv(r.bottom, 96, (int)s_dpi) + 2;
    c = add(L"STATIC", s, SS_LEFT | SS_NOPREFIX | SS_EDITCONTROL, X, *y, w, h, 0, f);
    *y += h + gap;
    return c;
}

/* the buttons' row, right to left: the default one first */
static void buttons(const wchar_t *const *names, const int *ids, int n)
{
    int x = X + WIDE, i;
    for (i = 0; i < n; i++) {
        bool first = i == 0 && ids[i] != ID_CANCEL;
        int w = ids[i] == ID_ANYWAY ? 130 : 104;
        HWND b;
        x -= w;
        b = add(L"BUTTON", names[i], WS_TABSTOP | (first ? BS_DEFPUSHBUTTON : BS_PUSHBUTTON), x, BOTTOM, w, 28, ids[i], s_font);
        if (i == 0)
            SetFocus(b);
        x -= 10;
    }
}

/* ---- FF7_SNAPSHOT: each page to a file, then on as its default button goes ---- */
static void snapshot(void)
{
    static int n;
    wchar_t path[MAX_PATH * 2];
    RECT r;
    HDC dc = GetDC(s_wnd), mem = CreateCompatibleDC(dc);
    HBITMAP bm;
    HGDIOBJ old;
    BITMAPFILEHEADER fh = { 0x4D42, 0, 0, 0, sizeof fh + sizeof(BITMAPINFOHEADER) };
    BITMAPINFOHEADER ih = { sizeof ih, 0, 0, 1, 32, BI_RGB, 0, 0, 0, 0, 0 };
    void *bits;
    FILE *f;
    GetClientRect(s_wnd, &r);
    bm = CreateCompatibleBitmap(dc, r.right, r.bottom);
    old = SelectObject(mem, bm);
    PrintWindow(s_wnd, mem, PW_CLIENTONLY | PW_RENDERFULLCONTENT);
    ih.biWidth = r.right;
    ih.biHeight = r.bottom;
    ih.biSizeImage = (DWORD)(r.right * r.bottom * 4);
    fh.bfSize = fh.bfOffBits + ih.biSizeImage;
    bits = calloc(1, ih.biSizeImage);
    SelectObject(mem, old);
    _snwprintf(path, MAX_PATH * 2, L"%ls\\page%02d.bmp", s_snapshots, ++n);
    if (bits && GetDIBits(dc, bm, 0, (UINT)r.bottom, bits, (BITMAPINFO *)&ih, DIB_RGB_COLORS) && (f = _wfopen(path, L"wb")) != NULL) {
        fwrite(&fh, sizeof fh, 1, f);
        fwrite(&ih, sizeof ih, 1, f);
        fwrite(bits, ih.biSizeImage, 1, f);
        fclose(f);
    }
    free(bits);
    DeleteObject(bm);
    DeleteDC(mem);
    ReleaseDC(s_wnd, dc);
}

static bool reading_any(void)
{
    int f;
    for (f = 0; f < SETUP_FILES; f++)
        if (s_choice.checking[f])
            return true;
    return false;
}

static void CALLBACK snapshot_due(HWND w, UINT m, UINT_PTR id, DWORD t)
{
    (void)m, (void)t;
    if (reading_any())
        return;                                 /* (a file's line is to come: the timer goes on) */
    KillTimer(w, id);
    snapshot();
    if (s_page == P_ASK && setup_can_go(&s_choice))
        PostMessageW(w, WM_COMMAND, ID_GO, 0);
    else if (s_page != P_WORK)
        s_answer = 0;
}

static void page_shown(void)
{
    if (s_snapshots[0])
        SetTimer(s_wnd, 1, 400, snapshot_due);
}

/* ---- 1: the files ---- */

/* each file's lines, from its check; one that adds to the game and does not match is left out */
static void show_checks(void)
{
    static wchar_t t[2048];
    static char name[PATHS * 3], line[2048];
    int f;
    if (s_go)
        EnableWindow(s_go, setup_can_go(&s_choice));
    for (f = 0; f < SETUP_FILES; f++) {
        if (!s_line[f])
            continue;
        if (s_choice.checking[f]) {
            _snwprintf(t, 2048, L"%.200ls: checking, %ld%%", base(s_file[f]), s_read[f]);
        } else if (s_choice.chosen[f]) {
            to8(base(s_file[f]), name, sizeof name);
            setup_check_text(f, name, &s_choice.check[f], line, sizeof line);
            to16(line, t, 2048);
        } else if (setup_has(f)) {
            to16(SETUP_HERE_TEXT, t, 2048);
        } else {
            _snwprintf(t, 2048, L"Expected MD5     %hs", setup_file_md5(f));
        }
        SetWindowTextW(s_line[f], t);
        InvalidateRect(s_line[f], NULL, TRUE);
    }
}

static void start_check(int f);

static void page_ask(void)
{
    static const wchar_t *const first[] = { L"Set Up", L"Quit" }, *const adding[] = { L"Add", L"Not Now" };
    static const int first_id[] = { ID_GO, ID_QUIT }, adding_id[] = { ID_GO, ID_NOT_NOW };
    enum { LINES = 60 };                        /* the height of the four lines that a check can have */
    int y = 14, f;
    clear_page(P_ASK);
    flow(setup_ask_title(), &y, WIDE, s_title, 6);
    flow(setup_ask_text(), &y, WIDE, s_font, 10);
    for (f = 0; f < SETUP_FILES; f++) {
        if (!setup_has(f))
            add(L"BUTTON", L"Choose...", WS_TABSTOP | BS_PUSHBUTTON, X + WIDE - 104, y - 4, 104, 28, ID_FILE + f, s_font);
        flow(setup_file_title(f), &y, WIDE - 120, s_bold, 1);
        flow(setup_file_adds(f), &y, WIDE - 120, s_font, 1);
        s_line[f] = add(L"STATIC", L"", SS_LEFT | SS_NOPREFIX | SS_EDITCONTROL, X, y, WIDE, LINES, 0, s_mono);
        y += LINES + 5;
    }
    if (setup_asked_for())
        buttons(adding, adding_id, 2);
    else
        buttons(first, first_id, 2);
    s_go = GetDlgItem(s_wnd, ID_GO);
    for (f = 0; f < SETUP_FILES; f++)
        if (s_file[f][0] && !s_choice.chosen[f] && !s_choice.checking[f])       /* (named on the command line) */
            start_check(f);
    show_checks();
    page_shown();
}

typedef struct Check { int file; wchar_t path[PATHS]; SetupCheck c; } Check;

static void reading(void *ctx, double done)
{
    int f = ((Check *)ctx)->file;
    LONG now = (LONG)(done * 100);
    if (now != s_read[f]) {
        s_read[f] = now;
        PostMessageW(s_wnd, WM_SETUP_READ, 0, 0);
    }
}

static DWORD WINAPI check_thread(LPVOID p)
{
    Check *j = p;
    char path[PATHS * 3];
    to8(j->path, path, sizeof path);
    setup_check(path, j->file, &j->c, reading, j, NULL);
    PostMessageW(s_wnd, WM_SETUP_CHECKED, 0, (LPARAM)j);
    return 0;
}

static void start_check(int f)
{
    Check *j = calloc(1, sizeof *j);
    HANDLE h;
    if (!j)
        return;
    j->file = f;
    wcscpy(j->path, s_file[f]);
    s_choice.chosen[f] = false;
    s_choice.checking[f] = true;
    s_read[f] = 0;
    show_checks();
    if ((h = CreateThread(NULL, 0, check_thread, j, 0, NULL)) != NULL)
        CloseHandle(h);
    else
        PostMessageW(s_wnd, WM_SETUP_CHECKED, 0, (LPARAM)j);
}

static void checked(Check *j)
{
    if (!wcscmp(j->path, s_file[j->file])) {    /* (else another was chosen since) */
        s_choice.check[j->file] = j->c;
        s_choice.chosen[j->file] = true;
        s_choice.checking[j->file] = false;
        show_checks();
    }
    free(j);
}

/* a file goes to its own place, wherever it was chosen; one that is none of them to where it was chosen */
static void picked(const wchar_t *path, int chosen)
{
    char p[PATHS * 3];
    int f;
    if (wcslen(path) >= PATHS)
        return;
    to8(path, p, sizeof p);
    f = setup_file_of(p);
    f = f < 0 ? chosen : f;
    wcscpy(s_file[f], path);
    start_check(f);
}

static void pick(int chosen)
{
    static const COMDLG_FILTERSPEC kind[2] = { { L"Disc images (*.iso;*.bin;*.img)", L"*.iso;*.bin;*.img" },
                                               { L"All files", L"*.*" } };
    IFileOpenDialog *d;
    IShellItemArray *all;
    IShellItem *it;
    PWSTR p;
    DWORD o, n = 0, i;
    if (FAILED(CoCreateInstance(&CLSID_FileOpenDialog, NULL, CLSCTX_INPROC_SERVER, &IID_IFileOpenDialog, (void **)&d)))
        return;
    IFileOpenDialog_GetOptions(d, &o);
    IFileOpenDialog_SetOptions(d, o | FOS_ALLOWMULTISELECT | FOS_FORCEFILESYSTEM);         /* (all at once, if they lie together) */
    IFileOpenDialog_SetFileTypes(d, 2, kind);
    if (SUCCEEDED(IFileOpenDialog_Show(d, s_wnd)) && SUCCEEDED(IFileOpenDialog_GetResults(d, &all))) {
        IShellItemArray_GetCount(all, &n);
        for (i = 0; i < n; i++) {
            if (FAILED(IShellItemArray_GetItemAt(all, i, &it)))
                continue;
            if (SUCCEEDED(IShellItem_GetDisplayName(it, SIGDN_FILESYSPATH, &p))) {
                picked(p, chosen);
                CoTaskMemFree(p);
            }
            IShellItem_Release(it);
        }
        IShellItemArray_Release(all);
    }
    IFileOpenDialog_Release(d);
}

/* ---- 2: the data ---- */
static void progress(void *ctx, double f, const char *s)
{
    (void)ctx;
    EnterCriticalSection(&s_lock);
    s_fraction = f;
    if (s)
        to16(s, s_status_text, 256);
    LeaveCriticalSection(&s_lock);
    PostMessageW(s_wnd, WM_SETUP_PROGRESS, 0, 0);
}

/* a question about files that do not match, its buttons with their own words where Windows has that (common controls 6) */
static bool agreed(const SetupDoubt *d)
{
    static wchar_t text[2048], yes[64], no[64], title[128];
    TASKDIALOG_BUTTON b[2] = { { IDYES, yes }, { IDNO, no } };
    TASKDIALOGCONFIG c = { .cbSize = sizeof c };
    HMODULE lib = GetModuleHandleW(L"comctl32.dll");
    HRESULT (WINAPI *ask)(const TASKDIALOGCONFIG *, int *, int *, BOOL *) =
        (HRESULT (WINAPI *)(const TASKDIALOGCONFIG *, int *, int *, BOOL *))(void *)GetProcAddress(lib, "TaskDialogIndirect");
    int answer = 0;
    if (s_snapshots[0] || setup_told_anyway())
        return setup_told_anyway();
    to16(d->text, text, 2048);
    to16(d->yes, yes, 64);
    to16(d->no, no, 64);
    to16(d->title, title, 128);
    c.hwndParent = s_wnd;
    c.dwFlags = TDF_ALLOW_DIALOG_CANCELLATION | TDF_POSITION_RELATIVE_TO_WINDOW;
    c.pszWindowTitle = L"" SETUP_GAME;
    c.pszMainIcon = TD_WARNING_ICON;
    c.pszMainInstruction = title;
    c.pszContent = text;
    c.cButtons = 2;
    c.pButtons = b;
    c.nDefaultButton = IDNO;
    if (ask && SUCCEEDED(ask(&c, &answer, NULL, NULL)))
        return answer == IDYES;
    wcsncat(text, L"\n\nYes: ", 2047 - wcslen(text));
    wcsncat(text, yes, 2047 - wcslen(text));
    wcsncat(text, L". No: ", 2047 - wcslen(text));
    wcsncat(text, no, 2047 - wcslen(text));
    return MessageBoxW(s_wnd, text, title, MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2) == IDYES;
}

static void work(int todo);

static void go(void)
{
    SetupDoubt d;
    int n;
    if (!setup_can_go(&s_choice))
        return;
    for (n = 0; n < SETUP_DOUBTS; n++)
        if (setup_doubt(&s_choice, n, &d) && !setup_answer(&s_choice, n, agreed(&d))) {
            if (s_snapshots[0])
                s_answer = 0;
            return;
        }
    s_anyway = setup_any_anyway(&s_choice);
    work(SETUP_ASK);
}

static void work_main(void *ctx)
{
    static char path[SETUP_FILES][PATHS * 3];
    const char *files[SETUP_FILES] = { NULL };
    int f, ok;
    (void)ctx;
    for (f = 0; f < SETUP_FILES; f++)
        if (setup_takes(&s_choice, f)) {
            to8(s_file[f], path[f], sizeof path[f]);
            files[f] = path[f];
        }
    ok = setup_work(s_todo == SETUP_ASK ? files : NULL, s_anyway, progress, NULL, &s_cancel, s_error, sizeof s_error);
    PostMessageW(s_wnd, WM_SETUP_DONE, (WPARAM)ok, 0);
}

static void work(int todo)
{
    static const wchar_t *const b[] = { L"Cancel" };
    static const int id[] = { ID_CANCEL };
    int y = 20;
    s_todo = todo;
    s_cancel = 0;
    clear_page(P_WORK);
    flow(todo == SETUP_ASK ? SETUP_WORK_TITLE : SETUP_AGAIN_TITLE, &y, WIDE, s_title, 20);
    s_bar = add(PROGRESS_CLASSW, L"", 0, X, y, WIDE, 22, 0, s_font);
    SendMessageW(s_bar, PBM_SETRANGE32, 0, 1000);
    s_status = add(L"STATIC", L"Starting", SS_LEFT | SS_NOPREFIX, X, y + 32, WIDE, 44, 0, s_font);
    if (todo == SETUP_ASK)
        buttons(b, id, 1);
    page_shown();
    if (!setup_thread(work_main, NULL, false)) {
        snprintf(s_error, sizeof s_error, "Windows started no thread for it.");
        PostMessageW(s_wnd, WM_SETUP_DONE, 0, 0);
    }
}

static void stop(void)
{
    HWND b = GetDlgItem(s_wnd, ID_CANCEL);
    s_cancel = 1;
    if (b)
        EnableWindow(b, FALSE);
    if (s_status)
        SetWindowTextW(s_status, L"Stopping...");
}

/* ---- 3: the result ---- */
static void page_failed(const char *title, const char *why, const wchar_t *back)
{
    const wchar_t *const names[] = { back, L"Quit" }, *const only[] = { L"Quit" }, *const three[] = { back, L"" SETUP_ANYWAY, L"Quit" };
    static const int ids[] = { ID_BACK, ID_QUIT }, only_id[] = { ID_QUIT }, three_ids[] = { ID_BACK, ID_ANYWAY, ID_QUIT };
    int y = 20;
    clear_page(P_RESULT);
    flow(title, &y, WIDE, s_title, 16);
    s_red = flow(why, &y, WIDE, s_font, 0);
    if (back && setup_differs())
        buttons(three, three_ids, 3);
    else if (back)
        buttons(names, ids, 2);
    else
        buttons(only, only_id, 1);
    page_shown();
}

static void done(int ok)
{
    static const wchar_t *const names[] = { L"Play", L"Quit" };
    static const int ids[] = { ID_PLAY, ID_QUIT };
    s_page = P_RESULT;
    if (s_leaving) {
        s_answer = 0;
    } else if (ok && s_todo != SETUP_ASK) {
        s_answer = 1;
    } else if (ok) {
        static char saves[PATHS + 512];
        int y = 20;
        clear_page(P_RESULT);
        flow(SETUP_DONE_TITLE, &y, WIDE, s_title, 12);
        flow(SETUP_DONE_TEXT, &y, WIDE, s_bold, 12);
        setup_saves_text(saves, sizeof saves);
        flow(saves, &y, WIDE, s_font, 12);
        flow(SETUP_KEYS_TEXT " F11 or Alt+Enter switches to full screen and back.", &y, WIDE, s_font, 12);
        if (setup_more_text()[0])
            flow(setup_more_text(), &y, WIDE, s_font, 0);
        buttons(names, ids, 2);
        page_shown();
    } else if (s_cancel) {
        page_ask();
    } else {
        page_failed(SETUP_FAIL_TITLE, s_error, s_todo == SETUP_ASK ? L"Back" : L"Choose Files");
    }
}

/* the window closed: a setup under way is stopped first, and clears up after itself */
static void leave(void)
{
    if (s_page == P_WORK) {
        s_leaving = 1;
        stop();
    } else {
        s_answer = 0;
    }
}

/* ---- the window ---- */
static LRESULT CALLBACK proc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    switch (m) {
    case WM_CTLCOLORSTATIC: {
        HWND c = (HWND)lp;
        int f;
        SetBkMode((HDC)wp, TRANSPARENT);
        for (f = 0; f < SETUP_FILES; f++)
            if (c == s_line[f] && !s_choice.checking[f] && (s_choice.chosen[f] || setup_has(f)))
                SetTextColor((HDC)wp, !s_choice.chosen[f] || s_choice.check[f].ok ? RGB(0, 128, 0) : RGB(192, 0, 0));
        if (c == s_red)
            SetTextColor((HDC)wp, RGB(192, 0, 0));
        return (LRESULT)GetSysColorBrush(COLOR_WINDOW);
    }
    case WM_COMMAND: {
        int id = LOWORD(wp);
        if (id >= ID_FILE && id < ID_FILE + SETUP_FILES)
            pick(id - ID_FILE);
        switch (id) {
        case ID_GO: go(); break;
        case ID_ANYWAY: s_anyway = true; work(s_todo); break;
        case ID_BACK: page_ask(); break;
        case ID_CANCEL: stop(); break;
        case ID_PLAY: s_answer = 1; break;
        case ID_NOT_NOW: setup_want_no_files(); s_answer = 1; break;
        case ID_QUIT: leave(); break;           /* (Escape, IDCANCEL by IsDialogMessage: nothing) */
        }
        return 0;
    }
    case WM_SETUP_CHECKED: checked((Check *)lp); return 0;
    case WM_SETUP_READ: show_checks(); return 0;
    case WM_SETUP_PROGRESS:
        if (s_bar) {
            EnterCriticalSection(&s_lock);
            SendMessageW(s_bar, PBM_SETPOS, (WPARAM)(s_fraction * 1000), 0);
            if (!s_cancel)
                SetWindowTextW(s_status, s_status_text);
            LeaveCriticalSection(&s_lock);
        }
        return 0;
    case WM_SETUP_DONE: done((int)wp); return 0;
    case WM_CLOSE: leave(); return 0;
    }
    return DefWindowProcW(w, m, wp, lp);
}

static HFONT font(LOGFONTW lf, int size, int weight, const wchar_t *face)
{
    if (weight)
        lf.lfWeight = weight;
    if (face)
        wcscpy(lf.lfFaceName, face);
    lf.lfHeight = MulDiv(lf.lfHeight, size, 100);
    return CreateFontIndirectW(&lf);
}

bool setup_host_screens(int todo)
{
    const DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    INITCOMMONCONTROLSEX icc = { sizeof icc, ICC_PROGRESS_CLASS | ICC_STANDARD_CLASSES };
    HMODULE user = GetModuleHandleW(L"user32.dll"), inst = GetModuleHandleW(NULL);
    UINT (WINAPI *dpi_of)(HWND) = (UINT (WINAPI *)(HWND))(void *)GetProcAddress(user, "GetDpiForWindow");
    BOOL (WINAPI *adjust)(RECT *, DWORD, BOOL, DWORD, UINT) =
        (BOOL (WINAPI *)(RECT *, DWORD, BOOL, DWORD, UINT))(void *)GetProcAddress(user, "AdjustWindowRectExForDpi");
    WNDCLASSW wc = { 0 };
    NONCLIENTMETRICSW ncm = { .cbSize = sizeof ncm };
    LOGFONTW lf;
    MONITORINFO mi = { .cbSize = sizeof mi };
    RECT r = { 0, 0, 0, 0 };
    UINT real;
    MSG msg;
    HDC dc = GetDC(NULL);
    LPWSTR *argv;
    int sys = GetDeviceCaps(dc, LOGPIXELSY), argc = 0, i;
    bool com;

    ReleaseDC(NULL, dc);
    InitializeCriticalSection(&s_lock);
    InitCommonControlsEx(&icc);
    com = SUCCEEDED(CoInitializeEx(NULL, COINIT_APARTMENTTHREADED));
    if (GetEnvironmentVariableW(L"FF7_SNAPSHOT", s_snapshots, MAX_PATH) >= MAX_PATH)
        s_snapshots[0] = 0;
    wc.lpfnWndProc = proc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursorW(NULL, (LPCWSTR)IDC_ARROW);
    wc.hbrBackground = GetSysColorBrush(COLOR_WINDOW);
    wc.hIcon = LoadIconW(inst, MAKEINTRESOURCEW(1));
    wc.lpszClassName = L"FinalFantasyVIISetup";
    RegisterClassW(&wc);
    s_wnd = CreateWindowExW(0, wc.lpszClassName, L"" SETUP_GAME, style, CW_USEDEFAULT, CW_USEDEFAULT, 100, 100, NULL, NULL, inst, NULL);
    s_dpi = dpi_of ? dpi_of(s_wnd) : (UINT)sys;
    if (!s_dpi)
        s_dpi = 96;
    GetMonitorInfoW(MonitorFromWindow(s_wnd, MONITOR_DEFAULTTONEAREST), &mi);
    for (real = s_dpi;; s_dpi -= 4) {           /* (smaller where the screen has not the height for it) */
        r.left = r.top = 0;
        r.right = px(W);
        r.bottom = px(BOTTOM + 48);
        if (!adjust || !adjust(&r, style, FALSE, 0, real))
            AdjustWindowRect(&r, style, FALSE);
        if (r.bottom - r.top <= mi.rcWork.bottom - mi.rcWork.top || s_dpi <= 72)
            break;
    }
    SetWindowPos(s_wnd, NULL, (mi.rcWork.left + mi.rcWork.right - r.right + r.left) / 2,
                 max(mi.rcWork.top, (mi.rcWork.top + mi.rcWork.bottom - r.bottom + r.top) / 2), r.right - r.left, r.bottom - r.top, SWP_NOZORDER);
    SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof ncm, &ncm, 0);
    lf = ncm.lfMessageFont;                     /* (in the whole desktop's size) */
    lf.lfHeight = MulDiv(lf.lfHeight, (int)s_dpi, sys > 0 ? sys : 96);
    s_font = font(lf, 100, 0, NULL);
    s_bold = font(lf, 100, FW_SEMIBOLD, NULL);
    s_title = font(lf, 150, FW_SEMIBOLD, NULL);
    s_mono = font(lf, 100, 0, L"Consolas");
    s_answer = -1;
    argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    for (i = 1; argv && i + 1 < argc; i++) {
        char p[PATHS * 3];
        if (wcscmp(argv[i], L"--file") || wcslen(argv[++i]) >= PATHS)
            continue;
        to8(argv[i], p, sizeof p);
        if (setup_file_of(p) >= 0)
            wcscpy(s_file[setup_file_of(p)], argv[i]);
    }
    LocalFree(argv);
    if (todo == SETUP_STUCK)
        page_failed(SETUP_STUCK_TITLE, setup_trouble(), NULL);
    else if (todo == SETUP_ASK)
        page_ask();
    else
        work(todo);
    ShowWindow(s_wnd, SW_SHOWNORMAL);
    SetForegroundWindow(s_wnd);
    while (s_answer < 0 && GetMessageW(&msg, NULL, 0, 0) > 0) {
        if (!IsDialogMessageW(s_wnd, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    clear_page(0);
    DestroyWindow(s_wnd);
    UnregisterClassW(wc.lpszClassName, inst);
    DeleteObject(s_font);
    DeleteObject(s_bold);
    DeleteObject(s_title);
    DeleteObject(s_mono);
    if (com)
        CoUninitialize();
    return s_answer == 1;
}
