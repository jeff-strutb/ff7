#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of Stardust Ray, one of the limit breaks of Red
 *      XIII.
 * HOW: Does nothing before the battle has its resources or when the set is there already. It
 *      asks for 7 entries from the folder `limit3/s_d` of the battle data, with keep kind 0.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the effect is set. */
/* @implements 0x004C8E00 ff7 LoadStardustRayDrawings */
void LoadStardustRayDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int loader;
    int optionWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !stardustRayDrawings) {
        fileCount = 7;
        theFileList = stardustRayFiles;
        loader = battleResources->drawingPool;
        options = (TextureSetOptions *)optionWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("limit3/s_d", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&stardustRayDrawings, (void *)loader);
    }
}

/* WHAT IT DOES: Starts Stardust Ray; it stands in the table of limit break effects.
 * HOW: Loads the drawings and starts the effect.
 * Entry: the targets, one bit each; the attacker.
 * Exit: 0 always. */
/* @implements 0x004C8E90 ff7 StartStardustRayAction */
int StartStardustRayAction(int targets, int attacker)
{
    LoadStardustRayDrawings();
    StartStardustRay(targets, attacker);
    return 0;
}

/* WHAT IT DOES: Starts the effect of Stardust Ray.
 * HOW: Starts its own task that swaps the packet buffers and the task that sets the effect up,
 *      and notes the targets.
 * Entry: the targets, one bit each; the attacker, not used.
 * Exit: nothing; the tasks run. */
/* @implements 0x004C8EAC ff7 StartStardustRay */
void StartStardustRay(int targets, int attacker)
{
    stardustRayBufferTask = (int *)(StartEffectTask((int)SwapStardustRayBufferTask) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)SetUpStardustRayTask);
    stardustRayTargets = targets;
}

/* WHAT IT DOES: Changes to the other packet buffer of Stardust Ray each frame.
 * HOW: The buffer follows the picture that is being drawn. When no other effect task runs any
 *      more, the task ends itself.
 * Entry: none; reads which picture is being drawn and the number of effect tasks.
 * Exit: nothing; the packet pointer is set. */
/* @implements 0x004C8EE4 ff7 SwapStardustRayBufferTask */
void SwapStardustRayBufferTask(void)
{
    stardustRayPacketPointer = (PsxTexturedPacket *)(!drawBufferIndex ? stardustRayPacketsA : stardustRayPacketsB);
    if (effectTaskCount <= 1) {
        *stardustRayBufferTask = -1;
    }
}

/* WHAT IT DOES: Sets up Stardust Ray: empties the lists of stars and starts the directing task.
 * HOW: Runs once. The stars will fall from 4320 above the middle of the targets. The place in
 *      the list of random numbers starts at random. The sound starts here.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the directing task runs and this one ends. */
/* @implements 0x004C8F25 ff7 SetUpStardustRayTask */
void SetUpStardustRayTask(void)
{
    ShownEffectTask *task;
    int i;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DirectStardustRayTask)];
    GetTargetsCentre(stardustRayTargets, (PointWork *)((int)task + 4));
    task->y = 0xef20;
    task->stepZ = 0x900;
    task->stepD = 0;
    for (i = 0; i < 180; i++) {
        stardustRayFlakes[i].inUse = 0;
    }
    for (i = 0; i < 120; i++) {
        stardustRaySpinners[i].inUse = 0;
    }
    for (i = 0; i < 120; i++) {
        stardustRayPlainStars[i].inUse = 0;
    }
    for (i = 0; i < 30; i++) {
        stardustRaySkyStars[i].inUse = 0;
    }
    stardustRayRandomIndex = rand() % 256;
    PlayEffectSound(40, GetSoundPan((EffectScratchVector *)((int)task + 4)), 296);
}

