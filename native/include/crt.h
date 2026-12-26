/* crt.h: the C library and the bits of Windows that the game's own code calls.
 *
 * tools/nativize writes a call sprintf(...) as ff7_sprintf(...). The decompilation declares most of
 * them as int f(...), so an address goes in and comes out as the 32 bits that stand for it (ref.h).
 * crt_ptr takes either kind. The functions are in platform/os/crt.cpp. */
#ifndef FF7_CRT_H
#define FF7_CRT_H

#include <stddef.h>
#include "ref.h"

#ifdef __cplusplus

/* an address, given as its 32 bits, as a pointer or as a ref */
struct crt_ptr {
    void *p;
    crt_ptr(int n) : p(ref_ptr((uint32_t)n)) {}
    crt_ptr(unsigned n) : p(ref_ptr(n)) {}
    crt_ptr(const volatile void *q) : p((void *)q) {}
    template <class T> crt_ptr(const ref<T> &r) : p(ref_ptr(r.bits)) {}
    operator char *() const { return (char *)p; }
};

/* ---- printing ---------------------------------------------------------------------------------
 * The arguments are laid out as the original's stack had them, in 32-bit words: a double takes two,
 * and the game sometimes passes one as its two halves. */
inline void crt_put(uint32_t *&w, int v) { *w++ = (uint32_t)v; }
inline void crt_put(uint32_t *&w, unsigned v) { *w++ = v; }
inline void crt_put(uint32_t *&w, long v) { *w++ = (uint32_t)v; }
inline void crt_put(uint32_t *&w, unsigned long v) { *w++ = (uint32_t)v; }
inline void crt_put(uint32_t *&w, long long v) { __builtin_memcpy(w, &v, 8); w += 2; }
inline void crt_put(uint32_t *&w, unsigned long long v) { __builtin_memcpy(w, &v, 8); w += 2; }
inline void crt_put(uint32_t *&w, double v) { __builtin_memcpy(w, &v, 8); w += 2; }
inline void crt_put(uint32_t *&w, const volatile void *p) { *w++ = (uint32_t)ref_bits(p); }
template <class T> inline void crt_put(uint32_t *&w, const ref<T> &r) { *w++ = r.bits; }

/* fmt with n words of arguments into out; returns the characters written */
int crt_format(char *out, const char *fmt, const uint32_t *words, int n);
int crt_fprint(int file, const char *fmt, const uint32_t *words, int n);

template <class... A> inline int ff7_sprintf(crt_ptr out, crt_ptr fmt, const A &... a)
{
    uint32_t words[sizeof...(A) * 2 + 1], *w = words;
    int all[] = { 0, (crt_put(w, a), 0)... };
    (void)all;
    return crt_format(out, fmt, words, (int)(w - words));
}
template <class... A> inline int ff7_fprintf(int file, crt_ptr fmt, const A &... a)
{
    uint32_t words[sizeof...(A) * 2 + 1], *w = words;
    int all[] = { 0, (crt_put(w, a), 0)... };
    (void)all;
    return crt_fprint(file, fmt, words, (int)(w - words));
}
/* args: the address of the caller's own words */
int ff7_vsprintf(crt_ptr out, crt_ptr fmt, crt_ptr args);

/* ---- memory and strings ------------------------------------------------------------------------ */
int ff7_malloc(int n);                          /* cleared: the game must not depend on what was there */
int ff7_free(int p);
/* os.h has a ff7_calloc too, for native pointers; the game's calls give two ints and get this one */
int crt_calloc(int n, int size);
template <class T> struct crt_is_int;
template <> struct crt_is_int<int> { typedef int yes; };
template <class T> inline typename crt_is_int<T>::yes ff7_calloc(T n, T size) { return crt_calloc(n, size); }

int ff7_memcpy(crt_ptr to, crt_ptr from, unsigned n);        /* the two may overlap */
int ff7_memset(crt_ptr to, int v, unsigned n);
int ff7_memcmp(crt_ptr a, crt_ptr b, unsigned n);
unsigned ff7_strlen(crt_ptr s);
int ff7_strcpy(crt_ptr to, crt_ptr from);
int ff7_strcat(crt_ptr to, crt_ptr from);
int ff7_strcmp(crt_ptr a, crt_ptr b);
int ff7_strncpy(crt_ptr to, crt_ptr from, int n);
int ff7_strncmp(crt_ptr a, crt_ptr b, int n);
int ff7__strcmpi(crt_ptr a, crt_ptr b);
int ff7_tolower(int c);
int ff7_toupper(int c);
int ff7_isdigit(int c);
int ff7_isspace(int c);
int ff7_atoi(crt_ptr s);
double ff7_atof(crt_ptr s);
int ff7__itoa(int v, crt_ptr out, int radix);
int ff7__splitpath(crt_ptr path, crt_ptr drive, crt_ptr dir, crt_ptr name, crt_ptr ext);
int ff7__makepath(crt_ptr out, crt_ptr drive, crt_ptr dir, crt_ptr name, crt_ptr ext);

