/* mem.c: the game's heap and its threads' stacks, inside the program, where the game's 32-bit
 * pointers reach (include/ref.h).
 *
 * Both are cleared data of the program's own: they take room in its addresses, and memory only where
 * they are written to. The heap is cut up by size classes (two levels of
 * bit maps, so finding a block takes the same time however many there are); neighbours that are both
 * free become one at once. A block's 16-byte header stands before it and holds the lists' links, so
 * what a freed block held stays as it was until it is given out again, as in the original's heap. */
#if defined(__linux__) && !defined(_GNU_SOURCE)
#define _GNU_SOURCE
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ref.h"
#include "os.h"
#include "host.h"
#include "os_int.h"
#include "quick_io.h"
#include "ahead.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <pthread.h>
#include <sys/mman.h>
#ifndef MAP_NORESERVE
#define MAP_NORESERVE 0
#endif
#endif

#define MB          (1024u * 1024u)
#define GAME_STACK  (16u * MB)
#define GAME_HEAP   (256u * MB)
#define PAGE_ROOM   65536u                            /* a page or more on every system */

/* ---- the room ---------------------------------------------------------------------------- */
static uint8_t  s_room[PAGE_ROOM + PAGE_ROOM + GAME_STACK + GAME_HEAP];
static uint8_t *s_base;                   /* offsets count from here */
static uint32_t s_size;
static uint8_t *s_stack;                  /* the game thread's, below the heap */

#ifdef _WIN32
static void guard(void *p, size_t n)
{
    DWORD old;
    VirtualProtect(p, n, PAGE_NOACCESS, &old);
}
#else
static void guard(void *p, size_t n) { mprotect(p, n, PROT_NONE); }

/* for checks: a stretch behind the program that its 32-bit pointers still reach */
static void *take(size_t n)
{
    uintptr_t a, from = (ref_start() + 0x20000000u) & ~(uintptr_t)(16u * MB - 1), end = ref_start() + 0x80000000u;
    for (a = from; a + n <= end; a += 16u * MB) {
        void *p = mmap((void *)a, n, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON | MAP_NORESERVE, -1, 0);
        if (p == MAP_FAILED)
            return NULL;
        if ((uintptr_t)p >= from && (uintptr_t)p + n <= end)
            return p;
        munmap(p, n);
    }
    return NULL;
}
#endif

/* ---- blocks -------------------------------------------------------------------------------- */
typedef struct block {
    uint32_t size;                        /* with the header, a multiple of 16; the low bit: in use */
    uint32_t before;                      /* the size of the block before it in memory, 0 for the first */
    uint32_t next, prev;                  /* free: the list's neighbours, as offsets. In use: next is a mark */
} block;

#define USED   1u
#define HEAD   16u
#define NONE   0xffffffffu
#define MARK   0x46463731u
#define FL     24                         /* powers of two from 256 up, and all below in the first */
#define SL     16                         /* steps in each */

static host_mutex *s_lock;
static uint32_t s_free[FL][SL], s_fl, s_sl[FL];
static size_t   s_used;
static int      s_ready;
static uint32_t s_top;                    /* nothing behind this was ever written, but the last block's head */
static int      s_threads;                /* the game's own that run beside the first */

static block   *at(uint32_t off) { return (block *)(s_base + off); }
static uint32_t off(const block *b) { return (uint32_t)((const uint8_t *)b - s_base); }
static uint32_t size_of(const block *b) { return b->size & ~15u; }
static block   *after(block *b) { return (block *)((uint8_t *)b + size_of(b)); }

static void class_of(uint32_t n, int *f, int *s)
{
    if (n < 256) {
        *f = 0;
        *s = (int)(n >> 4);
    } else {
        int top = 31 - __builtin_clz(n);
        *f = top - 7;
        *s = (int)(n >> (top - 4)) & 15;
    }
}

static void list_add(block *b)
{
    int f, s;
    class_of(size_of(b), &f, &s);
    b->next = s_free[f][s];
    b->prev = NONE;
    if (b->next != NONE)
        at(b->next)->prev = off(b);
    s_free[f][s] = off(b);
    s_sl[f] |= 1u << s;
    s_fl |= 1u << f;
}

static void list_drop(block *b)
{
    int f, s;
    class_of(size_of(b), &f, &s);
    if (b->next != NONE)
        at(b->next)->prev = b->prev;
    if (b->prev != NONE)
        at(b->prev)->next = b->next;
    else if ((s_free[f][s] = b->next) == NONE && !(s_sl[f] &= ~(1u << s)))
        s_fl &= ~(1u << f);
}

