/* jpeg.h: reads a baseline JPEG in colour (jpeg.c) */
#ifndef FF7_JPEG_H
#define FF7_JPEG_H
#include <stddef.h>
#include <stdint.h>
/* RGBA8, top row first, for the caller to free; 0 when it is not such a file or there is no memory */
uint8_t *jpeg_read(const uint8_t *file, size_t size, int *w, int *h);
#endif
