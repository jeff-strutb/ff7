/* The parts of a unit and of its weapon: joined as the model's skeleton says, and moved by an animation. */
#include "battle_effects.h"

#define PART WORK_A                     /* the part that is set up */
#define OWN_FORM 0x80000000             /* the part's model has a form of its own */

/* One bone of a skeleton. */
typedef struct {
    s16 parent;                         /* 0x0 */
    u16 length;                         /* 0x2 */
    s32 model;                          /* 0x4  counted from the skeleton's start; 0: none */
} Bone;

/* The bones follow the count of parts. */
#define BONES ((Bone *)skeleton)
/* The count comes before the bones, so a model's address is counted from 4 bytes before the first one. */
#define PART_MODEL(bones, offset) ((s32 *)((u8 *)(bones) + ((offset) - 4)))

extern s32 ReadAnimationFrame(Node *parts, s32 place, s32 frame, u8 *animation);

/*
 * @routine battle 800C76C8 SetupActorSkeleton
 * WHAT IT DOES: Sets up the parts of a unit from its model's skeleton.
 * HOW: Every part gets its model, hangs on its parent, and starts at the end of the parent's bone.
 * Entry: where the count of parts goes, the skeleton, the unit. Exit: nothing.
 */
void SetupActorSkeleton(s16 *partCount, s16 *skeleton, s16 unit)
{
    battleModels[unit].parts[0].place.vx = battleModels[unit].parts[0].place.vy = battleModels[unit].parts[0].place.vz = 0;
    *partCount = *skeleton + 1;
    skeleton += 2;
    for (PART = 0; PART < *partCount; PART++) {
        battleModels[unit].partFlags[PART] = 0;
        if (BONES[PART].model != 0) {
            if (BONES[PART].model < 0) {
                battleModels[unit].partFlags[PART] = 1;
                battleModels[unit].partModels[PART] = PART_MODEL(BONES, BONES[PART].model & ~OWN_FORM);
            } else {
                battleModels[unit].partModels[PART] = PART_MODEL(BONES, BONES[PART].model);
            }
        } else {
            battleModels[unit].partModels[PART] = 0;
        }
        if (PART != 0) {
            SetMatrixParent(&battleModels[unit].parts[BONES[PART].parent], &battleModels[unit].parts[PART]);
            battleModels[unit].parts[PART].place.vx = battleModels[unit].parts[PART].place.vy = 0;
            battleModels[unit].parts[PART].place.vz = BONES[BONES[PART].parent].length;
        }
    }
}

/*
 * @routine battle 800C7924 SetupWeaponSkeleton
 * WHAT IT DOES: Sets up the parts of a weapon from its model's skeleton.
 * HOW: As SetupActorSkeleton does for the unit.
 * Entry: where the count of parts goes, the skeleton, the unit. Exit: nothing.
 */
void SetupWeaponSkeleton(s16 *partCount, s16 *skeleton, s16 unit)
{
    actor_weapons[unit].parts[0].place.vx = actor_weapons[unit].parts[0].place.vy = actor_weapons[unit].parts[0].place.vz = 0;
    *partCount = *skeleton + 1;
    skeleton += 2;
    for (PART = 0; PART < *partCount; PART++) {
        actor_weapons[unit].partFlags[PART] = 0;
        if (BONES[PART].model != 0) {
            if (BONES[PART].model < 0) {
                actor_weapons[unit].partFlags[PART] = 1;
                actor_weapons[unit].models[PART] = PART_MODEL(BONES, BONES[PART].model & ~OWN_FORM);
            } else {
                actor_weapons[unit].models[PART] = PART_MODEL(BONES, BONES[PART].model);
            }
        } else {
            actor_weapons[unit].models[PART] = 0;
        }
        if (PART != 0) {
            SetMatrixParent(&actor_weapons[unit].parts[BONES[PART].parent], &actor_weapons[unit].parts[PART]);
            actor_weapons[unit].parts[PART].place.vx = actor_weapons[unit].parts[PART].place.vy = 0;
            actor_weapons[unit].parts[PART].place.vz = BONES[BONES[PART].parent].length;
        }
    }
}

/*
 * @routine battle 800C7B60 StepActorAnimation
 * WHAT IT DOES: Moves the parts of a unit by one picture of an animation.
 * HOW: Keeps how far the animation has been read.
 * Entry: the unit, the picture, the animation. Exit: 1 when the animation has ended.
 */
s32 StepActorAnimation(s16 unit, s16 frame, u8 *animation)
{
    s32 place;

    place = ReadAnimationFrame(battleModels[unit].parts, battleModels[unit].animationPlace, frame, animation);
    battleModels[unit].animationPlace = place;
    return place == 0;
}

/*
 * @routine battle 800C7BE8 StepWeaponAnimation
 * WHAT IT DOES: Moves the parts of a weapon by one picture of an animation.
 * HOW: As StepActorAnimation, without an answer.
 * Entry: the unit, the picture, the animation. Exit: nothing.
 */
void StepWeaponAnimation(s16 unit, s16 frame, u8 *animation)
{
    actor_weapons[unit].animationPlace =
        ReadAnimationFrame(actor_weapons[unit].parts, actor_weapons[unit].animationPlace, frame, animation);
}
