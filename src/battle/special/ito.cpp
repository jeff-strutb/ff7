#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named ITO,
 *      thread, unless they are there already.
 * HOW: Asks for the 4 files of the folder SPECIAL/ITO with keep kind 0. Does nothing while the
 *      battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x00559A30 ff7 LoadItoDrawings */
void LoadItoDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !itoSet) {
        fileCount = 4;
        drawings = itoFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/ITO", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&itoSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that throws threads round its target.
 *      The game's name for its files is ITO, thread.
 * HOW: Loads the drawings, sets the packet pointer and starts the targets.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00559AC0 ff7 StartItoEffect */
void StartItoEffect(int targets, int attacker)
{
    LoadItoDrawings();
    itoPacketPointer = (PsxPacket *)psxPacketBuffer;
    StartItoTargets(targets, attacker);
}

/* WHAT IT DOES: Starts the Ito attack on all its targets.
 * HOW: Starts the effect on each target with 4 frames between them, plays sound 106 and marks
 *      all 200 pieces of thread as free.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00559AE4 ff7 StartItoTargets */
void StartItoTargets(int targets, int attacker)
{
    s16 i;

    ForEachTarget(targets, attacker, 4, (int)StartItoOnTarget);
    PlayBattleSoundAtActor(106, attacker, 64);
    for (i = 0; i < 200; i++) {
        itoPieces[i].inUse = 0;
    }
}

/* WHAT IT DOES: Starts the threads of the Ito attack for one target.
 * HOW: The task gets the place of the attacker's ninth attach part, the middle of the target
 *      and its number. When the z of the attacker is greater than that of the target, the
 *      threads wind the other way round; nothing sets this back. A second task draws the
 *      threads.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00559B46 ff7 StartItoOnTarget */
void StartItoOnTarget(int target, int attacker)
{
    ShownEffectTask *started;

    started = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunIto)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart8, (PointWork *)((int)started + 4));
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)started + 12));
    started->valueE = target;
    if (started->z > started->stepZ) {
        itoWindingSide = 0xffff;
    }
    started = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunItoThreads)];
}

/* WHAT IT DOES: Shows the threads of the Ito attack and lets their pieces grow old.
 * HOW: Draws all pieces, then frees each one that is 10 frames old. The threads get darker from
 *      frame 32 and the task ends after 40. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00559BF2 ff7 RunItoThreads */
