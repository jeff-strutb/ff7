#include "game.h"

/* WHAT IT DOES: Loads the pictures of the attacks Big Wave and Huge Tidal Wave.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for two sprites and two textures of the folder SPECIAL/TUNAMI with keep kind 0: two
 *      kinds of splashes and the water, solid and blended.
 * Entry: nothing.
 * Exit: the set of the attack is loaded. */
/* @implements 0x00541780 ff7 LoadBigWaveEffect */
void LoadBigWaveEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !bigWaveSet) {
        myDrawingCount = 4;
        drawings = bigWaveFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/TUNAMI", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&bigWaveSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the attacks Big Wave of the Bottomswell and Huge Tidal
 *      Wave of the Serpent.
 * HOW: Loads the set if needed, sets the direction, the brightness and the speed of the water
 *      to their first values and starts it.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00541810 ff7 StartBigWaveEffect */
void StartBigWaveEffect(int targets, int user)
{
    LoadBigWaveEffect();
    bigWaveDirection = 1;
    bigWaveBrightness = 0;
    bigWaveSpeed = 400;
    StartBigWaveTask(targets, user);
}

/* WHAT IT DOES: Prepares the table for the shape of the wave and starts the task that runs it.
 * HOW: Copies the sine of all 4096 angles into a table of its own. The water runs toward higher
 *      z, or the other way when the attacker stands at a higher z than the targets.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00541845 ff7 StartBigWaveTask */
void StartBigWaveTask(int targets, int user)
{
    ShownEffectTask *task;
    s16 angle;

    bigWaveTargets = targets;
    for (angle = 0; angle < 0x1000; angle++) {
        bigWaveSineTable[angle] = PsxSin(angle);
    }
    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunBigWave)];
    GetActorBonePosition(user, battleActorStates[user].attachPart9, (PointWork *)((int)task + 4));
    GetTargetsCentre(targets, (PointWork *)((int)task + 12));
    if (task->z > task->stepZ) {
        bigWaveDirection *= -1;
    }
    PlayBattleSoundAtActor(306, user, 64);
}

/* WHAT IT DOES: Runs the attack: darkens the stage, starts the water and shows the hits.
 * HOW: On the first frame the stage goes dark over 4 frames and the water starts; the light
 *      comes back from frame 20 on. From frame 37 to 43 two splashes a frame appear at each
 *      target, a large one close to it and a small one further around. On frame 40 all targets
 *      show their hit. Ends on frame 60. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054191F ff7 RunBigWave */
