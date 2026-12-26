#include "game.h"

/* WHAT IT DOES: Loads the sprites, the tunnel and the light for the spell Demi3 on several
 *      targets.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the electric sprite with its three pictures, the tunnel model and the picture of the
 *      lights from the folder of the spell with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the effect is loaded. */
/* @implements 0x005A7D40 ff7 LoadDemi3AllEffect */
void LoadDemi3AllEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !demi3AllSet) {
        myDrawingCount = 5;
        drawings = demi3AllFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("MAGIC/GRAV5", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&demi3AllSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Demi3 when it is cast on several targets.
 * HOW: Loads the set if needed and starts the effect.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005A7DD0 ff7 StartDemi3AllEffect */
void StartDemi3AllEffect(int targets, int user)
{
    LoadDemi3AllEffect();
    StartDemi3OnAllTargets(targets, user);
}

/* WHAT IT DOES: Starts one ball of gravity over the middle of all targets of Demi3.
 * HOW: Keeps the targets and a point 1000 over their middle. Starts the task that ends the
 *      effect, the main task and the sound.
 * Entry: the mask of the targets and the actor that casts the spell, which is not used.
 * Exit: nothing. */
/* @implements 0x005A7DEA ff7 StartDemi3OnAllTargets */
void StartDemi3OnAllTargets(int targets, int user)
{
    StartEffectTask((int)EndDemi3All);
    demi3AllPacketPointer = (PsxTexturedPacket *)GetPrimitiveBuffer();
    GetTargetsCentre(demi3AllTargets = targets, (PointWork *)&demi3AllCentreX);
    demi3AllCentreY += 0xfc18;
    StartEffectTask((int)RunDemi3All);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 147);
}

/* WHAT IT DOES: Leads the spell Demi3 on several targets.
 * HOW: On frame 0 the stage light goes to grey in 4 frames. Lights gather and the electric ball
 *      starts on frame 4, the tunnel on frame 10 and the waves on frame 54. On frame 69 the hit
 *      shows on every target and the task ends. It halts while the battle is paused.
 * Entry: none; reads the running effect task and the targets that are kept.
 * Exit: nothing. */
/* @implements 0x005A7E5E ff7 RunDemi3All */
void RunDemi3All(void)
{
    int curPart;
    int notUsed;
    int i;
    EffectTask *effect;
    int unused;

    effect = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!effect->frame) {
            FadeStageBrightness(0x800, 4);
            stageColourRed = 128;
            stageColourGreen = 128;
            stageColourBlue = 128;
        }
        if (effect->frame == 4) {
            StartEffectTask((int)StartDemi3AllLights);
        }
        if (effect->frame == 4) {
            curPart = StartEffectTask((int)DrawDemi3AllBall) * 32 + (int)&effectTasks[0].state;
            *(Block8 *)((char *)curPart + 4) = *(Block8 *)&demi3AllCentreX;
        }
        if (effect->frame == 10) {
            curPart = StartEffectTask((int)DrawDemi3AllTunnel) * 32 + (int)&effectTasks[0].state;
            *(Block8 *)((char *)curPart + 4) = *(Block8 *)&demi3AllCentreX;
        }
        if (effect->frame == 54) {
            StartEffectTask((int)StartDemi3AllWaves);
        }
        if (effect->frame == 69) {
            for (i = 0; i < 10; i++) {
                if (demi3AllTargets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        if (effect->frame == 69) {
            effect->state = 0xffff;
        }
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws the long tunnel that opens behind the ball of Demi3 on several targets.
 * HOW: The model lies along the line from the camera to the ball and turns about that line. It
 *      comes out of black in 15 frames, stays for 30 and fades in 10. It is made for several
 *      pieces one behind the other, but draws only one.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A7FD3 ff7 DrawDemi3AllTunnel */
void DrawDemi3AllTunnel(void)
{
    PsxTurnMatrix *spinMatrix;
    PsxTurnMatrix *matrix;
    PointWork *place;
    int thisI;
    EffectTask *tunnel;
    EffectScratchWork *work;
    int theAge;

    tunnel = &effectTasks[currentEffectTask];
    demi3AllTunnelModel = GetDrawingOfSet(3, demi3AllSet);
    place = (PointWork *)GetScratchpad(0);
    matrix = (PsxTurnMatrix *)((int)place + 8);
    spinMatrix = (PsxTurnMatrix *)((int)matrix + 30);
    work = (EffectScratchWork *)((int)spinMatrix + 30);
    theAge = tunnel->frame;
    if (theAge < 15) {
        demi3AllTunnelFade = theAge * -0x1000 / 15 + 0x1000;
    } else {
        theAge -= 15;
        if (theAge < 30) {
            demi3AllTunnelFade = 0;
        } else {
            theAge -= 30;
            if (theAge < 10) {
                demi3AllTunnelFade = (theAge << 12) / 10;
            } else {
                tunnel->state = 0xffff;
                return;
            }
        }
    }
    PsxApplyMatrixSV((PsxMatrix *)battleCameraMatrix, (EffectScratchVector *)((int)tunnel + 4), place);
    place->x += battleCameraTransX;
    place->y += battleCameraTransY;
    place->z += battleCameraTransZ;
    BuildDirectionMatrix((PsxMatrix *)place, (PsxMatrix *)matrix);
    work->x = 0x9c4;
    work->y = 0x9c4;
    work->z = 0x4000;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)work);
    demi3AllTunnelTurnX = 0x400;
    demi3AllTunnelTurnY = tunnel->frame * 24;
    PsxRotMatrix((EffectScratchVector *)&demi3AllTunnelTurnX, spinMatrix);
    PsxMulMatrix0((PsxMatrix *)matrix, (PsxMatrix *)spinMatrix, matrix);
    matrix->transX = place->x;
    matrix->transY = place->y;
    matrix->transZ = place->z;
    PsxSetRotMatrix(matrix);
    place->x = 0;
    place->y = 0;
    place->z = 0xfc18;
    PsxApplyRotMatrix((EffectScratchVector *)place, work);
    for (thisI = 0; thisI < 1; thisI++) {
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
        demi3AllPacketPointer = DrawEffectModel((ModelDrawRequest *)&demi3AllTunnelModel, battleOrderingTable + 112, 12, demi3AllPacketPointer);
        matrix->transX += work->x;
        matrix->transY += work->y;
        matrix->transZ += work->z;
    }
    if (!battlePaused) {
        tunnel->frame++;
    }
}

/* WHAT IT DOES: Starts the lights that gather in the ball of Demi3 on several targets, and then
 *      its three rings.
 * HOW: Two lights a frame for 15 frames, 3000 to 6000 from the middle at a random turn and
 *      tilt, that arrive after 10 frames. On frame 25 it starts three rings with different
 *      turns and ends. It halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A8271 ff7 StartDemi3AllLights */
void StartDemi3AllLights(void)
{
    MovingEffectTask *curPart;
    PsxMatrix *matrix;
    EffectScratchVector *anglesHere;
    int i;
    PointWork *place;
    EffectTask *effect;
    int age;

    effect = &effectTasks[currentEffectTask];
    place = (PointWork *)GetScratchpad(0);
    anglesHere = (EffectScratchVector *)((int)place + 8);
    matrix = (PsxMatrix *)((int)anglesHere + 8);
    if (battlePaused) {
    } else {
        age = effect->frame;
        if (age < 15) {
            for (i = 0; i < 2; i++) {
                curPart = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDemi3AllGatherLight)];
                place->x = rand() % 0xbb8 + 0xbb8;
                place->y = 0;
                place->z = 0;
                anglesHere->x = 0;
                anglesHere->y = rand() & 0xfff;
                anglesHere->z = rand() % 0xa00 - 256;
                PsxRotMatrixYXZ(anglesHere, matrix);
                PsxApplyMatrixSV(matrix, (EffectScratchVector *)place, place);
                curPart->x = demi3AllCentreX + place->x;
                curPart->y = demi3AllCentreY + place->y;
                curPart->z = demi3AllCentreZ + place->z;
                curPart->stepX = -place->x / 10;
                curPart->stepY = -place->y / 10;
                curPart->stepZ = -place->z / 10;
            }
        } else {
            age -= 15;
            if (age < 10) {
            } else {
                for (i = 0; i < 3; i++) {
                    curPart = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDemi3AllRing)];
                    *(Block8 *)((char *)curPart + 4) = *(Block8 *)&demi3AllCentreX;
                    curPart->stepX = i * 512 / 3;
                    curPart->stepY = 0;
                    curPart->stepZ = i * 0x800 / 3;
                }
                effect->state = 0xffff;
            }
        }
        effect->frame++;
    }
}

