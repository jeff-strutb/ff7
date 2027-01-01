/* dev.h: the device behind the game's driver table.
 *
 * It keeps the render states the game sets, makes its textures, and records the draws of a step
 * instead of drawing them. frame.c shows the recorded step for as long as it lasts, blended from
 * the step before.
 *
 * Positions are homogeneous in the game's space: x * w and y * w in 640 x 480 pixels with y down,
 * z * w with z from 0 near to 1 far, and w the distance (1 for flat pictures). */
#ifndef FF7_GFX_DEV_H
#define FF7_GFX_DEV_H
#include <stdint.h>
#include "gfx.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct gfx_vtx {
    float x, y, z, w;
    float u, v;
    uint32_t argb, spec;                         /* 0xAARRGGBB */
} gfx_vtx;
/* The first spec of a triangle of a group that shows no highlights may be GFX_NAMED | 24 bits: which one
 * it is. It is then paired with itself and not with the nearest one that shows the same picture. */
#define GFX_NAMED 0x5a000000u
/* The same for a face of a model. Several models may show one face: then it is the nearest of these. */
#define GFX_FACE 0x5b000000u

enum { GFX_CULL_NONE = 1, GFX_CULL_CW, GFX_CULL_CCW };                 /* the game's own numbers */
enum { GFX_ZERO = 1, GFX_ONE, GFX_SRC, GFX_INV_SRC, GFX_SRC_ALPHA, GFX_INV_SRC_ALPHA };

/* what the game has set; it stays from one draw to the next */
typedef struct gfx_state {
    uint32_t texture;                            /* gfx_texture_new's, 0: none */
    uint8_t key;                                 /* colour key: index 0 is not drawn */
    uint8_t linear, clamp;
    uint8_t cull;
    uint8_t ztest, zwrite;
    uint8_t atest, aref;
    uint8_t blend, src, dst;
    uint8_t specular, flat, wire;
    int vx, vy, vw, vh;                          /* the viewport, in the game's space */
} gfx_state;
extern gfx_state gfx_st;

enum {
    GFX_SPACE_OPEN,                              /* placed in the game's space, seen wherever the window reaches */
    GFX_SPACE_BOX,                               /* the same, but nothing outside 640 x 480 is shown */
    GFX_SPACE_STRETCH                            /* 640 x 480 is the whole window, whatever its shape */
};
/* the space of what follows; OPEN and BOX by gfx_boxed when nothing else is said */
extern int gfx_space;
/* 1: what follows is lettering in shades of grey (letters.h). It is drawn from a sheet that is enlarged with smooth edges */
extern int gfx_letters;
/* 1 while the mode that runs draws flat pictures only (menus): what it parks outside stays hidden */
extern int gfx_boxed;

enum { GFX_LINES = 2, GFX_TRIANGLES = 4 };       /* the game's own numbers */
typedef struct gfx_call {
    uint64_t object;                             /* who draws: the same from step to step */
    int prim;
    const gfx_vtx *v;
    int nv;
    const uint16_t *index;                       /* 0: the vertices in order */
    int ni;
    int item;                                    /* vertices of one sprite; 0: the whole is one object */
    int noclip;                                  /* not held to the viewport */
} gfx_call;

/* ---- textures ---- */
uint32_t gfx_texture_indexed(int w, int h, const uint8_t *index);      /* a palette comes separately */
uint32_t gfx_texture_argb(int w, int h, const uint32_t *argb);         /* has its own alpha */
uint32_t gfx_texture_screen(void);                                     /* for gfx_snapshot */
void     gfx_texture_palette(uint32_t t, int first, int n, const uint32_t *argb);
/* which palette of its picture the colours are, from 0; unknown until it is said */
void     gfx_texture_palette_is(uint32_t t, int number);
void     gfx_texture_free(uint32_t t);
/* the last finished picture, the whole window of it, becomes texture t; it stays on the screen */
void     gfx_snapshot(uint32_t t);
/* The step being recorded draws the picture of the one before it: that becomes texture t, which must have been
 * a snapshot once. No frame of the display is spent on it. */
void     gfx_feed(uint32_t t);
void     gfx_feed_room(uint32_t t);

/* ---- the step being recorded ---- */
void gfx_clear(int colour, int depth, const float rgba[4]);
void gfx_draw(const gfx_call *c);
/* a line one of the game's pixels wide */
void gfx_line(float x0, float y0, float x1, float y1, uint32_t argb);
/* a picture that rdr.h holds, opaque */
void gfx_picture(uint32_t rdr_id, float x0, float y0, float x1, float y1, float u, float v);
/* one that gfx_picture has drawn goes once no step shows it any more */
void gfx_picture_free(uint32_t rdr_id);
/* a film's picture of w x h, with a square of grain below it in the texture: rdr.h's film_w, film and film_at */
void gfx_film(uint32_t rdr_id, int w, int h, float x0, float y0, float x1, float y1, float strength, const float at[4]);
/* ends the step: shows it for as long as it lasts, then returns */
void gfx_present(void);
/* waits until the display takes another picture; what the player does is read after it */
void gfx_ready(void);
/* 1 when something was presented since the last call */
int  gfx_presented(void);
/* 1 when a limiter asked for a length that nothing has waited for; that length in *ticks */
int  gfx_owed(int *ticks);
/* a frame of the display with the last picture and over() on it, while the game stands still; the ticks it took */
double gfx_still(void (*over)(int w, int h));
/* reads the window's events now */
void gfx_events(void);
/* writes what the step shown now is made of to a text file, for checks */
void gfx_list(const char *path);
void gfx_dev_open(void);
void gfx_dev_close(void);

/* ---- between dev.c and frame.c ---- */
typedef struct gfx_rv {                          /* a recorded vertex */
    float x, y, z, w, u, v;
    uint8_t rgba[4];
    uint8_t edge;                                /* GFX_EDGE_*: goes to the window's edge */
    uint8_t pad[3];
    int32_t pair;                                /* the same vertex in the step before, or -1 */
} gfx_rv;
enum { GFX_EDGE_L = 1, GFX_EDGE_R = 2, GFX_EDGE_T = 4, GFX_EDGE_B = 8,
       GFX_LATE = 16,                            /* not shown before its step's own picture */
       GFX_PLACE = 32 };                         /* its pair is another face's corner: the place only, not the colour */
uint32_t gfx_texture_use(uint32_t t, int key, int white, int premul, int *own_alpha);
uint32_t gfx_texture_letters(uint32_t t, int times);            /* the picture enlarged as lettering; 0: it cannot be */
uint8_t *gfx_read_texture(uint32_t rdr_id, int *w, int *h);     /* its picture, of the window's size; free it */
uint32_t *gfx_texture_slot(uint32_t t);          /* the rdr texture behind a screen texture */
void     gfx_textures_step(uint32_t step);       /* frees what no recorded step can still draw */
extern uint32_t gfx_step_no;

#ifdef __cplusplus
}
#endif
#endif
