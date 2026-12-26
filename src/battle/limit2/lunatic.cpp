#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of Lunatic High into the battle's drawings,
 *      unless they are there already.
 * HOW: Fills a load request with the attack's own folder and hands it over with the table of
 *      file names and the place that keeps the finished set. Does nothing while the battle has
 *      no resources.
 * Entry: none; reads the battle's resources.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x004C8170 ff7 LoadLunaticHighDrawings */
void LoadLunaticHighDrawings(void)
{
    int setSize;
    int pathText[50];
    int owner;
    int requestRoom[3];
    TextureSetOptions *request;
    void *fileTable;

    if (battleResources && !lunaticHighDrawings) {
        setSize = 3;
        fileTable = lunaticHighFiles;
        owner = battleResources->drawingPool;
        request = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(request);
        request->keepKind = 0;
        request->folder = MakeBattleDataPath("limit2/lunatic", pathText);
        LoadDrawingSet((void *)setSize, fileTable, request, (int *)&lunaticHighDrawings, (void *)owner);
    }
}

/* WHAT IT DOES: Starts the effect of Lunatic High, the limit break that speeds the whole party
 *      up.
 * HOW: Loads the drawings, then starts the tasks.
 * Entry: the mask of the targets and the actor that uses it.
 * Exit: 0. */
/* @implements 0x004C8200 ff7 StartLunaticHigh */
int StartLunaticHigh(int targetMask, int actor)
{
    LoadLunaticHighDrawings();
    StartLunaticHighTasks(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts the tasks of Lunatic High and notes the actor and the targets.
 * HOW: One task changes the packet buffer of the effects each frame. The lowest actor in the
 *      mask is noted too, though nothing here uses it.
 * Entry: the mask of the targets and the actor that uses it.
 * Exit: nothing. */
/* @implements 0x004C821C ff7 StartLunaticHighTasks */
void StartLunaticHighTasks(int targetMask, int actor)
{
    int found;
    int slot;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    lunaticHighTargets = targetMask;
    slot = 0;
    for (found = 0; slot < 10; slot++) {
        if (targetMask & 1 << slot) {
            found++;
            if (found == 1) {
                lunaticHighFirstTarget = slot;
            }
        }
    }
    lunaticHighActor = actor;
    StartEffectTask((int)RunLunaticHigh);
}

/* WHAT IT DOES: Task that runs Lunatic High on all targets at once.
 * HOW: On its first frame each target gets its own task at its feet, sized by its body. The
 *      stage goes dark yellow over 8 frames and back from frame 32. The targets show the effect
 *      on frame 35. The task ends at frame 40 and starts sound 0 on the voices of the effect.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004C82AD ff7 RunLunaticHigh */
void RunLunaticHigh(void)
{
    EffectTask *task;
    MovingEffectTask *started;
    int slot;
    s16 fadeLevel;

    if (battlePaused) {
    } else {
        task = &effectTasks[currentEffectTask];
        if (!task->frame) {
            for (slot = 0; slot < 10; slot++) {
                if (lunaticHighTargets & 1 << slot) {
                    started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunLunaticHighAura)];
                    GetActorBonePosition(slot, battleActorStates[slot].centerPart, (PointWork *)((int)started + 4));
                    started->y = 0;
                    started->stepX = battleActorStates[slot].bodyRadius + 300;
                    started->valueC = slot;
                }
            }
            PlayEffectSound(32, GetTargetsSoundPan(lunaticHighTargets), 386);
        }
        if (task->frame < 8) {
            stageColourRed = 72;
            stageColourGreen = 64;
            stageColourBlue = 0;
            fadeLevel = task->frame * 256;
        } else if (task->frame >= 32) {
            fadeLevel = 0x800 - (task->frame - 32) * 256;
        } else {
            fadeLevel = 0x800;
        }
        if (task->frame == 35) {
            for (slot = 0; slot < 10; slot++) {
                if (lunaticHighTargets & 1 << slot) {
                    ShowTargetHit(slot);
                }
            }
        }
        if (task->frame >= 40) {
            fadeLevel = 0;
            stageColourGreen = fadeLevel;
            stageColourRed = stageColourGreen;
            task->state = 0xffff;
            PlayEffectSound(32, GetTargetsSoundPan(lunaticHighTargets), 0);
        }
        stageFadeLevel = fadeLevel;
        task->frame++;
    }
}

/* WHAT IT DOES: Task that runs Lunatic High on one target.
 * HOW: On frame 1 it starts the wide and the narrow column of light and the dust, scaled to the
 *      radius it was given, and marks all 100 puffs of this target as free. It ends at frame
 *      40.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004C84BA ff7 RunLunaticHighAura */
void RunLunaticHighAura(void)
{
    int ownUnused;
    MovingEffectTask *aura;
    MovingEffectTask *child;
    int notUsed[5];
    int i;
    int unused;

    if (battlePaused) {
    } else {
        aura = (MovingEffectTask *)&effectTasks[currentEffectTask];
        if (aura->frame == 1) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateLunaticHighOuterLight)];
            *(Block8 *)((char *)child + 4) = *(Block8 *)((char *)aura + 4);
            child->stepX = (aura->stepX << 12) * 2 / 750;
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateLunaticHighInnerLight)];
            *(Block8 *)((char *)child + 4) = *(Block8 *)((char *)aura + 4);
            child->stepX = (aura->stepX << 12) * 2 / 350;
        }
        if (aura->frame == 1) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateLunaticHighDust)];
            *(Block8 *)((char *)child + 4) = *(Block8 *)((char *)aura + 4);
            child->stepX = aura->stepX;
            child->valueC = aura->valueC;
            for (i = 0; i < 100; i++) {
                *(s16 *)((char *)lunaticHighPuffs + aura->valueC * 2400 + i * 24) = 0;
            }
        }
        if (aura->frame >= 40) {
            aura->state = 0xffff;
        }
        aura->frame++;
    }
}

