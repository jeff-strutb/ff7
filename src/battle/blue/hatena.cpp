#include "game.h"

/* WHAT IT DOES: Loads the drawings of the enemy skill ????, unless they are loaded already.
 * HOW: Does nothing while the battle has no resources. Fills in a request with the folder
 *      blue/hatena and asks for 2 drawings; questionMarksDrawings remembers the set.
 * Entry: nothing.
 * Exit: nothing; questionMarksDrawings holds the set. */
/* @implements 0x00571D90 ff7 LoadQuestionMarksDrawings */
void LoadQuestionMarksDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int pool;
    int requestWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !questionMarksDrawings) {
        fileCount = 2;
        theFileList = questionMarksFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("blue/hatena", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&questionMarksDrawings, (void *)pool);
    }
}

/* WHAT IT DOES: Starts the effect of the enemy skill ????.
 * HOW: Loads the drawings first, then starts the tasks.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x00571E20 ff7 StartQuestionMarksEffect */
void StartQuestionMarksEffect(int targets, int attacker)
{
    LoadQuestionMarksDrawings();
    BeginQuestionMarks(targets, attacker);
}

/* WHAT IT DOES: Starts the tasks of the skill ????, takes its target and plays its sound.
 * HOW: The first task changes the packet buffer each frame. The first actor of the mask is the
 *      target.
 * Entry: the mask of the targets and the actor that uses the skill, which is not used.
 * Exit: nothing; questionMarksTarget is set. */
/* @implements 0x00571E3A ff7 BeginQuestionMarks */
void BeginQuestionMarks(int targets, int attacker)
{
    int count;
    int slot;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    slot = 0;
    for (count = 0; slot < 10; slot++) {
        if (targets & 1 << slot) {
            count++;
            if (count == 1) {
                questionMarksTarget = slot;
            }
        }
    }
    StartEffectTask((int)SetUpQuestionMarks);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 133);
}

/* WHAT IT DOES: Sets up the two tasks of the skill ????: the model that falls on the target and
 *      the dust.
 * HOW: Ends itself at once. Both stand on the ground under the target; the model begins 3500
 *      above it and falls by 583 a frame.
 * Entry: questionMarksTarget.
 * Exit: nothing; the tasks are started. */
/* @implements 0x00571ED6 ff7 SetUpQuestionMarks */
void SetUpQuestionMarks(void)
{
    MovingEffectTask *modelTask;
    EffectTask *dustTask;
    int unused;

    modelTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    modelTask->state = 0xffff;
    modelTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DropQuestionMarks)];
    GetActorBonePosition(questionMarksTarget, battleActorStates[questionMarksTarget].centerPart, (PointWork *)((int)modelTask + 4));
    modelTask->y = 0;
    modelTask->stepX = 0xdb6;
    modelTask->stepZ = 0xf254;
    modelTask->valueB = 583;
    dustTask = &effectTasks[StartEffectTask((int)StartQuestionMarksDust)];
    *(Block8 *)((char *)dustTask + 4) = *(Block8 *)((char *)modelTask + 4);
    dustTask->stepX = 0x1b6d;
}

/* WHAT IT DOES: Drops the model of the skill ???? on the target, draws it and shows the hit.
 * HOW: The model falls for 6 frames and then plays the sound of the blow. The hit is shown at
 *      frame 18 and the task ends at 24. The model is part of the program itself and is drawn
 *      face by face with the loaded texture.
 * Entry: the running task.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x00571F9A ff7 DropQuestionMarks */
void DropQuestionMarks(void)
{
    s16 turns[2];
    s16 angleZ;
    MovingEffectTask *task;
    ModelDrawWork *area;
    int theUnused;
    int matrixNow[4];
    int placeXY[2];
    int placeZ[2];
    int unused;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    turns[0] = 0;
    turns[1] = 0xabe;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)matrixNow);
    *(int *)((char *)placeXY + 2) = task->x;
    *(int *)((char *)placeXY + 6) = task->y + task->stepZ;
    *(int *)((char *)placeZ + 2) = task->z;
    scaleZ = task->stepX;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrixNow, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrixNow, (PsxMatrixNode *)matrixNow);
    PsxSetRotMatrix((PsxTurnMatrix *)matrixNow);
    PsxSetTransMatrix((PsxMatrixNode *)matrixNow);
    UpdateGteMatrices();
    area = (ModelDrawWork *)GetScratchpad(0);
    area->model = (int *)questionMarksModel;
    area->orderingTable = battleOrderingTable + 112;
    area->depthShift = 12;
    area->packet = (int)GetPrimitiveBuffer();
    SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(0, questionMarksDrawings));
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(0, questionMarksDrawings));
    effectPacketPointer = DrawQuestionMarksModel(area);
    if (task->frame >= 24) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (task->frame == 18) {
            ShowTargetHit(questionMarksTarget);
        }
        if (task->frame < 6) {
            task->stepZ += task->valueB;
        }
        if (task->frame == 6) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 166);
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws all faces of the model of the skill ????.
 * HOW: The corners stand first in the model, then four lists of faces: triangles and quads with
 *      a texture, then the same with colours. Each list begins with the number of its faces;
 *      the first one also holds the texture page.
 * Entry: the work area, with the model.
 * Exit: the next free packet. */
