#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of Bloodfest into the battle's drawings, unless
 *      they are there already.
 * HOW: Fills a load request with the attack's own folder and hands it over with the table of
 *      file names and the place that keeps the finished set. Does nothing while the battle has
 *      no resources. Loads the sounds of the attack too.
 * Entry: none; reads the battle's resources.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x004AE1B0 ff7 LoadBloodfestDrawings */
void LoadBloodfestDrawings(void)
{
    int setSize;
    int pathText[50];
    int owner;
    int requestRoom[3];
    TextureSetOptions *request;
    void *fileTable;

    if (battleResources && !bloodfestDrawings) {
        setSize = 1;
        fileTable = bloodfestFiles;
        owner = battleResources->drawingPool;
        request = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(request);
        request->keepKind = 0;
        request->folder = MakeBattleDataPath("LIMIT2/MATSURI", pathText);
        LoadDrawingSet((void *)setSize, fileTable, request, (int *)&bloodfestDrawings, (void *)owner);
        LoadSoundSets(bloodfestSounds);
    }
}

/* WHAT IT DOES: Starts the effect of Bloodfest, the limit break of 10 quick blows at chance
 *      targets.
 * HOW: Loads the drawings, clears the two places, the number of the blow and its count of
 *      frames, then starts the task.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: 0. */
/* @implements 0x004AE251 ff7 StartBloodfest */
int StartBloodfest(int targetMask, int actor)
{
    LoadBloodfestDrawings();
    bloodfestActorZ = 0;
    bloodfestActorY = bloodfestActorZ;
    bloodfestActorX = bloodfestActorY;
    bloodfestPointZ = bloodfestActorX;
    bloodfestPointY = bloodfestPointZ;
    bloodfestPointX = bloodfestPointY;
    bloodfestHitDelay = 0;
    bloodfestBlow = bloodfestHitDelay;
    StartBloodfestTask(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts the task that runs Bloodfest and turns the stage dark red.
 * HOW: The stage fades in 10 frames.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x004AE2CF ff7 StartBloodfestTask */
void StartBloodfestTask(int targetMask, int actor)
{
    EffectTask *task;

    bloodfestTargets = targetMask;
    GetTargetsCentre(targetMask, (PointWork *)bloodfestCentre);
    task = &effectTasks[StartEffectTask((int)RunBloodfest)];
    task->otherActor = actor;
    stageColourGreen = 0;
    stageColourBlue = stageColourGreen;
    stageColourRed = 64;
    FadeStageBrightness(0x1000, 10);
}

/* WHAT IT DOES: Task that runs the 10 blows of Bloodfest.
 * HOW: A table gives the frame of each blow. The attacker is put at a chance point round the
 *      target of that blow, 1500 beyond the edge of its body, turned to it, and its weapon gets
 *      a green trail. When the frames to the hit have run out, the target shows the hit with a
 *      burst of blood and the sound. At frame 130 the stage gets its light back, the sounds are
 *      freed and the task ends.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004AE342 ff7 RunBloodfest */
void RunBloodfest(void)
{
    int burst;
    int unusedWord;
    ImpactRecord *impact;
    int notUsed;
    s16 oneDistance;
    EffectTask *effect;
    s16 side;

    effect = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (bloodfestBlow < 10 && effect->frame == bloodfestStartFrames[bloodfestBlow]) {
            bloodfestActor = effect->otherActor;
            bloodfestTarget = effectTargetList[bloodfestBlow];
            bloodfestPointX = battleActorStates[bloodfestTarget].x;
            bloodfestPointY = battleActorStates[bloodfestTarget].y;
            bloodfestPointZ = battleActorStates[bloodfestTarget].z;
            side = rand() % 0x1000;
            oneDistance = battleActorStates[bloodfestTarget].bodyRadius + 0x5dc;
            bloodfestPointX += PsxSin(side) * oneDistance >> 12;
            bloodfestActorX = bloodfestPointX;
            bloodfestActorY = 0;
            bloodfestPointZ += PsxCos(side) * oneDistance >> 12;
            bloodfestActorZ = bloodfestPointZ;
            battleActorStates[effect->otherActor].x = bloodfestActorX;
            battleActorStates[effect->otherActor].y = bloodfestActorY;
            battleActorStates[effect->otherActor].z = bloodfestActorZ;
            battleActorStates[effect->otherActor].turnX = 0;
            battleActorStates[effect->otherActor].turnY = side;
            battleActorStates[effect->otherActor].turnZ = 0;
            bloodfestHitDelay = bloodfestHitFrames[bloodfestBlow] - bloodfestStartFrames[bloodfestBlow];
            StartWeaponTrail(bloodfestActor, battleActorStates[bloodfestActor].attachPart6, 200, 0x208020, 4, bloodfestNextFrames[bloodfestBlow] - bloodfestStartFrames[bloodfestBlow]);
        }
        if (bloodfestHitDelay > 0) {
            bloodfestHitDelay--;
            if (!bloodfestHitDelay) {
                impact = NewEffectMessage(10);
                impact->target = bloodfestTarget;
                impact->angle = bloodfestBlow;
                burst = StartEffectTask((int)UpdateBloodfestBurst) * 32 + (int)&effectTasks[0].state;
                GetActorBonePosition(bloodfestTarget, battleActorStates[bloodfestTarget].centerPart, (PointWork *)(burst + 4));
                PlaySoundSet(GetSoundPan((EffectScratchVector *)&bloodfestActorX), 0);
                bloodfestBlow++;
            }
        }
        effect->frame++;
        if (effect->frame == 130) {
            FadeStageBrightness(0, 10);
            effect->state = 0xffff;
            UnloadSoundEffect(345, 15);
            UnloadSoundEffect(322, 15);
        }
    }
}

/* WHAT IT DOES: Task of the burst of blood at a hit of Bloodfest.
 * HOW: Shows the pictures of the animation once from start to end, twice as large.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004AE6DE ff7 UpdateBloodfestBurst */
void UpdateBloodfestBurst(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    bloodfestBurstSprite = GetSecondOfSet(0, bloodfestDrawings);
    bloodfestBurstTexture = GetSpriteOfSet(0, bloodfestDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    bloodfestBurstFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&bloodfestBurstSprite, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && bloodfestBurstSprite) {
        task->frame++;
        if (task->frame >= bloodfestBurstSprite->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}
