#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of Dragon, the limit break in which Cid lets a
 *      dragon take HP and MP from a target.
 * HOW: Does nothing before the battle has its resources or when the set is there already. It
 *      asks for 26 entries from the folder `limit3/d_m` of the battle data, with keep kind 0.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the effect is set. */
/* @implements 0x004B1770 ff7 LoadDragonLimitDrawings */
void LoadDragonLimitDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int loader;
    int optionWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !dragonLimitDrawings) {
        fileCount = 26;
        theFileList = dragonLimitFiles;
        loader = battleResources->drawingPool;
        options = (TextureSetOptions *)optionWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("LIMIT3/D_M", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&dragonLimitDrawings, (void *)loader);
    }
}

/* WHAT IT DOES: Starts Dragon; it stands in the table of limit break effects.
 * HOW: Loads the drawings, clears the brightness and the place in the list of places, and
 *      starts the effect.
 * Entry: the targets, one bit each; the attacker.
 * Exit: 0 always. */
/* @implements 0x004B1800 ff7 StartDragonLimitAction */
int StartDragonLimitAction(int targets, int attacker)
{
    LoadDragonLimitDrawings();
    dragonLimitPlaceIndex = 0;
    dragonLimitLight = 0;
    StartDragonLimit(targets, attacker);
    return 0;
}

/* WHAT IT DOES: Starts the effect of Dragon for every target.
 * HOW: The targets follow one another with a pause of four frames.
 * Entry: the targets, one bit each; the attacker.
 * Exit: nothing; the tasks run. */
/* @implements 0x004B182E ff7 StartDragonLimit */
void StartDragonLimit(int targets, int attacker)
{
    ForEachTarget(targets, attacker, 4, (int)StartDragonLimitOnTarget);
}

/* WHAT IT DOES: Starts the effect of Dragon on one target.
 * HOW: The task is given the middle of the attacker, the place of the target and both actors.
 * Entry: the target; the attacker.
 * Exit: nothing; the task runs. */
/* @implements 0x004B184A ff7 StartDragonLimitOnTarget */
void StartDragonLimitOnTarget(int victim, int attacker)
{
    MovingEffectTask *newTask;

    newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DirectDragonLimitTask)];
    GetActorBonePosition(attacker, battleActorStates[attacker].centerPart, (PointWork *)((int)newTask + 4));
    newTask->stepX = battleActorStates[victim].x;
    newTask->stepY = battleActorStates[victim].y;
    newTask->stepZ = battleActorStates[victim].z;
    newTask->otherActor = attacker;
    newTask->target = victim;
    newTask->stepD = 300;
}

/* WHAT IT DOES: Directs Dragon on one target: the dragon's flight, the lights round the target,
 *      the hit and the healing lights at the attacker.
 * HOW: At frame 10 the dragon starts 4800 behind the attacker and flies towards the target at
 *      200 a frame; the frame it arrives at sets all that follows. Then a light and 32 small
 *      lights appear on the ground and the stage goes dark. The hit is told 20 frames after
 *      that. After 40 and after 60 frames lights rise round the attacker, first of the one kind
 *      and then of the other. The task ends after 90.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B18F5 ff7 DirectDragonLimitTask */
