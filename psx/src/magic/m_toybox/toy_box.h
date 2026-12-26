/* The limit break Toy Box: a hammer that swings, or one of three things that fall on the enemies. */
#ifndef TOY_BOX_H
#define TOY_BOX_H

#include "../m_hado/attack_effects.h"

#define DROP_FRAMES 6                   /* a falling thing is on the ground after them */
#define HIT_FRAME 16
#define END_FRAME 26
#define LARGEST_DUST 1266

/* What comes out of the box. */
enum { TOY_HAMMER, TOY_QUESTION_MARK, TOY_FAT_CHOCOBO, TOY_HELL_HOUSE };

/* The records of the tasks. The routines that set them up fill them in as a ShownEffectTask, which has the same places. */

/* The swinging hammer. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 swing;                  /* 0C: the angle the hammer is swung to */
    s16 swingStep;              /* 0E */
    s16 side;                   /* 10: the way to the attacker */
    s16 size;                   /* 12 */
    s16 growth;                 /* 14 */
    s16 distance;               /* 16: to the side of the targets */
    s16 height;                 /* 18 */
    u8 unk1A[6];                /* 1A */
} ToyHammerTask;

/* A thing that falls. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04: on the ground */
    s16 turn;                   /* 0C */
    u8 unk0E[4];                /* 0E */
    s16 size;                   /* 12 */
    u8 unk14[2];                /* 14 */
    s16 height;                 /* 16: negative is up */
    s16 speed;                  /* 18 */
    u8 unk1A[6];                /* 1A */
} ToyDropTask;

/* The task that starts the puffs of dust. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 radius;                 /* 0C: hammer: of the ring they start on; falling thing: the outside of it */
    s16 spread;                 /* 0E: hammer: how far off the ring they may lie; falling thing: the inside of it */
    u8 unk10[2];                /* 10 */
    s16 puffSize;               /* 12 */
    s16 speed;                  /* 14 */
    u8 unk16[0xA];              /* 16 */
} ToyDustTask;

/* One puff. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    u8 unk0C[6];                /* 0C */
    s16 size;                   /* 12 */
    u8 unk14[2];                /* 14 */
    s16 stepX;                  /* 16 */
    s16 stepZ;                  /* 18 */
    u8 unk1A[6];                /* 1A */
} ToyPuffTask;

extern u8 toy_box_textures[];
extern s32 toy_box_hammer_model[];
extern s32 toy_box_question_model[];
extern s32 toy_box_chocobo_model[];
extern s32 toy_box_house_model[];
extern VECTOR toy_box_hammer_axis;
extern SpriteFrameRequest toy_box_drop_puff_request;
extern void *toy_box_packet;
extern MovingEffectTask *toy_box_buffer_task;
extern s32 toy_box_targets;
extern s32 toy_box_attacker;
extern SVECTOR toy_box_attacker_place;
extern s32 *toy_box_falling_model;

extern void ToyBoxPacketBufferTask(void);
extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);
extern void DrawToyBoxHammerTask(void);
extern void DropToyBoxModelTask(void);
extern void DrawToyBoxHammerPuffTask(void);
extern void DrawToyBoxDropPuffTask(void);
extern void StartToyBoxHammerPuffsTask(void);
extern void StartToyBoxDropPuffsTask(void);
extern void SetUpToyBoxHammerTask(void);
extern void SetUpToyBoxQuestionTask(void);
extern void SetUpToyBoxFatChocoboTask(void);
extern void SetUpToyBoxHellHouseTask(void);
extern void StartToyBox(s32 targets, s32 attacker, s32 toy);

#endif
