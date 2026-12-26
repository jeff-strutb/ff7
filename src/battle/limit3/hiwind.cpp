#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of Highwind, Cid's last limit break, in which his
 *      airship fires its missiles.
 * HOW: Does nothing before the battle has its resources or when the set is there already. It
 *      asks for 5 entries from the folder `limit3/hiwind` of the battle data, with keep kind 0.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the effect is set. */
/* @implements 0x004B3810 ff7 LoadHighwindLimitDrawings */
void LoadHighwindLimitDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int loader;
    int optionWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !highwindLimitDrawings) {
        fileCount = 5;
        theFileList = highwindLimitFiles;
        loader = battleResources->drawingPool;
        options = (TextureSetOptions *)optionWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("LIMIT3/HIWIND", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&highwindLimitDrawings, (void *)loader);
    }
}

/* WHAT IT DOES: Starts Highwind; it stands in the table of limit break effects.
 * HOW: Sets the white flash and the count of the hits, loads the drawings and starts the
 *      effect.
 * Entry: the targets, one bit each; the attacker.
 * Exit: 0 always. */
/* @implements 0x004B38A0 ff7 StartHighwindLimitAction */
int StartHighwindLimitAction(int targets, int attacker)
{
    highwindLimitScreenLight = 240;
    highwindLimitHitCount = 0;
    LoadHighwindLimitDrawings();
    StartHighwindLimit(targets, attacker);
    return 0;
}

/* WHAT IT DOES: Starts the effect of Highwind.
 * HOW: Notes the targets and their middle. The task is put 4000 above the ground over the
 *      attacker, where the missiles come from, and the effect takes over the camera.
 * Entry: the targets, one bit each; the attacker.
 * Exit: nothing; the task runs. */
/* @implements 0x004B38CE ff7 StartHighwindLimit */
void StartHighwindLimit(int targets, int attacker)
{
    EffectTask *newTask;

    highwindLimitTargets = targets;
    newTask = &effectTasks[StartEffectTask((int)DirectHighwindLimitTask)];
    GetTargetsCentre(targets, (PointWork *)&highwindLimitTargetX);
    newTask->x = battleActorStates[attacker].x;
    newTask->y = battleActorStates[attacker].y;
    newTask->z = battleActorStates[attacker].z;
    newTask->y = 0xf060;
    cinematicEffectActive = 1;
}

/* WHAT IT DOES: Directs Highwind: two volleys of missiles, eighteen hits and the last blast.
 * HOW: The volleys go off at the frames 60 to 89 and 102 to 131, two missiles in three frames.
 *      A missile starts within 1000 of the task's place and reaches its aim in ten frames; one
 *      in three goes to a circle 4000 round the targets, the others within 1500 of their
 *      middle. The hits are shown at every third frame from 69 and from 111, following the list
 *      of targets. At frame 140 come the pillar of light, the white flash and the flames, and
 *      the hit is told. The task ends at frame 170.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B3962 ff7 DirectHighwindLimitTask */
