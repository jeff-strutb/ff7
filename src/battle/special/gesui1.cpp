#include "game.h"

/* WHAT IT DOES: Loads the drawings of the wave of sewage: 2 sprites and 2 pictures from the
 *      folder SPECIAL/GESUI1.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x00512550 ff7 LoadSewageWaveDrawings */
void LoadSewageWaveDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !sewageWaveDrawings) {
        fileCount = 4;
        files = sewageWaveFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SPECIAL/GESUI1", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&sewageWaveDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the wave of sewage, an attack of an enemy: a wave of dirty water runs
 *      over the battle from the attacker to the targets.
 * HOW: Loads the drawings when needed and sets direction, brightness and speed to their first
 *      values.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x005125E0 ff7 PlaySewageWave */
void PlaySewageWave(int targetMask, int attacker)
{
    LoadSewageWaveDrawings();
    sewageWaveDirection = 1;
    sewageWaveBrightness = 0;
    sewageWaveSpeed = 400;
    StartSewageWave(targetMask, attacker);
}

/* WHAT IT DOES: Starts the wave of sewage so that it comes from behind the targets.
 * HOW: The same as the other start, but the wave runs from the targets to the attacker.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x00512615 ff7 PlaySewageWaveFromBehind */
void PlaySewageWaveFromBehind(int targetMask, int attacker)
{
    LoadSewageWaveDrawings();
    sewageWaveDirection = 1;
    sewageWaveBrightness = 0;
    sewageWaveSpeed = 400;
    StartSewageWaveFromBehind(targetMask, attacker);
}

/* WHAT IT DOES: Starts the task and the sound of the wave of sewage that runs to the targets.
 * HOW: Fills the table of sines first. One task serves all targets. The direction along z is
 *      turned round when the attacker stands further along z than the targets.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0051264A ff7 StartSewageWave */
void StartSewageWave(int targetMask, int attacker)
{
    ShownEffectTask *task;
    s16 angle;

    sewageWaveTargets = targetMask;
    for (angle = 0; angle < 0x1000; angle++) {
        sewageSines[angle] = PsxSin(angle);
    }
    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunSewageWave)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)((int)task + 4));
    GetTargetsCentre(targetMask, (PointWork *)((int)task + 12));
    if (task->z > task->stepZ) {
        sewageWaveDirection *= -1;
    }
    PlayBattleSoundAtActor(306, attacker, 64);
}

/* WHAT IT DOES: Runs the wave of sewage frame by frame.
 * HOW: Frame 0 starts the water and fades the stage to black in 4 frames; from frame 20 on it
 *      gets light again. In frames 37 to 43 two splashes a frame show at every target. Frame 40
 *      tells the battle of the hits; the task ends at 60.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00512724 ff7 RunSewageWave */
void RunSewageWave(void)
{
    EffectTask *newTask;
    int ownUnused[2];
    s16 index;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
            FadeStageBrightness(0x1000, 4);
        }
        if (task->frame == 20) {
            FadeStageBrightness(0, 8);
        }
        if (!task->frame) {
            newTask = &effectTasks[StartEffectTask((int)DrawSewageWater)];
        }
        if (task->frame > 36 && task->frame < 44) {
            for (index = 0; index < 10; index++) {
                if (sewageWaveTargets & 1 << index) {
                    newTask = &effectTasks[StartEffectTask((int)DrawSewageWaveSplash)];
                    GetActorBonePosition(index, battleActorStates[index].centerPart, (PointWork *)((int)newTask + 4));
                    newTask->x += rand() % 600 - 300;
                    newTask->y += rand() % 600 - 300;
                    newTask->z += rand() % 600 - 300;
                    newTask->pictureIndex = 1;
                    newTask = &effectTasks[StartEffectTask((int)DrawSewageWaveSplash)];
                    GetActorBonePosition(index, battleActorStates[index].centerPart, (PointWork *)((int)newTask + 4));
                    newTask->x += rand() % 0x578 - 700;
                    newTask->y += rand() % 0x578 - 700;
                    newTask->z += rand() % 0x578 - 700;
                    newTask->pictureIndex = 0;
                }
            }
        }
        if (task->frame == 40) {
            for (index = 0; index < 10; index++) {
                if (sewageWaveTargets & 1 << index) {
                    ShowTargetHit(index);
                }
            }
        }
        task->frame++;
        if (task->frame == 60) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a splash of the wave of sewage at a target.
 * HOW: Picture 1 is the larger one and uses the third of the battle's effect sheets, picture 0
 *      one of its own. Ends after the last frame of the sprite.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00512A0F ff7 DrawSewageWaveSplash */
