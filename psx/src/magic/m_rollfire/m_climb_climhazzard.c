/* The same code as magic/m_climb/climhazzard.c, with the addresses of m_rollfire (tools/clone.py). */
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
typedef struct {
    u8 unk000[8];
    u16 shadowScaleX;           /* 008 */
    u16 shadowScaleZ;           /* 00A */
    s16 shadowOffsetZ;          /* 00C: -1 for a shadow in the actor's middle */
    s16 unk00E;
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0xF];
    u8 displayFlags;            /* 025 */
    u8 unk026[2];
    u8 red, green, blue;        /* 028: the colour it goes to as it fades */
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031: body parts an effect may hang on */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 unk035[0xA];
    u8 partFlags[0x101];        /* 03F: one for each part; how many there can be is not known */
    MATRIX matrix;              /* 140 */
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[0x2C];
    s16 firstPartX;             /* 19C */
    s16 firstPartY;             /* 19E */
    s16 firstPartZ;             /* 1A0 */
    u8 unk1A2[0x9FA];
} ActorBody;
extern ActorBody battleModels[];
extern void EffectTexturesLoad(u8 *textures, s32 slot, s32 x, s32 y);
extern u8 four_flames_textures[];
extern s32 four_flames_targets;
extern s32 four_flames_attacker;
extern void FourFlamesPacketBufferTask(void);
void RunFourFlames(void);

/*
 * @routine m_rollfire 801B08C4 BeginFourFlames
 * WHAT IT DOES: Starts the four streams of flames.
 * HOW: Loads the textures, keeps who takes part and starts the task of the packet buffer and the one that runs the show.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void BeginFourFlames(s32 targets, s32 attacker)
{
    EffectTexturesLoad(four_flames_textures, 0, 0, 0);
    four_flames_targets = targets;
    four_flames_attacker = attacker;
    StartEffectTask(FourFlamesPacketBufferTask);
    StartEffectTask(RunFourFlames);
}
