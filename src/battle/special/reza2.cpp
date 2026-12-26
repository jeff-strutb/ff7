#include "game.h"

/* WHAT IT DOES: Loads the pictures of the enemy attack that shoots a bundle of blue rays.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the two files of the folder SPECIAL/REZA2 with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the blue laser is loaded. */
/* @implements 0x00558630 ff7 LoadBlueLaserEffect */
void LoadBlueLaserEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !blueLaserSet) {
        myDrawingCount = 2;
        drawings = blueLaserFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/REZA2", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&blueLaserSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack that shoots a bundle of blue rays.
 * HOW: Loads the pictures, sets the packet pointer to the start of the packet buffer and starts
 *      the attack.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005586C0 ff7 StartBlueLaserEffect */
void StartBlueLaserEffect(int targets, int attacker)
{
    LoadBlueLaserEffect();
    blueLaserPacketPointer = (PsxShadedQuadBytes *)psxPacketBuffer;
    StartBlueLaserOnTargets(targets, attacker);
}

/* WHAT IT DOES: Shoots the rays at every target, with their sound, and frees all pieces of
 *      rays.
 * HOW: Starts the attack for each target four frames apart, then marks the 500 pieces as not
 *      used.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005586E4 ff7 StartBlueLaserOnTargets */
void StartBlueLaserOnTargets(int targets, int attacker)
{
    s16 piece;

    ForEachTarget(targets, attacker, 4, (int)StartBlueLaserOnTarget);
    PlayBattleSoundAtActor(108, attacker, 64);
    for (piece = 0; piece < 500; piece++) {
        blueLaserPieces[piece].used = 0;
    }
}

/* WHAT IT DOES: Starts the rays for one target.
 * HOW: Notes a point on the attacker and the middle of the target, starts the task that directs
 *      the rays and the one that draws their pieces. When the attacker stands further along z
 *      than the target the rays turn the other way; nothing sets that back, so all later uses
 *      turn that way too.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00558746 ff7 StartBlueLaserOnTarget */
void StartBlueLaserOnTarget(int target, int attacker)
{
    ShownEffectTask *newTask;

    newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunBlueLaserEffect)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart8, (PointWork *)((int)newTask + 4));
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)newTask + 12));
    newTask->valueE = target;
    if (newTask->z > newTask->stepZ) {
        blueLaserTurnSide = 0xffff;
    }
    newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunBlueLaserPieces)];
}

/* WHAT IT DOES: Draws the pieces of the rays and lets them grow old.
 * HOW: Every used piece is freed after eight frames. The number of pieces in use is counted but
 *      not used. Ends on frame 30.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005587F2 ff7 RunBlueLaserPieces */
