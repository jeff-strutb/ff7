#include "game.h"

/* WHAT IT DOES: Loads the pictures and the model of Dragon Dive, one of Cid's limit breaks.
 * HOW: Does nothing before the battle has its resources or when the set is there already. It
 *      asks for 2 entries from the folder `limit3/d_dive` of the battle data, with keep kind 0.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the effect is set. */
/* @implements 0x004AF150 ff7 LoadDragonDiveDrawings */
void LoadDragonDiveDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int loader;
    int optionWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !dragonDiveDrawings) {
        fileCount = 2;
        theFileList = dragonDiveFiles;
        loader = battleResources->drawingPool;
        options = (TextureSetOptions *)optionWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("LIMIT3/D_DIVE", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&dragonDiveDrawings, (void *)loader);
    }
}

/* WHAT IT DOES: Starts Dragon Dive; it stands in the table of limit break effects.
 * HOW: Loads the drawings, sets the counts to 0, brings the model of the blast to its first
 *      shape and starts the effect.
 * Entry: the targets, one bit each; the attacker.
 * Exit: 0 always. */
/* @implements 0x004AF1E0 ff7 StartDragonDiveAction */
int StartDragonDiveAction(int targets, int attacker)
{
    DrawingList *blastModel;

    LoadDragonDiveDrawings();
    dragonDiveCount = 0;
    dragonDiveScreenRed = 0;
    dragonDiveScreenBlue = 0;
    blastModel = GetDrawingOfSet(0, dragonDiveDrawings);
    if (blastModel) {
        dragonDiveShapeStep = 0;
        ForEachVertexWithNormal((int)ShapeDragonDiveBlast, (DrawnPolygonSet *)blastModel->contents);
    }
    StartDragonDive(targets, attacker);
    return 0;
}

/* WHAT IT DOES: Works out one point of the blast's model between its flat and its risen shape.
 * HOW: Goes a number of fifths from the one list of points to the other.
 * Entry: the number of the point; its normal, which is not used; where the point goes.
 * Exit: nothing; the point is set. */
/* @implements 0x004AF251 ff7 ShapeDragonDiveBlast */
void ShapeDragonDiveBlast(int index, int normal, FloatVector *point)
{
    float share;
    PsxShortVector *highPoint;
    PsxShortVector *flat;

    share = (float)dragonDiveShapeStep / 5.0f;
    flat = (PsxShortVector *)((int)dragonDiveFlatPoints + index * 8);
    highPoint = (PsxShortVector *)((int)dragonDiveRisenPoints + index * 8);
    point->x = (float)flat->x + (float)(highPoint->x - flat->x) * share;
    point->y = (float)flat->y + (float)(highPoint->y - flat->y) * share;
    point->z = (float)flat->z + (float)(highPoint->z - flat->z) * share;
}

/* WHAT IT DOES: Starts the effect of Dragon Dive.
 * HOW: The task notes the attacker, his place and his turn.
 * Entry: the targets, which are not used; the attacker.
 * Exit: nothing; the task runs. */
/* @implements 0x004AF30A ff7 StartDragonDive */
void StartDragonDive(int targets, int attacker)
{
    ShownEffectTask *newTask;

    newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DirectDragonDiveTask)];
    newTask->valueF = attacker;
    newTask->valueC = battleActorStates[attacker].turnY;
    newTask->x = battleActorStates[attacker].x;
    newTask->y = battleActorStates[attacker].y;
    newTask->z = battleActorStates[attacker].z;
}

/* WHAT IT DOES: Directs Dragon Dive: six dives, each on a target of the list, and the way back.
 * HOW: The jump sounds at frame 54. At the six frames of a table a dive starts on the next
 *      target of the list. The attacker is to stand 3500 and the target's radius away from it,
 *      on the line from where he stood. At frame 240 he is put back and the sounds are freed.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004AF394 ff7 DirectDragonDiveTask */
void DirectDragonDiveTask(void)
{
    s16 target;
    s16 place[2];
    s16 targetPlaceZ;
    ShownEffectTask *part;
    int spare;
    s16 away;
    ShownEffectTask *current;
    s16 angle;

    current = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!current->frame) {
            LoadSoundEffect(48, 0);
            LoadSoundEffect(346, 0);
            LoadSoundEffect(250, 0);
        }
        if (current->frame == 54) {
            PlayBattleSoundAtActor(48, current->valueF, 0);
        }
        if (dragonDiveCount < 6 && current->frame == dragonDiveFrames[dragonDiveCount]) {
            part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DragonDiveStrikeTask)];
            part->valueF = current->valueF;
            target = effectTargetList[dragonDiveCount];
            part->valueE = target;
            part->stepD = dragonDiveCount;
            place[0] = battleActorStates[target].x;
            place[1] = battleActorStates[target].y;
            targetPlaceZ = battleActorStates[target].z;
            angle = PsxArcTan(place[0] - current->x, targetPlaceZ - current->z) + 0x800;
            part->valueC = angle;
            away = battleActorStates[target].bodyRadius + 0xdac;
            place[0] += PsxSin(angle) * away >> 12;
            part->x = place[0];
            part->y = 0;
            targetPlaceZ += PsxCos(angle) * away >> 12;
            part->z = targetPlaceZ;
            dragonDiveCount++;
        }
        current->frame++;
        if (current->frame == 240) {
            battleActorStates[current->valueF].x = current->x;
            battleActorStates[current->valueF].y = current->y;
            battleActorStates[current->valueF].z = current->z;
            battleActorStates[current->valueF].turnY = current->valueC;
            current->state = 0xffff;
            UnloadSoundEffect(48, 15);
            UnloadSoundEffect(346, 15);
            UnloadSoundEffect(250, 15);
        }
    }
}

