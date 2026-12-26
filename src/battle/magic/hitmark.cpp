#include "game.h"

/* WHAT IT DOES: Loads the puff sprite for shots that strike the walls.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for one sprite from the folder MAGIC/HITMARK with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the effect is loaded. */
/* @implements 0x005A0110 ff7 LoadWallShotsEffect */
void LoadWallShotsEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !wallShotSet) {
        myDrawingCount = 1;
        drawings = wallShotFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("MAGIC/HITMARK", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&wallShotSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts a burst of machine gun fire that sweeps over the walls and misses the
 *      party.
 * HOW: Takes the packet memory, loads the set if needed and starts the tasks. It is started
 *      from a table, not from the spell list.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005A01A0 ff7 StartWallShotsEffect */
void StartWallShotsEffect(void)
{
    wallShotPacketPointer = (PsxTexturedPacket *)psxPacketBuffer;
    LoadWallShotsEffect();
    StartWallShots(0, 0);
}

/* WHAT IT DOES: Sets the walls up and starts the shots of the first enemy.
 * HOW: The shots start 1000 over the ground and 4500 in front of the middle. The round wall has
 *      a radius of 3000. What the wall test needs is worked out once. All 600 shards are freed,
 *      the two tasks start, and two guns, body parts 19 and 35 of the first enemy, fire for 45
 *      frames.
 * Entry: two values that are not used.
 * Exit: nothing. */
/* @implements 0x005A01C0 ff7 StartWallShots */
void StartWallShots(int targets, int user)
{
    int i;

    wallGunX = 0;
    wallGunY = 0xfc18;
    wallGunZ = 0xee6c;
    wallGunOffsetX = wallGunX - roundWallX;
    wallGunOffsetZ = wallGunZ - roundWallZ;
    wallShotLastTerm = wallGunOffsetX * wallGunOffsetX + wallGunOffsetZ * wallGunOffsetZ + (-0x895440) >> 12;
    for (i = 0; i < 600; i++) {
        wallShards[i].framesLeft = 0;
    }
    StartEffectTask((int)RunWallShots);
    StartEffectTask((int)RunWallShotShards);
    StartMachineGun(0, 4, 19, 0x5dc, 0, 45);
    StartMachineGun(0, 4, 35, 0x5dc, 0, 45);
}

/* WHAT IT DOES: Moves and draws all shards that fly from the round wall.
 * HOW: Goes through the 600 shards. The task ends when none is left and at most one other
 *      effect task runs.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A02AB ff7 RunWallShotShards */
void RunWallShotShards(void)
{
    int index;
    s16 *taskState;
    int usedCount;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    usedCount = 0;
    for (index = 0; index < 600; index++) {
        if (wallShards[index].framesLeft) {
            DrawWallShotShard(&wallShards[index]);
            usedCount++;
        }
    }
    if (!usedCount && effectTaskCount <= 2) {
        *taskState = 0xffff;
    }
}

/* WHAT IT DOES: Moves and draws one shard of the round wall.
 * HOW: A small triangle that tumbles and adds grey to the picture; the grey goes to black in 15
 *      frames. It falls faster by 200 a frame and loses a quarter of its speed along x and z
 *      each frame. It is left out when it is behind the eye. It does not halt while the battle
 *      is paused.
 * Entry: the shard.
 * Exit: nothing; the shard is free when its frames are over. */
/* @implements 0x005A0334 ff7 DrawWallShotShard */
void DrawWallShotShard(WallShard *shard)
{
    int *depth;
    PsxTurnMatrix *shardMatrix;
    int *flags;
    int oneGrey;
    PsxTexturedPacket *thisPacket;

    shardMatrix = (PsxTurnMatrix *)GetScratchpad(0);
    depth = (int *)((int)shardMatrix + 30);
    flags = (int *)((int)depth + 4);
    PsxRotMatrixYXZ((EffectScratchVector *)((int)shard + 20), (PsxMatrix *)shardMatrix);
    shardMatrix->transX = shard->x;
    shardMatrix->transY = shard->y;
    shardMatrix->transZ = shard->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)shardMatrix, (PsxMatrixNode *)shardMatrix);
    PsxSetRotMatrix(shardMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)shardMatrix);
    UpdateGteMatrices();
    thisPacket = wallShotPacketPointer;
    GteLoadVertices((ScratchCorners *)wallShardCorner0, (TracedPoint *)wallShardCorner1, (TracedPoint *)wallShardCorner2);
    GteTransformTriangle();
    GteStoreFlag(flags);
    if (!(*flags & 0x60000)) {
        oneGrey = shard->framesLeft * 128 / 15;
        oneGrey = oneGrey << 16 | 0x22000000 | oneGrey * 256 | oneGrey;
        GteStoreAverageDepth(depth);
        thisPacket->tag = 0x4000000;
        thisPacket->colour = oneGrey;
        DrawPsxPrimitive((PsxPacket *)thisPacket);
    }
    if (1) {
        shard->x += shard->speedX;
        shard->y += shard->speedY;
        shard->z += shard->speedZ;
        shard->speedX = shard->speedX * 0xc00 >> 12;
        shard->speedY = shard->speedY + 200;
        shard->speedZ = shard->speedZ * 0xc00 >> 12;
        shard->turnX += shard->turnStepX;
        shard->turnY += shard->turnStepY;
        shard->turnZ += shard->turnStepZ;
        shard->framesLeft--;
    }
}

