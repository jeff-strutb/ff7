/* Mixing colours into a model by how deep its points lie. */
#include "ff7.h"
#include "gte.h"
#include "model_polygons.h"

/* A colour, and how far off it is reached. */
typedef struct { s16 r, g, b, distance; } MixEnd;

/* What the effect keeps for a model. */
typedef struct {
    MixEnd near;
    MixEnd far;                     /* 0x08 */
    u8 how;                         /* 0x10  see below */
} DepthMix;

/* DepthMix.how. MIX_AXIS says along which axis the distance is measured. */
#define MIX_AXIS 0xC
#define MIX_X 0
#define MIX_Y 4
#define MIX_Z 8
#define MIX_IN_VIEW 0x10            /* measured from the camera, not in the field */

/* The end of the fast RAM holds the effect while a model is drawn. Its start holds a PointMix for each point. */
#define HOW (*(u32 *)0x1F8003EC)
#define NEAR_R (*(s16 *)0x1F8003F0)
#define NEAR_G (*(s16 *)0x1F8003F2)
#define NEAR_B (*(s16 *)0x1F8003F4)
#define NEAR_DISTANCE (*(s16 *)0x1F8003F6)
#define FAR_R (*(s16 *)0x1F8003F8)
#define FAR_G (*(s16 *)0x1F8003FA)
#define FAR_B (*(s16 *)0x1F8003FC)
#define FAR_DISTANCE (*(s16 *)0x1F8003FE)

typedef struct {
    s32 before;                     /* 1: before the near end, which is where colour is mixed in */
    s32 share;                      /* how far on the way from the near end to the far one, 4096 is all */
} PointMix;

/* A packet that is not in the picture has no address in its tag. */
#undef IN_PICTURE
#define IN_PICTURE(packet) (*(u32 *)(packet) << 8 != 0)

/* The place of the bone alone in all three parts of the translation. */
#define gte_ldtr(x, y, z) __asm__ volatile("ctc2 %0,$5;ctc2 %1,$6;ctc2 %2,$7" : : "r"(x), "r"(y), "r"(z))

/* Three points at once: they go into the rows of the rotation matrix, so that one product with the bone's row gives
 * the distance of all three. The first two points are read ahead into first_xy to second_z. */
#define gte_ReadFirst(p) \
    first_xy = ((s32 *)(p))[0]; \
    first_z = ((s32 *)(p))[1]; \
    second_xy = ((s32 *)(p))[2]; \
    second_z = ((s32 *)(p))[3]
#define gte_ReadAhead(p) __asm__ volatile("lw $12,0(%4);lw $13,4(%4);lw $14,8(%4);lw $15,12(%4)" \
    : "=r"(first_xy), "=r"(first_z), "=r"(second_xy), "=r"(second_z) : "r"(p))
#define gte_SetRowsAhead() __asm__ volatile("ctc2 $12,$0;andi $13,$13,0xFFFF;sll $12,$14,16;or $13,$13,$12;ctc2 $13,$1;srl $13,$14,16;andi $12,$15,0xFFFF;sll $12,$12,16;or $14,$13,$12;ctc2 $14,$2" \
    : "=r"(first_xy), "=r"(first_z), "=r"(second_xy) : "0"(first_xy), "1"(first_z), "2"(second_xy), "r"(second_z))
#define gte_SetThirdRow(p) __asm__ volatile("lw $12,16(%0);lw $13,20(%0);ctc2 $12,$3;ctc2 $13,$4;lw $14,8(%0)" : : "r"(p) : "$12", "$13", "$14")
#define gte_SetFirstRow(p) __asm__ volatile("lw $12,0(%0);lw $13,4(%0);ctc2 $12,$0;ctc2 $13,$1" : : "r"(p) : "$12", "$13")

#define gte_SetFarColor(r, g, b) __asm__ volatile("sll $12,%0,4;sll $13,%1,4;sll $14,%2,4;ctc2 $12,$21;ctc2 $13,$22;ctc2 $14,$23" : : "r"(r), "r"(g), "r"(b) : "$12", "$13", "$14")
#define gte_ldir(x, y, z) __asm__ volatile("mtc2 %0,$9;mtc2 %1,$10;mtc2 %2,$11" : : "r"(x), "r"(y), "r"(z))
#define gte_intpl() __asm__ volatile("nop;nop;cop2 0x0980011")
#define gte_getir1(r) __asm__ volatile("mfc2 %0,$9" : "=r"(r))
#define gte_getir2(r) __asm__ volatile("mfc2 %0,$10" : "=r"(r))
#define gte_getir3(r) __asm__ volatile("mfc2 %0,$11" : "=r"(r))
#define gte_getmac1(r) __asm__ volatile("mfc2 %0,$25;nop" : "=r"(r))
#define gte_getmac2(r) __asm__ volatile("mfc2 %0,$26;nop" : "=r"(r))
#define gte_getmac3(r) __asm__ volatile("mfc2 %0,$27;nop" : "=r"(r))
#define gte_ldmac1(v) __asm__ volatile("mtc2 %0,$25" : : "r"(v))
#define gte_ldmac2(v) __asm__ volatile("mtc2 %0,$26" : : "r"(v))
#define gte_ldmac3(v) __asm__ volatile("mtc2 %0,$27" : : "r"(v))

