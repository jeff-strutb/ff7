/* The enemy attack DeBarrier: the barrier in front of a target shows for a moment, breaks into its triangles, and they fall down. */
#ifndef BREAKING_BARRIER_H
#define BREAKING_BARRIER_H

#include "../m_hado/attack_effects.h"

#define BARRIER_SETS 4                  /* so many targets have pieces of their own */
#define BARRIER_TRIANGLES 64
#define PIECE_FRAMES 18                 /* a loose triangle is gone after so many */
#define BREAKING_FRAMES 30
#define FLASH_FRAMES 3

/* One triangle of the broken barrier. */
typedef struct {
    SVECTOR middle;             /* 00: of the whole barrier's model; the pad holds the frame at which it breaks off */
    SVECTOR turn;               /* 08: the pad counts its frames */
    s16 turnStepX;              /* 10 */
    s16 fall;                   /* 12: how far it has moved along z */
    s16 turnStepZ;              /* 14 */
    s16 fallStep;               /* 16 */
} BarrierPiece;

/* One triangle as the model has it. */
typedef struct {
    u16 corners[3];             /* 00: offsets in bytes from the first point */
    u16 unk06;                  /* 06 */
    CVECTOR colours[3];         /* 08 */
} BarrierTriangle;

/* Working memory for the breaking barrier, in the fast RAM. */
typedef struct {
    s32 *model;                 /* 00 */
    u32 *order;                 /* 04 */
    s32 shift;                  /* 08 */
    POLY_G3 *packet;            /* 0C */
    s32 unk10;                  /* 10 */
    s32 facing;                 /* 14 */
    s32 unk18;                  /* 18 */
    s32 depth;                  /* 1C */
    s32 unk20;                  /* 20 */
    s32 piece;                  /* 24: the next one */
    s32 unk28;                  /* 28 */
    s32 set;                    /* 2C */
    MATRIX barrierMatrix;       /* 30 */
    MATRIX pieceMatrix;         /* 50 */
    VECTOR scale;               /* 70 */
    u8 unk80[0x18];             /* 80 */
    SVECTOR corner0;            /* 98: measured from the triangle's middle */
    SVECTOR corner1;            /* A0 */
    SVECTOR corner2;            /* A8 */
    u8 unkB0[8];                /* B0 */
    SVECTOR middle;             /* B8 */
} BarrierWork;

#define BARRIER_WORK ((BarrierWork *)0x1F800000)

extern s32 debarrier_wall_model[];
extern s32 debarrier_flash_model[];
extern s16 debarrier_piece_fades[];
extern POLY_G3 *debarrier_packet_pointer;
extern MovingEffectTask *debarrier_buffer_task;
extern s32 debarrier_next_set;
extern BarrierPiece debarrier_pieces[BARRIER_SETS][BARRIER_TRIANGLES];

extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);

extern void DeBarrierPacketBufferTask(void);
extern void BreakDeBarrierWall(BarrierWork *work);
extern s32 DeBarrierSine(s32 angle);
extern s32 DeBarrierCosine(s32 angle);
extern POLY_G3 *DrawDeBarrierWall(BarrierWork *work, s32 frame);
extern void RunDeBarrierWall(void);

#endif
