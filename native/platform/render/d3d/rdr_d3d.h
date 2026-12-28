/* rdr_d3d.h: what the two Direct3D renderers share (rdr_d3d.c has it, and chooses between them).
 *
 * Both draw into a colour target of their own, at the window's pixels, and copy it to the
 * swapchain's buffer at the present. The target therefore keeps its picture for rdr_grab, for
 * rdr_read and from one frame to the next, which a flip-model buffer does not.
 * The target's alpha is always 1: draws do not write it, so a grabbed picture is opaque.
 *
 * All of it is for one thread: the one that called rdr_open. */
#ifndef FF7_RDR_D3D_H
#define FF7_RDR_D3D_H

#include <stddef.h>
#include <stdint.h>
#include "../rdr.h"
#include "rdr_hlsl.h"

#ifdef __cplusplus
extern "C" {
#endif

extern const rdr_backend rdr_d3d12_backend, rdr_d3d11_backend;

/* set by a renderer when its device is gone; rdr_d3d.c then opens another */
extern int rdrd_lost;
void rdrd_lose(const char *who, long hr);

#define RDRD_ID_MAX  (1u << 20)          /* texture ids stay below this */
#define RDRD_BLENDS  7                   /* rdr.h's six, and the one below */
#define RDRD_BLEND_NOCOLOUR 6            /* a clear of the depth alone */

/* FF7_D3D_DEBUG=1: the debug layers */
int rdrd_debug(void);

/* a DXGI factory of interface iid, from dxgi.dll; NULL: none */
void *rdrd_factory(const void *iid);
/* 1 when a present may tear (a variable refresh display, or vsync off) */
int rdrd_tearing(void *factory);

/* the shader entry point as bytecode, malloc'd; NULL with the compiler's message on stderr */
void *rdrd_compile_source(const char *source, const char *entry, const char *target, size_t *n);
void *rdrd_compile(const char *entry, const char *target, size_t *n);

/* the window's drawing area; 0 x 0 while it is minimised */
void rdrd_client(void *hwnd, int *w, int *h);

/* waits out the rest of a sixtieth of a second since the last call: what paces the
 * frames while the window is not on the screen and the display cannot */
void rdrd_nap(void);

/* a rectangle clamped to a target of w x h; 0 when nothing is left of it */
int rdrd_scissor(int x0, int y0, int x1, int y1, int w, int h, int32_t out[4]);
void rdrd_consts(const rdr_state *s, rdrd_const *c);
/* n without the vertices of an unfinished primitive */
int rdrd_whole(int prim, int n);
/* the constant blend factor of a mode */
float rdrd_factor(int blend);
/* the part of (x, y, w, h) inside a texture of tw x th, with the first pixel moved to match.
 * stride is in bytes (rdr_texture_part's 0, rows one after another, is already w * 4 here) */
int rdrd_part(const uint8_t **rgba, int *x, int *y, int *w, int *h, int stride, int tw, int th);

#ifdef __cplusplus
}
#endif
#endif
