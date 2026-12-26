/* What the files model_*.c share: the polygons of a model as its file holds them and as they are drawn, the state
 * of the drawing effects, and the geometry macros these files use beside those of gte.h. */
#ifndef FIELD_3_H
#define FIELD_3_H

#include "field_models.h"

/* A polygon in the model's file: the points it uses, then its colours. The last byte of a colour is no colour: it
 * is the number of the normal that the light falls on. */
typedef struct { u8 point[4]; CVECTOR color[4]; u8 uv[4]; } FaceGT4;
typedef struct { u8 point[4]; CVECTOR color[3]; u8 uv[4]; } FaceGT3;
typedef struct { u8 point[4]; CVECTOR color; u8 uv[4]; } FaceFT4;
typedef struct { u8 point[4]; CVECTOR color; u8 uv[4]; } FaceFT3;
typedef struct { u8 point[4]; CVECTOR color; } FaceF3;
typedef struct { u8 point[4]; CVECTOR color; } FaceF4;
typedef struct { u8 point[4]; CVECTOR color[3]; } FaceG3;
typedef struct { u8 point[4]; CVECTOR color[4]; } FaceG4;

/* The same polygons as the graphics processor takes them, corner by corner. The last byte of the first colour is the
 * polygon's code. */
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

/* A colour that is added to a whole model and moves to an end value. 0x14 bytes. */
typedef struct {
    s16 r, g, b;
    s16 end_r, end_g, end_b;        /* 0x06 */
    s16 step_r, step_g, step_b;     /* 0x0C */
    u8 all;                         /* 0x12  1: polygons that are not in the picture too */
    u8 done;                        /* 0x13 */
} TintFade;

/* Lights that stay: the colour everywhere, and the colours and directions of three lights. */
typedef struct {
    u8 back[3];
    u8 colors[9];                   /* 0x03 */
    s16 directions[9];              /* 0x0C */
} LightSet;

/* A colour for all that lies beyond a limit; both move to end values. 0x1A bytes. */
typedef struct {
    s16 r, g, b, limit;
    s16 end_r, end_g, end_b, end_limit;     /* 0x08 */
    s16 step_r, step_g, step_b, step_limit; /* 0x10 */
    u8 how;                         /* 0x18 */
    u8 done;                        /* 0x19 */
} LimitFade;

/* The surface of water that a model stands in. */
typedef struct {
    s16 height;
    s16 r, g, b;                    /* 0x02  added to what is below */
    s16 picture;                    /* 0x08  0 to 3 */
    s16 timer;                      /* 0x0A */
    u8 how;                         /* 0x0C */
} Water;

/* What an effect keeps for one model. */
typedef union {
    TintFade tint;
    LightSet lights;
    LimitFade limit;
    Water water;
    u8 size[60];
} EffectKept;

/* The first two bytes of an effect's call: 0 sets it up, 1 runs it. The second names the model. */
typedef struct { u8 step, model; } EffectCall;

/* The state of the drawing effects. calls[0].step is the number of calls that follow. */
typedef struct {
    EffectCall calls[16];           /* one for each model, from 1 */
    u8 data[32];                    /* 0x20  the bytes handed to an effect */
    EffectKept kept[1];             /* 0x40 */
} EffectState;

extern EffectState model_effect_state;
extern SVECTOR model_normals[];        /* the normals that polygons name */
extern u8 model_buffer;               /* the buffer that is drawn, 0 or 1 */

/* Two bytes of a script, low one first. */
#define GET_SHORT(p, n) ((u16)((((p)[(n) + 1] << 8) & 0xFF00) | (p)[n]))

/* The four counts in one word, as the drawing reads them. */
#define COUNT_1(counts) ((counts) & 0xFF)
#define COUNT_2(counts) (((counts) & 0xFF00) >> 8)
#define COUNT_3(counts) (((counts) >> 16) & 0xFF)
#define COUNT_4(counts) ((counts) >> 24)

