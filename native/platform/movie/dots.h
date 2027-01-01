/* dots.h: gives a picture that was drawn larger the disc's fine texture back, a square for each of its points. */
#ifndef FF7_MOV_DOTS_H
#define FF7_MOV_DOTS_H
#include <stdint.h>

/* disc: RGBA8 of w x h; out: what sharp_picture made of it */
void dots_back(const uint8_t *disc, int w, int h, uint8_t *out);
#endif
