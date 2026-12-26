#include "game.h"

/* WHAT IT DOES: Loads the picture for the item Echo Screen.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the one sprite of the folder ITEM/YAMABIKO with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the effect is loaded. */
/* @implements 0x00465AA0 ff7 LoadEchoScreenEffect */
void LoadEchoScreenEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !echoScreenSet) {
        myDrawingCount = 1;
        drawings = echoScreenFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("ITEM/YAMABIKO", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&echoScreenSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the item Echo Screen on the targets.
 * HOW: Loads the picture if needed and starts the effect.
 * Entry: the mask of the targets and the actor that uses the item.
 * Exit: nothing. */
/* @implements 0x00465B30 ff7 StartEchoScreenEffect */
void StartEchoScreenEffect(int targets, int user)
{
    LoadEchoScreenEffect();
    StartEchoScreenOnTargets(targets, user);
}

/* WHAT IT DOES: Starts the Echo Screen for each target.
 * HOW: All targets begin on the same frame.
 * Entry: the mask of the targets and the actor that uses the item.
 * Exit: nothing. */
/* @implements 0x00465B4A ff7 StartEchoScreenOnTargets */
void StartEchoScreenOnTargets(int targets, int user)
{
    ForEachTarget(targets, user, 0, (int)StartEchoScreenOnTarget);
}

/* WHAT IT DOES: Starts the Echo Screen on one actor and plays its sound.
 * HOW: Takes the place of the body part that effects are aimed at. The sparks spread over one
 *      and a half times the radius of the body, and are brought nearer to the camera by the
 *      radius.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x00465B66 ff7 StartEchoScreenOnTarget */
void StartEchoScreenOnTarget(int target)
{
    MovingEffectTask *effect;

    effect = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunEchoScreen)];
    effect->state = target;
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)effect + 4));
    effect->stepY = battleActorStates[target].bodyRadius * 0x1800 >> 12;
    effect->stepX = effect->stepY;
    effect->valueB = -battleActorStates[target].bodyRadius << 12 >> 12;
    PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)effect + 4)), 308);
}

/* WHAT IT DOES: Showers an actor with small sprites for 15 frames, then shows the result of the
 *      item.
 * HOW: Starts seven sprites a frame. Their places are random within the spread; the random
 *      angle goes through a sine, so that more of them lie near the middle. Each has a random
 *      size from two to nearly three. On frame 15 the target shows its hit and the task ends;
 *      it halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00465C23 ff7 RunEchoScreen */
void RunEchoScreen(void)
{
    MovingEffectTask *spark;
    int i;
    MovingEffectTask *effect;
    int spread;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (effect->frame < 15) {
            for (i = 0; i < 7; i++) {
                spark = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawEchoScreenSprite)];
                *(Block8 *)((char *)spark + 4) = *(Block8 *)((char *)effect + 4);
                spread = rand() & 0x7ff;
                spread = spread < 0x400 ? PsxSin(spread) - 0x1000 : 0x1000 - PsxSin(spread);
                spark->stepX = effect->stepX * spread >> 12;
                spread = rand() & 0x7ff;
                spread = spread < 0x400 ? PsxSin(spread) - 0x1000 : 0x1000 - PsxSin(spread);
                spark->stepY = effect->stepY * spread >> 12;
                spark->stepZ = rand() % 0x1000 + 0x2000;
                spark->valueB = effect->valueB;
            }
        } else {
            ShowTargetHit(effect->state);
            effect->state = 0xffff;
        }
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws one small sprite of the Echo Screen.
 * HOW: Sets a scaled picture that faces the camera at the actor and shifts it by its own place.
 *      The task ends after the last frame of the sprite; the frame stands still while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00465DC1 ff7 DrawEchoScreenSprite */
void DrawEchoScreenSprite(void)
{
    PsxTurnMatrix *matrix;
    MovingEffectTask *spark;

    spark = (MovingEffectTask *)&effectTasks[currentEffectTask];
    echoScreenAnimation = GetSecondOfSet(0, echoScreenSet);
    echoScreenTexture = GetSpriteOfSet(0, echoScreenSet);
    matrix = PlaceScaledBillboard((EffectScratchVector *)((int)spark + 4), spark->stepZ, spark->valueB);
    matrix->transX += spark->stepX;
    matrix->transY += spark->stepY;
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    echoScreenFrame = spark->frame;
    echoScreenPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&echoScreenAnimation, battleOrderingTable + 112, 12, echoScreenPacketPointer);
    if (!battlePaused && echoScreenAnimation) {
        spark->frame++;
        if (spark->frame >= echoScreenAnimation->kind->frameCount) {
            spark->state = 0xffff;
        }
    }
}
