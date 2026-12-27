/* records.h: the graphics library's records under their own names, with the offsets the
 * decompilation proved. Only the fields used here are named. The core knows the same records as
 * S_<address> types; as<T>() goes from one to the other. */
#ifndef FF7_GFX_RECORDS_H
#define FF7_GFX_RECORDS_H
#include "game.h"
#include "dev.h"
#include "os.h"
#include "../os/quick_io.h"

#define PACKED __attribute__((packed))
#define AT_OFFSET(T, field, n) static_assert(__builtin_offsetof(T, field) == n, #T "." #field)

template <class T, class U> static inline T *as(U *p) { return (T *)(void *)p; }
template <class T, class U> static inline T *as(const ref<U> &p) { return (T *)(void *)(U *)p; }
template <class T> static inline T *as(int n) { return AT(T *, n); }

struct Mat4 { float m[16]; } PACKED;           /* rows; a vector is a row before it */

/* A palette record: every palette of one picture, one after the other. */
struct Palette {
    int   options;                               /* 00 */
    int   total;                                 /* 04 colours in all */
    int   bits;                                  /* 08 */
    int   count;                                 /* 0C palettes */
    int   each;                                  /* 10 colours in one */
    int   own_colours;                           /* 14 f18 was made here */
    ref<int> colours;                            /* 18 ARGB */
    int   key_flags_there;                       /* 1C */
    ref<unsigned char> key_flags;                /* 20 one byte a palette; bit 0: index 0 is not drawn */
    int   floats;                                /* 24 */
    int   copy;                                  /* 28 */
    ref<unsigned char> entries;                  /* 2C r g b 0 */
    int   device;                                /* 30 */
    int   screen;                                /* 34 in the screen's format */
    int   screen2;                               /* 38 */
    int   f3C;
} PACKED;
static_assert(sizeof(Palette) == 64, "Palette");

/* A picture's data as its file holds it. */
struct TexData {
    int   version;                               /* 00 */
    int   f04;
    int   key;                                   /* 08 index 0 is not drawn */
    int   f0C[9];
    int   palettes;                              /* 30 */
    int   colours;                               /* 34 in one palette */
    int   f38;
    int   w, h, pitch;                           /* 3C */
    int   f48;
    int   indexed;                               /* 4C */
    int   f50[2];
    int   total;                                 /* 58 colours in all */
    int   f5C;
    ref<int> palette;                            /* 60 ARGB */
    int   f64;
    int   bytes;                                 /* 68 a pixel */
    int   f6C[20];
    int   key_flags_there;                       /* BC */
    ref<unsigned char> key_flags;                /* C0 */
    int   half_alpha;                            /* C4 what alpha 254 stands for */
    int   blend;                                 /* C8 */
    int   keep_black;                            /* CC */
    int   palette_no;                            /* D0 */
    ref<unsigned char> pixels;                   /* D4 */
    int   fD8[5];
} PACKED;
static_assert(sizeof(TexData) == 236, "TexData");
AT_OFFSET(TexData, w, 0x3C);
AT_OFFSET(TexData, bytes, 0x68);
AT_OFFSET(TexData, key_flags_there, 0xBC);

/* A picture on the device. */
struct TexSet {
    int   f00, f04;
    int   surface;                               /* 08 gfx_texture_*'s number */
    int   f0C;                                   /* 0C the same: there is a picture */
    int   f10[27];
    int   handle;                                /* 7C the same */
    int   format;                                /* 80 */
    ref<TexData> data;                           /* 84 */
    int   palette_now;                           /* 88 */
    ref<Palette> palette;                        /* 8C */
    int   f90[2];
    ref<int> handles;                            /* 98 */
    int   f9C;
} PACKED;
static_assert(sizeof(TexSet) == 160, "TexSet");