void ModelPartMixByDepth(ModelPart *part);

/*
 * @routine field 800B86D8 ModelMixByDepth
 * WHAT IT DOES: Effect 11: mixes colours into a model by how deep its points lie along an axis.
 * HOW: Set up, it keeps two colours with their distances; distances along the view's depth change their sign. Then
 *      every call works out for each part the matrix of its bone, in the view or in the field, and hands on only the
 *      row of the axis it measures along, with the near distance taken off.
 * Entry: the model, the effect's bytes: 0 and the model's number, then the near colour and its distance and the far
 *        colour and its distance as eight shorts, and a byte of MIX_ bits; or 1 and the number. The first matrix of
 *        the model holds the view. Exit: 1 when it is set up, 0 while it runs.
 */
s32 ModelMixByDepth(Model *model, u8 *data)
{
    DepthMix *mix = (DepthMix *)&model_effect_state.kept[data[1]];
    ModelPart *parts;
    SVECTOR row;
    u32 count, i;

    switch (data[0]) {
    case 0:
        mix->near.r = GET_SHORT(data, 2);
        mix->near.g = GET_SHORT(data, 4);
        mix->near.b = GET_SHORT(data, 6);
        mix->near.distance = GET_SHORT(data, 8);
        mix->far.r = GET_SHORT(data, 10);
        mix->far.g = GET_SHORT(data, 12);
        mix->far.b = GET_SHORT(data, 14);
        mix->far.distance = GET_SHORT(data, 16);
        mix->how = data[18];
        if (mix->how & MIX_IN_VIEW && mix->how & MIX_Z) {
            mix->near.distance = -mix->near.distance;
            mix->far.distance = -mix->far.distance;
        }
        break;
    case 1:
        parts = (ModelPart *)(model->data + model->parts_at);
        count = model->parts;
        NEAR_R = mix->near.r;
        NEAR_G = mix->near.g;
        NEAR_B = mix->near.b;
        NEAR_DISTANCE = mix->near.distance;
        FAR_R = mix->far.r;
        FAR_G = mix->far.g;
        FAR_B = mix->far.b;
        FAR_DISTANCE = mix->far.distance;
        HOW = mix->how;
        for (i = 0; i < count; i++) {
            MATRIX *place = (MATRIX *)0x1F800000;

            if (HOW & MIX_IN_VIEW) {
                gte_CompMatrix(model->matrices, &model->matrices[parts[i].bone], place);
            } else {
                MATRIX *bone = &model->matrices[parts[i].bone];

                COPY_8(place, bone);
            }
            switch (HOW & MIX_AXIS) {
            case MIX_X:
                row.vx = place->m[0][0];
                row.vy = place->m[0][1];
                row.vz = place->m[0][2];
                place->t[0] -= NEAR_DISTANCE;
                gte_ldv0(&row);
                gte_ldtr(place->t[0], place->t[0], place->t[0]);
                break;
            case MIX_Y:
                if (!(HOW & MIX_IN_VIEW)) {
                    place->t[1] -= NEAR_DISTANCE;
                } else {
                    place->m[1][0] = -place->m[1][0];
                    place->m[1][1] = -place->m[1][1];
                    place->m[1][2] = -place->m[1][2];
                    place->t[1] = -place->t[1] - NEAR_DISTANCE;
                }
                row.vx = place->m[1][0];
                row.vy = place->m[1][1];
                row.vz = place->m[1][2];
                gte_ldv0(&row);
                gte_ldtr(place->t[1], place->t[1], place->t[1]);
                break;
            case MIX_Z:
                if (!(HOW & MIX_IN_VIEW)) {
                    place->t[2] -= NEAR_DISTANCE;
                } else {
                    place->m[2][0] = -place->m[2][0];
                    place->m[2][1] = -place->m[2][1];
                    place->m[2][2] = -place->m[2][2];
                    place->t[2] = -place->t[2] - NEAR_DISTANCE;
                }
                row.vx = place->m[2][0];
                row.vy = place->m[2][1];
                row.vz = place->m[2][2];
                gte_ldv0(&row);
                gte_ldtr(place->t[2], place->t[2], place->t[2]);
                break;
            }
            ModelPartMixByDepth(&parts[i]);
        }
        return 0;
    }
    return 1;
}