/* ---- numbers ------------------------------------------------------------------------------------- */
inline int ff7_abs(int v) { return v < 0 ? (int)(0u - (unsigned)v) : v; }
int ff7_rand(void);                             /* Visual C++'s own row of numbers */
int ff7_srand(int seed);
int ff7_qsort(crt_ptr base, int n, int size, int compare);
double ff7_acos(double);
double ff7_asin(double);
double ff7_atan(double);
double ff7_atan2(double, double);
double ff7_cos(double);
double ff7_cosh(double);
double ff7_exp(double);
double ff7_fabs(double);
double ff7_fmod(double, double);
double ff7_log10(double);
double ff7_pow(double, double);
double ff7_sin(double);
double ff7_sinh(double);
double ff7_sqrt(double);
double ff7_tan(double);
double ff7_tanh(double);

/* ---- files ---------------------------------------------------------------------------------------
 * A FILE * and a descriptor are both a place in one table, from 16 up. */
int ff7_fopen(crt_ptr path, crt_ptr mode);
int ff7_fclose(int f);
int ff7_fread(crt_ptr to, int size, int n, int f);
int ff7_fwrite(crt_ptr from, int size, int n, int f);
int ff7_fgets(crt_ptr to, int n, int f);
int ff7_fseek(int f, int at, int from);
int ff7_ftell(int f);
int ff7__open(crt_ptr path, int flags, int mode = 0);
int ff7__close(int fd);
int ff7__read(int fd, crt_ptr to, unsigned n);
int ff7__write(int fd, crt_ptr from, unsigned n);
int ff7__lseek(int fd, int at, int from);
int ff7__tell(int fd);
int ff7__filelength(int fd);
int ff7__unlink(crt_ptr path);
int ff7_rename(crt_ptr from, crt_ptr to);
int ff7__mkdir(crt_ptr path);
int ff7__chdir(crt_ptr path);
int ff7__getcwd(crt_ptr out, int cap);
int ff7__findfirst(crt_ptr pattern, crt_ptr info);
int ff7__findnext(int h, crt_ptr info);
int ff7__findclose(int h);

/* ---- time, threads, the end ------------------------------------------------------------------------ */
int ff7_time(crt_ptr out);
int ff7_clock(void);                            /* thousandths of a second */
int ff7__beginthread(int fn, int stack, int arg);
int ff7__endthread(void);
int ff7_atexit(void (*fn)());

/* ---- Windows ----------------------------------------------------------------------------------------
 * What the game's own files still ask for. The window, DirectX and the registry are not here: their
 * files are replaced (config/replaced.d). */
int ff7_GetCurrentDirectoryA(int cap, crt_ptr out);
int ff7_lstrlenA(crt_ptr s);
int ff7_SetRect(crt_ptr rect, int left, int top, int right, int bottom);
int ff7_OutputDebugStringA(crt_ptr s);
int ff7_MessageBoxA(int window, crt_ptr text, crt_ptr caption, int kind);
int ff7_GetAsyncKeyState(int vk);
int ff7_GetKeyState(int vk);
int ff7_timeGetTime(void);
int ff7_Sleep(int ms);
int ff7_WaitMessage(void);                      /* nothing is drawn: rest until the next tick */
int ff7_PeekMessageA(crt_ptr msg, int window, int lo, int hi, int remove);   /* pumps; never a message */
int ff7_SendMessageA(int window, int msg, int w, int l);                     /* WM_CLOSE ends the game */
int ff7_LoadLibraryA(crt_ptr name);             /* none: there are no plug-in drivers */
int ff7_GetProcAddress(int lib, crt_ptr name);
/* nothing answers to these here, and the game asks nothing back */
inline int ff7_TranslateMessage(crt_ptr) { return 0; }
inline int ff7_DispatchMessageA(crt_ptr) { return 0; }
inline int ff7_DefWindowProcA(int, int, int, int) { return 0; }
inline int ff7_DestroyWindow(int) { return 1; }
inline int ff7_GetActiveWindow(void) { return 0; }
inline int ff7_SystemParametersInfoA(int, int, crt_ptr, int) { return 1; }
inline int ff7_ShowCursor(int show) { return show ? 0 : -1; }
inline int ff7_CoInitialize(int) { return 0; }
inline int ff7_CoUninitialize(void) { return 0; }
/* the debug text the game wrote over its picture with GDI; it has no switch in the finished game */
inline int ff7_SetBkColor(int, int) { return 0; }
inline int ff7_SetTextColor(int, int) { return 0; }
inline int ff7_TextOutA(int, int, int, crt_ptr, int) { return 1; }

/* ---- new and delete ----------------------------------------------------------------------------------
 * The game's objects come from its own heap. These are for the game's sources alone, so they are
 * always inlined and never become the whole program's (its drivers and libraries use new too). */
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winline-new-delete"
#endif
#define CRT_NEW extern __inline__ __attribute__((gnu_inline, always_inline))
CRT_NEW void *operator new(size_t n) { return ref_ptr((uint32_t)ff7_malloc((int)n)); }
CRT_NEW void *operator new[](size_t n) { return ref_ptr((uint32_t)ff7_malloc((int)n)); }
CRT_NEW void operator delete(void *p) noexcept { ff7_free(ref_bits(p)); }
CRT_NEW void operator delete[](void *p) noexcept { ff7_free(ref_bits(p)); }
CRT_NEW void operator delete(void *p, size_t) noexcept { ff7_free(ref_bits(p)); }
CRT_NEW void operator delete[](void *p, size_t) noexcept { ff7_free(ref_bits(p)); }
#undef CRT_NEW
#ifdef __clang__
#pragma clang diagnostic pop
#endif

#endif
#endif
