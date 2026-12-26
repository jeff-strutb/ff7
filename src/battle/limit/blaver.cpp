#include "game.h"

/* WHAT IT DOES: Loads the drawings of this limit break: 3 models and sprites from the folder
 *      LIMIT/BLAVER.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x005AEBB0 ff7 LoadBraverDrawings */
void LoadBraverDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !braverDrawings) {
        fileCount = 3;
        files = braverFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("LIMIT/BLAVER", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&braverDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the pictures and sounds of Cloud's limit break Braver.
 * HOW: Empties the trail of the sword, sets the packet memory back to its beginning, loads the
 *      drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x005AEC40 ff7 PlayBraver */
int PlayBraver(int targetMask, int actor)
{
    braverTrailIndex = 0;
    braverPacketPointer = (PsxTexturedPacket *)psxPacketBuffer;
    LoadBraverDrawings();
    StartBraver(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts Braver for every target.
 * HOW: Goes through the targets without a pause between them.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x005AEC70 ff7 StartBraver */
void StartBraver(int targetMask, int actor)
{
    ForEachTarget(targetMask, actor, 0, (int)StartBraverOnTarget);
}

/* WHAT IT DOES: Starts the task that runs Braver against one target.
 * HOW: The task keeps the target in x and the acting actor in y.
 * Entry: the target and the acting actor.
 * Exit: nothing. */
/* @implements 0x005AEC8C ff7 StartBraverOnTarget */
void StartBraverOnTarget(s16 target, s16 actor)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunBraver)];
    task->x = target;
    task->y = actor;
}

/* WHAT IT DOES: Runs Braver frame by frame: the shine on the sword, the trail of the stroke and
 *      the blow.
 * HOW: Loads its sound in frame 0, starts the shine on the sword in frame 10 and the trail in
 *      frame 17. In frame 26 the flash of the blow is started on the target, the sound is played,
 *      the battle is told of the hit and the screen turns white; in frame 27 the white goes again
 *      and the task ends.
 * Entry: the task slot of the running effect (currentEffectTask); x is the target, y the actor.
 * Exit: nothing. */
/* @implements 0x005AECC5 ff7 RunBraver */
void RunBraver(void)
{
    ShownEffectTask *part;
    int unused;
    EffectTask *oneTask;

    oneTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!oneTask->frame) {
            LoadSoundEffect(27, 0);
        }
        if (oneTask->frame == 10) {
            part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawBraverSwordShine)];
            part->y = oneTask->y;
        }
        if (oneTask->frame == 17) {
            part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawBraverSwordTrail)];
            part->y = oneTask->y;
        }
        if (oneTask->frame == 26) {
            part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawBraverImpact)];
            GetActorBonePosition(oneTask->x, battleActorStates[oneTask->x].centerPart, (PointWork *)((int)part + 8));
            part->stepZ = -battleActorStates[oneTask->x].bodyRadius;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)part + 8)), 27);
            ShowTargetHit(oneTask->x);
            FadeScreenToWhite(1);
        }
        if (oneTask->frame == 27) {
            FadeScreenFromWhite(1);
        }
        if (oneTask->frame == 27) {
            oneTask->state = 0xffff;
            UnloadSoundEffect(27, 15);
        }
        oneTask->frame++;
    }
}

/* WHAT IT DOES: Draws the shine that runs over the sword before the stroke.
 * HOW: The frame is counted in 256ths. A fixed point of the weapon is carried to the camera and
 *      becomes the place of the sprite, which is not turned. The task ends after the last
 *      frame, or at once when the sprite is not there.
 * Entry: the task slot of the running effect (currentEffectTask); y is the actor.
 * Exit: nothing. */
/* @implements 0x005AEE65 ff7 DrawBraverSwordShine */
void DrawBraverSwordShine(void)
{
    int projectionFlags;
    EffectTask *oneTask;

    oneTask = &effectTasks[currentEffectTask];
    braverShineTexture = GetSpriteOfSet(1, braverDrawings);
    braverShineAnimation = GetSecondOfSet(1, braverDrawings);
    if (braverShineAnimation) {
        braverShineFrame = oneTask->frame >> 8;
        if (braverShineFrame >= braverShineAnimation->kind->frameCount) {
            oneTask->state = 0xffff;
            return;
        }
    } else {
        oneTask->state = 0xffff;
        return;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)(oneTask->y * 64 + (int)actorWeaponMatrices));
    PsxSetTransMatrix((PsxMatrixNode *)(oneTask->y * 64 + (int)actorWeaponMatrices));
    PsxRotTrans((EffectScratchVector *)braverShinePoint, (EffectScratchWork *)braverShineShift, &projectionFlags);
    PsxSetRotMatrix((PsxTurnMatrix *)braverShineMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)braverShineMatrix);
    braverPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&braverShineAnimation, battleOrderingTable + 112, 12, braverPacketPointer);
    if (!battlePaused) {
        oneTask->frame += 256;
    }
}

