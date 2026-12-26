/* The ground's inner loops: bending, projecting and drawing a block, and the height below a point. The original wrote them in
 * assembly. */
#include "map_records.h"
#include "gte.h"

#define BLOCK_VERTICES 122
#define SCREEN_MIDDLE 160

/* A corner of a block on the screen, in the fast RAM. on_x and on_y share their bytes with the depth's upper half. */
typedef struct {
    s16 x, y;
    u16 depth;
    u8 on_x, on_y;
} ScreenPoint;

/* One triangle of the ground. 12 bytes. */
typedef struct {
    u32 corners;                /* 00: three numbers of seven bits, each in a byte; then the kind of ground */
    u8 u0, v0, u1, v1;          /* 04 */
    u8 u2, v2;                  /* 08 */
    u16 looks;                  /* 0A: the low nine bits the texture */
} WorldTriangle;

/* What a texture is drawn with. */
typedef struct { u16 clut, tpage; } GroundTexture;

#define POINTS ((ScreenPoint *)0x1F800000)
#define VERTICES ((SVECTOR *)0x1F800000)

#define gte_mtc2(value, reg) __asm__ volatile("mtc2 %0,$" #reg : : "r"(value))
#define gte_mfc2(value, reg) __asm__ volatile("mfc2 %0,$" #reg ";nop" : "=r"(value))
#define gte_ctc2(value, reg) __asm__ volatile("ctc2 %0,$" #reg : : "r"(value))
#define gte_ldpoints(a, b, c) __asm__ volatile("lwc2 $12,0(%0);lwc2 $13,0(%1);lwc2 $14,0(%2)" : : "r"(a), "r"(b), "r"(c))
#define gte_stpoints(r) __asm__ volatile("swc2 $12,0(%0);swc2 $17,4(%0);swc2 $13,8(%0);swc2 $18,12(%0);swc2 $14,16(%0);swc2 $19,20(%0)" : : "r"(r) : "memory")
#define gte_ldlast(r) __asm__ volatile("mfc2 %0,$14;nop" : "=r"(r))
#define gte_lddepth(r) __asm__ volatile("mfc2 %0,$19;nop" : "=r"(r))
#define gte_ldopz(r) __asm__ volatile("mfc2 %0,$24;nop" : "=r"(r))
#define gte_cross() __asm__ volatile("nop;nop;cop2 0x170000C")
#define gte_nct() __asm__ volatile("nop;nop;cop2 0x0D80420")

/* On which side of the line from one corner to the next the point lies: the product's part along y. */
#define SIDE_PRODUCT(from, to) \
    gte_ctc2(to->vx - from->vx, 0); \
    gte_ctc2(to->vz - from->vz, 4); \
    gte_mtc2(point->vx - from->vx, 9); \
    gte_mtc2(point->vz - from->vz, 11); \
    gte_cross(); \
    gte_mfc2(outside, 26)

extern u32 world_near_depth;
extern s32 world_fog_start;
extern s32 worldViewBlocked;
extern WorldTriangle *world_path_triangle;
extern GroundTexture world_ground_textures[];

/*
 * @behaves world 800BCA78 BendWorldBlock
 * WHAT IT DOES: Copies the corners of a block to the fast RAM and bends the ground down at a distance.
 * HOW: Written in assembly in the original. Projects each corner. What lies beyond the distance sinks by the square of the
 *      rest, divided by 64, plus its way from the middle of the screen, divided by 32. The result of one corner is used
 *      while the next is on its way, so the last of the 122 is not bent.
 * Entry: the corners, the distance. Exit: the corners at 1F800000.
 */
void BendWorldBlock(SVECTOR *corner, s32 distance)
{
    s32 depth;
    s32 screen;
    s32 beyond;
    s32 aside;
    s32 i;

    depth = 0;
    screen = 0;
    for (i = 0; i < BLOCK_VERTICES; i++) {
        VERTICES[i] = corner[i];
        gte_ldv0(&corner[i]);
        gte_rtps();
        beyond = depth - distance;
        if (beyond > 0) {
            aside = (s16)screen - SCREEN_MIDDLE;
            if (aside < 0) {
                aside = -aside;
            }
            beyond = (beyond >> 6) + (aside >> 5);
            VERTICES[i - 1].vy -= beyond * beyond;
        }
        gte_lddepth(depth);
        gte_ldlast(screen);
        depth >>= 2;
    }
}

/*
 * @behaves world 800BCB2C ProjectWorldBlock
 * WHAT IT DOES: Projects the corners of a block in the fast RAM.
 * HOW: Written in assembly in the original. Takes three at a time, 126 in all, and writes the place on the screen and the depth
 *      over each. While the next three are on their way it marks which of the last three lie on the screen from side to
 *      side and from top to bottom; the last three get no marks.
 * Entry: nothing. Exit: the points at 1F800000.
 */
void ProjectWorldBlock(void)
{
    ScreenPoint *point;
    s32 i;
    s32 j;

    point = POINTS;
    for (i = 0; i < 42; i++) {
        gte_ldv3c(point);
        gte_rtpt();
        if (i) {
            for (j = -3; j < 0; j++) {
                point[j].on_x = (u16)point[j].x < 320;
                point[j].on_y = (u16)point[j].y < 240;
            }
        }
        gte_stpoints(point);
        point += 3;
    }
}

