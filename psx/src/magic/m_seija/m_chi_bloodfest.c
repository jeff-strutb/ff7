/* The same code as magic/m_chi/bloodfest.c, with the addresses of m_seija (tools/clone.py). */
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
extern MovingEffectTask effect_tasks[];
extern u8 stage_colour_blue;
extern u8 stage_colour_green;
extern u8 stage_colour_red;
extern void EffectTexturesLoad(u8 *textures, s32 slot, s32 x, s32 y);
extern void FadeStageBrightness(s32 level, s32 frames);
extern void GetTargetsCentre(s32 targets, SVECTOR *center);
#undef battleModels
typedef struct {
    u8 unk00[0x34];
} BloodfestPart;
typedef struct {
    u8 unk000[0x12];
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x17];
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031: the part a trail hangs on */
    u8 unk032[0x12E];
    s16 turnX, turnY, turnZ;    /* 160 */
    s16 unk166;                 /* 166 */
    s16 x, y, z;                /* 168 */
    s16 unk16E[3];              /* 16E */
    BloodfestPart parts[1];     /* 174: more follow */
    u8 unk1A8[0x9F4];
} BloodfestActor;
extern BloodfestActor battleModels[];
extern u8 doom_of_the_living_textures[];
extern s16 doom_of_the_living_targets;
extern SVECTOR doom_of_the_living_centre;
extern void DoomOfTheLivingPacketBufferTask(void);
void RunDoomOfTheLiving(void);

/*
 * @routine m_seija 801B0D2C StartDoomOfTheLivingTask
 * WHAT IT DOES: Starts Bloodfest.
 * HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, finds the middle of the targets, starts the blows
 *      and turns the stage dark red.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartDoomOfTheLivingTask(s32 targets, s32 attacker)
{
    StartEffectTask(DoomOfTheLivingPacketBufferTask);
    EffectTexturesLoad(doom_of_the_living_textures, 0, 0, 0);
    doom_of_the_living_targets = targets;
    GetTargetsCentre(targets, &doom_of_the_living_centre);
    effect_tasks[StartEffectTask(RunDoomOfTheLiving)].otherActor = attacker;
    stage_colour_red = stage_colour_green = 0;
    stage_colour_blue = 64;
    FadeStageBrightness(0x1000, 10);
}
