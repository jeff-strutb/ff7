#include "game.h"

/* WHAT IT DOES: Loads the pictures of the enemy attack that fires a short laser beam.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the three files of the folder SPECIAL/REZA1 with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the laser is loaded. */
/* @implements 0x005ACE60 ff7 LoadShortLaserEffect */
void LoadShortLaserEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !shortLaserSet) {
        myDrawingCount = 3;
        drawings = shortLaserFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/REZA1", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&shortLaserSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack that fires a short laser beam.
 * HOW: Loads the pictures and starts the attack for each target, one frame apart.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005ACEF0 ff7 StartShortLaserEffect */
void StartShortLaserEffect(int targets, int attacker)
{
    LoadShortLaserEffect();
    ForEachTarget(targets, attacker, 1, (int)StartShortLaserOnTarget);
}

/* WHAT IT DOES: Starts the laser for one target.
 * HOW: Notes the target and the attacker.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005ACF11 ff7 StartShortLaserOnTarget */
void StartShortLaserOnTarget(s16 target, s16 attacker)
{
    ShownEffectTask *newTask;

    newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunShortLaserEffect)];
    newTask->valueC = target;
    newTask->stepC = attacker;
}

/* WHAT IT DOES: Directs the laser beam, its light and the hit.
 * HOW: Frame 3 starts the beam from the attacker to the middle of the target and a light with
 *      the sound of the shot. The place of that light is taken from three locals that nothing
 *      has set, and the sound gets an address instead of a side. Frame 7 shows the spark and
 *      the hit on the target and ends the task. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005ACF4A ff7 RunShortLaserEffect */
void RunShortLaserEffect(void)
{
    int notUsed[8];
    s16 muzzleX;
    s16 lightY;
    s16 lightZKept;
    int unusedValue;
    EffectTask *newTaskHeld;
    int thisUnused[2];
    ShownEffectTask *ownTaskHeld;
    int unused[2];

    ownTaskHeld = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (ownTaskHeld->frame == 3) {
            newTaskHeld = &effectTasks[StartEffectTask((int)DrawShortLaserBeam)];
            GetActorBonePosition(ownTaskHeld->stepC, battleActorStates[ownTaskHeld->stepC].attachPart9, (PointWork *)((int)newTaskHeld + 4));
            GetActorBonePosition(ownTaskHeld->valueC, battleActorStates[ownTaskHeld->valueC].centerPart, (PointWork *)((int)newTaskHeld + 12));
            newTaskHeld = &effectTasks[StartEffectTask((int)DrawShortLaserLight)];
            newTaskHeld->x = muzzleX;
            newTaskHeld->y = lightY;
            newTaskHeld->z = lightZKept;
            PlayEffectSound(32, (int)newTaskHeld + 12, 58);
        } else if (ownTaskHeld->frame == 7) {
            newTaskHeld = &effectTasks[StartEffectTask((int)DrawShortLaserSpark)];
            GetActorBonePosition(ownTaskHeld->valueC, battleActorStates[ownTaskHeld->valueC].centerPart, (PointWork *)((int)newTaskHeld + 4));
            ShowTargetHit(ownTaskHeld->valueC);
            ownTaskHeld->state = 0xffff;
        }
        ownTaskHeld->frame++;
    }
}

/* WHAT IT DOES: Draws the laser beam as a flat strip between two points.
 * HOW: Projects both ends, and draws only when the middle of them is in front of the camera.
 *      The width goes across the beam on the screen and gets smaller with the distance. The
 *      texture moves on by one of its eight strips of 32 rows on each frame. Each end gets its
 *      own depth for the drawing. Ends after eight frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005AD0CA ff7 DrawShortLaserBeam */
