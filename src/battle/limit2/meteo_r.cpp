#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of Meteorain into the battle's drawings, unless
 *      they are there already.
 * HOW: Fills a load request with the attack's own folder and hands it over with the table of
 *      file names and the place that keeps the finished set. Does nothing while the battle has
 *      no resources.
 * Entry: none; reads the battle's resources.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x004C1530 ff7 LoadMeteorainDrawings */
void LoadMeteorainDrawings(void)
{
    int setSize;
    int pathText[50];
    int owner;
    int requestRoom[3];
    TextureSetOptions *request;
    void *fileTable;

    if (battleResources && !meteorainDrawings) {
        setSize = 11;
        fileTable = meteorainFiles;
        owner = battleResources->drawingPool;
        request = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(request);
        request->keepKind = 0;
        request->folder = MakeBattleDataPath("limit2/meteo_r", pathText);
        LoadDrawingSet((void *)setSize, fileTable, request, (int *)&meteorainDrawings, (void *)owner);
    }
}

/* WHAT IT DOES: Starts the effect of Meteorain, the limit break in which meteors fly from the
 *      attacker down on the targets.
 * HOW: Loads the drawings, then starts the tasks.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: 0. */
/* @implements 0x004C15C0 ff7 StartMeteorain */
int StartMeteorain(int targetMask, int actor)
{
    LoadMeteorainDrawings();
    StartMeteorainTasks(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts the two tasks that Meteorain needs and notes who attacks whom.
 * HOW: One task changes the packet buffer of the effects each frame, the other sets the attack
 *      up.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x004C15DC ff7 StartMeteorainTasks */
void StartMeteorainTasks(int targetMask, int actor)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)SetUpMeteorain);
    meteorainTargets = targetMask;
    meteorainActor = actor;
}

/* WHAT IT DOES: Task that sets Meteorain up in one frame and starts the task that runs it.
 * HOW: Ends itself, notes the place and the size of the attacker, and lays the picture of the
 *      wind round the model of the whirl.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004C161D ff7 SetUpMeteorain */
void SetUpMeteorain(void)
{
    EffectTask *task;
    EffectScratchWork *work;

    task = &effectTasks[currentEffectTask];
    task->state = 0xffff;
    GetActorBonePosition(meteorainActor, battleActorStates[meteorainActor].centerPart, (PointWork *)meteorainActorPlace);
    meteorainActorRadius = battleActorStates[meteorainActor].bodyRadius;
    task = &effectTasks[StartEffectTask((int)RunMeteorain)];
    task->target = 0;
    work = (EffectScratchWork *)GetScratchpad(0);
    work->x = (int)meteorainWhirlModel;
    PrepareMeteorainWind((MeteorainWindWork *)work);
}

/* WHAT IT DOES: Lays the picture of the wind round the model of the whirl of Meteorain.
 * HOW: The faces stand after the points; the length word at the start of the model tells where.
 *      The upper half of the first face word is the texture page.
 * Entry: the work area with the model.
 * Exit: the packet word of the work area, which nothing uses. */
/* @implements 0x004C16C9 ff7 PrepareMeteorainWind */
int PrepareMeteorainWind(MeteorainWindWork *work)
{
    int points;
    int *faces;

    points = (int)work->model + 4;
    faces = (int *)(points + *work->model);
    work->textureBits = *faces & ~0xffff;
    faces++;
    faces = MapMeteorainWindFaces(work, points, faces);
    return work->packet;
}

/* WHAT IT DOES: Gives every face of the whirl of Meteorain its strip of the picture of the
 *      wind, so that the picture goes once round.
 * HOW: Works out the angle of the middle of each face round the axis, sorts the faces by it,
 *      and deals the 256 columns of the picture out from the right edge in equal strips; the
 *      last strips take one column more when the division leaves a rest. The rows are 255 and
 *      128.
 * Entry: the work area, the points and the list of faces, with the number of faces first.
 * Exit: the start of the first face; the texture places of all faces are set. */
