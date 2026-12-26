/* The list of sparks of the summon Bahamut ZERO, and how an animated sprite made of several pieces is drawn. */
#include "bahamut_zero.h"

typedef struct {
    u8 unk00[4];                /* 00 */
    s16 x, y;                   /* 04: in units of 32 */
    u8 u, unk09;                /* 08 */
    u8 v, unk0B;                /* 0A */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
    u16 width;                  /* 10: low byte in units of 32, high byte in the texture */
    u16 height;                 /* 12 */
} SpritePiece;

typedef struct {
    s16 unk00;                  /* 00 */
    s16 count;                  /* 02 */
} SpriteFrame;

typedef struct {
    u8 *animation;              /* 00: its frames begin 8 bytes in, one after the other */
    u32 colour;                 /* 04: and the kind of the packets */
    u16 frame;                  /* 08 */
    u16 unk0A;                  /* 0A */
} PieceSpriteRequest;

typedef struct {
    SVECTOR corners[4];         /* 00 */
    s32 cue;                    /* 20 */
    s32 flag;                   /* 24 */
} PieceWork;

extern s16 effect_task_count;
extern PieceWork *piece_sprite_work;

/*
 * @routine m_vahamut0 801B24C8 AddBahamutZeroSpark
 * WHAT IT DOES: Starts a spark.
 * HOW: Takes the first free place in the list of 500.
 * Entry: the routine that runs it. Exit: the spark, or 0 when none is free.
 */
Spark *AddBahamutZeroSpark(SparkRoutine routine)
{
    s32 i;

    for (i = 0; i < SPARKS; i++) {
        if (!spark_routines[i]) {
            spark_routines[i] = routine;
            sparks[i].state = 0;
            sparks[i].frame = 0;
            return &sparks[i];
        }
    }
    return NULL;
}

/*
 * @routine m_vahamut0 801B251C RunBahamutZeroSparksTask
 * WHAT IT DOES: Runs all sparks, once in each frame.
 * HOW: A spark whose state is -1 afterwards gives its place free. The task ends when no spark is left and no other effect runs.
 * Entry: nothing. Exit: nothing.
 */
void RunBahamutZeroSparksTask(void)
{
    MovingEffectTask *task;
    s32 running;
    s32 i;

    task = &effect_tasks[current_effect_task];
    running = 0;
    for (i = 0; i < SPARKS; i++) {
        if (spark_routines[i]) {
            spark_routines[i](&sparks[i]);
            if (sparks[i].state == -1) {
                spark_routines[i] = NULL;
            } else {
                running++;
            }
        }
    }
    if (!running && effect_task_count <= 1) {
        task->state = -1;
    }
}

/*
 * @routine m_vahamut0 801B2610 DrawBahamutZeroBombFrame
 * WHAT IT DOES: Draws one frame of an animated sprite that is made of pieces.
 * HOW: Steps over the frames before it. Each piece is a textured quad in the plane of the matrix that is set. A piece with a corner too
 *      far out is left out.
 * Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets. The table
 *        given is not used, the battle's own is. Exit: the place behind the last packet.
 */
void *DrawBahamutZeroBombFrame(PieceSpriteRequest *request, u32 *order, s32 shift, void *packet)
{
    POLY_FT4 *quad;
    SpritePiece *piece;
    s32 count;
    s32 i;
    s32 depth;
    u32 width;
    s16 textureWidth;
    u32 height;
    s16 textureHeight;

    quad = packet;
    piece = (SpritePiece *)((u8 *)request->animation + 8);
    for (i = 0; i < request->frame; i++) {
        piece = (SpritePiece *)((u8 *)piece + (((SpriteFrame *)piece)->count * sizeof(SpritePiece) + sizeof(SpriteFrame)));
    }
    count = ((SpriteFrame *)piece)->count;
    piece = (SpritePiece *)((u8 *)piece + sizeof(SpriteFrame));
    piece_sprite_work->corners[0].vz = piece_sprite_work->corners[1].vz = piece_sprite_work->corners[2].vz = piece_sprite_work->corners[3].vz = 0;
    for (i = 0; i < count; i++, piece++) {
        width = piece->width;
        textureWidth = width >> 8;
        width &= 0xFF;
        height = piece->height;
        textureHeight = height >> 8;
        height &= 0xFF;
        piece_sprite_work->corners[0].vx = piece_sprite_work->corners[2].vx = piece->x << 5;
        piece_sprite_work->corners[1].vx = piece_sprite_work->corners[3].vx = (width + piece->x) << 5;
        piece_sprite_work->corners[0].vy = piece_sprite_work->corners[1].vy = piece->y << 5;
        piece_sprite_work->corners[2].vy = piece_sprite_work->corners[3].vy = (height + piece->y) << 5;
        depth = RotAverage4(&piece_sprite_work->corners[0], &piece_sprite_work->corners[1], &piece_sprite_work->corners[2], &piece_sprite_work->corners[3],
            &quad->x0, &quad->x1, &quad->x2, &quad->x3, &piece_sprite_work->cue, &piece_sprite_work->flag);
        if (!(piece_sprite_work->flag & TOO_FAR_OUT)) {
            quad->tag = 0x09000000;
            setColour0(quad, request->colour);
            quad->clut = piece->palette;
            quad->tpage = piece->texturePage;
            quad->u0 = quad->u2 = piece->u;
            quad->u1 = quad->u3 = quad->u0 + textureWidth;
            quad->v0 = quad->v1 = piece->v;
            quad->v2 = quad->v3 = quad->v0 + textureHeight;
            addPrim(&battle_frame->depths[depth >> (14 - shift)], quad);
            quad++;
        }
    }
    return quad;
}