/* @implements 0x00572178 ff7 DrawQuestionMarksModel */
PsxTexturedPacket *DrawQuestionMarksModel(ModelDrawWork *work)
{
    int cornerTable;
    int *nextFaces;

    cornerTable = (int)work->model + 4;
    nextFaces = (int *)(cornerTable + *work->model);
    work->textureBits = *nextFaces & ~0xffff;
    work->faceIndex = 0;
    nextFaces = DrawQuestionMarksTexturedTriangles(work, cornerTable, nextFaces);
    nextFaces = DrawQuestionMarksTexturedQuads(work, cornerTable, nextFaces);
    nextFaces = DrawQuestionMarksShadedTriangles(work, cornerTable, nextFaces);
    nextFaces = DrawQuestionMarksShadedQuads(work, cornerTable, nextFaces);
    return (PsxTexturedPacket *)work->packet;
}

/* WHAT IT DOES: Draws the triangles with a texture of the model of the skill ????.
 * HOW: Reads the number of faces, then for each one copies its three corners to the work area,
 *      projects them and draws the packet with the texture page of the work area and one fixed
 *      colour. All packets are built at the same place.
 * Entry: the work area, the corners of the model, and the list of the faces.
 * Exit: the place after the list; the number of faces drawn is added in the work area. */
/* @implements 0x00572216 ff7 DrawQuestionMarksTexturedTriangles */
int *DrawQuestionMarksTexturedTriangles(ModelDrawWork *work, int corners, int *faceData)
{
    int theFaceCount;
    int notUsed;
    int curFaceNumber;
    int number;
    PsxFacePacket *myPacket;
    QuestionMarksTexturedTriangle *face;
    int depthShiftHeld;
    int colourHere;

    theFaceCount = *faceData & 0xffff;
    curFaceNumber = work->faceIndex;
    depthShiftHeld = 14 - work->depthShift;
    colourHere = 0x26808080;
    face = (QuestionMarksTexturedTriangle *)((int)faceData + 4);
    myPacket = (PsxFacePacket *)work->packet;
    for (number = 0; number < theFaceCount; number++, curFaceNumber++, face++) {
        *(Block8 *)((char *)work + 40) = *(Block8 *)((char *)corners + face->corner0);
        *(Block8 *)((char *)work + 48) = *(Block8 *)((char *)corners + face->corner1);
        *(Block8 *)((char *)work + 56) = *(Block8 *)((char *)corners + face->corner2);
        GteLoadVertices((ScratchCorners *)((int)work + 40), (TracedPoint *)((int)work + 48), (TracedPoint *)((int)work + 56));
        GteTransformTriangle();
        myPacket->tag = myPacket->tag & 0xffffff | 0x7000000;
        myPacket->colour = colourHere;
        myPacket->uv1 = face->uv1 | work->textureBits;
        myPacket->uv0 = face->uv0;
        myPacket->uv2 = face->uv2;
        GteStoreFacing((int *)((int)work + 20));
        if (work->facing > 0) {
            GteStoreAverageDepth((int *)((int)work + 28));
            DrawPsxPrimitive((PsxPacket *)myPacket);
        }
    }
    work->faceIndex = curFaceNumber;
    work->packet = (int)myPacket;
    return (int *)face;
}

/* WHAT IT DOES: Draws the quads with a texture of the model of the skill ????.
 * HOW: Reads the number of faces, then for each one copies its four corners to the work area,
 *      projects them and draws the packet with the texture page of the work area and one fixed
 *      colour. All packets are built at the same place.
 * Entry: the work area, the corners of the model, and the list of the faces.
 * Exit: the place after the list; the number of faces drawn is added in the work area. */
