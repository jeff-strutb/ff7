#include "game.h"

/* WHAT IT DOES: Takes the next place in the ring of messages that effects send to the battle.
 * HOW: The ring has 16 places. The kind of the message is noted in a list of its own; 4 is a
 *      hit, 6 a hit that a barrier stopped, 10 one of several hits.
 * Entry: the kind of the message.
 * Exit: the record of the message, 20 bytes, for the caller to fill in. */
/* @implements 0x005BFA10 ff7 NewEffectMessage */
ImpactRecord *NewEffectMessage(int kind)
{
    ImpactRecord *message;

    effectMessageKinds[effectMessageWritePlace] = kind;
    message = (ImpactRecord *)(effectMessageWritePlace * 20 + (int)effectMessageRing);
    effectMessageWritePlace = effectMessageWritePlace + 1 & 0xf;
    return message;
}

/* WHAT IT DOES: Takes the oldest message that an effect has sent.
 * HOW: When there is no new one, it gives the record that was read last.
 * Entry: the place for the address of the record.
 * Exit: the kind of the message, 0 when there is none. */
/* @implements 0x005BFA4C ff7 ReadEffectMessage */
int ReadEffectMessage(int *messageOut)
{
    int kind;

    if (effectMessageWritePlace == effectMessageReadPlace) {
        *messageOut = (effectMessageReadPlace - 1 & 0xf) * 20 + (int)effectMessageRing;
        return 0;
    }
    kind = effectMessageKinds[effectMessageReadPlace];
    *messageOut = effectMessageReadPlace * 20 + (int)effectMessageRing;
    effectMessageReadPlace = effectMessageReadPlace + 1 & 0xf;
    return kind;
}

/* WHAT IT DOES: Lays a grey over the screen that grows stronger over a number of frames.
 * HOW: Starts the fade task unless it runs already, sets its level to 0 and works out the step
 *      to full strength. The task draws with the routine that adds a colour to the picture.
 * Entry: the number of frames.
 * Exit: nothing; the fade task is set. */
/* @implements 0x005BFAB7 ff7 FadeScreenToWhite */
void FadeScreenToWhite(int frames)
{
    if (!screenFadeTask) {
        screenFadeTask = (FadeEffectTask *)&effectTasks[StartEffectTask((int)FadeScreenTask)];
    }
    screenFadeTask->level = 0;
    screenFadeTask->script = 0x10000 / frames;
}

/* WHAT IT DOES: Task that raises or lowers the grey over the screen and draws it.
 * HOW: Adds the step to the level. At full strength it stays there with step 0. When the level
 *      falls to 0 the task ends. It does not move while the battle is paused, but still draws.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the grey is drawn. */
/* @implements 0x005BFB01 ff7 FadeScreenTask */
void FadeScreenTask(void)
{
    u8 shade;
    FadeEffectTask *task;

    task = (FadeEffectTask *)&effectTasks[currentEffectTask];
    if (!battlePaused && task->script) {
        task->level += task->script;
        if (task->level <= 0) {
            task->state = 0xffff;
            screenFadeTask = 0;
            return;
        }
        if (task->level > 0xffff) {
            task->level = 0xffff;
            task->script = 0;
        }
    }
    *(int *)&shade = (u8)(task->level >> 8);
    battlePacketPointer = AddScreenColour(shade, shade, shade);
}

/* WHAT IT DOES: Takes the grey over the screen back over a number of frames.
 * HOW: Sets the step of the fade task so that its level reaches 0 in that time. Does nothing
 *      when no such task runs.
 * Entry: the number of frames.
 * Exit: nothing; the fade task is set. */
/* @implements 0x005BFBAC ff7 FadeScreenFromWhite */
void FadeScreenFromWhite(int frames)
{
    if (!screenFadeTask) {
    } else {
        screenFadeTask->script = (0 - screenFadeTask->level) / frames;
    }
}

/* WHAT IT DOES: Moves the light of the stage to a level over a number of frames.
 * HOW: Starts a task with the present level and the step in 65536ths. Does nothing while such a
 *      task runs.
 * Entry: the new level, the number of frames.
 * Exit: nothing; the fade task is started. */