/* a free block of n or more, off its list */
static block *list_take(uint32_t n)
{
    uint32_t want = n, m;
    int f, s;
    block *b;
    if (want >= 256)                      /* the class where every block is large enough */
        want += (1u << (31 - __builtin_clz(want) - 4)) - 1;
    class_of(want, &f, &s);
    if (f >= FL)
        return NULL;
    m = s_sl[f] & (~0u << s);
    if (!m) {
        uint32_t up = f + 1 < 32 ? s_fl & (~0u << (f + 1)) : 0;
        if (!up)
            return NULL;
        f = __builtin_ctz(up);
        m = s_sl[f];
    }
    b = at(s_free[f][__builtin_ctz(m)]);
    list_drop(b);
    return b;
}

/* keeps n bytes of b and gives the rest back */
static void cut(block *b, uint32_t n)
{
    uint32_t all = size_of(b);
    if (all - n >= HEAD + 16) {
        block *r = (block *)((uint8_t *)b + n), *a;
        b->size = n | (b->size & USED);
        r->size = all - n;
        r->before = n;
        a = after(r);
        if (!(a->size & USED)) {
            list_drop(a);
            r->size += size_of(a);
            a = after(r);
        }
        a->before = r->size;
        list_add(r);
    }
}

static void reach(block *b)               /* b is in use up to its end, and a head stands behind it */
{
    uint32_t end = off(after(b)) + HEAD;
    if (end > s_top)
        s_top = end < s_size ? end : s_size;
}

static block *of_ptr(const void *p)       /* the block p was given out as, or NULL */
{
    uintptr_t o = (uintptr_t)p - (uintptr_t)s_base;
    block *b;
    if ((uintptr_t)p < (uintptr_t)s_base + HEAD || o >= s_size || (o & 15))
        return NULL;
    b = at((uint32_t)o - HEAD);
    return (b->size & USED) && b->next == (MARK ^ off(b)) ? b : NULL;
}

/* ---- for checks: FF7_HEAP=1 ends every block at a page nothing may touch, so that a write past its end
 * stops there; 2 takes a freed block's pages away as well. The block freed longest ago is used again
 * when there is no room left. */
#ifndef _WIN32
#define PAGE  16384u
#define GONE  65536u
static int s_fence;
static uint8_t *s_pages, *s_pages_at, *s_pages_end;
static struct { uint8_t *at; size_t room; } s_gone[GONE];     /* freed stretches, a ring */
static uint32_t s_gone_from, s_gone_to;

static void fence_init(void)
{
    const char *e = getenv("FF7_HEAP");
    size_t n = 1400u * (size_t)MB;
    if (!e || !(s_fence = atoi(e)))
        return;
    for (; !s_pages && n > 100u * MB; n -= 100u * MB)
        if ((s_pages = s_pages_at = (uint8_t *)take(n)) != NULL)
            s_pages_end = s_pages + n;
}

typedef struct fence_head { uint8_t *first; uint32_t n, pages; } fence_head;       /* the 16 bytes before a block */

static size_t fence_room(size_t n) { return (((n + 15) & ~(size_t)15) + 16 + PAGE - 1) & ~(size_t)(PAGE - 1); }

static void *fence_alloc(size_t n)
{
    size_t room = fence_room(n);
    uint8_t *p = NULL;
    fence_head h;
    uint32_t i;
    host_mutex_lock(s_lock);
    if (s_pages_at + room + PAGE <= s_pages_end) {
        p = s_pages_at;
        s_pages_at += room + PAGE;
        guard(p + room, PAGE);
    }
    for (i = s_gone_from; !p && i != s_gone_to; i++)
        if (s_gone[i % GONE].at && s_gone[i % GONE].room >= room && s_gone[i % GONE].room <= room * 4 + 64 * PAGE) {
            room = s_gone[i % GONE].room;
            p = s_gone[i % GONE].at;
            s_gone[i % GONE].at = NULL;
            mprotect(p, room, PROT_READ | PROT_WRITE);
        }
    while (s_gone_from != s_gone_to && !s_gone[s_gone_from % GONE].at)
        s_gone_from++;
    host_mutex_unlock(s_lock);
    if (!p)
        ff7_die("FF7_HEAP: out of pages for %zu bytes", n);
    h.first = p;
    h.n = (uint32_t)n;
    h.pages = (uint32_t)(room / PAGE);
    p += room - ((n + 15) & ~(size_t)15);
    memcpy(p - 16, &h, 16);
    memset(p, 0xcd, (n + 15) & ~(size_t)15);
    return p;
}
static int fenced(const void *p) { return s_fence && (const uint8_t *)p >= s_pages && (const uint8_t *)p < s_pages_end; }
static void fence_free(void *p)
{
    const fence_head *h = (const fence_head *)p - 1;
    uint8_t *f = h->first;
    size_t room = (size_t)h->pages * PAGE;
    host_mutex_lock(s_lock);
    if (s_fence > 1)
        guard(f, room);
    if (s_gone_to - s_gone_from < GONE) {
        s_gone[s_gone_to % GONE].at = f;
        s_gone[s_gone_to++ % GONE].room = room;
    }
    host_mutex_unlock(s_lock);
}
#else
#define s_fence 0
#define fence_init()
#define fence_alloc(n) NULL
#define fenced(p) 0
#define fence_free(p)
#endif

