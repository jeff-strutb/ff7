#include "game.h"

/* WHAT IT DOES: Tells whether the picture of the battle keeps the turn gauges from filling.
 * HOW: They can fill only while the battle runs normally (state 4 or 5), no script holds them
 *      and no long effect such as a summon is shown.
 * Entry: nothing.
 * Exit: 1 when they have to wait, 0 when they can fill. */
/* @implements 0x00437220 ff7 AreGaugesHeldByScene */
int AreGaugesHeldByScene(void)
{
    int areHeld;

    areHeld = 1;
    if ((battleShowState == 4 || battleShowState == 5) && (!(battleMessageFlags & 1) && !cinematicEffectActive)) {
        areHeld = 0;
    }
    return areHeld;
}

/* WHAT IT DOES: Gives the AP won in a battle to the materia of a party member.
 * HOW: Hands both values on.
 * Entry: the member, the AP.
 * Exit: nothing. */
/* @implements 0x0043726C ff7 GiveMateriaApAfterBattle */
void GiveMateriaApAfterBattle(int member, int ap)
{
    AddMateriaAp(member, ap);
}

/* WHAT IT DOES: Step 20 of the commands: lets an action go on when no battle message is on the
 *      screen.
 * HOW: Sets messageGone when bit 1 of battleMessageFlags is clear.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00437283 ff7 CheckBattleMessageGone */
void CheckBattleMessageGone(void)
{
    if (!(battleMessageFlags & 2)) {
        messageGone = 1;
    }
}

/* WHAT IT DOES: Sets the body part of an actor at which cameras and effects aim, or reads it.
 * HOW: -1 leaves it as it is.
 * Entry: the actor, the body part or -1.
 * Exit: the body part that counts now. */
/* @implements 0x004372A1 ff7 SetActorAimBone */
int SetActorAimBone(int actor, int bodyPart)
{
    if (bodyPart != -1) {
        battleActorStates[actor].centerPart = bodyPart;
    }
    return battleActorStates[actor].centerPart;
}

/* WHAT IT DOES: Does nothing.
 * HOW: It is empty and nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x004372CE ff7 NothingAfterAimBone */
void NothingAfterAimBone(void)
{
}
