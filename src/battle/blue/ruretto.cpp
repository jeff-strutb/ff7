#include "game.h"

/* A point on the screen. The effects copy it as one record. */
#pragma pack(push, 1)
struct ScreenXY {
    s16 x;
    s16 y;
};
#pragma pack(pop)

/* WHAT IT DOES: Loads the drawings of the enemy skill Roulette, unless they are loaded already.
 * HOW: Does nothing while the battle has no resources. Fills in a request with the folder
 *      blue/ruretto and asks for 2 drawings; rouletteDrawings remembers the set.
 * Entry: nothing.
 * Exit: nothing; rouletteDrawings holds the set. */
/* @implements 0x00565E30 ff7 LoadRouletteDrawings */
void LoadRouletteDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int pool;
    int requestWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !rouletteDrawings) {
        fileCount = 2;
        theFileList = rouletteFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("blue/ruretto", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&rouletteDrawings, (void *)pool);
    }
}

/* WHAT IT DOES: Starts the effect of the enemy skill Death Sentence.
 * HOW: Notes that there is no roulette, loads the drawings and starts the tasks.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: 0. */
/* @implements 0x00565EC0 ff7 StartDeathSentenceEffect */
int StartDeathSentenceEffect(int targets, int attacker)
{
    isRoulette = 0;
    LoadRouletteDrawings();
    BeginRoulette(targets, attacker);
    return 0;
}

/* WHAT IT DOES: Starts the effect of the enemy skill Roulette.
 * HOW: Notes that there is a roulette, loads the drawings and starts the tasks.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: 0. */
/* @implements 0x00565EE6 ff7 StartRouletteEffect */
int StartRouletteEffect(int targets, int attacker)
{
    isRoulette = 1;
    LoadRouletteDrawings();
    BeginRoulette(targets, attacker);
    return 0;
}

/* WHAT IT DOES: Takes the target of Death Sentence or Roulette and starts the first task.
 * HOW: The first actor of the mask is the target.
 * Entry: the mask of the targets and the actor that uses the skill, which is not used.
 * Exit: nothing; rouletteTarget is set. */
/* @implements 0x00565F0C ff7 BeginRoulette */
void BeginRoulette(int targets, int attacker)
{
    int count;
    int slot;

    rouletteTargets = targets;
    slot = 0;
    for (count = 0; slot < 10; slot++) {
        if (targets & 1 << slot) {
            count++;
            if (count == 1) {
                rouletteTarget = slot;
            }
        }
    }
    StartEffectTask((int)SetUpRoulette);
}

/* WHAT IT DOES: Sets up the marker of the roulette, or the creature of Death Sentence at once.
 * HOW: Ends itself at once. For the roulette it lists all actors that can be aimed at and are
 *      not dead, and begins at a random one of them.
 * Entry: isRoulette and rouletteTarget.
 * Exit: nothing; the running task is started. */
/* @implements 0x00565F77 ff7 SetUpRoulette */
void SetUpRoulette(void)
{
    EffectTask *running;
    int candidates;
    int found;
    int slot;

    running = &effectTasks[currentEffectTask];
    running->state = 0xffff;
    if (isRoulette) {
        running = &effectTasks[StartEffectTask((int)RunRouletteMarker)];
        GetActorBonePosition(rouletteTarget, battleActorStates[rouletteTarget].attachPart10, (PointWork *)((int)running + 4));
        running->stepX = battleActorStates[rouletteTarget].turnY;
        candidates = targetableActors & ~deadActors;
        rouletteCandidates = candidates;
        slot = 0;
        for (found = 0; slot < 10; slot++) {
            if (candidates & 1 << slot) {
                rouletteActors[found] = slot;
                found++;
            }
        }
        rouletteActorCount = found;
        rouletteMarkerPlace = rand() % found;
        rouletteStepCount = 0;
        rouletteWait = rouletteWaits[rouletteStepCount];
        rouletteStopTimer = 0;
    } else {
        running = &effectTasks[StartEffectTask((int)RunDeathSentence)];
        GetActorBonePosition(rouletteTarget, battleActorStates[rouletteTarget].attachPart10, (PointWork *)((int)running + 4));
        running->stepX = battleActorStates[rouletteTarget].turnY;
    }
}

/* WHAT IT DOES: Shows the creature above the target of Death Sentence or Roulette and then the
 *      hit.
 * HOW: Message 1 shows the creature at frame 1, message 2 lets it fade at frame 32. The sound
 *      comes at frame 17, the hit at 36, and the task ends at 50.
 * Entry: the running task, with the head of the target and the way it looks.
 * Exit: nothing. */