void ff7_mem_init(void)
{
    /* by its distance from the program, which is the same in every run; the program starts at a page */
    uint8_t *p = (uint8_t *)(ref_start() + (((uintptr_t)s_room - ref_start() + PAGE_ROOM - 1) & ~(uintptr_t)(PAGE_ROOM - 1)));
    block *b, *end;
    if (s_ready)
        return;
    guard(p, PAGE_ROOM);                  /* a stack that runs over stops here */
    s_stack = p + PAGE_ROOM;
    s_base = p + PAGE_ROOM + GAME_STACK;
    s_size = GAME_HEAP;
    s_top = 2 * HEAD;
    memset(s_free, 0xff, sizeof s_free);
    b = at(0);
    b->size = s_size - HEAD;
    b->before = 0;
    list_add(b);
    end = after(b);                       /* a block in use that is never freed */
    end->size = HEAD | USED;
    end->before = size_of(b);
    end->next = 0;
    s_lock = host_mutex_new();
    fence_init();
    s_ready = 1;
    ff7_log("memory: %u MB", GAME_HEAP / MB);
}

void *ff7_alloc(size_t n)
{
    uint32_t need;
    block *b;
    if (!s_ready)
        ff7_mem_init();
    if (s_fence)
        return fence_alloc(n);
    if (n >= s_size)
        return NULL;
    need = ((uint32_t)n + HEAD + 15) & ~15u;
    if (need < 2 * HEAD)
        need = 2 * HEAD;
    host_mutex_lock(s_lock);
    b = list_take(need);
    if (b) {
        b->size |= USED;
        cut(b, need);
        reach(b);
        b->next = MARK ^ off(b);
        s_used += size_of(b);
    }
    host_mutex_unlock(s_lock);
    if (!b) {
        ff7_log("memory: no room for %zu bytes (%zu held)", n, s_used);
        return NULL;
    }
    return (uint8_t *)b + HEAD;
}

void ff7_free(void *p)
{
    block *b, *a;
    if (!p || !s_ready)
        return;
    if (fenced(p)) {
        fence_free(p);
        return;
    }
    host_mutex_lock(s_lock);
    b = of_ptr(p);
    if (b) {
        s_used -= size_of(b);
        b->size &= ~USED;
        a = after(b);
        if (!(a->size & USED)) {
            list_drop(a);
            b->size += size_of(a);
        }
        if (b->before) {
            a = (block *)((uint8_t *)b - b->before);
            if (!(a->size & USED)) {
                list_drop(a);
                a->size += size_of(b);
                b->next = 0;
                b = a;
            }
        }
        after(b)->before = size_of(b);
        list_add(b);
    }
    host_mutex_unlock(s_lock);
    if (!b)
        ff7_log("memory: %p is not a block in use; not freed", p);
}

void *ff7_calloc(size_t n, size_t size)
{
    void *p;
    if (size && n > (size_t)-1 / size)
        return NULL;
    p = ff7_alloc(n * size);
    if (p)
        memset(p, 0, n * size);
    return p;
}

void *ff7_realloc(void *p, size_t n)
{
    uint32_t need, have;
    block *b, *a;
    void *q;
    if (!p)
        return ff7_alloc(n);
    if (!n) {
        ff7_free(p);
        return NULL;
    }
#ifndef _WIN32
    if (fenced(p)) {
        size_t old = ((const fence_head *)p - 1)->n;
        if ((q = fence_alloc(n)) != NULL) {
            memcpy(q, p, old < n ? old : n);
            fence_free(p);
        }
        return q;
    }
#endif
    if (n >= s_size)
        return NULL;
    need = ((uint32_t)n + HEAD + 15) & ~15u;
    host_mutex_lock(s_lock);
    b = of_ptr(p);
    if (!b) {
        host_mutex_unlock(s_lock);
        ff7_log("memory: %p is not a block in use; not resized", p);
        return NULL;
    }
    have = size_of(b);
    a = after(b);
    if (have < need && !(a->size & USED) && have + size_of(a) >= need) {
        list_drop(a);                     /* it grows into the free block behind it */
        b->size += size_of(a);
        after(b)->before = size_of(b);
    }
    if (size_of(b) >= need) {
        cut(b, need);
        reach(b);
        s_used += (size_t)size_of(b) - have;
        host_mutex_unlock(s_lock);
        return p;
    }
    host_mutex_unlock(s_lock);
    q = ff7_alloc(n);
    if (q) {
        memcpy(q, p, have - HEAD);
        ff7_free(p);
    }
    return q;
}

