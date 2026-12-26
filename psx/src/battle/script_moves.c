/* What the scripts of the units call: reading a script, placing a unit, and sending it to its target. */
#include "battle_actions.h"

/* Places in a model's table of movements: where those of the weapon begin. */
#define MEMBER_WEAPON_MOVES 52
#define ENEMY_WEAPON_MOVES 16

extern u8 camera_scripts_halted;
extern u8 actorMoveDelay;
extern u8 script_switches;
extern u16 battleMessageFlags;

extern s32 StepActorAnimation(s32 unit, s32 parts, s32 movement);
extern void StepWeaponAnimation(s32 unit, s32 parts, s32 movement);
extern void StartLimitAura(s32 unit, s32 kind);

/*
 * @routine battle 800CD400 ActorMovementStep
 * WHAT IT DOES: Shows the next picture of the movement a unit makes, its weapon included.
 * HOW: The model has a table of movements. Those of the weapon come 52 places after those of the body for a member of
 *      the party and 16 places after them for an enemy.
 * Entry: the unit, the table of movements, the address its entries count from. Exit: nothing; the unit remembers
 *      whether the movement still runs.
 */
void ActorMovementStep(s16 unit, s32 *movements, s32 model)
{
    battleModels[unit].scriptActive = StepActorAnimation(unit, battleModels[unit].partCount,
                                                  model + movements[battleModels[unit].animation]);
    if (unit < FIRST_ENEMY) {
        if (battleModels[unit].modelFlags & MODEL_HAS_WEAPON) {
            StepWeaponAnimation(unit, actor_weapons[unit].partCount,
                          model + movements[battleModels[unit].animation + MEMBER_WEAPON_MOVES]);
        }
    } else {
        if (battleModels[unit].modelFlags & MODEL_HAS_WEAPON) {
            StepWeaponAnimation(unit, actor_weapons[unit].partCount,
                          model + movements[battleModels[unit].animation + ENEMY_WEAPON_MOVES]);
        }
    }
}

/*
 * @routine battle 800CD558 ReadScriptWord
 * WHAT IT DOES: Reads a value of two bytes from a unit's script.
 * HOW: The low byte comes first. The unit's place in the script moves on by two.
 * Entry: the unit, its script. Exit: the value.
 */
s16 ReadScriptWord(s16 unit, u8 *script)
{
    s32 low;

    low = script[battleModels[unit].scriptPlace++];
    return (script[battleModels[unit].scriptPlace++] << 8) + low;
}

/*
 * @routine battle 800CD5E4 PlaceActorBeforeTarget
 * WHAT IT DOES: Puts a unit in front of its target at once, facing it.
 * HOW: It stands on the line the target looks along, as far away as the distance and the target's own radius, each by
 *      the scale of its unit.
 * Entry: the unit, the target, the distance, the height. Exit: nothing.
 */
void PlaceActorBeforeTarget(u8 unit, u8 target, s16 distance, s16 height)
{
    WORK_A = 0x800 - battleModels[target].homeFacing;
    WORK_B = (distance * battleModels[unit].scale >> 12)
             + (battleModels[target].bodyRadius * battleModels[target].scale >> 12);
    battleModels[unit].root.place.vx = battleModels[target].root.place.vx - (rsin(WORK_A) * WORK_B >> 12);
    battleModels[unit].root.place.vz = battleModels[target].root.place.vz + (rcos(WORK_A) * WORK_B >> 12);
    battleModels[unit].root.place.vy = height;
    battleModels[unit].root.turn.vy = WORK_A;
}

/*
 * @routine battle 800CD798 ReturnActorToStartPlace
 * WHAT IT DOES: Puts a unit back at once to where it stood when the battle began.
 * HOW: Copies the place kept for it.
 * Entry: the unit. Exit: nothing.
 */
void ReturnActorToStartPlace(u8 unit)
{
    battleModels[unit].root.place.vx = actorStartPlaces[unit].x;
    battleModels[unit].root.place.vy = actorStartPlaces[unit].y;
    battleModels[unit].root.place.vz = actorStartPlaces[unit].z;
}

/*
 * @routine battle 800CD82C HoldCameraScriptsTask
 * WHAT IT DOES: A task that sets camera_scripts_halted and ends.
 * HOW: The scripts of the camera look at that byte.
 * Entry: nothing. Exit: nothing. The list of draw tasks calls it.
 */
