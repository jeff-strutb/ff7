/* ref.h: how the game's records hold pointers in a 64-bit program.
 *
 * The game was written for 32-bit pointers, and its records, its files and its own arithmetic
 * all count on a pointer being four bytes. Everything the game can point at (its code, its data,
 * its thread's stack and its heap) is part of the program itself, the heap and the stack as cleared
 * data (platform/os/mem.c). So how far a byte lies behind the program's first one says which byte it
 * is. A record keeps that distance in 32 bits, as a ref<T>; code works on native pointers.
 *
 *   AT(T *, n)   the native pointer that the 32 bits n stand for (0 is the null pointer)
 *   REF(p)       the 32 bits that stand for a native pointer, or for a ref
 *
 * Systems put a program where they like, somewhere else each time. The distances stay the same in
 * every run of one build, which is what a quick save counts on (platform/os/quick.cpp).
 *
 * The program with all of this stays under 2 GB: the game tests pointers as signed numbers. */
#ifndef FF7_REF_H
#define FF7_REF_H

#include <stdint.h>

#include "kept.h"

/* the program's first byte: its own header */
#ifdef __cplusplus
extern "C"
#else
extern
#endif
#if defined(__APPLE__)
__attribute__((visibility("hidden"))) const char ref_image[] __asm__("__mh_execute_header");
#elif defined(_WIN32)
const char ref_image[] __asm__("__ImageBase");
#else
__attribute__((visibility("hidden"))) const char ref_image[] __asm__("__ehdr_start");
#endif

/* Where that is, as a number the compiler knows nothing of. It must not see that a pointer is made from
 * ref_image: it would take what lies there for a part of that one constant, which nothing ever changes
 * and no other variable shares, and leave out writes and reads that the game needs. */
static inline uintptr_t ref_start(void)
{
    uintptr_t p = (uintptr_t)ref_image;
    __asm__("" : "+r"(p));
    return p;
}

#ifdef __cplusplus

#ifdef FF7_REF_CHECK
extern "C" void ref_outside(const void *p);     /* os/mem.c: names the pointer and stops */
#endif

inline int ref_bits(const volatile void *p)
{
#ifdef FF7_REF_CHECK
    if (p && (uintptr_t)p - ref_start() > 0xffffffffull)
        ref_outside((const void *)p);
#endif
    return p ? (int)(uint32_t)((uintptr_t)p - ref_start()) : 0;
}

inline void *ref_ptr(uint32_t n) { return n ? (void *)(ref_start() + n) : 0; }

template <class T> struct ref {
    uint32_t bits;

    ref() = default;
    ref(T *p) : bits((uint32_t)ref_bits((const volatile void *)p)) {}
    operator T *() const { return (T *)ref_ptr(bits); }
    /* a cast to another record's pointer, as (S *)r says it */
    template <class U> explicit operator U *() const { return (U *)ref_ptr(bits); }
    T *operator->() const { return (T *)ref_ptr(bits); }
    ref &operator++() { *this = (T *)*this + 1; return *this; }
    ref &operator--() { *this = (T *)*this - 1; return *this; }
    T *operator++(int) { T *p = *this; *this = p + 1; return p; }
    T *operator--(int) { T *p = *this; *this = p - 1; return p; }
    ref &operator+=(int n) { *this = (T *)*this + n; return *this; }
    ref &operator-=(int n) { *this = (T *)*this - n; return *this; }
} __attribute__((packed));

template <class P> struct ref_at;
template <class T> struct ref_at<T *> { static T *of(uint32_t n) { return (T *)ref_ptr(n); } };

template <class T> inline int REF(T *p) { return ref_bits((const volatile void *)p); }
template <class T> inline int REF(const ref<T> &r) { return (int)r.bits; }

/* A function that is called by its address gives what its caller takes: 32 bits. One that returns a
 * native pointer would have it cut there, so its address is taken with REF_ANSWER, which puts a
 * function between the two that makes the 32 bits. */
template <class R> struct answers_pointer { enum { yes = 0 }; };
template <class R> struct answers_pointer<R *> { enum { yes = 1 }; };
template <class R, class... A> inline int REF(R (*f)(A...))
{
    static_assert(!answers_pointer<R>::yes, "this function returns a pointer: take its address with REF_ANSWER");
    return ref_bits((const volatile void *)f);
}
template <class F, F f> struct ref_answer;
template <class R, class... A, R *(*f)(A...)> struct ref_answer<R *(*)(A...), f> { static int call(A... a) { return REF(f(a...)); } };
#define REF_ANSWER(f) REF(&ref_answer<decltype(&f), &f>::call)

/* A float parameter of a function that is also called through a pointer. The original passed every
 * argument the same way, so its callers may give the float's bits as an int; a 64-bit machine passes
 * the two in different registers. This one always goes the way an int does. */
struct f32arg {
    uint32_t bits;
    f32arg() = default;
    f32arg(float f) { __builtin_memcpy(&bits, &f, 4); }
    operator float() const { float f; __builtin_memcpy(&f, &bits, 4); return f; }
};

/* A pointer parameter of such a function: a caller that goes by address gives its 32 bits, for that is
 * what the records and tables it reads hold; the function makes the native pointer of them itself. */
template <class T> struct refarg {
    uint32_t bits;
    refarg() = default;
    refarg(T *p) : bits((uint32_t)ref_bits((const volatile void *)p)) {}
    template <class U, class = decltype(static_cast<T *>((U *)0))> refarg(const ref<U> &r) : bits(r.bits) {}
    operator T *() const { return (T *)ref_ptr(bits); }
};

#define AT(P, n) (ref_at<P>::of((uint32_t)(n)))

/* One value as another function takes it: a pointer and the 32 bits that stand for it change into
 * each other, a pointer into another record's, a number into a number. */
template <class To, class From> struct pass_as { static To of(From v) { return (To)v; } };
template <class To, class P> struct pass_as<To *, P *> { static To *of(P *v) { return (To *)v; } };
template <class To> struct pass_as<To *, int> { static To *of(int v) { return (To *)ref_ptr((uint32_t)v); } };
template <class P> struct pass_as<int, P *> { static int of(P *v) { return REF(v); } };
template <class T, class P> struct pass_as<refarg<T>, P *> { static refarg<T> of(P *v) { return (T *)v; } };
template <class T> struct pass_as<refarg<T>, int> { static refarg<T> of(int v) { return (T *)ref_ptr((uint32_t)v); } };
template <class To, class T> struct pass_as<To *, refarg<T>> { static To *of(refarg<T> v) { return (To *)(T *)v; } };
template <class T> struct pass_as<int, refarg<T>> { static int of(refarg<T> v) { return (int)v.bits; } };
template <class T, class U> struct pass_as<refarg<T>, refarg<U>> { static refarg<T> of(refarg<U> v) { return (T *)(U *)v; } };
template <class To, class From> inline To pass(From v) { return pass_as<To, From>::of(v); }
template <class R, class... A, class... B> inline R pass_on(R (*f)(A...), B... b) { return f(pass<A>(b)...); }

static_assert(sizeof(refarg<int>) == 4 && __is_trivially_copyable(refarg<int>), "a refarg goes the way an int does");
static_assert(sizeof(ref<int>) == 4 && alignof(ref<int>) == 1, "a ref is four bytes, anywhere");

#endif
#endif
