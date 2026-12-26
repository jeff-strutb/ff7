#include "game.h"

/* WHAT IT DOES: Loads the sprite for the spell Death.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the one sprite of the folder magic/deth, smoke, with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the effect is loaded. */
/* @implements 0x00561B00 ff7 LoadDeathEffect */
void LoadDeathEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !deathSet) {
        myDrawingCount = 1;
        drawings = deathFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("magic/deth", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&deathSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Death.
 * HOW: Loads the sprite if needed and starts the effect.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: always 0. */
/* @implements 0x00561B90 ff7 StartDeathEffect */
int StartDeathEffect(int targets, int user)
{
    LoadDeathEffect();
    StartDeathOnTargets(targets, user);
    return 0;
}

/* WHAT IT DOES: Starts the tasks of the effect of Death.
 * HOW: Starts the task that gives the effects their packet buffer and the task that sets the
 *      stage, and keeps targets and caster. The ring of smoke puffs begins at 0.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing; targets and caster are kept. */
/* @implements 0x00561BAC ff7 StartDeathOnTargets */
void StartDeathOnTargets(int targets, int user)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)PlaceDeathReaper);
    deathEffectTargets = targets;
    deathEffectUser = user;
    deathNextPuff = 0;
}

/* WHAT IT DOES: Works out where the reaper of Death rises and which way it looks, and starts
 *      the smoke there.
 * HOW: With one target, and when the attack is no limit break, the place is on the axis of the
 *      target, its body radius plus 224 away. Otherwise it is on the line between the caster
 *      and the middle of the targets, the caster's radius plus 448 away; the direction is
 *      measured with an angle from the z axis. Both lengths are held to 1900. The place is
 *      moved 300 down and never lies below the ground. The task that does this lives for one
 *      frame only.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the place of the reaper is kept, and one task goes on with 0 for one target or
 *        1 for all. */
/* @implements 0x00561BF7 ff7 PlaceDeathReaper */
void PlaceDeathReaper(void)
{
    int matrix[8];
    MovingEffectTask *effect;
    s16 offset[2];
    s16 thisOffsetZ;
    int onlyTarget;
    int targetCount;
    int actorNow;
    int distance;
    s16 turn[2];
    s16 thisAngleZ;
    int thisTurnAxis;
    int turnSide;
    int unusedKept[2];

    actorNow = 0;
    for (targetCount = 0; actorNow < 10; actorNow++) {
        if (deathEffectTargets & 1 << actorNow) {
            targetCount++;
            if (targetCount == 1) {
                onlyTarget = actorNow;
            }
        }
    }
    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    effect->state = 0xffff;
    if (targetCount == 1 && battleActorStates[deathEffectUser].actionKind != 20) {
        effect = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunDeathSmoke)];
        GetActorBonePosition(onlyTarget, battleActorStates[onlyTarget].attachPart10, (PointWork *)((int)effect + 4));
        distance = battleActorStates[onlyTarget].bodyRadius + 224;
        if (distance > 0x76c) {
            distance = 0x76c;
        }
        effect->stepX = battleActorStates[onlyTarget].turnY;
        effect->stepZ = distance;
        effect->valueB = 0;
        effect->valueD = 0;
    } else {
        effect = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunDeathSmoke)];
        GetActorBonePosition(deathEffectUser, battleActorStates[deathEffectUser].attachPart10, (PointWork *)((int)effect + 4));
        distance = battleActorStates[deathEffectUser].bodyRadius + 448;
        if (distance > 0x76c) {
            distance = 0x76c;
        }
        effect->stepZ = distance;
        effect->valueB = 0;
        effect->valueD = 1;
        GetTargetsCentre(deathEffectTargets, (PointWork *)&deathTargetsX);
        deathDirectionX = deathTargetsX - effect->x;
        deathDirectionY = 0;
        deathDirectionZ = deathTargetsZ - effect->z;
        PsxVectorNormal((EffectScratchWork *)&deathDirectionX, (EffectScratchWork *)&deathDirectionX);
        effect->stepX = AngleBetweenVectors((ScaleWork *)deathForwardAxis, (ScaleWork *)&deathDirectionX, (EffectScratchWork *)&thisTurnAxis);
        if (turnSide < 0) {
            effect->stepX = -effect->stepX;
        }
    }
    turn[0] = 0;
    turn[1] = effect->stepX;
    thisAngleZ = 0;
    PsxRotMatrix((EffectScratchVector *)turn, (PsxTurnMatrix *)matrix);
    offset[0] = 0;
    offset[1] = 0;
    thisOffsetZ = -distance;
    PsxApplyMatrixSV((PsxMatrix *)matrix, (EffectScratchVector *)offset, (PointWork *)offset);
    effect->x += offset[0];
    effect->y += offset[1] + 300;
    effect->z += thisOffsetZ;
    if (effect->y > 0) {
        effect->y = 0;
    }
    *(Block8 *)&deathReaperX = *(Block8 *)((char *)effect + 4);
    PlayEffectSound(40, GetSoundPan((EffectScratchVector *)((int)effect + 4)), 421);
}

/* WHAT IT DOES: Lets the smoke of Death gather and flow, darkens the stage and calls the
 *      reaper.
 * HOW: Frames 1 to 16 start four puffs a frame high above the place, which are pulled to it.
 *      Frames 6 to 26 start five puffs a frame that sink in a widening circle. Frame 30 starts
 *      the reaper, in the form for one target or for all. Frames 21 to 95 start puffs on the
 *      ground that are pushed outwards, one more each frame up to five. The puffs stand in a
 *      ring of 144 records. The stage goes to half dark in 10 frames and gets light again from
 *      frame 95; the task ends on frame 103. It halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00561F1F ff7 RunDeathSmoke */
