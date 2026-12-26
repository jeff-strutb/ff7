#include "game.h"

/* A colour with its code byte. The effects copy it as one record. */
#pragma pack(push, 1)
struct ColorCode {
    u8 r;
    u8 g;
    u8 b;
    u8 code;
};
#pragma pack(pop)

/* WHAT IT DOES: Loads the drawings of the spell Ice3 on many targets.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for eight drawings of the folder magic/brizag2 with keep kind 0: the picture of the ice
 *      once for triangles and once for quads, two pictures of light spots, two sprites of
 *      smoke, a shard and a wave. The second sprite of smoke is not drawn.
 * Entry: nothing.
 * Exit: the set of the effect is loaded. */
/* @implements 0x0049AFB0 ff7 LoadIce3AllEffect */
void LoadIce3AllEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !ice3AllSet) {
        myDrawingCount = 8;
        drawings = ice3AllFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("magic/brizag2", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&ice3AllSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Ice3 on many targets.
 * HOW: Loads the drawings if needed, then starts the tasks.
 * Entry: the mask of the targets and the actor that casts.
 * Exit: nothing. */
/* @implements 0x0049B040 ff7 StartIce3AllEffect */
void StartIce3AllEffect(int targets, int caster)
{
    LoadIce3AllEffect();
    StartIce3AllTasks(targets, caster);
}

/* WHAT IT DOES: Starts the tasks of Ice3 on many targets and notes the targets.
 * HOW: This effect has packet buffers of its own and a task that changes them each frame.
 *      Another task sets the effect up. The caster is not used.
 * Entry: the mask of the targets and the actor that casts.
 * Exit: nothing. */
/* @implements 0x0049B05A ff7 StartIce3AllTasks */
void StartIce3AllTasks(int targets, int caster)
{
    ice3AllPacketTask = (int *)(StartEffectTask((int)SwapIce3AllPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)SetUpIce3All);
    ice3AllTargets = targets;
    ice3AllClearedWord = 0;
}

/* WHAT IT DOES: Task that sets the packet pointer of the effect to one of its two packet
 *      buffers each frame.
 * HOW: The buffer goes with the frame buffer that is being filled. When it is the last effect
 *      task that runs, it ends itself.
 * Entry: the task slot that is running.
 * Exit: nothing; the packet pointer is set. */
/* @implements 0x0049B09C ff7 SwapIce3AllPacketBuffer */
void SwapIce3AllPacketBuffer(void)
{
    ice3AllPacketPointer = (PsxTexturedPacket *)(!drawBufferIndex ? ice3AllPacketsA : ice3AllPacketsB);
    if (effectTaskCount <= 1) {
        *ice3AllPacketTask = -1;
    }
}

/* WHAT IT DOES: Task that starts the scene of Ice3 over the middle of the targets and plays the
 *      first sound.
 * HOW: The middle is 1536 units over the ground and is noted for the ribbons; the size of the
 *      scene is 2304.
 * Entry: the task slot that is running.
 * Exit: nothing; the task ends itself. */
/* @implements 0x0049B0DD ff7 SetUpIce3All */
void SetUpIce3All(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunIce3All)];
    GetTargetsCentre(ice3AllTargets, (PointWork *)((int)task + 4));
    task->y = 0xfa00;
    task->stepZ = 0x900;
    *(Block8 *)&ice3AllCentreX = *(Block8 *)((char *)task + 4);
    PlayEffectSound(41, GetTargetsSoundPan(ice3AllTargets), 163);
}

/* WHAT IT DOES: Task that runs the scene of Ice3 on many targets: ribbons, ice on the ground,
 *      shards, a falling block, smoke and a wave.
 * HOW: On frames 0 to 3 it starts the ribbons whose table entry names the frame, 18 in all. On
 *      frame 18 comes the ice on the ground with the second sound, on 20 the shards, on 28 the
 *      line of light spots; on that frame the pieces of the ground ice and of the block are
 *      also made ready to fly from a point below each. On frame 52 the block falls, on 53 the
 *      smoke starts, on 54 the wave. The stage is half dark from frame 10 to 60 and gets light
 *      again. All targets are hit on frame 62 and the task ends on frame 70. It stops while the
 *      battle is paused.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0049B176 ff7 RunIce3All */
void RunIce3All(void)
{
    ShownEffectTask *task;
    ShownEffectTask *part;
    Ice3RibbonTask *ribbonTask;
    EffectScratchWork *pieceSetup;
    int theI;
    s16 oneStageFade;

    if (battlePaused) {
    } else {
        task = (ShownEffectTask *)&effectTasks[currentEffectTask];
        if (task->frame < 4) {
            for (theI = 0; theI < 18; theI++) {
                if (task->frame == ice3AllRibbons[theI].startFrame) {
                    ribbonTask = (Ice3RibbonTask *)&effectTasks[StartEffectTask((int)RunIce3AllRibbon)];
                    ribbonTask->heightAndTurn = ice3AllRibbons[theI].heightAndTurn;
                    ribbonTask->spinAndCount = ice3AllRibbons[theI].spinAndCount;
                    ribbonTask->growthAndLimit = ice3AllRibbons[theI].growthAndLimit;
                    ribbonTask->pieceTurnAndEnd = ice3AllRibbons[theI].pieceTurnAndEnd;
                    ribbonTask->fadeStartAndTime = ice3AllRibbons[theI].fadeStartAndTime;
                    ribbonTask->radiusAndHeight = ice3AllRibbons[theI].radiusAndHeight;
                    ribbonTask->slopeAndColour = ice3AllRibbons[theI].slopeAndColour;
                }
            }
        }
        if (task->frame == 20) {
            part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunIce3AllShards)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
            part->stepZ = task->stepZ;
            part->stepD = 0;
        }
        if (task->frame == 18) {
            part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunIce3AllGroundIce)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
            part->y = 0;
            part->stepZ = 0;
            part->valueB = (task->stepZ << 12) / 550 / 18;
            PlayEffectSound(40, GetTargetsSoundPan(ice3AllTargets), 479);
        }
        if (task->frame == 28) {
            part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunIce3AllLightLine)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
            pieceSetup = (EffectScratchWork *)GetScratchpad(0);
            pieceSetup->x = (int)ice3AllBlockMesh;
            pieceSetup->pieceRecords = (int)ice3AllBlockPieces;
            pieceSetup->burstX = 0;
            pieceSetup->burstY = 900;
            pieceSetup->burstZ = 0;
            SetUpIce3AllPieces(pieceSetup);
            pieceSetup->x = (int)ice3AllGroundMesh;
            pieceSetup->pieceRecords = (int)ice3AllGroundPieces;
            pieceSetup->burstX = 0;
            pieceSetup->burstY = 300;
            pieceSetup->burstZ = 0;
            SetUpIce3AllPieces(pieceSetup);
        }
        if (task->frame == 52) {
            part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunIce3AllBlock)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
            part->y -= 350;
            part->stepZ = (task->stepZ << 12) / 0x44c;
            part->valueC = 0xe890;
            part->stepC = 0xbb8;
        }
        if (task->frame == 54) {
            part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunIce3AllWave)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
            part->y = 0;
            part->stepZ = 0;
            part->valueB = (task->stepZ << 12) / 0x4b0 / 3;
        }
        if (task->frame == 53) {
            part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunIce3AllSmoke)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
            part->stepZ = task->stepZ;
        }
        if (task->frame < 10) {
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
            oneStageFade = task->frame * 204;
        } else if (task->frame >= 60) {
            oneStageFade = 0x800 - (task->frame - 60) * 204;
        } else {
            oneStageFade = 0x800;
        }
        if (task->frame == 62) {
            for (theI = 0; theI < 10; theI++) {
                if (ice3AllTargets & 1 << theI) {
                    ShowTargetHit(theI);
                }
            }
        }
        if (task->frame >= 70) {
            oneStageFade = 0;
            task->state = 0xffff;
        }
        stageFadeLevel = oneStageFade;
        task->frame++;
    }
}

/* WHAT IT DOES: Fills the records of the pieces of one mesh of ice, one for each face.
 * HOW: Finds the lists of faces behind the points of the mesh and goes through them in their
 *      order: textured triangles, textured quads, shaded triangles, shaded quads.
 * Entry: the work area with the mesh, the first record and the point the pieces fly from.
 * Exit: nothing; the records are filled. */
/* @implements 0x0049B64A ff7 SetUpIce3AllPieces */
void SetUpIce3AllPieces(EffectScratchWork *work)
{
    int points;
    Ice3AllFaceCorners *faces;

    points = work->x + 4;
    faces = (Ice3AllFaceCorners *)(points + *(int *)work->x);
    faces = SetUpIce3AllTexturedTriangles(work, points, (int *)faces);
    faces = SetUpIce3AllTexturedQuads(work, points, (int *)faces);
    faces = SetUpIce3AllShadedTriangles(work, points, (int *)faces);
    faces = SetUpIce3AllShadedQuads(work, points, (int *)faces);
}

/* WHAT IT DOES: Fills one record for each textured triangle of a mesh of ice: its middle, its
 *      turns and its flight.
 * HOW: The faces have 16 bytes each; the middle is the mean of their three corners. The turns
 *      about x and z have up to 112 steps a frame either way. The piece flies away from the
 *      point in the work area; the speed is the square of the distance divided by 4096, and 132
 *      to 291 more. The fall starts at 72 to 171 a frame.
 * Entry: the work area, the points of the mesh and the list of faces.
 * Exit: the place behind the faces; the next free record is kept in the work area. */