/*
 * @behaves world 800BCBE8 DrawWorldTriangles
 * WHAT IT DOES: Draws the triangles of a block of ground.
 * HOW: Written in assembly in the original. A triangle needs a corner between left and right, one between top and bottom, and has
 *      to face the view. The farthest corner gives its place in the picture's list and, past a distance, a darker row of
 *      its palette in steps of 64, at most 15. The light on the corners comes from the geometry processor. A near
 *      triangle with corners on both sides of 160, across and down, says that the view is covered. The triangle that
 *      world_path_triangle watches for is forgotten when it comes by. The packet takes over the list's whole word, not only
 *      its address.
 * Entry: the triangles, their end, the corners' normals, the packets. Exit: nothing.
 */
void DrawWorldTriangles(WorldTriangle *triangle, WorldTriangle *end, SVECTOR *normals, POLY_GT3 *packet)
{
    ScreenPoint *a;
    ScreenPoint *b;
    ScreenPoint *c;
    GroundTexture *texture;
    u32 *entry;
    s32 na, nb, nc;
    s32 facing;
    s32 far;
    s32 row;

    do {
        na = triangle->corners & 0x7F;
        nb = triangle->corners >> 8 & 0x7F;
        nc = triangle->corners >> 16 & 0x7F;
        a = &POINTS[na];
        b = &POINTS[nb];
        c = &POINTS[nc];
        gte_ldpoints(a, b, c);
        gte_nclip();
        if ((a->on_x | b->on_x | c->on_x) && (a->on_y | b->on_y | c->on_y)) {
            gte_ldopz(facing);
            if (world_path_triangle && world_path_triangle == triangle) {
                world_path_triangle = NULL;
            }
            if (facing >= 0) {
                far = a->depth;
                if (b->depth > far) {
                    far = b->depth;
                }
                if (c->depth > far) {
                    far = c->depth;
                }
                gte_ldrgb(&packet->r0);
                gte_ldv3(&normals[na], &normals[nb], &normals[nc]);
                if ((s32)(far - world_near_depth) <= 0
                    && (a->x < SCREEN_MIDDLE || b->x < SCREEN_MIDDLE || c->x < SCREEN_MIDDLE)
                    && (a->x > SCREEN_MIDDLE || b->x > SCREEN_MIDDLE || c->x > SCREEN_MIDDLE)
                    && (a->y < SCREEN_MIDDLE || b->y < SCREEN_MIDDLE || c->y < SCREEN_MIDDLE)
                    && (a->y > SCREEN_MIDDLE || b->y > SCREEN_MIDDLE || c->y > SCREEN_MIDDLE)) {
                    worldViewBlocked = 1;
                }
                gte_stsxy3(&packet->x0, &packet->x1, &packet->x2);
                gte_nct();
                row = 0;
                if (world_fog_start && far - world_fog_start > 0) {
                    row = (far - world_fog_start) >> 3 & 0xFFC0;
                    if (row > 0x3C0) {
                        row = 0x3C0;
                    }
                }
                texture = &world_ground_textures[triangle->looks & 0x1FF];
                *(u16 *)&packet->u0 = *(u16 *)&triangle->u0;
                packet->clut = texture->clut + row;
                *(u16 *)&packet->u1 = *(u16 *)&triangle->u1;
                packet->tpage = texture->tpage;
                *(u32 *)&packet->u2 = *(u32 *)&triangle->u2;
                entry = &world_ordering_table[far >> 4];
                packet->tag = (packet->tag & 0xFF000000) | *entry;
                *entry = (u32)packet & 0xFFFFFF;
                gte_strgb3(&packet->r0, &packet->r1, &packet->r2);
                packet++;
            }
        }
        triangle++;
    } while (triangle < end);
}

/*
 * @behaves world 800BCECC GetTriangleHeight
 * WHAT IT DOES: Says whether a point lies above a triangle of the ground, and how high the ground is there.
 * HOW: Written in assembly in the original, with the products from the geometry processor. The point must not lie outside of
 *      any side. The height then comes from the triangle's plane; when that stands upright it is the mean of the three
 *      corners.
 * Entry: the triangle, the point, where the height goes. Its corners lie at 1F800000. Exit: 1 with the height, or 0.
 */
s32 GetTriangleHeight(WorldTriangle *triangle, SVECTOR *point, s32 *height)
{
    SVECTOR *a;
    SVECTOR *b;
    SVECTOR *c;
    s32 nx, ny, nz;
    s32 outside;

    a = &VERTICES[triangle->corners & 0x7F];
    b = &VERTICES[triangle->corners >> 8 & 0x7F];
    c = &VERTICES[triangle->corners >> 16 & 0x7F];
    gte_ctc2(0, 2);
    gte_mtc2(0, 10);
    SIDE_PRODUCT(a, b);
    if (outside > 0) {
        return 0;
    }
    SIDE_PRODUCT(b, c);
    if (outside > 0) {
        return 0;
    }
    SIDE_PRODUCT(c, a);
    if (outside > 0) {
        return 0;
    }
    gte_ctc2(b->vx - a->vx, 0);
    gte_ctc2(b->vy - a->vy, 2);
    gte_ctc2(b->vz - a->vz, 4);
    gte_mtc2(c->vx - a->vx, 9);
    gte_mtc2(c->vy - a->vy, 10);
    gte_mtc2(c->vz - a->vz, 11);
    gte_cross();
    gte_mfc2(nx, 25);
    gte_mfc2(ny, 26);
    gte_mfc2(nz, 27);
    nx >>= 8;
    ny >>= 8;
    nz >>= 8;
    if (ny) {
        *height = (ny * a->vy + nx * (a->vx - point->vx) + nz * (a->vz - point->vz)) / ny;
    } else {
        *height = (a->vy + b->vy + c->vy) / 3;
    }
    return 1;
}
