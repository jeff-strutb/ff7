#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of Beast Flare into the battle's drawings, unless
 *      they are there already.
 * HOW: Fills a load request with the attack's own folder and hands it over with the table of
 *      file names and the place that keeps the finished set. Does nothing while the battle has
 *      no resources.
 * Entry: none; reads the battle's resources.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x004AAAC0 ff7 LoadBeastFlareDrawings */
void LoadBeastFlareDrawings(void)
{
    int setSize;
    int pathText[50];
    int owner;
    int requestRoom[3];
    TextureSetOptions *request;
    void *fileTable;

    if (battleResources && !beastFlareDrawings) {
        setSize = 2;
        fileTable = beastFlareFiles;
        owner = battleResources->drawingPool;
        request = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(request);
        request->keepKind = 0;
        request->folder = MakeBattleDataPath("limit2/beast", pathText);
        LoadDrawingSet((void *)setSize, fileTable, request, (int *)&beastFlareDrawings, (void *)owner);
    }
}

/* WHAT IT DOES: Starts the effect of Beast Flare, the attack in which four balls of fire fly
 *      from the beast to the targets.
 * HOW: Loads the drawings, then starts the tasks.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: 0. */
/* @implements 0x004AAB50 ff7 StartBeastFlare */
int StartBeastFlare(int targetMask, int actor)
{
    LoadBeastFlareDrawings();
    StartBeastFlareTasks(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts the two tasks that Beast Flare needs and notes who attacks whom.
 * HOW: One task changes the packet buffer of the effects each frame, the other sets the attack
 *      up. The number of balls and the note that the burst was heard go back to 0.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x004AAB6C ff7 StartBeastFlareTasks */
void StartBeastFlareTasks(int targetMask, int actor)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)SetUpBeastFlare);
    beastFlareTargets = targetMask;
    beastFlareActor = actor;
    beastFlareBallCount = 0;
    beastFlareBurstHeard = 0;
}

/* WHAT IT DOES: Task that sets Beast Flare up in one frame and starts the task that runs it.
 * HOW: Ends itself, notes the place of the attacker, and puts the next task over the middle of
 *      the targets, 896 above the ground, with a circle of 1792 and a height range of 448 for
 *      the balls.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004AABC1 ff7 SetUpBeastFlare */
void SetUpBeastFlare(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    GetActorBonePosition(beastFlareActor, battleActorStates[beastFlareActor].centerPart, (PointWork *)&beastFlareStartX);
    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunBeastFlare)];
    GetTargetsCentre(beastFlareTargets, (PointWork *)((int)task + 4));
    task->y = 0xfc80;
    task->valueD = 0x700;
    task->stepD = 448;
}

/* WHAT IT DOES: Task that runs Beast Flare from the darkening of the stage to its end.
 * HOW: On frame 25 it starts four balls from a body part of the attacker. Each one gets a point
 *      on a circle round the targets, about an eighth to a quarter of a turn from the one
 *      before it, with a chance height, and a sixth of the way there as its speed (twice that
 *      sideways, as the speed drops). The stage goes dark from frame 8 to 16 and light again
 *      from frame 66. The targets show the hit on frame 62; the task ends at 74.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004AAC58 ff7 RunBeastFlare */
