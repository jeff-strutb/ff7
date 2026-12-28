/* rdr.h: the renderer interface, neutral between graphics APIs.
 *
 * platform/gfx implements the game's own driver table (DriverTable) and hands every draw here
 * with its state attached. A backend (Metal, Vulkan, Direct3D 12 with Direct3D 11 behind it, or the
 * null one) only rasterises. All of them evaluate the same equations:
 *
 *   texel  = texture ? sample(uv) : (1,1,1,1)        nearest or linear, repeat or clamp
 *   colour = texel * vertex colour                   component by component
 *   if (alpha_test && colour.a <= alpha_ref) discard
 *   if (fog) colour.rgb = mix(fog_rgb, colour.rgb, vertex fog)
 *   out    = blend(colour, target)                   RDR_BLEND_*
 *
 * film_w: the texture is a film's picture of film_w x film_h texels, with a square of grain below it, RDR_FILM_TILE
 * each way, at its left; u and v go from 0 to 1 over the picture alone. Colour is then what film_shader.h makes of it,
 * whatever the vertices' colours are: the picture enlarged along its edges and a little sharper, or evenly made smaller,
 * and the grain of film over it. The grain is taken from the square twice: once as it is, and once turned and
 * larger, for the looser clumps, which also hides that the square lies there side by side. A texel of it is a pixel, and
 * RDR_FILM_ACROSS texels lie across the picture where it has more pixels than that. Real film's layers colour one
 * another a little, so the three are partly alike. Dye takes light away, so the grain goes with how much of it there is:
 * strongest in the middle tones, weak in shadows and lights, and none in black and white.
 *
 * Positions are clip coordinates: x right, y up, z 0 near to w far. platform/gfx has already mapped
 * the game's 640 x 480 space to the window's shape, so a backend knows nothing of the game's size.
 * Everything is drawn at the drawable's own pixels; there is no intermediate low resolution.
 *
 * The target's alpha is always 1: a grabbed picture is opaque and a clear's alpha means nothing.
 * depth_write writes with depth_test off too. An empty scissor draws nothing; a null one in rdr_clear
 * is the whole target. Lines and points are one target pixel wide. The target's size is measured
 * between frames and stays the same within one. All calls come from the thread that opened it. */
#ifndef FF7_RDR_H
#define FF7_RDR_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct rdr_vertex {
    float x, y, z, w;        /* clip space */
    float u, v;              /* 0..1 over the texture */
    uint8_t rgba[4];         /* r g b a */
    float fog;               /* 1 none .. 0 all fog */
} rdr_vertex;                /* 32 bytes */

enum { RDR_TRIANGLES, RDR_LINES, RDR_POINTS };

/* the game's own blend modes, in its numbering (f7C of a hundred record and the PSX's ABR) */
enum {
    RDR_BLEND_AVERAGE,       /* src * 0.5 + dst * 0.5 */
    RDR_BLEND_ADD,           /* src + dst */
    RDR_BLEND_SUBTRACT,      /* dst - src */
    RDR_BLEND_QUARTER,       /* src * 0.25 + dst */
    RDR_BLEND_NONE,          /* src */
    RDR_BLEND_ALPHA          /* src * a + dst * (1 - a) */
};
enum { RDR_FILM_TILE = 512, RDR_FILM_ACROSS = 2600 };    /* the shaders have them as numbers */
enum { RDR_CULL_NONE, RDR_CULL_FRONT, RDR_CULL_BACK };   /* front: clockwise on the screen */

typedef struct rdr_state {
    uint32_t texture;        /* 0: none */
    uint8_t  blend;
    uint8_t  cull;
    uint8_t  linear, clamp;
    uint8_t  depth_test, depth_write;    /* the test passes on less or equal */
    uint8_t  alpha_test, alpha_ref;      /* 0..255 */
    uint8_t  fog, fog_rgb[3];
    uint8_t  wireframe, pad[3];
    int32_t  sx0, sy0, sx1, sy1;         /* scissor, target pixels, y down */
    uint16_t film_w, film_h;             /* 0: this is no film */
    float    film;                       /* how strong the grain is, in parts of white; 0: none */
    float    film_at[4];                 /* where in the square it is taken from, x y and x y, in texels */
} rdr_state;

/* window: host_window_handle(), or 0 to draw offscreen at w x h. vsync: present at the display's
 * own refresh. Returns 0 when the API is not there, so that the caller can try the next one. */
int      rdr_open(void *window, int w, int h, int vsync);
void     rdr_close(void);
const char *rdr_name(void);
/* the target's size now, in pixels: it follows the window */
void     rdr_target(int *w, int *h);

/* RGBA8, top row first. id 0 makes a texture; another replaces that one's picture. */
uint32_t rdr_texture(uint32_t id, const uint8_t *rgba, int w, int h);
/* part of a texture, for a movie's frames and palette animation; stride in bytes, 0 for w * 4 */
void     rdr_texture_part(uint32_t id, const uint8_t *rgba, int x, int y, int w, int h, int stride);
void     rdr_texture_free(uint32_t id);      /* safe while a frame that uses it is in flight */

void     rdr_begin(void);
void     rdr_clear(const float rgba[4], int colour, int depth, const int32_t scissor[4]);
/* index 0: n vertices in order; else n indices into the nv vertices at v */
void     rdr_draw(const rdr_state *s, int prim, const rdr_vertex *v, int nv, const uint32_t *index, int n);
/* what has been drawn so far this frame becomes texture id (0: a new one); returns the id.
 * The battle swirl and the field's fades draw the picture that was on the screen. */
uint32_t rdr_grab(uint32_t id);
void     rdr_present(void);
/* waits until the display can take the next frame, when vsync is on. The player's input is read after it, so
 * that no frame that was made before the input stands between it and the display. */
void     rdr_wait(void);
void     rdr_looked(void);                   /* now it is read */
/* The last frame that was seen: so many nanoseconds ago, and so long after its input was read.
 * 0: none since the last call, or the display does not tell */
int      rdr_shown(uint64_t *ago, uint64_t *age);

/* the frame last presented as RGBA8, top row first, into a buffer of the target's size; 0: cannot */
int      rdr_read(uint8_t *rgba, int w, int h);

/* platform/render/d3d/rdr_d3d.c chooses between these two at rdr_open */
typedef struct rdr_backend {
    const char *name;
    int      (*open)(void *window, int w, int h, int vsync);
    void     (*close)(void);
    void     (*target)(int *w, int *h);
    uint32_t (*texture)(uint32_t id, const uint8_t *rgba, int w, int h);
    void     (*texture_part)(uint32_t id, const uint8_t *rgba, int x, int y, int w, int h, int stride);
    void     (*texture_free)(uint32_t id);
    void     (*begin)(void);
    void     (*clear)(const float rgba[4], int colour, int depth, const int32_t scissor[4]);
    void     (*draw)(const rdr_state *s, int prim, const rdr_vertex *v, int nv, const uint32_t *index, int n);
    uint32_t (*grab)(uint32_t id);
    void     (*present)(void);
    void     (*wait)(void);
    int      (*read)(uint8_t *rgba, int w, int h);
} rdr_backend;

#ifdef __cplusplus
}
#endif
#endif