void RunItoThreads(void)
{
    s16 count;
    s16 light;
    s16 piece;
    EffectTask *oneTask;

    oneTask = &effectTasks[currentEffectTask];
    light = oneTask->frame < 32 ? 128 : (40 - oneTask->frame) * 16;
    DrawItoThreads(light);
    if (battlePaused) {
    } else {
        piece = 0;
        for (count = 0; piece < 200; piece++) {
            if (itoPieces[piece].inUse) {
                count++;
                itoPieces[piece].age++;
                if (itoPieces[piece].age == 10) {
                    itoPieces[piece].inUse = 0;
                }
            }
        }
        oneTask->frame++;
        if (oneTask->frame == 40) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the pieces of thread of the Ito attack as grey see-through lines.
 * HOW: Works out both ends of a piece on the screen and leaves the piece out when its second
 *      end lies behind the camera. All lines are built in the same place.
 * Entry: the brightness, 128 being full.
 * Exit: nothing. */
/* @implements 0x00559D0C ff7 DrawItoThreads */
void DrawItoThreads(s16 brightness)
{
    int projectionFlags[2];
    int depth;
    s16 piece;
    int myDepthCue;
    PsxPacket *line;

    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    for (piece = 0; piece < 200; piece++) {
        if (itoPieces[piece].inUse) {
            line = itoPacketPointer;
            line->tag = line->tag & 0xffffff | 0x3000000;
            line->code = 64;
            line->code = 66;
            PsxTransformCorner0((ScratchCorners *)(piece * 20 + (int)itoPieceStarts), (int)&myDepthCue, projectionFlags);
            depth = PsxTransformCorner1((EffectScratchVector *)(piece * 20 + (int)itoPieceEnds), (int)&myDepthCue, projectionFlags);
            if (depth > 0) {
                line->blue = brightness >> 1;
                line->green = line->blue;
                line->red = line->green;
                DrawPsxPrimitive(line);
            }
        }
    }
}

/* WHAT IT DOES: Runs the Ito attack on one target frame by frame.
 * HOW: Frame 0 moves the start 400 to the front of the attacker, shows a flash there and throws
 *      20 threads. They fly to the target in 10 frames, one above the other from the ground to
 *      just above its eleventh attach part, and then wind round it, one half each way. From
 *      frame 17 to 30 a tuft a frame appears round the target, which is hit on frame 36 with
 *      mark 51. The task ends after 50. The parts are those of the single target, so the attack
 *      only works for one. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00559E12 ff7 RunIto */
void RunIto(void)
{
    int ownUnused;
    s16 arm[2];
    s16 offsetZNow;
    int matrix[8];
    MovingEffectTask *child;
    int notUsed;
    s16 i;
    s16 angle;
    MovingEffectTask *current;
    int unused[3];
    s16 thePartPlace[4];

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!current->frame) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawItoFlash)];
            child->stepY = 0;
            child->stepX = 0;
            angle = PsxArcTan(current->stepX - current->x, current->stepZ - current->z);
            child->stepY = angle;
            arm[1] = 0;
            arm[0] = arm[1];
            offsetZNow = 400;
            PsxRotMatrixYXZ((EffectScratchVector *)((int)child + 12), (PsxMatrix *)matrix);
            PsxApplyMatrixSV((PsxMatrix *)matrix, (EffectScratchVector *)arm, (PointWork *)arm);
            current->x += arm[0];
            child->x = current->x;
            current->y += arm[1];
            child->y = current->y;
            current->z += offsetZNow;
            child->z = current->z;
            GetActorBonePosition(current->target, battleActorStates[singleTargetActor].attachPart10, (PointWork *)thePartPlace);
            angle = thePartPlace[1] - 200;
            for (i = 0; i < 20; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)MoveItoThread)];
                child->x = current->x;
                child->y = current->y;
                child->z = current->z;
                child->stepX = (current->stepX - child->x) / 10;
                child->stepY = (angle / 20 * i - child->y) / 10;
                child->stepZ = (current->stepZ - child->z) / 10;
                if (!(i % 2)) {
                    child->valueC = rand() % 512 - 256;
                    child->stepC = itoWindingSide * 384;
                } else {
                    child->valueC = rand() % 512 + 0x700;
                    child->stepC = itoWindingSide * -384;
                }
                child->valueD = 0;
                child->stepD = (PsxSin(i * 102) * 600 >> 12) + (PsxSin(i * 800) * 200 >> 12) + 600;
            }
        }
        if (current->frame == 36) {
            StartHitMark(current->target, 51);
            ShowTargetHit(current->target);
        }
        if (current->frame > 16 && current->frame < 31) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawItoTuft)];
            GetActorBonePosition(current->target, battleActorStates[singleTargetActor].centerPart, (PointWork *)((int)child + 4));
            child->x += rand() % 1000 - 500;
            child->y += rand() % 1000 - 500;
            child->z += rand() % 1000 - 500;
            child->stepC = rand() % 2;
        }
        current->frame++;
        if (current->frame == 50) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the flash at the attacker when the threads of the Ito attack fly out.
 * HOW: The picture faces the camera at three times its size and starts again after its last
 *      frame. Ends after 10 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055A268 ff7 DrawItoFlash */