/* @implements 0x004C1721 ff7 MapMeteorainWindFaces */
int *MapMeteorainWindFaces(MeteorainWindWork *work, int points, int *faces)
{
    int myFaceCount;
    int oneSpareColumns;
    int ownSortedCount;
    int myAngle;
    int columnUsed;
    int indexNow;
    PsxShortVector *point;
    int middleZ;
    int middleY;
    int sumX;
    MeteorainWindFace *face;

    work->startDirectionX = 0;
    work->startDirectionY = 0;
    work->startDirectionZ = -0x1000;
    myFaceCount = *faces;
    columnUsed = 0;
    ownSortedCount = 0;
    face = (MeteorainWindFace *)((int)faces + 4);
    for (indexNow = 0; indexNow < myFaceCount; indexNow++, face++) {
        point = (PsxShortVector *)(points + face->corner0);
        sumX = point->x;
        middleY = point->y;
        middleZ = point->z;
        point = (PsxShortVector *)(points + face->corner1);
        sumX += point->x;
        middleY += point->y;
        middleZ += point->z;
        point = (PsxShortVector *)(points + face->corner2);
        sumX += point->x;
        middleY += point->y;
        middleZ += point->z;
        point = (PsxShortVector *)(points + face->corner3);
        sumX += point->x;
        middleY += point->y;
        middleZ += point->z;
        face->u3 = 0;
        face->u2 = 0;
        face->u1 = 0;
        face->u0 = 0;
        sumX /= 4;
        middleY /= 4;
        middleZ /= 4;
        work->faceDirectionX = sumX;
        work->faceDirectionY = 0;
        work->faceDirectionZ = middleZ;
        PsxVectorNormal((EffectScratchWork *)((int)work + 168), (EffectScratchWork *)((int)work + 168));
        myAngle = AngleBetweenVectors((ScaleWork *)((int)work + 152), (ScaleWork *)((int)work + 168), (EffectScratchWork *)((int)work + 184));
        if (work->axisY > 0) {
            myAngle = 0x1000 - myAngle;
        }
        *(s16 *)((char *)meteorainWindOrder + ownSortedCount * 4) = myAngle;
        *(u8 *)((char *)meteorainWindOrder + ownSortedCount * 4 + 2) = indexNow;
        *(u8 *)((char *)meteorainWindOrder + ownSortedCount * 4 + 3) = 0;
        ownSortedCount++;
    }
    myAngle = myFaceCount;
    for (indexNow = 0; indexNow < myAngle - 1; indexNow++) {
        for (columnUsed = indexNow + 1; columnUsed < myAngle; columnUsed++) {
            if (*(s16 *)((char *)meteorainWindOrder + indexNow * 4) > *(s16 *)((char *)meteorainWindOrder + columnUsed * 4)) {
                ownSortedCount = meteorainWindOrder[indexNow];
                meteorainWindOrder[indexNow] = meteorainWindOrder[columnUsed];
                meteorainWindOrder[columnUsed] = ownSortedCount;
            }
        }
    }
    columnUsed = 255;
    oneSpareColumns = 256 % myAngle;
    face = (MeteorainWindFace *)((int)faces + 4);
    for (indexNow = 0; indexNow < myAngle; indexNow++) {
        middleY = *(u8 *)((char *)meteorainWindOrder + indexNow * 4 + 2);
        if (indexNow < myAngle - oneSpareColumns) {
            ownSortedCount = columnUsed - 256 / myAngle;
        } else {
            ownSortedCount = columnUsed - 256 / myAngle - 1;
            if (ownSortedCount < 0) {
                ownSortedCount = 0;
            }
        }
        face[middleY].u1 = columnUsed;
        face[middleY].u0 = columnUsed;
        face[middleY].u3 = ownSortedCount;
        face[middleY].u2 = ownSortedCount;
        face[middleY].v2 = 255;
        face[middleY].v0 = 255;
        face[middleY].v3 = 128;
        face[middleY].v1 = 128;
        columnUsed = ownSortedCount;
    }
    return (int *)face;
}

/* WHAT IT DOES: Task that runs Meteorain from the first wind to the end.
 * HOW: Frame 1: the whirl starts at the feet of the attacker. Frame 25: eight lights near the
 *      attacker. Frame 28: a flash that shrinks to the attacker. Frame 40: one meteor for each
 *      entry of the target list, eight at most, aimed at a chance point near the target. From
 *      frame 50 the targets in the list show a hit every third frame. The stage goes to a dark
 *      orange until frame 16 and back from frame 67. At frame 75 the sounds are freed and the
 *      task ends.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004C1B12 ff7 RunMeteorain */
