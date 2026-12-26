/* The same code as field/model_scale.c, with the addresses of chocobo (tools/clone.py). */
#include "ff7.h"
#include "gte.h"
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
typedef struct {
    u16 frames;                 /* 0x00 */
    u8 unk02;
    u8 move_tracks;             /* 0x03 */
    u8 places;                  /* 0x04  values that stay the same in all frames */
    u8 unk05;
    u16 moves_at;               /* 0x06 */
    u16 places_at;              /* 0x08 */
    u16 turns_at;               /* 0x0A */
    u8 *data;                   /* 0x0C  its first word is 1 when it is scaled */
} ScaledAnimation;

/*
 * @routine chocobo 800AFC64 ModelPartScale
 * WHAT IT DOES: Makes one part of a model larger or smaller for good.
 * HOW: Turns each point by a matrix that has only the scale in it. Bit 0 of the part's first word says that it is
 *      done, so points that several models share are scaled once.
 * Entry: the part, the scale, 4096 is one, not 0 to scale it even when it is done. Exit: nothing.
 */
void ModelPartScale(ModelPart *part, s16 scale, s32 again)
{
    MATRIX *matrix = (MATRIX *)0x1F800000;
    VECTOR *out = (VECTOR *)0x1F800020;
    SVECTOR *points;
    u32 i, count;

    if (!(*(u32 *)part->data & 1) || again) {
        matrix->m[0][0] = scale;
        matrix->m[1][1] = scale;
        matrix->m[2][2] = scale;
        matrix->m[0][1] = matrix->m[0][2] = matrix->m[1][0] = matrix->m[1][2] = matrix->m[2][0] =
            matrix->m[2][1] = matrix->t[0] = matrix->t[1] = matrix->t[2] = 0;
        gte_SetRotMatrix(matrix);
        gte_SetTransMatrix(matrix);
        points = (SVECTOR *)(part->data + 4);
        count = part->points;
        for (i = 0; i < count; i++) {
            gte_ldv0(&points[i]);
            gte_rt();
            gte_stlvnl(out);
            points[i].vx = out->vx;
            points[i].vy = out->vy;
            points[i].vz = out->vz;
        }
        *(u32 *)part->data |= 1;
    }
}

/*
 * @routine chocobo 800AFDBC ModelAnimationScale
 * WHAT IT DOES: Makes the moves of an animation larger or smaller for good.
 * HOW: Scales every track of moves, then the moves that stay the same in all frames. The geometry processor takes
 *      three values at a time, and the one or two that are left over one by one. The first word of the data says
 *      that it is done.
 * Entry: the animation, the scale, 4096 is one, not 0 to scale it even when it is done. Exit: nothing.
 */
void ModelAnimationScale(ScaledAnimation *animation, s16 scale, s32 again)
{
    VECTOR *out = (VECTOR *)0x1F800008;
    MATRIX *matrix = (MATRIX *)0x1F800000;
    SVECTOR *in = (SVECTOR *)0x1F800000;
    s16 *track, *place;
    u32 frames, count, threes;
    u32 i, j;

    if (*(s32 *)animation->data == 0 || again) {
        matrix->m[0][0] = scale;
        matrix->m[1][1] = scale;
        matrix->m[2][2] = scale;
        matrix->m[0][1] = matrix->m[0][2] = matrix->m[1][0] = matrix->m[1][2] = matrix->m[2][0] =
            matrix->m[2][1] = matrix->t[0] = matrix->t[1] = matrix->t[2] = 0;
        gte_SetRotMatrix(matrix);
        gte_SetTransMatrix(matrix);
        count = animation->move_tracks;
        frames = animation->frames;
        for (i = 0; i < count; i++) {
            threes = frames / 3;
            track = (s16 *)(animation->data + animation->moves_at) + i * frames;
            for (j = 0; j < threes; j++) {
                in->vx = track[j * 3];
                in->vy = track[j * 3 + 1];
                in->vz = track[j * 3 + 2];
                gte_ldv0(in);
                gte_rt();
                gte_stlvnl(out);
                track[j * 3] = out->vx;
                track[j * 3 + 1] = out->vy;
                track[j * 3 + 2] = out->vz;
            }
            for (j = threes * 3; j < frames; j++) {
                in->vx = track[j];
                gte_ldv0(in);
                gte_rt();
                gte_stlvnl(out);
                track[j] = out->vx;
            }
        }
        count = animation->places;
        threes = count / 3;
        for (i = 0; i < threes; i++) {
            place = (s16 *)(animation->data + animation->places_at);
            place += i * 3;
            in->vx = place[0];
            in->vy = place[1];
            in->vz = place[2];
            gte_ldv0(in);
            gte_rt();
            gte_stlvnl(out);
            place[0] = out->vx;
            place[1] = out->vy;
            place[2] = out->vz;
        }
        for (i = threes * 3; i < count; i++) {
            place = (s16 *)(animation->data + animation->places_at);
            place += i;
            in->vx = place[0];
            gte_ldv0(in);
            gte_rt();
            gte_stlvnl(out);
            place[0] = out->vx;
        }
        *(s32 *)animation->data = 1;
    }
}