/* WHAT IT DOES: Moves and draws one light that flies into the ball of Demi3 on several targets.
 * HOW: It lights up in 5 frames and lives for 5 more. It stands still while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A84CB ff7 DrawDemi3AllGatherLight */
void DrawDemi3AllGatherLight(void)
{
    u8 colour[4];
    MovingEffectTask *effect;
    int age;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    age = effect->frame;
    if (age < 5) {
        colour[2] = age * 128 / 5;
        colour[1] = colour[2];
        colour[0] = colour[1];
    } else {
        age -= 5;
        if (age < 5) {
            colour[2] = 128;
            colour[1] = colour[2];
            colour[0] = colour[1];
        } else {
            effect->state = 0xffff;
            return;
        }
    }
    if (!battlePaused) {
        effect->frame++;
        effect->x += effect->stepX;
        effect->y += effect->stepY;
        effect->z += effect->stepZ;
    }
    DrawDemi3AllLight((EffectScratchVector *)((int)effect + 4), (Demi3LightColour *)colour, -14);
}

/* WHAT IT DOES: Draws a light of Demi3 on several targets at a place and with a colour.
 * HOW: A sprite that faces the camera, a little more than half its size.
 * Entry: the place, the colour, and how far it is moved away from the camera; below 0 is
 *        nearer.
 * Exit: nothing. */
