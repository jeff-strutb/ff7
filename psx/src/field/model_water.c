/* A model that stands in water: rings where its limbs go through the surface, and a colour below it. */
#include "ff7.h"
#include "gte.h"
#include "model_polygons.h"

/* The ring on one bone. 0x5C bytes; a model has 30 places for them, and its bones count from 1. */
typedef struct {
    POLY_FT4 packets[2];        /* one for each buffer */
    SVECTOR place;              /* 0x50  where the bone meets the surface */
    s16 length;                 /* 0x58  of the bone */
    s16 on;                     /* 0x5A */
} Ring;

#define RINGS 30

typedef struct { Ring rings[RINGS]; } ModelRings;

extern ModelRings *water_rings;
extern u32 *model_ot;
extern FieldModel field_models[];

s32 GetGraphType(void);
s32 ModelLimitTint(Model *model, u8 *data);
void ModelWaterRingsInit(Model *model, s32 number);

/* Sony's macros for the place of a texture and of its palette. */
#define getTPage(depth, mix, x, y) \
    ((GetGraphType() == 1 || GetGraphType() == 2) \
        ? ((depth) & 3) << 9 | ((mix) & 3) << 7 | ((y) & 0x300) >> 3 | ((x) & 0x3FF) >> 6 \
        : ((depth) & 3) << 7 | ((mix) & 3) << 5 | ((y) & 0x100) >> 4 | ((x) & 0x3FF) >> 6 | ((y) & 0x200) << 2)
#define getClut(x, y) ((y) << 6 | ((x) >> 4 & 0x3F))

/*
 * @routine field 800B62C4 ModelWaterStep
 * WHAT IT DOES: Effect 9: lets a model stand in water.
 * HOW: Set up, it keeps the height of the surface and the colour, and makes the rings ready. Then every call tints
 *      what is below the surface with effect 4. While the model does not play its first animation, both ends of
 *      each bone that has a part are turned into the view; when the surface lies between them, or up to an eighth
 *      of the bone's length past its end, a ring is put where they meet, 40 pixels wide and smaller with the
 *      distance, never below 8. The rings lie in front of everything: the depth worked out for them always ends as
 *      0. Each of the four pictures of a ring stays for three calls. The mean depth of the two ends is worked out
 *      for nothing: it is taken only where it equals the bone's length, which is taken otherwise. The words show that
 *      both ways end with the same value; that the length is what the original compared with is a guess.
 * Entry: the model, the effect's bytes: 0 and the model's number, then the height, three shorts of colour and the
 *        bits for effect 4; or 1 and the number. The ordering table is in model_ot. Exit: 0, it never ends.
 */
