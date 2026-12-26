/* The same code as magic/m_conf/chocobuckle.c, with the addresses of m_dise (tools/clone.py). */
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
extern s32 CountDieFlightFrames(s32 height, s32 speed, s32 gravity, s32 floor);

/*
 * @routine m_dise 801B0494 CountDieFlightFrames
 * WHAT IT DOES: Counts how many frames a spring of the die takes until it is down at a height.
 * HOW: Goes through it frame by frame as the die does, 99 at most. The fall gets a sixteenth smaller each time.
 * Entry: height, speed, how much faster it falls, the height to reach. Exit: the frames.
 */
s32 CountDieFlightFrames(s32 height, s32 speed, s32 fall, s32 floor)
{
    s32 frames;

    height += speed;
    speed += fall;
    for (frames = 0; frames < 99; frames++) {
        height += speed;
        speed += fall;
        fall -= fall >> 4;
        if (height >= floor && speed > 0) {
            break;
        }
    }
    return frames;
}