void DrawShortLaserBeam(void)
{
    DrawingList *texture;
    int oneDepth;
    PsxTexturedQuad *packet;
    int unusedHeld[4];
    float endDepthUsed;
    float endInverseKept;
    int unusedRoom[2];
    int endDepthBits;
    int endInverseBits;
    s16 curEndPoint[6];
    float startDepthKept;
    float theStartInverse;
    s16 startPointHeld[2];
    int theFocus;
    int curUnused[2];
    int startDepthBits;
    int startInverseBits;
    int curFlag;
    EffectTask *task;
    int directionX;
    int directionY;
    int curAlongZ;
    int spare;
    int depthPart[2];

    task = &effectTasks[currentEffectTask];
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    oneDepth = PsxRotTransPersKeepDepth((EffectScratchVector *)((int)task + 4), (ScratchCorners *)startPointHeld, (EffectScratchWork *)depthPart, &curFlag);
    startDepthKept = PsxGetLastDepth();
    startDepthBits = *(int *)&startDepthKept;
    theStartInverse = PsxGetLastInverseW();
    startInverseBits = *(int *)&theStartInverse;
    oneDepth += PsxRotTransPersKeepDepth((EffectScratchVector *)((int)task + 12), (ScratchCorners *)curEndPoint, (EffectScratchWork *)depthPart, &curFlag);
    endDepthUsed = PsxGetLastDepth();
    endDepthBits = *(int *)&endDepthUsed;
    endInverseKept = PsxGetLastInverseW();
    endInverseBits = *(int *)&endInverseKept;
    oneDepth /= 2;
    if (oneDepth > 0) {
        packet = (PsxTexturedQuad *)GetPrimitiveBuffer();
        *(u8 *)((char *)packet + 7) |= 2;
        packet->tag = packet->tag & 0xffffff | 0x9000000;
        *(u8 *)((char *)packet + 7) = 44;
        directionX = curEndPoint[0] - startPointHeld[0];
        directionY = curEndPoint[1] - startPointHeld[1];
        curAlongZ = 0;
        PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
        theFocus = PsxReadGeomScreen();
        directionX = directionX * theFocus / oneDepth >> 6;
        directionY = directionY * theFocus / oneDepth >> 6;
        packet->tag = 0x9000000;
        packet->colour = 0x2e808080;
        packet->x0 = startPointHeld[0] + directionY;
        packet->y0 = startPointHeld[1] - directionX;
        packet->x1 = startPointHeld[0] - directionY;
        packet->y1 = startPointHeld[1] + directionX;
        packet->x2 = curEndPoint[0] + directionY;
        packet->y2 = curEndPoint[1] - directionX;
        packet->x3 = curEndPoint[0] - directionY;
        packet->y3 = curEndPoint[1] + directionX;
        packet->u1 = 0;
        packet->u0 = 0;
        packet->u3 = 255;
        packet->u2 = 255;
        packet->v2 = task->frame * 32;
        packet->v0 = packet->v2;
        packet->v3 = task->frame * 32 + 31;
        packet->v1 = packet->v3;
        packet->texturePage = 46;
        packet->palette = 0x7808;
        texture = GetSpriteOfSet(2, shortLaserSet);
        if (texture) {
            SetPrimitiveSprite(11, 1, (int)texture);
        }
        SetPrimitiveCornerDepths(startDepthBits, startInverseBits, endDepthBits, endInverseBits, *(int *)&startDepthKept, *(int *)&theStartInverse, *(int *)&endDepthUsed, *(int *)&endInverseKept);
        DrawPsxPrimitive((PsxPacket *)packet);
    }
    if (!battlePaused && task->frame++ == 7) {
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws the light of the laser.
 * HOW: Three frames of the sprite take turns, drawn 200 nearer to the camera. Ends after eight
 *      frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005AD398 ff7 DrawShortLaserLight */
void DrawShortLaserLight(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    shortLaserLightAnimation = GetSecondOfSet(0, shortLaserSet);
    shortLaserLightTexture = GetSpriteOfSet(0, shortLaserSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1000, -200);
    shortLaserLightFrame = task->frame % 3;
    shortLaserPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&shortLaserLightAnimation, battleOrderingTable + 112, 12, shortLaserPacketPointer);
    if (!battlePaused && task->frame++ == 7) {
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws the spark where the laser hits the target.
 * HOW: Shows the sprite frame by frame, drawn 200 nearer to the camera. Ends after eight
 *      frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005AD463 ff7 DrawShortLaserSpark */
void DrawShortLaserSpark(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    shortLaserSparkAnimation = GetSecondOfSet(1, shortLaserSet);
    shortLaserSparkTexture = GetSpriteOfSet(1, shortLaserSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1000, -200);
    shortLaserSparkFrame = task->frame;
    shortLaserPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&shortLaserSparkAnimation, battleOrderingTable + 112, 12, shortLaserPacketPointer);
    if (!battlePaused && task->frame++ == 7) {
        task->state = 0xffff;
    }
}