/* @implements 0x0049B6C8 ff7 SetUpIce3AllTexturedTriangles */
Ice3AllFaceCorners *SetUpIce3AllTexturedTriangles(EffectScratchWork *work, int points, int *faces)
{
    int theFaceCount;
    int curSpeed;
    int curUnused;
    int randomBits;
    int notUsed;
    int i;
    PsxShortVector *curCornerPoint;
    int sumZ;
    int sumY;
    int sumX;
    Ice3AllFaceCorners *face;
    FlyingPiece *piece;

    theFaceCount = *faces & 0xffff;
    face = (Ice3AllFaceCorners *)((int)faces + 4);
    piece = (FlyingPiece *)work->pieceRecords;
    for (i = 0; i < theFaceCount; i++, face += 2, piece++) {
        curCornerPoint = (PsxShortVector *)(points + face->cornerA);
        sumX = curCornerPoint->x;
        sumY = curCornerPoint->y;
        sumZ = curCornerPoint->z;
        curCornerPoint = (PsxShortVector *)(points + face->cornerB);
        sumX += curCornerPoint->x;
        sumY += curCornerPoint->y;
        sumZ += curCornerPoint->z;
        curCornerPoint = (PsxShortVector *)(points + face->cornerC);
        sumX += curCornerPoint->x;
        sumY += curCornerPoint->y;
        sumZ += curCornerPoint->z;
        sumX /= 3;
        sumY /= 3;
        sumZ /= 3;
        piece->middleX = sumX;
        piece->middleY = sumY;
        piece->middleZ = sumZ;
        piece->gone = 0;
        piece->turnZ = 0;
        piece->turnY = 0;
        piece->turnX = 0;
        randomBits = rand();
        piece->spinX = (randomBits & 7) * 16;
        piece->spinZ = (randomBits >> 3 & 7) * 16;
        if (randomBits & 0x800) {
            piece->spinX *= -1;
        }
        if (randomBits & 0x204080) {
            piece->spinZ *= -1;
        }
        piece->shiftZ = 0;
        piece->shiftY = 0;
        piece->shiftX = 0;
        work->edgeAY = sumX - work->burstX;
        work->edgeAZ = sumY - work->burstY;
        work->edgeAPad = sumZ - work->burstZ;
        curSpeed = PsxVectorNormal((EffectScratchWork *)((int)work + 128), (EffectScratchWork *)((int)work + 128));
        curSpeed >>= 12;
        curSpeed = curSpeed + rand() % 160 + 132;
        piece->speedX = curSpeed * work->edgeAY >> 12;
        piece->speedY = curSpeed * work->edgeAZ >> 12;
        piece->speedZ = curSpeed * work->edgeAPad >> 12;
        piece->fall = rand() % 100 + 72;
    }
    work->pieceRecords = (int)piece;
    return face;
}

/* WHAT IT DOES: Fills one record for each textured quad of a mesh of ice: its middle, its turns
 *      and its flight.
 * HOW: The faces have 20 bytes each; the middle is the mean of their four corners. The turns
 *      about x and z have up to 112 steps a frame either way. The piece flies away from the
 *      point in the work area; the speed is the square of the distance divided by 4096, and 132
 *      to 291 more. The fall starts at 72 to 171 a frame.
 * Entry: the work area, the points of the mesh and the list of faces.
 * Exit: the place behind the faces; the next free record is kept in the work area. */
/* @implements 0x0049B9B1 ff7 SetUpIce3AllTexturedQuads */
Ice3AllFaceCorners *SetUpIce3AllTexturedQuads(EffectScratchWork *work, int points, int *faces)
{
    int theFaceCount;
    int curSpeed;
    int curUnused;
    int randomBits;
    int notUsed;
    int i;
    PsxShortVector *curCornerPoint;
    int sumZ;
    int sumY;
    int sumX;
    Ice3AllFaceCorners *face;
    FlyingPiece *piece;

    theFaceCount = *faces & 0xffff;
    face = (Ice3AllFaceCorners *)((int)faces + 4);
    piece = (FlyingPiece *)work->pieceRecords;
    for (i = 0; i < theFaceCount; i++, *(int *)&face += 20, piece++) {
        curCornerPoint = (PsxShortVector *)(points + face->cornerA);
        sumX = curCornerPoint->x;
        sumY = curCornerPoint->y;
        sumZ = curCornerPoint->z;
        curCornerPoint = (PsxShortVector *)(points + face->cornerB);
        sumX += curCornerPoint->x;
        sumY += curCornerPoint->y;
        sumZ += curCornerPoint->z;
        curCornerPoint = (PsxShortVector *)(points + face->cornerC);
        sumX += curCornerPoint->x;
        sumY += curCornerPoint->y;
        sumZ += curCornerPoint->z;
        curCornerPoint = (PsxShortVector *)(points + face->cornerD);
        sumX += curCornerPoint->x;
        sumY += curCornerPoint->y;
        sumZ += curCornerPoint->z;
        sumX /= 4;
        sumY /= 4;
        sumZ /= 4;
        piece->middleX = sumX;
        piece->middleY = sumY;
        piece->middleZ = sumZ;
        piece->gone = 0;
        piece->turnZ = 0;
        piece->turnY = 0;
        piece->turnX = 0;
        randomBits = rand();
        piece->spinX = (randomBits & 7) * 16;
        piece->spinZ = (randomBits >> 3 & 7) * 16;
        if (randomBits & 0x800) {
            piece->spinX *= -1;
        }
        if (randomBits & 0x204080) {
            piece->spinZ *= -1;
        }
        piece->shiftZ = 0;
        piece->shiftY = 0;
        piece->shiftX = 0;
        work->edgeAY = sumX - work->burstX;
        work->edgeAZ = sumY - work->burstY;
        work->edgeAPad = sumZ - work->burstZ;
        curSpeed = PsxVectorNormal((EffectScratchWork *)((int)work + 128), (EffectScratchWork *)((int)work + 128));
        curSpeed >>= 12;
        curSpeed = curSpeed + rand() % 160 + 132;
        piece->speedX = curSpeed * work->edgeAY >> 12;
        piece->speedY = curSpeed * work->edgeAZ >> 12;
        piece->speedZ = curSpeed * work->edgeAPad >> 12;
        piece->fall = rand() % 100 + 72;
    }
    work->pieceRecords = (int)piece;
    return face;
}

/* WHAT IT DOES: Fills one record for each shaded triangle of a mesh of ice: its middle, its
 *      turns and its flight.
 * HOW: The faces have 20 bytes each; the middle is the mean of their three corners. The turns
 *      about x and z have up to 112 steps a frame either way. The piece flies away from the
 *      point in the work area; the speed is the square of the distance divided by 4096, and 132
 *      to 291 more. The fall starts at 72 to 171 a frame.
 * Entry: the work area, the points of the mesh and the list of faces.
 * Exit: the place behind the faces; the next free record is kept in the work area. */
/* @implements 0x0049BCDA ff7 SetUpIce3AllShadedTriangles */
Ice3AllFaceCorners *SetUpIce3AllShadedTriangles(EffectScratchWork *work, int points, int *faces)
{
    int theFaceCount;
    int curSpeed;
    int curUnused;
    int randomBits;
    int notUsed;
    int i;
    PsxShortVector *curCornerPoint;
    int sumZ;
    int sumY;
    int sumX;
    Ice3AllFaceCorners *face;
    FlyingPiece *piece;

    theFaceCount = *faces & 0xffff;
    face = (Ice3AllFaceCorners *)((int)faces + 4);
    piece = (FlyingPiece *)work->pieceRecords;
    for (i = 0; i < theFaceCount; i++, *(int *)&face += 20, piece++) {
        curCornerPoint = (PsxShortVector *)(points + face->cornerA);
        sumX = curCornerPoint->x;
        sumY = curCornerPoint->y;
        sumZ = curCornerPoint->z;
        curCornerPoint = (PsxShortVector *)(points + face->cornerB);
        sumX += curCornerPoint->x;
        sumY += curCornerPoint->y;
        sumZ += curCornerPoint->z;
        curCornerPoint = (PsxShortVector *)(points + face->cornerC);
        sumX += curCornerPoint->x;
        sumY += curCornerPoint->y;
        sumZ += curCornerPoint->z;
        sumX /= 3;
        sumY /= 3;
        sumZ /= 3;
        piece->middleX = sumX;
        piece->middleY = sumY;
        piece->middleZ = sumZ;
        piece->gone = 0;
        piece->turnZ = 0;
        piece->turnY = 0;
        piece->turnX = 0;
        randomBits = rand();
        piece->spinX = (randomBits & 7) * 16;
        piece->spinZ = (randomBits >> 3 & 7) * 16;
        if (randomBits & 0x800) {
            piece->spinX *= -1;
        }
        if (randomBits & 0x204080) {
            piece->spinZ *= -1;
        }
        piece->shiftZ = 0;
        piece->shiftY = 0;
        piece->shiftX = 0;
        work->edgeAY = sumX - work->burstX;
        work->edgeAZ = sumY - work->burstY;
        work->edgeAPad = sumZ - work->burstZ;
        curSpeed = PsxVectorNormal((EffectScratchWork *)((int)work + 128), (EffectScratchWork *)((int)work + 128));
        curSpeed >>= 12;
        curSpeed = curSpeed + rand() % 160 + 132;
        piece->speedX = curSpeed * work->edgeAY >> 12;
        piece->speedY = curSpeed * work->edgeAZ >> 12;
        piece->speedZ = curSpeed * work->edgeAPad >> 12;
        piece->fall = rand() % 100 + 72;
    }
    work->pieceRecords = (int)piece;
    return face;
}

/* WHAT IT DOES: Fills one record for each shaded quad of a mesh of ice: its middle, its turns
 *      and its flight.
 * HOW: The faces have 24 bytes each; the middle is the mean of their four corners. The turns
 *      about x and z have up to 112 steps a frame either way. The piece flies away from the
 *      point in the work area; the speed is the square of the distance divided by 4096, and 132
 *      to 291 more. The fall starts at 72 to 171 a frame.
 * Entry: the work area, the points of the mesh and the list of faces.
 * Exit: the place behind the faces; the next free record is kept in the work area. */