char *ff7_strdup(const char *s)
{
    size_t n = strlen(s) + 1;
    char *p = (char *)ff7_alloc(n);
    if (p)
        memcpy(p, s, n);
    return p;
}

size_t ff7_mem_used(void) { return s_used; }

/* The heap in a quick save: all that was ever written, for the game now and then reads what it has
 * given back. It lies at the same distance from the program in every run. */
void os_mem_quick(quick_io *q)
{
    uint32_t top = s_top;
    host_mutex_lock(s_lock);
    quick_bytes(q, &s_used, sizeof s_used);
    quick_bytes(q, s_free, sizeof s_free);
    quick_bytes(q, &s_fl, sizeof s_fl);
    quick_bytes(q, s_sl, sizeof s_sl);
    quick_bytes(q, &s_top, sizeof s_top);
    quick_bytes(q, at(s_size - HEAD), HEAD);
    quick_bytes(q, s_base, s_top);
    if (!q->saving && top > s_top)
        memset(s_base + s_top, 0, (top < s_size - HEAD ? top : s_size - HEAD) - s_top);
    host_mutex_unlock(s_lock);
}

/* the same for runahead */
void os_mem_ahead(ahead_part *part)
{
    host_mutex_lock(s_lock);
    part(&s_used, sizeof s_used);
    part(s_free, sizeof s_free);
    part(&s_fl, sizeof s_fl);
    part(s_sl, sizeof s_sl);
    part(&s_top, sizeof s_top);
    part(at(s_size - HEAD), HEAD);
    part(s_base, s_top);
    host_mutex_unlock(s_lock);
}

int os_mem_plain(void) { return !s_fence; }
int os_threads(void) { return __atomic_load_n(&s_threads, __ATOMIC_ACQUIRE); }

void ref_outside(const void *p)
{
    ff7_die("The game was given a pointer it cannot hold: %p is outside its memory.", p);
}

/* ---- threads on a stack in the program ----------------------------------------------------------
 * The game takes the addresses of its own variables, so the stack has to be where a ref reaches.
 * on_stack runs fn(arg) on the stack given and comes back when it is over. */
typedef struct starter { int (*fn)(void *); void *arg; size_t stack; int code; } starter;

#ifndef _WIN32

static void *run(void *arg)
{
    starter *s = (starter *)arg;
    s->code = s->fn(s->arg);
    return NULL;
}

/* pthreads takes a stack for a new thread, so the caller waits on one */
static int on_stack(uint8_t *mem, size_t size, starter *s)
{
    pthread_attr_t a;
    pthread_t t;
    int e;
    pthread_attr_init(&a);
    e = pthread_attr_setstack(&a, mem, size);
    if (!e)
        e = pthread_create(&t, &a, run, s);
    pthread_attr_destroy(&a);
    if (e) {
        ff7_log("threads: %s", strerror(e));
        return 0;
    }
    pthread_join(t, NULL);
    return 1;
}

void os_thread_end(void) { pthread_exit(NULL); }

#elif defined(__x86_64__)

/* Windows makes a thread's stack where it likes, so this moves the thread to ours: the stack pointer,
 * and what the thread's own record says of its stack (its top, its lowest committed address and where
 * it was reserved), which large frames and the system's fault handling look at.
 *   int os_stack_call(int (*fn)(void *), void *arg, void *top, void *low, void **back)
 *   void os_stack_leave(void *back)      from inside fn: as if fn had returned 0 */