/* @implements 0x005A85B3 ff7 DrawDemi3AllLight */
void DrawDemi3AllLight(EffectScratchVector *place, Demi3LightColour *colour, int push)
{
    demi3AllLightTexture = GetSpriteOfSet(4, demi3AllSet);
    PlaceScaledBillboard(place, 0x900, push);
    demi3AllLightRed = colour->red;
    demi3AllLightGreen = colour->green;
    demi3AllLightBlue = colour->blue;
    demi3AllPacketPointer = DrawEffectSprite((SpriteRectRequest *)demi3AllLightRequest, battleOrderingTable + 112, 12, demi3AllPacketPointer);
}

/* WHAT IT DOES: Draws a ring of 12 lights round the ball of Demi3 on several targets, which
 *      bursts at its end.
 * HOW: The ring grows to a radius of 1000 in 5 frames and turns for 20 more. Then each light
 *      goes on as a light of its own that flies outwards at a random speed, and the ring ends.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A8628 ff7 DrawDemi3AllRing */
void DrawDemi3AllRing(void)
{
    int radius;
    MovingEffectTask *burst;
    PsxMatrix *matrix;
    int i;
    PointWork *place;
    MovingEffectTask *effect;
    int age;
    int speed;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    place = (PointWork *)GetScratchpad(0);
    matrix = (PsxMatrix *)((int)place + 8);
    age = effect->frame;
    if (age < 5) {
        radius = age * 1000 / 5;
    } else {
        age -= 5;
        if (age < 20) {
            radius = 1000;
        } else {
            PsxRotMatrixYXZ((EffectScratchVector *)((int)effect + 12), matrix);
            for (i = 0; i < 12; i++) {
                burst = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDemi3AllBurstLight)];
                place->x = PsxSin((i << 12) / 12) * 1000 >> 12;
                place->y = 0;
                place->z = PsxCos((i << 12) / 12) * 1000 >> 12;
                PsxApplyMatrixSV(matrix, (EffectScratchVector *)place, place);
                burst->x = place->x + effect->x;
                burst->y = place->y + effect->y;
                burst->z = place->z + effect->z;
                speed = rand() % 0x700 + 0x500;
                burst->stepX = place->x * speed >> 12;
                burst->stepY = place->y * speed >> 12;
                burst->stepZ = place->z * speed >> 12;
            }
            effect->state = 0xffff;
            return;
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)effect + 12), matrix);
    for (i = 0; i < 12; i++) {
        place->x = radius * PsxSin((i << 12) / 12) >> 12;
        place->y = 0;
        place->z = radius * PsxCos((i << 12) / 12) >> 12;
        PsxApplyMatrixSV(matrix, (EffectScratchVector *)place, place);
        place->x += effect->x;
        place->y += effect->y;
        place->z += effect->z;
        DrawDemi3AllLight((EffectScratchVector *)place, (Demi3LightColour *)demi3AllRingColour, demi3AllBallPush - 14);
    }
    if (!battlePaused) {
        effect->frame++;
        effect->stepX += 8;
        effect->stepY += 128;
        effect->stepZ += 32;
    }
}