void DirectDragonLimitTask(void)
{
    MovingEffectTask *newTask;
    s16 index;
    s16 farWord;
    MovingEffectTask *task;
    s16 acrossX;
    s16 wayZ;
    s16 angle;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            LoadSoundEffect(105, 0);
            LoadSoundEffect(577, 0);
            LoadSoundEffect(31, 0);
            LoadSoundEffect(8, 0);
        }
        if (task->frame == 10) {
            angle = PsxArcTan(task->stepX - task->x, task->stepZ - task->z);
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDragonLimitDragonTask)];
            newTask->x = task->x - (PsxSin(angle) * 0x12c0 >> 12);
            newTask->z = task->z - (PsxCos(angle) * 0x12c0 >> 12);
            newTask->y = 0xfb50;
            for (index = 0; index < 16; index++) {
                dragonLimitPlaces[index].x = newTask->x;
                dragonLimitPlaces[index].y = newTask->y;
                dragonLimitPlaces[index].z = newTask->z;
            }
            acrossX = task->stepX - newTask->x;
            wayZ = task->stepZ - newTask->z;
            farWord = PsxSquareRoot0(acrossX * acrossX + wayZ * wayZ);
            newTask->stepD = farWord / 200;
            newTask->valueD = 0;
            newTask->stepX = PsxSin(angle) * 200 >> 12;
            newTask->stepZ = PsxCos(angle) * 200 >> 12;
            newTask->stepY = 1000 / farWord;
            task->stepD = newTask->stepD + 10;
        }
        if (task->frame == 34) {
            RunSoundCommand(40, GetSoundPan((EffectScratchVector *)((int)task + 4)), 105, 0, 0, 0, 0, 0, 0);
        }
        if (task->frame == task->stepD) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDragonLimitGlowTask)];
            newTask->x = task->stepX;
            newTask->y = task->stepY;
            newTask->z = task->stepZ;
            newTask->valueD = 0;
            for (index = 0; index < 32; index++) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDragonLimitOrbTask)];
                newTask->x = task->stepX;
                newTask->y = task->stepY;
                newTask->z = task->stepZ;
                newTask->stepC = rand() % 2;
                newTask->stepD = rand() % 4;
                newTask->valueD = 0;
                newTask->valueC = index * 128;
            }
            stageColourBlue = 16;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
            FadeStageBrightness(0x1000, 10);
            RunSoundCommand(41, GetSoundPan((EffectScratchVector *)((int)task + 12)), 577, 0, 0, 0, 0, 0, 0);
        }
        if (task->frame == task->stepD + 20) {
            ShowTargetHit(task->target);
        }
        if (task->frame == task->stepD + 40) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartDragonLimitHealTask)];
            GetActorBonePosition(task->otherActor, battleActorStates[task->otherActor].centerPart, (PointWork *)((int)newTask + 4));
            newTask->stepC = 0;
            RunSoundCommand(40, GetSoundPan((EffectScratchVector *)((int)task + 4)), 31, 0, 0, 0, 0, 0, 0);
        }
        if (task->frame == task->stepD + 60) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartDragonLimitHealTask)];
            GetActorBonePosition(task->otherActor, battleActorStates[task->otherActor].centerPart, (PointWork *)((int)newTask + 4));
            newTask->stepC = 1;
            RunSoundCommand(40, GetSoundPan((EffectScratchVector *)((int)task + 4)), 8, 0, 0, 0, 0, 0, 0);
        }
        task->frame++;
        if (task->frame == task->stepD + 90) {
            FadeStageBrightness(0, 10);
            task->state = 0xffff;
            UnloadSoundEffect(105, 15);
            UnloadSoundEffect(577, 15);
            UnloadSoundEffect(31, 15);
            UnloadSoundEffect(8, 15);
        }
    }
}

/* WHAT IT DOES: Draws the dragon and moves it.
 * HOW: The dragon keeps its last sixteen places; fourteen parts of the body stand on them, each
 *      turned towards the next place. The head is made of four models and a tongue with three
 *      pictures. On the way it waves up and down; at the target it winds upward in a circle
 *      that widens to 800, with puffs round its body. It comes out of black from frame 24 to 39
 *      and fades away again at the end. While it is not fully bright it is drawn see-through.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B1E82 ff7 DrawDragonLimitDragonTask */
