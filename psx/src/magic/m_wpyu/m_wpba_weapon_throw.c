/* The same code as magic/m_wpba/weapon_throw.c, with the addresses of m_wpyu (tools/clone.py). */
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
extern MovingEffectTask *yuffie_packet_task;
extern s32 yuffie_throw_target_mask;
extern s32 yuffie_throw_target;
extern s32 yuffie_throw_thrower;
extern void GiveYuffiePacketBuffer(void);
void BeginYuffieWeaponFlight(void);

/*
 * @routine m_wpyu 801B25A8 StartYuffieWeaponThrow
 * WHAT IT DOES: Starts the throw of the weapon that is chosen.
 * HOW: Starts the task that changes the buffers for drawing commands, takes the lowest actor of the mask as the target and starts the task that
 *      begins the flight.
 * Entry: the mask of the targets, the actor that throws. Exit: both are kept.
 */
void StartYuffieWeaponThrow(s32 targets, s32 thrower)
{
    s32 count;
    s32 i;

    yuffie_packet_task = &effect_tasks[StartEffectTask(GiveYuffiePacketBuffer)];
    yuffie_throw_target_mask = targets;
    i = 0;
    for (count = 0; i < ACTORS; i++) {
        if (targets & 1 << i) {
            count++;
            if (count == 1) {
                yuffie_throw_target = i;
            }
        }
    }
    yuffie_throw_thrower = thrower;
    StartEffectTask(BeginYuffieWeaponFlight);
}