void RunBigWave(void)
{
    EffectTask *child;
    int notUsed[2];
    s16 i;
    EffectTask *wave;

    wave = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!wave->frame) {
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
            FadeStageBrightness(0x1000, 4);
        }
        if (wave->frame == 20) {
            FadeStageBrightness(0, 8);
        }
        if (!wave->frame) {
            child = &effectTasks[StartEffectTask((int)DrawBigWaveWater)];
        }
        if (wave->frame > 36 && wave->frame < 44) {
            for (i = 0; i < 10; i++) {
                if (bigWaveTargets & 1 << i) {
                    child = &effectTasks[StartEffectTask((int)DrawBigWaveSplash)];
                    GetActorBonePosition(i, battleActorStates[i].centerPart, (PointWork *)((int)child + 4));
                    child->x += rand() % 600 - 300;
                    child->y += rand() % 600 - 300;
                    child->z += rand() % 600 - 300;
                    child->pictureIndex = 1;
                    child = &effectTasks[StartEffectTask((int)DrawBigWaveSplash)];
                    GetActorBonePosition(i, battleActorStates[i].centerPart, (PointWork *)((int)child + 4));
                    child->x += rand() % 0x578 - 700;
                    child->y += rand() % 0x578 - 700;
                    child->z += rand() % 0x578 - 700;
                    child->pictureIndex = 0;
                }
            }
        }
        if (wave->frame == 40) {
            for (i = 0; i < 10; i++) {
                if (bigWaveTargets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        wave->frame++;
        if (wave->frame == 60) {
            wave->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one splash at a target.
 * HOW: A sprite that faces the camera. Kind 1 is 2.5 times its size and takes its texture from
 *      the third effect sheet of the battle; kind 0 is 1.5 times its size. It ends after its
 *      last picture. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00541C0A ff7 DrawBigWaveSplash */
void DrawBigWaveSplash(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->pictureIndex ? 0x2800 : 0x1800, 0);
    bigWaveSplashFrame = task->frame;
    if (task->pictureIndex == 1) {
        bigWaveSplashAnimation = GetSecondOfSet(1, bigWaveSet);
        bigWaveSplashTexture = GetBattleTexture(3, battleResources);
    } else {
        bigWaveSplashAnimation = GetSecondOfSet(0, bigWaveSet);
        bigWaveSplashTexture = GetSpriteOfSet(0, bigWaveSet);
    }
    bigWavePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&bigWaveSplashAnimation, battleOrderingTable + 112, 12, bigWavePacketPointer);
    if (battlePaused) {
    } else if (bigWaveSplashAnimation) {
        task->frame++;
        if (task->frame == bigWaveSplashAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the water that rolls over the battlefield.
 * HOW: A sheet of 20 rows and 16 columns of quads, 1000 units wide each, moves on with the way
 *      covered, which is the frame times the speed, less 1000; the rows are counted back by the
 *      way covered, so that the sheet stays in view. Each corner takes its height from the
 *      shape of the wave. The texture is mirrored in every second block of four quads, so that
 *      it joins without an edge. The sheet is solid at full brightness and blended otherwise:
 *      it gets brighter in the first 4 frames and darker after frame 42, and the task ends on
 *      frame 50. The speed falls by 3 a frame. A second, flat sheet stands behind an if (0);
 *      the compiler left it out. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00541D29 ff7 DrawBigWaveWater */
void DrawBigWaveWater(void)
{
    DrawingList *texture;
    s16 way;
    int notUsed;
    int averageDepth;
    s16 thePalette;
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
    way = oneTask->frame * bigWaveSpeed - 1000;
    theTexturePage = 0;
    thePalette = 0x7808;
    myPacket = (PsxTexturedQuad *)GetPrimitiveBuffer();
    *(u8 *)((char *)myPacket + 7) |= 2;
    myPacket->tag = myPacket->tag & 0xffffff | 0x9000000;
    *(u8 *)((char *)myPacket + 7) = 44;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    for (row = 0xfffc; row < 16; row++) {
        for (column = 0; column < 16; column++) {
            waterRow = row - way / 1000;
            cornerA[0] = (column - 8) * 1000;
            nearLeftZ = (way + (waterRow - 8) * 1000) * bigWaveDirection;
            nearRight[0] = (column - 8) * 1000 + 1000;
            curCornerBZ = (way + (waterRow - 8) * 1000) * bigWaveDirection;
            farLeft[0] = (column - 8) * 1000;
            farLeftZ = (way + (waterRow - 8) * 1000 + 1000) * bigWaveDirection;
            cornerD[0] = (column - 8) * 1000 + 1000;
            cornerDZNow = (way + (waterRow - 8) * 1000 + 1000) * bigWaveDirection;
            cornerA[1] = GetBigWaveHeight(oneTask->frame * 160 - waterRow * 400, column) - 200;
            farLeft[1] = GetBigWaveHeight(oneTask->frame * 160 - (waterRow + 1) * 400, column) - 200;
            nearRight[1] = GetBigWaveHeight(oneTask->frame * 160 - waterRow * 400, column + 1) - 200;
            cornerD[1] = GetBigWaveHeight(oneTask->frame * 160 - (waterRow + 1) * 400, column + 1) - 200;
            GteLoadVertices((ScratchCorners *)cornerA, (TracedPoint *)farLeft, (TracedPoint *)nearRight);
            GteTransformTriangle();
            GteLoadVertex3((ScratchCorners *)cornerD);
            GteTransformVertex3();
            GteStoreAverageDepth(&averageDepth);
            if (averageDepth > 0) {
                myPacket->tag = 0x9000000;
                myPacket->colour = bigWaveBrightness * 0x10101 + (bigWaveBrightness - 128 ? 0x2e000000 : 0x2c000000);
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
                    MirrorBigWaveTexture((u8 *)((int)myPacket + 12), (u8 *)((int)myPacket + 20));
                    MirrorBigWaveTexture((u8 *)((int)myPacket + 28), (u8 *)((int)myPacket + 36));
                }
                if ((waterRow & 7) >= 4) {
                    MirrorBigWaveTexture((u8 *)((int)myPacket + 13), (u8 *)((int)myPacket + 29));
                    MirrorBigWaveTexture((u8 *)((int)myPacket + 21), (u8 *)((int)myPacket + 37));
                }
                myPacket->texturePage = theTexturePage;
                myPacket->palette = thePalette;
                if (bigWaveBrightness == 128) {
                    texture = GetSpriteOfSet(2, bigWaveSet);
                    if (texture) {
                        SetPrimitiveSprite(11, 4, (int)texture);
                    }
                } else {
                    texture = GetSpriteOfSet(3, bigWaveSet);
                    if (texture) {
                        SetPrimitiveSprite(11, 1, (int)texture);
                    }
                }
                DrawPsxPrimitive((PsxPacket *)myPacket);
            }
        }
    }
    way = oneTask->frame * 25;
    if (0) {
        for (row = 0xfffe; row < 16; row++) {
            for (column = 0; column < 16; column++) {
                cornerA[0] = (column - 8) * 1000;
                nearLeftZ = (way + (row - 8) * 1000) * bigWaveDirection;
                nearRight[0] = (column - 8) * 1000 + 1000;
                curCornerBZ = (way + (row - 8) * 1000) * bigWaveDirection;
                farLeft[0] = (column - 8) * 1000;
                farLeftZ = (way + (row - 8) * 1000 + 1000) * bigWaveDirection;
                cornerD[0] = (column - 8) * 1000 + 1000;
                cornerDZNow = (way + (row - 8) * 1000 + 1000) * bigWaveDirection;
                cornerD[1] = 0;
                farLeft[1] = cornerD[1];
                nearRight[1] = farLeft[1];
                cornerA[1] = nearRight[1];
                GteLoadVertices((ScratchCorners *)cornerA, (TracedPoint *)nearRight, (TracedPoint *)farLeft);
                GteTransformTriangle();
                GteLoadVertex0((ScratchCorners *)cornerD);
                GteTransformVertex();
                GteStoreAverageDepth(&averageDepth);
                if (averageDepth > 0) {
                    myPacket->tag = 0x9000000;
                    myPacket->colour = bigWaveBrightness * 0x10101 + (bigWaveBrightness - 128 ? 0x2e000000 : 0x2c000000);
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
                        MirrorBigWaveTexture((u8 *)((int)myPacket + 12), (u8 *)((int)myPacket + 20));
                        MirrorBigWaveTexture((u8 *)((int)myPacket + 28), (u8 *)((int)myPacket + 36));
                    }
                    if ((row & 7) >= 4) {
                        MirrorBigWaveTexture((u8 *)((int)myPacket + 13), (u8 *)((int)myPacket + 29));
                        MirrorBigWaveTexture((u8 *)((int)myPacket + 21), (u8 *)((int)myPacket + 37));
                    }
                    myPacket->texturePage = theTexturePage;
                    myPacket->palette = thePalette;
                    DrawPsxPrimitive((PsxPacket *)myPacket);
                    myPacket++;
                }
            }
        }
    }
    bigWavePacketPointer = (PsxTexturedPacket *)myPacket;
    if (battlePaused) {
    } else {
        bigWaveSpeed -= 3;
        if (oneTask->frame < 4) {
            bigWaveBrightness += 32;
        }
        if (oneTask->frame > 42) {
            bigWaveBrightness -= 16;
        }
        oneTask->frame++;
        if (oneTask->frame == 50) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Mirrors the texture places of the two ends of an edge.
 * HOW: Each place becomes 256 less the place; as a byte cannot hold 256, 0 becomes 255 for the
 *      first one, and 255 becomes 0 for the second one.
 * Entry: the two places, as bytes.
 * Exit: both are changed. */
/* @implements 0x00542599 ff7 MirrorBigWaveTexture */
void MirrorBigWaveTexture(u8 *firstPlace, u8 *secondPlace)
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

/* WHAT IT DOES: Gives the height of the water at one corner of the sheet.
 * HOW: Outside half a turn the water is flat. Inside, the height is 2500 times the sine of the
 *      phase, and it is lower toward both sides of the sheet. Up is the negative direction.
 * Entry: the phase along the way of the wave and the column.
 * Exit: the height. */
/* @implements 0x005425F1 ff7 GetBigWaveHeight */
s16 GetBigWaveHeight(s16 phase, s16 column)
{
    s16 height;

    if (phase < 0 || phase > 0x800) {
        phase = 0;
    }
    height = -bigWaveSineTable[phase] * 0x9c4 >> 12;
    height = bigWaveSideTable[column * 96] * height >> 12;
    return height;
}