void DrawDragonLimitDragonTask(void)
{
    s16 partPlace[2];
    s16 thisPlaceZ;
    int matrix[4];
    int thisMoveXY[2];
    int moveZ[2];
    ShownEffectTask *thisPart;
    s16 thisI;
    s16 part;
    s16 chosenHeld;
    s16 direction[2];
    s16 myDirectionZ;
    MovingEffectTask *current;
    int viewMatrixRoom[8];
    s16 nextPlace[2];
    s16 followingZ;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (current->frame > 14) {
        for (part = 0; part < 14; part++) {
            partPlace[0] = dragonLimitPlaces[dragonLimitPlaceIndex + part + 1 & 0xf].x;
            partPlace[1] = dragonLimitPlaces[dragonLimitPlaceIndex + part + 1 & 0xf].y;
            thisPlaceZ = dragonLimitPlaces[dragonLimitPlaceIndex + part + 1 & 0xf].z;
            nextPlace[0] = dragonLimitPlaces[dragonLimitPlaceIndex + part + 2 & 0xf].x;
            nextPlace[1] = dragonLimitPlaces[dragonLimitPlaceIndex + part + 2 & 0xf].y;
            followingZ = dragonLimitPlaces[dragonLimitPlaceIndex + part + 2 & 0xf].z;
            direction[0] = nextPlace[0] - partPlace[0];
            direction[1] = nextPlace[1] - partPlace[1];
            myDirectionZ = followingZ - thisPlaceZ;
            BuildDirectionMatrix((PsxMatrix *)direction, (PsxMatrix *)matrix);
            scaleZ = dragonLimitPartSizes[part];
            curScaleY = scaleZ;
            scaleX = curScaleY;
            PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
            *(int *)((char *)thisMoveXY + 2) = partPlace[0];
            *(int *)((char *)thisMoveXY + 6) = partPlace[1];
            *(int *)((char *)moveZ + 2) = thisPlaceZ;
            PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)viewMatrixRoom);
            PsxSetRotMatrix((PsxTurnMatrix *)viewMatrixRoom);
            PsxSetTransMatrix((PsxMatrixNode *)viewMatrixRoom);
            PsxSetFarColour(0, 0, 0);
            dragonLimitPartFade = 0x1000 - dragonLimitLight * 256;
            dragonLimitPartModelFlags = (dragonLimitLight - 16 ? 8 : 0) | 0x80;
            if (!part) {
                for (thisI = 0; thisI < 4; thisI++) {
                    dragonLimitPartModel = GetDrawingOfSet(dragonLimitHeadModels[thisI], dragonLimitDrawings);
                    dragonLimitPacketPointer = DrawEffectModel((ModelDrawRequest *)&dragonLimitPartModel, battleOrderingTable + 112, 12, dragonLimitPacketPointer);
                }
                dragonLimitPartModel = GetDrawingOfSet(dragonLimitTongueModels[current->frame % 3], dragonLimitDrawings);
                dragonLimitPacketPointer = DrawEffectModel((ModelDrawRequest *)&dragonLimitPartModel, battleOrderingTable + 112, 12, dragonLimitPacketPointer);
            } else {
                dragonLimitPartModel = GetDrawingOfSet(dragonLimitBodyModels[part], dragonLimitDrawings);
                dragonLimitPacketPointer = DrawEffectModel((ModelDrawRequest *)&dragonLimitPartModel, battleOrderingTable + 112, 12, dragonLimitPacketPointer);
            }
        }
    }
    if (battlePaused) {
    } else {
        if (current->frame < current->stepD) {
            current->x += current->stepX;
            current->z += current->stepZ;
            current->y += PsxSin(current->frame * 400) * 120 >> 12;
        } else {
            if (current->valueD != 800) {
                current->valueD += 80;
            }
            current->y += (PsxSin(current->frame * 512) * 50 >> 12) - 100;
        }
        if (current->frame > current->stepD + 5) {
            chosenHeld = rand() % 14 + 1;
            thisPart = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawDragonLimitPuffTask)];
            thisPart->x = dragonLimitPlaces[dragonLimitPlaceIndex + chosenHeld & 0xf].x;
            thisPart->y = dragonLimitPlaces[dragonLimitPlaceIndex + chosenHeld & 0xf].y;
            thisPart->z = dragonLimitPlaces[dragonLimitPlaceIndex + chosenHeld & 0xf].z;
            thisPart->x += rand() % 1000 - 500;
            thisPart->y += rand() % 1000 - 500;
            thisPart->z += rand() % 1000 - 500;
            thisPart->stepC = 2;
        }
        dragonLimitPlaces[dragonLimitPlaceIndex].x = current->x + (PsxSin(current->frame * 256) * current->valueD >> 12);
        dragonLimitPlaces[dragonLimitPlaceIndex].z = current->z + (PsxCos(current->frame * 256) * current->valueD >> 12);
        dragonLimitPlaces[dragonLimitPlaceIndex].y = current->y;
        dragonLimitPlaceIndex = dragonLimitPlaceIndex - 1 & 0xf;
        if (current->frame >= 24 && current->frame < 40) {
            dragonLimitLight++;
        }
        if (current->frame > current->stepD + 50) {
            dragonLimitLight--;
            if (!dragonLimitLight) {
                current->state = 0xffff;
            }
        }
        current->frame++;
    }
}

/* WHAT IT DOES: Draws a puff at the dragon's body or a light that rises at the attacker.
 * HOW: One of three animations from the shared effect sheet runs once; the third one, used at
 *      the dragon, rises by 100 a frame.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B2467 ff7 DrawDragonLimitPuffTask */