/* WHAT IT DOES: Runs one dive of Dragon Dive: keeps the attacker at his place and starts the
 *      hit, the blast and the flash.
 * HOW: At frame 10 the hit is shown with its number, a mark and a sound. At frame 15 the blast
 *      and the flash of the screen start. The task ends at frame 28.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004AF664 ff7 DragonDiveStrikeTask */
void DragonDiveStrikeTask(void)
{
    MovingEffectTask *newTask;
    ImpactRecord *message;
    ShownEffectTask *effect;

    effect = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (effect->frame == 10) {
            message = NewEffectMessage(10);
            message->target = effect->valueE;
            message->angle = effect->stepD;
            effect->stepY = 0xff2e;
            StartHitMarkScaled(effect->valueE, 35, 0x1000);
            PlayBattleSoundAtActor(346, effect->valueF, 0);
        }
        if (effect->frame == 15) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDragonDiveBlastTask)];
            newTask->x = battleActorStates[effect->valueE].x;
            newTask->y = battleActorStates[effect->valueE].y;
            newTask->z = battleActorStates[effect->valueE].z;
            newTask->stepX = 0x7d0;
            newTask->stepY = 0x7d0;
            newTask->stepZ = 0x7d0;
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)FlashDragonDiveScreenTask)];
            PlayBattleSoundAtActor(250, effect->valueF, 0);
        }
        effect->frame++;
        if (effect->frame == 28) {
            effect->state = 0xffff;
        }
        battleActorStates[effect->valueF].x = effect->x;
        battleActorStates[effect->valueF].y = effect->y;
        battleActorStates[effect->valueF].z = effect->z;
        battleActorStates[effect->valueF].turnY = effect->valueC;
    }
}

/* WHAT IT DOES: Lets the whole screen flash purple at a dive.
 * HOW: Red and blue rise by 24 for five frames; then red goes back first and blue follows.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004AF858 ff7 FlashDragonDiveScreenTask */
void FlashDragonDiveScreenTask(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    battlePacketPointer = AddScreenColour(dragonDiveScreenRed, 0, dragonDiveScreenBlue);
    if (battlePaused) {
    } else {
        if (task->frame < 5) {
            dragonDiveScreenRed += 24;
            dragonDiveScreenBlue += 24;
        }
        if (task->frame >= 5 && task->frame < 10) {
            dragonDiveScreenRed -= 24;
        }
        if (task->frame >= 10) {
            dragonDiveScreenBlue -= 24;
        }
        task->frame++;
        if (task->frame == 15) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the blast of a dive and starts the smoke round it.
 * HOW: The model rises from flat to high in five frames, then gets higher; from frame 10 on it
 *      gets narrower and still higher. Each of the first ten frames starts a puff of smoke 1500
 *      from the middle.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004AF937 ff7 DrawDragonDiveBlastTask */
void DrawDragonDiveBlastTask(void)
{
    int ownUnused[2];
    int turnMatrix[4];
    int shiftXY[2];
    int moveZ[2];
    EffectTask *part;
    int spare;
    s16 angle;
    MovingEffectTask *current;
    int viewMatrixRoom[13];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept[3];

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    dragonDiveBlastModel = GetDrawingOfSet(0, dragonDiveDrawings);
    PsxRotMatrixYXZ((EffectScratchVector *)dragonDiveBlastAngles, (PsxMatrix *)turnMatrix);
    scaleX = current->stepX;
    curScaleY = current->stepY;
    scaleZ = current->stepZ;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = current->x;
    *(int *)((char *)shiftXY + 6) = 0;
    *(int *)((char *)moveZ + 2) = current->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrixRoom);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrixRoom);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrixRoom);
    PsxSetFarColour(0, 0, 0);
    dragonDivePacketPointer = DrawEffectModel((ModelDrawRequest *)&dragonDiveBlastModel, battleOrderingTable + 112, 12, dragonDivePacketPointer);
    if (battlePaused) {
    } else {
        if (current->frame < 10) {
            if (current->frame < 5) {
                dragonDiveShapeStep = current->frame + 1;
                if (dragonDiveBlastModel) {
                    ForEachVertexWithNormal((int)ShapeDragonDiveBlast, (DrawnPolygonSet *)dragonDiveBlastModel->contents);
                }
            } else {
                current->stepY += 400;
            }
        }
        if (current->frame >= 10) {
            current->stepX -= 400;
            current->stepZ -= 400;
            current->stepY += 200;
        } else {
            part = &effectTasks[StartEffectTask((int)DrawDragonDiveSmokeTask)];
            angle = rand() % 0x1000;
            part->x = current->x + (PsxSin(angle) * 0x5dc >> 12);
            part->z = current->z + (PsxCos(angle) * 0x5dc >> 12);
            part->y = -rand() % 1000;
            part->stepY = 0xfe70;
        }
        current->frame++;
        if (current->frame == 15) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a puff of smoke that rises from the blast.
 * HOW: The picture comes from the shared effect sheet. It rises by 400 a frame and runs until
 *      its animation is over.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004AFB9F ff7 DrawDragonDiveSmokeTask */
void DrawDragonDiveSmokeTask(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    dragonDiveSmokeAnimation = GetSecondOfSet(1, dragonDiveDrawings);
    dragonDiveSmokeTexture = GetBattleTexture(1, battleResources);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x4000, 0);
    dragonDiveSmokeFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&dragonDiveSmokeAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->y += task->stepY;
        if (dragonDiveSmokeAnimation) {
            task->frame++;
            if (task->frame == dragonDiveSmokeAnimation->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}