/* The states of a part: which ones it speaks of (mask) and what they are (bits). */
enum {
    H_WIRE = 1, H_TEXTURE = 2, H_LINEAR = 4, H_KEY = 0x100, H_BLEND = 0x400, H_ALPHA_TEST = 0x800,
    H_CULL = 0x2000, H_CULL_NONE = 0x4000, H_DEPTH_TEST = 0x8000, H_DEPTH_WRITE = 0x10000,
    H_SHADE = 0x20000, H_SPECULAR = 0x40000,
    H_LATER = 0x410                              /* drawn after everything solid */
};
struct Hundred {
    int   f00, f04;
    int   bits;                                  /* 08 */
    int   mask;                                  /* 0C */
    int   f10;
    ref<TexSet> tex;                             /* 14 */
    int   f18[3];
    int   shade;                                 /* 24 1 flat, 2 smooth */
    int   ambient;                               /* 28 */
    int   f2C;
    ref<int> material;                           /* 30 */
    int   src, dst;                              /* 34 blend factors */
    int   f3C;
    int   alpha_ref;                             /* 40 */
    int   blend_no;                              /* 44 */
    int   sorted;                                /* 48 its faces go to the sorted list */
    int   f4C, by_handle;                        /* 50 */
    int   f54;
    int   f58;
    int   alpha;                                 /* 5C */
    int   f60;
} PACKED;
static_assert(sizeof(Hundred) == 100, "Hundred");

/* One draw: 40 bytes */
struct DrawPart {
    int   f00, vsize;
    int   prim;                                  /* 08 2 lines, 4 triangles */
    int   vtype;                                 /* 0C 1 with normals, 2 with colours, 3 transformed */
    int   verts;                                 /* 10 */
    int   nverts;                                /* 14 */
    ref<unsigned short> index;                   /* 18 */
    int   nindex;                                /* 1C */
    int   flags;                                 /* 20 4: not clipped */
    int   raw;
} PACKED;

/* The 32 bytes of a vertex of type 2 and 3 */
struct Vertex {
    float x, y, z;
    float rhw;                                   /* type 3 */
    unsigned argb, spec;
    float u, v;
} PACKED;

struct MatSet {
    int   f00[5];
    ref<Mat4> world, view, proj;               /* 14 */
    int   world_set, view_set, proj_set;         /* 20 */
} PACKED;

/* A place an object is drawn at. */
struct Instance {
    ref<Instance> next;                          /* 00 */
    int   kind;                                  /* 04 0 plain, 1 with colours, 2 with vertices */
    int   data;                                  /* 08 */
    Mat4 m;                                    /* 0C */
    unsigned char light[8];                      /* 4C bytes 6 and 7: moved, depth changed */
    int   f54[3];
    float dx, dy, dz;                            /* 60 */
    float depth;                                 /* 6C */
} PACKED;
AT_OFFSET(Instance, light, 76);
AT_OFFSET(Instance, dx, 76 + 0x14);
AT_OFFSET(Instance, depth, 76 + 0x20);

struct Places {
    int   used;                                  /* 00 */
    int   f04;
    int   mode;                                  /* 08 0 no matrix, 1 its own, 2 its own before the camera's */
    int   stamp;                                 /* 0C */
    ref<Instance> first;                         /* 10 */
    ref<int> stamp_now;                          /* 14 */
} PACKED;

struct PolyFile {
    int   f00[3];
    int   nverts;                                /* 0C */
    int   f10[12];
    ref<float> pos;                              /* 40 x y z */
    int   f44[10];
    int   parts;                                 /* 6C 56 bytes each */
} PACKED;
AT_OFFSET(PolyFile, pos, 0x40);
AT_OFFSET(PolyFile, parts, 0x6C);

struct PolyPart { int f00[3], first, nverts; int f14[9]; } PACKED;
static_assert(sizeof(PolyPart) == 56, "PolyPart");

