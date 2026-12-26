/* What the files of this part of the world map share: the record of a model on the map,
 * and the globals more than one of them uses. */
#ifndef WORLD_2_H
#define WORLD_2_H

#include "ff7.h"

/* The map is a ring in both directions. A block is 0x2000 on a side, a section 0x8000. */
#define MAP_WIDTH 0x48000
#define MAP_DEPTH 0x38000

#define ABS(x) ((x) > 0 ? (x) : -(x))

/* A script call that waits below the one that runs. */
typedef struct {
    s16 at;
    u8 wait;
    u8 level;
} Call;

/* A triangle a model stood on, kept as a first guess for the next search. */
typedef struct {
    void *triangle;
    s16 block_x, block_z;
} Ground;

/* A model on the map. 0xE0 bytes. */
typedef struct Unit {
    struct Unit *next;
    struct Unit *touched;       /* 04: the model it ran into */
    struct Unit *carried;       /* 08: the model inside it or joined to it */
    VECTOR pos;                 /* 0C */
    VECTOR before;              /* 1C: the place in the last frame */
    Call calls[4];              /* 2C */
    s16 facing;                 /* 3C: turns towards aim, a full circle is 0x1000 */
    s16 lean;                   /* 3E: added to facing */
    s16 aim;                    /* 40 */
    s16 floor;                  /* 42: the height of the ground */
    s16 lift;                   /* 44: added to the height it is drawn at */
    s16 at;                     /* 46: the script's next word, 0 for none */
    s16 shade_y;                /* 48: the height its shadow is drawn at */
    s16 terrain;                /* 4A: bits 0-4 the kind of ground, 5-7 the script of the ground */
    s16 course;                 /* 4C: the way a script moves it */
    s16 unreadValue;
    u8 kind;                    /* 50 */
    u8 flags;                   /* 51 */
    u8 callee;                  /* 52: the kind whose script was called last */
    u8 frame;                   /* 53 */
    u8 depth;                   /* 54: how many calls wait */
    u8 speed;                   /* 55 */
    u8 wait;                    /* 56: frames the script still waits */
    u8 level;                   /* 57: 0 to 3, a script stops only lower ones */
    u8 rate;                    /* 58: in the high half, how many ticks a frame of the picture takes */
    u8 ticks;                   /* 59 */
    u8 unk5A, unk5B;
    s8 sink;                    /* 5C: taken from lift with each step */
    s8 pose;                    /* 5D: 0 chooses by itself */
    s8 drawKind;
    s8 climb;                   /* 5F: added to the height with each step */
    Ground ground[6];           /* 60 */
    POLY_FT4 shadow[2];         /* 90: one for each picture buffer */
} Unit;

/* Unit.flags */
#define MOVED 0x01
#define SHOWN 0x02
#define KEEPS_HEIGHT 0x04
#define HIDDEN 0x08
#define NO_TOUCH 0x10
#define HOLDS_LAST 0x20
#define FAST 0x40
#define IN_AIR 0x80

/* A script's stack and its words. */
typedef struct {
    s32 value;
    u16 kind;
} Cell;

typedef struct {
    u16 id;
    u16 at;
} Entry;

extern Unit map_script_unit;
extern Unit unit9_record;
extern Unit map_unit_records[16];
extern Unit *free_units;
extern Unit *active_units;
extern Unit *current_unit;
extern Unit *player_unit;
extern s16 player_air_angle_x;
extern s16 player_air_angle_y;
extern s16 player_air_angle_z;
extern s32 unit6_tilt_x;
extern s32 unit6_tilt_z;
extern s32 player_height_step;
extern s32 player_soft_steps;
extern s32 unit19_sunk;
extern s32 worldFrameStep;
extern s32 worldViewHeight;

#endif
