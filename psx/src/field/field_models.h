/* What the files field_*.c share: the records of the field's models, lines and state. */
#ifndef FIELD_2_H
#define FIELD_2_H

/* Sine and cosine of an angle of 256 steps, 4096 is one. */
typedef struct { s16 sin, cos; } SinCos;

/* One model that stands on the field: who it is, where it is and how it moves. 0x84 bytes. */
typedef struct {
    s16 effect;             /* 0x00  1 while a drawing effect runs, 2 when it is over */
    s16 unk02;
    s32 effect_data;        /* 0x04 */
    u8 no_blink;            /* 0x08 */
    u8 blink_timer;         /* 0x09 */
    u8 unk0A[2];
    s32 x, y, z;            /* 0x0C  20.12 */
    u8 unk18[0x35 - 0x18];
    u8 turn_from;           /* 0x35 */
    u8 direction;           /* 0x36 */
    u8 unk37;
    u8 facing;              /* 0x38 */
    u8 unk39[0x40 - 0x39];
    s16 offset_x;           /* 0x40 */
    u8 unk42[4];
    s16 offset_y;           /* 0x46 */
    u8 unk48[4];
    s16 offset_z;           /* 0x4C */
    u8 unk4E[0x58 - 0x4E];
    u8 touched;             /* 0x58 */
    u8 not_solid;           /* 0x59 */
    u8 unk5A[0x5D - 0x5A];
    u8 scripted;            /* 0x5D */
    u8 animation;           /* 0x5E */
    u8 unk5F;
    s16 animation_speed;    /* 0x60 */
    s16 frame;              /* 0x62  12.4 */
    u8 unk64[8];
    u16 radius;             /* 0x6C */
    u16 unk6E;
    u16 speed;              /* 0x70 */
    u16 triangle;           /* 0x72 */
    u8 unk74[4];
    s32 goal_x, goal_y;     /* 0x78 */
    s32 unk80;
} FieldModel;

/* The field program's state, which the scripts change. */
typedef struct {
    u8 unk00;
    u8 command;             /* 0x01  what the main loop does next */
    s16 command_map;        /* 0x02  the field or battle it does it with */
    u8 unk04[0x26 - 4];
    s16 load_state;         /* 0x26 */
    s16 model_count;        /* 0x28 */
    u8 unk2A[0x2E - 0x2A];
    s16 walk_animation;     /* 0x2E */
    s16 run_animation;      /* 0x30 */
    u8 player_locked;       /* 0x32 */
    u8 unk33[3];
    u8 gateways_off;        /* 0x36 */
    u8 unk37[2];
    u8 movieCameraOff;               /* 0x39 */
    u8 unk3A;
    u8 encounters_off;      /* 0x3B */
    u8 encounter_table;     /* 0x3C */
    u8 unk3D[0x78 - 0x3D];
    s32 keys;               /* 0x78 */
    s32 keys_before;        /* 0x7C */
    u8 unk80[0xB2 - 0x80];
    u8 triangle_locks[0x40];/* 0xB2  a bit for each triangle */
    u8 layers[0x40];        /* 0xF2  a bit for each state of a background layer */
} FieldState;

/* A line on the ground that a script watches. 0x18 bytes. */
typedef struct {
    s16 ax, ay, az, bx, by, bz;
    u8 on;                  /* 0x0C */
    u8 entity;
    u8 inside;              /* 0x0E */
    u8 crossed;             /* 0x0F */
    u8 toward;              /* 0x10 */
    u8 pressed;             /* 0x11 */
    u8 entered;             /* 0x12 */
    u8 left;                /* 0x13 */
    u8 direction;           /* 0x14 */
    u8 toward_now;          /* 0x15 */
    u8 slides;              /* 0x16 */
    u8 unk17;
} WatchLine;

/* A line that leads to another field. 0x18 bytes. */
typedef struct {
    s16 ax, ay, az, bx, by, bz;
    s16 to_x, to_y, to_z;
    u16 field;              /* 0x12  0x7FFF: none */
    u8 unk14[4];
} Gateway;

/* A line that switches a layer of the background. 0x10 bytes. */
typedef struct {
    s16 ax, ay, az, bx, by, bz;
    u8 layer;               /* 0x0C  0xFF: none */
    u8 state;               /* 0x0D */
    u8 how;                 /* 0x0E */
    u8 sound;               /* 0x0F */
} LayerLine;

typedef struct { s32 x, y, z, kind; } Arrow;

/* The part of the field file with its lines. */
typedef struct {
    u8 unk000[0x38];
    Gateway gateways[12];   /* 0x038 */
    LayerLine layers[12];   /* 0x158 */
    u8 gateway_arrows[12];  /* 0x218 */
    Arrow arrows[12];       /* 0x224 */
} FieldLines;

