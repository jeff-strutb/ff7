#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of Greased Lightning into the battle's drawings,
 *      unless they are there already.
 * HOW: Fills a load request with the attack's own folder and hands it over with the table of
 *      file names and the place that keeps the finished set. Does nothing while the battle has
 *      no resources.
 * Entry: none; reads the battle's resources.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x004AE7B0 ff7 LoadGreasedLightningDrawings */
void LoadGreasedLightningDrawings(void)
{
    int setSize;
    int pathText[50];
    int owner;
    int requestRoom[3];
    TextureSetOptions *request;
    void *fileTable;

    if (battleResources && !greasedLightningDrawings) {
        setSize = 1;
        fileTable = greasedLightningFiles;
        owner = battleResources->drawingPool;
        request = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(request);
        request->keepKind = 0;
        request->folder = MakeBattleDataPath("LIMIT2/JINRAI", pathText);
        LoadDrawingSet((void *)setSize, fileTable, request, (int *)&greasedLightningDrawings, (void *)owner);
    }
}

/* WHAT IT DOES: Starts the effect of Greased Lightning, the limit break of one very quick blow.
 * HOW: Loads the drawings, then starts the effect for the targets.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: 0. */
/* @implements 0x004AE840 ff7 StartGreasedLightning */
int StartGreasedLightning(int targetMask, int actor)
{
    LoadGreasedLightningDrawings();
    StartGreasedLightningTargets(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts Greased Lightning for every target.
 * HOW: One target after the other, with a pause of 4.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x004AE85C ff7 StartGreasedLightningTargets */
void StartGreasedLightningTargets(int targetMask, int actor)
{
    ForEachTarget(targetMask, actor, 4, (int)StartGreasedLightningOnTarget);
}

/* WHAT IT DOES: Starts the task of Greased Lightning for one target.
 * HOW: The task keeps the places of the attacker and of the target as they are now.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x004AE878 ff7 StartGreasedLightningOnTarget */
void StartGreasedLightningOnTarget(int victim, int actor)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunGreasedLightning)];
    GetActorBonePosition(actor, battleActorStates[actor].centerPart, (PointWork *)((int)task + 4));
    GetActorBonePosition(victim, battleActorStates[victim].centerPart, (PointWork *)((int)task + 12));
    task->target = victim;
    task->otherActor = actor;
}

/* WHAT IT DOES: Task that runs Greased Lightning on one target.
 * HOW: On frames 22 and 55 the picture of the cut plays at the target with its sound. Another
 *      sound comes on frame 30. The target shows the hit on frame 55; the task ends at 70.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004AE8F9 ff7 RunGreasedLightning */
void RunGreasedLightning(void)
{
    EffectTask *started;
    MovingEffectTask *effect;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (effect->frame == 22 || effect->frame == 55) {
            started = &effectTasks[StartEffectTask((int)UpdateGreasedLightningCut)];
            started->x = effect->stepX;
            started->y = effect->stepY;
            started->z = effect->stepZ;
            PlayBattleSoundAtActor(341, effect->otherActor, 0);
        }
        if (effect->frame == 30) {
            PlayBattleSoundAtActor(48, effect->otherActor, 0);
        }
        if (effect->frame == 55) {
            ShowTargetHit(effect->target);
        }
        effect->frame++;
        if (effect->frame == 70) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task of the picture of the cut of Greased Lightning.
 * HOW: Shows the pictures of the animation once from start to end, three times as large.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004AE9FC ff7 UpdateGreasedLightningCut */
void UpdateGreasedLightningCut(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    greasedLightningCutSprite = GetSecondOfSet(0, greasedLightningDrawings);
    greasedLightningCutTexture = GetSpriteOfSet(0, greasedLightningDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x3000, 0);
    greasedLightningCutFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&greasedLightningCutSprite, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && greasedLightningCutSprite) {
        task->frame++;
        if (task->frame >= greasedLightningCutSprite->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}
