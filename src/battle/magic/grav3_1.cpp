#include "game.h"

/* WHAT IT DOES: Loads the sprites for the spell Demi3 on one target.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the ball and for the electric sprite with its three pictures from the folder of the
 *      spell with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the effect is loaded. */
/* @implements 0x005A95A0 ff7 LoadDemi3Effect */
void LoadDemi3Effect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !demi3Set) {
        myDrawingCount = 4;
        drawings = demi3Files;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("MAGIC/GRAV3_1", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&demi3Set, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Demi3 on the targets.
 * HOW: Loads the sprites if needed, takes the packet memory, frees the 20 bolts and starts one
 *      target every 8 frames.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005A9630 ff7 StartDemi3Effect */
void StartDemi3Effect(int targets, int user)
{
    int i;

    LoadDemi3Effect();
    demi3PacketPointer = (PsxTexturedQuad *)GetPrimitiveBuffer();
    for (i = 0; i < 20; i++) {
        demi3Bolts[i].state = 0xffff;
    }
    ForEachTarget(targets, user, 8, (int)StartDemi3OnTarget);
}

/* WHAT IT DOES: Starts Demi3 on one actor.
 * HOW: Keeps the target, the caster and the place of the target's middle in the task.
 * Entry: the target and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005A9687 ff7 StartDemi3OnTarget */
void StartDemi3OnTarget(int target, s16 user)
{
    EffectTask *effect;

    effect = &effectTasks[StartEffectTask((int)RunDemi3)];
    effect->x = target;
    effect->y = user;
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)effect + 8));
}

/* WHAT IT DOES: Leads the spell Demi3 on one target: a ball flies there and a ball of gravity
 *      with bolts opens.
 * HOW: On frame 0 the stage light fades towards white in 4 frames; nothing in this effect gives
 *      it back. On frame 4 the ball leaves the caster and needs 8 frames. On frame 12 three
 *      electric sprites at places a little apart, the big ball and the bolts start. On frame 16
 *      two rings at right angles start. On frame 19 the hit shows and the task ends. It halts
 *      while the battle is paused.
 * Entry: none; reads the running effect task, whose x holds the target and whose y holds the
 *        caster.
 * Exit: nothing. */
/* @implements 0x005A96E4 ff7 RunDemi3 */
void RunDemi3(void)
{
    int notUsed[2];
    MovingEffectTask *part;
    int unused[2];
    EffectTask *oneEffect;
    s16 myTargetPlace[2];
    s16 targetZ;
    int theAge;

    oneEffect = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        theAge = oneEffect->frame;
        if (!theAge) {
            FadeStageBrightness(0x400, 4);
            stageColourRed = 255;
            stageColourGreen = 255;
            stageColourBlue = 255;
        }
        theAge -= 4;
        if (!theAge) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)MoveDemi3Flight)];
            GetActorBonePosition(oneEffect->y, battleActorStates[oneEffect->y].centerPart, (PointWork *)((int)part + 8));
            *(Block8 *)myTargetPlace = *(Block8 *)((char *)oneEffect + 8);
            part->stepZ = (myTargetPlace[0] - part->z) / 8;
            part->valueB = (myTargetPlace[1] - part->valueA) / 8;
            part->valueC = (targetZ - part->stepX) / 8;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)part + 8)), 80);
        }
        if (theAge == 12) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDemi3Ring)];
            part->state = 0;
            *(Block8 *)((char *)part + 8) = *(Block8 *)((char *)oneEffect + 8);
            part->valueD = 1000;
            part->valueC = 0;
            part->valueB = 0;
            part->stepZ = 0;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDemi3Ring)];
            part->state = 15;
            *(Block8 *)((char *)part + 8) = *(Block8 *)((char *)oneEffect + 8);
            part->valueD = 1000;
            part->stepZ = 0;
            part->valueB = 0x400;
            part->valueC = 0;
        }
        if (theAge == 8) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDemi3Electricity)];
            part->state = 0;
            *(Block8 *)((char *)part + 8) = *(Block8 *)((char *)oneEffect + 8);
            part->stepZ = 0;
            part->valueB = 0xfe0c;
            part->valueD = -battleActorStates[oneEffect->x].bodyRadius;
            part->stepD = 0x2000;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDemi3Electricity)];
            part->state = 2;
            *(Block8 *)((char *)part + 8) = *(Block8 *)((char *)oneEffect + 8);
            part->stepZ = 0xfed4;
            part->valueB = 0;
            part->valueD = -battleActorStates[oneEffect->x].bodyRadius;
            part->stepD = 0x2000;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDemi3Electricity)];
            part->state = 4;
            *(Block8 *)((char *)part + 8) = *(Block8 *)((char *)oneEffect + 8);
            part->stepZ = 300;
            part->valueB = 200;
            part->valueD = -battleActorStates[oneEffect->x].bodyRadius;
            part->stepD = 0x2000;
        }
        if (theAge == 8) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDemi3Ball)];
            *(Block8 *)((char *)part + 8) = *(Block8 *)((char *)oneEffect + 8);
            part->valueD = -battleActorStates[oneEffect->x].bodyRadius;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)part + 8)), 74);
        }
        if (theAge == 8) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunDemi3Bolts)];
            *(Block8 *)((char *)part + 8) = *(Block8 *)((char *)oneEffect + 8);
        }
        if (theAge == 15) {
            ShowTargetHit(oneEffect->x);
        }
        if (theAge >= 15) {
            oneEffect->state = 0xffff;
        }
        oneEffect->frame++;
    }
}