/* WHAT IT DOES: Sweeps the machine gun fire of the first enemy over the walls.
 * HOW: One shot a frame for 45 frames, from an angle of -768 on over a little less than a third
 *      of a circle, with a random height. A shot that meets the round wall throws shards where
 *      it goes in and where it goes out; every second one also shows a mark at both places. The
 *      glass sound plays once. A shot that passes the round wall shows a puff on the flat wall
 *      3300 to the side, when it meets it between 3500 in front of the middle and 700 behind
 *      it, and plays its own sound as long as the glass sound has not played. The note that the
 *      glass sound has played is never cleared. It does not halt while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A053E ff7 RunWallShots */
void RunWallShots(void)
{
    ShownEffectTask *thePuff;
    EffectTask *effect;
    int angle;
    int distance;

    effect = &effectTasks[currentEffectTask];
    if (0) {
    } else {
        if (effect->frame < 45 && !(effect->frame % 1)) {
            angle = effect->frame * 0x500 / 45;
            wallShotDirectionX = PsxSin(angle - 768);
            wallShotDirectionY = rand() % 512 - 256;
            wallShotDirectionZ = PsxCos(angle - 768);
            roundWallMissed = CutShotWithRoundWall((EffectScratchVector *)&wallShotDirectionX, (EffectScratchVector *)&wallShotX, (EffectScratchVector *)wallShotFarPlace);
            if (!roundWallMissed) {
                StartWallShotShards((EffectScratchVector *)&wallShotX, (EffectScratchVector *)&wallShotDirectionX);
                StartWallShotShards((EffectScratchVector *)wallShotFarPlace, (EffectScratchVector *)&wallShotDirectionX);
                if (!(effect->frame & 1)) {
                    DrawWallShotMark((EffectScratchVector *)&wallShotX);
                    DrawWallShotMark((EffectScratchVector *)wallShotFarPlace);
                }
                if (!wallGlassSounded) {
                    PlayEffectSound(41, GetSoundPan((EffectScratchVector *)&wallShotX), 551);
                    wallGlassSounded = 1;
                }
            } else {
                distance = (-0xce4 - wallGunX << 12) / wallShotDirectionX;
                wallShotZ = wallGunZ + (wallShotDirectionZ * distance >> 12);
                if (wallShotZ > -0xdac && wallShotZ < 700) {
                    wallShotX = 0xf31c;
                    wallShotY = wallGunY + (wallShotDirectionY * distance >> 12);
                    thePuff = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawWallShotPuff)];
                    *(Block8 *)((char *)thePuff + 4) = *(Block8 *)&wallShotX;
                    thePuff->valueC = 0x4000;
                }
                if (!wallGlassSounded) {
                    PlayEffectSound(40, GetSoundPan((EffectScratchVector *)&wallShotX), 487);
                }
            }
        }
        effect->frame++;
        if (effect->frame >= 45) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the puff where a shot strikes a wall.
 * HOW: Shows frames 4 to 7 of the sprite with a texture of the battle's own resources. The
 *      bigger the puff, the nearer to the camera it is drawn. It does not halt while the battle
 *      is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005A07A9 ff7 DrawWallShotPuff */