void RunMeteorain(void)
{
    EffectTask *task;
    MovingEffectTask *started;
    int spread;
    int targetHere;
    int size;
    ImpactRecord *impactHere;
    s16 darkness;

    if (battlePaused) {
    } else {
        task = &effectTasks[currentEffectTask];
        if (!task->frame) {
            LoadSoundEffect(392, 0);
            LoadSoundEffect(250, 0);
        }
        if (task->frame == 1) {
            size = meteorainActorRadius + 288;
            started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateMeteorainWhirl)];
            *(Block8 *)((char *)started + 4) = *(Block8 *)meteorainActorPlace;
            started->y = 0;
            started->stepX = 0;
            started->stepY = 0xfee0;
            started->stepZ = (size << 12) / 750;
            started->valueB = started->stepZ / 9;
            started->valueC = 0;
            started->stepC = started->stepZ / 9 * 2;
            LoadSoundEffect(48, 0);
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 539);
        }
        if (task->frame == 25) {
            GetActorBonePosition(meteorainActor, battleActorStates[meteorainActor].centerPart, (PointWork *)meteorainActorPlace);
            for (size = 0; size < 8; size++) {
                started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateMeteorainLight)];
                *(Block8 *)((char *)started + 4) = *(Block8 *)meteorainActorPlace;
                started->x += rand() % 400 - 200;
                started->z += rand() % 400 - 200;
                meteorainActorY += rand() % 60 + size * 4 + 150;
                started->valueD = 0x2000 - size * 512;
                started->stepD = rand() % 30 + size + 80;
            }
            PlayEffectSound(41, GetSoundPan((EffectScratchVector *)((int)task + 4)), 48);
        }
        if (task->frame == 28) {
            size = meteorainActorRadius + 576;
            targetHere = size * 8;
            started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateMeteorainFlash)];
            GetActorBonePosition(meteorainActor, battleActorStates[meteorainActor].centerPart, (PointWork *)((int)started + 4));
            started->valueD = (targetHere << 12) / 1000;
            started->stepD = (targetHere - size << 12) / 1000 / 8;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 392);
        }
        if (task->frame == 40) {
            GetActorBonePosition(meteorainActor, battleActorStates[meteorainActor].centerPart, (PointWork *)meteorainActorPlace);
            for (size = 0; size < 8; size++) {
                targetHere = effectTargetList[size];
                if (targetHere == 255) {
                    break;
                }
                started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunMeteorainMeteor)];
                GetActorBonePosition(targetHere, battleActorStates[targetHere].centerPart, (PointWork *)((int)started + 4));
                spread = battleActorStates[targetHere].bodyRadius + 288;
                if (spread > 0x76c) {
                    spread = 0x76c;
                }
                started->x += rand() % (spread * 2) - spread;
                started->y = 0;
                started->z += rand() % (spread * 2) - spread;
                started->valueA = rand() % 9 + (size >> 1) + 1;
                started->stepX = size;
                started->stepY = targetHere;
                started->valueD = rand() % 768 + 0x500;
                started->target = 0;
            }
        }
        if (task->frame < 16) {
            stageColourRed = 84;
            stageColourGreen = 28;
            stageColourBlue = 4;
            darkness = task->frame * 144;
        } else if (task->frame >= 67) {
            darkness = 0x900 - (task->frame - 67) * 288;
        } else {
            darkness = 0x900;
        }
        if (task->frame >= 50 && !(task->frame % 3)) {
            size = effectTargetList[task->target];
            if (size != 255) {
                impactHere = NewEffectMessage(10);
                impactHere->target = size;
                impactHere->angle = task->target;
                task->target++;
            }
        }
        if (task->frame >= 75) {
            darkness = 0;
            task->state = 0xffff;
            UnloadSoundEffect(48, 15);
            UnloadSoundEffect(392, 15);
            UnloadSoundEffect(250, 15);
        }
        stageFadeLevel = darkness;
        task->frame++;
    }
}

/* WHAT IT DOES: Task of the flash at the attacker before the meteors of Meteorain fly.
 * HOW: The model faces the camera, starts eight times as large as it ends and gets smaller for
 *      8 frames. It comes up from black in 6 frames and goes back from frame 17; the task ends
 *      at 27.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004C20FF ff7 UpdateMeteorainFlash */
void UpdateMeteorainFlash(void)
{
    int notUsed[8];
    ShownEffectTask *flash;
    int thisUnused[2];
    ModelDrawRequest *request;
    int unused[4];

    flash = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)flash + 4), flash->valueD, -576);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(4, meteorainDrawings);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (flash->frame < 6) {
        request->fade = 0x1000 - flash->frame * 682;
    } else if (flash->frame >= 17) {
        request->fade = (flash->frame - 17) * 409;
    } else {
        request->fade = 0;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (flash->frame >= 27) {
        flash->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (flash->frame < 8) {
            flash->valueD -= flash->stepD;
        }
        flash->frame++;
    }
}

/* WHAT IT DOES: Task of the whirl of wind round the attacker of Meteorain.
 * HOW: The model turns, gets wider each frame, and higher for the first 9 frames. The picture
 *      of the wind is set for all four kinds of blended face. It fades from frame 12 and ends
 *      at 20.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004C2265 ff7 UpdateMeteorainWhirl */