/* The drawing sets the low three bytes of a packet's first word when it puts the polygon into the picture. */
#define IN_PICTURE(packet) (*(u32 *)(packet) << 8 != 0)

#define gte_SetBackColor(r, g, b) __asm__ volatile("sll $12,%0,4;sll $13,%1,4;sll $14,%2,4;ctc2 $12,$13;ctc2 $13,$14;ctc2 $14,$15" : : "r"(r), "r"(g), "r"(b) : "$12", "$13", "$14")
#define gte_SetLightFrom(r) __asm__ volatile("lw $12,0(%0);lw $13,4(%0);ctc2 $12,$8;ctc2 $13,$9" : : "r"(r) : "$12", "$13")
#define gte_ReadRotMatrix(r) __asm__ volatile("cfc2 $12,$0;cfc2 $13,$1;sw $12,0(%0);sw $13,4(%0);cfc2 $12,$2;cfc2 $13,$3;cfc2 $14,$4;sw $12,8(%0);sw $13,12(%0);sw $14,16(%0);cfc2 $12,$5;cfc2 $13,$6;cfc2 $14,$7;sw $12,20(%0);sw $13,24(%0);sw $14,28(%0)" : : "r"(r) : "$12", "$13", "$14", "memory")
#define gte_ldclmv(r) __asm__ volatile("lhu $12,0(%0);lhu $13,6(%0);lhu $14,12(%0);mtc2 $12,$9;mtc2 $13,$10;mtc2 $14,$11" : : "r"(r) : "$12", "$13", "$14")
#define gte_stclmv(r) __asm__ volatile("mfc2 $12,$9;mfc2 $13,$10;mfc2 $14,$11;sh $12,0(%0);sh $13,6(%0);sh $14,12(%0)" : : "r"(r) : "$12", "$13", "$14", "memory")
#define gte_ldlv0(r) __asm__ volatile("lhu $13,4(%0);lhu $12,0(%0);sll $13,$13,16;or $12,$12,$13;mtc2 $12,$0;lwc2 $1,8(%0)" : : "r"(r) : "$12", "$13")
#define gte_stsv(r) __asm__ volatile("mfc2 $12,$9;mfc2 $13,$10;mfc2 $14,$11;sh $12,0(%0);sh $13,2(%0);sh $14,4(%0)" : : "r"(r) : "$12", "$13", "$14", "memory")
#define gte_ldcv(r) __asm__ volatile("lbu $12,0(%0);lbu $13,1(%0);lbu $14,2(%0);mtc2 $12,$9;mtc2 $13,$10;mtc2 $14,$11" : : "r"(r) : "$12", "$13", "$14")
#define gte_ldcv_word(c) \
    __asm__ volatile("andi $12,%0,0xFF;mtc2 $12,$9" : : "r"(c) : "$12"); \
    __asm__ volatile("srl $12,%0,8;andi $12,$12,0xFF;mtc2 $12,$10" : : "r"(c) : "$12"); \
    __asm__ volatile("srl $12,%0,16;andi $12,$12,0xFF;mtc2 $12,$11" : : "r"(c) : "$12")
#define gte_ldsum(r, g, b) __asm__ volatile("mtc2 %0,$25;mtc2 %1,$26;mtc2 %2,$27" : : "r"(r), "r"(g), "r"(b))
#define gte_gpl0() __asm__ volatile("nop;nop;cop2 0x01A0003E")

/* A point on its way to the geometry processor: read the one at r or the one behind it, then hand it over. */
#define gte_read_point(r) __asm__ volatile("lw $12,0(%0);lw $14,4(%0)" : : "r"(r) : "$12", "$14")
#define gte_read_next_point(r) __asm__ volatile("lw $12,8(%0);lw $14,12(%0)" : : "r"(r) : "$12", "$14")
#define gte_ldv0_read() __asm__ volatile("mtc2 $12,$0;mtc2 $14,$1")