/* WHAT IT DOES: Moves and draws one light that is thrown out of a ring of Demi3 on several
 *      targets.
 * HOW: It is bright for 10 frames and fades in 5. It stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A8946 ff7 DrawDemi3AllBurstLight */
void DrawDemi3AllBurstLight(void)
{
    u8 colour[4];
    MovingEffectTask *effect;
    int age;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    age = effect->frame;
    if (age < 10) {
        colour[2] = 128;
        colour[1] = colour[2];
        colour[0] = colour[1];
    } else {
        age -= 10;
        if (age < 5) {
            colour[2] = age * -128 / 5 + 128;
            colour[1] = colour[2];
            colour[0] = colour[1];
        } else {
            effect->state = 0xffff;
            return;
        }
    }
    if (!battlePaused) {
        effect->frame++;
        effect->x += effect->stepX;
        effect->y += effect->stepY;
        effect->z += effect->stepZ;
    }
    DrawDemi3AllLight((EffectScratchVector *)((int)effect + 4), (Demi3LightColour *)colour, -14);
}

/* WHAT IT DOES: Draws the ball of Demi3 on several targets: a dark sphere with the electric
 *      sprite round it.
 * HOW: It grows to three times its size in 15 frames, stays for 35 and shrinks in 15. The
 *      sprite is drawn twice: once turned half round and 5 frames ahead. The bigger the ball,
 *      the nearer to the camera it stands, and the rings use the same shift.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A8A33 ff7 DrawDemi3AllBall */
void DrawDemi3AllBall(void)
{
    EffectScratchWork *spriteMatrix;
    EffectTask *ball;
    int age;
    int size;
    PsxTurnMatrix *ballMatrix;

    ball = &effectTasks[currentEffectTask];
    demi3AllElectricAnimation = GetSecondOfSet(0, demi3AllSet);
    demi3AllElectricTexture = GetSpriteOfSet(0, demi3AllSet);
    if (demi3AllElectricAnimation) {
        demi3AllElectricAnimation->cornerStore = (PictureCorner *)GetSpriteOfSet(0, demi3AllSet);
        *(int *)((char *)demi3AllElectricAnimation + 36) = (int)GetSpriteOfSet(1, demi3AllSet);
        *(int *)((char *)demi3AllElectricAnimation + 40) = (int)GetSpriteOfSet(2, demi3AllSet);
    }
    spriteMatrix = (EffectScratchWork *)GetScratchpad(0);
    age = ball->frame;
    if (age < 15) {
        size = age * 0x3000 / 15;
    } else {
        age -= 15;
        if (age < 35) {
            size = 0x3000;
        } else {
            age -= 35;
            if (age < 15) {
                size = age * -0x3000 / 15 + 0x3000;
            } else {
                ball->state = 0xffff;
                return;
            }
        }
    }
    demi3AllBallPush = size * -500 >> 12;
    ballMatrix = PlaceScaledBillboard((EffectScratchVector *)((int)ball + 4), size, demi3AllBallPush);
    *(Block30 *)spriteMatrix = *(Block30 *)ballMatrix;
    PsxScaleMatrix((PsxMatrix *)spriteMatrix, (ScaleWork *)demi3AllSpriteScale);
    PsxSetRotMatrix((PsxTurnMatrix *)spriteMatrix);
    if (demi3AllElectricAnimation) {
        demi3AllElectricFrame = ball->frame % demi3AllElectricAnimation->kind->frameCount;
    } else {
        demi3AllElectricFrame = 0;
    }
    demi3AllPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&demi3AllElectricAnimation, battleOrderingTable + 108, 12, demi3AllPacketPointer);
    *(Block30 *)spriteMatrix = *(Block30 *)ballMatrix;
    PsxScaleMatrix((PsxMatrix *)spriteMatrix, (ScaleWork *)demi3AllTurnedScale);
    PsxSetRotMatrix((PsxTurnMatrix *)spriteMatrix);
    if (demi3AllElectricAnimation) {
        demi3AllElectricFrame = (ball->frame + 5) % demi3AllElectricAnimation->kind->frameCount;
    } else {
        demi3AllElectricFrame = 0;
    }
    demi3AllPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&demi3AllElectricAnimation, battleOrderingTable + 108, 12, demi3AllPacketPointer);
    PsxSetRotMatrix(ballMatrix);
    UpdateGteMatrices();
    demi3AllPacketPointer = (PsxTexturedPacket *)DrawDemi3AllModel((Demi3ModelRequest *)demi3AllSphereRequest, battleOrderingTable + 112, 12, (int)demi3AllPacketPointer);
    if (!battlePaused) {
        ball->frame++;
    }
}

