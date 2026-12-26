#include "game.h"

/* WHAT IT DOES: Loads the drawings of this limit break: 3 models and sprites from the folder
 *      LIMIT/IYASHI.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x005AF2C0 ff7 LoadHealingWindDrawings */
void LoadHealingWindDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !healingWindDrawings) {
        fileCount = 3;
        files = healingWindFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("LIMIT/IYASHI", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&healingWindDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the pictures and the sound of Aerith's limit break Healing Wind.
 * HOW: Loads the drawings when needed, sets the packet memory back to its beginning and starts
 *      the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x005AF350 ff7 PlayHealingWind */
int PlayHealingWind(int targetMask, int actor)
{
    LoadHealingWindDrawings();
    healingWindPacketPointer = (PsxTexturedPacket *)psxPacketBuffer;
    StartHealingWind(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts the task that runs Healing Wind and empties the list of the 100 ribbons
 *      of wind.
 * HOW: The actor's place is kept as an address, so the wind follows her. The address of her
 *      model number is kept as well but never read.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x005AF376 ff7 StartHealingWind */
void StartHealingWind(int targetMask, int actor)
{
    int taskAddress;
    int index;

    taskAddress = StartEffectTask((int)RunHealingWind) * 32 + (int)&effectTasks[0].state;
    healingWindTargetMask = targetMask;
    healingWindActor = actor;
    healingWindActorModel = actor * 0x1aec + (int)&battleActorStates[0].modelId;
    healingWindActorPlace = (PsxShortVector *)(actor * 0x1aec + (int)&battleActorStates[0].x);
    for (index = 0; index < 100; index++) {
        healingWindRibbons[index].inUse = 0;
    }
}

/* WHAT IT DOES: Runs Healing Wind frame by frame: a light at Aerith's body, ribbons of wind
 *      round her, and lights that run down round every target.
 * HOW: Frame 0 plays the sound, frame 11 starts the light and the task of the wind. From then
 *      on a ribbon is started every fourth frame for 80 frames, the later the wider and higher.
 *      Frame 52 starts the light round every target. The task ends after frame 91.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x005AF3FE ff7 RunHealingWind */
void RunHealingWind(void)
{
    int reach;
    int notUsed[8];
    MovingEffectTask *part;
    int slot;
    int unused;
    EffectTask *mainTaskAt;
    int rise;
    HealingWindRibbon *ribbonPointer;
    int frames;
    int unusedNow[9];

    mainTaskAt = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        frames = mainTaskAt->frame;
        if (!frames) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)(healingWindActor * 0x1aec + (int)&battleActorStates[0].x)), 34);
        }
        if (frames == 11) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHealingWindLight)];
        }
        if (frames == 11) {
            StartEffectTask((int)RunHealingWindRibbons);
        }
        if (frames == 52) {
            for (slot = 0; slot < 10; slot++) {
                if (healingWindTargetMask & 1 << slot) {
                    part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunHealingWindSpiral)];
                    part->x = slot;
                    part->z = battleActorStates[slot].bodyRadius;
                    part->valueA = 0xfc18;
                    part->stepX = 0;
                    part->stepZ = rand() & 0xfff;
                    part->valueB = 512;
                }
            }
        }
        if (frames < 11) {
        } else {
            frames -= 11;
            if (frames < 80 && !(frames % 4)) {
                ribbonPointer = TakeHealingWindRibbon();
                if (ribbonPointer) {
                    reach = frames * 25 + 1000;
                    rise = frames * 6 + 500;
                    ribbonPointer->distance = rand() % reach + reach;
                    ribbonPointer->height = -(rand() % rise) - rise;
                    ribbonPointer->depth = 0;
                    ribbonPointer->angle = rand() & 0xfff;
                    ribbonPointer->angleStep = (rand() & 0x3f) + 128;
                    ribbonPointer->nextPoint = 0;
                    ribbonPointer->frame = 0;
                }
            }
        }
        if (mainTaskAt->frame == 91) {
            mainTaskAt->state = 0xffff;
        }
        mainTaskAt->frame++;
    }
}

