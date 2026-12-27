/* data.h: the game's own data, taken from the player's ff7.exe when the program is built.
 *
 * tools/datalift.py makes gen/data.S, two objects that hold every global at the original's distance from
 * the others, and gen/pointers.cpp, the words in them that hold an address. */
#ifndef FF7_DATA_H
#define FF7_DATA_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifdef FF7_BARE
/* Reads the data from a file: a program that is given away has none of it in it (BARE=1 in build.sh). 1: it is
 * all there. Before anything else here. */
int ff7_data_read(const char *path);
#endif

/* Turns the original's addresses in the data into native ones. Before anything else of the game runs. */
void ff7_data_start(void);

/* Runs the constructors of the game's global objects, in the original's order. The original's C runtime
 * did it before WinMain. */
void ff7_data_construct(void);

/* The native place of a byte of the original's data, by its address there; 0 outside the data. */
void *ff7_data_at(uint32_t original);

/* The original address of a native place in the data, for messages; 0 outside it. */
uint32_t ff7_data_where(const void *p);

#ifdef __cplusplus
}

struct ff7_word { uint32_t at, to; };                    /* a word of the data, and what it points at */
struct ff7_func_word { uint32_t at; void (*to)(void); }; /* the same for a function; 0: the port has none */

/* gen/pointers.cpp */
extern const unsigned ff7_data_split;                    /* the original address where cleared data starts */
extern const ff7_word ff7_words[];
extern const int ff7_words_n;
extern const ff7_func_word ff7_func_words[];
extern const int ff7_func_words_n;
#endif

#endif