void DirectHighwindLimitTask(void)
{
    int curNotUsed[3];
    s16 aimStore[2];
    s16 aimZ;
    int ownUnused[8];
    MovingEffectTask *newTask;
    ImpactRecord *message;
    s16 i;
    s16 direction;
    EffectTask *current;

    current = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!current->frame) {
            LoadSoundEffect(547, 0);
            LoadSoundEffect(124, 0);
            LoadSoundEffect(539, 0);
        }
        if (current->frame == 53) {
            RunSoundCommand(41, 64, 539, 0, 0, 0, 0, 0, 0);
        }
        if (current->frame == 69 || current->frame == 111) {
            RunSoundCommand(40, 64, 547, 0, 0, 0, 0, 0, 0);
        }
        if (((current->frame >= 60 && current->frame < 90) || (current->frame >= 102 && current->frame < 132)) && current->frame % 3) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHighwindLimitMissileTask)];
            newTask->x = current->x;
            newTask->y = current->y;
            newTask->z = current->z;
            direction = rand() % 0x1000;
            newTask->x += PsxSin(direction) * 1000 >> 12;
            newTask->z += PsxCos(direction) * 1000 >> 12;
            aimStore[0] = highwindLimitTargetX;
            aimStore[1] = highwindLimitTargetY;
            aimZ = highwindLimitTargetZ;
            if (!(rand() % 3)) {
                direction = rand() % 0x1000;
                aimStore[0] += PsxSin(direction) * 0xfa0 >> 12;
                aimZ += PsxCos(direction) * 0xfa0 >> 12;
            } else {
                aimStore[0] += rand() % 0xbb8 - 0x5dc;
                aimZ += rand() % 0xbb8 - 0x5dc;
            }
            newTask->stepX = (aimStore[0] - newTask->x) / 10;
            newTask->stepY = 600;
            newTask->stepZ = (aimZ - newTask->z) / 10;
        }
        if (((current->frame >= 69 && current->frame < 96) || (current->frame >= 111 && current->frame < 138)) && !(current->frame % 3)) {
            message = NewEffectMessage(10);
            message->target = effectTargetList[highwindLimitHitCount];
            message->angle = highwindLimitHitCount;
            highwindLimitHitCount++;
        }
        if (current->frame == 140) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHighwindLimitPillarTask)];
            newTask->x = highwindLimitTargetX;
            newTask->y = highwindLimitTargetY;
            newTask->z = highwindLimitTargetZ;
            StartEffectTask((int)FlashHighwindLimitScreenTask);
            StartEffectTask((int)StartHighwindLimitFlamesTask);
            RunSoundCommand(40, 64, 124, 0, 0, 0, 0, 0, 0);
        }
        if (current->frame == 140) {
            for (i = 0; i < 10; i++) {
                if (highwindLimitTargets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        current->frame++;
        if (current->frame == 170) {
            cinematicEffectActive = 0;
            current->state = 0xffff;
            UnloadSoundEffect(547, 15);
            UnloadSoundEffect(124, 15);
            UnloadSoundEffect(539, 15);
        }
    }
}

/* WHAT IT DOES: Lets the whole screen go white at the last blast and come back.
 * HOW: The light starts at 240 and loses 15 a frame for sixteen frames.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B3DE2 ff7 FlashHighwindLimitScreenTask */
void FlashHighwindLimitScreenTask(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    battlePacketPointer = AddScreenColour(highwindLimitScreenLight, highwindLimitScreenLight, highwindLimitScreenLight);
    if (battlePaused) {
    } else {
        highwindLimitScreenLight -= 15;
        task->frame++;
        if (task->frame == 16) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Starts the flames that shoot out of the last blast.
 * HOW: Three a frame for sixteen frames, 1000 from the middle of the targets and leaning
 *      outward at a random angle.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B3E63 ff7 StartHighwindLimitFlamesTask */
void StartHighwindLimitFlamesTask(void)
{
    MovingEffectTask *newTask;
    s16 i;
    s16 angle;
    EffectTask *current;

    current = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        for (i = 0; i < 3; i++) {
            angle = rand() % 0x1000;
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHighwindLimitFlameTask)];
            newTask->x = highwindLimitTargetX;
            newTask->y = highwindLimitTargetY;
            newTask->z = highwindLimitTargetZ;
            newTask->x += PsxSin(angle) * 1000 >> 12;
            newTask->z += PsxCos(angle) * 1000 >> 12;
            newTask->stepX = -500 - rand() % 500;
            newTask->stepY = angle;
            newTask->stepZ = 0;
        }
        current->frame++;
        if (current->frame == 16) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a flame that shoots out of the last blast.
 * HOW: The picture keeps its long side in its direction and turns about it towards the camera.
 *      The rows of its colours move on with every flame that is drawn. It runs until its
 *      animation is over.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B3FB5 ff7 DrawHighwindLimitFlameTask */
void DrawHighwindLimitFlameTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int moveZ[2];
    EffectTask *effect;
    int screenMatrix[8];

    effect = &effectTasks[currentEffectTask];
    highwindLimitFlameAnimation = GetSecondOfSet(3, highwindLimitDrawings);
    highwindLimitFlameTexture = GetSpriteOfSet(3, highwindLimitDrawings);
    PsxRotMatrixYXZ((EffectScratchVector *)((int)effect + 12), (PsxMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = effect->x;
    *(int *)((char *)shiftXY + 6) = effect->y;
    *(int *)((char *)moveZ + 2) = effect->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)screenMatrix);
    OrthonormalizeFromSecondColumn((PsxMatrixFromAxis *)screenMatrix);
    PsxScaleMatrix((PsxMatrix *)screenMatrix, (ScaleWork *)highwindLimitFlameScale);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    highwindLimitFlamePaletteShift++;
    highwindLimitFlameFrame = effect->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&highwindLimitFlameAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else if (highwindLimitFlameAnimation) {
        effect->frame++;
        if (effect->frame >= highwindLimitFlameAnimation->kind->frameCount) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a missile of the airship and moves it.
 * HOW: It points along its way and falls slower by 60 each frame. Each frame it leaves a puff
 *      of its trail behind. After ten frames a small blast takes its place.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B4101 ff7 DrawHighwindLimitMissileTask */
void DrawHighwindLimitMissileTask(void)
{
    int otherMatrix[4];
    int theOtherMoveXY[2];
    int otherMoveZ[2];
    EffectTask *part;
    MovingEffectTask *current;
    int modelMatrix[8];
    int screenMatrix[8];

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    highwindLimitMissileModel = GetDrawingOfSet(0, highwindLimitDrawings);
    BuildDirectionMatrix((PsxMatrix *)((int)current + 12), (PsxMatrix *)modelMatrix);
    PsxRotMatrixYXZ((EffectScratchVector *)highwindLimitMissileAngles, (PsxMatrix *)otherMatrix);
    PsxMulMatrix0((PsxMatrix *)modelMatrix, (PsxMatrix *)otherMatrix, (PsxTurnMatrix *)otherMatrix);
    PsxScaleMatrix((PsxMatrix *)otherMatrix, (ScaleWork *)highwindLimitMissileScale);
    *(int *)((char *)theOtherMoveXY + 2) = current->x;
    *(int *)((char *)theOtherMoveXY + 6) = current->y;
    *(int *)((char *)otherMoveZ + 2) = current->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)otherMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    PsxSetFarColour(0, 0, 0);
    highwindLimitPacketPointer = DrawEffectModel((ModelDrawRequest *)&highwindLimitMissileModel, battleOrderingTable + 112, 12, highwindLimitPacketPointer);
    if (battlePaused) {
    } else {
        current->x += current->stepX;
        current->y += current->stepY;
        current->z += current->stepZ;
        current->stepY -= 60;
        part = &effectTasks[StartEffectTask((int)DrawHighwindLimitTrailTask)];
        part->x = current->x;
        part->y = current->y;
        part->z = current->z;
        current->frame++;
        if (current->frame == 10) {
            part = &effectTasks[StartEffectTask((int)DrawHighwindLimitBlastTask)];
            part->x = current->x;
            part->y = current->y;
            part->z = current->z;
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the small blast of a missile.
 * HOW: The picture faces the camera at a fixed size and runs until its animation is over.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B430D ff7 DrawHighwindLimitBlastTask */
void DrawHighwindLimitBlastTask(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    highwindLimitBlastAnimation = GetSecondOfSet(4, highwindLimitDrawings);
    highwindLimitBlastTexture = GetSpriteOfSet(4, highwindLimitDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x3000, 0);
    highwindLimitBlastFrame = task->frame;
    highwindLimitPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&highwindLimitBlastAnimation, battleOrderingTable + 112, 12, highwindLimitPacketPointer);
    if (battlePaused) {
    } else if (highwindLimitBlastAnimation) {
        task->frame++;
        if (task->frame >= highwindLimitBlastAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a puff of the trail of a missile.
 * HOW: It shows from its third frame on, bright at first and then dark, and runs until its
 *      animation is over.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B43E0 ff7 DrawHighwindLimitTrailTask */
void DrawHighwindLimitTrailTask(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    highwindLimitTrailAnimation = GetSecondOfSet(2, highwindLimitDrawings);
    highwindLimitTrailTexture = GetSpriteOfSet(2, highwindLimitDrawings);
    if (task->frame > 1) {
        PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1c00, 0);
        highwindLimitTrailFrame = task->frame - 2;
        highwindLimitTrailBlue = task->frame - 2 ? 32 : 128;
        highwindLimitTrailGreen = highwindLimitTrailBlue;
        highwindLimitTrailRed = highwindLimitTrailGreen;
        highwindLimitPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&highwindLimitTrailAnimation, battleOrderingTable + 112, 12, highwindLimitPacketPointer);
    }
    if (battlePaused) {
    } else if (highwindLimitTrailAnimation) {
        task->frame++;
        if (task->frame >= highwindLimitTrailAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the pillar of light of the last blast.
 * HOW: Its height stays while it gets narrower, down to nothing after twenty frames.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B44F4 ff7 DrawHighwindLimitPillarTask */
void DrawHighwindLimitPillarTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int moveZ[2];
    EffectTask *effect;
    int screenMatrix[8];

    effect = &effectTasks[currentEffectTask];
    highwindLimitPillarModel = GetDrawingOfSet(1, highwindLimitDrawings);
    PsxRotMatrix((EffectScratchVector *)highwindLimitPillarAngles, (PsxTurnMatrix *)turnMatrix);
    highwindLimitPillarDepth = (20 - effect->frame) * 0x640;
    highwindLimitPillarWidth = highwindLimitPillarDepth;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&highwindLimitPillarWidth);
    *(int *)((char *)shiftXY + 2) = effect->x;
    *(int *)((char *)shiftXY + 6) = effect->y;
    *(int *)((char *)moveZ + 2) = effect->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    PsxSetFarColour(0, 0, 0);
    highwindLimitPacketPointer = DrawEffectModel((ModelDrawRequest *)&highwindLimitPillarModel, battleOrderingTable + 112, 12, highwindLimitPacketPointer);
    if (battlePaused) {
    } else {
        effect->frame++;
        if (effect->frame == 20) {
            effect->state = 0xffff;
        }
    }
}