/* The buffer of one picture. */
typedef struct {
    u32 ot[0x1000];
    SPRT_16 gateway_sprites[12];    /* 0x04000 */
    SPRT_16 arrow_sprites[12];      /* 0x040C0 */
    DR_MODE arrow_mode;             /* 0x04180 */
    u8 unk0418C[0x17490 - 0x418C];
    DR_MODE rain_mode;              /* 0x17490 */
    LINE_F2 rain[64];               /* 0x1749C */
} FieldBuffer;

/* A model as it is drawn. 0x24 bytes. */
typedef struct {
    u8 on;                  /* 0x00 */
    s8 effect;              /* 0x01  the running drawing effect, -1: none */
    u8 bones;               /* 0x02 */
    u8 parts;               /* 0x03 */
    u8 animations;          /* 0x04 */
    u8 angle_x;             /* 0x05 */
    u8 angle_y;             /* 0x06 */
    u8 angle_z;             /* 0x07 */
    s32 x, y, z;            /* 0x08 */
    u8 id;                  /* 0x14 */
    u8 palette;             /* 0x15 */
    s16 scale;              /* 0x16 */
    u16 parts_at;           /* 0x18 */
    u16 animations_at;      /* 0x1A */
    u8 *data;               /* 0x1C */
    MATRIX *matrices;       /* 0x20 */
} Model;

typedef struct {
    u8 count;
    u8 clearedByte;
    u16 clearedShort;
    Model *models;          /* 0x04 */
    s32 clearedWord;
} ModelSet;

/* What a field's model list says of one model. */
typedef struct {
    u8 palette;             /* 0x00 */
    u8 bones;               /* 0x01 */
    u8 parts;               /* 0x02 */
    u8 animations;          /* 0x03 */
    u8 model;               /* 0x04  its place in the set, 0xFF: none */
    u8 on;                  /* 0x05 */
    u8 loaded;              /* 0x06 */
    u8 id;                  /* 0x07  1 to 9: a file of its own */
} ModelEntry;

typedef struct {
    u16 unk00;
    u16 count;
    ModelEntry entries[1];
} ModelList;

/* One bone of a model. */
typedef struct { s16 length; s8 parent; s8 has_part; } Bone;

/* The polygons that hang on one bone. 0x20 bytes. */
typedef struct {
    u8 on;                  /* 0x00 */
    u8 bone;                /* 0x01 */
    u8 points;              /* 0x02 */
    u8 unk03;
    u8 quads_gt, tris_gt, quads_ft, tris_ft;    /* 0x04 */
    u8 tris_f, quads_f, tris_g, quads_g;        /* 0x08 */
    u16 unk0C;
    u16 faces_at;           /* 0x0E */
    u16 uvs_at;             /* 0x10 */
    u16 skins_at;           /* 0x12 */
    u16 flags_at;           /* 0x14 */
    u16 packets_size;       /* 0x16 */
    u8 *data;               /* 0x18 */
    u8 *packets;            /* 0x1C */
} ModelPart;

/* 0x10 bytes */
typedef struct {
    u16 frames;             /* 0x00 */
    u16 unk02;
    u16 unk04;
    u16 moves_at;           /* 0x06 */
    u16 places_at;          /* 0x08 */
    u16 turns_at;           /* 0x0A */
    u8 *data;               /* 0x0C */
} Animation;

/* The palettes and pictures of the field's models. */
typedef struct {
    u32 unk00;
    u16 picture_count;      /* 0x04 */
    u16 palette_count;      /* 0x06 */
    s32 pictures_at;        /* 0x08 */
    s32 palettes_at;        /* 0x0C */
} ModelPictures;

typedef struct { s32 sector, size; } DiscFile;

#define FAST_RAM ((u8 *)0x1F800000)
#define FAST_WORD (*(s32 *)0x1F800000)
#define FAST_POINTERS ((void **)0x1F800000)

/* Diagonal d, all else 0. */
#define SET_DIAGONAL(p, d) \
    (p)->m[0][0] = (p)->m[1][1] = (p)->m[2][2] = (d), \
    (p)->m[0][1] = (p)->m[0][2] = (p)->m[1][0] = (p)->m[1][2] = (p)->m[2][0] = (p)->m[2][1] = \
    (p)->t[0] = (p)->t[1] = (p)->t[2] = 0

#define COPY_WORD(to, from, n) ((s32 *)(to))[n] = ((s32 *)(from))[n]
#define COPY_4(to, from) \
    COPY_WORD(to, from, 0); COPY_WORD(to, from, 1); COPY_WORD(to, from, 2); COPY_WORD(to, from, 3)
#define COPY_8(to, from) COPY_4(to, from); \
    COPY_WORD(to, from, 4); COPY_WORD(to, from, 5); COPY_WORD(to, from, 6); COPY_WORD(to, from, 7)
#define COPY_12(to, from) COPY_8(to, from); \
    COPY_WORD(to, from, 8); COPY_WORD(to, from, 9); COPY_WORD(to, from, 10); COPY_WORD(to, from, 11)

#endif