s32 ModelWaterStep(Model *model, u8 *data)
{
    MATRIX unit;
    SVECTOR point;
    DVECTOR screen;
    SVECTOR *from, *end;
    s32 *depth;
    s32 number = data[1];
    Water *water = &model_effect_state.kept[number].water;
    MATRIX *bone;
    Bone *bones;
    Ring *ring;
    POLY_FT4 *packet;
    u32 *ot;
    u8 *to;
    s32 count, i, part, half, nearer;
    s32 buffer;
    s32 value;                  /* the depths of both ends, then the bone's length */
    s16 size;

    switch (data[0]) {
    case 0:
        water->height = GET_SHORT(data, 2);
        water->r = GET_SHORT(data, 4);
        water->g = GET_SHORT(data, 6);
        water->b = GET_SHORT(data, 8);
        water->picture = 0;
        water->timer = 0;
        water->how = data[10];
        ModelWaterRingsInit(model, number);
        break;
    case 1:
        to = model_effect_state.data;
        PUT_SHORT(to, 0, water->r);
        PUT_SHORT(to, 2, water->g);
        PUT_SHORT(to, 4, water->b);
        PUT_SHORT(to, 6, water->height);
        to[8] = water->how;
        ot = model_ot;
        ModelLimitTint(model, to);
        if (field_models[number].animation != 0) {
            count = model->bones;
            bones = (Bone *)model->data;
            SET_DIAGONAL(&unit, 4096);
            ring = water_rings[number].rings;
            buffer = model_buffer;
            for (i = 1; i < count; i++) {
                if (bones[i].has_part != 0) {
                    bone = &model->matrices[i];
                    gte_SetRotMatrix(bone);
                    gte_SetTransMatrix(bone);
                    from = (SVECTOR *)0x1F800200;
                    end = (SVECTOR *)0x1F800208;
                    depth = (s32 *)0x1F800210;
                    point.vx = 0;
                    point.vy = 0;
                    point.vz = 0;
                    gte_ldv0(&point);
                    gte_rtps();
                    gte_stsv(from);
                    gte_stsz(&depth[0]);
                    point.vx = 0;
                    point.vy = 0;
                    point.vz = ~ring[i].length;
                    gte_ldv0(&point);
                    gte_rtps();
                    gte_stsv(end);
                    gte_stsz(&depth[1]);
                    if (end->vz != from->vz
                        && (u32)(part = ((water->height - from->vz) << 12) / (end->vz - from->vz)) < 0x1200) {
                        ring[i].on = 1;
                        ring[i].place.vz = water->height;
                        ring[i].place.vx = (part * (end->vx - from->vx) >> 12) + from->vx;
                        ring[i].place.vy = (part * (end->vy - from->vy) >> 12) + from->vy;
                        gte_SetRotMatrix(model->matrices);
                        gte_SetTransMatrix(model->matrices);
                        point.vx = ring[i].place.vx;
                        point.vy = ring[i].place.vy;
                        point.vz = ring[i].place.vz;
                        gte_ldv0(&point);
                        gte_rtps();
                        gte_stsxy(&screen);
                        gte_stsz(&depth[2]);
                        nearer = -(depth[2] * 20 / 2048);
                        size = nearer + 40;
                        if (size < 8) {
                            size = 8;
                        }
                        packet = (POLY_FT4 *)(buffer * sizeof(POLY_FT4) + (s32)&ring[i]);
                        half = size / 2;
                        packet->x0 = screen.vx - half;
                        packet->y0 = screen.vy - half;
                        packet->x1 = size + (screen.vx - half);
                        packet->y1 = screen.vy - half;
                        packet->x2 = screen.vx - half;
                        packet->y2 = size + (screen.vy - half);
                        packet->x3 = size + (screen.vx - half);
                        packet->y3 = size + (screen.vy - half);
                        packet->u0 = water->picture * 32;
                        packet->v0 = 144;
                        packet->u1 = water->picture * 32 + 32;
                        packet->v1 = 144;
                        packet->u2 = water->picture * 32;
                        packet->v2 = 176;
                        packet->u3 = water->picture * 32 + 32;
                        packet->v3 = 176;
                    } else {
                        ring[i].on = 0;
                    }
                    value = depth[0] + depth[1];
                    if (value >> 1 == ring[i].length) {
                        value >>= 1;
                    } else {
                        value = ring[i].length;
                    }
                    depth[2] -= value / 8 < 0;
                    if (depth[2] != 0) {
                        depth[2] = 0;
                    }
                    if (ring[i].on == 1) {
                        addPrim(&ot[depth[2]], &ring[i].packets[buffer].tag);
                    }
                }
            }
        }
        break;
    }
    if (++water->timer >= 3) {
        water->timer = 0;
        if (++water->picture >= 4) {
            water->picture = 0;
        }
    }
    return 0;
}

/*
 * @routine field 800B69C0 ModelWaterRingsInit
 * WHAT IT DOES: Makes the rings of a model ready for the water it stands in.
 * HOW: Fills what stays the same in the packets of both buffers: half mixed with what is behind, no light, the
 *      texture page and the palette. Keeps the length of every bone, with the sign changed.
 * Entry: the model, its number. Exit: nothing.
 */
void ModelWaterRingsInit(Model *model, s32 number)
{
    Ring *ring;
    Bone *bones;
    s32 i, count;
    u16 clut, tpage;

    ring = water_rings[number].rings;
    clut = getClut(704, 432);
    tpage = getTPage(1, 0, 704, 256);
    bones = (Bone *)model->data;
    count = RINGS + 1;
    for (i = 1; i < count; i++) {
        setPolyFT4(&ring[i].packets[0]);
        setPolyFT4(&ring[i].packets[1]);
        setSemiTrans(&ring[i].packets[0], 1);
        setSemiTrans(&ring[i].packets[1], 1);
        ring[i].packets[0].r0 = ring[i].packets[1].r0 = ring[i].packets[0].g0 = ring[i].packets[1].g0 =
            ring[i].packets[0].b0 = ring[i].packets[1].b0 = 128;
        ring[i].packets[0].clut = ring[i].packets[1].clut = clut;
        ring[i].packets[0].tpage = ring[i].packets[1].tpage = tpage;
        ring[i].place.vx = 0;
        ring[i].place.vy = 0;
        ring[i].place.vz = 0;
        ring[i].length = -bones[i].length;
        ring[i].on = 0;
    }
}