/* WHAT IT DOES: Directs Stardust Ray: the night sky, the three streams of stars, the rings on
 *      the ground, the hits and the shooting star.
 * HOW: The stage goes dark in eight frames and is then not drawn at all until frame 72;
 *      meanwhile stars twinkle in the sky. At frame 31 three kinds of stars start to fall, with
 *      a sound. From 40 to 60 a ring starts on the ground at every second frame, 2304 at most
 *      from the middle. From frame 38 on every fourth frame shows the next hit of the target
 *      list with its sparks. A shooting star crosses the sky from frame 54. The task ends at
 *      frame 80.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004C9074 ff7 DirectStardustRayTask */
void DirectStardustRayTask(void)
{
    ShownEffectTask *task;
    MovingEffectTask *part;
    int factor;
    int half;
    int aimed;
    ImpactRecord *thisMessage;
    s16 darkness;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame == 31) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StardustRayFlakesTask)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
            PlayEffectSound(41, GetSoundPan((EffectScratchVector *)((int)task + 4)), 613);
        }
        if (task->frame == 31) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StardustRaySpinningStarsTask)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
        }
        if (task->frame == 31) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StardustRayPlainStarsTask)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
        }
        if (task->frame == 8) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StardustRaySkyTask)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
        }
        if (task->frame == 54) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawStardustRayShootingStarTask)];
            part->x = 170;
            part->y = 0xffb0;
            part->stepX = 0xfb2e;
            part->stepZ = 655;
            part->valueB = 16;
        }
        if (task->frame >= 40 && (task->frame <= 60 && task->frame & 1)) {
            half = task->stepZ;
            factor = half * 2;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawStardustRayRingTask)];
            part->x = task->x + rand() % factor - half;
            part->y = 0;
            part->z = task->z + rand() % factor - half;
            half = 0x1174;
            factor = rand() % 0xa00 + 0x800;
            part->stepZ = 0;
            part->valueB = (half * factor >> 12) / 6;
        }
        if (task->frame < 8) {
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
            darkness = task->frame * 512;
        } else if (task->frame >= 72) {
            stageHideFlags &= 0xf8;
            darkness = 0x1000 - (task->frame - 72) * 512;
        } else {
            stageHideFlags |= 7;
            darkness = 0x1000;
        }
        if (task->frame >= 38 && !(task->frame % 4)) {
            aimed = effectTargetList[task->stepD];
            if (aimed != 255) {
                thisMessage = NewEffectMessage(10);
                thisMessage->target = aimed;
                thisMessage->angle = task->stepD;
                task->stepD++;
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StardustRayHitTask)];
                GetActorBonePosition(aimed, battleActorStates[aimed].centerPart, (PointWork *)((int)part + 4));
                part->stepZ = battleActorStates[aimed].bodyRadius;
            }
        }
        if (task->frame >= 80) {
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
            darkness = 0;
            task->state = 0xffff;
            PlayEffectSound(40, GetSoundPan((EffectScratchVector *)((int)task + 4)), 0);
        }
        stageFadeLevel = darkness;
        task->frame++;
    }
}

/* WHAT IT DOES: Starts the sparks round a target that is hit by the stars.
 * HOW: Four a frame for five frames, at random places within the target's radius and with a
 *      random size.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004C94A5 ff7 StardustRayHitTask */
void StardustRayHitTask(void)
{
    ShownEffectTask *task;
    ShownEffectTask *thisPart;
    int part;
    int baseSize;
    int spread;
    int half;
    int indexKept;

    if (battlePaused) {
    } else {
        task = (ShownEffectTask *)&effectTasks[currentEffectTask];
        half = task->stepZ;
        spread = half * 2;
        baseSize = 0xc80;
        for (indexKept = 0; indexKept < 4; indexKept++) {
            thisPart = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawStardustRaySparkTask)];
            thisPart->x = task->x + rand() % spread - half;
            thisPart->y = task->y + rand() % spread - half;
            thisPart->z = task->z + rand() % spread - half;
            part = rand() % 0x1000 + 0x800;
            thisPart->stepZ = baseSize * part >> 12;
        }
        if (task->frame >= 4) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws a spark on a target that is hit by the stars.
 * HOW: The picture faces the camera and has four frames.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004C95CF ff7 DrawStardustRaySparkTask */