int  os_stack_call(int (*fn)(void *), void *arg, void *top, void *low, void **back);
void os_stack_leave(void *back) __attribute__((noreturn));
__asm__(
    ".text\n"
    ".p2align 4\n"
    ".globl os_stack_call\n"
    "os_stack_call:\n"
    "    movq 40(%rsp), %rax\n"               /* back */
    "    pushq %rbp\n    pushq %rbx\n    pushq %rsi\n    pushq %rdi\n"
    "    pushq %r12\n    pushq %r13\n    pushq %r14\n    pushq %r15\n"
    "    subq $168, %rsp\n"
    "    movups %xmm6, 0(%rsp)\n    movups %xmm7, 16(%rsp)\n    movups %xmm8, 32(%rsp)\n"
    "    movups %xmm9, 48(%rsp)\n   movups %xmm10, 64(%rsp)\n   movups %xmm11, 80(%rsp)\n"
    "    movups %xmm12, 96(%rsp)\n  movups %xmm13, 112(%rsp)\n  movups %xmm14, 128(%rsp)\n"
    "    movups %xmm15, 144(%rsp)\n"
    "    pushq %gs:0x8\n    pushq %gs:0x10\n    pushq %gs:0x1478\n"
    "    movq %rsp, (%rax)\n"
    "    movq %rsp, %r10\n"
    "    leaq -64(%r8), %rsp\n"
    "    movq %r10, 48(%rsp)\n"
    "    movq %r8, %gs:0x8\n    movq %r9, %gs:0x10\n    movq %r9, %gs:0x1478\n"
    "    movq %rcx, %rax\n"
    "    movq %rdx, %rcx\n"
    "    callq *%rax\n"
    "    movq 48(%rsp), %rcx\n"
    "    jmp 1f\n"
    ".globl os_stack_leave\n"
    "os_stack_leave:\n"
    "    xorl %eax, %eax\n"
    "1:\n"
    "    movq %rcx, %rsp\n"
    "    popq %gs:0x1478\n    popq %gs:0x10\n    popq %gs:0x8\n"
    "    movups 0(%rsp), %xmm6\n    movups 16(%rsp), %xmm7\n    movups 32(%rsp), %xmm8\n"
    "    movups 48(%rsp), %xmm9\n   movups 64(%rsp), %xmm10\n   movups 80(%rsp), %xmm11\n"
    "    movups 96(%rsp), %xmm12\n  movups 112(%rsp), %xmm13\n  movups 128(%rsp), %xmm14\n"
    "    movups 144(%rsp), %xmm15\n"
    "    addq $168, %rsp\n"
    "    popq %r15\n    popq %r14\n    popq %r13\n    popq %r12\n"
    "    popq %rdi\n    popq %rsi\n    popq %rbx\n    popq %rbp\n"
    "    retq\n");

static __thread void *s_back;

static int on_stack(uint8_t *mem, size_t size, starter *s)
{
    s->code = os_stack_call(s->fn, s->arg, mem + size, mem, &s_back);
    return 1;
}

void os_thread_end(void) { os_stack_leave(s_back); }

#else
#error "a stack for the game's thread on this processor under Windows"
#endif

static int whole(void *arg)
{
    starter *g = (starter *)arg;
    int code = g->fn(g->arg);
    os_atexit_run();
    return code;
}

int ff7_run_game(int (*game)(void *), void *arg)
{
    starter g, s;
    ff7_mem_init();
    memset(&g, 0, sizeof g);
    g.fn = game;
    g.arg = arg;
    s.fn = whole;
    s.arg = &g;
    s.stack = GAME_STACK;
    s.code = 1;
    if (!on_stack(s_stack, GAME_STACK, &s))
        ff7_die("The game's thread could not be started.");
    return s.code;
}

static void *side(void *arg)
{
    starter s = *(starter *)arg;
    uint8_t *mem = (uint8_t *)ff7_alloc(s.stack + PAGE_ROOM);
    free(arg);
    if (!mem || !on_stack((uint8_t *)(((uintptr_t)mem + PAGE_ROOM - 1) & ~(uintptr_t)(PAGE_ROOM - 1)), s.stack, &s))
        ff7_die("A thread of the game's could not be started.");
    ff7_free(mem);
    __atomic_sub_fetch(&s_threads, 1, __ATOMIC_RELEASE);
    return NULL;
}

int os_thread(int (*fn)(void *), void *arg, size_t stack)
{
    starter *s = (starter *)calloc(1, sizeof *s);
    s->fn = fn;
    s->arg = arg;
    /* 64-bit frames are larger than the ones the game made room for */
    s->stack = (stack < 1 * MB ? 1 * MB : stack + PAGE_ROOM - 1) & ~(size_t)(PAGE_ROOM - 1);
    __atomic_add_fetch(&s_threads, 1, __ATOMIC_RELEASE);
    if (host_thread_start(side, s))
        return 1;
    __atomic_sub_fetch(&s_threads, 1, __ATOMIC_RELEASE);
    free(s);
    return 0;
}