void RunBeastFlare(void)
{
    int ringMatrix[8];
    ShownEffectTask *task;
    MovingEffectTask *ball;
    int direction[2];
    int myDirectionZ;
    int spare;
    int share;
    int angle;
    int thisIndex;
    s16 goal[2];
    s16 goalDepthCur;
    s16 angles[2];
    s16 oneTurnZ;
    s16 darkness;

    if (battlePaused) {
    } else {
        task = (ShownEffectTask *)&effectTasks[currentEffectTask];
        if (task->frame == 25) {
            GetActorBonePosition(beastFlareActor, battleActorStates[beastFlareActor].attachPart10, (PointWork *)&beastFlareStartX);
            angle = rand() % 0x1000;
            oneTurnZ = 0;
            angles[0] = oneTurnZ;
            for (thisIndex = 0; thisIndex < 4; thisIndex++) {
                angle = angle + rand() % 512 + 512;
                angles[1] = angle;
                PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)ringMatrix);
                PsxApplyMatrixLV((PsxMatrix *)ringMatrix, (EffectScratchWork *)beastFlareForward, (EffectScratchWork *)direction);
                share = task->valueD + rand() % (task->valueD >> 1);
                goal[0] = task->x + (share * direction[0] >> 12);
                goal[1] = task->y + rand() % task->stepD - (task->stepD >> 1);
                goalDepthCur = task->z + (share * myDirectionZ >> 12);
                ball = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateBeastFlareBall)];
                *(Block8 *)((char *)ball + 4) = *(Block8 *)&beastFlareStartX;
                ball->valueA = rand() % 2 * 0x800;
                ball->stepX = (goal[0] - beastFlareStartX) / 6 * 2;
                ball->stepY = (goal[1] - beastFlareStartY) / 6;
                ball->stepZ = (goalDepthCur - beastFlareStartZ) / 6 * 2;
                ball->valueB = rand() % 7 + thisIndex;
                ball->valueC = rand() % 0x1000;
                ball->stepC = rand() % 320 + 256;
                ball->valueD = 0x1a00;
                share = rand() % 0x500 + 0xd00;
                ball->valueD = (ball->valueD * share >> 12) / 20;
                ball->stepD = ball->valueD * 6;
                ball->target = 0;
                ball->otherActor = beastFlareBallCount;
                beastFlareLeans[beastFlareBallCount].leanX = rand() % 0x1000;
                beastFlareLeans[beastFlareBallCount].leanZ = rand() % 0x1000;
                beastFlareBallCount++;
            }
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&beastFlareStartX), 333);
        }
        if (task->frame < 8) {
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
            darkness = 0;
        } else if (task->frame < 16) {
            darkness = (task->frame - 8) * 384;
        } else if (task->frame < 66) {
            darkness = 0xc00;
        } else {
            darkness = 0xc00 - (task->frame - 66) * 384;
        }
        if (task->frame == 62) {
            for (thisIndex = 0; thisIndex < 10; thisIndex++) {
                if (beastFlareTargets & 1 << thisIndex) {
                    ShowTargetHit(thisIndex);
                }
            }
        }
        if (task->frame >= 74) {
            darkness = 0;
            task->state = 0xffff;
        }
        stageFadeLevel = darkness;
        task->frame++;
    }
}

/* WHAT IT DOES: Task of one ball of fire of Beast Flare: it flies out, floats, then bursts.
 * HOW: After its delay it flies for 6 frames while its speed drops, bobs up and down until
 *      frame 20, then grows fast and fades, first to red and from frame 26 to black. The ball
 *      is one model drawn twice: at full size, and at two thirds of it with half the turn the
 *      other way and darker colours. The first ball that bursts plays the sound for all of
 *      them. The task ends at frame 42.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004AB080 ff7 UpdateBeastFlareBall */