/* @implements 0x0057239E ff7 DrawQuestionMarksTexturedQuads */
int *DrawQuestionMarksTexturedQuads(ModelDrawWork *work, int corners, int *faceData)
{
    int theFaceCount;
    int notUsed;
    int curFaceNumber;
    int number;
    PsxFacePacket *quad;
    QuestionMarksTexturedQuad *nextFace;
    int ownDepthShift;
    int thePacketColour;

    theFaceCount = *faceData & 0xffff;
    curFaceNumber = work->faceIndex;
    ownDepthShift = 14 - work->depthShift;
    thePacketColour = 0x2e808080;
    nextFace = (QuestionMarksTexturedQuad *)((int)faceData + 4);
    quad = (PsxFacePacket *)work->packet;
    for (number = 0; number < theFaceCount; number++, curFaceNumber++, nextFace++) {
        *(Block8 *)((char *)work + 40) = *(Block8 *)((char *)corners + nextFace->corner0);
        *(Block8 *)((char *)work + 48) = *(Block8 *)((char *)corners + nextFace->corner1);
        *(Block8 *)((char *)work + 56) = *(Block8 *)((char *)corners + nextFace->corner2);
        *(Block8 *)((char *)work + 64) = *(Block8 *)((char *)corners + nextFace->corner3);
        GteLoadVertices((ScratchCorners *)((int)work + 40), (TracedPoint *)((int)work + 48), (TracedPoint *)((int)work + 56));
        GteTransformTriangle();
        quad->tag = quad->tag & 0xffffff | 0x9000000;
        quad->colour = thePacketColour;
        quad->uv1 = nextFace->uv1 | work->textureBits;
        quad->uv0 = nextFace->uv0;
        quad->uv2 = nextFace->uv2;
        quad->uv3 = nextFace->uv3;
        GteStoreFacing((int *)((int)work + 20));
        if (work->facing > 0) {
            GteLoadVertex3((ScratchCorners *)((int)work + 64));
            GteTransformVertex3();
            GteStoreAverageDepth((int *)((int)work + 28));
            DrawPsxPrimitive((PsxPacket *)quad);
        }
    }
    work->faceIndex = curFaceNumber;
    work->packet = (int)quad;
    return (int *)nextFace;
}

/* WHAT IT DOES: Draws the triangles with a colour at each corner of the model of the skill
 *      ????.
 * HOW: Reads the number of faces, then for each one copies its three corners to the work area,
 *      projects them and draws the packet with the three colours of the face. All packets are
 *      built at the same place.
 * Entry: the work area, the corners of the model, and the list of the faces.
 * Exit: the place after the list; the number of faces drawn is added in the work area. */
/* @implements 0x00572564 ff7 DrawQuestionMarksShadedTriangles */
int *DrawQuestionMarksShadedTriangles(ModelDrawWork *work, int corners, int *faceData)
{
    int theFaceCount;
    int faceNumber;
    int i;
    PsxShadedQuad *curPacket;
    QuestionMarksShadedTriangle *face;
    int ownDepthShift;

    theFaceCount = *faceData;
    faceNumber = work->faceIndex;
    ownDepthShift = 14 - work->depthShift;
    face = (QuestionMarksShadedTriangle *)((int)faceData + 4);
    curPacket = (PsxShadedQuad *)work->packet;
    for (i = 0; i < theFaceCount; i++, faceNumber++, face++) {
        *(Block8 *)((char *)work + 40) = *(Block8 *)((char *)corners + face->corner0);
        *(Block8 *)((char *)work + 48) = *(Block8 *)((char *)corners + face->corner1);
        *(Block8 *)((char *)work + 56) = *(Block8 *)((char *)corners + face->corner2);
        GteLoadVertices((ScratchCorners *)((int)work + 40), (TracedPoint *)((int)work + 48), (TracedPoint *)((int)work + 56));
        GteTransformTriangle();
        curPacket->colour0 = face->colour0;
        curPacket->colour1 = face->colour1;
        curPacket->colour2 = face->colour2;
        curPacket->tag = curPacket->tag & 0xffffff | 0x6000000;
        *(u8 *)((char *)curPacket + 7) = 48;
        GteStoreFacing((int *)((int)work + 20));
        if (work->facing > 0) {
            GteStoreAverageDepth((int *)((int)work + 28));
            DrawPsxPrimitive((PsxPacket *)curPacket);
        }
    }
    work->faceIndex = faceNumber;
    work->packet = (int)curPacket;
    return (int *)face;
}

