/* The same code as magic/m_tifa/limit_start.c, with the addresses of m_toybox (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#include "ff7.h"
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[0xC];
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0x12];
    u8 red, green, blue;        /* 028 */
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031: body parts an effect may hang on */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 unk035[0x133];
    s16 x, y, z;                /* 168 */
    u8 unk16E[0xA2E];
} ActorState;
extern ActorState battleModels[];
#undef battleModels
#include "gte.h"
typedef struct {
    MATRIX matrix;              /* 00 */
    SVECTOR turn;               /* 20 */
    SVECTOR place;              /* 28 */
    s32 unk30;                  /* 30 */
} BodyPart;
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[8];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012 */
    u8 unk014[4];
    s16 homeFacing;             /* 018 */
    u8 unk01A[0xB];
    u8 displayFlags;            /* 025 */
    u8 unk026[5];
    u8 centerPart;              /* 02B */
    u8 unk02C[9];
    u8 heldPart;                /* 035: the part it is held by */
    u8 unk036[0x10A];
    BodyPart root;              /* 140 */
    BodyPart parts[50];         /* 174 */
} FighterState;
extern FighterState battleModels[];
enum { BEAT_RUSH = 1, SOMERSAULT, WATERKICK, METEODRIVE, DOLPHIN_BLOW, METEOR_STRIKE, FINAL_HEAVEN };
extern void StartToyBox(s32 targets, s32 actor, s32 blow);
void StartToyBox(s32 targets, s32 actor, s32 blow);

/*
 * @routine m_toybox 801B0074 StartToyBoxQuestionAction
 * WHAT IT DOES: Calls StartToyBox, which starts Toy Box with the question mark.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartToyBoxQuestionAction(s32 targets, s32 actor)
{
    StartToyBox(targets, actor, 1);  /* the question mark */
}

/*
 * @routine m_toybox 801B0094 StartToyBoxFatChocoboAction
 * WHAT IT DOES: Calls StartToyBox, which starts Toy Box with the fat chocobo.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartToyBoxFatChocoboAction(s32 targets, s32 actor)
{
    StartToyBox(targets, actor, 2);  /* the fat chocobo */
}

/*
 * @routine m_toybox 801B00B4 StartToyBoxHellHouseAction
 * WHAT IT DOES: Calls StartToyBox, which starts Toy Box with the Hell House.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartToyBoxHellHouseAction(s32 targets, s32 actor)
{
    StartToyBox(targets, actor, 3);  /* the Hell House */
}