/* WHAT IT DOES: Task of the dust that is blown outwards round a target of Lunatic High.
 * HOW: There are 100 places for puffs for each actor. For 19 frames five new puffs a frame
 *      start on a circle round the target, drift outwards ever more slowly and rise; each shows
 *      16 pictures. The task ends at frame 35.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004C863F ff7 UpdateLunaticHighDust */
void UpdateLunaticHighDust(void)
{
    MovingEffectTask *task;
    int oneDistance;
    int curAngle;
    int baseSize;
    int ownFreePlace;
    int spare;
    LunaticHighPuff *puffs;
    int thisIndex;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    puffs = (LunaticHighPuff *)(task->valueC * 0x960 + (int)&lunaticHighPuffs[0].used);
    lunaticHighDustSprite = GetSecondOfSet(0, lunaticHighDrawings);
    lunaticHighDustTexture = GetSpriteOfSet(0, lunaticHighDrawings);
    for (thisIndex = 0; thisIndex < 100; thisIndex++) {
        if (puffs[thisIndex].used) {
            lunaticHighDustFrame = puffs[thisIndex].age;
            PlaceScaledBillboard((EffectScratchVector *)((int)puffs + thisIndex * 24 + 4), puffs[thisIndex].size, -(puffs[thisIndex].size >> 3));
            effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&lunaticHighDustSprite, battleOrderingTable + 112, 12, effectPacketPointer);
            if (!battlePaused) {
                puffs[thisIndex].x += puffs[thisIndex].speedX;
                puffs[thisIndex].y += puffs[thisIndex].speedY;
                puffs[thisIndex].z += puffs[thisIndex].speedZ;
                puffs[thisIndex].speedX -= puffs[thisIndex].speedX >> 3;
                puffs[thisIndex].speedZ -= puffs[thisIndex].speedZ >> 3;
                if (puffs[thisIndex].age >= 15) {
                    puffs[thisIndex].used = 0;
                }
                puffs[thisIndex].age++;
            }
        }
    }
    if (battlePaused) {
        return;
    }
    if (task->frame >= 35) {
        task->state = 0xffff;
    }
    if (task->frame < 19) {
        baseSize = 0xdc0;
        for (thisIndex = 0; thisIndex < 5; thisIndex++) {
            for (ownFreePlace = 0; ownFreePlace < 100 && puffs[ownFreePlace].used; ownFreePlace++) {
            }
            if (ownFreePlace >= 100) {
                break;
            }
            puffs[ownFreePlace].used = 1;
            puffs[ownFreePlace].age = 0;
            curAngle = rand() % 0x1000;
            oneDistance = task->stepX / 3 * 2 + rand() % 100;
            puffs[ownFreePlace].x = task->x + (PsxCos(curAngle) * oneDistance >> 12);
            puffs[ownFreePlace].y = task->y;
            puffs[ownFreePlace].z = task->z + (PsxSin(curAngle) * oneDistance >> 12);
            oneDistance = rand() % 90 + 90;
            puffs[ownFreePlace].speedX = PsxCos(curAngle) * oneDistance >> 12;
            puffs[ownFreePlace].speedY = -(rand() % 10 + 20);
            puffs[ownFreePlace].speedZ = PsxSin(curAngle) * oneDistance >> 12;
            curAngle = rand() % 0xb00 + 0xe00;
            puffs[ownFreePlace].size = baseSize * curAngle >> 12;
        }
    }
    task->frame++;
}

/* WHAT IT DOES: Task of the wide column of light round a target of Lunatic High.
 * HOW: The picture goes through four places of its texture, one a frame. The light comes up
 *      over 8 frames and goes from frame 22; the task ends at 30.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004C8A80 ff7 UpdateLunaticHighOuterLight */
void UpdateLunaticHighOuterLight(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    EffectTask *task;
    int thePictureStep;
    s16 curTurn[2];
    s16 turnZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = &effectTasks[currentEffectTask];
    curTurn[0] = 0;
    curTurn[1] = 0;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)curTurn, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    scaleZ = task->stepX;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    thePictureStep = task->frame & 3;
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(1, lunaticHighDrawings);
    request->flags = 40;
    request->textureScroll = (thePictureStep & 1) * 128;
    request->fade = 128;
    request->texturePage = (thePictureStep & 2) >> 1 | 0x20;
    request->palette = 0;
    if (task->frame < 8) {
        request->fade = task->frame * 16;
    } else if (task->frame >= 22) {
        request->fade = 128 - (task->frame - 22) * 16;
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 30) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Task of the narrow column of light round a target of Lunatic High.
 * HOW: The same as the wide column with another model, two pictures ahead of it. The light
 *      comes up over 8 frames and goes from frame 22; the task ends at 30.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004C8C38 ff7 UpdateLunaticHighInnerLight */
void UpdateLunaticHighInnerLight(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    EffectTask *task;
    int thePictureStep;
    s16 curTurn[2];
    s16 turnZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = &effectTasks[currentEffectTask];
    curTurn[0] = 0;
    curTurn[1] = 0;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)curTurn, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    scaleZ = task->stepX;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    thePictureStep = task->frame + 2 & 3;
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(2, lunaticHighDrawings);
    request->flags = 40;
    request->textureScroll = (thePictureStep & 1) * 128;
    request->fade = 128;
    request->texturePage = (thePictureStep & 2) >> 1 | 0x20;
    request->palette = 0;
    if (task->frame < 8) {
        request->fade = task->frame * 16;
    } else if (task->frame >= 22) {
        request->fade = 128 - (task->frame - 22) * 16;
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 30) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}