/* WHAT IT DOES: Draws the quads with a colour at each corner of the model of the skill ????.
 * HOW: Reads the number of faces, then for each one copies its four corners to the work area,
 *      projects them and draws the packet with the four colours of the face. All packets are
 *      built at the same place.
 * Entry: the work area, the corners of the model, and the list of the faces.
 * Exit: the place after the list; the number of faces drawn is added in the work area. */
/* @implements 0x005726D2 ff7 DrawQuestionMarksShadedQuads */
int *DrawQuestionMarksShadedQuads(ModelDrawWork *work, int corners, int *faceData)
{
    int theFaceCount;
    int faceNumber;
    int i;
    PsxShadedQuad *quad;
    QuestionMarksShadedQuad *nextFace;
    int ownDepthShift;

    theFaceCount = *faceData & 0xffff;
    faceNumber = work->faceIndex;
    ownDepthShift = 14 - work->depthShift;
    nextFace = (QuestionMarksShadedQuad *)((int)faceData + 4);
    quad = (PsxShadedQuad *)work->packet;
    for (i = 0; i < theFaceCount; i++, faceNumber++, nextFace++) {
        *(Block8 *)((char *)work + 40) = *(Block8 *)((char *)corners + nextFace->corner0);
        *(Block8 *)((char *)work + 48) = *(Block8 *)((char *)corners + nextFace->corner1);
        *(Block8 *)((char *)work + 56) = *(Block8 *)((char *)corners + nextFace->corner2);
        *(Block8 *)((char *)work + 64) = *(Block8 *)((char *)corners + nextFace->corner3);
        GteLoadVertices((ScratchCorners *)((int)work + 40), (TracedPoint *)((int)work + 48), (TracedPoint *)((int)work + 56));
        GteTransformTriangle();
        quad->colour0 = nextFace->colour0;
        quad->colour1 = nextFace->colour1;
        quad->colour2 = nextFace->colour2;
        quad->colour3 = nextFace->colour3;
        quad->tag = quad->tag & 0xffffff | 0x8000000;
        *(u8 *)((char *)quad + 7) = 56;
        GteStoreFacing((int *)((int)work + 20));
        if (work->facing > 0) {
            GteLoadVertex3((ScratchCorners *)((int)work + 64));
            GteTransformVertex3();
            GteStoreAverageDepth((int *)((int)work + 28));
            DrawPsxPrimitive((PsxPacket *)quad);
        }
    }
    work->faceIndex = faceNumber;
    work->packet = (int)quad;
    return (int *)nextFace;
}

/* WHAT IT DOES: Throws up dust when the model of the skill ???? lands.
 * HOW: Frames 6 to 9 each start 20 clouds in random level directions, 600 to 999 from the
 *      middle, that drift outwards. The task ends at frame 24.
 * Entry: the running task, with the size of a cloud.
 * Exit: nothing. */
/* @implements 0x00572882 ff7 StartQuestionMarksDust */
void StartQuestionMarksDust(void)
{
    EffectTask *task;
    MovingEffectTask *cloud;
    int ringRadius;
    int thisSpeed;
    int i;
    int directionX;
    int directionY;
    int myDirectionZ;
    int unused;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame >= 6 && task->frame <= 9) {
            for (i = 0; i < 20; i++) {
                cloud = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawQuestionMarksDust)];
                directionX = rand() % 0x708 - 900;
                directionY = 0;
                myDirectionZ = rand() % 0x708 - 900;
                PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
                ringRadius = rand() % 400 + 600;
                cloud->x = task->x + (ringRadius * directionX >> 12);
                cloud->y = 0;
                cloud->z = task->z + (ringRadius * myDirectionZ >> 12);
                cloud->stepX = task->stepX;
                thisSpeed = rand() % 32 + 100;
                cloud->stepZ = thisSpeed * directionX >> 12;
                cloud->valueB = thisSpeed * myDirectionZ >> 12;
            }
        }
        if (task->frame >= 24) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one cloud of dust of the skill ???? and moves it.
 * HOW: Plays one frame of the animation each frame and ends at frame 11.
 * Entry: the running task.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x00572A0F ff7 DrawQuestionMarksDust */
void DrawQuestionMarksDust(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    questionMarksDustFrame = task->frame;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->stepX, 0);
    questionMarksDustAnimation = GetSecondOfSet(1, questionMarksDrawings);
    questionMarksDustTexture = GetSpriteOfSet(1, questionMarksDrawings);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&questionMarksDustAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 11) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->x += task->stepZ;
        task->z += task->valueB;
        task->frame++;
    }
}