void UpdateMeteorainWhirl(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    MovingEffectTask *task;
    s16 thisTurn[2];
    s16 turnZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    thisTurn[0] = 0;
    thisTurn[1] = task->stepX;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)thisTurn, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    scaleZ = task->stepZ;
    scaleX = scaleZ;
    curScaleY = task->valueC;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    UpdateGteMatrices();
    SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(7, meteorainDrawings));
    SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(8, meteorainDrawings));
    SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(9, meteorainDrawings));
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(10, meteorainDrawings));
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = (DrawingList *)meteorainWhirlModel;
    request->flags = 40;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame >= 12) {
        request->fade -= (task->frame - 12) * 16;
    }
    effectPacketPointer = (PsxTexturedPacket *)DrawMeteorainWind(request, battleOrderingTable + 112, 12, (int)effectPacketPointer);
    if (task->frame >= 20) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->stepX += task->stepY;
        task->stepY -= task->stepY >> 6;
        task->stepZ += task->valueB;
        if (task->frame < 9) {
            task->valueC += task->stepC;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws a model with options for its colours, used for the whirl of Meteorain.
 * HOW: Goes through the four lists of the model: textured triangles, textured faces with four
 *      corners, coloured triangles and coloured faces with four corners. With option 0x20 both
 *      sides are seen. With 0x80 the brightness comes from the model and is faded by the
 *      request; otherwise faces with four corners take the brightness of the request, and
 *      textured triangles whatever the last face left. With 8 the packets are blended.
 * Entry: the request; the depth table, the depth shift and the packet, none of them used.
 * Exit: the packet that was used last. */
/* @implements 0x004C24C3 ff7 DrawMeteorainWind */
PsxShadedQuad *DrawMeteorainWind(ModelDrawRequest *request, int depthTable, int depthShiftBits, int packetPlace)
{
    int theDepth;
    PsxTexturedPacket *texturedQuad;
    int oneSpare;
    PsxTexturedPacket *trianglePacketUsed;
    int index;
    MeteorainFace *myFace;
    PsxShadedQuad *colourQuad;
    int theProjection;
    int thisFacing;
    PsxShadedQuad *theColourTriangle;
    int shade[2];
    int theFaceCount;
    TracedPoint *pointC;
    int points;
    s16 pageBits;
    TracedPoint *thePointB;
    int spare;
    ScratchCorners *pointA;

    points = (int)request->model + 4;
    myFace = (MeteorainFace *)(points + *(int *)request->model);
    trianglePacketUsed = (PsxTexturedPacket *)GetPrimitiveBuffer();
    theFaceCount = myFace->corner0;
    *(int *)&myFace += 2;
    pageBits = myFace->corner0 & 0x19f | request->texturePage;
    *(int *)&myFace += 2;
    pointA = (ScratchCorners *)(points + myFace->corner0);
    thePointB = (TracedPoint *)(points + myFace->corner1);
    pointC = (TracedPoint *)(points + myFace->corner2);
    for (index = 0; index < theFaceCount; index++) {
        GteLoadVertices(pointA, thePointB, pointC);
        GteTransformTriangle();
        pointA = (ScratchCorners *)(points + *(s16 *)((char *)myFace + 16));
        thePointB = (TracedPoint *)(points + *(s16 *)((char *)myFace + 18));
        pointC = (TracedPoint *)(points + myFace->nextCornerA);
        GteStoreFlag(&theProjection);
        if (!(theProjection & 0x60000)) {
            if (request->flags & 0x20) {
                thisFacing = 1;
            } else {
                GteStoreFacing(&thisFacing);
            }
            if (thisFacing > 0) {
                trianglePacketUsed->tag = 0x7000000;
                GteStoreAverageDepth(&theDepth);
                trianglePacketUsed->uv0 = myFace->colour0;
                trianglePacketUsed->uv1 = myFace->colour1;
                trianglePacketUsed->uv2 = *(s16 *)((char *)myFace + 14);
                trianglePacketUsed->texturePage = pageBits;
                if (request->flags & 0x80) {
                    shade[0] = myFace->corner3 & 0xff;
                    shade[0] = shade[0] << 16 | 0x24000000 | shade[0] * 256 | shade[0];
                    if (request->fade) {
                        PsxDpqColour((ColourBytes *)shade, request->fade, (ColourBytes *)((int)trianglePacketUsed + 4));
                        *(u8 *)((char *)trianglePacketUsed + 7) = 36;
                    } else {
                        trianglePacketUsed->colour = shade[0];
                    }
                } else {
                    trianglePacketUsed->colour = shade[0] << 16 | 0x24000000 | shade[0] * 256 | shade[0];
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)trianglePacketUsed + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)trianglePacketUsed);
            }
        }
        *(int *)&myFace += 16;
    }
    theFaceCount = myFace->corner0;
    *(int *)&myFace += 4;
    texturedQuad = trianglePacketUsed;
    pointA = (ScratchCorners *)(points + myFace->corner0);
    thePointB = (TracedPoint *)(points + myFace->corner1);
    pointC = (TracedPoint *)(points + myFace->corner2);
    for (index = 0; index < theFaceCount; index++) {
        GteLoadVertices(pointA, thePointB, pointC);
        GteTransformTriangle();
        pointA = (ScratchCorners *)(points + myFace->nextCornerA);
        thePointB = (TracedPoint *)(points + myFace->nextCornerB);
        pointC = (TracedPoint *)(points + myFace->nextCornerC);
        GteStoreFlag(&theProjection);
        if (!(theProjection & 0x60000)) {
            if (request->flags & 0x20) {
                thisFacing = 1;
            } else {
                GteStoreFacing(&thisFacing);
            }
            if (thisFacing >= 0) {
                GteLoadVertex3((ScratchCorners *)(points + myFace->corner3));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                texturedQuad->tag = 0x9000000;
                texturedQuad->uv0 = myFace->colour0;
                texturedQuad->uv1 = myFace->colour1;
                texturedQuad->uv2 = *(s16 *)((char *)myFace + 14);
                texturedQuad->uv3 = myFace->colour2;
                texturedQuad->texturePage = pageBits;
                if (request->flags & 0x80) {
                    shade[0] = *(s16 *)((char *)myFace + 18) & 0xff;
                    shade[0] = shade[0] << 16 | 0x2c000000 | shade[0] * 256 | shade[0];
                    if (request->fade) {
                        PsxDpqColour((ColourBytes *)shade, request->fade, (ColourBytes *)((int)texturedQuad + 4));
                        *(u8 *)((char *)texturedQuad + 7) = 44;
                    } else {
                        texturedQuad->colour = shade[0];
                    }
                } else {
                    shade[0] = request->fade & 0xff;
                    texturedQuad->colour = shade[0] << 16 | 0x2c000000 | shade[0] * 256 | shade[0];
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)texturedQuad + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)texturedQuad);
            }
        }
        *(int *)&myFace += 20;
    }
    theFaceCount = myFace->corner0;
    *(int *)&myFace += 4;
    theColourTriangle = (PsxShadedQuad *)texturedQuad;
    pointA = (ScratchCorners *)(points + myFace->corner0);
    thePointB = (TracedPoint *)(points + myFace->corner1);
    pointC = (TracedPoint *)(points + myFace->corner2);
    for (index = 0; index < theFaceCount; index++) {
        GteLoadVertices(pointA, thePointB, pointC);
        GteTransformTriangle();
        pointA = (ScratchCorners *)(points + myFace->nextCornerA);
        thePointB = (TracedPoint *)(points + myFace->nextCornerB);
        pointC = (TracedPoint *)(points + myFace->nextCornerC);
        GteStoreFlag(&theProjection);
        if (!(theProjection & 0x60000)) {
            if (request->flags & 0x20) {
                thisFacing = 1;
            } else {
                GteStoreFacing(&thisFacing);
            }
            if (thisFacing >= 0) {
                theColourTriangle->tag = 0x6000000;
                GteStoreAverageDepth(&theDepth);
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)myFace + 8), (ColourBytes *)((int)myFace + 12), (ColourBytes *)((int)myFace + 16), request->fade, (ColourBytes *)((int)theColourTriangle + 4), (ColourBytes *)((int)theColourTriangle + 12), (ColourBytes *)((int)theColourTriangle + 20));
                } else {
                    theColourTriangle->colour0 = myFace->colour0;
                    theColourTriangle->colour1 = myFace->colour1;
                    theColourTriangle->colour2 = myFace->colour2;
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)theColourTriangle + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)theColourTriangle);
            }
        }
        *(int *)&myFace += 20;
    }
    theFaceCount = myFace->corner0;
    *(int *)&myFace += 4;
    colourQuad = theColourTriangle;
    pointA = (ScratchCorners *)(points + myFace->corner0);
    thePointB = (TracedPoint *)(points + myFace->corner1);
    pointC = (TracedPoint *)(points + myFace->corner2);
    for (index = 0; index < theFaceCount; index++) {
        GteLoadVertices(pointA, thePointB, pointC);
        GteTransformTriangle();
        pointA = (ScratchCorners *)(points + myFace->nextCornerC);
        thePointB = (TracedPoint *)(points + myFace->nextCornerD);
        pointC = (TracedPoint *)(points + myFace->nextCornerE);
        GteStoreFlag(&theProjection);
        if (!(theProjection & 0x60000)) {
            if (request->flags & 0x20) {
                thisFacing = 1;
            } else {
                GteStoreFacing(&thisFacing);
            }
            if (thisFacing >= 0) {
                GteLoadVertex3((ScratchCorners *)(points + myFace->corner3));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                colourQuad->tag = 0x8000000;
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)myFace + 8), (ColourBytes *)((int)myFace + 12), (ColourBytes *)((int)myFace + 16), request->fade, (ColourBytes *)((int)colourQuad + 4), (ColourBytes *)((int)colourQuad + 12), (ColourBytes *)((int)colourQuad + 20));
                    PsxDpqColour((ColourBytes *)((int)myFace + 20), request->fade, (ColourBytes *)((int)colourQuad + 28));
                } else {
                    colourQuad->colour0 = myFace->colour0;
                    colourQuad->colour1 = myFace->colour1;
                    colourQuad->colour2 = myFace->colour2;
                    colourQuad->colour3 = *(int *)((char *)myFace + 20);
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)colourQuad + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)colourQuad);
            }
        }
        *(int *)&myFace += 24;
    }
    return colourQuad;
}