/* @implements 0x0049BFC3 ff7 SetUpIce3AllShadedQuads */
Ice3AllFaceCorners *SetUpIce3AllShadedQuads(EffectScratchWork *work, int points, int *faces)
{
    int theFaceCount;
    int curSpeed;
    int curUnused;
    int randomBits;
    int notUsed;
    int i;
    PsxShortVector *curCornerPoint;
    int sumZ;
    int sumY;
    int sumX;
    Ice3AllFaceCorners *face;
    FlyingPiece *piece;

    theFaceCount = *faces & 0xffff;
    face = (Ice3AllFaceCorners *)((int)faces + 4);
    piece = (FlyingPiece *)work->pieceRecords;
    for (i = 0; i < theFaceCount; i++, face += 3, piece++) {
        curCornerPoint = (PsxShortVector *)(points + face->cornerA);
        sumX = curCornerPoint->x;
        sumY = curCornerPoint->y;
        sumZ = curCornerPoint->z;
        curCornerPoint = (PsxShortVector *)(points + face->cornerB);
        sumX += curCornerPoint->x;
        sumY += curCornerPoint->y;
        sumZ += curCornerPoint->z;
        curCornerPoint = (PsxShortVector *)(points + face->cornerC);
        sumX += curCornerPoint->x;
        sumY += curCornerPoint->y;
        sumZ += curCornerPoint->z;
        curCornerPoint = (PsxShortVector *)(points + face->cornerD);
        sumX += curCornerPoint->x;
        sumY += curCornerPoint->y;
        sumZ += curCornerPoint->z;
        sumX /= 4;
        sumY /= 4;
        sumZ /= 4;
        piece->middleX = sumX;
        piece->middleY = sumY;
        piece->middleZ = sumZ;
        piece->gone = 0;
        piece->turnZ = 0;
        piece->turnY = 0;
        piece->turnX = 0;
        randomBits = rand();
        piece->spinX = (randomBits & 7) * 16;
        piece->spinZ = (randomBits >> 3 & 7) * 16;
        if (randomBits & 0x800) {
            piece->spinX *= -1;
        }
        if (randomBits & 0x204080) {
            piece->spinZ *= -1;
        }
        piece->shiftZ = 0;
        piece->shiftY = 0;
        piece->shiftX = 0;
        work->edgeAY = sumX - work->burstX;
        work->edgeAZ = sumY - work->burstY;
        work->edgeAPad = sumZ - work->burstZ;
        curSpeed = PsxVectorNormal((EffectScratchWork *)((int)work + 128), (EffectScratchWork *)((int)work + 128));
        curSpeed >>= 12;
        curSpeed = curSpeed + rand() % 160 + 132;
        piece->speedX = curSpeed * work->edgeAY >> 12;
        piece->speedY = curSpeed * work->edgeAZ >> 12;
        piece->speedZ = curSpeed * work->edgeAPad >> 12;
        piece->fall = rand() % 100 + 72;
    }
    work->pieceRecords = (int)piece;
    return face;
}

/* WHAT IT DOES: Task that shows a line of light spots between the middle of the targets and the
 *      camera.
 * HOW: The line is two thirds as long as the way to the camera. It swings round about y by 4 a
 *      frame, from 20 off the camera on, and its end rises by 18 a frame. The spots get bright
 *      in 6 frames, dark from frame 10 on, and the task ends on frame 18.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0049C2EC ff7 RunIce3AllLightLine */