void HoldCameraScriptsTask(void)
{
    camera_scripts_halted = 1;
    drawTasks[currentDrawTask].state = -1;
}

/*
 * @routine battle 800CD860 StartActorMoveToTarget
 * WHAT IT DOES: Sends a unit on its way to a place in front of what it attacks.
 * HOW: With one target the unit stops in front of it, as far away as the distance and the target's radius. With
 *      several, the turn, the radius and the scale are the averages of all of them. The way is cut into equal steps.
 *      A unit that aims at itself does not move. The start and end height and the two lengths of time come from fast
 *      RAM, where the script put them.
 * Entry: the unit, its script, which is not used, the distance, the task that shall move it, the number of
 *        pictures, the place to go to. Exit: nothing.
 */
void StartActorMoveToTarget(s16 unit, u8 *script, s16 distance, Task move, s16 frames, SVECTOR *place)
{
    s16 turn;
    s16 length;
    s32 turns;
    u8 count;
    s16 scales;
    s16 radii;
    s32 i;
    s16 x;
    s16 z;

    if (!severalTargets) {
        turn = 0x800 - actorLooks[attackedActor].restTurn;
        length = (distance * battleModels[unit].scale >> 12)
                 + (battleModels[attackedActor].bodyRadius * battleModels[attackedActor].scale >> 12);
    } else {
        turns = 0;
        count = 0;
        scales = 0;
        radii = 0;
        for (i = 0; i < 10; i++) {
            if (actionTargets & 1 << i) {
                turns += battleModels[i].homeFacing;
                radii += battleModels[i].bodyRadius;
                scales += battleModels[i].scale;
                count++;
            }
        }
        turns /= count;
        radii /= count;
        scales /= count;
        turn = 0x800 - turns;
        length = (distance * battleModels[unit].scale >> 12) + (radii * scales >> 12);
    }
    x = place->vx - (rsin(turn) * length >> 12);
    z = place->vz + (rcos(turn) * length >> 12);
    count = StartActorTask(move);
    actorTasks[count].otherActor = attackedActor;
    actorTasks[count].actor = unit;
    if (attackedActor == unit) {
        actorTasks[count].stepX = 0;
        actorTasks[count].stepZ = 0;
    } else {
        actorTasks[count].stepX = (x - battleModels[unit].root.place.vx) / frames;
        actorTasks[count].stepZ = (z - battleModels[unit].root.place.vz) / frames;
    }
    actorTasks[count].framesLeft = frames;
    actorTasks[count].fromY = WORK_A;
    actorTasks[count].toY = WORK_B;
    actorTasks[count].heightFrames = WORK_C;
    actorTasks[count].moveFrames = WORK_D;
    actorTasks[count].delay = actorMoveDelay;
}

/*
 * @routine battle 800CDD44 RestartActorScript
 * WHAT IT DOES: Starts a unit's script from its first byte.
 * HOW: Marks it as running and takes a wait away.
 * Entry: the unit. Exit: nothing.
 */
void RestartActorScript(s16 unit)
{
    battleModels[unit].scriptActive = 1;
    battleModels[unit].scriptPlace = 0;
    battleModels[unit].scriptWait = 0;
}

/*
 * @routine battle 800CDDA4 UpdateScriptGaugeHold
 * WHAT IT DOES: Holds the gauges of the party while a script asks for it.
 * HOW: Copies script_switches to the lowest bit of battleMessageFlags, which the gauges look at.
 * Entry: nothing. Exit: nothing.
 */
void UpdateScriptGaugeHold(void)
{
    if (script_switches) {
        battleMessageFlags |= 1;
    } else {
        battleMessageFlags &= ~1;
    }
}

/*
 * @routine battle 800CDDE8 StartCommandAuraTask
 * WHAT IT DOES: A task that starts the glow around the one who gives a command, with its sound.
 * HOW: Does so at once and ends.
 * Entry: nothing; the task holds the sound and the kind of glow. Exit: nothing. The list of draw tasks calls it.
 */
void StartCommandAuraTask(void)
{
    PlayBattleSoundAtActor(drawTasks[currentDrawTask].framesLeft, actingActor, 0);
    StartLimitAura(actingActor, drawTasks[currentDrawTask].frame);
    drawTasks[currentDrawTask].state = -1;
}