/* Keeps the distance of one point. */
#define KEEP_POINT(number, distance) \
    mixes[number].before = (u32)(distance) >> 31; \
    mixes[number].share = ((distance) << 12) / range

/* The colour that lies share on the way from the near one to the far one, into red, green and blue. */
#define MIX_ENDS(share) \
    gte_lddp(share); \
    gte_ldir(near_r, near_g, near_b); \
    gte_intpl()

/* The mixed colour goes in as the sum to which the polygon's own is added. */
#define KEEP_MIXED() \
    gte_getir1(red); \
    gte_getir2(green); \
    gte_getir3(blue); \
    gte_lddp(16); \
    gte_ldmac1((s32)(s16)red); \
    gte_ldmac2((s32)(s16)green); \
    gte_ldmac3((s32)(s16)blue)

#define MIX_CORNERS_TEXTURED(PACKET, FACE, corners) \
    if (IN_PICTURE(packet)) { \
        points_word = *(u32 *)face; \
        code = CODE_OF(packet); \
        for (j = 0; j < corners; j++) { \
            u32 number = (points_word >> j * 8) & 0xFF; \
            s16 before = mixes[number].before; \
            color = *(u32 *)&((FACE *)face)->color[j]; \
            if (before) { \
                mixed = &mixes[number]; \
                MIX_ENDS(mixed->share); \
                KEEP_MIXED(); \
                gte_ldcv_word(color); \
                gte_gpl0(); \
                gte_strgb(&((PACKET *)packet)->corner[j].color); \
            } else { \
                *(u32 *)&((PACKET *)packet)->corner[j].color = color; \
            } \
        } \
        CODE_OF(packet) = code; \
    }

/* Polygons of one colour do not use the distances. They add up how many of their points lie before the near end,
 * take two off, and put that number in place of the distance. */
#define MIX_FLAT(PACKET, FACE, TYPE, sum) \
    if (IN_PICTURE(packet)) { \
        TYPE before; \
        points_word = *(u32 *)face; \
        code = CODE_OF(packet); \
        before = sum - 2; \
        if (before) { \
            MIX_ENDS(((before - near) << 12) / range); \
            KEEP_MIXED(); \
            color = *(u32 *)&((FACE *)face)->color; \
            gte_ldcv_word(color); \
            gte_gpl0(); \
            gte_strgb(&((PACKET *)packet)->color); \
        } else { \
            *(u32 *)&((PACKET *)packet)->color = *(u32 *)&((FACE *)face)->color; \
        } \
        CODE_OF(packet) = code; \
    }

#define BEFORE_3 \
    mixes[points_word & 0xFF].before + mixes[(points_word >> 8) & 0xFF].before + mixes[(points_word >> 16) & 0xFF].before
#define BEFORE_4 BEFORE_3 + mixes[points_word >> 24].before

/*
 * @routine field 800B8CF0 ModelPartMixByDepth
 * WHAT IT DOES: Colours the polygons of one part of a model by how deep their points lie.
 * HOW: Works out the distance of every point, three at a time, and keeps in fast RAM whether it lies before the near
 *      end and how far on the way to the far end. Corners of polygons with shades get their own colour, and before the
 *      near end the colour mixed from the two ends added to it. Polygons of one colour take a count of their points
 *      where the distance belongs. Polygons that are not in the picture are left out.
 * Entry: the part; the row of the bone's matrix is the first vector of the geometry processor, its place less the
 *        near distance the translation, and the two ends are in fast RAM. Exit: nothing.
 */