/* WHAT IT DOES: Moves the ball of Demi3 from the caster to the target.
 * HOW: One step a frame for 8 frames; a picture of the trail starts at each place. It halts
 *      while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A9B08 ff7 MoveDemi3Flight */
void MoveDemi3Flight(void)
{
    int part;
    MovingEffectTask *flight;

    flight = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        flight->z += flight->stepZ;
        flight->valueA += flight->valueB;
        flight->stepX += flight->valueC;
        part = StartEffectTask((int)DrawDemi3Trail) * 32 + (int)&effectTasks[0].state;
        *(Block8 *)((char *)part + 8) = *(Block8 *)((char *)flight + 8);
        flight->frame++;
        if (flight->frame >= 8) {
            flight->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one picture of the trail of Demi3's ball.
 * HOW: A sprite of 5 frames that faces the camera. Nothing is drawn behind the camera.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A9BC8 ff7 DrawDemi3Trail */
void DrawDemi3Trail(void)
{
    PsxTurnMatrix *billboard;
    EffectTask *trail;

    trail = &effectTasks[currentEffectTask];
    demi3TrailAnimation = GetSecondOfSet(0, demi3Set);
    demi3TrailTexture = GetSpriteOfSet(0, demi3Set);
    billboard = PlaceScaledBillboard((EffectScratchVector *)((int)trail + 8), 0x1200, 0);
    if (billboard->transZ > 0) {
        demi3TrailFrame = trail->frame;
        demi3PacketPointer = (PsxTexturedQuad *)DrawEffectSpriteFrame((SpriteFrameRequest *)&demi3TrailAnimation, battleOrderingTable + 112, 12, (PsxTexturedPacket *)demi3PacketPointer);
    }
    if (!battlePaused) {
        trail->frame++;
        if (trail->frame >= 5) {
            trail->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the big ball of Demi3 over the target.
 * HOW: It grows for 15 frames, stays for 20 and then grows on while it fades in 15. Nothing is
 *      drawn behind the camera.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A9C95 ff7 DrawDemi3Ball */
void DrawDemi3Ball(void)
{
    PsxTurnMatrix *matrix;
    ShownEffectTask *ball;
    int age;
    int size;

    ball = (ShownEffectTask *)&effectTasks[currentEffectTask];
    demi3BallTexture = GetSpriteOfSet(0, demi3Set);
    age = ball->frame;
    if (age < 15) {
        demi3BallBlue = 128;
        demi3BallGreen = demi3BallBlue;
        demi3BallRed = demi3BallGreen;
        size = age * 0x2400 / 15 + 256;
    } else {
        age -= 15;
        if (age < 20) {
            demi3BallBlue = 128;
            demi3BallGreen = demi3BallBlue;
            demi3BallRed = demi3BallGreen;
            size = 0x2500;
        } else {
            age -= 20;
            if (age < 15) {
                demi3BallBlue = age * -128 / 15 + 128;
                demi3BallGreen = demi3BallBlue;
                demi3BallRed = demi3BallGreen;
                size = age * 0x1b00 / 15 + 0x2500;
            } else {
                ball->state = 0xffff;
                return;
            }
        }
    }
    matrix = PlaceScaledBillboard((EffectScratchVector *)((int)ball + 8), size, ball->valueD);
    if (matrix->transZ > 0) {
        demi3PacketPointer = (PsxTexturedQuad *)DrawEffectSprite((SpriteRectRequest *)demi3BallRequest, battleOrderingTable + 112, 12, (PsxTexturedPacket *)demi3PacketPointer);
    }
    if (!battlePaused) {
        ball->frame++;
    }
}

/* WHAT IT DOES: Draws a chain of 16 small balls that runs round the target of Demi3.
 * HOW: The balls run along a figure of eight whose size swings by a third to both sides, and
 *      the whole turns about all three axes. It lights up in 5 frames, stays for 30 and fades
 *      in 5. The start of the swing is in the state of the task, so that the two chains differ.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A9E15 ff7 DrawDemi3Ring */
void DrawDemi3Ring(void)
{
    int ownUnused[2];
    int turnMatrix[8];
    int radius;
    int index;
    int theAngle;
    MovingEffectTask *effect;
    s16 place[2];
    s16 placeZ;
    int ageNow;
    int reachScale;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    demi3RingTexture = GetSpriteOfSet(0, demi3Set);
    ageNow = effect->frame;
    if (ageNow < 5) {
        demi3RingBlue = ageNow * 128 / 5;
        demi3RingGreen = demi3RingBlue;
        demi3RingRed = demi3RingGreen;
    } else {
        ageNow -= 5;
        if (ageNow < 30) {
            demi3RingBlue = 128;
            demi3RingGreen = demi3RingBlue;
            demi3RingRed = demi3RingGreen;
        } else {
            ageNow -= 30;
            if (ageNow < 5) {
                demi3RingBlue = ageNow * -128 / 5 + 128;
                demi3RingGreen = demi3RingBlue;
                demi3RingRed = demi3RingGreen;
            } else {
                effect->state = 0xffff;
                return;
            }
        }
    }
    reachScale = (PsxSin((effect->state + effect->frame << 12) / 30) * 0x400 >> 12) + 0xc00;
    radius = effect->valueD * reachScale >> 12;
    for (index = 0; index < 16; index++) {
        theAngle = effect->frame * 64 + (index << 12) / 16;
        place[0] = (PsxSin(theAngle) * PsxCos(theAngle) >> 12) * radius >> 12;
        place[1] = PsxCos(theAngle) * radius >> 12;
        placeZ = 0;
        PsxRotMatrixYXZ((EffectScratchVector *)((int)effect + 16), (PsxMatrix *)turnMatrix);
        PsxApplyMatrixSV((PsxMatrix *)turnMatrix, (EffectScratchVector *)place, (PointWork *)place);
        place[0] += effect->z;
        place[1] += effect->valueA;
        placeZ += effect->stepX;
        PlaceScaledBillboard((EffectScratchVector *)place, 0x900, 0);
        demi3PacketPointer = (PsxTexturedQuad *)DrawEffectSprite((SpriteRectRequest *)demi3RingRequest, battleOrderingTable + 112, 12, (PsxTexturedPacket *)demi3PacketPointer);
    }
    if (!battlePaused) {
        effect->stepZ += 80;
        effect->valueB += 64;
        effect->valueC += 80;
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws one of the three electric sprites round the target of Demi3.
 * HOW: 12 frames in a loop; the state of the task tells how far it is ahead. It lights up in 5
 *      frames, stays for 40 and fades in 5. It is moved on the screen after it has been turned
 *      to the camera. Its three pictures are put into the animation each time.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005AA0A6 ff7 DrawDemi3Electricity */
void DrawDemi3Electricity(void)
{
    PsxTurnMatrix *matrix;
    ShownEffectTask *effect;
    int age;

    effect = (ShownEffectTask *)&effectTasks[currentEffectTask];
    demi3ElectricAnimation = GetSecondOfSet(1, demi3Set);
    demi3ElectricTexture = GetSpriteOfSet(1, demi3Set);
    if (demi3ElectricAnimation) {
        demi3ElectricAnimation->cornerStore = (PictureCorner *)GetSpriteOfSet(1, demi3Set);
        *(int *)((char *)demi3ElectricAnimation + 36) = (int)GetSpriteOfSet(2, demi3Set);
        *(int *)((char *)demi3ElectricAnimation + 40) = (int)GetSpriteOfSet(3, demi3Set);
    }
    age = effect->frame;
    if (age < 5) {
        demi3ElectricBlue = age * 128 / 5;
        demi3ElectricGreen = demi3ElectricBlue;
        demi3ElectricRed = demi3ElectricGreen;
    } else {
        age -= 5;
        if (age < 40) {
            demi3ElectricBlue = 128;
            demi3ElectricGreen = demi3ElectricBlue;
            demi3ElectricRed = demi3ElectricGreen;
        } else {
            age -= 40;
            if (age < 5) {
                demi3ElectricBlue = age * -128 / 5 + 128;
                demi3ElectricGreen = demi3ElectricBlue;
                demi3ElectricRed = demi3ElectricGreen;
            } else {
                effect->state = 0xffff;
                return;
            }
        }
    }
    demi3ElectricFrame = (effect->frame + effect->state) % 12;
    matrix = PlaceScaledBillboard((EffectScratchVector *)((int)effect + 8), effect->stepD, effect->valueD);
    matrix->transX += effect->stepZ;
    matrix->transY += effect->valueB;
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    demi3PacketPointer = (PsxTexturedQuad *)DrawEffectSpriteFrame((SpriteFrameRequest *)&demi3ElectricAnimation, battleOrderingTable + 112, 12, (PsxTexturedPacket *)demi3PacketPointer);
    if (!battlePaused) {
        effect->frame++;
    }
}

/* WHAT IT DOES: Starts the bolts that shoot into the ball of Demi3 and draws them.
 * HOW: For 40 frames it takes up to 5 free ones of the 20 bolts. A bolt gets a random
 *      direction, its inner end 500 to 2000 and its outer end 1000 to 2000 more from the
 *      middle. The offsets of the two side corners come from the direction across the bolt. All
 *      ends lie in the plane that faces the camera. The task ends when no bolt is left. While
 *      the battle is paused no bolt starts, but they are still drawn.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005AA2B1 ff7 RunDemi3Bolts */
void RunDemi3Bolts(void)
{
    int thisInnerDistance;
    PsxTurnMatrix *matrix;
    int outerDistance;
    int count;
    int slot;
    EffectScratchVector *oneAcross;
    int angleKept;
    EffectScratchWork *work;
    EffectTask *oneEffect;
    int sine;
    int ownCosine;

    oneEffect = &effectTasks[currentEffectTask];
    work = (EffectScratchWork *)GetScratchpad(0);
    oneAcross = (EffectScratchVector *)((int)work + 16);
    if (!battlePaused) {
        if (oneEffect->frame < 40) {
            for (count = 0; count < 5; count++) {
                for (slot = 0; slot < 20; slot++) {
                    if (demi3Bolts[slot].state == -1) {
                        demi3Bolts[slot].frame = 0;
                        demi3Bolts[slot].state = 0;
                        thisInnerDistance = rand() % 0x5dc + 500;
                        outerDistance = thisInnerDistance + rand() % 1000 + 1000;
                        angleKept = rand() & 0xfff;
                        sine = PsxSin(angleKept);
                        ownCosine = PsxCos(angleKept);
                        demi3Bolts[slot].outerX = outerDistance * sine >> 12;
                        demi3Bolts[slot].outerY = outerDistance * ownCosine >> 12;
                        demi3Bolts[slot].innerX = thisInnerDistance * sine >> 12;
                        demi3Bolts[slot].innerY = thisInnerDistance * ownCosine >> 12;
                        work->x = demi3Bolts[slot].innerY - demi3Bolts[slot].outerY;
                        work->y = demi3Bolts[slot].outerX - demi3Bolts[slot].innerX;
                        work->z = 0;
                        PsxVectorNormalS(work, oneAcross);
                        demi3Bolts[slot].sideAX = oneAcross->x + oneAcross->y >> 12;
                        demi3Bolts[slot].sideAY = oneAcross->y - oneAcross->x >> 12;
                        demi3Bolts[slot].sideBX = -oneAcross->x + oneAcross->y >> 12;
                        demi3Bolts[slot].sideBY = -oneAcross->y - oneAcross->x >> 12;
                        break;
                    }
                }
            }
        }
        oneEffect->frame++;
    }
    matrix = PlaceScaledBillboard((EffectScratchVector *)((int)oneEffect + 8), 0x1000, 0);
    UpdateGteMatrices();
    if (!DrawDemi3Bolts()) {
        oneEffect->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws all bolts of Demi3 that are in use.
 * HOW: Goes through the 20 bolts and counts those that are not free.
 * Entry: nothing.
 * Exit: the number of bolts that were in use. */
/* @implements 0x005AA550 ff7 DrawDemi3Bolts */
int DrawDemi3Bolts(void)
{
    int theUsedCount;
    int i;

    theUsedCount = 0;
    for (i = 0; i < 20; i++) {
        if (demi3Bolts[i].state != -1) {
            DrawDemi3Bolt(&demi3Bolts[i]);
            theUsedCount++;
        }
    }
    return theUsedCount;
}

/* WHAT IT DOES: Draws one bolt of Demi3 as a flat shape with four corners between two points.
 * HOW: On frames 0 and 1 the inner end grows out of the outer one, on frames 2 and 3 the outer
 *      end follows, then the record is freed. The two ends are turned into points of the
 *      screen, and the other two corners stand beside the inner end by the offsets in the
 *      record. The depths of the two ends are used for the corners. The inner end is black, the
 *      other three corners are dark grey, and all is added to the picture. It stands still
 *      while the battle is paused.
 * Entry: the bolt.
 * Exit: nothing; the bolt is freed after its last frame. */
/* @implements 0x005AA5AD ff7 DrawDemi3Bolt */
void DrawDemi3Bolt(Demi3Bolt *bolt)
{
    int averageDepth;
    int curSpare[2];
    int thisLastZ;
    int sideW;
    ScratchCorners *thisCorners;
    int thisUnused[2];
    int thirdZNow;
    int thirdW;
    int unused[2];
    int outerZ;
    int farW;
    int unusedUsed[2];
    int innerZ;
    int nearW;
    PsxShadedQuadShorts *quad;
    int flags;
    int ageWord;
    int depthCue;
    ScreenPoint *cornerAt;

    thisCorners = GetScratchpad(0);
    thisCorners->corner2X = (thisCorners->corner1X = bolt->innerX) - (thisCorners->corner0X = bolt->outerX);
    thisCorners->corner2Y = (thisCorners->corner1Y = bolt->innerY) - (thisCorners->corner0Y = bolt->outerY);
    thisCorners->corner0Z = 0;
    thisCorners->corner1Z = 0;
    thisCorners->corner2Z = 0;
    ageWord = bolt->frame;
    if (ageWord < 2) {
        thisCorners->corner1X = thisCorners->corner0X + thisCorners->corner2X * ageWord / 2;
        thisCorners->corner1Y = thisCorners->corner0Y + thisCorners->corner2Y * ageWord / 2;
    } else {
        ageWord -= 2;
        if (ageWord < 2) {
            thisCorners->corner0X += thisCorners->corner2X * ageWord / 2;
            thisCorners->corner0Y += thisCorners->corner2Y * ageWord / 2;
        } else {
            bolt->state = 0xffff;
            return;
        }
    }
    quad = (PsxShadedQuadShorts *)demi3PacketPointer;
    averageDepth = PsxRotAverage3ToScreenAgain(thisCorners, (TracedPoint *)((int)thisCorners + 8), (TracedPoint *)((int)thisCorners + 8), (int *)((int)quad + 16), (int *)((int)quad + 24), (int *)((int)quad + 24), (int)&depthCue, &flags);
    if (!(flags & 0x60000)) {
        quad->tag = 0x8000000;
        quad->colour2 = 0;
        quad->colour3 = 0x38111111;
        quad->colour1 = 0x38111111;
        quad->colour0 = 0x38111111;
        quad->x0 = quad->x2 + bolt->sideAX;
        quad->y0 = quad->y2 + bolt->sideAY;
        quad->x3 = quad->x2 + bolt->sideBX;
        quad->y3 = quad->y2 + bolt->sideBY;
        cornerAt = GetScreenCorner(0);
        outerZ = cornerAt->screenZ;
        farW = cornerAt->inverseW;
        cornerAt = GetScreenCorner(1);
        thisLastZ = cornerAt->screenZ;
        thirdZNow = thisLastZ;
        innerZ = thirdZNow;
        sideW = cornerAt->inverseW;
        thirdW = sideW;
        nearW = thirdW;
        SetPrimitiveCornerDepths(innerZ, nearW, outerZ, farW, thirdZNow, thirdW, thisLastZ, sideW);
        DrawPsxPrimitive((PsxPacket *)quad);
    }
    if (!battlePaused) {
        bolt->frame++;
    }
}