void RunIce3AllLightLine(void)
{
    int matrix[8];
    EffectTask *task;
    s16 farPoint[2];
    s16 lineEndZHere;
    int lineLengthWord;
    int directionX;
    int myDirectionY;
    int aheadZ;
    int notUsed;
    s16 swing[2];
    s16 ownAngleZ;
    u8 brightness;

    task = &effectTasks[currentEffectTask];
    directionX = cameraEyeX - task->x;
    myDirectionY = 0;
    aheadZ = cameraEyeZ - task->z;
    lineLengthWord = PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
    lineLengthWord = PsxSquareRoot0(lineLengthWord) / 3 * 2;
    swing[0] = 0;
    swing[1] = -(task->frame * 4) - 20;
    ownAngleZ = 0;
    PsxRotMatrix((EffectScratchVector *)swing, (PsxTurnMatrix *)matrix);
    PsxApplyMatrixLV((PsxMatrix *)matrix, (EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
    farPoint[0] = task->x + (lineLengthWord * directionX >> 12);
    farPoint[1] = task->y + 224 - task->frame * 18;
    lineEndZHere = task->z + (lineLengthWord * aheadZ >> 12);
    if (task->frame < 6) {
        brightness = task->frame * 21;
    } else if (task->frame >= 10) {
        brightness = 128 - (task->frame - 10) * 16;
    } else {
        brightness = 128;
    }
    DrawIce3AllLightLine((PsxShortVector *)((int)task + 4), (PsxShortVector *)farPoint, brightness);
    if (task->frame >= 18) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws ten light spots along a line.
 * HOW: A table gives for each spot its picture, its place on the line and its size; places
 *      below 0 lie behind the start. The first four pictures use one texture, the others the
 *      second. All spots are grey with the same brightness.
 * Entry: the two ends of the line and the brightness.
 * Exit: nothing; the packets are drawn. */
/* @implements 0x0049C47E ff7 DrawIce3AllLightLine */
void DrawIce3AllLightLine(PsxShortVector *start, PsxShortVector *end, u8 brightness)
{
    s16 thePlace[2];
    s16 thisPlaceZ;
    int lineLengthWord;
    int directionX;
    int myDirectionY;
    int aheadZ;
    int notUsed[3];
    int entry;
    int size;

    directionX = end->x - start->x;
    myDirectionY = end->y - start->y;
    aheadZ = end->z - start->z;
    lineLengthWord = PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
    lineLengthWord = PsxSquareRoot0(lineLengthWord);
    for (entry = 0; entry < 30; entry += 3) {
        size = lineLengthWord * ice3AllSpotPlaces[entry] >> 12;
        thePlace[0] = start->x + (size * directionX >> 12);
        thePlace[1] = start->y + (size * myDirectionY >> 12);
        thisPlaceZ = start->z + (size * aheadZ >> 12);
        ice3AllSpotLooks[ice3AllSpotPictures[entry]].blue = brightness;
        ice3AllSpotLooks[ice3AllSpotPictures[entry]].green = brightness;
        ice3AllSpotLooks[ice3AllSpotPictures[entry]].red = brightness;
        size = ice3AllSpotSizes[entry];
        PlaceScaledBillboard((EffectScratchVector *)thePlace, size, -(size >> 4));
        if (ice3AllSpotPictures[entry] > 3) {
            ice3AllSpotLooks[ice3AllSpotPictures[entry]].texture = (int)GetSpriteOfSet(ice3AllSmallSpotTexture, ice3AllSet);
        } else {
            ice3AllSpotLooks[ice3AllSpotPictures[entry]].texture = (int)GetSpriteOfSet(ice3AllLargeSpotTexture, ice3AllSet);
        }
        ice3AllPacketPointer = DrawEffectSprite((SpriteRectRequest *)(ice3AllSpotPictures[entry] * 20 + (int)ice3AllSpotRequests), battleOrderingTable + 112, 12, ice3AllPacketPointer);
    }
}

/* WHAT IT DOES: Task that draws the ice that spreads on the ground and breaks when the block
 *      falls on it.
 * HOW: The mesh grows from nothing for 18 frames and is drawn whole until frame 36, which is
 *      when the block lands. After that its pieces are drawn one by one. The task ends on frame
 *      50.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0049C654 ff7 RunIce3AllGroundIce */
void RunIce3AllGroundIce(void)
{
    int matrix[4];
    int ownMatrixPlace[2];
    int thisMatrixPlaceZ[2];
    ShownEffectTask *task;
    PieceDrawWork *meshWork;
    s16 curAngles[2];
    s16 turnZ;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;
    int thisFadeLevel;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    curAngles[0] = 0;
    curAngles[1] = 0;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)curAngles, (PsxTurnMatrix *)matrix);
    *(int *)((char *)ownMatrixPlace + 2) = task->x;
    *(int *)((char *)ownMatrixPlace + 6) = task->y;
    *(int *)((char *)thisMatrixPlaceZ + 2) = task->z;
    scaleZ = task->stepZ;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    meshWork = (PieceDrawWork *)GetScratchpad(0);
    meshWork->model = (DrawingList *)ice3AllGroundMesh;
    meshWork->orderingTable = battleOrderingTable + 112;
    meshWork->depthShift = 12;
    meshWork->packet = (PsxFacePacket *)GetPrimitiveBuffer();
    meshWork->textureBits = 0;
    PsxSetFarColour(0, 0, 0);
    SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(0, ice3AllSet));
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(1, ice3AllSet));
    if (task->frame < 36) {
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
        PsxSetRotMatrix((PsxTurnMatrix *)matrix);
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
        UpdateGteMatrices();
        thisFadeLevel = 0;
        ice3AllPacketPointer = DrawIce3AllMesh(meshWork, thisFadeLevel);
    } else {
        UpdateGteMatrices();
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)((int)meshWork + 52));
        meshWork->pieces = (FlyingPiece *)ice3AllGroundPieces;
        ice3AllPacketPointer = DrawIce3AllPieces(meshWork, 0);
    }
    if (task->frame >= 50) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (task->frame < 18) {
            task->stepZ += task->valueB;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws a whole mesh of ice.
 * HOW: Finds the lists of faces behind the points of the mesh, takes the texture page from the
 *      first word and draws the four kinds of faces in their order.
 * Entry: the work area and how far the colours go to black.
 * Exit: the next free packet. */
/* @implements 0x0049C84E ff7 DrawIce3AllMesh */
PsxTexturedPacket *DrawIce3AllMesh(PieceDrawWork *work, int fade)
{
    int points;
    int *faces;

    points = (int)work->model + 4;
    faces = (int *)(points + *(int *)work->model);
    work->facing = *faces & ~0xffff;
    faces = DrawIce3AllTexturedTriangles(work, points, faces, fade);
    faces = DrawIce3AllTexturedQuads(work, points, faces, fade);
    faces = DrawIce3AllShadedTriangles(work, points, faces, fade);
    faces = DrawIce3AllShadedQuads(work, points, faces, fade);
    return (PsxTexturedPacket *)work->packet;
}

/* WHAT IT DOES: Draws the textured triangles of a whole mesh of ice.
 * HOW: Copies the corners to the work area and transforms them. The grey of the face goes to
 *      the far colour by the fade; its high byte gives the way of blending. The packet is built
 *      again and again in the same place.
 * Entry: the work area, the points of the mesh, the list of faces and the fade.
 * Exit: the place behind the faces. */
/* @implements 0x0049C8F2 ff7 DrawIce3AllTexturedTriangles */
int *DrawIce3AllTexturedTriangles(PieceDrawWork *work, int points, int *faces, int fade)
{
    int myFaceCount;
    int unusedHeld[2];
    int index;
    PsxFaceBytes *triangle;
    Ice3AllTexturedTriangle *faceWords;
    int theDepthShift;
    int brightness;

    myFaceCount = *faces & 0xffff;
    theDepthShift = 14 - work->depthShift;
    faceWords = (Ice3AllTexturedTriangle *)((int)faces + 4);
    triangle = (PsxFaceBytes *)work->packet;
    for (index = 0; index < myFaceCount; index++, faceWords++) {
        *(Block8 *)((char *)work + 184) = *(Block8 *)((char *)points + faceWords->cornerA);
        *(Block8 *)((char *)work + 192) = *(Block8 *)((char *)points + faceWords->cornerB);
        *(Block8 *)((char *)work + 200) = *(Block8 *)((char *)points + faceWords->cornerC);
        GteLoadVertices((ScratchCorners *)((int)work + 184), (TracedPoint *)((int)work + 192), (TracedPoint *)((int)work + 200));
        GteTransformTriangle();
        triangle->tag = triangle->tag & 0xffffff | 0x7000000;
        triangle->uv1 = faceWords->uvPage | work->facing;
        triangle->uv0 = faceWords->uvPalette;
        triangle->uv2 = faceWords->uvThird;
        GteStoreFacing((int *)((int)work + 24));
        if (work->facingFlag > 0) {
            GteStoreAverageDepth((int *)((int)work + 32));
            brightness = faceWords->greyAndBlend & 0xff;
            work->fadeStart = brightness << 16 | brightness * 256 | brightness;
            PsxDpqColour((ColourBytes *)((int)work + 40), fade, (ColourBytes *)((int)triangle + 4));
            triangle->code = faceWords->greyAndBlend >> 8 | 0x24;
            DrawPsxPrimitive((PsxPacket *)triangle);
        }
    }
    return (int *)faceWords;
}

/* WHAT IT DOES: Draws the textured quads of a whole mesh of ice.
 * HOW: As with the triangles, but the fourth corner is transformed after the other three. The
 *      packet is built again and again in the same place.
 * Entry: the work area, the points of the mesh, the list of faces and the fade.
 * Exit: the place behind the faces; the packet is kept in the work area. */
/* @implements 0x0049CAB7 ff7 DrawIce3AllTexturedQuads */
int *DrawIce3AllTexturedQuads(PieceDrawWork *work, int points, int *faces, int fade)
{
    int theFaceCount;
    int notUsed[2];
    int i;
    PsxFaceBytes *curPacket;
    Ice3AllTexturedQuad *faceWords;
    int theDepthShift;
    int brightness;

    theFaceCount = *faces & 0xffff;
    theDepthShift = 14 - work->depthShift;
    faceWords = (Ice3AllTexturedQuad *)((int)faces + 4);
    curPacket = (PsxFaceBytes *)work->packet;
    for (i = 0; i < theFaceCount; i++, faceWords++) {
        *(Block8 *)((char *)work + 184) = *(Block8 *)((char *)points + faceWords->cornerA);
        *(Block8 *)((char *)work + 192) = *(Block8 *)((char *)points + faceWords->cornerB);
        *(Block8 *)((char *)work + 200) = *(Block8 *)((char *)points + faceWords->cornerC);
        *(Block8 *)((char *)work + 208) = *(Block8 *)((char *)points + faceWords->cornerD);
        GteLoadVertices((ScratchCorners *)((int)work + 184), (TracedPoint *)((int)work + 192), (TracedPoint *)((int)work + 200));
        GteTransformTriangle();
        curPacket->tag = curPacket->tag & 0xffffff | 0x9000000;
        curPacket->uv1 = faceWords->uvPage | work->facing;
        curPacket->uv0 = faceWords->uvPalette;
        curPacket->uv2 = faceWords->uvThird;
        curPacket->uv3 = faceWords->uvFourth;
        GteStoreFacing((int *)((int)work + 24));
        if (work->facingFlag > 0) {
            GteLoadVertex3((ScratchCorners *)((int)work + 208));
            GteTransformVertex3();
            GteStoreAverageDepth((int *)((int)work + 32));
            brightness = faceWords->greyAndBlend & 0xff;
            work->fadeStart = brightness << 16 | brightness * 256 | brightness;
            PsxDpqColour((ColourBytes *)((int)work + 40), fade, (ColourBytes *)((int)curPacket + 4));
            curPacket->code = faceWords->greyAndBlend >> 8 | 0x2c;
            DrawPsxPrimitive((PsxPacket *)curPacket);
        }
    }
    work->packet = (PsxFacePacket *)curPacket;
    return (int *)faceWords;
}

/* WHAT IT DOES: Draws the shaded triangles of a whole mesh of ice.
 * HOW: Copies the corners to the work area and transforms them. The three colours go to the far
 *      colour by the fade; the high byte of the first gives the way of blending. The packet is
 *      built again and again in the same place.
 * Entry: the work area, the points of the mesh, the list of faces and the fade.
 * Exit: the place behind the faces. */
/* @implements 0x0049CCD0 ff7 DrawIce3AllShadedTriangles */
int *DrawIce3AllShadedTriangles(PieceDrawWork *work, int points, int *faces, int fade)
{
    int theFaceCount;
    int notUsed;
    int i;
    PsxPacket *curPacket;
    Ice3AllTexturedTriangle *faceWords;
    int shift;

    theFaceCount = *faces;
    shift = 14 - work->depthShift;
    faceWords = (Ice3AllTexturedTriangle *)((int)faces + 4);
    curPacket = (PsxPacket *)work->packet;
    for (i = 0; i < theFaceCount; i++, *(int *)&faceWords += 20) {
        *(Block8 *)((char *)work + 184) = *(Block8 *)((char *)points + faceWords->cornerA);
        *(Block8 *)((char *)work + 192) = *(Block8 *)((char *)points + faceWords->cornerB);
        *(Block8 *)((char *)work + 200) = *(Block8 *)((char *)points + faceWords->cornerC);
        GteLoadVertices((ScratchCorners *)((int)work + 184), (TracedPoint *)((int)work + 192), (TracedPoint *)((int)work + 200));
        GteTransformTriangle();
        GteStoreFacing((int *)((int)work + 24));
        if (work->facingFlag > 0) {
            GteStoreAverageDepth((int *)((int)work + 32));
            PsxDpqColour3((ColourBytes *)((int)faceWords + 8), (ColourBytes *)((int)faceWords + 12), (ColourBytes *)((int)faceWords + 16), fade, (ColourBytes *)((int)curPacket + 4), (ColourBytes *)((int)curPacket + 12), (ColourBytes *)((int)curPacket + 20));
            curPacket->tag = curPacket->tag & 0xffffff | 0x6000000;
            curPacket->code = faceWords->uvPalette >> 24 | 0x30;
            DrawPsxPrimitive(curPacket);
        }
    }
    return (int *)faceWords;
}

/* WHAT IT DOES: Draws the shaded quads of a whole mesh of ice.
 * HOW: As with the triangles, but with four corners and four colours. The packet is built again
 *      and again in the same place.
 * Entry: the work area, the points of the mesh, the list of faces and the fade.
 * Exit: the place behind the faces. */
/* @implements 0x0049CE4E ff7 DrawIce3AllShadedQuads */
int *DrawIce3AllShadedQuads(PieceDrawWork *work, int points, int *faces, int fade)
{
    int theFaceCount;
    int notUsed;
    int i;
    PsxPacket *curPacket;
    Ice3AllShadedQuad *faceWords;
    int shift;

    theFaceCount = *faces & 0xffff;
    shift = 14 - work->depthShift;
    faceWords = (Ice3AllShadedQuad *)((int)faces + 4);
    curPacket = (PsxPacket *)work->packet;
    for (i = 0; i < theFaceCount; i++, faceWords += 2) {
        *(Block8 *)((char *)work + 184) = *(Block8 *)((char *)points + faceWords->cornerA);
        *(Block8 *)((char *)work + 192) = *(Block8 *)((char *)points + faceWords->cornerB);
        *(Block8 *)((char *)work + 200) = *(Block8 *)((char *)points + faceWords->cornerC);
        *(Block8 *)((char *)work + 208) = *(Block8 *)((char *)points + faceWords->cornerD);
        GteLoadVertices((ScratchCorners *)((int)work + 184), (TracedPoint *)((int)work + 192), (TracedPoint *)((int)work + 200));
        GteTransformTriangle();
        GteStoreFacing((int *)((int)work + 24));
        if (work->facingFlag > 0) {
            GteLoadVertex3((ScratchCorners *)((int)work + 208));
            GteTransformVertex3();
            GteStoreAverageDepth((int *)((int)work + 32));
            PsxDpqColour3((ColourBytes *)((int)faceWords + 8), (ColourBytes *)((int)faceWords + 12), (ColourBytes *)((int)faceWords + 16), fade, (ColourBytes *)((int)curPacket + 4), (ColourBytes *)((int)curPacket + 12), (ColourBytes *)((int)curPacket + 20));
            PsxDpqColour((ColourBytes *)((int)faceWords + 20), fade, (ColourBytes *)((int)curPacket + 28));
            curPacket->tag = curPacket->tag & 0xffffff | 0x8000000;
            curPacket->code = faceWords->colourA >> 24 | 0x38;
            DrawPsxPrimitive(curPacket);
        }
    }
    return (int *)faceWords;
}

/* WHAT IT DOES: Moves and draws a mesh of ice as single pieces.
 * HOW: Finds the lists of faces behind the points of the mesh, takes the texture page from the
 *      first word and draws the four kinds of pieces in their order. The records of the pieces
 *      stand in the same order.
 * Entry: the work area with the first record, and a fade that is not used.
 * Exit: the next free packet. */
/* @implements 0x0049D02B ff7 DrawIce3AllPieces */
PsxTexturedPacket *DrawIce3AllPieces(PieceDrawWork *work, int fade)
{
    int points;
    int *faces;

    points = (int)work->model + 4;
    faces = (int *)(points + *(int *)work->model);
    work->facing = *faces & ~0xffff;
    faces = DrawIce3AllTexturedTrianglePieces(work, points, faces, fade);
    faces = DrawIce3AllTexturedQuadPieces(work, points, faces, fade);
    faces = DrawIce3AllShadedTrianglePieces(work, points, faces, fade);
    faces = DrawIce3AllShadedQuadPieces(work, points, faces, fade);
    return (PsxTexturedPacket *)work->packet;
}

/* WHAT IT DOES: Moves and draws the pieces of ice that are textured triangles.
 * HOW: Takes the corners from the middle of the piece, which stands in its record. The piece
 *      turns about x and z and flies; the fall grows by a sixteenth each frame. Each piece gets
 *      its own matrix from its turn and its place. A piece whose projection fails is marked and
 *      left out from then on; on the PC that flag is always 0. All pieces have the same grey
 *      and are blended. Nothing moves while the battle is paused.
 * Entry: the work area, the points of the mesh, the list of faces and a fade that is not used.
 * Exit: the place behind the faces; the next record is kept in the work area. */
/* @implements 0x0049D0CF ff7 DrawIce3AllTexturedTrianglePieces */
int *DrawIce3AllTexturedTrianglePieces(PieceDrawWork *work, int points, int *faces, int fade)
{
    int myFaceCount;
    int unusedHeld[2];
    int index;
    PsxFacePacket *triangle;
    Ice3AllTriangleShape *faceWords;
    int theDepthShift;
    FlyingPiece *record;
    int unused;

    myFaceCount = *faces & 0xffff;
    theDepthShift = 14 - work->depthShift;
    faceWords = (Ice3AllTriangleShape *)((int)faces + 4);
    record = work->pieces;
    triangle = work->packet;
    for (index = 0; index < myFaceCount; index++, faceWords++, record++) {
        if (record->gone) {
            continue;
        }
        *(Block8 *)((char *)work + 216) = *(Block8 *)record;
        *(Block8 *)((char *)work + 184) = *(Block8 *)((char *)points + faceWords->cornerA);
        work->corner1Y -= work->pivotX;
        work->corner1Z -= work->pivotY;
        work->corner1Pad -= work->pivotZ;
        *(Block8 *)((char *)work + 192) = *(Block8 *)((char *)points + faceWords->cornerB);
        work->corner2Y -= work->pivotX;
        work->corner2Z -= work->pivotY;
        work->corner2Pad -= work->pivotZ;
        *(Block8 *)((char *)work + 200) = *(Block8 *)((char *)points + faceWords->cornerC);
        work->corner3Y -= work->pivotX;
        work->corner3Z -= work->pivotY;
        work->corner3Pad -= work->pivotZ;
        work->offsetC = work->pivotX + record->shiftX;
        work->offsetD = work->pivotY + record->shiftY;
        work->scaleA = work->pivotZ + record->shiftZ;
        if (!battlePaused) {
            record->turnX += record->spinX;
            record->turnZ += record->spinZ;
            record->shiftX += record->speedX;
            record->shiftY += record->speedY;
            record->shiftZ += record->speedZ;
            record->speedY += record->fall;
            record->fall += record->fall >> 4;
        }
        PsxRotMatrix((EffectScratchVector *)((int)record + 8), (PsxTurnMatrix *)((int)work + 82));
        PsxCompMatrix((PsxMatrix *)((int)work + 52), (char *)((int)work + 82), (PsxMatrixNode *)((int)work + 82));
        PsxSetRotMatrix((PsxTurnMatrix *)((int)work + 82));
        PsxSetTransMatrix((PsxMatrixNode *)((int)work + 82));
        UpdateGteMatrices();
        GteLoadVertices((ScratchCorners *)((int)work + 184), (TracedPoint *)((int)work + 192), (TracedPoint *)((int)work + 200));
        GteTransformTriangle();
        triangle->tag = triangle->tag & 0xffffff | 0x7000000;
        triangle->colour = 0x26686868;
        triangle->uv1 = faceWords->uvPage | work->facing;
        triangle->uv0 = faceWords->uvPalette;
        GteStoreFlag((int *)((int)work + 36));
        if (work->pieceIndex & 0x60000) {
            record->gone = 1;
            continue;
        }
        triangle->uv2 = faceWords->uvThird;
        GteStoreFacing((int *)((int)work + 24));
        if (work->facingFlag) {
            GteStoreAverageDepth((int *)((int)work + 32));
            DrawPsxPrimitive((PsxPacket *)triangle);
        }
    }
    work->pieces = record;
    return (int *)faceWords;
}

/* WHAT IT DOES: Moves and draws the pieces of ice that are textured quads.
 * HOW: Takes the corners from the middle of the piece, which stands in its record. The piece
 *      turns about x and z and flies; the fall grows by a sixteenth each frame. Each piece gets
 *      its own matrix from its turn and its place. A piece whose projection fails is marked and
 *      left out from then on; on the PC that flag is always 0. All pieces have the same grey
 *      and are blended. The fourth corner is transformed after the others. Nothing moves while
 *      the battle is paused.
 * Entry: the work area, the points of the mesh, the list of faces and a fade that is not used.
 * Exit: the place behind the faces; the next record is kept in the work area. */
/* @implements 0x0049D508 ff7 DrawIce3AllTexturedQuadPieces */
int *DrawIce3AllTexturedQuadPieces(PieceDrawWork *work, int points, int *faces, int fade)
{
    int theFaceCount;
    int notUsed[2];
    int i;
    PsxFacePacket *curPacket;
    Ice3AllQuadShape *faceWords;
    int theDepthShift;
    FlyingPiece *record;
    int unused;

    theFaceCount = *faces;
    theDepthShift = 14 - work->depthShift;
    faceWords = (Ice3AllQuadShape *)((int)faces + 4);
    record = work->pieces;
    curPacket = work->packet;
    for (i = 0; i < theFaceCount; i++, faceWords++, record++) {
        if (record->gone) {
            continue;
        }
        *(Block8 *)((char *)work + 216) = *(Block8 *)record;
        *(Block8 *)((char *)work + 184) = *(Block8 *)((char *)points + faceWords->cornerA);
        work->corner1Y -= work->pivotX;
        work->corner1Z -= work->pivotY;
        work->corner1Pad -= work->pivotZ;
        *(Block8 *)((char *)work + 192) = *(Block8 *)((char *)points + faceWords->cornerB);
        work->corner2Y -= work->pivotX;
        work->corner2Z -= work->pivotY;
        work->corner2Pad -= work->pivotZ;
        *(Block8 *)((char *)work + 200) = *(Block8 *)((char *)points + faceWords->cornerC);
        work->corner3Y -= work->pivotX;
        work->corner3Z -= work->pivotY;
        work->corner3Pad -= work->pivotZ;
        *(Block8 *)((char *)work + 208) = *(Block8 *)((char *)points + faceWords->cornerD);
        work->centerY -= work->pivotX;
        work->centerZ -= work->pivotY;
        work->centrePad -= work->pivotZ;
        work->offsetC = work->pivotX + record->shiftX;
        work->offsetD = work->pivotY + record->shiftY;
        work->scaleA = work->pivotZ + record->shiftZ;
        if (!battlePaused) {
            record->turnX += record->spinX;
            record->turnZ += record->spinZ;
            record->shiftX += record->speedX;
            record->shiftY += record->speedY;
            record->shiftZ += record->speedZ;
            record->speedY += record->fall;
            record->fall += record->fall >> 4;
        }
        PsxRotMatrix((EffectScratchVector *)((int)record + 8), (PsxTurnMatrix *)((int)work + 82));
        PsxCompMatrix((PsxMatrix *)((int)work + 52), (char *)((int)work + 82), (PsxMatrixNode *)((int)work + 82));
        PsxSetRotMatrix((PsxTurnMatrix *)((int)work + 82));
        PsxSetTransMatrix((PsxMatrixNode *)((int)work + 82));
        UpdateGteMatrices();
        GteLoadVertices((ScratchCorners *)((int)work + 184), (TracedPoint *)((int)work + 192), (TracedPoint *)((int)work + 200));
        GteTransformTriangle();
        curPacket->tag = curPacket->tag & 0xffffff | 0x9000000;
        curPacket->colour = 0x2e686868;
        curPacket->uv1 = faceWords->uvPage | work->facing;
        curPacket->uv0 = faceWords->uvPalette;
        GteStoreFlag((int *)((int)work + 36));
        if (work->pieceIndex & 0x60000) {
            record->gone = 1;
            continue;
        }
        curPacket->uv2 = faceWords->uvThird;
        curPacket->uv3 = faceWords->uvFourth;
        GteStoreFacing((int *)((int)work + 24));
        if (work->facingFlag) {
            GteLoadVertex3((ScratchCorners *)((int)work + 208));
            GteTransformVertex3();
            GteStoreAverageDepth((int *)((int)work + 32));
            DrawPsxPrimitive((PsxPacket *)curPacket);
        }
    }
    work->pieces = record;
    return (int *)faceWords;
}

/* WHAT IT DOES: Moves and draws the pieces of ice that are shaded triangles.
 * HOW: Takes the corners from the middle of the piece, which stands in its record. The piece
 *      turns about x and z and flies; the fall grows by a sixteenth each frame. Each piece gets
 *      its own matrix from its turn and its place. A piece whose projection fails is marked and
 *      left out from then on; on the PC that flag is always 0. The three colours come from the
 *      face and the pieces are blended. Nothing moves while the battle is paused.
 * Entry: the work area, the points of the mesh, the list of faces and a fade that is not used.
 * Exit: the place behind the faces; the next record is kept in the work area. */
/* @implements 0x0049D9DC ff7 DrawIce3AllShadedTrianglePieces */
int *DrawIce3AllShadedTrianglePieces(PieceDrawWork *work, int points, int *faces, int fade)
{
    int theFaceCount;
    int notUsed;
    int i;
    PsxFacePacket *curPacket;
    Ice3AllShadedTriangleShape *faceWords;
    int shift;
    FlyingPiece *piece;

    theFaceCount = *faces;
    shift = 14 - work->depthShift;
    faceWords = (Ice3AllShadedTriangleShape *)((int)faces + 4);
    piece = work->pieces;
    curPacket = work->packet;
    for (i = 0; i < theFaceCount; i++, faceWords++, piece++) {
        if (piece->gone) {
            continue;
        }
        *(Block8 *)((char *)work + 216) = *(Block8 *)piece;
        *(Block8 *)((char *)work + 184) = *(Block8 *)((char *)points + faceWords->cornerA);
        work->corner1Y -= work->pivotX;
        work->corner1Z -= work->pivotY;
        work->corner1Pad -= work->pivotZ;
        *(Block8 *)((char *)work + 192) = *(Block8 *)((char *)points + faceWords->cornerB);
        work->corner2Y -= work->pivotX;
        work->corner2Z -= work->pivotY;
        work->corner2Pad -= work->pivotZ;
        *(Block8 *)((char *)work + 200) = *(Block8 *)((char *)points + faceWords->cornerC);
        work->corner3Y -= work->pivotX;
        work->corner3Z -= work->pivotY;
        work->corner3Pad -= work->pivotZ;
        work->offsetC = work->pivotX + piece->shiftX;
        work->offsetD = work->pivotY + piece->shiftY;
        work->scaleA = work->pivotZ + piece->shiftZ;
        if (!battlePaused) {
            piece->turnX += piece->spinX;
            piece->turnZ += piece->spinZ;
            piece->shiftX += piece->speedX;
            piece->shiftY += piece->speedY;
            piece->shiftZ += piece->speedZ;
            piece->speedY += piece->fall;
            piece->fall += piece->fall >> 4;
        }
        PsxRotMatrix((EffectScratchVector *)((int)piece + 8), (PsxTurnMatrix *)((int)work + 82));
        PsxCompMatrix((PsxMatrix *)((int)work + 52), (char *)((int)work + 82), (PsxMatrixNode *)((int)work + 82));
        PsxSetRotMatrix((PsxTurnMatrix *)((int)work + 82));
        PsxSetTransMatrix((PsxMatrixNode *)((int)work + 82));
        UpdateGteMatrices();
        GteLoadVertices((ScratchCorners *)((int)work + 184), (TracedPoint *)((int)work + 192), (TracedPoint *)((int)work + 200));
        GteTransformTriangle();
        curPacket->colour = faceWords->colourA;
        curPacket->uv0 = faceWords->colourB;
        curPacket->uv1 = faceWords->colourC;
        curPacket->tag = curPacket->tag & 0xffffff | 0x6000000;
        *(u8 *)((char *)curPacket + 7) = 50;
        GteStoreFlag((int *)((int)work + 36));
        if (work->pieceIndex & 0x60000) {
            piece->gone = 1;
            continue;
        }
        GteStoreFacing((int *)((int)work + 24));
        if (work->facingFlag) {
            GteStoreAverageDepth((int *)((int)work + 32));
            DrawPsxPrimitive((PsxPacket *)curPacket);
        }
    }
    work->pieces = piece;
    return (int *)faceWords;
}

/* WHAT IT DOES: Moves and draws the pieces of ice that are shaded quads.
 * HOW: Takes the corners from the middle of the piece, which stands in its record. The piece
 *      turns about x and z and flies; the fall grows by a sixteenth each frame. Each piece gets
 *      its own matrix from its turn and its place. A piece whose projection fails is marked and
 *      left out from then on; on the PC that flag is always 0. The four colours come from the
 *      face and the pieces are blended. The fourth corner is transformed after the others.
 *      Nothing moves while the battle is paused.
 * Entry: the work area, the points of the mesh, the list of faces and a fade that is not used.
 * Exit: the place behind the faces; the next record is kept in the work area. */
/* @implements 0x0049DE02 ff7 DrawIce3AllShadedQuadPieces */
int *DrawIce3AllShadedQuadPieces(PieceDrawWork *work, int points, int *faces, int fade)
{
    int theFaceCount;
    int notUsed;
    int i;
    PsxShadedQuad *curPacket;
    Ice3AllShadedQuadShape *faceWords;
    int shift;
    FlyingPiece *piece;

    theFaceCount = *faces;
    shift = 14 - work->depthShift;
    faceWords = (Ice3AllShadedQuadShape *)((int)faces + 4);
    piece = work->pieces;
    curPacket = (PsxShadedQuad *)work->packet;
    for (i = 0; i < theFaceCount; i++, faceWords++, piece++) {
        if (piece->gone) {
            continue;
        }
        *(Block8 *)((char *)work + 216) = *(Block8 *)piece;
        *(Block8 *)((char *)work + 184) = *(Block8 *)((char *)points + faceWords->cornerA);
        work->corner1Y -= work->pivotX;
        work->corner1Z -= work->pivotY;
        work->corner1Pad -= work->pivotZ;
        *(Block8 *)((char *)work + 192) = *(Block8 *)((char *)points + faceWords->cornerB);
        work->corner2Y -= work->pivotX;
        work->corner2Z -= work->pivotY;
        work->corner2Pad -= work->pivotZ;
        *(Block8 *)((char *)work + 200) = *(Block8 *)((char *)points + faceWords->cornerC);
        work->corner3Y -= work->pivotX;
        work->corner3Z -= work->pivotY;
        work->corner3Pad -= work->pivotZ;
        *(Block8 *)((char *)work + 208) = *(Block8 *)((char *)points + faceWords->cornerD);
        work->centerY -= work->pivotX;
        work->centerZ -= work->pivotY;
        work->centrePad -= work->pivotZ;
        work->offsetC = work->pivotX + piece->shiftX;
        work->offsetD = work->pivotY + piece->shiftY;
        work->scaleA = work->pivotZ + piece->shiftZ;
        if (!battlePaused) {
            piece->turnX += piece->spinX;
            piece->turnZ += piece->spinZ;
            piece->shiftX += piece->speedX;
            piece->shiftY += piece->speedY;
            piece->shiftZ += piece->speedZ;
            piece->speedY += piece->fall;
            piece->fall += piece->fall >> 4;
        }
        PsxRotMatrix((EffectScratchVector *)((int)piece + 8), (PsxTurnMatrix *)((int)work + 82));
        PsxCompMatrix((PsxMatrix *)((int)work + 52), (char *)((int)work + 82), (PsxMatrixNode *)((int)work + 82));
        PsxSetRotMatrix((PsxTurnMatrix *)((int)work + 82));
        PsxSetTransMatrix((PsxMatrixNode *)((int)work + 82));
        UpdateGteMatrices();
        GteLoadVertices((ScratchCorners *)((int)work + 184), (TracedPoint *)((int)work + 192), (TracedPoint *)((int)work + 200));
        GteTransformTriangle();
        curPacket->colour0 = faceWords->colourA;
        curPacket->colour1 = faceWords->colourB;
        curPacket->colour2 = faceWords->colourC;
        curPacket->colour3 = faceWords->colourD;
        curPacket->tag = curPacket->tag & 0xffffff | 0x8000000;
        *(u8 *)((char *)curPacket + 7) = 58;
        GteStoreFlag((int *)((int)work + 36));
        if (work->pieceIndex & 0x60000) {
            piece->gone = 1;
            continue;
        }
        GteStoreFacing((int *)((int)work + 24));
        if (work->facingFlag) {
            GteLoadVertex3((ScratchCorners *)((int)work + 208));
            GteTransformVertex3();
            GteStoreAverageDepth((int *)((int)work + 32));
            DrawPsxPrimitive((PsxPacket *)curPacket);
        }
    }
    work->pieces = piece;
    return (int *)faceWords;
}

/* WHAT IT DOES: Task of the great block of ice that falls on the targets and breaks.
 * HOW: It starts 6000 units over its place and falls 3000 a frame for 2 frames. From frame 2
 *      its pieces are drawn one by one. The task ends on frame 16.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0049E2C6 ff7 RunIce3AllBlock */
void RunIce3AllBlock(void)
{
    int matrix[4];
    int ownMatrixPlace[2];
    int thisMatrixPlaceZ[2];
    ShownEffectTask *task;
    PieceDrawWork *meshWork;
    s16 curAngles[2];
    s16 turnZ;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;
    int thisFadeLevel;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    curAngles[0] = 0;
    curAngles[1] = 0;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)curAngles, (PsxTurnMatrix *)matrix);
    *(int *)((char *)ownMatrixPlace + 2) = task->x;
    *(int *)((char *)ownMatrixPlace + 6) = task->y + task->valueC;
    *(int *)((char *)thisMatrixPlaceZ + 2) = task->z;
    scaleZ = task->stepZ;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    meshWork = (PieceDrawWork *)GetScratchpad(0);
    meshWork->model = (DrawingList *)ice3AllBlockMesh;
    meshWork->orderingTable = battleOrderingTable + 112;
    meshWork->depthShift = 12;
    meshWork->packet = (PsxFacePacket *)GetPrimitiveBuffer();
    meshWork->textureBits = 0;
    PsxSetFarColour(0, 0, 0);
    SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(0, ice3AllSet));
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(1, ice3AllSet));
    if (task->frame < 2) {
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
        PsxSetRotMatrix((PsxTurnMatrix *)matrix);
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
        UpdateGteMatrices();
        thisFadeLevel = 0;
        ice3AllPacketPointer = DrawIce3AllMesh(meshWork, thisFadeLevel);
    } else {
        UpdateGteMatrices();
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)((int)meshWork + 52));
        meshWork->pieces = (FlyingPiece *)ice3AllBlockPieces;
        ice3AllPacketPointer = DrawIce3AllPieces(meshWork, 0);
    }
    if (task->frame >= 16) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (task->frame < 2) {
            task->valueC += task->stepC;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Task of the wave that spreads over the ground when the block lands.
 * HOW: A model laid flat grows by a fixed step each frame. It fades from frame 4 by 512 a frame
 *      and ends on frame 12.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0049E4C8 ff7 RunIce3AllWave */
void RunIce3AllWave(void)
{
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    ShownEffectTask *theTask;
    s16 curTurn[2];
    s16 turnZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    theTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    curTurn[0] = 0xfc00;
    curTurn[1] = 0;
    turnZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)curTurn, (PsxMatrix *)matrix);
    *(int *)((char *)placeXY + 2) = theTask->x;
    *(int *)((char *)placeXY + 6) = theTask->y;
    *(int *)((char *)placeZ + 2) = theTask->z;
    scaleZ = theTask->stepZ;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(7, ice3AllSet);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (theTask->frame >= 4) {
        request->fade = (theTask->frame - 4) * 512;
    }
    PsxSetFarColour(0, 0, 0);
    ice3AllPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, ice3AllPacketPointer);
    if (theTask->frame >= 12) {
        theTask->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        theTask->stepZ += theTask->valueB;
        theTask->frame++;
    }
}