void RunDeathSmoke(void)
{
    MovingEffectTask *effect;
    MovingEffectTask *part;
    int random;
    int puffIndex;
    int theI;
    int puffSize;
    s16 darkness;

    if (battlePaused) {
    } else {
        effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
        if (effect->frame == 30) {
            if (effect->valueD) {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunDeathReaperOnAll)];
            } else {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunDeathReaperOnOne)];
            }
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)effect + 4);
            part->stepX = effect->stepX;
        }
        if (effect->frame >= 1 && effect->frame <= 16) {
            puffIndex = deathNextPuff;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDeathSmokeGathering)];
            part->valueD = puffIndex;
            puffSize = 0x12aa;
            for (theI = 0; theI < 4; theI++) {
                random = rand() % 0x1000 + 0x800;
                deathPuffs[puffIndex].x = effect->x + rand() % 0x708 + (-900);
                deathPuffs[puffIndex].y = effect->y - 0xa5a;
                deathPuffs[puffIndex].z = effect->z + rand() % 0x708 + (-900);
                deathPuffs[puffIndex].size = puffSize * random >> 12;
                puffIndex++;
                if (puffIndex >= 144) {
                    puffIndex = 0;
                }
            }
            deathNextPuff = puffIndex;
        }
        if (effect->frame >= 6 && effect->frame <= 26) {
            puffSize = 0x12aa;
            for (theI = 0; theI < 5; theI++) {
                random = rand() % 0x800 + 0x700;
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDeathSmokeSinking)];
                *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)effect + 4);
                part->y -= 0x9f6;
                part->stepX = (deathNextPuff + theI & 0xfff) * 64;
                part->stepY = rand() % 28 + 32;
                part->stepZ = puffSize * random >> 12;
                part->valueB = rand() % 30 + 28;
                part->valueC = rand() % 60 + 220;
                part->stepC = rand() % 15 + 20;
            }
        }
        if (effect->frame >= 21 && effect->frame <= 95) {
            puffIndex = deathNextPuff;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDeathSmokeSpreading)];
            part->valueD = puffIndex;
            puffSize = 0x12aa;
            effect->valueB++;
            if (effect->valueB >= 5) {
                effect->valueB = 5;
            }
            for (theI = 0; theI < effect->valueB; theI++) {
                random = rand() % 0xc00 + 0x700;
                deathPuffs[puffIndex].x = effect->x + rand() % 0x44c + (-550);
                deathPuffs[puffIndex].y = effect->y;
                deathPuffs[puffIndex].z = effect->z + rand() % 0x44c + (-550);
                deathPuffs[puffIndex].size = puffSize * random >> 12;
                puffIndex++;
                if (puffIndex >= 144) {
                    puffIndex = 0;
                }
            }
            deathNextPuff = puffIndex;
        }
        if (effect->frame < 10) {
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
            darkness = effect->frame * 204;
        } else if (effect->frame >= 95) {
            darkness = 0x800 - (effect->frame - 95) * 256;
            if (darkness < 0) {
                darkness = 0;
            }
        } else {
            darkness = 0x800;
        }
        if (effect->frame >= 103) {
            darkness = 0;
            effect->state = 0xffff;
        }
        stageFadeLevel = darkness;
        effect->frame++;
    }
}

/* WHAT IT DOES: Shows the reaper of Death that strikes one target, its scythe's trail, the
 *      sounds and the hit.
 * HOW: On frame 1 it reports the place and turn of the creature to the battle, which shows it,
 *      and on frame 55 it ends it. The trail of the scythe is drawn on frames 24 to 39 and
 *      grows until frame 30. On frame 40 the targets show their hits; the last sound is only
 *      played when one is really hit. The task ends on frame 65. It does not halt while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00562415 ff7 RunDeathReaperOnOne */
void RunDeathReaperOnOne(void)
{
    int spareUsed[8];
    EffectTask *reaper;
    int notUsed[2];
    int hitCountWord;
    int i;
    int unused[2];
    ImpactRecord *report;

    reaper = &effectTasks[currentEffectTask];
    if (reaper->frame == 1) {
        report = NewEffectMessage(1);
        *(Block8 *)((char *)report + 4) = *(Block8 *)((char *)reaper + 4);
        report->angle = reaper->stepX + 0x800 & 0xfff;
        PlayEffectSound(41, GetSoundPan((EffectScratchVector *)((int)reaper + 4)), 420);
    } else if (reaper->frame == 55) {
        NewEffectMessage(2);
    }
    if (reaper->frame > 23 && reaper->frame < 40) {
        if (reaper->frame < 31) {
            DrawDeathScytheTrail(1);
        } else {
            DrawDeathScytheTrail(0);
        }
    } else if (reaper->frame == 1) {
        deathTrailNext = 0;
        deathTrailOldest = 0;
        deathTrailCount = 0;
        for (i = 0; i < 16; i++) {
            deathTrail[i].inUse = 0;
        }
    }
    if (reaper->frame == 24) {
        PlayEffectSound(41, GetSoundPan((EffectScratchVector *)((int)reaper + 4)), 419);
    }
    if (reaper->frame == 40) {
        i = 0;
        for (hitCountWord = 0; i < 10; i++) {
            if (deathEffectTargets & 1 << i) {
                ShowTargetHit(i);
                if (hitTargetMask & 1 << i) {
                    hitCountWord++;
                }
            }
        }
        if (hitCountWord) {
            PlayEffectSound(41, GetSoundPan((EffectScratchVector *)((int)reaper + 4)), 424);
        }
    }
    if (reaper->frame >= 65) {
        reaper->state = 0xffff;
    }
    reaper->frame++;
}

/* WHAT IT DOES: Keeps the last eight places of the scythe's blade and draws the trail between
 *      them.
 * HOW: Two points of the weapon bone of the creature, bone 6 of actor 3, give an edge. While
 *      the trail grows the edge goes into a ring of eight; the oldest edge falls out when the
 *      ring is full. Afterwards one edge falls out per frame. The trail goes from nearly black
 *      at its oldest edge to a dull red.
 * Entry: 1 while the trail grows, 0 while it only fades.
 * Exit: nothing. */
