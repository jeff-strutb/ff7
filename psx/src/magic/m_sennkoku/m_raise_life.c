/* The same code as magic/m_raise/life.c, with the addresses of m_sennkoku (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#define PlayEffectSound effectSoundWithThreeSounds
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
extern void PlayEffectSound(s32 kind, s32 pan, ...);
#undef battleModels
#undef PlayEffectSound
typedef struct {
    u8 unk000[0x12];
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0xE];
    u8 pulseTimer;              /* 024 */
    u8 displayFlags;            /* 025 */
    u8 unk026[2];
    u8 red, green, blue;        /* 028 */
    u8 centerPart;              /* 02B */
    u8 unk02C[4];
    u8 attachPart5;             /* 030: a part, where Falling Rock starts */
    u8 unk031[2];
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 unk036[0x12A];
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorLook;
extern ActorLook battleModels[];
extern u8 roulette_battle_data[];
extern s32 roulette_with_marker;
extern void BeginRoulette(s32 targets, s32 caster);
void BeginRoulette(s32 targets, s32 caster);

/*
 * @routine m_sennkoku 801B0054 StartDeathSentenceEffect
 * WHAT IT DOES: Calls BeginRoulette, which starts Death Sentence.
 * HOW: Hands the data that belongs to it back to the battle.
 * Entry: that of what it calls. Exit: the address of the data.
 */
u8 *StartDeathSentenceEffect(s32 targets, s32 caster)
{
    roulette_with_marker = 0;
    BeginRoulette(targets, caster);
    return roulette_battle_data;
}

/*
 * @routine m_sennkoku 801B0084 StartRouletteEffect
 * WHAT IT DOES: Calls BeginRoulette, which starts Roulette.
 * HOW: Hands the data that belongs to it back to the battle.
 * Entry: that of what it calls. Exit: the address of the data.
 */
u8 *StartRouletteEffect(s32 targets, s32 caster)
{
    roulette_with_marker = 1;
    BeginRoulette(targets, caster);
    return roulette_battle_data;
}
