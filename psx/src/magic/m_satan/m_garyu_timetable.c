/* The same code as magic/m_garyu/timetable.c, with the addresses of m_satan (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#include "ff7.h"
typedef struct {
    s16 state;                  /* 00: -1 ends the task; before that a value of the effect's own */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    s16 valueC;                 /* 14 */
    s16 stepC;                  /* 16 */
    s16 valueD;                 /* 18: often a size */
    s16 stepD;                  /* 1A */
    s16 target;                 /* 1C */
    s16 otherActor;             /* 1E */
} MovingEffectTask;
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
extern MovingEffectTask limitBreakCount[];
#undef battleModels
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
extern AttackActor battleModels[];
#define SECOND_PART_OVER 0x80
#define KILLS_ITSELF 0x20000000         /* the attacker is the only target */
#define WAITS_FOR_SECOND_PART 0x40000000
extern u32 satan_targets;
extern s32 satan_attacker;
extern s32 satan_state;
void WaitForSatanSlamPart(void);

/*
 * @routine m_satan 801B672C ResumeSatanSlam
 * WHAT IT DOES: Lets the second part of Satan Slam run.
 * HOW: Starts the task that waits for it and takes the bit away that holds the effect. If the attacker is the only target, the effect is told to end
 *      at once.
 * Entry: targets as bits, attacker. Exit: both are kept in globals.
 */
void ResumeSatanSlam(s32 targets, s32 attacker)
{
    limitBreakCount[StartEffectTask(WaitForSatanSlamPart)].target = SECOND_PART_OVER;
    satan_state &= ~WAITS_FOR_SECOND_PART;
    if (targets == 1 << attacker) {
        satan_state |= KILLS_ITSELF;
    }
    satan_targets = targets;
    satan_attacker = attacker;
}