/* WHAT IT DOES: Draws a model of Demi3 on several targets, face by face.
 * HOW: The faces stand after the points in four lists, each with its count: textured with three
 *      corners, textured with four, shaded with three and shaded with four. The corners of the
 *      next face are read before the present one is drawn. Faces behind the eye or turned away
 *      are left out. Shaded faces fade to the far colour and then add to the picture. The list
 *      of textured faces with four corners is drawn with a packet pointer that is never set;
 *      neither of the two models has such faces.
 * Entry: the drawing request, the depth table, the depth shift and the next packet; the last
 *        three are not used.
 * Exit: the next free packet. */
/* @implements 0x005A8CD8 ff7 DrawDemi3AllModel */
PsxShadedQuad *DrawDemi3AllModel(Demi3ModelRequest *request, int orderingTable, int depthShift, int packet)
{
    int theDepth;
    PsxTexturedPacket *texturedQuad;
    int notUsed;
    PsxTexturedPacket *texturedTriangle;
    int i;
    Demi3ModelFace *thisFace;
    PsxShadedQuad *myShadedQuad;
    int gteFlags;
    int ownFacing;
    PsxShadedQuad *shadedTriangle;
    int spare;
    int count;
    TracedPoint *thisCorner2;
    int vertices;
    s16 myTexturePage;
    TracedPoint *corner1Used;
    int unused;
    ScratchCorners *corner0;

    vertices = (int)request->model + 4;
    thisFace = (Demi3ModelFace *)(vertices + *request->model);
    texturedTriangle = (PsxTexturedPacket *)GetPrimitiveBuffer();
    count = thisFace->corner0;
    *(int *)&thisFace += 2;
    myTexturePage = thisFace->corner0 & 0x1f | request->texturePage;
    *(int *)&thisFace += 2;
    corner0 = (ScratchCorners *)(vertices + thisFace->corner0);
    corner1Used = (TracedPoint *)(vertices + thisFace->corner1);
    thisCorner2 = (TracedPoint *)(vertices + thisFace->corner2);
    for (i = 0; i < count; i++) {
        GteLoadVertices(corner0, corner1Used, thisCorner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)(vertices + *(s16 *)((char *)thisFace + 16));
        corner1Used = (TracedPoint *)(vertices + *(s16 *)((char *)thisFace + 18));
        thisCorner2 = (TracedPoint *)(vertices + thisFace->nextCornerA);
        GteStoreFlag(&gteFlags);
        if (!(gteFlags & 0x60000)) {
            GteStoreFacing(&ownFacing);
            if (ownFacing > 0) {
                texturedTriangle->tag = 0x7000000;
                GteStoreAverageDepth(&theDepth);
                texturedTriangle->uv0 = thisFace->uvOrColour0;
                texturedTriangle->uv1 = thisFace->uvOrColour1;
                texturedTriangle->uv2 = *(s16 *)((char *)thisFace + 14);
                texturedTriangle->texturePage = myTexturePage;
                texturedTriangle->colour = 0x24808080;
                DrawPsxPrimitive((PsxPacket *)texturedTriangle);
            }
        }
        *(int *)&thisFace += 16;
    }
    count = thisFace->corner0;
    *(int *)&thisFace += 4;
    texturedTriangle = (PsxTexturedPacket *)GetPrimitiveBuffer();
    corner0 = (ScratchCorners *)(vertices + thisFace->corner0);
    corner1Used = (TracedPoint *)(vertices + thisFace->corner1);
    thisCorner2 = (TracedPoint *)(vertices + thisFace->corner2);
    for (i = 0; i < count; i++) {
        GteLoadVertices(corner0, corner1Used, thisCorner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)(vertices + thisFace->nextCornerA);
        corner1Used = (TracedPoint *)(vertices + thisFace->nextCornerB);
        thisCorner2 = (TracedPoint *)(vertices + thisFace->nextCornerC);
        GteStoreFlag(&gteFlags);
        if (!(gteFlags & 0x60000)) {
            GteStoreFacing(&ownFacing);
            if (ownFacing >= 0) {
                GteLoadVertex3((ScratchCorners *)(vertices + thisFace->corner3));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                texturedQuad->tag = 0x9000000;
                texturedQuad->uv0 = thisFace->uvOrColour0;
                texturedQuad->uv1 = thisFace->uvOrColour1;
                texturedQuad->uv2 = *(s16 *)((char *)thisFace + 14);
                texturedQuad->uv3 = thisFace->uv3OrColour2;
                texturedQuad->texturePage = myTexturePage;
                texturedQuad->colour = 0x2c808080;
                DrawPsxPrimitive((PsxPacket *)texturedQuad);
            }
        }
        *(int *)&thisFace += 20;
    }
    count = thisFace->corner0;
    *(int *)&thisFace += 4;
    shadedTriangle = GetPrimitiveBuffer();
    corner0 = (ScratchCorners *)(vertices + thisFace->corner0);
    corner1Used = (TracedPoint *)(vertices + thisFace->corner1);
    thisCorner2 = (TracedPoint *)(vertices + thisFace->corner2);
    for (i = 0; i < count; i++) {
        GteLoadVertices(corner0, corner1Used, thisCorner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)(vertices + thisFace->nextCornerA);
        corner1Used = (TracedPoint *)(vertices + thisFace->nextCornerB);
        thisCorner2 = (TracedPoint *)(vertices + thisFace->nextCornerC);
        GteStoreFlag(&gteFlags);
        if (!(gteFlags & 0x60000)) {
            GteStoreFacing(&ownFacing);
            if (ownFacing >= 0) {
                GteStoreAverageDepth(&theDepth);
                shadedTriangle->tag = 0x6000000;
                if (request->fade > 0) {
                    PsxDpqColour3((ColourBytes *)((int)thisFace + 8), (ColourBytes *)((int)thisFace + 12), (ColourBytes *)((int)thisFace + 16), request->fade, (ColourBytes *)((int)shadedTriangle + 4), (ColourBytes *)((int)shadedTriangle + 12), (ColourBytes *)((int)shadedTriangle + 20));
                    *(u8 *)((char *)shadedTriangle + 7) = 50;
                } else {
                    shadedTriangle->colour0 = thisFace->uvOrColour0 | 0x2000000;
                    shadedTriangle->colour1 = thisFace->uvOrColour1;
                    shadedTriangle->colour2 = thisFace->uv3OrColour2;
                }
                DrawPsxPrimitive((PsxPacket *)shadedTriangle);
            }
        }
        *(int *)&thisFace += 20;
    }
    count = thisFace->corner0;
    *(int *)&thisFace += 4;
    myShadedQuad = GetPrimitiveBuffer();
    corner0 = (ScratchCorners *)(vertices + thisFace->corner0);
    corner1Used = (TracedPoint *)(vertices + thisFace->corner1);
    thisCorner2 = (TracedPoint *)(vertices + thisFace->corner2);
    for (i = 0; i < count; i++) {
        GteLoadVertices(corner0, corner1Used, thisCorner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)(vertices + thisFace->nextCornerC);
        corner1Used = (TracedPoint *)(vertices + thisFace->nextCornerD);
        thisCorner2 = (TracedPoint *)(vertices + thisFace->nextCornerE);
        GteStoreFlag(&gteFlags);
        if (!(gteFlags & 0x60000)) {
            GteStoreFacing(&ownFacing);
            if (ownFacing >= 0) {
                GteLoadVertex3((ScratchCorners *)(vertices + thisFace->corner3));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                myShadedQuad->tag = 0x8000000;
                if (request->fade > 0) {
                    PsxDpqColour3((ColourBytes *)((int)thisFace + 8), (ColourBytes *)((int)thisFace + 12), (ColourBytes *)((int)thisFace + 16), request->fade, (ColourBytes *)((int)myShadedQuad + 4), (ColourBytes *)((int)myShadedQuad + 12), (ColourBytes *)((int)myShadedQuad + 20));
                    PsxDpqColour((ColourBytes *)((int)thisFace + 20), request->fade, (ColourBytes *)((int)myShadedQuad + 28));
                    *(u8 *)((char *)myShadedQuad + 7) = 58;
                } else {
                    myShadedQuad->colour0 = thisFace->uvOrColour0 | 0x2000000;
                    myShadedQuad->colour1 = thisFace->uvOrColour1;
                    myShadedQuad->colour2 = thisFace->uv3OrColour2;
                    myShadedQuad->colour3 = *(int *)((char *)thisFace + 20);
                }
                DrawPsxPrimitive((PsxPacket *)myShadedQuad);
            }
        }
        *(int *)&thisFace += 24;
    }
    return myShadedQuad;
}