void DrawStardustRaySparkTask(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    stardustRaySparkFrame = task->frame;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->stepZ, -(task->stepZ >> 4));
    stardustRaySparkAnimation = GetSecondOfSet(6, stardustRayDrawings);
    stardustRaySparkTexture = GetSpriteOfSet(6, stardustRayDrawings);
    stardustRayPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&stardustRaySparkAnimation, battleOrderingTable + 112, 12, stardustRayPacketPointer);
    if (task->frame >= 3) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the shooting star that crosses the sky.
 * HOW: It is drawn without the camera, straight on the screen and at the back of the depth
 *      table. It moves along its own direction a little faster each frame, for 21 frames.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004C969E ff7 DrawStardustRayShootingStarTask */
void DrawStardustRayShootingStarTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int curMoveZ[2];
    MovingEffectTask *task;
    int directionX;
    int directionY;
    int unused[2];
    s16 myTurns[2];
    s16 turnAboutZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    myTurns[0] = 0;
    myTurns[1] = 0;
    turnAboutZ = task->stepX;
    PsxRotMatrix((EffectScratchVector *)myTurns, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)curMoveZ + 2) = 512;
    PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)stardustRayStarAxis, (EffectScratchWork *)&directionX);
    scaleZ = task->stepZ;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    UpdateGteMatrices();
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(4, stardustRayDrawings);
    request->flags = 128;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    stardustRayPacketPointer = DrawEffectModel(request, battleOrderingTable + 0x4068, 0, stardustRayPacketPointer);
    if (task->frame >= 20) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->x += task->valueB * directionX >> 12;
        task->y += task->valueB * directionY >> 12;
        task->valueB += task->valueB >> 4;
        task->frame++;
    }
}

/* WHAT IT DOES: Runs the stars that stand in the sky during Stardust Ray.
 * HOW: The first frame sets 24 stars at random places of the screen, with room for 30. Their
 *      brightness rises in eight frames and falls from frame 57 on.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004C9857 ff7 StardustRaySkyTask */
