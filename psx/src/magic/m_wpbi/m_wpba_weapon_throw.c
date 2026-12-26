/* The same code as magic/m_wpba/weapon_throw.c, with the addresses of m_wpbi (tools/clone.py). */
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
extern MovingEffectTask effect_tasks[];
#define ACTORS 10
extern MovingEffectTask *vincent_packet_task;
extern s32 vincent_throw_target_mask;
extern s32 vincent_throw_target;
extern s32 vincent_throw_thrower;
extern void VincentThrowPacketBufferTask(void);
void BeginVincentWeaponFlight(void);

/*
 * @routine m_wpbi 801B0DDC StartVincentWeaponThrow
 * WHAT IT DOES: Starts the throw of the weapon that is chosen.
 * HOW: Starts the task that changes the buffers for drawing commands, takes the lowest actor of the mask as the target and starts the task that
 *      begins the flight.
 * Entry: the mask of the targets, the actor that throws. Exit: both are kept.
 */
void StartVincentWeaponThrow(s32 targets, s32 thrower)
{
    s32 count;
    s32 i;

    vincent_packet_task = &effect_tasks[StartEffectTask(VincentThrowPacketBufferTask)];
    vincent_throw_target_mask = targets;
    i = 0;
    for (count = 0; i < ACTORS; i++) {
        if (targets & 1 << i) {
            count++;
            if (count == 1) {
                vincent_throw_target = i;
            }
        }
    }
    vincent_throw_thrower = thrower;
    StartEffectTask(BeginVincentWeaponFlight);
}