void DrawItoFlash(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    itoFlashSprite = GetSecondOfSet(3, itoSet);
    itoFlashTexture = GetSpriteOfSet(3, itoSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x3000, 0);
    itoFlashFrame = task->frame % itoFlashSprite->kind->frameCount;
    itoPacketPointer = (PsxPacket *)DrawEffectSpriteFrame((SpriteFrameRequest *)&itoFlashSprite, battleOrderingTable + 112, 12, (PsxTexturedPacket *)itoPacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 10) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one tuft of thread round the target of the Ito attack.
 * HOW: A table gives the picture for each of three kinds; the third, which takes one of the
 *      battle's own textures, is never asked for. The picture faces the camera at twice its
 *      size, shows one frame after the other and ends after the last. Stands still while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055A336 ff7 DrawItoTuft */
void DrawItoTuft(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    itoTuftFrame = task->frame;
    itoTuftSprite = GetSecondOfSet(itoTuftDrawings[task->stepC], itoSet);
    if (task->stepC != 2) {
        itoTuftTexture = GetSpriteOfSet(itoTuftDrawings[task->stepC], itoSet);
    } else {
        itoTuftTexture = GetBattleTexture(3, battleResources);
    }
    itoPacketPointer = (PsxPacket *)DrawEffectSpriteFrame((SpriteFrameRequest *)&itoTuftSprite, battleOrderingTable + 112, 12, (PsxTexturedPacket *)itoPacketPointer);
    if (!battlePaused && itoTuftSprite) {
        task->frame++;
        if (task->frame == itoTuftSprite->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves the end of one thread of the Ito attack and leaves a piece of thread
 *      behind it.
 * HOW: Takes a free piece and gives it the old and the new place of the end. For 10 frames the
 *      end flies to the target and swings out as it does. Then it winds round the target, rises
 *      by 5 a frame and gets a little farther out from frame 21. Ends after 40 frames. Stands
 *      still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055A444 ff7 MoveItoThread */
void MoveItoThread(void)
{
    int notUsed[4];
    MovingEffectTask *effect;
    int piece;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        piece = TakeItoPiece();
        if (piece) {
            PlaceItoThreadEnd(effect, (PsxShortVector *)(piece + 4));
        }
        if (effect->frame < 10) {
            effect->x += effect->stepX;
            effect->y += effect->stepY;
            effect->z += effect->stepZ;
            effect->valueD = PsxSin(effect->frame * 200) * effect->stepD >> 12;
        } else {
            effect->valueC += effect->stepC;
            effect->y -= 5;
        }
        if (effect->frame > 20) {
            effect->valueD += effect->valueD / 64;
        }
        if (piece) {
            PlaceItoThreadEnd(effect, (PsxShortVector *)(piece + 12));
        }
        effect->frame++;
        if (effect->frame == 40) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Takes a free piece of thread for the Ito attack.
 * HOW: Looks for the first of 200 that is not in use and sets its age to 0.
 * Entry: nothing.
 * Exit: the address of the piece, or 0 when all are in use. */
/* @implements 0x0055A59C ff7 TakeItoPiece */
int TakeItoPiece(void)
{
    s16 i;

    for (i = 0; i < 200; i++) {
        if (!itoPieces[i].inUse) {
            itoPieces[i].inUse = 1;
            itoPieces[i].age = 0;
            return i * 20 + (int)&itoPieces[0].inUse;
        }
    }
    return 0;
}

/* WHAT IT DOES: Works out where the end of a thread of the Ito attack is.
 * HOW: The end lies on a level circle round the middle of the thread's path.
 * Entry: the task of the thread and the point to fill.
 * Exit: the point is written. */
/* @implements 0x0055A608 ff7 PlaceItoThreadEnd */
void PlaceItoThreadEnd(MovingEffectTask *task, PsxShortVector *point)
{
    point->x = task->x + (PsxCos(task->valueC) * task->valueD >> 12);
    point->y = task->y;
    point->z = task->z + (PsxSin(task->valueC) * task->valueD >> 12);
}
