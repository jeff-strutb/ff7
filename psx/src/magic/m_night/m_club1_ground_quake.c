/* The same code as magic/m_club1/ground_quake.c, with the addresses of m_night (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#define PlayEffectSound effectSoundWithThreeSounds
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
extern MovingEffectTask effect_tasks[];
extern void EffectTexturesLoad(u8 *textures, s32 slot, s32 x, s32 y);
extern void PlayEffectSound(s32 kind, s32 pan, ...);
#undef battleModels
#undef PlayEffectSound
#define ACTORS 10
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[8];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x17];
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031 */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 attachPart11;            /* 036 */
    u8 attachPart12;            /* 037 */
    u8 unk038[0x12A];
    s16 turnY;                  /* 162 */
    u8 unk164[4];
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorFigure;
extern ActorFigure battleModels[];
extern u8 nightmare_textures[];
extern MovingEffectTask *nightmare_packet_buffer_task;
extern s32 nightmare_targets;
extern s32 nightmare_target;
extern s32 nightmare_attacker;
extern void NightmarePacketBufferTask(void);
void SetUpNightmare(void);

/*
 * @routine m_night 801B2528 StartNightmareTasks
 * WHAT IT DOES: Gets Nightmare ready.
 * HOW: Starts the task of the packet buffer, loads the textures and takes the first of the targets. The rest begins with the next frame.
 * Entry: the targets as bits, the attacker's number. Exit: the globals of the attack are set.
 */
void StartNightmareTasks(s32 targets, s32 attacker)
{
    s32 i;
    s32 count;

    nightmare_packet_buffer_task = &effect_tasks[StartEffectTask(NightmarePacketBufferTask)];
    EffectTexturesLoad(nightmare_textures, 0, 0, 0);
    nightmare_targets = targets;
    for (i = 0, count = 0; i < ACTORS; i++) {
        if (targets & 1 << i) {
            count++;
            if (count == 1) {
                nightmare_target = i;
            }
        }
    }
    nightmare_attacker = attacker;
    StartEffectTask(SetUpNightmare);
}
