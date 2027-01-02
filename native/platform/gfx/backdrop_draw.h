/* backdrop_draw.h: a field's backdrop drawn anew from the field's file, by the network that draws the films
 * (movie/film_gpu.h). Knows nothing of the game or the renderer; backdrop.c runs it on a thread of its own. */
#ifndef FF7_BACKDROP_DRAW_H
#define FF7_BACKDROP_DRAW_H
#include <stddef.h>
#include <stdint.h>

/* A tile lies on a page of 256 x 256 points. What is drawn has squares of half a point, so its page is twice as large */
enum { BACKDROP_PAGE = 256, BACKDROP_ART = 512, BACKDROP_PAGES = 42, BACKDROP_NAME = 24 };

typedef struct backdrop_page {
    uint64_t name;                       /* backdrop_name of the game's page */
    int mixed;                           /* one place on it is used with two palettes */
    uint8_t *art;                        /* RGBA8 of BACKDROP_ART squared; alpha 0: not drawn */
    uint8_t *was;                        /* for each point the colour it was drawn from, and 1 + the number of its palette; 0: not drawn */
} backdrop_page;

typedef struct backdrop_net {
    int w, h;
    float *input;                        /* four for a point: red, green, blue, and one without use; 1 is white */
    const float *(*run)(void *model, const float **colour);       /* film_gpu_run */
    void *model;
} backdrop_net;

typedef struct backdrop_drawn {
    int pages;
    backdrop_page page[BACKDROP_PAGES];
    int w, h, views, frames;             /* the still picture's size; what had to be drawn; how often the net ran */
    int odd;                             /* with BACKDROP_CHECK: the most squares in one picture with a colour that the original has nowhere round them */
    int empty, of[BACKDROP_PAGES];       /* with it, too: the squares one looks through where the original has a point; the field's numbers of the pages */
} backdrop_drawn;

/* the name of a page by what is on it: numbers of a palette, or colours as 0xAARRGGBB */
uint64_t backdrop_name(const uint8_t *index);
uint64_t backdrop_name_direct(const uint32_t *argb);

/* a field out of flevel.lgp, unpacked; free it. NULL: it is not there */
uint8_t *backdrop_read(const char *archive, const char *field, size_t *size);

/* the names of the fields that one can go to from this one, up to so many; returns how many */
int  backdrop_ways(const char *archive, const uint8_t *file, size_t size, char (*name)[BACKDROP_NAME], int most);

/* stop: asked between two runs of the net; not 0: give up. Returns 0 when there is nothing, or the graphics device failed */
int  backdrop_draw(const uint8_t *file, size_t size, const backdrop_net *net, int (*stop)(void *), void *with, backdrop_drawn *out);
void backdrop_page_free(backdrop_page *p);
#endif