void ModelPartMixByDepth(ModelPart *part)
{
    PointMix *mixes = (PointMix *)0x1F800000;
    PointMix *mixed;
    SVECTOR *points;
    u8 *face, *packet;
    u32 count = part->points;
    u32 counts, points_word, color;
    u32 i, j, k;
    s16 near = NEAR_DISTANCE;
    s16 range = FAR_DISTANCE - near;
    s32 near_r, near_g, near_b;
    s32 red, green, blue;
    s32 distance;
    u8 code;
    /* The original's source keeps these four in the registers that Sony's macros use: the compiler had others free, and
     * it put the sum for range behind the load of the points' address, which it does only when loads of its own follow. */
    register s32 first_xy __asm__("$12");
    register s32 first_z __asm__("$13");
    register s32 second_xy __asm__("$14");
    register s32 second_z __asm__("$15");

    gte_ReadFirst(part->data + 4);
    points = (SVECTOR *)(part->data + 4);
    for (i = 0; i < count / 3; i++) {
        k = i * 3;
        gte_SetRowsAhead();
        gte_SetThirdRow(&points[k]);
        gte_rt();
        gte_ReadAhead(&points[k + 3]);
        gte_getmac1(distance);
        KEEP_POINT(k, distance);
        k++;
        gte_getmac2(distance);
        KEEP_POINT(k, distance);
        k++;
        gte_getmac3(distance);
        KEEP_POINT(k, distance);
    }
    for (i *= 3; i < count; i++) {
        gte_SetFirstRow(&points[i]);
        gte_rt();
        gte_getmac1(distance);
        KEEP_POINT(i, distance);
    }
    packet = part->packets;
    face = part->data + part->faces_at;
    if (model_buffer != 0) {
        packet += part->packets_size;
    }
    gte_lddp(16);
    near_r = NEAR_R << 4;
    near_g = NEAR_G << 4;
    near_b = NEAR_B << 4;
    gte_SetFarColor((s32)FAR_R, (s32)FAR_G, (s32)FAR_B);
    counts = *(u32 *)&part->quads_gt;
    count = COUNT_1(counts);
    for (i = 0; i < count; i++, packet += sizeof(PacketGT4), face += sizeof(FaceGT4)) {
        MIX_CORNERS_TEXTURED(PacketGT4, FaceGT4, 4);
    }
    count = COUNT_2(counts);
    for (i = 0; i < count; i++, packet += sizeof(PacketGT3), face += sizeof(FaceGT3)) {
        MIX_CORNERS_TEXTURED(PacketGT3, FaceGT3, 3);
    }
    count = COUNT_3(counts);
    for (i = 0; i < count; i++, packet += sizeof(PacketFT4), face += sizeof(FaceFT4)) {
        s32 red, green, blue;

        MIX_FLAT(PacketFT4, FaceFT4, s32, BEFORE_4);
    }
    count = COUNT_4(counts);
    for (i = 0; i < count; i++, packet += sizeof(PacketFT3), face += sizeof(FaceFT3)) {
        MIX_FLAT(PacketFT3, FaceFT3, s16, BEFORE_3);
    }
    counts = *(u32 *)&part->tris_f;
    count = COUNT_1(counts);
    for (i = 0; i < count; i++, packet += sizeof(PacketF3), face += sizeof(FaceF3)) {
        MIX_FLAT(PacketF3, FaceF3, s16, BEFORE_3);
    }
    count = COUNT_2(counts);
    for (i = 0; i < count; i++, packet += sizeof(PacketF4), face += sizeof(FaceF4)) {
        MIX_FLAT(PacketF4, FaceF4, s16, BEFORE_4);
    }
    count = COUNT_3(counts);
    for (i = 0; i < count; i++, packet += sizeof(PacketG3), face += sizeof(FaceG3)) {
        if (IN_PICTURE(packet)) {
            points_word = *(u32 *)face;
            code = CODE_OF(packet);
            for (j = 0; j < 3; j++) {
                u32 number = points_word & 0xFF;
                s32 first;
                s16 before = mixes[number].before;

                points_word >>= 8;
                if (before) {
                    mixed = &mixes[number];
                    MIX_ENDS(mixed->share);
                    color = *(u32 *)&((FaceG3 *)face)->color[j];
                    first = (color << 4) & 0xFF0;
                    gte_lddp(1);
                    gte_ldsum(first, (color >> 4) & 0xFF0, (color >> 12) & 0xFF0);
                    gte_gpl0();
                    gte_strgb(&((PacketG3 *)packet)->corner[j].color);
                } else {
                    color = *(u32 *)&((FaceG3 *)face)->color[j];
                    *(u32 *)&((PacketG3 *)packet)->corner[j].color = color;
                }
            }
            CODE_OF(packet) = code;
        }
    }
    count = COUNT_4(counts);
    for (i = 0; i < count; i++, packet += sizeof(PacketG4), face += sizeof(FaceG4)) {
        if (IN_PICTURE(packet)) {
            points_word = *(u32 *)face;
            code = CODE_OF(packet);
            for (j = 0; j < 4; j++) {
                u32 number = points_word & 0xFF;
                s16 before = mixes[number].before;

                points_word >>= 8;
                if (before) {
                    mixed = &mixes[number];
                    MIX_ENDS(mixed->share);
                    color = *(u32 *)&((FaceG4 *)face)->color[j];
                    gte_lddp(1);
                    gte_ldmac1((color << 4) & 0xFF0);
                    gte_ldmac2((color >> 4) & 0xFF0);
                    gte_ldmac3((color >> 12) & 0xFF0);
                    gte_gpl0();
                    gte_strgb(&((PacketG4 *)packet)->corner[j].color);
                } else {
                    color = *(u32 *)&((FaceG4 *)face)->color[j];
                    *(u32 *)&((PacketG4 *)packet)->corner[j].color = color;
                }
            }
            CODE_OF(packet) = code;
        }
    }
}