void StardustRaySkyTask(void)
{
    EffectTask *task;
    int colour;
    int brightness;
    int star;

    task = &effectTasks[currentEffectTask];
    if (task->frame < 8) {
        brightness = task->frame * 16;
    } else if (task->frame >= 57) {
        brightness = 128 - (task->frame - 57) * 16;
    } else {
        brightness = 128;
    }
    colour = brightness << 16 | brightness * 256 | brightness;
    for (star = 0; star < 30; star++) {
        if (stardustRaySkyStars[star].inUse) {
            DrawStardustRaySkyStar((StardustRayScreenPlace *)(star * 24 + (int)&stardustRaySkyStars[0].x), stardustRaySkyStars[star].pictureChoice, colour);
        }
    }
    if (battlePaused) {
    } else {
        if (task->frame >= 65) {
            task->state = 0xffff;
        }
        if (!task->frame) {
            for (star = 0; star < 24; star++) {
                for (colour = 0; colour < 30 && stardustRaySkyStars[colour].inUse; colour++) {
                }
                if (colour >= 30) {
                    break;
                }
                stardustRaySkyStars[colour].inUse = 1;
                stardustRayRandomIndex = (u8)(stardustRayRandomIndex + 1);
                stardustRaySkyStars[colour].pictureChoice = stardustRayRandomIndex;
                stardustRaySkyStars[colour].x = rand() % 600;
                stardustRaySkyStars[colour].y = rand() % 300;
            }
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one star of the sky as a square of 32 pixels on the screen.
 * HOW: There are two pictures; the second is taken for the number 0 only. It stands near the
 *      back, at a depth of a fifth.
 * Entry: the place on the screen; the number that chooses the picture; the colour.
 * Exit: nothing; the packet is drawn. */
/* @implements 0x004C9A22 ff7 DrawStardustRaySkyStar */
void DrawStardustRaySkyStar(StardustRayScreenPlace *place, int pictureChoice, int colour)
{
    PsxShadedQuadShorts *packet;

    packet = (PsxShadedQuadShorts *)GetPrimitiveBuffer();
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(0, stardustRayDrawings));
    packet->x2 = place->x;
    packet->x0 = packet->x2;
    packet->y1 = place->y;
    packet->y0 = packet->y1;
    packet->x3 = packet->x0 + 32;
    packet->x1 = packet->x3;
    packet->y3 = packet->y0 + 32;
    packet->y2 = packet->y3;
    if (pictureChoice) {
        packet->colour1 = 0x78c80000;
        packet->colour2 = 0x2d001f;
        packet->colour3 = 0x1f00;
        packet->uv3 = 31;
    } else {
        packet->colour1 = 0x78c80020;
        packet->colour2 = 0x2d003f;
        packet->colour3 = 0x1f20;
        packet->uv3 = 63;
    }
    packet->colour0 = colour | 0x2c000000;
    *(u8 *)((char *)packet + 7) |= 2;
    packet->tag = packet->tag & 0xffffff | 0x9000000;
    SetPrimitiveDepth(0.2f, 1.0f);
    DrawPsxPrimitive((PsxPacket *)packet);
    stardustRayPacketPointer = (PsxTexturedPacket *)packet;
}

/* WHAT IT DOES: Draws a ring that spreads on the ground where a star comes down.
 * HOW: It grows evenly and fades to black from frame 4 to 12.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004C9B72 ff7 DrawStardustRayRingTask */
void DrawStardustRayRingTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int moveZ[2];
    ShownEffectTask *effect;
    s16 curAngles[2];
    s16 turnAboutZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    effect = (ShownEffectTask *)&effectTasks[currentEffectTask];
    curAngles[0] = 0;
    curAngles[1] = 0;
    turnAboutZ = 0;
    PsxRotMatrix((EffectScratchVector *)curAngles, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = effect->x;
    *(int *)((char *)shiftXY + 6) = effect->y;
    *(int *)((char *)moveZ + 2) = effect->z;
    scaleZ = effect->stepZ;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    UpdateGteMatrices();
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(5, stardustRayDrawings);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (effect->frame >= 4) {
        request->fade = (effect->frame - 4) * 512;
    }
    PsxSetFarColour(0, 0, 0);
    stardustRayPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, stardustRayPacketPointer);
    if (effect->frame >= 12) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        effect->stepZ += effect->valueB;
        effect->frame++;
    }
}

/* WHAT IT DOES: Runs the stream of small glittering stars, each with rays that change all the
 *      time.
 * HOW: There are 180 places. The first 25 frames fill eight free ones and then fewer, four at
 *      least. The stars fall while they drift out from the middle; their fall gets slower until
 *      it stops. Each is drawn with its rays and gets darker, and is gone on the ground or
 *      after 32 frames.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004C9D12 ff7 StardustRayFlakesTask */
