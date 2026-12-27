/* sharp.h: a film's picture drawn anew at four times its size. For movie/ only. */
#ifndef FF7_MOV_SHARP_H
#define FF7_MOV_SHARP_H
#include <stdint.h>

enum { SHARP_TIMES = 4 };
typedef struct sharp sharp;

/* For the film of this name, whose pictures are w x h. 0: there are no numbers for it, or no memory */
sharp *sharp_new(const char *film, int w, int h);
void   sharp_free(sharp *s);
/* A picture as mdec_picture made it, and how coarse the disc says it was rounded, to RGBA8 of SHARP_TIMES
 * the width and height. Its number on the disc, from 1, says which table is for it. Other threads do
 * most of it; it is done when this returns. */
void   sharp_picture(sharp *s, const uint8_t *rgba, int scale, int number, uint8_t *out);
#endif
