#include "game.h"

/* WHAT IT DOES: Loads the drawings of this limit break: 1 models and sprites from the folder
 *      LIMIT/HAZARD.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0. The sounds of the effect are loaded as well.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x00466900 ff7 LoadClimhazzardDrawings */
void LoadClimhazzardDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !climhazzardDrawings) {
        fileCount = 1;
        files = climhazzardFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("LIMIT/HAZARD", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&climhazzardDrawings, (void *)drawResources);
        LoadSoundSets(climhazzardSounds);
    }
}

/* WHAT IT DOES: Starts the pictures and sounds of Cloud's limit break Climhazzard.
 * HOW: Loads the drawings when needed, sets the packet memory back to its beginning and starts
 *      the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x004669A1 ff7 PlayClimhazzard */
int PlayClimhazzard(int targetMask, int actor)
{
    LoadClimhazzardDrawings();
    climhazzardPacketPointer = (PsxShadedQuad *)psxPacketBuffer;
    StartClimhazzard(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Remembers who strikes whom and starts the task that runs Climhazzard.
 * HOW: Both are kept in globals.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x004669C7 ff7 StartClimhazzard */
void StartClimhazzard(int targetMask, int actor)
{
    climhazzardTargetMask = targetMask;
    climhazzardActor = actor;
    StartEffectTask((int)RunClimhazzard);
}

/* WHAT IT DOES: Runs Climhazzard frame by frame: a flash at the sword, the trail of the sword
 *      and the hit.
 * HOW: Frame 36 darkens the screen. Frame 37 shows a flash at a point 500 units along the sword
 *      and plays the first sound while the screen gets light again. Frame 56 starts the trail
 *      of the sword, frame 59 the second sound. In frame 79 the battle is told of the hit of
 *      every target, and the sounds are freed.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004669EA ff7 RunClimhazzard */
void RunClimhazzard(void)
{
    ShownEffectTask *newTask;
    int target;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (!(climhazzardFlashPointReady & 1)) {
        climhazzardFlashPointReady |= 1;
        climhazzardFlashPoint = (EffectScratchVector *)GetScratchpad(0);
    }
    if (battlePaused) {
    } else {
        if (task->frame == 36) {
            FadeScreenToWhite(1);
        }
        if (task->frame == 37) {
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawClimhazzardFlash)];
            MakeMatrixRelative((PsxTurnMatrix *)battleCameraMatrix, (PsxTurnMatrix *)(climhazzardActor * 64 + (int)actorWeaponMatrices), (PsxTurnMatrix *)((int)climhazzardFlashPoint + 8));
            climhazzardFlashPoint->x = 0;
            climhazzardFlashPoint->y = 0;
            climhazzardFlashPoint->z = 0xfe0c;
            PsxApplyMatrixSV((PsxMatrix *)((int)climhazzardFlashPoint + 8), climhazzardFlashPoint, (PointWork *)climhazzardFlashPoint);
            newTask->x = climhazzardFlashPoint->x + climhazzardFlashPoint->nearMatrixX;
            newTask->y = climhazzardFlashPoint->y + climhazzardFlashPoint->nearMatrixY;
            newTask->z = climhazzardFlashPoint->z + climhazzardFlashPoint->nearMatrixZ;
            newTask->valueB = 0xfc18;
            FadeScreenFromWhite(5);
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)newTask + 4)), 18);
        }
        if (task->frame == 56) {
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)TraceClimhazzardSword)];
            newTask->state = 0;
        }
        if (task->frame == 59) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)(climhazzardActor * 0x1aec + (int)&battleActorStates[0].x)), 27);
        }
        if (task->frame == 79) {
            for (target = 0; target < 10; target++) {
                if (climhazzardTargetMask & 1 << target) {
                    ShowTargetHit(target);
                }
            }
            task->state = 0xffff;
            UnloadSoundEffect(18, 15);
            UnloadSoundEffect(27, 15);
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Follows the sword for 15 frames and starts the pieces of its trail.
 * HOW: Two points of the weapon are carried into the battle each frame. Between the old and the
 *      new pair four steps are put in; at each step the way that the end of the edge lacks to a
 *      length of 1000 is added once to its start and twice to its end, so that the trail is a
 *      round one. Each step is written to a list and gets a task that draws the face to the
 *      step before it. The state of the task counts the steps.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00466C42 ff7 TraceClimhazzardSword */
void TraceClimhazzardSword(void)
{
    FadeEffectTask *newTask;
    int myShare;
    int step;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (!(climhazzardTraceWorkReady & 1)) {
        climhazzardTraceWorkReady |= 1;
        climhazzardTraceWork = GetScratchpad(0);
    }
    if (battlePaused) {
    } else {
        MakeMatrixRelative((PsxTurnMatrix *)battleCameraMatrix, (PsxTurnMatrix *)(climhazzardActor * 64 + (int)actorWeaponMatrices), (PsxTurnMatrix *)((int)climhazzardTraceWork + 72));
        PsxSetRotMatrix((PsxTurnMatrix *)((int)climhazzardTraceWork + 72));
        PsxSetTransMatrix((PsxMatrixNode *)((int)climhazzardTraceWork + 72));
        PsxRotTrans((EffectScratchVector *)climhazzardInnerPoint, (EffectScratchWork *)((int)climhazzardTraceWork + 40), (int *)((int)climhazzardTraceWork + 104));
        PsxRotTrans((EffectScratchVector *)climhazzardOuterPoint, (EffectScratchWork *)((int)climhazzardTraceWork + 56), (int *)((int)climhazzardTraceWork + 104));
        if (task->state) {
            *(Block8 *)climhazzardTraceWork = *(Block8 *)((char *)climhazzardTrail + (task->state - 1) * 16);
            *(Block8 *)((char *)climhazzardTraceWork + 8) = *(Block8 *)((char *)climhazzardTrail + (task->state - 1) * 16 + 8);
            for (step = 1; step <= 4; step++) {
                myShare = (step << 12) / 4;
                climhazzardTraceWork->corner2X = climhazzardTraceWork->wideAX * myShare + climhazzardTraceWork->corner0X * (0x1000 - myShare) >> 12;
                climhazzardTraceWork->corner2Y = climhazzardTraceWork->wideAY * myShare + climhazzardTraceWork->corner0Y * (0x1000 - myShare) >> 12;
                climhazzardTraceWork->corner2Z = climhazzardTraceWork->wideAZ * myShare + climhazzardTraceWork->corner0Z * (0x1000 - myShare) >> 12;
                climhazzardTraceWork->corner3X = climhazzardTraceWork->wideBX * myShare + climhazzardTraceWork->corner1X * (0x1000 - myShare) >> 12;
                climhazzardTraceWork->corner3Y = climhazzardTraceWork->wideBY * myShare + climhazzardTraceWork->corner1Y * (0x1000 - myShare) >> 12;
                climhazzardTraceWork->corner3Z = climhazzardTraceWork->wideBZ * myShare + climhazzardTraceWork->corner1Z * (0x1000 - myShare) >> 12;
                GetClimhazzardEdgeStretch((PsxShortVector *)((int)climhazzardTraceWork + 16), (ScratchCorners *)((int)climhazzardTraceWork + 24), 1000, (ScratchCorners *)((int)climhazzardTraceWork + 32));
                climhazzardTrail[task->state].point0X = climhazzardTraceWork->corner2X + climhazzardTraceWork->centerX;
                climhazzardTrail[task->state].point0Y = climhazzardTraceWork->corner2Y + climhazzardTraceWork->centerY;
                climhazzardTrail[task->state].point0Z = climhazzardTraceWork->corner2Z + climhazzardTraceWork->centerZ;
                climhazzardTrail[task->state].point1X = climhazzardTraceWork->corner3X + climhazzardTraceWork->centerX * 2;
                climhazzardTrail[task->state].point1Y = climhazzardTraceWork->corner3Y + climhazzardTraceWork->centerY * 2;
                climhazzardTrail[task->state].point1Z = climhazzardTraceWork->corner3Z + climhazzardTraceWork->centerZ * 2;
                newTask = (FadeEffectTask *)&effectTasks[StartEffectTask((int)DrawClimhazzardTrail)];
                newTask->state = step + task->frame * 4 + (-1);
                newTask->frame = 4 - step;
                newTask->script = task->state * 16 + (int)&climhazzardTrail[0].point0X;
                task->state++;
            }
        } else {
            climhazzardTrail[task->state].point0X = climhazzardTraceWork->wideAX;
            climhazzardTrail[task->state].point0Y = climhazzardTraceWork->wideAY;
            climhazzardTrail[task->state].point0Z = climhazzardTraceWork->wideAZ;
            climhazzardTrail[task->state].point1X = climhazzardTraceWork->wideBX;
            climhazzardTrail[task->state].point1Y = climhazzardTraceWork->wideBY;
            climhazzardTrail[task->state].point1Z = climhazzardTraceWork->wideBZ;
            task->state++;
        }
        task->frame++;
        if (task->frame >= 15) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Works out how far the end of an edge must move so that the edge has a given
 *      length.
 * HOW: The direction from the start to the end is brought to length 1 and multiplied by the
 *      length.
 * Entry: the start and the end of the edge, the length and the place for the answer.
 * Exit: the way from the old end to the new one. */
/* @implements 0x0046710F ff7 GetClimhazzardEdgeStretch */
void GetClimhazzardEdgeStretch(PsxShortVector *start, ScratchCorners *end, int length, ScratchCorners *way)
{
    int alongX;
    int directionY;
    int curAlongZ;
    int unused;

    alongX = end->corner0X - start->x;
    directionY = end->corner0Y - start->y;
    curAlongZ = end->corner0Z - start->z;
    PsxVectorNormal((EffectScratchWork *)&alongX, (EffectScratchWork *)&alongX);
    way->corner0X = start->x + (alongX * length >> 12) - end->corner0X;
    way->corner0Y = start->y + (directionY * length >> 12) - end->corner0Y;
    way->corner0Z = start->z + (curAlongZ * length >> 12) - end->corner0Z;
}

/* WHAT IT DOES: Draws one face of the trail and lets it fade.
 * HOW: The face lies between an edge of the list and the one before it. The older edge is a
 *      fortieth further on its way to the far colour. The frame goes up by 4; the task ends at
 *      40.
 * Entry: the task slot of the running effect (currentEffectTask); script is the address of the
 *        edge.
 * Exit: nothing. */
/* @implements 0x004671C6 ff7 DrawClimhazzardTrail */
void DrawClimhazzardTrail(void)
{
    DrawingList *oneDepth;
    int curColour;
    int newerFade;
    int myOlderFade;
    PsxShadedQuad *packet;
    int projectionFlagsNow;
    FadeEffectTask *task;
    int unused;
    int interpolation;

    task = (FadeEffectTask *)&effectTasks[currentEffectTask];
    myOlderFade = (task->frame + 1 << 12) / 40;
    newerFade = (task->frame << 12) / 40;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    packet = climhazzardPacketPointer;
    oneDepth = PsxRotAverage4((QuadCorners *)(task->script - 16), (SmokeEffectTask *)(task->script - 8), (TrailEdge *)task->script, (SmokeEffectTask *)(task->script + 8), (int)&interpolation, &projectionFlagsNow);
    if (!(projectionFlagsNow & 0x60000)) {
        packet->tag = 0x8000000;
        PsxDpqColour((ColourBytes *)climhazzardTrailColour, myOlderFade, (ColourBytes *)&curColour);
        packet->colour1 = curColour | 0x3a000000;
        packet->colour0 = packet->colour1;
        PsxDpqColour((ColourBytes *)climhazzardTrailColour, newerFade, (ColourBytes *)&curColour);
        packet->colour3 = curColour;
        packet->colour2 = curColour;
        DrawPsxPrimitive((PsxPacket *)packet);
    }
    if (!battlePaused) {
        task->frame += 4;
        if (task->frame >= 40) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the flash at the sword when it strikes.
 * HOW: Plays the sprite frame by frame at one and a half times its size, facing the camera, and
 *      ends the task after its last frame.
 * Entry: the task slot of the running effect (currentEffectTask); valueB moves it towards the
 *        camera.
 * Exit: nothing. */
/* @implements 0x0046731A ff7 DrawClimhazzardFlash */
void DrawClimhazzardFlash(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    climhazzardFlashAnimation = GetSecondOfSet(0, climhazzardDrawings);
    climhazzardFlashTexture = GetSpriteOfSet(0, climhazzardDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1800, task->valueB);
    climhazzardFlashFrame = task->frame;
    climhazzardPacketPointer = (PsxShadedQuad *)DrawEffectSpriteFrame((SpriteFrameRequest *)&climhazzardFlashAnimation, battleOrderingTable + 112, 12, (PsxTexturedPacket *)climhazzardPacketPointer);
    if (!battlePaused && climhazzardFlashAnimation) {
        task->frame++;
        if (task->frame >= climhazzardFlashAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}