/* WHAT IT DOES: Task that lets six groups of six shards fly in on the middle of the targets and
 *      flashes the screen.
 * HOW: The groups start on frames 1, 2, 3, 7, 9 and 10; tables give their angles and the length
 *      of the flight. Each shard starts 4000 to 5999 units out. The first three groups fade
 *      after they arrive, the others stay until frame 24. On frame 24 the screen gets dark in
 *      one frame, on frame 26 it begins to get light again and the task ends. It stops while
 *      the battle is paused.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0049E663 ff7 RunIce3AllShards */
void RunIce3AllShards(void)
{
    int theShardScale;
    ShownEffectTask *task;
    MovingEffectTask *shard;
    int group;
    int theI;
    int size;

    if (battlePaused) {
    } else {
        task = (ShownEffectTask *)&effectTasks[currentEffectTask];
        group = task->stepD;
        if (task->frame == ice3AllGroupStartFrames[group] && group < 6) {
            size = task->stepZ;
            if (size > 1000) {
                size = 1000;
            }
            theShardScale = (size << 12) / 0x4e2;
            for (theI = 0; theI < 6; theI++) {
                if (group < 3) {
                    shard = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunIce3AllShard)];
                    shard->valueC = rand() % 0x7d0 + 0xfa0;
                    shard->valueD = ice3AllGroupFlightFrames[group] + (shard->valueC & 3);
                    shard->stepC = shard->valueC / shard->valueD;
                } else {
                    shard = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunIce3AllStuckShard)];
                    shard->valueC = rand() % 0x7d0 + 0xfa0;
                    shard->stepC = shard->valueC / (ice3AllGroupFlightFrames[group] + (shard->valueC & 3));
                    shard->valueD = 24 - ice3AllGroupStartFrames[group];
                }
                *(Block8 *)((char *)shard + 4) = *(Block8 *)((char *)task + 4);
                shard->stepX = ice3AllShardTurnsX[theI] + ice3AllGroupTurnsX[group];
                shard->stepY = ice3AllShardTurnsY[theI] + ice3AllGroupTurnsY[group];
                shard->stepZ = theShardScale;
            }
            group++;
            task->stepD = group;
        }
        if (task->frame == 24) {
            FadeScreenToWhite(1);
        } else if (task->frame == 26) {
            FadeScreenFromWhite(4);
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Task of a shard of ice that flies to the middle of the effect and stays there
 *      until all shards vanish together.
 * HOW: The shard is turned by two angles and stands at a distance along its own length. The
 *      distance shrinks by a fixed step down to 0. The task ends at a frame given by the
 *      starter.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0049E8AA ff7 RunIce3AllStuckShard */
void RunIce3AllStuckShard(void)
{
    s16 thisAngles[2];
    s16 angleZ;
    MovingEffectTask *task;
    s16 reachHere[2];
    s16 reachZ;
    int notUsed[8];
    int curMatrix[4];
    int matrixPlaceXRoom[1];
    int matrixPlaceYZ[2];
    int unused[3];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    thisAngles[0] = task->stepX;
    thisAngles[1] = task->stepY;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)thisAngles, (PsxMatrix *)curMatrix);
    reachHere[0] = 0;
    reachHere[1] = -task->valueC;
    reachZ = 0;
    PsxApplyMatrix((PsxMatrix *)curMatrix, (EffectScratchVector *)reachHere, (PsxVectorResult *)((char *)matrixPlaceXRoom + 2));
    *(int *)((char *)matrixPlaceXRoom + 2) += task->x;
    *(int *)((char *)matrixPlaceYZ + 2) += task->y;
    *(int *)((char *)matrixPlaceYZ + 6) += task->z;
    scaleZ = task->stepZ;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)curMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)curMatrix, (PsxMatrixNode *)curMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(6, ice3AllSet);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    ice3AllPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, ice3AllPacketPointer);
    if (task->frame >= task->valueD) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->valueC -= task->stepC;
        if (task->valueC < 0) {
            task->valueC = 0;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Task of a shard of ice that flies to the middle of the effect and fades there.
 * HOW: The shard is turned by two angles and stands at a distance along its own length. The
 *      distance shrinks by a fixed step down to 0. When the flight is over it fades by 21 of
 *      128 a frame, and the task ends 6 frames later.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0049EA76 ff7 RunIce3AllShard */
void RunIce3AllShard(void)
{
    s16 thisAngles[2];
    s16 angleZ;
    MovingEffectTask *task;
    s16 reachHere[2];
    s16 reachZ;
    int notUsed[8];
    int curMatrix[4];
    int matrixPlaceXRoom[1];
    int matrixPlaceYZ[2];
    int unused[3];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    thisAngles[0] = task->stepX;
    thisAngles[1] = task->stepY;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)thisAngles, (PsxMatrix *)curMatrix);
    reachHere[0] = 0;
    reachHere[1] = -task->valueC;
    reachZ = 0;
    PsxApplyMatrix((PsxMatrix *)curMatrix, (EffectScratchVector *)reachHere, (PsxVectorResult *)((char *)matrixPlaceXRoom + 2));
    *(int *)((char *)matrixPlaceXRoom + 2) += task->x;
    *(int *)((char *)matrixPlaceYZ + 2) += task->y;
    *(int *)((char *)matrixPlaceYZ + 6) += task->z;
    scaleZ = task->stepZ;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)curMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)curMatrix, (PsxMatrixNode *)curMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame >= task->valueD) {
        request->fade -= (task->frame - task->valueD) * 21;
    }
    request->model = GetDrawingOfSet(6, ice3AllSet);
    ice3AllPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, ice3AllPacketPointer);
    if (task->frame >= task->valueD + 6) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->valueC -= task->stepC;
        if (task->valueC < 0) {
            task->valueC = 0;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Task that throws puffs of smoke out of the middle of the targets when the block
 *      breaks.
 * HOW: On frames 1 to 9 it starts eight puffs in any direction to the sides and upwards. A puff
 *      starts a half to three quarters of the scene size away from the middle, counted from the
 *      ground, and flies on in the same direction at 130 to 339 a frame. Its size is chosen by
 *      chance. The task ends on frame 16 and stops while the battle is paused.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0049EC7A ff7 RunIce3AllSmoke */
void RunIce3AllSmoke(void)
{
    EffectTask *thePuff;
    ShownEffectTask *task;
    int notUsed;
    int sizeFactorNow;
    int baseSize;
    int spread;
    int directionXHere;
    int oneAheadY;
    int directionZHere;
    int spareWord;
    int myNearest;
    int distance;
    int theI;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame >= 1 && task->frame <= 9) {
            myNearest = task->stepZ >> 1;
            spread = myNearest >> 1;
            baseSize = 0x2bc0;
            for (theI = 0; theI < 8; theI++) {
                thePuff = &effectTasks[StartEffectTask((int)RunIce3AllPuff)];
                directionXHere = rand() % 0x1000 - 0x800;
                oneAheadY = -(rand() % 0x800);
                directionZHere = rand() % 0x1000 - 0x800;
                PsxVectorNormal((EffectScratchWork *)&directionXHere, (EffectScratchWork *)&directionXHere);
                distance = myNearest + rand() % spread;
                thePuff->x = task->x + (distance * directionXHere >> 12);
                thePuff->y = distance * oneAheadY >> 12;
                thePuff->z = task->z + (distance * directionZHere >> 12);
                *(Block16 *)((char *)thePuff + 12) = *(Block16 *)&directionXHere;
                sizeFactorNow = rand() % 0x1100 + 0xa00;
                thePuff->target = baseSize * sizeFactorNow >> 12;
                thePuff->otherActor = rand() % 210 + 130;
            }
        }
        if (task->frame >= 16) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Task of one puff of smoke that flies along its direction.
 * HOW: The sprite does not face the camera: it is turned so that its upper side points along
 *      the flight. It shows one picture a frame and ends after 7 frames.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0049EE57 ff7 RunIce3AllPuff */
void RunIce3AllPuff(void)
{
    EffectTask *task;
    int theSpeed;
    int unused;
    EffectScratchWork *work;
    int oneAngle;

    task = &effectTasks[currentEffectTask];
    work = (EffectScratchWork *)GetScratchpad(0);
    *(Block16 *)((char *)work + 128) = *(Block16 *)((char *)task + 12);
    oneAngle = AngleBetweenVectors((ScaleWork *)ice3AllUpward, (ScaleWork *)((int)work + 128), (EffectScratchWork *)((int)work + 144));
    BuildAxisAngleMatrix(oneAngle, (PsxMatrix *)((int)work + 82), (EffectScratchWork *)((int)work + 144));
    work->matrixX = task->x;
    work->matrixY = task->y;
    work->matrixZ = task->z;
    work->scaleZ = task->target;
    work->scaleY = work->scaleZ;
    work->scaleX = work->scaleY;
    PsxScaleMatrix((PsxMatrix *)((int)work + 82), (ScaleWork *)((int)work + 112));
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)((int)work + 82), (PsxMatrixNode *)((int)work + 82));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)work + 82));
    PsxSetTransMatrix((PsxMatrixNode *)((int)work + 82));
    ice3AllPuffFrame = task->frame;
    ice3AllPuffAnimation = GetSecondOfSet(4, ice3AllSet);
    ice3AllPuffTexture = GetSpriteOfSet(4, ice3AllSet);
    ice3AllPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&ice3AllPuffAnimation, battleOrderingTable + 112, 12, ice3AllPacketPointer);
    if (task->frame >= 7) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        theSpeed = task->otherActor;
        task->x += theSpeed * work->edgeAY >> 12;
        task->y += theSpeed * work->edgeAZ >> 12;
        task->z += theSpeed * work->edgeAPad >> 12;
        task->frame++;
    }
}