void DrawSewageWaveSplash(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->pictureIndex ? 0x2800 : 0x1800, 0);
    sewageSplashFrame = task->frame;
    sewageSplashAnimation = GetSecondOfSet(sewageSplashDrawings[task->pictureIndex], sewageWaveDrawings);
    if (task->pictureIndex != 1) {
        sewageSplashTexture = GetSpriteOfSet(0, sewageWaveDrawings);
    } else {
        sewageSplashTexture = GetBattleTexture(3, battleResources);
    }
    sewageWavePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&sewageSplashAnimation, battleOrderingTable + 112, 12, sewageWavePacketPointer);
    if (battlePaused) {
    } else if (sewageSplashAnimation) {
        task->frame++;
        if (task->frame == sewageSplashAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the water of the wave as a net of faces that moves over the ground.
 * HOW: The net is 16 columns wide and 20 rows long, each face 1000 wide. It moves on with the
 *      frame; its rows stay in step with the picture of the water, which is mirrored in every
 *      other half of 256 units. The corners get their height from the shape of the wave and lie
 *      200 over the ground. While the brightness is 128 the faces are solid with one picture,
 *      otherwise see-through with another. The water comes in for 4 frames, goes from frame 43
 *      on and ends at 50. A second, flat layer of water stands behind a test that is never
 *      true, so it is never drawn.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the packet pointer of the effect moves on. */
/* @implements 0x00512B24 ff7 DrawSewageWater */
void DrawSewageWater(void)
{
    DrawingList *texture;
    s16 travel;
    int oneNotUsed;
    int faceDepth;
    s16 myPalettePlace;
    int spare;
    PsxTexturedQuad *myPacket;
    s16 cornerD[2];
    s16 cornerDZNow;
    s16 column;
    s16 farLeft[2];
    s16 farLeftZ;
    s16 row;
    s16 nearRight[2];
    s16 curCornerBZ;
    s16 cornerA[2];
    s16 nearLeftZ;
    EffectTask *oneTask;
    s16 waterRow;
    s16 theTexturePage;
    int spareVar;

    oneTask = &effectTasks[currentEffectTask];
    travel = oneTask->frame * sewageWaveSpeed - 1000;
    theTexturePage = 0;
    myPalettePlace = 0x7808;
    myPacket = (PsxTexturedQuad *)GetPrimitiveBuffer();
    *(u8 *)((char *)myPacket + 7) |= 2;
    myPacket->tag = myPacket->tag & 0xffffff | 0x9000000;
    *(u8 *)((char *)myPacket + 7) = 44;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    for (row = 0xfffc; row < 16; row++) {
        for (column = 0; column < 16; column++) {
            waterRow = row - travel / 1000;
            cornerA[0] = (column - 8) * 1000;
            nearLeftZ = (travel + (waterRow - 8) * 1000) * sewageWaveDirection;
            nearRight[0] = (column - 8) * 1000 + 1000;
            curCornerBZ = (travel + (waterRow - 8) * 1000) * sewageWaveDirection;
            farLeft[0] = (column - 8) * 1000;
            farLeftZ = (travel + (waterRow - 8) * 1000 + 1000) * sewageWaveDirection;
            cornerD[0] = (column - 8) * 1000 + 1000;
            cornerDZNow = (travel + (waterRow - 8) * 1000 + 1000) * sewageWaveDirection;
            cornerA[1] = GetSewageWaveHeight(oneTask->frame * 160 - waterRow * 400, column) - 200;
            farLeft[1] = GetSewageWaveHeight(oneTask->frame * 160 - (waterRow + 1) * 400, column) - 200;
            nearRight[1] = GetSewageWaveHeight(oneTask->frame * 160 - waterRow * 400, column + 1) - 200;
            cornerD[1] = GetSewageWaveHeight(oneTask->frame * 160 - (waterRow + 1) * 400, column + 1) - 200;
            GteLoadVertices((ScratchCorners *)cornerA, (TracedPoint *)farLeft, (TracedPoint *)nearRight);
            GteTransformTriangle();
            GteLoadVertex3((ScratchCorners *)cornerD);
            GteTransformVertex3();
            GteStoreAverageDepth(&faceDepth);
            if (faceDepth > 0) {
                myPacket->tag = 0x9000000;
                myPacket->colour = sewageWaveBrightness * 0x10101 + (sewageWaveBrightness - 128 ? 0x2e000000 : 0x2c000000);
                myPacket->u0 = column * 64;
                myPacket->v0 = waterRow * 64;
                myPacket->u1 = (column + 1) * 64;
                myPacket->v1 = waterRow * 64;
                myPacket->u2 = column * 64;
                myPacket->v2 = (waterRow + 1) * 64;
                myPacket->u3 = (column + 1) * 64;
                myPacket->v3 = (waterRow + 1) * 64;
                if (!myPacket->u1) {
                    myPacket->u3 = 255;
                    myPacket->u1 = 255;
                }
                if (!myPacket->v2) {
                    myPacket->v3 = 255;
                    myPacket->v2 = 255;
                }
                if ((column & 7) >= 4) {
                    MirrorSewageTexturePair((u8 *)((int)myPacket + 12), (u8 *)((int)myPacket + 20));
                    MirrorSewageTexturePair((u8 *)((int)myPacket + 28), (u8 *)((int)myPacket + 36));
                }
                if ((waterRow & 7) >= 4) {
                    MirrorSewageTexturePair((u8 *)((int)myPacket + 13), (u8 *)((int)myPacket + 29));
                    MirrorSewageTexturePair((u8 *)((int)myPacket + 21), (u8 *)((int)myPacket + 37));
                }
                myPacket->texturePage = theTexturePage;
                myPacket->palette = myPalettePlace;
                if (sewageWaveBrightness != 128) {
                    texture = GetSpriteOfSet(2, sewageWaveDrawings);
                    if (texture) {
                        SetPrimitiveSprite(11, 1, (int)texture);
                    }
                } else {
                    texture = GetSpriteOfSet(3, sewageWaveDrawings);
                    if (texture) {
                        SetPrimitiveSprite(11, 4, (int)texture);
                    }
                }
                DrawPsxPrimitive((PsxPacket *)myPacket);
            }
        }
    }
    travel = oneTask->frame * 25;
    if (0) {
        for (row = 0xfffe; row < 16; row++) {
            for (column = 0; column < 16; column++) {
                cornerA[0] = (column - 8) * 1000;
                nearLeftZ = (travel + (row - 8) * 1000) * sewageWaveDirection;
                nearRight[0] = (column - 8) * 1000 + 1000;
                curCornerBZ = (travel + (row - 8) * 1000) * sewageWaveDirection;
                farLeft[0] = (column - 8) * 1000;
                farLeftZ = (travel + (row - 8) * 1000 + 1000) * sewageWaveDirection;
                cornerD[0] = (column - 8) * 1000 + 1000;
                cornerDZNow = (travel + (row - 8) * 1000 + 1000) * sewageWaveDirection;
                cornerD[1] = 0;
                farLeft[1] = cornerD[1];
                nearRight[1] = farLeft[1];
                cornerA[1] = nearRight[1];
                GteLoadVertices((ScratchCorners *)cornerA, (TracedPoint *)nearRight, (TracedPoint *)farLeft);
                GteTransformTriangle();
                GteLoadVertex3((ScratchCorners *)cornerD);
                GteTransformVertex3();
                GteStoreAverageDepth(&faceDepth);
                if (faceDepth > 0) {
                    myPacket->tag = 0x9000000;
                    myPacket->colour = sewageWaveBrightness * 0x10101 + (sewageWaveBrightness - 128 ? 0x2e000000 : 0x2c000000);
                    myPacket->u0 = column * 32;
                    myPacket->v0 = row * 32;
                    myPacket->u1 = (column + 1) * 32;
                    myPacket->v1 = row * 32;
                    myPacket->u2 = column * 32;
                    myPacket->v2 = (row + 1) * 32;
                    myPacket->u3 = (column + 1) * 32;
                    myPacket->v3 = (row + 1) * 32;
                    if (!myPacket->u1) {
                        myPacket->u3 = 255;
                        myPacket->u1 = 255;
                    }
                    if (!myPacket->v2) {
                        myPacket->v3 = 255;
                        myPacket->v2 = 255;
                    }
                    if ((column & 7) >= 4) {
                        MirrorSewageTexturePair((u8 *)((int)myPacket + 12), (u8 *)((int)myPacket + 20));
                        MirrorSewageTexturePair((u8 *)((int)myPacket + 28), (u8 *)((int)myPacket + 36));
                    }
                    if ((row & 7) >= 4) {
                        MirrorSewageTexturePair((u8 *)((int)myPacket + 13), (u8 *)((int)myPacket + 29));
                        MirrorSewageTexturePair((u8 *)((int)myPacket + 21), (u8 *)((int)myPacket + 37));
                    }
                    myPacket->texturePage = theTexturePage;
                    myPacket->palette = myPalettePlace;
                    DrawPsxPrimitive((PsxPacket *)myPacket);
                }
            }
        }
    }
    sewageWavePacketPointer = (PsxTexturedPacket *)myPacket;
    if (battlePaused) {
    } else {
        sewageWaveSpeed -= 3;
        if (oneTask->frame < 4) {
            sewageWaveBrightness += 32;
        }
        if (oneTask->frame > 42) {
            sewageWaveBrightness -= 16;
        }
        oneTask->frame++;
        if (oneTask->frame == 50) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Mirrors two texture places of a face of the water.
 * HOW: Each is taken from 256; 0 becomes 255 and, for the second one, 255 becomes 0.
 * Entry: the addresses of the two texture places.
 * Exit: nothing; both are changed. */
/* @implements 0x00513386 ff7 MirrorSewageTexturePair */
void MirrorSewageTexturePair(u8 *firstPlace, u8 *secondPlace)
{
    int unused;

    if (!*firstPlace) {
        *firstPlace = 255;
    } else {
        *firstPlace = 256 - *firstPlace;
    }
    if (*secondPlace == 255) {
        *secondPlace = 0;
    } else {
        *secondPlace = 256 - *secondPlace;
    }
}

/* WHAT IT DOES: Gives the height of the wave at a place of the net.
 * HOW: Along the way it is half a sine wave, 2500 high, and flat before and behind it. Across
 *      the way it is multiplied by a sine that starts a sixteenth of a turn in and is highest
 *      in the middle.
 * Entry: the angle along the way and the column.
 * Exit: the height, below 0 for up. */
/* @implements 0x005133DE ff7 GetSewageWaveHeight */
s16 GetSewageWaveHeight(s16 waveAngle, s16 column)
{
    s16 height;

    if (waveAngle < 0 || waveAngle > 0x800) {
        waveAngle = 0;
    }
    height = -sewageSines[waveAngle] * 0x9c4 >> 12;
    height = sewageSinesFromSixteenth[column * 96] * height >> 12;
    return height;
}

/* WHAT IT DOES: Starts the task and the sound of the wave of sewage that comes from behind the
 *      targets.
 * HOW: Fills the table of sines first. One task serves all targets. The direction along z is
 *      turned round when the targets stand further along z than the attacker.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0051343C ff7 StartSewageWaveFromBehind */
void StartSewageWaveFromBehind(int targetMask, int attacker)
{
    ShownEffectTask *task;
    s16 angle;

    sewageWaveTargets = targetMask;
    for (angle = 0; angle < 0x1000; angle++) {
        sewageSines[angle] = PsxSin(angle);
    }
    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunSewageWave)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)((int)task + 4));
    GetTargetsCentre(targetMask, (PointWork *)((int)task + 12));
    if (task->z < task->stepZ) {
        sewageWaveDirection *= -1;
    }
    PlayBattleSoundAtActor(306, attacker, 64);
}