struct PolySet {
    int   active;                                /* 00 */
    int   clip;                                  /* 04 */
    int   f08[2];
    int   nparts;                                /* 10 */
    Places places;                               /* 14 */
    int   has_states;                            /* 2C */
    ref<PolyFile> file;                          /* 30 */
    ref<Hundred> states;                         /* 34 */
    int   states_by_part;                        /* 38 */
    ref<int> state_list;                         /* 3C */
    ref<MatSet> mat;                             /* 40 */
    ref<int> options;                            /* 44 */
    int   f48;
    int   f4C;
    ref<int> parts;                              /* 50 DrawParts */
    int   verts2;                                /* 54 vertices to draw part 0 with instead */
    int   cache;                                 /* 58 */
    int   changes;                               /* 5C */
    int   f60[13];
    int   has_f9C;                               /* 94 */
    int   f98;
    int   f9C;
    int   fA0[4];
} PACKED;
static_assert(sizeof(PolySet) == 176, "PolySet");
AT_OFFSET(PolySet, has_f9C, 0x94);
AT_OFFSET(PolySet, mat, 0x40);

/* A part put off to the pass after the solid ones. */
struct Note {
    int   f00;
    int   part;                                  /* 04 */
    ref<PolySet> set;                            /* 08 */
    int   state;                                 /* 0C a Hundred */
    int   has_matrix;                            /* 10 */
    Mat4 m;                                    /* 14 */
    int   by_pointer;                            /* 54 */
    int   matrix;                                /* 58 */
    unsigned char f5C[68];
} PACKED;
static_assert(sizeof(Note) == 160, "Note");

/* Sprites that share their states: the group, and one block of its vertices. */
struct Group {
    int   type;                                  /* 00 */
    int   f04[2];
    int   state;                                 /* 0C */
    int   mat;                                   /* 10 */
    ref<PolySet> set;                            /* 14 */
    int   f18[7];
    int   options;                               /* 34 */
    int   verts_each, index_each;                /* 38 */
    int   f40[15];
    int   palette;                               /* 7C -1: as it is */
    int   f80[6];
    int   world_by_pointer;                      /* 98 */
    int   world;                                 /* 9C */
    Mat4 m;                                    /* A0 */
} PACKED;
static_assert(sizeof(Group) == 224, "Group");
AT_OFFSET(Group, palette, 0x7C);
AT_OFFSET(Group, world, 0x9C);

struct Block {
    int   f00, f04;
    int   items;                                 /* 08 */
    int   nverts;                                /* 0C */
    int   f10;
    int   verts;                                 /* 14 */
    int   nindex;                                /* 18 */
    int   f1C;
    ref<unsigned short> index;                   /* 20 */
    int   f24;
    ref<unsigned char> palettes;                 /* 28 one an item */
    int   f2C;
    ref<Group> group;                            /* 30 */
} PACKED;

/* A face or a sprite in the list sorted by depth. */
struct Sorted {
    int   kind;                                  /* 00 */
    int   f04;
    ref<PolySet> set;                            /* 08 */
    ref<DrawPart> part;                          /* 0C */
    int   palette;                               /* 10 */
    ref<Hundred> state;                          /* 14 */
    int   f18;
    Mat4 m;                                    /* 1C */
    int   matrix;                                /* 5C 0: the one above */
    ref<MatSet> mat;                             /* 60 */
    ref<Group> group;                            /* 64 */
    int   verts;                                 /* 68 */
    ref<unsigned short> index;                   /* 6C */
    Vertex v[4];                                 /* 70 */
} PACKED;
AT_OFFSET(Sorted, matrix, 0x5C);
AT_OFFSET(Sorted, v, 112);

/* ---- driver.cpp ---- */
extern Mat4 dev_world, dev_view, dev_proj;     /* as the game set them last */
int  touches_models(void);                     /* model_touch.cpp */
void touch_vertices(const Vertex *v, int n, int textured, float (*seen)[3], uint32_t *argb, unsigned char *pressed);
void dev_vertices(uint64_t object, int prim, int vtype, int verts, int nverts,
                  const unsigned short *index, int nindex, int flags, int item);
int  draw_in_sea(uint64_t object, const PolySet *s, int n, const DrawPart *p);      /* world_light.cpp */
void dev_part(uint64_t object, DrawPart *p, int verts);
/* a texture that is a picture of the window: where in the game's space its u and v of 0 and 1 lie.
 * Returns the texture that holds the picture, 0 for any other texture */
uint32_t dev_screen(uint32_t texture, float *x, float *y, float *w, float *h);
void dev_state(const Hundred *h, const GraphicsState *g);

#endif