void DrawWallShotPuff(void)
{
    ShownEffectTask *puff;

    puff = (ShownEffectTask *)&effectTasks[currentEffectTask];
    wallPuffAnimation = GetSecondOfSet(0, wallShotSet);
    wallPuffTexture = GetBattleTexture(3, battleResources);
    PlaceScaledBillboard((EffectScratchVector *)((int)puff + 4), puff->valueC, puff->valueC * -32 >> 12);
    wallPuffFrame = puff->frame + 4 | 0x8000;
    wallShotPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&wallPuffAnimation, battleOrderingTable + 112, 12, wallShotPacketPointer);
    if (1) {
        puff->y = puff->y;
        puff->frame++;
        if (puff->frame >= 4) {
            puff->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a mark on the round wall where a shot goes through.
 * HOW: Eight triangles from a grey middle to a black edge of 1000 to 1500, twice as far up and
 *      down as to the sides, which lie on the wall. Their edge is new each time, and the mark
 *      shows for one frame only.
 * Entry: the place on the wall.
 * Exit: nothing. */
/* @implements 0x005A0889 ff7 DrawWallShotMark */
void DrawWallShotMark(EffectScratchVector *place)
{
    int myMatrix[4];
    int matrixShiftXY[2];
    int matrixShiftZ[2];
    int radius;
    int i;
    s16 rimPoints[2];
    s16 rimPointsZ[30];
    s16 outward[2];
    s16 outwardZWord;
    PsxShadedQuad *thisPacket;
    int flags;
    int myDepthWork;

    outward[0] = place->x - roundWallX;
    outward[1] = 0;
    outwardZWord = place->z - roundWallZ;
    BuildDirectionMatrix((PsxMatrix *)outward, (PsxMatrix *)myMatrix);
    *(int *)((char *)matrixShiftXY + 2) = place->x;
    *(int *)((char *)matrixShiftXY + 6) = place->y;
    *(int *)((char *)matrixShiftZ + 2) = place->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myMatrix, (PsxMatrixNode *)myMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)myMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)myMatrix);
    UpdateGteMatrices();
    for (i = 0; i < 8; i++) {
        radius = rand() % 500 + 1000;
        *(s16 *)((char *)rimPoints + i * 8) = PsxSin((i << 12) / 8) * radius >> 12;
        *(s16 *)((char *)rimPoints + i * 8 + 2) = PsxCos((i << 12) / 8) * radius >> 11;
        *(s16 *)((char *)rimPointsZ + i * 8) = 0;
    }
    thisPacket = (PsxShadedQuad *)wallShotPacketPointer;
    for (i = 0; i < 8; i++) {
        thisPacket->tag = 0x6000000;
        PsxRotAverage3((ScratchCorners *)((int)rimPoints + i * 8), (TracedPoint *)((int)rimPoints + (i + 1 & 7) * 8), (TracedPoint *)wallMarkMiddle, (int)&myDepthWork, &flags);
        thisPacket->colour0 = 0x32000000;
        thisPacket->colour1 = 0x30000000;
        thisPacket->colour2 = 0x30808080;
        DrawPsxPrimitive((PsxPacket *)thisPacket);
    }
    wallShotPacketPointer = (PsxTexturedPacket *)thisPacket;
}