/* @implements 0x005BFBD5 ff7 FadeStageBrightness */
void FadeStageBrightness(int levelArg, int frames)
{
    if (stageFadeTask) {
    } else {
        stageFadeTask = (FadeEffectTask *)&effectTasks[StartEffectTask((int)FadeStageTask)];
        stageFadeTask->level = stageFadeLevel << 16;
        stageFadeTask->levelStep = ((levelArg << 16) - stageFadeTask->level) / frames;
        stageFadeTask->script = frames;
    }
}

/* WHAT IT DOES: Task that changes the light of the stage step by step.
 * HOW: Adds the step to the level and hands the level on to the stage, until the frames are
 *      used up. It stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the level of the stage is changed. */
/* @implements 0x005BFC3C ff7 FadeStageTask */
void FadeStageTask(void)
{
    FadeEffectTask *task;

    task = (FadeEffectTask *)&effectTasks[currentEffectTask];
    if (!battlePaused) {
        task->level += task->levelStep;
        stageFadeLevel = task->level >> 16;
        task->script--;
        if (!task->script) {
            stageFadeTask = 0;
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Starts a routine for every target of a mask, one after the other with a pause
 *      between.
 * HOW: Takes an effect task and gives it the mask, the attacker, the pause and the routine.
 * Entry: the mask of the targets, the attacker, the frames between two targets, the routine.
 * Exit: nothing; an effect task is started. */
/* @implements 0x005BFCAE ff7 ForEachTarget */
void ForEachTarget(int targetMaskArg, int attackerArg, int intervalArg, int routineArg)
{
    TargetSequenceTask *task;

    task = (TargetSequenceTask *)&effectTasks[StartEffectTask((int)ForEachTargetTask)];
    task->target = 0;
    task->targetMask = targetMaskArg;
    task->attacker = attackerArg;
    task->interval = intervalArg;
    task->routine = routineArg;
}

/* WHAT IT DOES: Task that calls a routine for one target of a mask after the other.
 * HOW: Looks for the next target in the mask, calls the routine with target and attacker, and
 *      waits for the pause. With a pause of 0 all targets are done in one frame. After the last
 *      target the number becomes -1, which ends the task. It stands still while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the routine has been called. */
/* @implements 0x005BFD03 ff7 ForEachTargetTask */
void ForEachTargetTask(void)
{
    TargetSequenceTask *task;

    task = (TargetSequenceTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            do {
                while (!(task->targetMask & 1 << task->target)) {
                    task->target++;
                }
                ((int (*)(int, int))task->routine)(task->target, task->attacker);
                task->target++;
                if (task->targetMask < 1 << task->target) {
                    task->target = 0xffff;
                    return;
                }
            } while (!task->interval);
        }
        task->frame++;
        if (task->frame >= task->interval) {
            task->frame = 0;
        }
    }
}

/* WHAT IT DOES: Counts the actors in a target mask.
 * HOW: Looks at the bits of the ten actors.
 * Entry: the mask.
 * Exit: the number of targets. */
/* @implements 0x005BFDEF ff7 CountTargets */
int CountTargets(int targetMask)
{
    int count;
    int theI;

    count = 0;
    for (theI = 0; theI < 10; theI++) {
        if (targetMask & 1 << theI) {
            count++;
        }
    }
    return count;
}

/* WHAT IT DOES: Gives the middle of the places of several targets.
 * HOW: Finds the smallest and the largest place in both directions of the ground and takes the
 *      middle between them. The height is 0.
 * Entry: the mask of the targets, the point to fill.
 * Exit: the point. */
/* @implements 0x005BFE39 ff7 GetTargetsCentre */
PointWork *GetTargetsCentre(int targetMask, PointWork *centre)
{
    int leftmost;
    ActorGroundPlace *myPlace;
    int index;
    int largestZ;
    int maxX;
    int smallestZ;

    leftmost = 0x7fff;
    smallestZ = 0x7fff;
    maxX = -0x8000;
    largestZ = -0x8000;
    for (index = 0; index < 10; index++) {
        if (targetMask & 1 << index) {
            myPlace = (ActorGroundPlace *)(index * 0x1aec + (int)&battleActorStates[0].x);
            if (myPlace->x < leftmost) {
                leftmost = myPlace->x;
            }
            if (myPlace->x > maxX) {
                maxX = myPlace->x;
            }
            if (myPlace->z < smallestZ) {
                smallestZ = myPlace->z;
            }
            if (myPlace->z > largestZ) {
                largestZ = myPlace->z;
            }
        }
    }
    centre->x = (leftmost + maxX) / 2;
    centre->y = 0;
    centre->z = (smallestZ + largestZ) / 2;
    return centre;
}

/* WHAT IT DOES: Gives the radius of an actor times 16 with its scale applied.
 * HOW: Multiplies the radius by 16 and by the scale, of which 4096 is normal.
 * Entry: the actor.
 * Exit: the radius times 16. */
/* @implements 0x005BFF24 ff7 GetActorScaledRadius */
int GetActorScaledRadius(int actor)
{
    int radius;
    int result;

    radius = battleActorStates[actor].bodyRadius;
    result = radius * 16 * battleActorStates[actor].scale >> 12;
    return result;
}

/* WHAT IT DOES: Plays a sound of an effect with its voices and its side.
 * HOW: The command chooses how: 33 to 35 play a loaded set of four effects, 40 to 43 use one of
 *      the channels 1 to 4, and all others play on the first channels.
 * Entry: the sound command, the side, the sound.
 * Exit: nothing; the sound is played. */
/* @implements 0x005BFF63 ff7 PlayEffectSound */
void PlayEffectSound(int command, int pan, int sound)
{
    int unused[2];
    int arguments;

    arguments = (int)&command;
    switch (command) {
    case 33:
    case 34:
    case 35:
        PlaySoundSet(pan, sound);
        break;
    case 40:
        PlaySoundOnChannel(pan, sound, 1);
        break;
    case 41:
        PlaySoundOnChannel(pan, sound, 2);
        break;
    case 42:
        PlaySoundOnChannel(pan, sound, 3);
        break;
    case 43:
        PlaySoundOnChannel(pan, sound, 4);
        break;
    default:
        PlaySoundOnChannels(pan, sound, 0, 0, 0);
    }
}

/* WHAT IT DOES: Gives the side from which a sound at a point comes.
 * HOW: Projects the point with the battle camera, holds the result between 0 and 319 and brings
 *      it to the range 0 to 127.
 * Entry: the point.
 * Exit: the side, 0 being left and 127 right. */
/* @implements 0x005C0035 ff7 GetSoundPan */
int GetSoundPan(EffectScratchVector *place)
{
    s16 screenX;
    int flagWord;
    int depthCue;

    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTransPers(place, (EffectScratchVector *)&screenX, &depthCue, &flagWord);
    if (screenX < 0) {
        screenX = 0;
    } else if (screenX >= 320) {
        screenX = 319;
    }
    return screenX * 128 / 320;
}

/* WHAT IT DOES: Gives the side from which a sound at the middle of several targets comes.
 * HOW: Works out the middle and then its side.
 * Entry: the mask of the targets.
 * Exit: the side, 0 being left and 127 right. */
/* @implements 0x005C00A2 ff7 GetTargetsSoundPan */
int GetTargetsSoundPan(int targetMask)
{
    int centre[2];

    GetTargetsCentre(targetMask, (PointWork *)centre);
    return GetSoundPan((EffectScratchVector *)centre);
}

/* WHAT IT DOES: Tells the battle that an effect has hit a target, or that its barrier stopped
 *      it.
 * HOW: Sends message 6 when the target is in the mask of the barriers, otherwise message 4.
 * Entry: the target.
 * Exit: the record of the message. */
/* @implements 0x005C00C8 ff7 ShowTargetHit */
ImpactRecord *ShowTargetHit(int targetArg)
{
    ImpactRecord *message;

    if (barrierTargets & 1 << targetArg) {
        message = NewEffectMessage(6);
    } else {
        message = NewEffectMessage(4);
    }
    message->target = targetArg;
    return message;
}

/* WHAT IT DOES: Loads the pictures that limit breaks share.
 * HOW: Loads the four pieces from the folder of the limit effects, unless they are there
 *      already or the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the set is noted. */
/* @implements 0x005C0110 ff7 LoadLimitEffects */
void LoadLimitEffects(void)
{
    int fileCount;
    int folderPath[50];
    int pool;
    int theRequestData[3];
    TextureSetOptions *request;
    void *fileTable;

    if (battleResources && !limitEffectSet) {
        fileCount = 4;
        fileTable = limitEffectPieces;
        pool = battleResources->drawingPool;
        request = (TextureSetOptions *)theRequestData;
        InitDrawingSetRequest(request);
        request->keepKind = 1;
        request->folder = MakeBattleDataPath("MAGIC/LIMIT", folderPath);
        LoadDrawingSet((void *)fileCount, fileTable, request, (int *)&limitEffectSet, (void *)pool);
    }
}

/* WHAT IT DOES: Starts one of the four auras that show round an actor before a limit break.
 * HOW: Loads the shared pictures and starts the task that repeats the aura at the body part
 *      effects are aimed at. Aura 0 spreads, 1 rises, 2 closes in, and 3 is the spreading one
 *      with sparks that fly inwards.
 * Entry: the actor, the kind of aura.
 * Exit: nothing; draw tasks are started. */
/* @implements 0x005C01A0 ff7 StartLimitAura */
void StartLimitAura(int actor, int auraKind)
{
    OverlayTask *repeatTask;
    int sparkTask;

    LoadLimitEffects();
    repeatTask = &drawTasks[StartDrawTask((int)RepeatLimitAuraTask)];
    GetActorBonePosition(actor, battleActorStates[actor].centerPart, (PointWork *)((int)repeatTask + 4));
    switch (auraKind) {
    case 0:
        repeatTask->followUp = (int)DrawSpreadingLimitAura;
        break;
    case 1:
        repeatTask->followUp = (int)DrawRisingLimitAura;
        break;
    case 2:
        repeatTask->followUp = (int)DrawClosingLimitAura;
        break;
    case 3:
        repeatTask->followUp = (int)DrawSpreadingLimitAura;
        sparkTask = StartDrawTask((int)StartLimitSparksTask) * 32 + (int)&drawTasks[0].state;
        *(Block8 *)((char *)sparkTask + 4) = *(Block8 *)((char *)repeatTask + 4);
    }
}

/* WHAT IT DOES: Task that draws one ring of the spreading limit aura for sixteen frames.
 * HOW: The width grows evenly from 0, the height swells by a sine. In the second half the model
 *      fades. The first call notes the address of the scratch memory.
 * Entry: none; reads the running draw task.
 * Exit: nothing; the aura is drawn. */
/* @implements 0x005C0270 ff7 DrawSpreadingLimitAura */
void DrawSpreadingLimitAura(void)
{
    OverlayTask *task;

    task = &drawTasks[currentDrawTask];
    if (!(spreadingAuraReady & 1)) {
        spreadingAuraReady |= 1;
        spreadingAuraWork = (EffectScratchWork *)GetScratchpad(0);
    }
    spreadingAuraScaleY = PsxSin(task->frame * 128) + 0x1000;
    spreadingAuraScaleZ = task->frame * 0x400;
    spreadingAuraScaleX = spreadingAuraScaleZ;
    if (task->frame < 8) {
        limitAuraFade = 0;
    } else {
        limitAuraFade = (task->frame - 8 << 12) / 8;
    }
    spreadingAuraX = task->framesLeft;
    spreadingAuraY = 0;
    spreadingAuraZ = task->valueA;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&spreadingAuraScaleX, (PsxMatrixNode *)spreadingAuraWork);
    limitAuraRequest = GetDrawingOfSet(1, limitEffectSet);
    DrawLimitAuraModel((PsxTurnMatrix *)spreadingAuraWork);
    if (!battlePaused && task->frame++ == 15) {
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws the model of a limit aura four times, mirrored along x and z, so that a
 *      quarter makes a whole.
 * HOW: Clears the far colour, then draws with the mirror flags none, x, x and z, and z. Texture
 *      shift and palette go back to 0 at the end.
 * Entry: the matrix of the aura.
 * Exit: nothing; the model is drawn. */
/* @implements 0x005C03B7 ff7 DrawLimitAuraModel */
void DrawLimitAuraModel(PsxTurnMatrix *auraMatrix)
{
    PsxSetFarColour(0, 0, 0);
    PsxSetRotMatrix(auraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)auraMatrix);
    limitAuraFlags &= ~0x5;
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&limitAuraRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    PsxSetRotMatrix(auraMatrix);
    limitAuraFlags |= 1;
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&limitAuraRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    PsxSetRotMatrix(auraMatrix);
    limitAuraFlags |= 4;
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&limitAuraRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    PsxSetRotMatrix(auraMatrix);
    limitAuraFlags &= ~0x1;
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&limitAuraRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    limitAuraTextureScroll = 0;
    limitAuraPalette = 0;
}

/* WHAT IT DOES: Task that draws one ring of the rising limit aura for sixteen frames.
 * HOW: The width grows evenly. The height grows quickly for eight frames and then stays, while
 *      the model fades. The first call notes the address of the scratch memory.
 * Entry: none; reads the running draw task.
 * Exit: nothing; the aura is drawn. */
/* @implements 0x005C04E2 ff7 DrawRisingLimitAura */
void DrawRisingLimitAura(void)
{
    OverlayTask *task;

    task = &drawTasks[currentDrawTask];
    if (!(risingAuraReady & 1)) {
        risingAuraReady |= 1;
        risingAuraWork = (EffectScratchWork *)GetScratchpad(0);
    }
    risingAuraScaleZ = task->frame * 0x600;
    risingAuraScaleX = risingAuraScaleZ;
    if (task->frame < 8) {
        risingAuraScaleY = task->frame * 0xc00;
        limitAuraFade = 0;
    } else if (task->frame < 16) {
        risingAuraScaleY = 0x6000;
        limitAuraFade = (task->frame - 8) * 512;
    }
    risingAuraX = task->framesLeft;
    risingAuraY = 0;
    risingAuraZ = task->valueA;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&risingAuraScaleX, (PsxMatrixNode *)risingAuraWork);
    limitAuraRequest = GetDrawingOfSet(0, limitEffectSet);
    DrawLimitAuraModel((PsxTurnMatrix *)risingAuraWork);
    if (!battlePaused && task->frame++ == 15) {
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Task that draws one ring of the limit aura that closes in, for sixteen frames.
 * HOW: The width shrinks from a large ring to nothing at frame 14. The model comes up from
 *      faded in the first half and fades again in the second. It uses its own palette and
 *      texture shift. Each empty if (0) is a test the compiler left out: no code of it is left,
 *      only a gap in the order the registers are used.
 * Entry: none; reads the running draw task.
 * Exit: nothing; the aura is drawn. */
/* @implements 0x005C062F ff7 DrawClosingLimitAura */
void DrawClosingLimitAura(void)
{
    OverlayTask *task;

    task = &drawTasks[currentDrawTask];
    if (!(closingAuraReady & 1)) {
        closingAuraReady |= 1;
        closingAuraWork = (EffectScratchWork *)GetScratchpad(0);
    }
    if (0) {
        OutputDebugStringA((int)"BLUE \n");
    }
    closingAuraScaleY = PsxSin((14 - task->frame) * 128) + 0x1000;
    closingAuraScaleZ = (14 - task->frame) * 0x400;
    closingAuraScaleX = closingAuraScaleZ;
    if (task->frame < 8) {
        limitAuraFade = task->frame * -0x1000 / 8 + 0x1000;
    } else {
        limitAuraFade = (task->frame - 8 << 12) / 8;
    }
    closingAuraX = task->framesLeft;
    closingAuraY = 0;
    closingAuraZ = task->valueA;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&closingAuraScaleX, (PsxMatrixNode *)closingAuraWork);
    limitAuraRequest = GetDrawingOfSet(2, limitEffectSet);
    limitAuraTextureScroll = 128;
    limitAuraPalette = 128;
    DrawLimitAuraModel((PsxTurnMatrix *)closingAuraWork);
    if (!battlePaused && task->frame++ == 15) {
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Task that starts a spark of the limit aura in each of 23 frames.
 * HOW: Each spark gets the place of the aura, one of five palettes in turn, a random direction
 *      with length 200, and the direction at a right angle to it for its curve. It stands still
 *      while the battle is paused.
 * Entry: none; reads the running draw task.
 * Exit: nothing; draw tasks are started. */
/* @implements 0x005C07C0 ff7 StartLimitSparksTask */
void StartLimitSparksTask(void)
{
    PictureEffectTask *spark;
    int curPaletteStep;
    OverlayTask *task;
    int angle;

    task = &drawTasks[currentDrawTask];
    if (battlePaused) {
    } else {
        curPaletteStep = 1;
        spark = (PictureEffectTask *)&drawTasks[StartDrawTask((int)LimitSparkTask)];
        spark->state = (task->frame + curPaletteStep) % 5;
        *(Block8 *)((char *)spark + 4) = *(Block8 *)((char *)task + 4);
        angle = rand() & 0xfff;
        spark->stepX = PsxSin(angle) * 200 >> 12;
        spark->stepY = PsxCos(angle) * 200 >> 12;
        spark->valueB = spark->stepY;
        spark->pictureIndex = -spark->stepX;
        task->frame++;
        if (task->frame > 22) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task that draws a spark that flies to the middle of the limit aura in eight
 *      frames.
 * HOW: The distance shrinks evenly to 0, and a sine moves the spark sideways, so that it flies
 *      in a curve. The picture faces the camera. It starts close to the camera and moves back
 *      to its true place while it grows to twice its size. The state of the task is the number
 *      of the palette.
 * Entry: none; reads the running draw task.
 * Exit: nothing; the spark is drawn. */
/* @implements 0x005C08C3 ff7 LimitSparkTask */
void LimitSparkTask(void)
{
    PsxTurnMatrix *sparkMatrix;
    int theCurve;
    int nearness;
    int flagWord;
    PictureEffectTask *theTask;
    int cameraPlace[2];
    int thisViewDepth;
    int unused;

    theTask = (PictureEffectTask *)&drawTasks[currentDrawTask];
    limitSparkRequest = GetSecondOfSet(3, limitEffectSet);
    limitSparkTexture = GetBattleTexture(1, battleResources);
    nearness = 0x1000 - (theTask->frame << 12) / 8;
    theCurve = PsxSin(nearness / 2);
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)theTask + 4), (EffectScratchWork *)cameraPlace, &flagWord);
    sparkMatrix = PlaceScaledBillboard((EffectScratchVector *)((int)theTask + 4), (nearness * -0x500 >> 12) + 0xa00, (512 - thisViewDepth) * nearness >> 12);
    sparkMatrix->transX += (theTask->stepX * nearness >> 12) + (theTask->valueB * theCurve >> 11);
    sparkMatrix->transY += (theTask->stepY * nearness >> 12) + (theTask->pictureIndex * theCurve >> 11);
    PsxSetTransMatrix((PsxMatrixNode *)sparkMatrix);
    limitSparkPalette = limitSparkPalettes[theTask->state];
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&limitSparkRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        theTask->frame++;
        if (theTask->frame >= 8) {
            theTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task that starts the ring of a limit aura four times.
 * HOW: Starts the drawing routine in the frames 0, 4, 8 and 12 with a copy of its own place,
 *      then ends. It stands still while the battle is paused.
 * Entry: none; reads the running draw task.
 * Exit: nothing; draw tasks are started. */
/* @implements 0x005C0A6F ff7 RepeatLimitAuraTask */
void RepeatLimitAuraTask(void)
{
    int slot;
    int ring;
    OverlayTask *oneTask;

    oneTask = &drawTasks[currentDrawTask];
    if (battlePaused) {
    } else {
        if (!(oneTask->frame & 3)) {
            slot = StartDrawTask(oneTask->followUp);
            ring = slot * 32 + (int)&drawTasks[0].state;
            *(Block8 *)((char *)ring + 4) = *(Block8 *)((char *)oneTask + 4);
        }
        if (oneTask->frame++ == 12) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Starts a task that lays the grey over the screen for a moment. Nothing in the
 *      program calls it.
 * HOW: Takes an effect task for it.
 * Entry: nothing.
 * Exit: nothing; an effect task is started. */
/* @implements 0x005C0B03 ff7 StartShortScreenFade */
void StartShortScreenFade(void)
{
    StartEffectTask((int)ShortScreenFadeTask);
}

/* WHAT IT DOES: Task that lays the grey over the screen in one frame and takes it back two
 *      frames later.
 * HOW: It is started as an effect task but reads and ends the running draw task, which is a
 *      mistake. It stands still while the battle is paused.
 * Entry: none; reads the running draw task.
 * Exit: nothing; the screen fade is started and taken back. */
/* @implements 0x005C0B15 ff7 ShortScreenFadeTask */
void ShortScreenFadeTask(void)
{
    OverlayTask *task;

    task = &drawTasks[currentDrawTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            FadeScreenToWhite(1);
        }
        if (task->frame == 2) {
            FadeScreenFromWhite(1);
            task->state = 0xffff;
        }
        task->frame++;
    }
}