/* WHAT IT DOES: Draws the light between two parts of Aerith's body.
 * HOW: Its place is halfway between the same point of the body parts 12 and 17. It faces the
 *      camera, grows to half its size in 10 frames, stays for 30 and shrinks away in 10.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x005AF635 ff7 DrawHealingWindLight */
void DrawHealingWindLight(void)
{
    int secondBoneMatrix[8];
    int firstBoneMatrix[8];
    int thisRelativeMatrix[8];
    int projectionFlags;
    EffectTask *light;
    int framesWord;
    int secondX;
    int curSecondY;
    int secondZLocal;
    int thisUnused;
    int thisSize;
    int firstXWord;
    int first_y;
    int firstZWord;
    int unused;

    light = &effectTasks[currentEffectTask];
    healingWindLightModel = GetDrawingOfSet(0, healingWindDrawings);
    GetActorBoneMatrix(healingWindActor, 12, (PsxTurnMatrix *)firstBoneMatrix);
    MakeMatrixRelative((PsxTurnMatrix *)battleCameraMatrix, (PsxTurnMatrix *)firstBoneMatrix, (PsxTurnMatrix *)thisRelativeMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)thisRelativeMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)thisRelativeMatrix);
    PsxRotTrans((EffectScratchVector *)healingWindBonePoint, (EffectScratchWork *)&firstXWord, &projectionFlags);
    GetActorBoneMatrix(healingWindActor, 17, (PsxTurnMatrix *)secondBoneMatrix);
    MakeMatrixRelative((PsxTurnMatrix *)battleCameraMatrix, (PsxTurnMatrix *)secondBoneMatrix, (PsxTurnMatrix *)thisRelativeMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)thisRelativeMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)thisRelativeMatrix);
    PsxRotTrans((EffectScratchVector *)healingWindBonePoint, (EffectScratchWork *)&secondX, &projectionFlags);
    light->z = (firstXWord + secondX) / 2;
    light->valueA = (first_y + curSecondY) / 2;
    light->stepX = (firstZWord + secondZLocal) / 2;
    framesWord = light->frame;
    if (framesWord < 10) {
        thisSize = framesWord * 0x800 / 10;
    } else {
        framesWord -= 10;
        if (framesWord < 30) {
            thisSize = 0x800;
        } else {
            framesWord -= 30;
            if (framesWord < 10) {
                thisSize = framesWord * -0x800 / 10 + 0x800;
            } else {
                light->state = 0xffff;
                return;
            }
        }
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)light + 8), thisSize, 0);
    healingWindPacketPointer = DrawEffectModel((ModelDrawRequest *)&healingWindLightModel, battleOrderingTable + 112, 12, healingWindPacketPointer);
    if (!battlePaused) {
        light->frame++;
    }
}

/* WHAT IT DOES: Lets a light run down round one target in a spiral and then tells the battle of
 *      the healing.
 * HOW: Each frame starts a picture at a point beside the body, which turns by an eighth of a
 *      circle per frame and comes down 33 units from 1000 above. Odd and even frames show two
 *      different pictures. The task ends after 30 frames.
 * Entry: the task slot of the running effect (currentEffectTask); x is the target, z the
 *        radius, stepZ the angle and valueB its step.
 * Exit: nothing. */
