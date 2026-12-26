#include "game.h"

/* WHAT IT DOES: Loads the sprite for the spell Fire.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the sprite with its first picture and for a second picture from the folder
 *      MAGIC/FIRE with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the effect is loaded. */
/* @implements 0x005B9780 ff7 LoadFireEffect */
void LoadFireEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !fireSet) {
        myDrawingCount = 2;
        drawings = fireFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("MAGIC/FIRE", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&fireSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Fire on the targets.
 * HOW: Loads the sprite if needed, starts the effect on all targets on the same frame and plays
 *      one sound at the middle of the action's targets.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005B9810 ff7 StartFireEffect */
void StartFireEffect(int targets, int user)
{
    LoadFireEffect();
    ForEachTarget(targets, user, 0, (int)StartFireOnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(actionTargets), 9);
}

/* WHAT IT DOES: Starts Fire on one actor.
 * HOW: Keeps the actor and its body radius below 0, by which the flames are brought nearer to
 *      the camera.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x005B984E ff7 StartFireOnTarget */
void StartFireOnTarget(int target)
{
    ShownEffectTask *effect;

    effect = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunFire)];
    effect->x = target;
    effect->y = 0;
    effect->valueB = -battleActorStates[target].bodyRadius;
}

/* WHAT IT DOES: Sets three body parts of an actor on fire and shows the hit of the spell Fire.
 * HOW: The hit shows on frame 0. On frames 0, 2 and 4 a flame starts at a body part that lies 1
 *      to 16 numbers after the last one, going round at the number of parts. Then the task
 *      ends. It halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B989E ff7 RunFire */
void RunFire(void)
{
    ShownEffectTask *flame;
    int notUsed[2];
    ShownEffectTask *effect;
    int unused[3];

    effect = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!effect->frame) {
            ShowTargetHit(effect->x);
        }
        if (!(effect->frame & 1)) {
            flame = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawFireFlame)];
            effect->y = (effect->y + (rand() & 0xf) + 1) % battleActorStates[effect->x].partCount;
            GetActorBonePosition(effect->x, effect->y, (PointWork *)((int)flame + 8));
            flame->valueB = effect->valueB;
        }
        effect->frame++;
        if (effect->frame >= 5) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one flame of the spell Fire.
 * HOW: A sprite of 14 frames that faces the camera. Its two pictures are put into the animation
 *      each time. The frame stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B9996 ff7 DrawFireFlame */
void DrawFireFlame(void)
{
    ShownEffectTask *flame;

    flame = (ShownEffectTask *)&effectTasks[currentEffectTask];
    fireFlameAnimation = GetSecondOfSet(0, fireSet);
    fireFlameTexture = GetSpriteOfSet(0, fireSet);
    if (fireFlameAnimation) {
        fireFlameAnimation->cornerStore = (PictureCorner *)GetSpriteOfSet(0, fireSet);
        *(int *)((char *)fireFlameAnimation + 36) = (int)GetSpriteOfSet(1, fireSet);
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)flame + 8), 0x1000, flame->valueB);
    fireFlameFrame = flame->frame;
    firePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&fireFlameAnimation, battleOrderingTable + 112, 12, firePacketPointer);
    if (!battlePaused) {
        flame->frame++;
        if (flame->frame >= 14) {
            flame->state = 0xffff;
        }
    }
}