/* WHAT IT DOES: Starts four waves that burst from the ball of Demi3 on several targets.
 * HOW: One every 4 frames for 16 frames, each with a random tilt of up to an eighth of a
 *      circle. It halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A9319 ff7 StartDemi3AllWaves */
void StartDemi3AllWaves(void)
{
    MovingEffectTask *theWave;
    EffectTask *effect;
    int unused;

    effect = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!(effect->frame % 4)) {
            theWave = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDemi3AllWave)];
            *(Block8 *)((char *)theWave + 4) = *(Block8 *)&demi3AllCentreX;
            theWave->stepX = (rand() & 0x3ff) - 512;
            theWave->stepY = 0;
            theWave->stepZ = (rand() & 0x3ff) - 512;
        }
        effect->frame++;
        if (effect->frame >= 16) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one wave of Demi3 on several targets that flies apart.
 * HOW: It grows to six times its size in 16 frames and fades to black in the last 15.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A93E7 ff7 DrawDemi3AllWave */
void DrawDemi3AllWave(void)
{
    PsxTurnMatrix *matrix;
    EffectTask *effect;
    ScaleWork *myScale;
    int age;
    int unused;

    effect = &effectTasks[currentEffectTask];
    matrix = (PsxTurnMatrix *)GetScratchpad(0);
    myScale = (ScaleWork *)((int)matrix + 30);
    age = effect->frame;
    if (age < 1) {
        demi3AllWaveFade = 0;
    } else {
        age--;
        if (age < 15) {
            demi3AllWaveFade = (age << 12) / 15;
        } else {
            effect->state = 0xffff;
            return;
        }
    }
    myScale->scaleZ = effect->frame * 0x6000 / 16;
    myScale->scaleY = myScale->scaleZ;
    myScale->scaleX = myScale->scaleY;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)effect + 12), (PsxMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, myScale);
    matrix->transX = effect->x;
    matrix->transY = effect->y;
    matrix->transZ = effect->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    UpdateGteMatrices();
    PsxSetFarColour(0, 0, 0);
    demi3AllPacketPointer = (PsxTexturedPacket *)DrawDemi3AllModel((Demi3ModelRequest *)demi3AllWaveRequest, battleOrderingTable + 112, 12, (int)demi3AllPacketPointer);
    if (!battlePaused) {
        effect->frame++;
    }
}

/* WHAT IT DOES: Gives the stage its light back when Demi3 on several targets is over.
 * HOW: Waits until no other effect task runs, lets the light come back in 4 frames and ends.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A9565 ff7 EndDemi3All */
void EndDemi3All(void)
{
    s16 *taskState;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    if (effectTaskCount <= 1) {
        FadeStageBrightness(0, 4);
        *taskState = 0xffff;
    }
}