/* WHAT IT DOES: Task of one of the eight lights near the attacker of Meteorain.
 * HOW: Shows eight pictures of the first effect sheet, one per frame, side by side in the
 *      texture, while the place moves along y and slows down.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004C2CCF ff7 UpdateMeteorainLight */
void UpdateMeteorainLight(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    meteorainLightColumn = task->frame * 32;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueD, -(task->valueD >> 3));
    meteorainLightTexture = GetBattleTexture(1, battleResources);
    effectPacketPointer = DrawEffectSprite((SpriteRectRequest *)meteorainLightRequest, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 7) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->y += task->stepD;
        task->stepD -= task->stepD >> 4;
        task->frame++;
    }
}

/* WHAT IT DOES: Task that runs one meteor of Meteorain: its flight, its blast and its smoke.
 * HOW: After its delay it starts a meteor that needs 6 frames to the chosen point. On frame 5
 *      come two blast models that turn against each other, a flash and the sound; on frame 7
 *      the smoke. The later meteors keep the task longer, by 3 frames each.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004C2DBB ff7 RunMeteorainMeteor */
void RunMeteorainMeteor(void)
{
    MovingEffectTask *task;
    MovingEffectTask *theBlast;
    int notUsed[2];
    int myBlastSize;
    MovingEffectTask *meteor;
    int unused;

    if (battlePaused) {
    } else {
        task = (MovingEffectTask *)&effectTasks[currentEffectTask];
        if (task->target < task->valueA) {
            task->target++;
        } else {
            if (!task->frame) {
                meteor = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateMeteorainRock)];
                *(Block8 *)((char *)meteor + 4) = *(Block8 *)meteorainActorPlace;
                meteor->stepX = (task->x - meteor->x) / 6;
                meteor->stepY = (task->y - meteor->y) / 6;
                meteor->stepZ = (task->z - meteor->z) / 6;
                meteor->target = task->valueD;
            }
            if (task->frame == 5) {
                myBlastSize = task->valueD * 700 / 0xa00;
                myBlastSize += myBlastSize >> 1;
                theBlast = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateMeteorainOuterBlast)];
                *(Block8 *)((char *)theBlast + 4) = *(Block8 *)((char *)task + 4);
                theBlast->stepX = rand() % 0x1000;
                theBlast->stepY = rand() % 240 + 300;
                theBlast->valueD = 0;
                theBlast->stepD = (myBlastSize << 12) / 600 / 2;
                theBlast = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateMeteorainInnerBlast)];
                *(Block8 *)((char *)theBlast + 4) = *(Block8 *)((char *)task + 4);
                theBlast->stepX = rand() % 0x1000;
                theBlast->stepY = -(rand() % 240 + 300);
                theBlast->valueD = 0;
                theBlast->stepD = (myBlastSize << 12) / 600 / 2;
                theBlast = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateMeteorainBlastFlash)];
                *(Block8 *)((char *)theBlast + 4) = *(Block8 *)((char *)task + 4);
                theBlast->stepD = (myBlastSize << 12) / 700 / 3;
                theBlast->valueD = theBlast->stepD;
                PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 250);
            }
            if (task->frame == 7) {
                theBlast = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateMeteorainSmoke)];
                *(Block8 *)((char *)theBlast + 4) = *(Block8 *)((char *)task + 4);
                theBlast->valueD = task->valueD * 0x500 / 0xa00;
                theBlast->target = task->stepX;
            }
            if (task->frame >= task->stepX * 3 + 20) {
                task->state = 0xffff;
            }
            task->frame++;
        }
    }
}