void StardustRayFlakesTask(void)
{
    EffectTask *task;
    int ownSpeed;
    int theAngle;
    int sizeUnit;
    int free;
    int count;
    EffectScratchWork *scratch;
    int star;
    PsxTurnMatrix *billboardRef;

    task = &effectTasks[currentEffectTask];
    scratch = (EffectScratchWork *)GetScratchpad(0);
    stardustRayFlakeAnimation = GetSecondOfSet(3, stardustRayDrawings);
    stardustRayFlakeTexture = GetSpriteOfSet(3, stardustRayDrawings);
    for (star = 0; star < 180; star++) {
        if (stardustRayFlakes[star].inUse) {
            stardustRayFlakeBlue = 128 - stardustRayFlakes[star].age * 4;
            stardustRayFlakeGreen = stardustRayFlakeBlue;
            stardustRayFlakeRed = stardustRayFlakeGreen;
            billboardRef = PlaceScaledBillboard((EffectScratchVector *)(star * 24 + (int)&stardustRayFlakes[0].x), stardustRayFlakes[star].size, -(stardustRayFlakes[star].size >> 3));
            scratch->z = billboardRef->transZ >> 4;
            stardustRayPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&stardustRayFlakeAnimation, battleOrderingTable + 112, 12, stardustRayPacketPointer);
            DrawStardustRayGlitter(scratch, star * 24 + (int)&stardustRayFlakes[0].x, stardustRayFlakes[star].rayPairs, stardustRayFlakeRed);
            if (!battlePaused) {
                stardustRayFlakes[star].x += stardustRayFlakes[star].stepX;
                stardustRayFlakes[star].y += stardustRayFlakes[star].stepY;
                stardustRayFlakes[star].z += stardustRayFlakes[star].stepZ;
                stardustRayFlakes[star].stepY += stardustRayFlakes[star].fallChange;
                if (stardustRayFlakes[star].stepY < 0) {
                    stardustRayFlakes[star].stepY = 0;
                } else {
                    stardustRayFlakes[star].fallChange--;
                }
                if (stardustRayFlakes[star].y > 0 || stardustRayFlakes[star].age >= 31) {
                    stardustRayFlakes[star].inUse = 0;
                }
                stardustRayFlakes[star].age++;
            }
        }
    }
    if (battlePaused) {
    } else {
        if (task->frame >= 55) {
            task->state = 0xffff;
        }
        if (task->frame < 25) {
            count = 8 - (task->frame >> 1);
            if (count < 4) {
                count = 4;
            }
            sizeUnit = 0xf33;
            for (star = 0; star < count; star++) {
                for (free = 0; free < 180 && stardustRayFlakes[free].inUse; free++) {
                }
                if (free >= 180) {
                    break;
                }
                stardustRayFlakes[free].inUse = 1;
                stardustRayFlakes[free].age = 0;
                theAngle = rand() % 0x1000;
                ownSpeed = rand() % 180 + 80;
                stardustRayFlakes[free].x = task->x + (PsxCos(theAngle) * ownSpeed >> 12);
                stardustRayFlakes[free].y = task->y;
                stardustRayFlakes[free].z = task->z + (PsxSin(theAngle) * ownSpeed >> 12);
                ownSpeed = rand() % 80 + 50;
                stardustRayFlakes[free].stepX = PsxCos(theAngle) * ownSpeed >> 12;
                stardustRayFlakes[free].stepY = rand() % 110 + 220;
                stardustRayFlakes[free].stepZ = PsxSin(theAngle) * ownSpeed >> 12;
                stardustRayFlakes[free].fallChange = -(rand() % 4 + 4);
                stardustRayFlakes[free].rayPairs = rand() % 5 + 3;
                theAngle = rand() % 0x1000 + 0xa00 - task->frame * 20;
                stardustRayFlakes[free].size = sizeUnit * theAngle >> 12;
            }
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the rays of a small star: thin lines from it to points round it.
 * HOW: For each step a random offset from a list of numbers, 70 to 170 in each direction, gives
 *      one point and the point opposite it. All points are put on the screen, and a see-through
 *      grey line goes from the star to each of them. Each point is put on the screen in the
 *      step after it was worked out: the star first, the last point behind the loop.
 * Entry: the work area; the place of the star; the number of pairs; the brightness.
 * Exit: nothing; the packets are drawn. */
/* @implements 0x004CA213 ff7 DrawStardustRayGlitter */
void DrawStardustRayGlitter(EffectScratchWork *glitterWork, int starPlace, int pairCount, u8 brightness)
{
    int theOffset;
    int i;
    int onePoint;
    PsxTexturedPacket *primitive;
    int clipFlags;
    int screenCue;
    int lineColour;

    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    *(Block8 *)((char *)glitterWork + 208) = *(Block8 *)starPlace;
    *(Block8 *)((char *)glitterWork + 16) = *(Block8 *)((char *)glitterWork + 208);
    onePoint = 1;
    for (i = 0; i < pairCount; i++) {
        stardustRayRandomIndex = (u8)(stardustRayRandomIndex + 1);
        theOffset = stardustRayRandoms[stardustRayRandomIndex] % 200 - 100;
        glitterWork->jitterX = theOffset > 0 ? theOffset + 70 : theOffset - 70;
        stardustRayRandomIndex = (u8)(stardustRayRandomIndex + 1);
        theOffset = stardustRayRandoms[stardustRayRandomIndex] % 200 - 100;
        glitterWork->jitterY = theOffset > 0 ? theOffset + 70 : theOffset - 70;
        stardustRayRandomIndex = (u8)(stardustRayRandomIndex + 1);
        theOffset = stardustRayRandoms[stardustRayRandomIndex] % 200 - 100;
        glitterWork->jitterZ = theOffset > 0 ? theOffset + 70 : theOffset - 70;
        PsxRotTransPersKeepDepth((EffectScratchVector *)((int)glitterWork + onePoint * 8 + 8), (ScratchCorners *)((int)glitterWork + onePoint * 4 + 220), (EffectScratchWork *)&screenCue, &clipFlags);
        *(s16 *)((char *)glitterWork + onePoint * 8 + 16) = glitterWork->pointX + glitterWork->jitterX;
        *(s16 *)((char *)glitterWork + onePoint * 8 + 18) = glitterWork->pointY + glitterWork->jitterY;
        *(s16 *)((char *)glitterWork + onePoint * 8 + 20) = glitterWork->pointZ + glitterWork->jitterZ;
        onePoint++;
        PsxRotTransPersKeepDepth((EffectScratchVector *)((int)glitterWork + onePoint * 8 + 8), (ScratchCorners *)((int)glitterWork + onePoint * 4 + 220), (EffectScratchWork *)&screenCue, &clipFlags);
        *(s16 *)((char *)glitterWork + onePoint * 8 + 16) = glitterWork->pointX - glitterWork->jitterX;
        *(s16 *)((char *)glitterWork + onePoint * 8 + 18) = glitterWork->pointY - glitterWork->jitterY;
        *(s16 *)((char *)glitterWork + onePoint * 8 + 20) = glitterWork->pointZ - glitterWork->jitterZ;
        onePoint++;
    }
    PsxRotTransPersKeepDepth((EffectScratchVector *)((int)glitterWork + onePoint * 8 + 8), (ScratchCorners *)((int)glitterWork + onePoint * 4 + 220), (EffectScratchWork *)&screenCue, &clipFlags);
    primitive = (PsxTexturedPacket *)GetPrimitiveBuffer();
    lineColour = brightness << 16 | brightness * 256 | brightness | 0x52000000;
    for (onePoint = 1; onePoint <= pairCount * 2; onePoint++) {
        primitive->place0 = glitterWork->starScreenPlace;
        primitive->place1 = *(int *)((char *)glitterWork + onePoint * 4 + 224);
        primitive->colour = lineColour;
        primitive->uv0 = 0;
        primitive->tag = primitive->tag & 0xffffff | 0x4000000;
        SetPrimitiveDepth(PsxGetLastDepth(), PsxGetLastInverseW());
        DrawPsxPrimitive((PsxPacket *)primitive);
    }
    stardustRayPacketPointer = primitive;
}

/* WHAT IT DOES: Runs the stream of stars that spin as they fall.
 * HOW: There are 120 places. The first 25 frames fill six free ones and then fewer, three at
 *      least. They fall like the small ones, turn the one way or the other, stay bright for
 *      sixteen frames and then get darker.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004CA5BA ff7 StardustRaySpinningStarsTask */
void StardustRaySpinningStarsTask(void)
{
    EffectTask *task;
    int ownSpeed;
    int theAngle;
    int sizeUnit;
    int free;
    int count;
    EffectScratchWork *scratch;
    int star;

    task = &effectTasks[currentEffectTask];
    scratch = (EffectScratchWork *)GetScratchpad(0);
    scratch->pointX = 0;
    scratch->pointY = 0;
    scratch->pointZ = 0;
    stardustRaySpinnerAnimation = GetSecondOfSet(1, stardustRayDrawings);
    stardustRaySpinnerTexture = GetSpriteOfSet(1, stardustRayDrawings);
    for (star = 0; star < 120; star++) {
        if (stardustRaySpinners[star].inUse) {
            if (stardustRaySpinners[star].age >= 16) {
                stardustRaySpinnerBlue = 128 - (stardustRaySpinners[star].age * 8 + (-128));
                stardustRaySpinnerGreen = stardustRaySpinnerBlue;
                stardustRaySpinnerRed = stardustRaySpinnerGreen;
            } else {
                stardustRaySpinnerBlue = 128;
                stardustRaySpinnerGreen = stardustRaySpinnerBlue;
                stardustRaySpinnerRed = stardustRaySpinnerGreen;
            }
            scratch->pointZ = stardustRaySpinners[star].turn;
            PsxRotMatrix((EffectScratchVector *)((int)scratch + 208), (PsxTurnMatrix *)((int)scratch + 352));
            scratch->pictureScaleZ = stardustRaySpinners[star].size;
            scratch->pictureScaleY = scratch->pictureScaleZ;
            scratch->pictureScaleX = scratch->pictureScaleY;
            PsxScaleMatrix((PsxMatrix *)((int)scratch + 352), (ScaleWork *)((int)scratch + 382));
            PlaceBillboard((EffectScratchVector *)(star * 24 + (int)&stardustRaySpinners[0].x), -(stardustRaySpinners[star].size >> 3), (PsxMatrix *)((int)scratch + 352));
            PsxSetRotMatrix((PsxTurnMatrix *)((int)scratch + 352));
            PsxSetTransMatrix((PsxMatrixNode *)((int)scratch + 352));
            stardustRayPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&stardustRaySpinnerAnimation, battleOrderingTable + 112, 12, stardustRayPacketPointer);
            if (!battlePaused) {
                stardustRaySpinners[star].x += stardustRaySpinners[star].stepX;
                stardustRaySpinners[star].y += stardustRaySpinners[star].stepY;
                stardustRaySpinners[star].z += stardustRaySpinners[star].stepZ;
                stardustRaySpinners[star].stepY += stardustRaySpinners[star].fallChange;
                stardustRaySpinners[star].turn += stardustRaySpinners[star].turnStep;
                if (stardustRaySpinners[star].stepY < 0) {
                    stardustRaySpinners[star].stepY = 0;
                } else {
                    stardustRaySpinners[star].fallChange--;
                }
                if (stardustRaySpinners[star].y > 0 || stardustRaySpinners[star].age >= 31) {
                    stardustRaySpinners[star].inUse = 0;
                }
                stardustRaySpinners[star].age++;
            }
        }
    }
    if (battlePaused) {
    } else {
        if (task->frame >= 55) {
            task->state = 0xffff;
        }
        if (task->frame < 25) {
            count = 6 - (task->frame >> 1);
            if (count < 3) {
                count = 3;
            }
            sizeUnit = 0x10e0;
            for (star = 0; star < count; star++) {
                for (free = 0; free < 120 && stardustRaySpinners[free].inUse; free++) {
                }
                if (free >= 120) {
                    break;
                }
                stardustRaySpinners[free].inUse = 1;
                stardustRaySpinners[free].age = 0;
                theAngle = rand() % 0x1000;
                ownSpeed = rand() % 180 + 80;
                stardustRaySpinners[free].x = task->x + (PsxCos(theAngle) * ownSpeed >> 12);
                stardustRaySpinners[free].y = task->y + ownSpeed;
                stardustRaySpinners[free].z = task->z + (PsxSin(theAngle) * ownSpeed >> 12);
                stardustRayRandomIndex = (u8)(stardustRayRandomIndex + 1);
                stardustRaySpinners[free].turn = stardustRayRandomIndex;
                ownSpeed = rand() % 85 + 50;
                stardustRaySpinners[free].stepX = PsxCos(theAngle) * ownSpeed >> 12;
                stardustRaySpinners[free].stepY = rand() % 130 + 200;
                stardustRaySpinners[free].stepZ = PsxSin(theAngle) * ownSpeed >> 12;
                stardustRaySpinners[free].fallChange = -(rand() % 4 + 4);
                stardustRaySpinners[free].turnStep = rand() % 220 + 150;
                if (stardustRaySpinners[free].turn & 1) {
                    stardustRaySpinners[free].turnStep = -stardustRaySpinners[free].turnStep;
                }
                theAngle = rand() % 0x1400 + 0x800 - task->frame * 4;
                stardustRaySpinners[free].size = sizeUnit * theAngle >> 12;
            }
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Runs the stream of stars that fall without turning.
 * HOW: There are 120 places. The first 25 frames fill six free ones and then fewer, three at
 *      least. They fall like the small ones and get darker from the start.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004CABF5 ff7 StardustRayPlainStarsTask */
void StardustRayPlainStarsTask(void)
{
    EffectTask *task;
    int ownSpeed;
    int theAngle;
    int sizeUnit;
    int free;
    int count;
    EffectScratchWork *scratch;
    int star;

    task = &effectTasks[currentEffectTask];
    scratch = (EffectScratchWork *)GetScratchpad(0);
    stardustRayPlainStarAnimation = GetSecondOfSet(2, stardustRayDrawings);
    stardustRayPlainStarTexture = GetSpriteOfSet(2, stardustRayDrawings);
    for (star = 0; star < 120; star++) {
        if (stardustRayPlainStars[star].inUse) {
            stardustRayPlainStarBlue = 128 - stardustRayPlainStars[star].age * 4;
            stardustRayPlainStarGreen = stardustRayPlainStarBlue;
            stardustRayPlainStarRed = stardustRayPlainStarGreen;
            PlaceScaledBillboard((EffectScratchVector *)(star * 24 + (int)&stardustRayPlainStars[0].x), stardustRayPlainStars[star].size, -(stardustRayPlainStars[star].size >> 3));
            stardustRayPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&stardustRayPlainStarAnimation, battleOrderingTable + 112, 12, stardustRayPacketPointer);
            if (!battlePaused) {
                stardustRayPlainStars[star].x += stardustRayPlainStars[star].stepX;
                stardustRayPlainStars[star].y += stardustRayPlainStars[star].stepY;
                stardustRayPlainStars[star].z += stardustRayPlainStars[star].stepZ;
                stardustRayPlainStars[star].stepY += stardustRayPlainStars[star].fallChange;
                if (stardustRayPlainStars[star].stepY < 0) {
                    stardustRayPlainStars[star].stepY = 0;
                } else {
                    stardustRayPlainStars[star].fallChange--;
                }
                if (stardustRayPlainStars[star].y > 0 || stardustRayPlainStars[star].age >= 31) {
                    stardustRayPlainStars[star].inUse = 0;
                }
                stardustRayPlainStars[star].age++;
            }
        }
    }
    if (battlePaused) {
    } else {
        if (task->frame >= 55) {
            task->state = 0xffff;
        }
        if (task->frame < 25) {
            count = 6 - (task->frame >> 1);
            if (count < 3) {
                count = 3;
            }
            sizeUnit = 0x1400;
            for (star = 0; star < count; star++) {
                for (free = 0; free < 120 && stardustRayPlainStars[free].inUse; free++) {
                }
                if (free >= 120) {
                    break;
                }
                stardustRayPlainStars[free].inUse = 1;
                stardustRayPlainStars[free].age = 0;
                theAngle = rand() % 0x1000;
                ownSpeed = rand() % 180 + 80;
                stardustRayPlainStars[free].x = task->x + (PsxCos(theAngle) * ownSpeed >> 12);
                stardustRayPlainStars[free].y = task->y + ownSpeed;
                stardustRayPlainStars[free].z = task->z + (PsxSin(theAngle) * ownSpeed >> 12);
                ownSpeed = rand() % 90 + 50;
                stardustRayPlainStars[free].stepX = PsxCos(theAngle) * ownSpeed >> 12;
                stardustRayPlainStars[free].stepY = rand() % 130 + 200;
                stardustRayPlainStars[free].stepZ = PsxSin(theAngle) * ownSpeed >> 12;
                stardustRayPlainStars[free].fallChange = -(rand() % 4 + 4);
                theAngle = rand() % 0x1000 + 0x800;
                stardustRayPlainStars[free].size = sizeUnit * theAngle >> 12;
            }
        }
        task->frame++;
    }
}
