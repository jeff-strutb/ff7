/* The same code as main/sound_commands.c, with the addresses of battle (tools/clone.py). */
#include "ff7.h"
void RemoveReadyActor(void);
void EventLeaveCommandLine(void);
void AttackTargetsResolve(void);
void ResolveTargetsStep(void);
void LoadAttackRecord(void);
void LoadAttackData(void);
void UpdateActorTimeSteps(void);
void OnSpeedStatusChange(void);
void QueueStatusRefresh(void);
void OnReflectLost(void);
void StartTifaReels(void);
void StartTifaReelWindow(void);
void StartCaitSlots(void);
void StartCaitSlotWindow(void);

/*
 * @routine battle 800A6590 EventLeaveCommandLine
 * WHAT IT DOES: Calls RemoveReadyActor, which takes a unit out of the line for the menu.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void EventLeaveCommandLine(void)
{
    RemoveReadyActor();
}

/*
 * @routine battle 800A7988 ResolveTargetsStep
 * WHAT IT DOES: Calls AttackTargetsResolve, which turns the targets that were chosen into those that are hit.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void ResolveTargetsStep(void)
{
    AttackTargetsResolve();
}

/*
 * @routine battle 800A8E34 LoadAttackData
 * WHAT IT DOES: Calls LoadAttackRecord, which fills the work record from the attack's own record.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void LoadAttackData(void)
{
    LoadAttackRecord();
}

/*
 * @routine battle 800AEBF0 OnSpeedStatusChange
 * WHAT IT DOES: Calls UpdateActorTimeSteps, which sets how fast a unit's gauge and timers run.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void OnSpeedStatusChange(void)
{
    UpdateActorTimeSteps();
}

/*
 * @routine battle 800AF63C OnReflectLost
 * WHAT IT DOES: Calls QueueStatusRefresh, which queues an animation record that brings the look of an actor's statuses up to date.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void OnReflectLost(void)
{
    QueueStatusRefresh();
}

/*
 * @routine battle 800E0274 StartTifaReelWindow
 * WHAT IT DOES: Calls StartTifaReels, which sets Tifa's reels turning, one for each limit break she has learned.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartTifaReelWindow(void)
{
    StartTifaReels();
}

/*
 * @routine battle 800E03D0 StartCaitSlotWindow
 * WHAT IT DOES: Calls StartCaitSlots, which sets Cait Sith's three reels turning.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartCaitSlotWindow(void)
{
    StartCaitSlots();
}
