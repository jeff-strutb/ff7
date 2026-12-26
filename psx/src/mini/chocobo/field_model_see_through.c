/* The same code as field/model_see_through.c, with the addresses of chocobo (tools/clone.py). */
#include "ff7.h"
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
typedef struct { CVECTOR color; s16 x, y; u8 u, v; u16 more; } CornerGT;
typedef struct { CVECTOR color; s16 x, y; } CornerG;
typedef struct { u32 tag; CornerGT corner[4]; } PacketGT4;
typedef struct { u32 tag; CornerGT corner[3]; } PacketGT3;
typedef struct { u32 tag; CornerG corner[3]; } PacketG3;
typedef struct { u32 tag; CornerG corner[4]; } PacketG4;
typedef struct { u32 tag; CVECTOR color; u8 unk08[0x20]; } PacketFT4;
typedef struct { u32 tag; CVECTOR color; u8 unk08[0x18]; } PacketFT3;
typedef struct { u32 tag; CVECTOR color; s16 x0, y0, x1, y1, x2, y2; } PacketF3;
typedef struct { u32 tag; CVECTOR color; s16 x0, y0, x1, y1, x2, y2, x3, y3; } PacketF4;
#define SET_KIND(count, PACKET) \
    number = count; \
    for (j = 0; j < number; packet += sizeof(PACKET), j++) { \
        setSemiTrans(packet, on); \
        setShadeTex(packet, on); \
    }

/*
 * @routine chocobo 800B0E7C ModelSeeThroughSet
 * WHAT IT DOES: Makes a model see-through, or solid again.
 * HOW: Sets or clears two bits in the code of every packet, in both buffers: the one that mixes the polygon with
 *      what is behind it, and the one that draws its texture without the light.
 * Entry: the model, one byte: not 0 for see-through, 0 for solid. Exit: 1.
 */
s32 ModelSeeThroughSet(Model *model, u8 *data)
{
    ModelPart *part;
    u8 *packet;
    u32 i, j, buffer, number;
    s32 on;

    part = (ModelPart *)(model->data + model->parts_at);
    on = data[0];
    for (i = 0; i < model->parts; i++) {
        for (buffer = 0; buffer < 2; buffer++) {
            packet = part[i].packets;
            if (buffer != 0) {
                packet += part[i].packets_size;
            }
            SET_KIND(part[i].quads_gt, PacketGT4);
            SET_KIND(part[i].tris_gt, PacketGT3);
            SET_KIND(part[i].quads_ft, PacketFT4);
            SET_KIND(part[i].tris_ft, PacketFT3);
            SET_KIND(part[i].tris_f, PacketF3);
            SET_KIND(part[i].quads_f, PacketF4);
            SET_KIND(part[i].tris_g, PacketG3);
            SET_KIND(part[i].quads_g, PacketG4);
        }
    }
    return 1;
}
