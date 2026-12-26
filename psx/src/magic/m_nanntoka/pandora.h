/* What the parts of Pandora's Box share: the records of the picture that breaks apart, of its streaks of light, and the program's globals. */
#ifndef PANDORA_H
#define PANDORA_H

#include "../m_raise/spell_calls.h"

#define TILE_ROWS 21
#define TILE_COLUMNS 40
#define TILE_TURNS 15
#define STREAKS 300
#define STREAK_ROOM 400

#define FAST_REQUEST ((ModelDrawRequest *)0x1F800000)

/* A command that copies a part of the picture memory. */
typedef struct {
    u32 tag;                    /* 00 */
    u32 code[2];                /* 04 */
    s16 fromX, fromY;           /* 0C */
    s16 toX, toY;               /* 10 */
    s16 width, height;          /* 14 */
} PictureMove;

/* One tile of 8 by 8 points of the last picture, on its flight. */
typedef struct {
    s16 x, y, z;                /* 00 */
    s16 turn;                   /* 06: which of the turns it follows */
    s16 stepX, stepY, stepZ;    /* 08 */
    s16 unk0E;                  /* 0E */
    u32 corner0;                /* 10: where the upper left corner is in the texture */
    u32 corner1;                /* 14: the upper right corner, with the texture page */
} PictureTile;

/* One streak of light that flies out of the box. */
typedef struct {
    s16 x, y, z;                /* 00 */
    s16 age;                    /* 06: 0 is free, below 10 it is not drawn */
    s16 stepX, stepY, stepZ;    /* 08 */
    s16 length;                 /* 0E: 0x1000 reaches the far point */
    CVECTOR colour;             /* 10 */
} LightStreak;

/* The working memory in the fast RAM while the tiles are drawn. */
typedef struct {
    u8 unk000[0xC];
    s32 flag;                   /* 00C */
    SVECTOR corners[4];         /* 010 */
    MATRIX matrix;              /* 030 */
    MATRIX turned[TILE_TURNS];  /* 050 */
} TileWork;

/* The same while the streaks are drawn. */
typedef struct {
    u8 unk000[0xC];
    s32 flag;                   /* 00C */
    SVECTOR head;               /* 010 */
    SVECTOR tail;               /* 018 */
    u8 unk020[8];
    SVECTOR farPoint;           /* 028 */
    MATRIX matrix;              /* 030 */
    u8 unk050[0x1F0];
    VECTOR way;                 /* 240 */
} StreakWork;

extern u8 stage_hide_flags;

extern void *pandoras_box_packet_pointer;
extern s32 pandoras_box_tiles_wait;

extern s32 GetTPage(s32 depth, s32 blend, s32 x, s32 y);
extern s32 ReadGeomScreen(void);
extern void ReadGeomOffset(s32 *x, s32 *y);

extern void CopyPandorasBoxPicture(s32 depth);
extern void CutPandorasBoxTiles(void);
extern void RunPandorasBoxTiles(void);
extern void DrawPandorasBoxQuestionMark(void);
extern void DrawPandorasBoxMeteor(void);
extern void DrawPandorasBoxStars(void);
extern void DrawPandorasBoxLight(void);
extern void RunPandorasBox(void);
extern void RunPandorasBoxStreaks(void);
extern void ClearPandorasBoxStreaks(void);

#endif