/* WHAT IT DOES: Draws the trail that the sword leaves behind in the stroke.
 * HOW: Works out where the hand and the tip of the weapon are now, and puts the two points in a
 *      ring of 16. The face between the newest two entries is drawn with its texture, so only
 *      the last piece of the trail is seen. It is left out when the projection fails. The task
 *      ends after 20 frames.
 * Entry: the task slot of the running effect (currentEffectTask); y is the actor.
 * Exit: nothing; the ring goes on by one when the battle is not paused. */
/* @implements 0x005AEF9D ff7 DrawBraverSwordTrail */
void DrawBraverSwordTrail(void)
{
    PsxQuadShorts *packet;
    DrawingList *oneDepth;
    int unusedHeld;
    int weaponMatrix[4];
    s16 matrixX[2];
    s16 matrixY[2];
    s16 theShiftZ[2];
    int unusedValue;
    int thisPrevious;
    int thisUnused;
    int edge;
    s16 tipXHere;
    s16 oneTipY;
    s16 endZ;
    int unused[2];
    int theProjectionFlags;
    EffectTask *trail;
    int unusedNow;
    int interpolation;

    trail = &effectTasks[currentEffectTask];
    MakeMatrixRelative((PsxTurnMatrix *)battleCameraMatrix, (PsxTurnMatrix *)(trail->y * 64 + (int)actorWeaponMatrices), (PsxTurnMatrix *)weaponMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)weaponMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)weaponMatrix);
    braverTrail[braverTrailIndex].point0X = matrixX[1];
    braverTrail[braverTrailIndex].point0Y = matrixY[1];
    braverTrail[braverTrailIndex].point0Z = theShiftZ[1];
    PsxRotTrans((EffectScratchVector *)braverSwordTip, (EffectScratchWork *)&tipXHere, &theProjectionFlags);
    braverTrail[braverTrailIndex].point1X = tipXHere;
    braverTrail[braverTrailIndex].point1Y = oneTipY;
    braverTrail[braverTrailIndex].point1Z = endZ;
    if (trail->frame < 20) {
        if (trail->frame >= 1) {
            edge = braverTrailIndex & 0xf;
            thisPrevious = braverTrailIndex - 1 & 0xf;
            packet = (PsxQuadShorts *)braverPacketPointer;
            PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
            UpdateGteMatrices();
            SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(2, braverDrawings));
            oneDepth = PsxRotAverage4((QuadCorners *)(edge * 16 + (int)&braverTrail[0].point0X), (SmokeEffectTask *)(edge * 16 + (int)&braverTrail[0].point1X), &braverTrail[thisPrevious], (SmokeEffectTask *)(thisPrevious * 16 + (int)&braverTrail[0].point1X), (int)&interpolation, &theProjectionFlags);
            if (!(theProjectionFlags & 0x60000)) {
                packet->tag = 0x9000000;
                packet->colour = 0x2e808080;
                packet->uv0 = 0x5080;
                packet->uv1 = 0x50c0;
                packet->uv2 = 128;
                packet->uv3 = 192;
                packet->palette = 0x7888;
                packet->texturePage = 45;
                DrawPsxPrimitive((PsxPacket *)packet);
            }
        }
    } else {
        trail->state = 0xffff;
    }
    if (!battlePaused) {
        braverTrailIndex = braverTrailIndex + 1 & 0xf;
        trail->frame++;
    }
}

/* WHAT IT DOES: Draws the flash of the blow on the target.
 * HOW: Plays the sprite frame by frame, facing the camera at the target and drawn nearer by the
 *      radius of its body. The task ends after the last frame, or at once when the sprite is
 *      not there.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x005AF1DC ff7 DrawBraverImpact */
void DrawBraverImpact(void)
{
    int curPicture;
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    braverImpactTexture = GetSpriteOfSet(0, braverDrawings);
    braverImpactAnimation = GetSecondOfSet(0, braverDrawings);
    curPicture = task->frame >> 8;
    if (braverImpactAnimation && curPicture < braverImpactAnimation->kind->frameCount) {
        braverImpactFrame = curPicture;
    } else {
        task->state = 0xffff;
        return;
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 8), 0x1000, task->stepZ);
    braverPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&braverImpactAnimation, battleOrderingTable + 112, 12, braverPacketPointer);
    if (!battlePaused) {
        task->frame += 256;
    }
}