void DrawDragonLimitPuffTask(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x3000, 0);
    dragonLimitPuffFrame = task->frame;
    dragonLimitPuffAnimation = GetSecondOfSet(dragonLimitPuffSets[task->stepC], dragonLimitDrawings);
    dragonLimitPuffTexture = GetBattleTexture(1, battleResources);
    dragonLimitPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&dragonLimitPuffAnimation, battleOrderingTable + 112, 12, dragonLimitPacketPointer);
    if (!battlePaused) {
        if (task->stepC == 2) {
            task->y -= 100;
        }
        if (dragonLimitPuffAnimation) {
            task->frame++;
            if (task->frame == dragonLimitPuffAnimation->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Draws the light on the ground under the target.
 * HOW: It grows for sixteen frames, stays, and shrinks again over the last fifteen of its sixty
 *      frames.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B2562 ff7 DrawDragonLimitGlowTask */
void DrawDragonLimitGlowTask(void)
{
    int ownUnused[8];
    int turnMatrix[4];
    int shiftXY[2];
    int curMoveZ[2];
    ShownEffectTask *task;
    int viewMatrix[8];
    int widthX;
    int heightY;
    int scaleZNow;
    int unused;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    dragonLimitGlowModel = GetDrawingOfSet(20, dragonLimitDrawings);
    PsxRotMatrix((EffectScratchVector *)dragonLimitGlowAngles, (PsxTurnMatrix *)turnMatrix);
    scaleZNow = task->valueD * 80;
    heightY = scaleZNow;
    widthX = heightY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&widthX);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)curMoveZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    dragonLimitPacketPointer = DrawEffectModel((ModelDrawRequest *)&dragonLimitGlowModel, battleOrderingTable + 112, 12, dragonLimitPacketPointer);
    if (battlePaused) {
    } else {
        task->stepD++;
        if (task->frame < 16) {
            task->valueD += 8;
        }
        if (task->frame > 44) {
            task->valueD -= 8;
        }
        task->frame++;
        if (task->frame == 60) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one of the 32 small lights that spread over the ground round the target.
 * HOW: They move out for sixteen frames while they get brighter, stay, and come back at the
 *      end. There are two pictures; each runs through its four frames again and again.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B26CD ff7 DrawDragonLimitOrbTask */
void DrawDragonLimitOrbTask(void)
{
    s16 place[2];
    s16 placeZ;
    ShownEffectTask *current;

    current = (ShownEffectTask *)&effectTasks[currentEffectTask];
    place[0] = current->x + (PsxSin(current->valueC) * current->valueD * 8 >> 12);
    placeZ = current->z + (PsxCos(current->valueC) * current->valueD * 8 >> 12);
    place[1] = 0;
    PlaceScaledBillboard((EffectScratchVector *)place, 0x3000, 0);
    dragonLimitOrbFrame = current->stepD % 4;
    dragonLimitOrbAnimation = GetSecondOfSet(dragonLimitOrbSets[current->stepC], dragonLimitDrawings);
    dragonLimitOrbTexture = GetSpriteOfSet(dragonLimitOrbSets[current->stepC], dragonLimitDrawings);
    dragonLimitOrbBlue = current->valueD;
    dragonLimitOrbGreen = dragonLimitOrbBlue;
    dragonLimitOrbRed = dragonLimitOrbGreen;
    dragonLimitPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&dragonLimitOrbAnimation, battleOrderingTable + 112, 12, dragonLimitPacketPointer);
    if (battlePaused) {
    } else {
        current->stepD++;
        if (current->frame < 16) {
            current->valueD += 8;
        }
        if (current->frame > 44) {
            current->valueD -= 8;
        }
        current->frame++;
        if (current->frame == 60) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Starts the lights that rise at the attacker when the dragon brings back HP or
 *      MP.
 * HOW: For thirty frames two lights a frame appear 400 from the middle of the attacker, lower
 *      and lower.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B2884 ff7 StartDragonLimitHealTask */
void StartDragonLimitHealTask(void)
{
    ShownEffectTask *newTask;
    s16 i;
    ShownEffectTask *effect;
    s16 angle;

    effect = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        for (i = 0; i < 2; i++) {
            angle = rand() % 0x1000;
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawDragonLimitPuffTask)];
            newTask->x = effect->x + (PsxSin(angle) * 400 >> 12);
            newTask->y = effect->y + effect->frame * 30 + rand() % 600 + (-800);
            newTask->z = effect->z + (PsxCos(angle) * 400 >> 12);
            newTask->stepC = effect->stepC;
        }
        effect->frame++;
        if (effect->frame == 30) {
            effect->state = 0xffff;
        }
    }
}