/* The colour of a corner, from the word behind r. */
#define gte_read_color(c, r) ((c) = ((u32 *)(r))[1])

/* The commands without nops: the source has put other work in front of them. */
#define gte_rt_now() __asm__ volatile("cop2 0x0480012")
#define gte_gpl0_now() __asm__ volatile("cop2 0x01A0003E")
#define gte_gpl0_next() __asm__ volatile("nop;cop2 0x01A0003E")

#define gte_strgb_0(r) __asm__ volatile("swc2 $20,0(%0)" : : "r"(r) : "memory")
#define gte_strgb_1(r) __asm__ volatile("swc2 $21,0(%0)" : : "r"(r) : "memory")
#define gte_strgb_to(m) __asm__ volatile("swc2 $22,%0" : "=m"(m))
#define gte_sty_to(m) __asm__ volatile("swc2 $26,%0" : "=m"(m))
#define gte_stz_to(m) __asm__ volatile("swc2 $27,%0" : "=m"(m))

/* c = a * b, both with their moves */
#define gte_CompMatrix(a, b, c) \
    gte_SetRotMatrix(a); \
    gte_ldclmv(b); gte_rtir(); gte_stclmv(c); \
    gte_ldclmv((u8 *)(b) + 2); gte_rtir(); gte_stclmv((u8 *)(c) + 2); \
    gte_ldclmv((u8 *)(b) + 4); gte_rtir(); gte_stclmv((u8 *)(c) + 4); \
    gte_SetTransMatrix(a); \
    gte_ldlv0((u8 *)(b) + 20); gte_rt(); gte_stlvl((u8 *)(c) + 20)

/* The colours of the lights, one light to a column, from the nine bytes at p + n. */
#define SET_LIGHT_COLORS(matrix, p, n) \
    (matrix)->m[0][0] = (p)[n] << 4; \
    (matrix)->m[1][0] = (p)[(n) + 1] << 4; \
    (matrix)->m[2][0] = (p)[(n) + 2] << 4; \
    (matrix)->m[0][1] = (p)[(n) + 3] << 4; \
    (matrix)->m[1][1] = (p)[(n) + 4] << 4; \
    (matrix)->m[2][1] = (p)[(n) + 5] << 4; \
    (matrix)->m[0][2] = (p)[(n) + 6] << 4; \
    (matrix)->m[1][2] = (p)[(n) + 7] << 4; \
    (matrix)->m[2][2] = (p)[(n) + 8] << 4; \
    (matrix)->t[0] = (matrix)->t[1] = (matrix)->t[2] = 0

/* The directions of the lights, one light to a row, from the nine shorts at p + n. */
#define SET_LIGHT_DIRECTIONS(matrix, p, n) \
    (matrix)->m[0][0] = GET_SHORT(p, n); \
    (matrix)->m[0][1] = GET_SHORT(p, (n) + 2); \
    (matrix)->m[0][2] = GET_SHORT(p, (n) + 4); \
    (matrix)->m[1][0] = GET_SHORT(p, (n) + 6); \
    (matrix)->m[1][1] = GET_SHORT(p, (n) + 8); \
    (matrix)->m[1][2] = GET_SHORT(p, (n) + 10); \
    (matrix)->m[2][0] = GET_SHORT(p, (n) + 12); \
    (matrix)->m[2][1] = GET_SHORT(p, (n) + 14); \
    (matrix)->m[2][2] = GET_SHORT(p, (n) + 16); \
    (matrix)->t[0] = (matrix)->t[1] = (matrix)->t[2] = 0

/* A value of 16 bits into the bytes for an effect, low byte first. */
#define PUT_SHORT(p, n, value) (p)[n] = (value); (p)[(n) + 1] = (u16)(value) >> 8

/* The packet's first colour, whose last byte is the polygon's code: the geometry processor writes over it, so it is
 * kept and put back. */
#define CODE_OF(packet) ((P_TAG *)(packet))->code

#endif