/* @implements 0x005AF81A ff7 RunHealingWindSpiral */
void RunHealingWindSpiral(void)
{
    int turnMatrix[8];
    TargetSequenceTask *curPicture;
    int curUnused;
    ShownEffectTask *task;
    s16 place[2];
    s16 placeZ;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    if (!(task->frame % 1)) {
        healingWindSpiralTurnY = task->stepZ;
        PsxRotMatrixYXZ((EffectScratchVector *)healingWindSpiralTurn, (PsxMatrix *)turnMatrix);
        PsxApplyMatrixSV((PsxMatrix *)turnMatrix, (EffectScratchVector *)((int)task + 8), (PointWork *)place);
        place[0] += battleActorStates[task->x].x;
        place[1] += battleActorStates[task->x].y;
        placeZ += battleActorStates[task->x].z;
        curPicture = (TargetSequenceTask *)&effectTasks[StartEffectTask((int)DrawHealingWindTwinkle)];
        *(Block8 *)((char *)curPicture + 8) = *(Block8 *)place;
        if (task->frame & 1) {
            curPicture->picture = (int)GetSecondOfSet(1, healingWindDrawings);
            curPicture->texture = GetSpriteOfSet(1, healingWindDrawings);
        } else {
            curPicture->picture = (int)GetSecondOfSet(2, healingWindDrawings);
            curPicture->texture = GetSpriteOfSet(2, healingWindDrawings);
        }
        curPicture->size = 0x1000;
    }
    task->stepZ = task->stepZ + task->valueB & 0xfff;
    task->valueA -= -33;
    task->frame++;
    if (task->frame >= 30) {
        ShowTargetHit(task->x);
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one picture that the spiral leaves behind.
 * HOW: Plays the sprite frame by frame, facing the camera, and ends the task after its last
 *      frame.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x005AF9EF ff7 DrawHealingWindTwinkle */
void DrawHealingWindTwinkle(void)
{
    TargetSequenceTask *task;

    task = (TargetSequenceTask *)&effectTasks[currentEffectTask];
    healingWindTwinkleAnimation = (int *)task->picture;
    healingWindTwinkleTexture = (int)task->texture;
    healingWindTwinkleFrame = task->frame;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 8), task->size, 0);
    healingWindPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&healingWindTwinkleAnimation, battleOrderingTable + 112, 12, healingWindPacketPointer);
    if (!battlePaused && healingWindTwinkleAnimation) {
        task->frame++;
        if (task->frame >= *(int *)((char *)*healingWindTwinkleAnimation + 4)) {
            task->target = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws all ribbons of wind that are in use.
 * HOW: Goes through the 100 entries of the list; the task ends in the first frame in which none
 *      is in use.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x005AFAAD ff7 RunHealingWindRibbons */
void RunHealingWindRibbons(void)
{
    int theUsed;
    int index;
    s16 *taskState;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    theUsed = 0;
    for (index = 0; index < 100; index++) {
        if (healingWindRibbons[index].inUse) {
            MoveHealingWindRibbon(&healingWindRibbons[index]);
            theUsed++;
        }
    }
    if (!theUsed) {
        *taskState = 0xffff;
    }
}

/* WHAT IT DOES: Moves one ribbon of wind on by a frame and draws it.
 * HOW: The new end is worked out from the ribbon's angle, distance and height, seen from the
 *      actor, and written to its ring of eight points. Then the angle goes on, the distance
 *      loses a quarter and the height an eighth. In its 20th frame the entry is freed. While
 *      the battle is paused it is only drawn.
 * Entry: the ribbon.
 * Exit: nothing. */
/* @implements 0x005AFB27 ff7 MoveHealingWindRibbon */
void MoveHealingWindRibbon(HealingWindRibbon *ribbon)
{
    int turnMatrix[11];

    if (!battlePaused && (healingWindRibbonTurnY = ribbon->angle, PsxRotMatrixYXZ((EffectScratchVector *)healingWindRibbonTurn, (PsxMatrix *)turnMatrix), PsxApplyMatrixSV((PsxMatrix *)turnMatrix, (EffectScratchVector *)((int)ribbon + 12), (PointWork *)(ribbon->nextPoint * 8 + (int)ribbon + 28)), *(s16 *)((char *)ribbon + ribbon->nextPoint * 8 + 28) += healingWindActorPlace->x, *(s16 *)((char *)ribbon + ribbon->nextPoint * 8 + 30) += healingWindActorPlace->y, *(s16 *)((char *)ribbon + ribbon->nextPoint * 8 + 32) += healingWindActorPlace->z, ribbon->nextPoint = ribbon->nextPoint + 1 & 7, ribbon->angle = ribbon->angle + ribbon->angleStep & 0xfff, ribbon->distance -= ribbon->distance >> 2, ribbon->height -= ribbon->height >> 3, (++ribbon->frame) > 19)) {
        ribbon->inUse = 0;
    } else {
        DrawHealingWindRibbon(ribbon);
    }
}

/* WHAT IT DOES: Draws one ribbon of wind.
 * HOW: The number of points shown follows the age: it grows to 8, stays, and falls again from
 *      frame 13 on. The ribbon goes from the oldest of these points to the newest; it gets
 *      narrower and brighter that way.
 * Entry: the ribbon.
 * Exit: nothing. */
/* @implements 0x005AFC93 ff7 DrawHealingWindRibbon */
void DrawHealingWindRibbon(HealingWindRibbon *ribbon)
{
    DrawingList *faceDepth;
    int ringIndex;
    s16 newLower[2];
    s16 theNewLowerZ;
    s16 newUpperRoom[2];
    s16 newUpperZ;
    s16 oldLower[2];
    s16 oldLowerZ;
    int indexKept;
    s16 oneOldUpper[2];
    s16 oldUpperZWord;
    PsxShadedQuad *quad;
    int point_count;
    int flags;
    int oneGrey;
    int halfWidthWord;
    int interpolation;

    oneGrey = 0x3a000000;
    if (ribbon->frame <= 8) {
        point_count = ribbon->frame;
    } else if (ribbon->frame <= 12) {
        point_count = 8;
    } else if (ribbon->frame <= 20) {
        point_count = 20 - ribbon->frame;
    } else {
        return;
    }
    if (point_count < 2) {
    } else {
        PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
        UpdateGteMatrices();
        halfWidthWord = point_count * 20;
        ringIndex = ribbon->nextPoint - point_count & 7;
        for (indexKept = 1; indexKept < point_count; indexKept++) {
            oldLower[0] = *(s16 *)((char *)ribbon + ringIndex * 8 + 28);
            oneOldUpper[0] = oldLower[0];
            oneOldUpper[1] = *(s16 *)((char *)ribbon + ringIndex * 8 + 30) - halfWidthWord;
            oldLower[1] = *(s16 *)((char *)ribbon + ringIndex * 8 + 30) + halfWidthWord;
            oldLowerZ = *(s16 *)((char *)ribbon + ringIndex * 8 + 32);
            oldUpperZWord = oldLowerZ;
            ringIndex = ringIndex + 1 & 7;
            halfWidthWord -= 20;
            newLower[0] = *(s16 *)((char *)ribbon + ringIndex * 8 + 28);
            newUpperRoom[0] = newLower[0];
            newUpperRoom[1] = *(s16 *)((char *)ribbon + ringIndex * 8 + 30) - halfWidthWord;
            newLower[1] = *(s16 *)((char *)ribbon + ringIndex * 8 + 30) + halfWidthWord;
            theNewLowerZ = *(s16 *)((char *)ribbon + ringIndex * 8 + 32);
            newUpperZ = theNewLowerZ;
            quad = (PsxShadedQuad *)healingWindPacketPointer;
            faceDepth = PsxRotAverage4((QuadCorners *)oneOldUpper, (SmokeEffectTask *)oldLower, (TrailEdge *)newUpperRoom, (SmokeEffectTask *)newLower, (int)&interpolation, &flags);
            if ((int)faceDepth > 0) {
                quad->tag = 0x8000000;
                quad->colour1 = oneGrey;
                quad->colour0 = oneGrey;
                oneGrey += 0x101010;
                quad->colour3 = oneGrey;
                quad->colour2 = oneGrey;
                DrawPsxPrimitive((PsxPacket *)quad);
            }
        }
    }
}

/* WHAT IT DOES: Takes a free ribbon of the list.
 * HOW: Looks for the first entry that is not in use and marks it.
 * Entry: none.
 * Exit: the ribbon, 0 when all 100 are in use. */
/* @implements 0x005AFE8B ff7 TakeHealingWindRibbon */
HealingWindRibbon *TakeHealingWindRibbon(void)
{
    int index;

    for (index = 0; index < 100; index++) {
        if (!healingWindRibbons[index].inUse) {
            healingWindRibbons[index].inUse = 1;
            return &healingWindRibbons[index];
        }
    }
    return 0;
}
