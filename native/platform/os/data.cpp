/* data.cpp: makes the addresses in the game's data native, once, at the start. */
#include "data.h"
#include "ref.h"
#include "ahead.h"
#include "os.h"
#include "quick_io.h"
#include <stdio.h>
#include <string.h>

/* gen/data.S. The cleared object starts at the page that holds its first name. */
extern "C" char ff7_data[], ff7_cleared[];

enum { DATA_AT = 0x7AC000, DATA_END = 0xF43000, PAGE = 4096 };

extern "C" void *ff7_data_at(uint32_t a)
{
    if (a < DATA_AT || a >= DATA_END) return 0;
    if (a < ff7_data_split) return ff7_data + (a - DATA_AT);
    return ff7_cleared + (a - (ff7_data_split & -PAGE));
}

extern "C" uint32_t ff7_data_where(const void *p)
{
    uintptr_t n = (uintptr_t)p, d = (uintptr_t)ff7_data, c = (uintptr_t)ff7_cleared;
    uint32_t page = ff7_data_split & -PAGE;
    if (n >= d && n - d < ff7_data_split - DATA_AT) return DATA_AT + (uint32_t)(n - d);
    if (n >= c + (ff7_data_split - page) && n - c < DATA_END - page) return page + (uint32_t)(n - c);
    return 0;
}

#ifdef FF7_BARE
extern "C" int ff7_data_read(const char *path)
{
    size_t want = ff7_data_split - DATA_AT, n = 0;
    FILE *f = fopen(path, "rb");
    if (f) {
        n = fread(ff7_data, 1, want, f);
        if (fgetc(f) != EOF) n = 0;
        fclose(f);
    }
    return n == want;
}
#endif

static void store(uint32_t at, int bits)
{
    memcpy(ff7_data_at(at), &bits, 4);        /* some words stand at odd places */
}

extern "C" void ff7_data_start(void)
{
    static int done;
    int none = 0;
    if (done) return;
    done = 1;
    for (int i = 0; i < ff7_words_n; i++)
        store(ff7_words[i].at, REF((char *)ff7_data_at(ff7_words[i].to)));
    for (int i = 0; i < ff7_func_words_n; i++) {
        none += !ff7_func_words[i].to;
        store(ff7_func_words[i].at, REF((void *)ff7_func_words[i].to));
    }
    ff7_log("data: %d addresses, %d functions, %d of them not in the port\n", ff7_words_n, ff7_func_words_n, none);
}

extern "C" void os_data_quick(quick_io *q)
{
    quick_bytes(q, ff7_data, ff7_data_split - DATA_AT);
    quick_bytes(q, ff7_cleared, DATA_END - (ff7_data_split & -PAGE));
}

extern "C" void os_data_ahead(ahead_part *part)
{
    part(ff7_data, ff7_data_split - DATA_AT);
    part(ff7_cleared, DATA_END - (ff7_data_split & -PAGE));
}

/* The original's list of constructors, D_007B0000 to D_007B0034: each word a function, or 0. */
enum { MADE_FIRST = 0x7B0000, MADE_END = 0x7B0038 };

extern "C" void ff7_data_construct(void)
{
    for (int i = 0; i < ff7_func_words_n; i++) {
        const ff7_func_word *w = &ff7_func_words[i];
        if (w->at < MADE_FIRST || w->at >= MADE_END) continue;
        if (!w->to) ff7_die("data: a constructor of the game's is not in the port (word %08X)", w->at);
        w->to();
    }
}
