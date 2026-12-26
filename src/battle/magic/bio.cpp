#include "game.h"

/* WHAT IT DOES: Loads the two sprites of the spell Bio.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for two drawings of the folder MAGIC/BIO with keep kind 0.
 * Entry: nothing.
 * Exit: the set of Bio is loaded. */
/* @implements 0x005A6610 ff7 LoadBioEffect */
void LoadBioEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !bioSet) {
        myDrawingCount = 2;
        drawings = bioFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("MAGIC/BIO", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&bioSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Bio.
 * HOW: Loads the sprites if needed, starts all targets on the same frame and plays the sound
 *      from the side of the targets.
 * Entry: the mask of the targets and the actor that casts.
 * Exit: nothing. */
/* @implements 0x005A66A0 ff7 StartBioEffect */
void StartBioEffect(int targets, int caster)
{
    LoadBioEffect();
    ForEachTarget(targets, caster, 0, (int)StartBioOnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 63);
}

/* WHAT IT DOES: Starts the effect of Bio on one target.
 * HOW: The effect stands at the middle of the body.
 * Entry: the target and the actor that casts.
 * Exit: nothing. */
/* @implements 0x005A66DA ff7 StartBioOnTarget */
void StartBioOnTarget(int target, s16 caster)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunBioEffect)];
    task->x = target;
    task->y = caster;
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)task + 8));
}

/* WHAT IT DOES: Task that lets poison rise from the ground and bubbles burst around one target.
 * HOW: On frames 0, 4, 8 and 12 it starts a fume on the ground, up to 500 units to the side,
 *      which rises at 60 to 149 a frame. On the even frames 0 to 14 it starts a bubble up to
 *      400 units from the middle. Sizes are chosen by chance. On frame 15 the target is hit and
 *      the task ends. It stops while the battle is paused.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005A6737 ff7 RunBioEffect */
void RunBioEffect(void)
{
    MovingEffectTask *part;
    EffectTask *theTask;

    theTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (theTask->frame >= 0 && (theTask->frame < 15 && !(theTask->frame % 4))) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunBioFume)];
            part->z = theTask->z + rand() % 1000 + (-500);
            part->valueA = 0;
            part->stepX = theTask->stepX + rand() % 1000 + (-500);
            part->stepZ = rand() % 0x500 + 0x1000;
            part->valueB = rand() % 90 + 60;
        }
        if (theTask->frame >= 0 && (theTask->frame < 15 && !(theTask->frame % 2))) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunBioBubble)];
            part->z = theTask->z + rand() % 800 + (-400);
            part->valueA = theTask->valueA + rand() % 800 + (-400);
            part->stepX = theTask->stepX + rand() % 800 + (-400);
            part->stepZ = rand() % 0x900 + 0x700;
        }
        if (theTask->frame == 15) {
            ShowTargetHit(theTask->x);
        }
        if (theTask->frame == 15) {
            theTask->state = 0xffff;
        }
        theTask->frame++;
    }
}

/* WHAT IT DOES: Task of one fume of Bio that rises.
 * HOW: A sprite that faces the camera goes round through seven pictures. It has full brightness
 *      for 10 frames, then gets dark in 10 frames and ends.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005A6951 ff7 RunBioFume */
void RunBioFume(void)
{
    ShownEffectTask *task;
    int phaseFrame;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    bioFumeAnimation = GetSecondOfSet(0, bioSet);
    bioFumeTexture = GetSpriteOfSet(0, bioSet);
    phaseFrame = task->frame;
    if (phaseFrame < 10) {
        bioFumeColour = 0x2c808080;
    } else {
        phaseFrame -= 10;
        if (phaseFrame < 10) {
            bioFumeCode = 46;
            bioFumeBlue = phaseFrame * -128 / 10 + 128;
            bioFumeGreen = bioFumeBlue;
            *(u8 *)&bioFumeColour = bioFumeGreen;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    bioFumeFrame = task->frame % 7;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 8), task->stepZ, 0);
    bioPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&bioFumeAnimation, battleOrderingTable + 112, 12, bioPacketPointer);
    if (!battlePaused) {
        task->frame++;
        task->valueA -= task->valueB;
    }
}

/* WHAT IT DOES: Task of one bubble of Bio.
 * HOW: A sprite that faces the camera shows its six pictures once and ends.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005A6A8E ff7 RunBioBubble */
void RunBioBubble(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    bioBubbleAnimation = GetSecondOfSet(1, bioSet);
    bioBubbleTexture = GetSpriteOfSet(1, bioSet);
    bioBubbleFrame = task->frame;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 8), task->stepZ, 0);
    bioPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&bioBubbleAnimation, battleOrderingTable + 112, 12, bioPacketPointer);
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= 6) {
            task->state = 0xffff;
        }
    }
}