/* @implements 0x00566110 ff7 RunDeathSentence */
void RunDeathSentence(void)
{
    EffectTask *task;
    ImpactRecord *message;

    task = &effectTasks[currentEffectTask];
    if (task->frame == 1) {
        message = NewEffectMessage(1);
        *(Block8 *)((char *)message + 4) = *(Block8 *)((char *)task + 4);
        message->angle = task->stepX;
    } else if (task->frame == 17) {
        PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 420);
    } else if (task->frame == 32) {
        NewEffectMessage(2);
    }
    if (task->frame >= 50) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (task->frame == 36) {
            ShowTargetHit(rouletteTarget);
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Moves the marker of the roulette from target to target and draws it.
 * HOW: The marker steps through the list rouletteActors with waits that are read from
 *      rouletteWaits, until after 48 steps it stops on the chosen target. Each step plays a
 *      sound. The four corners of the quad start as one projected point and are then moved
 *      apart; the marker stands left of the party and right of the enemies. The quad is drawn
 *      twice, the second time with other texture places. After the stop the next task is
 *      started at 10 and the slot is freed at 45.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x005661F7 ff7 RunRouletteMarker */
void RunRouletteMarker(void)
{
    EffectTask *task;
    EffectTask *creatureTask;
    int unused[2];
    ScreenSpriteRequest *work;
    int slot;
    PsxShadedQuad *quad;

    task = &effectTasks[currentEffectTask];
    work = (ScreenSpriteRequest *)GetScratchpad(0);
    if (!rouletteStopTimer && !battlePaused) {
        rouletteWait--;
        if (rouletteWait <= 0) {
            rouletteMarkerPlace++;
            if (rouletteMarkerPlace >= rouletteActorCount) {
                rouletteMarkerPlace = 0;
            }
            rouletteStepCount++;
            if (rouletteStepCount >= 48) {
                if (rouletteTarget == rouletteActors[rouletteMarkerPlace]) {
                    rouletteStopTimer++;
                }
                rouletteWait = rouletteLastWait;
            } else {
                rouletteWait = rouletteWaits[rouletteStepCount];
            }
            slot = rouletteActors[rouletteMarkerPlace];
            GetActorBonePosition(slot, battleActorStates[slot].centerPart, (PointWork *)((int)work + 48));
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)work + 48)), 483);
        }
    }
    slot = rouletteActors[rouletteMarkerPlace];
    GetActorBonePosition(slot, battleActorStates[slot].centerPart, (PointWork *)((int)work + 48));
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    PsxRotTransPersKeepDepth((EffectScratchVector *)((int)work + 48), (ScratchCorners *)((int)work + 174), (EffectScratchWork *)((int)work + 4), (int *)((int)work + 12));
    *(ScreenXY *)&work->screenCorner3 = *(ScreenXY *)&work->screenCorner0;
    *(ScreenXY *)&work->screenCorner2 = *(ScreenXY *)&work->screenCorner3;
    *(ScreenXY *)&work->screenCorner1 = *(ScreenXY *)&work->screenCorner2;
    SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(0, rouletteDrawings));
    quad = GetPrimitiveBuffer();
    if (slot < 4) {
        *(s16 *)((char *)work + 174) += battlePixelScale * -24;
        *(s16 *)((char *)work + 182) += battlePixelScale * -24;
        quad->colour1 = 0x78480030;
        quad->colour2 = 0x4d0000;
        quad->colour3 = 0x2030;
        quad->uv3 = 0x2000;
    } else {
        *(s16 *)((char *)work + 178) += battlePixelScale * 24;
        *(s16 *)((char *)work + 186) += battlePixelScale * 24;
        quad->colour1 = 0x78480000;
        quad->colour2 = 0x4d0030;
        quad->colour3 = 0x2000;
        quad->uv3 = 0x2030;
    }
    *(s16 *)((char *)work + 184) += battlePixelScale * 16;
    *(s16 *)((char *)work + 188) += battlePixelScale * 16;
    quad->point0 = work->screenCorner0;
    quad->point1 = work->screenCorner1;
    quad->point2 = work->screenCorner2;
    quad->point3 = work->screenCorner3;
    quad->colour0 = 0x808080;
    quad->tag = quad->tag & 0xffffff | 0x9000000;
    *(u8 *)((char *)quad + 7) = 44;
    SetPrimitiveDepth(0.2f, 1.0f);
    DrawPsxPrimitive((PsxPacket *)quad);
    SetPrimitiveSprite(11, 0, (int)GetSpriteOfSet(1, rouletteDrawings));
    *(u8 *)((char *)quad + 21) = 33;
    *(u8 *)((char *)quad + 13) = 33;
    *(u8 *)((char *)quad + 37) = 64;
    *(u8 *)((char *)quad + 29) = 64;
    *(u8 *)((char *)quad + 7) = 46;
    SetPrimitiveDepth(0.2f, 1.0f);
    SetPrimitiveBlendMode(0);
    SetPrimitiveCornerAlphas(128, 128, 128, 128);
    DrawPsxPrimitive((PsxPacket *)quad);
    battlePacketPointer = (PsxTexturedPacket *)quad;
    if (rouletteStopTimer) {
        if (rouletteStopTimer == 10) {
            creatureTask = &effectTasks[StartEffectTask((int)RunDeathSentence)];
            *(Block8 *)((char *)creatureTask + 4) = *(Block8 *)((char *)task + 4);
            creatureTask->stepX = task->stepX;
        }
        if (rouletteStopTimer >= 45) {
            task->state = 0xffff;
        }
        rouletteStopTimer++;
    }
    if (battlePaused) {
        return;
    }
    task->frame++;
}