/* WHAT IT DOES: Task of a meteor of Meteorain in flight, with its tail, its shadow and its
 *      sparks.
 * HOW: The tail points along the way of flight and its picture jumps by half each frame; the
 *      rock itself turns about all three axes. The shadow is the battle's own shadow model at
 *      height 0 under the meteor. Each frame one spark starts on a circle round the tail and
 *      goes towards the middle. The task ends after 6 frames.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004C3108 ff7 UpdateMeteorainRock */
void UpdateMeteorainRock(void)
{
    s16 shadowScale;
    PsxTurnMatrix *theRockMatrix;
    PsxTurnMatrix *cameraTurn;
    MovingEffectTask *spark;
    PsxTurnMatrix *matrix;
    EffectScratchVector *ringPoint;
    int i;
    s16 backwardsKept[2];
    s16 backwardsZ;
    int projectionHere;
    MovingEffectTask *taskHere;
    EffectScratchWork *place;
    int angle;

    taskHere = (MovingEffectTask *)&effectTasks[currentEffectTask];
    meteorainRockScaleZ = taskHere->target;
    meteorainRockScaleY = meteorainRockScaleZ;
    meteorainRockScaleX = meteorainRockScaleY;
    shadowScale = (taskHere->target << 12) / 0xa00;
    meteorainShadowScaleZ = shadowScale;
    meteorainShadowScaleY = meteorainShadowScaleZ;
    meteorainShadowMatrix = meteorainShadowScaleY;
    matrix = (PsxTurnMatrix *)GetScratchpad(0);
    cameraTurn = (PsxTurnMatrix *)((int)matrix + 30);
    theRockMatrix = (PsxTurnMatrix *)((int)cameraTurn + 30);
    ringPoint = (EffectScratchVector *)((int)theRockMatrix + 30);
    place = (EffectScratchWork *)((int)ringPoint + 8);
    backwardsKept[0] = -taskHere->stepX;
    backwardsKept[1] = -taskHere->stepY;
    backwardsZ = -taskHere->stepZ;
    BuildDirectionMatrix((PsxMatrix *)backwardsKept, (PsxMatrix *)matrix);
    matrix->transX = taskHere->x;
    matrix->transY = taskHere->y;
    matrix->transZ = taskHere->z;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&meteorainRockScaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)cameraTurn);
    PsxSetRotMatrix(cameraTurn);
    PsxSetTransMatrix((PsxMatrixNode *)cameraTurn);
    meteorainTailRequest = GetDrawingOfSet(6, meteorainDrawings);
    effectPacketPointer = DrawEffectModel((ModelDrawRequest *)&meteorainTailRequest, battleOrderingTable + 112, 12, effectPacketPointer);
    PsxRotMatrixYXZ((EffectScratchVector *)&meteorainRockTurnX, (PsxMatrix *)theRockMatrix);
    PsxCompMatrix((PsxMatrix *)cameraTurn, (char *)theRockMatrix, (PsxMatrixNode *)theRockMatrix);
    PsxSetRotMatrix(theRockMatrix);
    meteorainRockRequest = GetDrawingOfSet(5, meteorainDrawings);
    effectPacketPointer = DrawEffectModel((ModelDrawRequest *)&meteorainRockRequest, battleOrderingTable + 112, 12, effectPacketPointer);
    meteorainShadowX = taskHere->x;
    meteorainShadowZ = taskHere->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&meteorainShadowMatrix, (PsxMatrixNode *)cameraTurn);
    PsxSetRotMatrix(cameraTurn);
    PsxSetTransMatrix((PsxMatrixNode *)cameraTurn);
    if (battleResources) {
        meteorainShadowRequest = *(int *)((char *)battleResources + 8);
    } else {
        meteorainShadowRequest = 0;
    }
    effectPacketPointer = DrawEffectModel((ModelDrawRequest *)&meteorainShadowRequest, battleOrderingTable + 0x4078, 1, effectPacketPointer);
    if (!battlePaused) {
        PsxSetRotMatrix(matrix);
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
        for (i = 0; i < 1; i++) {
            angle = (i << 12) + rand() % 0x1000;
            ringPoint->x = PsxSin(angle) * 1000 >> 12;
            ringPoint->y = PsxCos(angle) * 1000 >> 12;
            ringPoint->z = rand() % 1000;
            PsxRotTrans(ringPoint, place, &projectionHere);
            spark = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateMeteorainSpark)];
            spark->x = place->x;
            spark->y = place->y;
            spark->z = place->z;
            ringPoint->z = 0;
            PsxApplyRotMatrix(ringPoint, place);
            spark->stepX = -place->x / 3;
            spark->stepY = -place->y / 3;
            spark->stepZ = -place->z / 3;
        }
        meteorainTailScroll ^= 0x80;
        meteorainRockTurnX += 128;
        meteorainRockTurnY += 256;
        meteorainRockTurnZ += 384;
        taskHere->frame++;
        if (taskHere->frame >= 6) {
            taskHere->state = 0xffff;
        }
        taskHere->x += taskHere->stepX;
        taskHere->y += taskHere->stepY;
        taskHere->z += taskHere->stepZ;
    }
}

