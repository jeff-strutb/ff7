/* What the enemy attacks Gas Shell, Ground Shock, Great Ground Shock and Sewage Wave, the goblin's punch and Cloud's Finishing Touch use of the
 * battle beyond effect.h: more of an actor's record, the drawing tasks, tinted sprites, the sound driver's command and more routines. */
#ifndef ATTACK_CALLS_H
#define ATTACK_CALLS_H

/* effect.h knows fewer fields of an actor than are used here. Its declaration is kept out of the way of the one below. */
#define battleModels actorsAsInEffectHeader
#include "../effect.h"
#undef battleModels

#define ACTORS 10
#define ALL_ACTORS (-1)
#define SOUND_IN_THE_MIDDLE 64
#define STAGE_DARK 0x1000

/* The bits of AttackActor.displayFlags. */
#define ACTOR_NO_CURSOR 0x01
#define ACTOR_NO_SHADOW 0x10

/* Everything that shows one actor in the battle, with the fields these effects use. */
typedef struct {
    u8 unk000[0x12];
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x11];
    u8 displayFlags;            /* 025 */
    u8 unk026[5];
    u8 centerPart;              /* 02B */
    u8 unk02C[7];
    u8 attachPart8;             /* 033: body parts an effect may hang on */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 unk036[8];
    u8 requestFlags;            /* 03E */
    u8 unk03F[0x121];
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} AttackActor;

/* The head of an animated sprite that is asked for the number of its pictures. */
typedef struct {
    u8 unk00[4];                /* 00 */
    s32 frames;                 /* 04 */
} SpriteSequence;

/* A SpriteFrameRequest whose colour is set byte by byte. */
typedef struct {
    SpriteSequence *animation;  /* 00 */
    u8 red, green, blue;        /* 04 */
    u8 code;                    /* 07: the kind of the packets */
    s16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} TintedSpriteRequest;

/* Draws a sprite or a model at the place that was set before, and moves the packet pointer on. */
#define DRAW_SPRITE(request, packets) \
    packets = DrawEffectSpriteFrame((SpriteFrameRequest *)(request), battle_frame->depths, 12, packets)
#define DRAW_MODEL(request, packets) \
    packets = DrawEffectModel(request, battle_frame->depths, 12, packets)

extern s16 sound_command;
extern s32 sound_first_value;
extern s32 sound_second_value;
extern s32 sound_third_value;
extern u8 stage_colour_red;
extern u8 stage_colour_green;
extern u8 stage_colour_blue;
extern s32 battle_frame_side;
extern MATRIX battle_camera_matrix;
extern AttackActor battleModels[];
extern s16 currentDrawTask;
extern s16 effect_task_count;
extern MovingEffectTask drawTasks[];

extern MATRIX *MulMatrix(MATRIX *a, MATRIX *b);
extern MATRIX *MulMatrix0(MATRIX *a, MATRIX *b, MATRIX *result);
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern void RotTransSV(SVECTOR *v, SVECTOR *result, s32 *flag);

extern void RunSoundCommand(void);
extern void PlayBattleSoundCentred(s32 sound);
extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 volume);
extern s32 StartDrawTask(void (*task)(void));
extern void EffectTexturesLoad(u8 *textures, s32 slot, s32 x, s32 y);
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s32 size, s32 nearer);
extern void BuildDirectionMatrix(SVECTOR *way, MATRIX *matrix);
extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);
extern void FadeStageBrightness(s32 level, s32 frames);
extern void ForEachTarget(s32 targets, s32 action, s32 pause, void (*start)());
extern void GetTargetsCentre(s32 targets, SVECTOR *center);
extern void PlayEffectSound(s32 kind, s32 pan, ...);
extern s32 GetSoundPan(SVECTOR *place);
extern s32 GetTargetsSoundPan(s32 targets);
extern void ShowTargetHit(s32 target);

#endif