/* WHAT IT DOES: Throws 20 shards and a puff from the round wall.
 * HOW: Each shard flies in the direction of the shot, turned by up to 896 to each side and up
 *      or down, at an eighth of the length, with a random tumble.
 * Entry: the place on the wall and the direction of the shot.
 * Exit: nothing. */
/* @implements 0x005A0A30 ff7 StartWallShotShards */
void StartWallShotShards(EffectScratchVector *place, EffectScratchVector *direction)
{
    int matrix[8];
    WallShard *shard;
    int theI;
    ShownEffectTask *puff;

    for (theI = 0; theI < 20; theI++) {
        shard = TakeWallShotShard();
        shard->x = place->x;
        shard->y = place->y;
        shard->z = place->z;
        wallShardSpreadY = rand() % 0x700 - 896;
        wallShardSpreadX = rand() % 0x700 - 896;
        PsxRotMatrixYXZ((EffectScratchVector *)&wallShardSpreadX, (PsxMatrix *)matrix);
        PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)wallShardSpeedScale);
        PsxApplyMatrixSV((PsxMatrix *)matrix, direction, (PointWork *)((int)shard + 12));
        shard->turnZ = 0;
        shard->turnY = 0;
        shard->turnX = 0;
        shard->turnStepX = (rand() & 0x3ff) - 512;
        shard->turnStepY = (rand() & 0x3ff) - 512;
        shard->turnStepZ = (rand() & 0x3ff) - 512;
    }
    puff = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawWallShotPuff)];
    *(Block8 *)((char *)puff + 4) = *(Block8 *)place;
    puff->valueC = 0x1000;
}

/* WHAT IT DOES: Takes a free shard of the round wall.
 * HOW: Looks for the first of the 600 shards without frames left and gives it 15. When none is
 *      free the first shard is used again.
 * Entry: nothing.
 * Exit: the shard. */
/* @implements 0x005A0B8C ff7 TakeWallShotShard */
WallShard *TakeWallShotShard(void)
{
    int i;

    for (i = 0; i < 600; i++) {
        if (!wallShards[i].framesLeft) {
            wallShards[i].framesLeft = 15;
            return &wallShards[i];
        }
    }
    return (WallShard *)&wallShards[0].framesLeft;
}

/* WHAT IT DOES: Works out where a shot goes into the round wall and where it comes out.
 * HOW: Solves the equation of a line and a circle seen from above. The height follows from the
 *      distance along the shot.
 * Entry: the direction of the shot and room for two places.
 * Exit: 0 with both places filled in, the nearer one first; -1 when the shot passes the wall. */
/* @implements 0x005A0BE3 ff7 CutShotWithRoundWall */
int CutShotWithRoundWall(EffectScratchVector *direction, EffectScratchVector *nearPlace, EffectScratchVector *farPlace)
{
    int root;
    int distance;

    wallShotHalfTerm = (direction->x * wallGunOffsetX + direction->z * wallGunOffsetZ) * 2 >> 12;
    root = wallShotHalfTerm * wallShotHalfTerm - (wallShotLastTerm << 14);
    if (root < 0) {
        return -1;
    }
    root = PsxSquareRoot0(root);
    distance = (-wallShotHalfTerm - root) / 2;
    nearPlace->x = wallGunX + (direction->x * distance >> 12);
    nearPlace->y = wallGunY + (direction->y * distance >> 12);
    nearPlace->z = wallGunZ + (direction->z * distance >> 12);
    distance = (-wallShotHalfTerm + root) / 2;
    farPlace->x = wallGunX + (direction->x * distance >> 12);
    farPlace->y = wallGunY + (direction->y * distance >> 12);
    farPlace->z = wallGunZ + (direction->z * distance >> 12);
    return 0;
}