/* WHAT IT DOES: Task of a spark at the tail of a meteor of Meteorain, a single dot.
 * HOW: The dot is red with a chance amount of green, new each frame. It moves for 3 frames and
 *      ends after 5.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004C359B ff7 UpdateMeteorainSpark */
void UpdateMeteorainSpark(void)
{
    PsxPacket *packet;
    int averageDepth;
    int projectionFlags;
    MovingEffectTask *taskUsed;
    int screenPlace;

    taskUsed = (MovingEffectTask *)&effectTasks[currentEffectTask];
    packet = (PsxPacket *)GetPrimitiveBuffer();
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    averageDepth = PsxTransformCorner0((ScratchCorners *)((int)taskUsed + 4), (int)&screenPlace, &projectionFlags);
    if (!(projectionFlags & 0x60000)) {
        packet->tag = packet->tag & 0xffffff | 0x2000000;
        packet->code = 104;
        packet->red = 255;
        packet->green = rand() & 0xff;
        packet->blue = 0;
        DrawPsxPrimitive(packet);
    }
    if (!battlePaused) {
        if (taskUsed->frame < 3) {
            taskUsed->x += taskUsed->stepX;
            taskUsed->y += taskUsed->stepY;
            taskUsed->z += taskUsed->stepZ;
        }
        taskUsed->frame++;
        if (taskUsed->frame >= 5) {
            taskUsed->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task of the smoke where a meteor of Meteorain has come down.
 * HOW: Each meteor has 64 places for puffs. For 6 frames two new puffs a frame start at chance
 *      points round the blast; each one stands still and shows its 8 pictures. The task ends at
 *      frame 16.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004C36C7 ff7 UpdateMeteorainSmoke */
void UpdateMeteorainSmoke(void)
{
    ShownEffectTask *task;
    int spread;
    int thisReach;
    int thisUnused;
    int slot;
    int unused;
    MeteorainPuff *curPuffs;
    int indexKept;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    curPuffs = (MeteorainPuff *)(task->valueE * 0x600 + (int)meteorainPuffs);
    meteorainPuffSprite = GetSecondOfSet(0, meteorainDrawings);
    meteorainPuffTexture = GetSpriteOfSet(0, meteorainDrawings);
    for (indexKept = 0; indexKept < 64; indexKept++) {
        if (curPuffs[indexKept].used) {
            meteorainPuffFrame = curPuffs[indexKept].age;
            PlaceScaledBillboard((EffectScratchVector *)((int)curPuffs + indexKept * 24 + 4), curPuffs[indexKept].size, -(curPuffs[indexKept].size >> 3));
            effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&meteorainPuffSprite, battleOrderingTable + 112, 12, effectPacketPointer);
            if (!battlePaused) {
                if (curPuffs[indexKept].age >= 7) {
                    curPuffs[indexKept].used = 0;
                }
                curPuffs[indexKept].age++;
            }
        }
    }
    if (battlePaused) {
    } else {
        if (task->frame >= 16) {
            task->state = 0xffff;
        }
        if (task->frame < 6) {
            thisReach = task->valueD;
            spread = thisReach * 2;
            for (indexKept = 0; indexKept < 2; indexKept++) {
                for (slot = 0; slot < 64 && curPuffs[slot].used; slot++) {
                }
                if (slot >= 64) {
                    break;
                }
                curPuffs[slot].used = 1;
                curPuffs[slot].age = 0;
                curPuffs[slot].x = task->x + (rand() % spread - thisReach);
                curPuffs[slot].y = task->y - rand() % thisReach;
                curPuffs[slot].z = task->z + (rand() % spread - thisReach);
                curPuffs[slot].size = rand() % 0x800 + 0x2000;
            }
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Task of the first of the two blast models of a meteor of Meteorain.
 * HOW: The model turns and grows, both more slowly each frame. It fades from frame 8 and ends
 *      at 16.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004C3977 ff7 UpdateMeteorainOuterBlast */
void UpdateMeteorainOuterBlast(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    MovingEffectTask *task;
    s16 thisTurn[2];
    s16 turnZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    thisTurn[0] = 0;
    thisTurn[1] = task->stepX;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)thisTurn, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    scaleZ = task->valueD;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(1, meteorainDrawings);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame >= 8) {
        request->fade = 128 - (task->frame - 8) * 16;
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 16) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->stepX += task->stepY;
        task->stepY -= task->stepY / 5;
        task->valueD += task->stepD;
        task->stepD -= task->stepD >> 2;
        task->frame++;
    }
}

/* WHAT IT DOES: Task of the second blast model of a meteor of Meteorain, which turns the other
 *      way.
 * HOW: The model turns and grows, both more slowly each frame. It fades from frame 8 and ends
 *      at 16. The turn against the first one comes from the step the task was started with.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004C3B5F ff7 UpdateMeteorainInnerBlast */
void UpdateMeteorainInnerBlast(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    MovingEffectTask *task;
    s16 thisTurn[2];
    s16 turnZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    thisTurn[0] = 0;
    thisTurn[1] = task->stepX;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)thisTurn, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    scaleZ = task->valueD;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(2, meteorainDrawings);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame >= 8) {
        request->fade = 128 - (task->frame - 8) * 16;
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 16) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->stepX += task->stepY;
        task->stepY -= task->stepY / 5;
        task->valueD += task->stepD;
        task->stepD -= task->stepD >> 2;
        task->frame++;
    }
}

/* WHAT IT DOES: Task of the flash in the blast of a meteor of Meteorain.
 * HOW: The model does not turn. It grows evenly, fades to black from frame 4 and ends at 12.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004C3D47 ff7 UpdateMeteorainBlastFlash */
void UpdateMeteorainBlastFlash(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    ShownEffectTask *task;
    s16 thisTurn[2];
    s16 turnZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    thisTurn[0] = 0;
    thisTurn[1] = 0;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)thisTurn, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    scaleZ = task->valueD;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(3, meteorainDrawings);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (task->frame >= 4) {
        request->fade = (task->frame - 4) * 512;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 12) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->valueD += task->stepD;
        task->frame++;
    }
}
