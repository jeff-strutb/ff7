/* letters.h: lettering enlarged with smooth edges (letters.c) */
#ifndef FF7_LETTERS_H
#define FF7_LETTERS_H
#include <stdint.h>

enum { LETTERS_MOST = 6,                         /* times */
       LETTERS_EDGE = 108 };                     /* the shade where a letter's edge is; a thin stroke is never quite 255 */

/* cover: w x h shades, 0 none to 255 all; out: times as many each way. 0: no memory */
int letters_larger(uint8_t *out, const uint8_t *cover, int w, int h, int times);
#endif