void RunBlueLaserPieces(void)
{
    s16 liveCount;
    s16 i;
    EffectTask *ownTask;

    ownTask = &effectTasks[currentEffectTask];
    DrawBlueLaserPieces();
    if (battlePaused) {
    } else {
        i = 0;
        for (liveCount = 0; i < 500; i++) {
            if (blueLaserPieces[i].used) {
                liveCount++;
                blueLaserPieces[i].age++;
                if (blueLaserPieces[i].age == 8) {
                    blueLaserPieces[i].used = 0;
                }
            }
        }
        ownTask->frame++;
        if (ownTask->frame == 30) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws all pieces of the rays as upright blue strips.
 * HOW: Each piece joins the old and the new place of a ray by a face 40 high. Its colour is
 *      blue with half as much green, and gets darker by 16 with each frame of its age. The
 *      depth of every corner is given to the drawing. All pieces use the same packet memory.
 * Entry: none.
 * Exit: nothing. */
/* @implements 0x005588D2 ff7 DrawBlueLaserPieces */
void DrawBlueLaserPieces(void)
{
    int thisFlag[2];
    int averageDepth;
    u8 brightness;
    int spare[2];
    int cornerDepthD;
    int inverseD;
    s16 ownNewTop[2];
    s16 newTopZ;
    int curSpare[2];
    int cornerDepthC;
    int theCornerInverseC;
    s16 ownI;
    s16 thisCornerC[2];
    s16 oldTopZ;
    int thisUnused[2];
    int corner_depth_b_var;
    int oneInverseB;
    s16 newBottom[2];
    s16 cornerBZKept;
    int unused[2];
    int cornerDepthAUsed;
    int curInverseA;
    s16 oldBottom[2];
    s16 myCornerAZ;
    int interpolationUsed;
    PsxShadedQuadBytes *ownPacket;
    BlueLaserPiece *piece;
    ScreenPoint *corner;

    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    for (ownI = 0; ownI < 500; ownI++) {
        if (blueLaserPieces[ownI].used) {
            piece = &blueLaserPieces[ownI];
            ownPacket = blueLaserPacketPointer;
            oldBottom[0] = piece->oldX;
            oldBottom[1] = piece->oldY + 20;
            myCornerAZ = piece->oldZ;
            thisCornerC[0] = piece->oldX;
            thisCornerC[1] = piece->oldY - 20;
            oldTopZ = piece->oldZ;
            newBottom[0] = piece->newX;
            newBottom[1] = piece->newY + 20;
            cornerBZKept = piece->newZ;
            ownNewTop[0] = piece->newX;
            ownNewTop[1] = piece->newY - 20;
            newTopZ = piece->newZ;
            averageDepth = PsxRotAverage4ToScreen((QuadCorners *)oldBottom, (SmokeEffectTask *)newBottom, (TrailEdge *)thisCornerC, (SmokeEffectTask *)ownNewTop, (int *)((int)ownPacket + 8), (int *)((int)ownPacket + 16), (int *)((int)ownPacket + 24), (int *)((int)ownPacket + 32), (int)&interpolationUsed, thisFlag);
            corner = GetScreenCorner(0);
            cornerDepthAUsed = corner->screenZ;
            curInverseA = corner->inverseW;
            corner = GetScreenCorner(1);
            corner_depth_b_var = corner->screenZ;
            oneInverseB = corner->inverseW;
            corner = GetScreenCorner(2);
            cornerDepthC = corner->screenZ;
            theCornerInverseC = corner->inverseW;
            corner = GetScreenCorner(3);
            cornerDepthD = corner->screenZ;
            inverseD = corner->inverseW;
            SetPrimitiveCornerDepths(cornerDepthAUsed, curInverseA, corner_depth_b_var, oneInverseB, cornerDepthC, theCornerInverseC, cornerDepthD, inverseD);
            ownPacket->code = 58;
            ownPacket->tag = 0x8000000;
            *(s16 *)&brightness = 128 - blueLaserPieces[ownI].age * 16;
            ownPacket->red3 = 0;
            ownPacket->red2 = 0;
            ownPacket->red1 = 0;
            ownPacket->red0 = 0;
            ownPacket->green3 = *(s16 *)&brightness >> 1;
            ownPacket->green2 = ownPacket->green3;
            ownPacket->green1 = ownPacket->green2;
            ownPacket->green0 = ownPacket->green1;
            ownPacket->blue3 = brightness;
            ownPacket->blue2 = brightness;
            ownPacket->blue1 = brightness;
            ownPacket->blue0 = brightness;
            DrawPsxPrimitive((PsxPacket *)ownPacket);
        }
    }
}

/* WHAT IT DOES: Directs the light at the attacker, the ten rays and the hit.
 * HOW: Frame 0 starts the light 400 in front of the attacker and ten rays towards the target,
 *      each to a height of its own. The rays take turns between two sides and two directions of
 *      turning, and the middle ones swing out furthest. Frame 10 shows the hit; frames 11 to 14
 *      show a spark each around the target, but the place is taken from the body part number of
 *      the one target of the action, not of this target. Ends on frame 30; halts while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00558B74 ff7 RunBlueLaserEffect */
void RunBlueLaserEffect(void)
{
    int depthFlag;
    s16 muzzleShift[2];
    s16 forwardZ;
    int modelMatrix[4];
    int shift[2];
    int curShiftZ[2];
    MovingEffectTask *newTaskHeld;
    int unused;
    s16 rayKept;
    s16 topY;
    MovingEffectTask *taskNow;
    s16 theFootPlace[4];

    taskNow = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!taskNow->frame) {
            newTaskHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBlueLaserLight)];
            newTaskHeld->stepZ = 0;
            newTaskHeld->stepX = 0;
            newTaskHeld->stepY = PsxArcTan(taskNow->stepX - taskNow->x, taskNow->stepZ - taskNow->z);
            muzzleShift[1] = 0;
            muzzleShift[0] = muzzleShift[1];
            forwardZ = 400;
            PsxRotMatrixYXZ((EffectScratchVector *)((int)newTaskHeld + 12), (PsxMatrix *)modelMatrix);
            *(int *)((char *)curShiftZ + 2) = 0;
            *(int *)((char *)shift + 6) = *(int *)((char *)curShiftZ + 2);
            *(int *)((char *)shift + 2) = *(int *)((char *)shift + 6);
            PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
            PsxRotTransSV((EffectScratchVector *)muzzleShift, (EffectScratchVector *)muzzleShift, &depthFlag);
            newTaskHeld->x = taskNow->x + muzzleShift[0];
            newTaskHeld->y = taskNow->y + muzzleShift[1];
            newTaskHeld->z = taskNow->z + forwardZ;
            newTaskHeld->stepY -= 0x400;
            GetActorBonePosition(taskNow->target, battleActorStates[taskNow->target].attachPart10, (PointWork *)theFootPlace);
            topY = theFootPlace[1] - 200;
            for (rayKept = 0; rayKept < 10; rayKept++) {
                newTaskHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)MoveBlueLaserRay)];
                newTaskHeld->x = taskNow->x + muzzleShift[0];
                newTaskHeld->y = taskNow->y + muzzleShift[1];
                newTaskHeld->z = taskNow->z + forwardZ;
                newTaskHeld->stepX = (taskNow->stepX - newTaskHeld->x) / 10;
                newTaskHeld->stepY = (topY / 10 * rayKept - newTaskHeld->y) / 10;
                newTaskHeld->stepZ = (taskNow->stepZ - newTaskHeld->z) / 10;
                if (!(rayKept % 2)) {
                    newTaskHeld->valueC = rand() % 512 - 256;
                    newTaskHeld->stepC = blueLaserTurnSide * 384;
                } else {
                    newTaskHeld->valueC = rand() % 512 + 0x700;
                    newTaskHeld->stepC = blueLaserTurnSide * -384;
                }
                newTaskHeld->valueD = 0;
                newTaskHeld->stepD = (PsxSin(rayKept * 204) * 900 >> 12) + 300;
            }
        }
        if (taskNow->frame == 10) {
            ShowTargetHit(taskNow->target);
        }
        if (taskNow->frame > 10 && taskNow->frame < 15) {
            newTaskHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBlueLaserSpark)];
            GetActorBonePosition(taskNow->target, battleActorStates[singleTargetActor].centerPart, (PointWork *)((int)newTaskHeld + 4));
            newTaskHeld->x += rand() % 1000 - 500;
            newTaskHeld->y += rand() % 1000 - 500;
            newTaskHeld->z += rand() % 1000 - 500;
        }
        taskNow->frame++;
        if (taskNow->frame == 30) {
            taskNow->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the light at the attacker where the blue rays come out.
 * HOW: The sprite stands across the way to the target and repeats its frames until eight frames
 *      have passed.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00558FA3 ff7 DrawBlueLaserLight */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void DrawBlueLaserLight(void)
{
    int screenMatrix[4];
    int matrixShift[2];
    int shiftZ[2];
    EffectTask *oneTask;
    int scale;
    int scaleY;
    int curScaleZ;
    int ownScaleEnd;

    oneTask = &effectTasks[currentEffectTask];
    scale = 0x1800;
    scaleY = 0x1800;
    curScaleZ = 0x1800;
    memset(&ownScaleEnd, 0, 4);
    blueLaserLightAnimation = GetSecondOfSet(0, blueLaserSet);
    blueLaserLightTexture = GetSpriteOfSet(0, blueLaserSet);
    PsxRotMatrixYXZ((EffectScratchVector *)((int)oneTask + 12), (PsxMatrix *)screenMatrix);
    PsxScaleMatrix((PsxMatrix *)screenMatrix, (ScaleWork *)&scale);
    *(int *)((char *)matrixShift + 2) = oneTask->x;
    *(int *)((char *)matrixShift + 6) = oneTask->y;
    *(int *)((char *)shiftZ + 2) = oneTask->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)screenMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    if (blueLaserLightAnimation) {
        blueLaserLightFrame = oneTask->frame % blueLaserLightAnimation->kind->frameCount;
    } else {
        blueLaserLightFrame = 0;
    }
    blueLaserPacketPointer = (PsxShadedQuadBytes *)DrawEffectSpriteFrame((SpriteFrameRequest *)&blueLaserLightAnimation, battleOrderingTable + 112, 12, (PsxTexturedPacket *)blueLaserPacketPointer);
    if (battlePaused) {
    } else {
        oneTask->frame++;
        if (oneTask->frame == 8) {
            oneTask->state = 0xffff;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Draws one spark on the target of the blue rays.
 * HOW: Shows the sprite once with a shared texture of the battle; the task ends after its last
 *      frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005590F8 ff7 DrawBlueLaserSpark */
void DrawBlueLaserSpark(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    blueLaserSparkAnimation = GetSecondOfSet(1, blueLaserSet);
    blueLaserSparkTexture = GetBattleTexture(3, battleResources);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    blueLaserSparkFrame = task->frame;
    blueLaserPacketPointer = (PsxShadedQuadBytes *)DrawEffectSpriteFrame((SpriteFrameRequest *)&blueLaserSparkAnimation, battleOrderingTable + 112, 12, (PsxTexturedPacket *)blueLaserPacketPointer);
    if (!battlePaused && blueLaserSparkAnimation) {
        task->frame++;
        if (task->frame >= blueLaserSparkAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves the head of one blue ray and leaves a piece of the ray behind it.
 * HOW: Takes a free piece and notes the place before and after the step in it. For ten frames
 *      the ray flies to the target and swings out and in again with a sine; after that it
 *      circles around the target and closes in by a sixteenth on each frame. Ends after 16
 *      frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005591C9 ff7 MoveBlueLaserRay */
void MoveBlueLaserRay(void)
{
    int ownUnused[4];
    MovingEffectTask *ray;
    int piece;

    ray = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        piece = TakeBlueLaserPiece();
        if (piece) {
            GetBlueLaserRayPlace(ray, (PsxShortVector *)(piece + 4));
        }
        if (ray->frame < 10) {
            ray->x += ray->stepX;
            ray->y += ray->stepY;
            ray->z += ray->stepZ;
            ray->valueD = PsxSin(ray->frame * 200) * ray->stepD >> 12;
        } else {
            ray->valueC += ray->stepC;
            ray->valueD -= ray->valueD / 16;
        }
        if (piece) {
            GetBlueLaserRayPlace(ray, (PsxShortVector *)(piece + 12));
        }
        ray->frame++;
        if (ray->frame == 16) {
            ray->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Finds a free piece of a ray and takes it.
 * HOW: Looks through the 500 pieces from the start, marks the first free one as used and clears
 *      its age.
 * Entry: none.
 * Exit: the address of the piece, or 0 when all are in use. */
/* @implements 0x00559303 ff7 TakeBlueLaserPiece */
int TakeBlueLaserPiece(void)
{
    s16 piece;

    for (piece = 0; piece < 500; piece++) {
        if (!blueLaserPieces[piece].used) {
            blueLaserPieces[piece].used = 1;
            blueLaserPieces[piece].age = 0;
            return piece * 20 + (int)&blueLaserPieces[0].used;
        }
    }
    return 0;
}

/* WHAT IT DOES: Gives the place of the head of a blue ray.
 * HOW: Adds the turn of the ray around its way to the place on the way, by its angle and its
 *      distance.
 * Entry: the task of the ray, and where the place goes.
 * Exit: the place is stored. */
/* @implements 0x0055936F ff7 GetBlueLaserRayPlace */
void GetBlueLaserRayPlace(MovingEffectTask *ray, PsxShortVector *place)
{
    place->x = ray->x + (PsxCos(ray->valueC) * ray->valueD >> 12);
    place->y = ray->y;
    place->z = ray->z + (PsxSin(ray->valueC) * ray->valueD >> 12);
}
