/* What the files of Red XIII's limit break Stardust Ray share. */
#ifndef STARDUST_RAY_H
#define STARDUST_RAY_H

#include "../m_raise/spell_calls.h"

#define FAST_RAM 0x1F800000

#define FLAKES 180
#define STARS 120
#define SKY_STARS 30
#define STAR_FRAMES 31                  /* so long a flake or a star flies */
#define SHOWER_FRAMES 25                /* so long new ones come */
#define SHOWER_END 55

/* One star of a shower, or one flake with its rays. */
typedef struct {
    s16 shown;                  /* 00: 0 while the entry is free */
    s16 age;                    /* 02 */
    s16 x, y, z;                /* 04 */
    s16 angle;                  /* 0A */
    s16 stepX, stepY, stepZ;    /* 0C */
    s16 pull;                   /* 12: what is added to stepY in each frame */
    s16 turnStep;               /* 14: for a flake, how many pairs of rays it has */
    s16 size;                   /* 16: 0x1000 is 1 */
} ShowerStar;

/* One star of the sky, at a place on the screen. */
typedef struct {
    s16 shown;                  /* 00 */
    s16 looks;                  /* 02: 0 takes the second picture, all else the first */
    s16 x, y;                   /* 04 */
    s16 unk08[8];               /* 08 */
} SkyStar;

/* A place or a corner as the battle's routines take it. */
#define STAR_PLACE(star) ((SVECTOR *)&(star).x)
#define SKY_STAR_PLACE(star) ((DVECTOR *)&(star).x)

/* Working memory for a star, in the fast RAM. */
typedef struct {
    u8 unk000[8];
    s32 depth;                  /* 008: the list of the order it goes into */
    u8 unk00C[4];
    SVECTOR points[24];         /* 010: the ends of the rays, the middle first */
    SVECTOR middle;             /* 0D0: or the turn of a star */
    SVECTOR way;                /* 0D8: from the middle to the end of a ray */
    u32 screen[32];             /* 0E0: the points on the screen */
    MATRIX matrix;              /* 160 */
    VECTOR scale;               /* 180 */
} StarWork;

/* Drawing commands, with colours, points and texture places as words. */
typedef struct {
    u32 tag, colour;
    s16 x0, y0;
    u32 uv0;
    s16 x1, y1;
    u32 uv1;
    s16 x2, y2;
    u32 uv2;
    s16 x3, y3;
    u32 uv3;
} SkyStarPacket;

typedef struct {
    u32 tag;
    u32 colour0, point0;
    u32 colour1, point1;
    u32 colour2, point2;
    u32 colour3, point3;
} BandPacket;

extern void *stardust_ray_packet_pointer;
extern s32 stardust_ray_targets;
extern s32 stardust_ray_random_index;

extern void StardustRayHitTask(void);
extern void DrawStardustRayShootingStarTask(void);
extern void StardustRaySkyTask(void);
extern void DrawStardustRayRingTask(void);
extern void StardustRayFlakesTask(void);
extern void StardustRaySpinningStarsTask(void);
extern void StardustRayPlainStarsTask(void);
extern void DirectStardustRayTask(void);

#endif