/* @implements 0x00562624 ff7 DrawDeathScytheTrail */
void DrawDeathScytheTrail(int growing)
{
    int myEdgeCount;
    int step;
    int unused;
    int used;
    int thisFollowing;
    TracedPoint *work;
    int edge;
    int theBladeEnd;
    int outerPointZ;
    int curBladeStart;
    int theBladeStartZ;

    work = (TracedPoint *)GetScratchpad(0);
    GetDeathBonePoint(3, 6, (EffectScratchVector *)deathBladeStart, (PointWork *)&curBladeStart);
    GetDeathBonePoint(3, 6, (EffectScratchVector *)deathBladeEnd, (PointWork *)&theBladeEnd);
    if (growing) {
        edge = deathTrailNext;
        thisFollowing = deathTrailOldest;
        used = deathTrailCount;
        *(Block8 *)((char *)deathTrail + edge * 32) = *(Block8 *)&curBladeStart;
        *(Block8 *)((char *)deathTrail + edge * 32 + 8) = *(Block8 *)&theBladeEnd;
        deathTrail[edge].inUse = 1;
        edge++;
        used++;
        if (used >= 8) {
            used = 8;
        }
        if (edge >= 8) {
            edge = 0;
        }
        if (edge == thisFollowing) {
            deathTrail[thisFollowing].inUse = 0;
            thisFollowing++;
            used--;
            if (used < 0) {
                used = 0;
            }
            if (thisFollowing >= 8) {
                thisFollowing = 0;
            }
        }
        deathTrailNext = edge;
        deathTrailOldest = thisFollowing;
        deathTrailCount = used;
    } else if (deathTrailOldest != deathTrailNext) {
        thisFollowing = deathTrailOldest;
        deathTrail[thisFollowing].inUse = 0;
        thisFollowing++;
        if (thisFollowing >= 8) {
            thisFollowing = 0;
        }
        deathTrailOldest = thisFollowing;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    PsxSetFarColour(104, 40, 40);
    work->edgeColour = 16;
    work->baseColour = 16;
    used = deathTrailOldest;
    myEdgeCount = deathTrailCount;
    ProjectDeathTrailEdge(work, (EffectScratchVector *)(used * 32 + (int)&deathTrail[0].innerX), (EffectScratchVector *)(used * 32 + (int)&deathTrail[0].outerX));
    edge = used;
    for (step = 1;; edge++, step++) {
        if (edge >= 8) {
            edge = 0;
        }
        thisFollowing = edge + 1;
        if (thisFollowing >= 8) {
            thisFollowing = 0;
        }
        if (!deathTrail[thisFollowing].inUse) {
            break;
        }
        work->lastScreenPoint = work->screenPoint;
        work->lastScreenPointB = work->screenPointB;
        work->lastDrawDepthA = *(int *)((char *)work + 336);
        work->lastDrawDepthB = *(int *)((char *)work + 340);
        work->lastInverseWA = *(int *)((char *)work + 376);
        work->lastInverseWB = *(int *)((char *)work + 380);
        work->lastDepth = work->depth;
        work->lastEdgeColour = work->edgeColour;
        ProjectDeathTrailEdge(work, (EffectScratchVector *)(thisFollowing * 32 + (int)&deathTrail[0].innerX), (EffectScratchVector *)(thisFollowing * 32 + (int)&deathTrail[0].outerX));
        DrawDeathTrailQuad(work, step, myEdgeCount);
    }
}

/* WHAT IT DOES: Draws one piece of the scythe's trail between two edges.
 * HOW: The colour goes from the base colour to the far colour with the number of the piece; the
 *      older edge keeps the colour of the piece before. It is a see-through face with four
 *      colours, and each corner gets its own depth.
 * Entry: the work area with both edges, the number of the piece, the number of pieces.
 * Exit: nothing; the packet pointer of the effects is set. */
/* @implements 0x00562932 ff7 DrawDeathTrailQuad */
void DrawDeathTrailQuad(TracedPoint *work, int step, int stepCount)
{
    int depthHere;
    int ownUnused;
    int blend;
    PsxShadedQuad *packet;
    int lastColour;
    int newColour;

    blend = 0x1000 / stepCount * step;
    PsxDpqColour((ColourBytes *)((int)work + 212), blend, (ColourBytes *)((int)work + 216));
    newColour = work->edgeColour;
    lastColour = work->lastEdgeColour;
    packet = GetPrimitiveBuffer();
    depthHere = work->lastDepth + work->depth >> 1 >> 2;
    packet->point0 = work->screenPoint;
    packet->point1 = work->screenPointB;
    packet->point2 = work->lastScreenPoint;
    packet->point3 = work->lastScreenPointB;
    packet->colour0 = newColour;
    packet->colour1 = newColour;
    packet->colour2 = lastColour;
    packet->colour3 = lastColour;
    packet->tag = packet->tag & 0xffffff | 0x8000000;
    *(u8 *)((char *)packet + 7) = 58;
    SetPrimitiveCornerDepths(*(int *)((char *)work + 336), *(int *)((char *)work + 376), *(int *)((char *)work + 340), *(int *)((char *)work + 380), work->lastDrawDepthA, work->lastInverseWA, work->lastDrawDepthB, work->lastInverseWB);
    DrawPsxPrimitive((PsxPacket *)packet);
    effectPacketPointer = (PsxTexturedPacket *)packet;
}

/* WHAT IT DOES: Finds the places on the screen of the two ends of one edge of the scythe's
 *      trail.
 * HOW: Keeps the screen place, the depth and the inverse of the fourth number of each end.
 * Entry: the work area, the inner end, the outer end.
 * Exit: nothing; the present edge of the work area is set. */
/* @implements 0x00562A85 ff7 ProjectDeathTrailEdge */
void ProjectDeathTrailEdge(TracedPoint *work, EffectScratchVector *innerEnd, EffectScratchVector *outerEnd)
{
    work->depth = PsxRotTransPersKeepDepth(innerEnd, (ScratchCorners *)((int)work + 48), (EffectScratchWork *)((int)work + 4), (int *)((int)work + 12));
    work->drawDepthA = PsxGetLastDepth();
    work->inverseWA = PsxGetLastInverseW();
    PsxRotTransPersKeepDepth(outerEnd, (ScratchCorners *)((int)work + 52), (EffectScratchWork *)((int)work + 4), (int *)((int)work + 12));
    work->drawDepthB = PsxGetLastDepth();
    work->inverseWB = PsxGetLastInverseW();
}

/* WHAT IT DOES: Gives the place in the battle of a point that hangs on a bone of an actor.
 * HOW: The matrix of the bone holds the camera, so the shift and the turn of the camera are
 *      taken out again with the turned-round camera matrix.
 * Entry: the actor, the bone, the point from the bone, the place for the result.
 * Exit: the point in the battle. */
/* @implements 0x00562B0A ff7 GetDeathBonePoint */
void GetDeathBonePoint(int actor, int bone, EffectScratchVector *point, PointWork *result)
{
    int worldTurn[8];
    s16 bonePlace[2];
    s16 shiftZ;
    int curCameraBack[8];
    int boneMatrix[4];
    int boneShiftXYHere[2];
    int thisBoneShiftZ[2];

    GetActorBoneMatrix(actor, bone, (PsxTurnMatrix *)boneMatrix);
    bonePlace[0] = *(int *)((char *)boneShiftXYHere + 2) - battleCameraTransX;
    bonePlace[1] = *(int *)((char *)boneShiftXYHere + 6) - battleCameraTransY;
    shiftZ = *(int *)((char *)thisBoneShiftZ + 2) - battleCameraTransZ;
    PsxTransposeMatrix((int)battleCameraMatrix, (PsxTurnMatrix *)curCameraBack);
    PsxApplyMatrixSV((PsxMatrix *)curCameraBack, (EffectScratchVector *)bonePlace, (PointWork *)bonePlace);
    PsxMulMatrix0((PsxMatrix *)curCameraBack, (PsxMatrix *)boneMatrix, (PsxTurnMatrix *)worldTurn);
    PsxApplyMatrixSV((PsxMatrix *)worldTurn, point, result);
    result->x += bonePlace[0];
    result->y += bonePlace[1];
    result->z += shiftZ;
}

/* WHAT IT DOES: Shows the reaper of Death that strikes all targets, the sweep of its scythe,
 *      the sounds and the hits.
 * HOW: As with one target, but the creature is not turned round, the sweep is drawn on frames
 *      25 to 43, and the last sound is played in any case. The task ends on frame 65. It does
 *      not halt while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00562BD0 ff7 RunDeathReaperOnAll */
void RunDeathReaperOnAll(void)
{
    int spareUsed[8];
    EffectTask *reaper;
    int notUsed[2];
    int i;
    int unused[2];
    ImpactRecord *report;

    reaper = &effectTasks[currentEffectTask];
    if (reaper->frame == 1) {
        report = NewEffectMessage(1);
        *(Block8 *)((char *)report + 4) = *(Block8 *)((char *)reaper + 4);
        report->angle = reaper->stepX;
        PlayEffectSound(41, GetSoundPan((EffectScratchVector *)((int)reaper + 4)), 420);
    } else if (reaper->frame == 55) {
        NewEffectMessage(2);
    }
    if (reaper->frame > 24 && reaper->frame < 44) {
        if (reaper->frame < 31) {
            DrawDeathSweep(1);
        } else {
            DrawDeathSweep(0);
        }
    } else if (reaper->frame == 1) {
        deathTrailNext = 0;
        deathTrailOldest = 0;
        deathTrailCount = 0;
        for (i = 0; i < 16; i++) {
            deathTrail[i].inUse = 0;
        }
    }
    if (reaper->frame == 24) {
        PlayEffectSound(41, GetSoundPan((EffectScratchVector *)((int)reaper + 4)), 419);
    }
    if (reaper->frame == 40) {
        for (i = 0; i < 10; i++) {
            if (deathEffectTargets & 1 << i) {
                ShowTargetHit(i);
            }
        }
        PlayEffectSound(41, GetSoundPan((EffectScratchVector *)((int)reaper + 4)), 424);
    }
    if (reaper->frame >= 65) {
        reaper->state = 0xffff;
    }
    reaper->frame++;
}

/* WHAT IT DOES: Draws the wide round sweep of the scythe that reaches all targets.
 * HOW: Takes the direction from the reaper to its weapon bone and makes a level edge from 300
 *      to 4400 along it, 700 above the reaper. Up to eight edges are kept in a ring. Between
 *      two neighbours it puts in an edge every 128 of the angle, turned about the reaper, with
 *      the lengths carried on evenly, so that the sweep is round. After its use an edge moves
 *      outwards by 800 at the inner end and by 1600 at the outer one. The colour goes from
 *      nearly black at the oldest edge to a dull red.
 * Entry: 1 while the sweep grows, 0 while it only fades.
 * Exit: nothing. */
/* @implements 0x00562DA2 ff7 DrawDeathSweep */
void DrawDeathSweep(int growing)
{
    int myEdgeCount;
    int step;
    int blend;
    int theUsed;
    int theOldest;
    PointWork *sweepWork;
    int edgeIndex;
    int betweenIndexHere;
    int i;
    int partCount;
    s16 outerEnd[2];
    s16 oneOuterZ;
    int angle;
    s16 ownInnerEnd[2];
    s16 innerZ;

    sweepWork = (PointWork *)GetScratchpad(0);
    GetDeathBonePoint(3, 6, (EffectScratchVector *)deathBladeStart, (PointWork *)ownInnerEnd);
    sweepWork->directionX = ownInnerEnd[0] - deathReaperX;
    sweepWork->directionY = 0;
    sweepWork->directionZ = innerZ - deathReaperZ;
    PsxVectorNormal((EffectScratchWork *)((int)sweepWork + 270), (EffectScratchWork *)((int)sweepWork + 270));
    ownInnerEnd[0] = deathReaperX + (sweepWork->directionX * 300 >> 12);
    innerZ = deathReaperZ + (sweepWork->directionZ * 300 >> 12);
    outerEnd[0] = deathReaperX + (sweepWork->directionX * 0x1130 >> 12);
    oneOuterZ = deathReaperZ + (sweepWork->directionZ * 0x1130 >> 12);
    outerEnd[1] = deathReaperY - 700;
    ownInnerEnd[1] = outerEnd[1];
    if (growing) {
        if (!battlePaused) {
            edgeIndex = deathTrailNext;
            theOldest = deathTrailOldest;
            theUsed = deathTrailCount;
            *(Block8 *)((char *)deathTrail + edgeIndex * 32) = *(Block8 *)ownInnerEnd;
            *(Block8 *)((char *)deathTrail + edgeIndex * 32 + 8) = *(Block8 *)outerEnd;
            deathTrail[edgeIndex].inUse = 1;
            *(Block16 *)((char *)deathTrailDirections + edgeIndex * 32) = *(Block16 *)((char *)sweepWork + 270);
            edgeIndex++;
            theUsed++;
            if (theUsed >= 8) {
                theUsed = 8;
            }
            if (edgeIndex >= 8) {
                edgeIndex = 0;
            }
            if (edgeIndex == theOldest) {
                deathTrail[theOldest].inUse = 0;
                theOldest++;
                theUsed--;
                if (theUsed < 0) {
                    theUsed = 0;
                }
                if (theOldest >= 8) {
                    theOldest = 0;
                }
            }
            deathTrailNext = edgeIndex;
            deathTrailOldest = theOldest;
            deathTrailCount = theUsed;
        }
    } else if (deathTrailOldest != deathTrailNext) {
        theOldest = deathTrailOldest;
        deathTrail[theOldest].inUse = 0;
        theOldest++;
        if (theOldest >= 8) {
            theOldest = 0;
        }
        deathTrailOldest = theOldest;
    }
    sweepWork->edgeColour = 16;
    sweepWork->baseColour = 16;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    ProjectDeathSweepEdge(sweepWork, &deathTrail[deathTrailOldest], deathTrailOldest * 32 + (int)&deathTrail[0].outerX);
    edgeIndex = deathTrailOldest;
    myEdgeCount = deathTrailCount;
    for (step = 1;; edgeIndex++, step++) {
        if (edgeIndex >= 8) {
            edgeIndex = 0;
        }
        theOldest = edgeIndex + 1;
        if (theOldest >= 8) {
            theOldest = 0;
        }
        if (!deathTrail[theOldest].inUse) {
            break;
        }
        *(Block8 *)deathSweepBetweenEdges = *(Block8 *)((char *)deathTrail + edgeIndex * 32);
        *(Block8 *)((char *)sweepWork + 32) = *(Block8 *)deathSweepBetweenEdges;
        *(Block8 *)((char *)deathSweepBetweenEdges + 8) = *(Block8 *)((char *)deathTrail + edgeIndex * 32 + 8);
        *(Block8 *)((char *)sweepWork + 40) = *(Block8 *)((char *)deathSweepBetweenEdges + 8);
        sweepWork->directionX = sweepWork->wideX - deathReaperX;
        sweepWork->directionY = 0;
        sweepWork->directionZ = sweepWork->originY - deathReaperZ;
        sweepWork->innerDistance = PsxVectorNormal((EffectScratchWork *)((int)sweepWork + 270), (EffectScratchWork *)((int)sweepWork + 270));
        sweepWork->innerDistance = PsxSquareRoot0(sweepWork->innerDistance);
        sweepWork->directionX = sweepWork->wideZ - deathReaperX;
        sweepWork->directionY = 0;
        sweepWork->directionZ = sweepWork->placeY - deathReaperZ;
        sweepWork->outerDistance = PsxVectorNormal((EffectScratchWork *)((int)sweepWork + 270), (EffectScratchWork *)((int)sweepWork + 270));
        sweepWork->outerDistance = PsxSquareRoot0(sweepWork->outerDistance);
        sweepWork->directionX = deathTrail[theOldest].innerX - deathReaperX;
        sweepWork->directionY = 0;
        sweepWork->directionZ = deathTrail[theOldest].innerZ - deathReaperZ;
        sweepWork->innerDistanceStep = PsxVectorNormal((EffectScratchWork *)((int)sweepWork + 270), (EffectScratchWork *)((int)sweepWork + 270));
        sweepWork->innerDistanceStep = PsxSquareRoot0(sweepWork->innerDistanceStep);
        sweepWork->directionX = deathTrail[theOldest].outerX - deathReaperX;
        sweepWork->directionY = 0;
        sweepWork->directionZ = deathTrail[theOldest].outerZ - deathReaperZ;
        sweepWork->outerDistanceStep = PsxVectorNormal((EffectScratchWork *)((int)sweepWork + 270), (EffectScratchWork *)((int)sweepWork + 270));
        sweepWork->outerDistanceStep = PsxSquareRoot0(sweepWork->outerDistanceStep);
        *(Block16 *)((char *)sweepWork + 270) = *(Block16 *)((char *)deathTrailDirections + edgeIndex * 32);
        *(Block16 *)((char *)sweepWork + 286) = *(Block16 *)((char *)deathTrailDirections + theOldest * 32);
        angle = AngleBetweenVectors((ScaleWork *)((int)sweepWork + 270), (ScaleWork *)((int)sweepWork + 286), (EffectScratchWork *)((int)sweepWork + 302));
        partCount = angle >> 7;
        betweenIndexHere = 1;
        if (partCount > 1) {
            sweepWork->innerDistance = (sweepWork->innerDistance - sweepWork->innerDistanceStep) / partCount;
            sweepWork->outerDistance = (sweepWork->outerDistance - sweepWork->outerDistanceStep) / partCount;
            sweepWork->innerDistanceStep = sweepWork->innerDistance;
            sweepWork->outerDistanceStep = sweepWork->outerDistance;
            sweepWork->wideX -= deathReaperX;
            sweepWork->originY -= deathReaperZ;
            sweepWork->wideZ -= deathReaperX;
            sweepWork->placeY -= deathReaperZ;
            sweepWork->fourthY = sweepWork->originX;
            sweepWork->thirdY = sweepWork->fourthY;
            for (i = 1; i < partCount; i++) {
                sweepWork->thirdX = sweepWork->wideX - (sweepWork->innerDistance * sweepWork->directionX >> 12);
                sweepWork->thirdZ = sweepWork->originY - (sweepWork->innerDistance * sweepWork->directionZ >> 12);
                sweepWork->fourthX = sweepWork->wideZ - (sweepWork->outerDistance * sweepWork->directionX >> 12);
                sweepWork->fourthZ = sweepWork->placeY - (sweepWork->outerDistance * sweepWork->directionZ >> 12);
                sweepWork->innerDistance += sweepWork->innerDistanceStep;
                sweepWork->outerDistance += sweepWork->outerDistanceStep;
                BuildAxisAngleMatrix(i * 128, (PsxMatrix *)((int)sweepWork + 240), (EffectScratchWork *)((int)sweepWork + 302));
                PsxApplyMatrixSV((PsxMatrix *)((int)sweepWork + 240), (EffectScratchVector *)((int)sweepWork + 16), (PointWork *)((int)sweepWork + 16));
                PsxApplyMatrixSV((PsxMatrix *)((int)sweepWork + 240), (EffectScratchVector *)((int)sweepWork + 24), (PointWork *)((int)sweepWork + 24));
                deathSweepBetweenEdges[betweenIndexHere].innerX = sweepWork->thirdX + deathReaperX;
                deathSweepBetweenEdges[betweenIndexHere].innerZ = sweepWork->thirdZ + deathReaperZ;
                deathSweepBetweenEdges[betweenIndexHere].outerX = sweepWork->fourthX + deathReaperX;
                deathSweepBetweenEdges[betweenIndexHere].outerZ = sweepWork->fourthZ + deathReaperZ;
                deathSweepBetweenEdges[betweenIndexHere].outerY = sweepWork->thirdY;
                deathSweepBetweenEdges[betweenIndexHere].innerY = deathSweepBetweenEdges[betweenIndexHere].outerY;
                betweenIndexHere++;
            }
            partCount--;
        } else {
            partCount = 0;
        }
        *(Block8 *)((char *)deathSweepBetweenEdges + betweenIndexHere * 16) = *(Block8 *)((char *)deathTrail + theOldest * 32);
        *(Block8 *)((char *)deathSweepBetweenEdges + betweenIndexHere * 16 + 8) = *(Block8 *)((char *)deathTrail + theOldest * 32 + 8);
        partCount += 2;
        deathTrail[edgeIndex].innerX += sweepWork->directionX * 800 >> 12;
        deathTrail[edgeIndex].innerZ += sweepWork->directionZ * 800 >> 12;
        deathTrail[edgeIndex].outerX += sweepWork->directionX * 0x640 >> 12;
        deathTrail[edgeIndex].outerZ += sweepWork->directionZ * 0x640 >> 12;
        sweepWork->lastEdgeColour = sweepWork->edgeColour;
        blend = 0x1000 / myEdgeCount * step;
        PsxSetFarColour(120, 26, 26);
        PsxDpqColour((ColourBytes *)((int)sweepWork + 212), blend, (ColourBytes *)((int)sweepWork + 216));
        PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
        UpdateGteMatrices();
        betweenIndexHere = 0x1000 / partCount;
        angle = sweepWork->lastEdgeColour;
        for (i = 1; i < partCount; i++) {
            for (blend = 0; blend < 9; blend++) {
                *(int *)((char *)sweepWork + blend * 4 + 128) = *(int *)((char *)sweepWork + blend * 4 + 48);
                *(int *)((char *)sweepWork + blend * 4 + 168) = *(int *)((char *)sweepWork + blend * 4 + 88);
                *(int *)((char *)sweepWork + blend * 4 + 416) = *(int *)((char *)sweepWork + blend * 4 + 336);
                *(int *)((char *)sweepWork + blend * 4 + 456) = *(int *)((char *)sweepWork + blend * 4 + 376);
            }
            ProjectDeathSweepEdge(sweepWork, (DeathTrailEdge *)(i * 16 + (int)&deathSweepBetweenEdges[0].innerX), i * 16 + (int)&deathSweepBetweenEdges[0].outerX);
            theUsed = angle;
            blend = betweenIndexHere * i;
            PsxSetFarColour(*(u8 *)((char *)sweepWork + 216), *(u8 *)((char *)sweepWork + 217), *(u8 *)((char *)sweepWork + 218));
            PsxDpqColour((ColourBytes *)((int)sweepWork + 220), blend, (ColourBytes *)&angle);
            DrawDeathSweepStrip(sweepWork, angle, theUsed);
        }
    }
}

/* WHAT IT DOES: Draws the eight faces between two edges of the sweep.
 * HOW: Each edge has nine points. The faces are see-through, with one colour at the new edge
 *      and one at the old, and each corner gets its own depth.
 * Entry: the work area with both edges, the colour of the new edge, the colour of the old edge.
 * Exit: nothing; the packet pointer of the effects is set. */
/* @implements 0x00563997 ff7 DrawDeathSweepStrip */
void DrawDeathSweepStrip(PointWork *work, int colour, int lastColour)
{
    int averageDepth;
    int nextPoint;
    int theI;
    PsxShadedQuad *quad;

    quad = GetPrimitiveBuffer();
    for (theI = 0; theI < 8; theI++) {
        nextPoint = theI + 1;
        averageDepth = *(int *)((char *)work + theI * 4 + 88) + *(int *)((char *)work + nextPoint * 4 + 88) + *(int *)((char *)work + theI * 4 + 168) + *(int *)((char *)work + nextPoint * 4 + 168);
        averageDepth = averageDepth >> 2 >> 2;
        quad->point0 = *(int *)((char *)work + nextPoint * 4 + 48);
        quad->point1 = *(int *)((char *)work + theI * 4 + 48);
        quad->point2 = *(int *)((char *)work + nextPoint * 4 + 128);
        quad->point3 = *(int *)((char *)work + theI * 4 + 128);
        quad->colour0 = colour;
        quad->colour1 = colour;
        quad->colour2 = lastColour;
        quad->colour3 = lastColour;
        quad->tag = quad->tag & 0xffffff | 0x8000000;
        *(u8 *)((char *)quad + 7) = 58;
        SetPrimitiveCornerDepths(*(int *)((char *)work + nextPoint * 4 + 336), *(int *)((char *)work + nextPoint * 4 + 376), *(int *)((char *)work + theI * 4 + 336), *(int *)((char *)work + theI * 4 + 376), *(int *)((char *)work + nextPoint * 4 + 416), *(int *)((char *)work + nextPoint * 4 + 456), *(int *)((char *)work + theI * 4 + 416), *(int *)((char *)work + theI * 4 + 456));
        DrawPsxPrimitive((PsxPacket *)quad);
    }
    effectPacketPointer = (PsxTexturedPacket *)quad;
}

/* WHAT IT DOES: Divides an edge of the sweep into eight parts and finds the nine points on the
 *      screen.
 * HOW: Halves the edge three times. All points take the height of the inner end.
 * Entry: the work area, the inner end, the outer end.
 * Exit: nothing; screen places and depths of the nine points are in the work area. */
/* @implements 0x00563B24 ff7 ProjectDeathSweepEdge */
void ProjectDeathSweepEdge(PointWork *work, DeathTrailEdge *innerEnd, int outerEnd)
{
    int notUsed[2];
    int i;

    *(Block8 *)&deathSweepPoint0X = *(Block8 *)innerEnd;
    *(Block8 *)&deathSweepPoint8X = *(Block8 *)outerEnd;
    deathSweepPoint4X = deathSweepPoint0X + deathSweepPoint8X >> 1;
    deathSweepPoint4Z = deathSweepPointsRest[0].z + deathSweepPoint8Z >> 1;
    deathSweepPoint2X = deathSweepPoint0X + deathSweepPoint4X >> 1;
    deathSweepPoint2Z = deathSweepPointsRest[0].z + deathSweepPoint4Z >> 1;
    deathSweepPoint6X = deathSweepPoint4X + deathSweepPoint8X >> 1;
    deathSweepPoint6Z = deathSweepPoint4Z + deathSweepPoint8Z >> 1;
    deathSweepPointsRest[0].nextX = deathSweepPoint0X + deathSweepPoint2X >> 1;
    deathSweepPoint1Z = deathSweepPointsRest[0].z + deathSweepPoint2Z >> 1;
    deathSweepPoint3X = deathSweepPoint2X + deathSweepPoint4X >> 1;
    deathSweepPoint3Z = deathSweepPoint2Z + deathSweepPoint4Z >> 1;
    deathSweepPoint5X = deathSweepPoint4X + deathSweepPoint6X >> 1;
    deathSweepPoint5Z = deathSweepPoint4Z + deathSweepPoint6Z >> 1;
    deathSweepPoint7X = deathSweepPoint6X + deathSweepPoint8X >> 1;
    deathSweepPoint7Z = deathSweepPoint6Z + deathSweepPoint8Z >> 1;
    for (i = 0; i < 9; i++) {
        deathSweepPointsRest[i].y = innerEnd->innerY;
        *(int *)((char *)work + i * 4 + 88) = PsxRotTransPersKeepDepth((EffectScratchVector *)((int)&deathSweepPoint0X + i * 8), (ScratchCorners *)((int)work + i * 4 + 48), (EffectScratchWork *)((int)work + 4), (int *)((int)work + 12));
        *(float *)((char *)work + i * 4 + 336) = PsxGetLastDepth();
        *(float *)((char *)work + i * 4 + 376) = PsxGetLastInverseW();
    }
}

/* WHAT IT DOES: Draws four puffs of the smoke of Death and pushes them away from the reaper.
 * HOW: The slot holds the number of the first puff in the ring of 144. Each puff moves away
 *      from the place of the reaper by the root of its distance figure over 32, and is drawn as
 *      a picture at its size. The slot is freed after 12 frames; the puffs stand still while
 *      the battle is paused. Each empty if (0) is a test the compiler left out: no code of it
 *      is left, only a gap in the order the registers are used.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00563D35 ff7 DrawDeathSmokeSpreading */
void DrawDeathSmokeSpreading(void)
{
    ShownEffectTask *theSmoke;
    PsxTurnMatrix *matrix;
    int directionX;
    int directionY;
    int myDirectionZ;
    int unused;
    int distance;
    int puffIndex;
    int theI;

    theSmoke = (ShownEffectTask *)&effectTasks[currentEffectTask];
    deathSpreadingFrame = theSmoke->frame;
    puffIndex = theSmoke->valueD;
    deathSpreadingAnimation = GetSecondOfSet(0, deathSet);
    deathSpreadingTexture = GetSpriteOfSet(0, deathSet);
    for (theI = 0; theI < 4; theI++) {
        if (!battlePaused) {
            directionX = deathPuffs[puffIndex].x - deathReaperX;
            directionY = deathPuffs[puffIndex].y - deathReaperY;
            myDirectionZ = deathPuffs[puffIndex].z - deathReaperZ;
            distance = PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
            distance = PsxSquareRoot0(distance) >> 5;
            deathPuffs[puffIndex].x += distance * directionX >> 12;
            deathPuffs[puffIndex].y += distance * directionY >> 12;
            deathPuffs[puffIndex].z += distance * myDirectionZ >> 12;
        }
        matrix = PlaceScaledBillboard((EffectScratchVector *)((int)&deathPuffs[0].x + puffIndex * 8), deathPuffs[puffIndex].size, 0);
        if (0) {
            /* left out by the compiler */
        }
        effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&deathSpreadingAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
        puffIndex++;
        if (puffIndex >= 144) {
            puffIndex = 0;
        }
    }
    if (theSmoke->frame >= 11) {
        theSmoke->state = 0xffff;
    }
    if (battlePaused) {
        return;
    }
    theSmoke->frame++;
}

/* WHAT IT DOES: Draws one puff of the smoke of Death that sinks in a widening circle and fades.
 * HOW: The place is a point on a circle round the place of the slot. Each frame the puff sinks,
 *      goes round, grows by a 256th and gets a larger circle. The colour is 48 less 4 for each
 *      frame. The slot is freed at frame 11. Each empty if (0) is a test the compiler left out:
 *      no code of it is left, only a gap in the order the registers are used.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00563F2D ff7 DrawDeathSmokeSinking */
void DrawDeathSmokeSinking(void)
{
    int turnMatrix[8];
    MovingEffectTask *smoke;
    s16 place[2];
    s16 placeZ;
    PsxTurnMatrix *billboard;
    s16 turn[2];
    s16 oneTurnZ;
    u8 brightnessNow;

    smoke = (MovingEffectTask *)&effectTasks[currentEffectTask];
    deathSinkingFrame = smoke->frame;
    brightnessNow = 48 - smoke->frame * 4;
    deathSinkingBlue = brightnessNow;
    deathSinkingGreen = deathSinkingBlue;
    deathSinkingRed = deathSinkingGreen;
    turn[0] = 0;
    turn[1] = smoke->stepX;
    oneTurnZ = 0;
    PsxRotMatrix((EffectScratchVector *)turn, (PsxTurnMatrix *)turnMatrix);
    place[0] = smoke->valueB;
    place[1] = 0;
    placeZ = 0;
    PsxApplyMatrixSV((PsxMatrix *)turnMatrix, (EffectScratchVector *)place, (PointWork *)place);
    place[0] += smoke->x;
    place[1] += smoke->y;
    placeZ += smoke->z;
    billboard = PlaceScaledBillboard((EffectScratchVector *)place, smoke->stepZ, 0);
    if (0) {
        /* left out by the compiler */
    }
    deathSinkingAnimation = GetSecondOfSet(0, deathSet);
    deathSinkingTexture = GetSpriteOfSet(0, deathSet);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&deathSinkingAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (smoke->frame >= 11) {
        smoke->state = 0xffff;
    }
    if (battlePaused) {
        return;
    }
    smoke->y += smoke->valueC;
    smoke->stepX -= smoke->stepY;
    smoke->stepZ += smoke->stepZ >> 8;
    smoke->valueB += smoke->stepC;
    smoke->frame++;
}

/* WHAT IT DOES: Draws four puffs of the smoke of Death and pulls them to the place of the
 *      reaper.
 * HOW: As the puffs that spread, but the direction is turned round, and the step is the root
 *      over 64. Each empty if (0) is a test the compiler left out: no code of it is left, only
 *      a gap in the order the registers are used.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00564101 ff7 DrawDeathSmokeGathering */
void DrawDeathSmokeGathering(void)
{
    ShownEffectTask *theSmoke;
    PsxTurnMatrix *matrix;
    int directionX;
    int directionY;
    int myDirectionZ;
    int unused;
    int distance;
    int puffIndex;
    int theI;

    theSmoke = (ShownEffectTask *)&effectTasks[currentEffectTask];
    deathGatheringFrame = theSmoke->frame;
    puffIndex = theSmoke->valueD;
    deathGatheringAnimation = GetSecondOfSet(0, deathSet);
    deathGatheringTexture = GetSpriteOfSet(0, deathSet);
    for (theI = 0; theI < 4; theI++) {
        if (!battlePaused) {
            directionX = deathReaperX - deathPuffs[puffIndex].x;
            directionY = deathReaperY - deathPuffs[puffIndex].y;
            myDirectionZ = deathReaperZ - deathPuffs[puffIndex].z;
            distance = PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
            distance = PsxSquareRoot0(distance) >> 6;
            deathPuffs[puffIndex].x += distance * directionX >> 12;
            deathPuffs[puffIndex].y += distance * directionY >> 12;
            deathPuffs[puffIndex].z += distance * myDirectionZ >> 12;
        }
        matrix = PlaceScaledBillboard((EffectScratchVector *)((int)&deathPuffs[0].x + puffIndex * 8), deathPuffs[puffIndex].size, 0);
        if (0) {
            /* left out by the compiler */
        }
        effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&deathGatheringAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
        puffIndex++;
        if (puffIndex >= 144) {
            puffIndex = 0;
        }
    }
    if (theSmoke->frame >= 11) {
        theSmoke->state = 0xffff;
    }
    if (battlePaused) {
        return;
    }
    theSmoke->frame++;
}