void UpdateBeastFlareBall(void)
{
    int theOuterMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    MovingEffectTask *ball;
    int thisUnused;
    ModelDrawWork *work;
    int unused;
    int oneSwing;
    int innerTurn[4];
    int theInnerShift[2];
    int innerDepth[2];
    s16 turn[2];
    s16 turnZNow;
    int tiltMatrix[8];
    int theScaleX;
    int sizeYWord;
    int scaleZ;
    int unusedKept;

    ball = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (ball->target < ball->valueB) {
        if (!battlePaused) {
            ball->target++;
        }
    } else {
        turn[0] = 0;
        turn[1] = ball->valueC;
        turnZNow = 0;
        PsxRotMatrix((EffectScratchVector *)turn, (PsxTurnMatrix *)theOuterMatrix);
        *(int *)((char *)shiftXY + 2) = ball->x;
        *(int *)((char *)shiftXY + 6) = ball->y;
        *(int *)((char *)shiftDepth + 2) = ball->z;
        turn[0] = 0;
        turn[1] = -(ball->valueC >> 1) - 0x400;
        turnZNow = 0;
        PsxRotMatrix((EffectScratchVector *)turn, (PsxTurnMatrix *)innerTurn);
        *(int *)((char *)theInnerShift + 2) = ball->x;
        *(int *)((char *)theInnerShift + 6) = ball->y;
        *(int *)((char *)innerDepth + 2) = ball->z;
        turn[0] = beastFlareLeans[ball->otherActor].leanX;
        turn[1] = 0;
        turnZNow = beastFlareLeans[ball->otherActor].leanZ;
        PsxRotMatrix((EffectScratchVector *)turn, (PsxTurnMatrix *)tiltMatrix);
        PsxMulMatrix2((PsxMatrix *)tiltMatrix, (PsxMatrixNode *)theOuterMatrix);
        PsxMulMatrix2((PsxMatrix *)tiltMatrix, (PsxMatrixNode *)innerTurn);
        scaleZ = ball->valueD;
        sizeYWord = scaleZ;
        theScaleX = sizeYWord;
        PsxScaleMatrix((PsxMatrix *)theOuterMatrix, (ScaleWork *)&theScaleX);
        scaleZ = ball->valueD / 3 * 2;
        sizeYWord = scaleZ;
        theScaleX = sizeYWord;
        PsxScaleMatrix((PsxMatrix *)innerTurn, (ScaleWork *)&theScaleX);
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)theOuterMatrix, (PsxMatrixNode *)theOuterMatrix);
        PsxSetRotMatrix((PsxTurnMatrix *)theOuterMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)theOuterMatrix);
        UpdateGteMatrices();
        work = (ModelDrawWork *)GetScratchpad(0);
        work->model = (int *)beastFlareModel;
        work->orderingTable = battleOrderingTable + 112;
        work->depthShift = 12;
        work->packet = (int)GetPrimitiveBuffer();
        if (ball->frame >= 20) {
            work->baseBlue = 128;
            work->baseGreen = 128;
            work->baseRed = 128;
            work->farRed = 192;
            work->farBlue = 64;
            work->farGreen = 64;
            work->firstBlend = (ball->frame - 20) * 186;
            if (ball->frame >= 26) {
                work->secondBlend = (ball->frame - 26) * 256;
            } else {
                work->secondBlend = 0;
            }
        } else {
            work->baseBlue = 128;
            work->baseGreen = 128;
            work->baseRed = 128;
            work->secondBlend = 0;
            work->firstBlend = 0;
        }
        SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(0, beastFlareDrawings));
        effectPacketPointer = DrawBeastFlareModel(work);
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)innerTurn, (PsxMatrixNode *)innerTurn);
        PsxSetRotMatrix((PsxTurnMatrix *)innerTurn);
        PsxSetTransMatrix((PsxMatrixNode *)innerTurn);
        UpdateGteMatrices();
        if (ball->frame >= 20) {
            work->baseBlue = 96;
            work->baseGreen = 96;
            work->baseRed = 96;
            work->farRed = 80;
            work->farBlue = 40;
            work->farGreen = 40;
        }
        effectPacketPointer = DrawBeastFlareModel(work);
        if (ball->frame >= 42) {
            ball->state = 0xffff;
        }
        if (battlePaused) {
        } else {
            ball->valueC += ball->stepC;
            if (ball->frame < 6) {
                ball->x += ball->stepX;
                ball->y += ball->stepY;
                ball->z += ball->stepZ;
                ball->stepX -= ball->stepX >> 2;
                ball->stepZ -= ball->stepZ >> 2;
            } else if (ball->frame < 20) {
                oneSwing = PsxSin(ball->valueA);
                ball->valueA += rand() % 44 + 150;
                ball->y += oneSwing * 80 >> 12;
            } else {
                ball->stepC -= ball->stepC >> 3;
                ball->valueD += ball->stepD;
                ball->stepD -= ball->stepD / 5;
                if (ball->stepD < 0) {
                    ball->stepD = 0;
                }
            }
            if (ball->frame == 20 && !beastFlareBurstHeard) {
                PlayEffectSound(32, GetTargetsSoundPan(beastFlareTargets), 373);
                beastFlareBurstHeard = 1;
            }
            ball->frame++;
        }
    }
}

