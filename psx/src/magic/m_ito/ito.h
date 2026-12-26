/* What the parts of the enemy skill that ties its target up with threads share. */
#ifndef ITO_H
#define ITO_H

/* effect.h knows fewer fields of an actor than are used here. Its declaration is kept out of the way of the one below. */
#define battleModels actorsAsInEffectHeader
#include "../effect_more.h"
#undef battleModels

#define THREAD_PIECES 200
#define PIECE_FRAMES 10
#define THREADS 20

/* Everything that shows one actor, with the parts this effect starts and ends at. */
typedef struct {
    u8 unk000[0x2B];
    u8 centerPart;              /* 02B */
    u8 unk02C[7];
    u8 launchPart;              /* 033: where what it throws starts */
    u8 unk034;                  /* 034 */
    u8 heldPart;                /* 035: the part it is held by */
    u8 unk036[0xB66];
} ActorParts;

/* One short piece of a thread. */
typedef struct {
    s16 inUse;                  /* 00 */
    s16 age;                    /* 02 */
    SVECTOR from;               /* 04 */
    SVECTOR to;                 /* 0C */
} ThreadPiece;

/* The head of an animated sprite's data, with its count as a word. */
typedef struct {
    u8 unk00[4];                /* 00 */
    s32 frames;                 /* 04 */
} CountedAnimation;

typedef struct {
    CountedAnimation *animation;             /* 00 */
    u32 colour;                 /* 04 */
    s16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} CountedFrameRequest;

extern ActorParts battleModels[];
extern u8 singleTargetActor;

extern u8 ito_textures_second[];
extern u8 ito_textures_first[];
extern CountedAnimation ito_flash_animation;
extern s16 ito_winding_side;
extern CountedFrameRequest ito_flash_request;
extern CountedFrameRequest ito_tuft_request;
extern CountedAnimation *ito_tuft_animations[];
extern void *ito_next_packet;
extern ThreadPiece ito_thread_pieces[];

extern s32 ratan2(s32 y, s32 x);
extern s32 RotTransPers(SVECTOR *v, u32 *screen, s32 *cue, s32 *flag);
extern void SetLineF2(LINE_F2 *line);

extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 side);
extern void StartHitMark(s32 actor, s32 mark);
extern void ForEachTarget(s32 targets, s32 actor, s32 pause, void (*start)(s32 target, s32 actor));

extern void ItoPacketBufferTask(void);
extern void DrawItoFlash(void);
extern void DrawItoTuft(void);
extern ThreadPiece *TakeItoPiece(void);
extern void DrawItoThreads(s16 shade);
extern void RunItoThreads(void);
extern void PlaceItoThreadEnd(ShownEffectTask *task, SVECTOR *end);
extern void MoveItoThread(void);
extern void RunIto(void);
extern void StartItoOnTarget(s32 target, s32 caster);

#endif