/* WHAT IT DOES: Task that draws a ribbon wound round an axis, with the depth of each corner.
 * HOW: As in Ice3 on a mask of targets: three points turned about the axis again and again, two
 *      quads for each turn, colours that go up and down along the ribbon. The colours fade in
 *      over 6 frames and out from a frame that is kept in valueC; the number of turns grows by
 *      stepX and stays between 2 and stepY, and then the ribbon turns by z a frame. Here the
 *      depth of each corner is read back after the projection and handed to the drawing
 *      function.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0049F07E ff7 RunIce3AllRibbon */
void RunIce3AllRibbon(void)
{
    ScreenPoint *screenCornerHeld;
    ScreenPoint *thisInnerCorner;
    int lowerOldInverse;
    int middle_new_inverse_used;
    int curMiddleOldInverse;
    int depthC;
    int lowerOldDepth;
    int middleNewDepth;
    int middleOldDepth;
    int inverseD;
    int ownUpperOldInverse;
    int upperNewDepthUsed;
    int depthF;
    int lowerNewInverse;
    MovingEffectTask *taskNow;
    int halfCountUsed;
    PsxShadedQuad *lowerQuadKept;
    int segmentCount;
    int segment;
    PsxShadedQuad *myUpperQuad;
    int unusedKept;
    Ice3RibbonWork *workHere;
    int blackness;

    taskNow = (MovingEffectTask *)&effectTasks[currentEffectTask];
    workHere = (Ice3RibbonWork *)GetScratchpad(0);
    myUpperQuad = GetPrimitiveBuffer();
    workHere->ribbonTurnX = 0;
    workHere->ribbonTurnY = taskNow->y;
    workHere->ribbonTurnZ = 0;
    PsxRotMatrix((EffectScratchVector *)workHere, (PsxTurnMatrix *)((int)workHere + 16));
    workHere->ribbonX = ice3AllCentreX;
    workHere->ribbonY = taskNow->x;
    workHere->ribbonZ = ice3AllCentreZ;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)((int)workHere + 16), (PsxMatrixNode *)((int)workHere + 16));
    workHere->pieceTurnX = 0;
    workHere->pieceTurnY = taskNow->stepZ;
    workHere->pieceTurnZ = 0;
    PsxRotMatrix((EffectScratchVector *)((int)workHere + 8), (PsxTurnMatrix *)((int)workHere + 46));
    workHere->middleX = taskNow->valueD;
    workHere->middleY = 0;
    workHere->middleZ = 0;
    workHere->upperX = taskNow->valueD - taskNow->target - taskNow->target;
    workHere->upperY = -taskNow->stepD;
    workHere->upperZ = 0;
    workHere->lowerX = taskNow->valueD - taskNow->target;
    workHere->lowerY = taskNow->stepD;
    workHere->lowerZ = 0;
    workHere->edgeEndColour = ice3AllRibbonEdgeEndColours[taskNow->otherActor];
    workHere->edgePeakColour = ice3AllRibbonEdgePeakColours[taskNow->otherActor];
    workHere->middleEndColour = ice3AllRibbonMiddleEndColours[taskNow->otherActor];
    workHere->middlePeakColour = ice3AllRibbonMiddlePeakColours[taskNow->otherActor];
    if (taskNow->frame >= taskNow->valueC) {
        blackness = 0x1000 / taskNow->stepC * (taskNow->frame - taskNow->valueC);
        PsxSetFarColour(0, 0, 0);
        PsxDpqColour3((ColourBytes *)((int)workHere + 124), (ColourBytes *)((int)workHere + 128), (ColourBytes *)((int)workHere + 132), blackness, (ColourBytes *)((int)workHere + 124), (ColourBytes *)((int)workHere + 128), (ColourBytes *)((int)workHere + 132));
        PsxDpqColour((ColourBytes *)((int)workHere + 136), blackness, (ColourBytes *)((int)workHere + 136));
    } else if (taskNow->frame < 6) {
        blackness = 0x1000 - taskNow->frame * 682;
        PsxSetFarColour(0, 0, 0);
        PsxDpqColour3((ColourBytes *)((int)workHere + 124), (ColourBytes *)((int)workHere + 128), (ColourBytes *)((int)workHere + 132), blackness, (ColourBytes *)((int)workHere + 124), (ColourBytes *)((int)workHere + 128), (ColourBytes *)((int)workHere + 132));
        PsxDpqColour((ColourBytes *)((int)workHere + 136), blackness, (ColourBytes *)((int)workHere + 136));
    }
    *(ColorCode *)&workHere->edgeColour = *(ColorCode *)&workHere->edgeEndColour;
    *(ColorCode *)&workHere->middleColour = *(ColorCode *)&workHere->middleEndColour;
    segmentCount = taskNow->valueA;
    halfCountUsed = segmentCount / 2;
    PsxSetTransMatrix((PsxMatrixNode *)((int)workHere + 16));
    for (segment = 0; segment < segmentCount; segment++) {
        *(Block8 *)((char *)workHere + 76) = *(Block8 *)((char *)workHere + 84);
        PsxSetRotMatrix((PsxTurnMatrix *)((int)workHere + 46));
        GteLoadVertex0((ScratchCorners *)((int)workHere + 76));
        GteRotateVertex();
        lowerQuadKept = (PsxShadedQuad *)((int)myUpperQuad + 36);
        *(Block8 *)((char *)workHere + 92) = *(Block8 *)((char *)workHere + 100);
        GteStoreVector((PsxVectorOutput *)((int)workHere + 164));
        GteLoadVertex0((ScratchCorners *)((int)workHere + 92));
        GteRotateVertex();
        workHere->middleX = workHere->turnedX;
        workHere->middleY = workHere->turnedY;
        workHere->middleZ = workHere->turnedZ;
        *(Block8 *)((char *)workHere + 108) = *(Block8 *)((char *)workHere + 116);
        GteStoreVector((PsxVectorOutput *)((int)workHere + 164));
        GteLoadVertex0((ScratchCorners *)((int)workHere + 108));
        GteRotateVertex();
        workHere->upperX = workHere->turnedX;
        workHere->upperY = workHere->turnedY;
        workHere->upperZ = workHere->turnedZ;
        GteStoreVector((PsxVectorOutput *)((int)workHere + 164));
        workHere->lowerX = workHere->turnedX;
        workHere->lowerY = workHere->turnedY;
        workHere->lowerZ = workHere->turnedZ;
        PsxSetRotMatrix((PsxTurnMatrix *)((int)workHere + 16));
        UpdateGteMatrices();
        workHere->averageDepth = PsxRotAverage3ToScreen((ScratchCorners *)((int)workHere + 76), (TracedPoint *)((int)workHere + 84), (TracedPoint *)((int)workHere + 116), (int *)((int)lowerQuadKept + 8), (int *)((int)lowerQuadKept + 16), (int *)((int)lowerQuadKept + 32), (int)workHere + 152, (int *)((int)workHere + 160));
        thisInnerCorner = GetScreenCorner(0);
        middleOldDepth = thisInnerCorner->screenZ;
        curMiddleOldInverse = thisInnerCorner->inverseW;
        thisInnerCorner = GetScreenCorner(1);
        middleNewDepth = thisInnerCorner->screenZ;
        middle_new_inverse_used = thisInnerCorner->inverseW;
        thisInnerCorner = GetScreenCorner(2);
        depthC = thisInnerCorner->screenZ;
        lowerNewInverse = thisInnerCorner->inverseW;
        if (segment < halfCountUsed) {
            blackness = (segment + 1 << 12) / halfCountUsed;
        } else {
            blackness = (segmentCount - segment << 12) / halfCountUsed;
        }
        workHere->averageDepth = PsxRotAverage3ToScreen((ScratchCorners *)((int)workHere + 92), (TracedPoint *)((int)workHere + 100), (TracedPoint *)((int)workHere + 108), (int *)((int)myUpperQuad + 8), (int *)((int)myUpperQuad + 16), (int *)((int)lowerQuadKept + 24), (int)workHere + 152, (int *)((int)workHere + 160));
        screenCornerHeld = GetScreenCorner(0);
        depthF = screenCornerHeld->screenZ;
        ownUpperOldInverse = screenCornerHeld->inverseW;
        screenCornerHeld = GetScreenCorner(1);
        upperNewDepthUsed = screenCornerHeld->screenZ;
        inverseD = screenCornerHeld->inverseW;
        screenCornerHeld = GetScreenCorner(2);
        lowerOldDepth = screenCornerHeld->screenZ;
        lowerOldInverse = screenCornerHeld->inverseW;
        myUpperQuad->point2 = lowerQuadKept->point0;
        myUpperQuad->point3 = lowerQuadKept->point1;
        myUpperQuad->tag = myUpperQuad->tag & 0xffffff | 0x8000000;
        *(u8 *)((char *)myUpperQuad + 7) = 56;
        lowerQuadKept->tag = lowerQuadKept->tag & 0xffffff | 0x8000000;
        *(u8 *)((char *)lowerQuadKept + 7) = 56;
        GteStoreAverageDepth((int *)((int)workHere + 156));
        PsxSetFarColour(*(u8 *)((char *)workHere + 128), *(u8 *)((char *)workHere + 129), *(u8 *)((char *)workHere + 130));
        GteLoadColour((PsxColourInput *)((int)workHere + 124));
        GteLoadDepthFactor(blackness);
        GteFadeColour();
        myUpperQuad->colour0 = workHere->edgeColour | 0x3a000000;
        myUpperQuad->colour2 = workHere->middleColour;
        lowerQuadKept->colour0 = workHere->middleColour | 0x3a000000;
        lowerQuadKept->colour2 = workHere->edgeColour;
        GteStoreColour((PsxColourOutput *)((int)workHere + 140));
        PsxSetFarColour(*(u8 *)((char *)workHere + 136), *(u8 *)((char *)workHere + 137), *(u8 *)((char *)workHere + 138));
        GteLoadColour((PsxColourInput *)((int)workHere + 132));
        GteFadeColour();
        myUpperQuad->colour1 = workHere->edgeColour;
        lowerQuadKept->colour3 = workHere->edgeColour;
        GteStoreColour((PsxColourOutput *)((int)workHere + 144));
        myUpperQuad->colour3 = workHere->middleColour;
        lowerQuadKept->colour1 = workHere->middleColour;
        SetPrimitiveCornerDepths(depthF, ownUpperOldInverse, upperNewDepthUsed, inverseD, middleOldDepth, curMiddleOldInverse, middleNewDepth, middle_new_inverse_used);
        DrawPsxPrimitive((PsxPacket *)myUpperQuad);
        SetPrimitiveCornerDepths(middleOldDepth, curMiddleOldInverse, middleNewDepth, middle_new_inverse_used, lowerOldDepth, lowerOldInverse, depthC, lowerNewInverse);
        DrawPsxPrimitive((PsxPacket *)lowerQuadKept);
    }
    ice3AllPacketPointer = (PsxTexturedPacket *)myUpperQuad;
    if (taskNow->frame >= taskNow->valueB) {
        taskNow->state = 0xffff;
    }
    if (battlePaused) {
        return;
    }
    if (taskNow->valueA >= taskNow->stepY) {
        taskNow->y += taskNow->z;
    }
    taskNow->valueA += taskNow->stepX;
    taskNow->valueA = taskNow->valueA < 2 ? 2 : (s16)(taskNow->valueA > taskNow->stepY ? taskNow->stepY : taskNow->valueA);
    taskNow->frame++;
}