/* WHAT IT DOES: Draws the model of a ball of fire of Beast Flare.
 * HOW: The faces stand after the points; the length word at the start of the model tells where.
 *      The upper half of the first face word is the texture page.
 * Entry: the work area with the model, the colours and the fades.
 * Exit: the next free packet. */
/* @implements 0x004AB5F8 ff7 DrawBeastFlareModel */
PsxTexturedPacket *DrawBeastFlareModel(ModelDrawWork *work)
{
    int points;
    int *faces;

    points = (int)work->model + 4;
    faces = (int *)(points + *work->model);
    work->textureBits = *faces & ~0xffff;
    faces = DrawBeastFlareFaces(work, points, faces);
    return (PsxTexturedPacket *)work->packet;
}

/* WHAT IT DOES: Draws the textured triangles of a ball of fire of Beast Flare in one colour.
 * HOW: Leaves out faces that cannot be projected or look away. The base colour is faded towards
 *      the far colour and, when the second fade is set, towards black. Every face is built in
 *      the same packet, as it is handed on at once.
 * Entry: the work area, the points and the list of triangles.
 * Exit: where the list of triangles ends. */
/* @implements 0x004AB647 ff7 DrawBeastFlareFaces */
int *DrawBeastFlareFaces(ModelDrawWork *work, int points, int *faces)
{
    int myFaceCount;
    int unusedHeld[2];
    int index;
    PsxFacePacket *facePacket;
    BeastFlareFace *face;
    int depthDifference;
    int unused;

    myFaceCount = *faces & 0xffff;
    depthDifference = 14 - work->depthShift;
    face = (BeastFlareFace *)((int)faces + 4);
    facePacket = (PsxFacePacket *)work->packet;
    for (index = 0; index < myFaceCount; index++, face++) {
        *(Block8 *)((char *)work + 96) = *(Block8 *)((char *)points + face->corner0);
        *(Block8 *)((char *)work + 104) = *(Block8 *)((char *)points + face->corner1);
        *(Block8 *)((char *)work + 112) = *(Block8 *)((char *)points + face->corner2);
        GteLoadVertices((ScratchCorners *)((int)work + 96), (TracedPoint *)((int)work + 104), (TracedPoint *)((int)work + 112));
        GteTransformTriangle();
        facePacket->tag = facePacket->tag & 0xffffff | 0x7000000;
        facePacket->uv1 = face->uv1 | work->textureBits;
        facePacket->uv0 = face->uv0;
        GteStoreFlag((int *)((int)work + 32));
        if (work->projectionFlags & 0x60000) {
            continue;
        }
        facePacket->uv2 = face->uv2;
        GteStoreFacing((int *)((int)work + 20));
        if (work->facing > 0) {
            GteStoreAverageDepth((int *)((int)work + 28));
            PsxSetFarColour(work->farRed, work->farGreen, work->farBlue);
            PsxDpqColour((ColourBytes *)((int)work + 216), work->firstBlend, (ColourBytes *)((int)work + 208));
            if (work->secondBlend) {
                PsxSetFarColour(0, 0, 0);
                PsxDpqColour((ColourBytes *)((int)work + 208), work->secondBlend, (ColourBytes *)((int)facePacket + 4));
                *(u8 *)((char *)facePacket + 7) = 38;
            } else {
                facePacket->colour = work->blendedColour;
                *(u8 *)((char *)facePacket + 7) = 38;
            }
            DrawPsxPrimitive((PsxPacket *)facePacket);
        }
    }
    work->packet = (int)facePacket;
    return (int *)face;
}
