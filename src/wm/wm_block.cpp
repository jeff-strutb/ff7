#include "game.h"

/* WHAT IT DOES: Unpacks the data of one ground mesh.
 * HOW: LZSS: a byte holds eight marks, the lowest first. A set one stands for one byte as it
 *      is, a clear one for two bytes with a place in the last 4096 bytes and a length of 3 to
 *      18. Bytes from before the start count as 0.
 * Entry: the packed data, which starts with its length, and where the bytes go.
 * Exit: the bytes are written; there is no check of the room. */
/* @implements 0x00746180 ff7 UnpackWorldMesh */
void UnpackWorldMesh(u8 *packed, u8 *out)
{
    u32 runEnd;
    u8 *start;
    int theOffset;
    u32 myPackedEnd;
    int lengthByte;
    int bitsLeft;
    int bits;
    u8 *source;

    bitsLeft = 0;
    myPackedEnd = (int)packed + *(int *)packed + 3;
    packed += 4;
    start = out;
    while (1) {
        if (!bitsLeft) {
            bitsLeft = 8;
            if ((int)packed >= myPackedEnd) {
                break;
            }
            bits = *packed;
            packed++;
        }
        if (bits & 1) {
            if ((int)packed >= myPackedEnd) {
                break;
            }
            *out = *packed;
            out++;
            packed++;
        } else {
            if ((int)packed >= myPackedEnd) {
                break;
            }
            theOffset = *packed;
            packed++;
            lengthByte = *packed;
            packed++;
            theOffset |= (lengthByte & 0xf0) * 16;
            runEnd = (int)out + (lengthByte & 0xf) + 3;
            source = (u8 *)((int)out - ((int)out - (int)start - (theOffset - 0xfee) & 0xfff));
            while ((u32)source < (int)start) {
                *out = 0;
                out++;
                source++;
            }
            while ((int)out < runEnd) {
                *out = *source;
                out++;
                source++;
            }
        }
        bits >>= 1;
        bitsLeft--;
    }
}

/* WHAT IT DOES: Splits a place on the map into the mesh and the place inside it.
 * HOW: A mesh is 8192 units wide and deep. Column and row go over the edges of the map, which
 *      has 36 by 28 meshes. The height of the place inside is set to 0.
 * Entry: the place, and where the place inside, the column and the row go; each of the three
 *        may be 0.
 * Exit: nothing. */
/* @implements 0x007462F4 ff7 GetWorldMeshPlace */
void GetWorldMeshPlace(WorldProbe *place, EffectScratchVector *insideOut, s16 *columnOut, s16 *rowOut)
{
    if (columnOut) {
        *columnOut = place->x >> 13;
        if (*columnOut < 0) {
            *columnOut += 36;
        } else if (*columnOut >= 36) {
            *columnOut -= 36;
        }
    }
    if (rowOut) {
        *rowOut = place->z >> 13;
        if (*rowOut < 0) {
            *rowOut += 28;
        } else if (*rowOut >= 28) {
            *rowOut -= 28;
        }
    }
    if (insideOut) {
        insideOut->x = place->x & 0x1fff;
        insideOut->y = 0;
        insideOut->z = place->z & 0x1fff;
    }
}

/* WHAT IT DOES: Brings a place back over the edges of the map.
 * HOW: Adds or takes one width or depth of the map, once.
 * Entry: the place or 0.
 * Exit: nothing. */
/* @implements 0x007463C2 ff7 WrapWorldPosition */
void WrapWorldPosition(WorldPosition *place)
{
    if (place) {
        if (place->x >= 0x48000) {
            place->x -= 0x48000;
        } else if (place->x < 0) {
            place->x += 0x48000;
        }
        if (place->z >= 0x38000) {
            place->z -= 0x38000;
        } else if (place->z < 0) {
            place->z += 0x38000;
        }
    }
}

/* WHAT IT DOES: Moves the centre of the view to a place, or lets it glide there.
 * HOW: While it glides it goes a quarter of the way each frame, by the shorter way over the
 *      edges of the map, until it is 10 units or less away. Else it is at the place at once. In
 *      camera mode 2 it stays.
 * Entry: the place, and 1 to start gliding, 0 to go on, below 0 to end it.
 * Exit: nothing. */
/* @implements 0x0074643C ff7 MoveWorldViewCentre */
void MoveWorldViewCentre(WorldProbe *place, int glide)
{
    int distanceX;

    if (GetWorldCameraMode() != 2) {
        if (glide < 0) {
            isViewCentreGliding = 0;
        } else if (isWorldGroundStarted) {
            isViewCentreGliding |= glide;
        }
        if (isViewCentreGliding) {
            if (place->x - worldViewCentreX > 0x24000) {
                worldViewCentreX += 0x48000;
            } else if (place->x - worldViewCentreX < -0x24000) {
                worldViewCentreX -= 0x48000;
            }
            if (place->z - worldViewCentreZ > 0x1c000) {
                worldViewCentreZ += 0x38000;
            } else if (place->z - worldViewCentreZ < -0x1c000) {
                worldViewCentreZ -= 0x38000;
            }
            worldViewCentreX = worldViewCentreX * 3 + place->x >> 2;
            worldViewCentreZ = worldViewCentreZ * 3 + place->z >> 2;
            WrapWorldPosition((WorldPosition *)&worldViewCentreX);
            if (place->x - worldViewCentreX > 0) {
                distanceX = place->x - worldViewCentreX;
            } else {
                distanceX = -(place->x - worldViewCentreX);
            }
            isViewCentreGliding = distanceX + (place->z - worldViewCentreZ > 0 ? place->z - worldViewCentreZ : -(place->z - worldViewCentreZ)) > 10;
        } else {
            *(Block16 *)&worldViewCentreX = *(Block16 *)place;
        }
    }
}

/* WHAT IT DOES: Gives the centre of the view.
 * HOW: Copies 16 bytes.
 * Entry: where it goes, or 0.
 * Exit: nothing. */
/* @implements 0x007465EB ff7 GetWorldViewCentre */
void GetWorldViewCentre(int placeOut)
{
    if (placeOut) {
        *(Block16 *)placeOut = *(Block16 *)&worldViewCentreX;
    }
}

/* WHAT IT DOES: Gives how many more frames the player is held on a rope bridge.
 * HOW: Reads the variable.
 * Entry: nothing.
 * Exit: the frames. */
/* @implements 0x0074661C ff7 GetWorldBridgeHold */
int GetWorldBridgeHold(void)
{
    return worldBridgeHold;
}

/* WHAT IT DOES: Sets how many frames the player is held on a rope bridge.
 * HOW: Used to bring the saved number back.
 * Entry: the frames.
 * Exit: nothing. */
/* @implements 0x00746626 ff7 SetWorldBridgeHold */
void SetWorldBridgeHold(int frames)
{
    worldBridgeHold = frames;
}

/* WHAT IT DOES: Clears the blocks and meshes of the ground before the map starts.
 * HOW: Chains all records into their free lists. Reading is allowed.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00746633 ff7 ResetWorldBlocks */
void ResetWorldBlocks(void)
{
    ResetWorldBlockSlots();
    ResetWorldUnpackQueue();
    ResetWorldMeshes();
    isChocoboPathWanted = 0;
    wasWorldGroundSearched = 0;
    playerGroundMesh = 0;
    playerGroundTriangle = 0;
    isBlockLoadAllowed = 1;
    worldStepOutStage = 0;
    worldStepOutDistance = 0;
    worldBridgeHold = 0;
}

/* WHAT IT DOES: Chains the block slots and the requests for blocks into their free lists.
 * HOW: There are 9 slots of 47104 bytes and 20 requests.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00746697 ff7 ResetWorldBlockSlots */
void ResetWorldBlockSlots(void)
{
    s16 i;

    worldBlockData = worldBlockBuffer;
    for (i = 0; i < 8; i++) {
        worldBlockSlots[i].next = (int)worldBlockSlotTwo + i * 8;
    }
    worldBlockSlots[i].next = 0;
    freeBlockSlots = (WorldBlockSlot *)&worldBlockSlots[0].next;
    pendingBlockSlots = 0;
    loadedBlockSlots = pendingBlockSlots;
    for (i = 0; i < 19; i++) {
        blockRequestRecords[i].next = (int)blockRequestRecordTwo + i * 8;
    }
    blockRequestRecords[i].next = 0;
    freeBlockRequests = (WorldBlockRequest *)&blockRequestRecords[0].next;
    queuedBlockRequests = 0;
    blockReadTimer = 0;
    blockWaitFrames = 0;
    worldFileBlock = 0;
    readingBlockSlot = -1;
    worldChangeStage = 0;
}

/* WHAT IT DOES: Empties the queue of the meshes that are to be unpacked.
 * HOW: There are 64 records.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00746797 ff7 ResetWorldUnpackQueue */
void ResetWorldUnpackQueue(void)
{
    s16 i;

    for (i = 0; i < 63; i++) {
        unpackRequestRecords[i].next = (int)unpackRequestRecordTwo + i * 8;
    }
    unpackRequestRecords[i].next = 0;
    freeUnpackRequests = (WorldUnpackRequest *)&unpackRequestRecords[0].next;
    queuedUnpackRequests = 0;
    isWorldGroundStarted = 0;
}

/* WHAT IT DOES: Chains the 32 meshes into the free list.
 * HOW: No mesh waits and none is loaded.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00746801 ff7 ResetWorldMeshes */
void ResetWorldMeshes(void)
{
    s16 i;

    for (i = 0; i < 31; i++) {
        worldMeshRecords[i].next = (i + 1) * 24 + (int)&worldMeshRecords[0].next;
    }
    worldMeshRecords[i].next = 0;
    freeWorldMeshes = (WorldMesh *)&worldMeshRecords[0].next;
    waitingWorldMeshes = 0;
    loadedWorldMeshes = waitingWorldMeshes;
}

/* WHAT IT DOES: Ends the reading of a block when the map is left.
 * HOW: Only calls the routine that stops the reading.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00746876 ff7 FinishWorldBlockLoad */
void FinishWorldBlockLoad(void)
{
    CancelWorldBlockLoad();
}

/* WHAT IT DOES: Stops the reading of blocks and gives a slot back that is still being read.
 * HOW: No block is read until reading is allowed again. A block that has been read already
 *      stays.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00746880 ff7 CancelWorldBlockLoad */
void CancelWorldBlockLoad(void)
{
    WorldBlockSlot *thisPrevious;
    WorldBlockSlot *slot;

    isBlockLoadAllowed = 0;
    if (readingBlockSlot >= 0 && blockReadTimer >= worldFrameStep * 5) {
        thisPrevious = 0;
        for (slot = pendingBlockSlots; slot && (int)slot != (int)&worldBlockSlots[0].next + readingBlockSlot * 8; thisPrevious = slot, slot = (WorldBlockSlot *)slot->next) {
        }
        if (!slot) {
            ReportWorldError(13);
        }
        if (thisPrevious) {
            thisPrevious->next = slot->next;
        } else {
            pendingBlockSlots = (WorldBlockSlot *)slot->next;
        }
        slot->next = (int)freeBlockSlots;
        freeBlockSlots = slot;
        blockReadTimer = 0;
        readingBlockSlot = -1;
    }
}

/* WHAT IT DOES: Lets the reading of blocks go on.
 * HOW: Sets the variable that the update asks.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00746944 ff7 AllowWorldBlockLoad */
void AllowWorldBlockLoad(void)
{
    isBlockLoadAllowed = 1;
}

/* WHAT IT DOES: Tells whether blocks may be read.
 * HOW: Reads the variable.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x00746953 ff7 IsWorldBlockLoadAllowed */
int IsWorldBlockLoadAllowed(void)
{
    return isBlockLoadAllowed;
}

/* WHAT IT DOES: Reads and unpacks the ground around the player, then draws it.
 * HOW: The blocks are asked for around a point 8192 units ahead of the player in the direction
 *      of the view, the meshes around the player himself. When more than two blocks have waited
 *      for 300 frames the map is held until they are there. A player who gets off something is
 *      moved to the side first.
 * Entry: the angle of the view and whether to draw.
 * Exit: nothing. */
/* @implements 0x0074695D ff7 UpdateWorldBlocks */
void UpdateWorldBlocks(s16 viewAngle, int isDrawn)
{
    s16 rowLocal;
    int lastWait;
    s16 columnUsed;
    s16 theOffset[2];
    s16 theOffsetZ;
    int aheadX;
    int theAheadY;
    int aheadZ;
    int notUsed;
    int place[4];
    int curPlaceX;
    int placeYWord;
    int placeZ;
    int spare;
    int lastPlace[4];

    SelectPlayerEntity();
    GetPlayerEntityPosition((int)&curPlaceX);
    GetPlayerEntityLastPosition((int)lastPlace);
    if (isBlockLoadAllowed) {
        theOffset[1] = 0;
        theOffset[0] = theOffset[1];
        theOffsetZ = 0xe000;
        RotateWorldOffset((EffectScratchVector *)theOffset, -viewAngle);
        aheadX = curPlaceX + theOffset[0];
        theAheadY = placeYWord;
        aheadZ = placeZ + theOffsetZ;
        if (aheadX < 0) {
            aheadX += 0x48000;
        } else if (aheadX >= 0x48000) {
            aheadX -= 0x48000;
        }
        if (aheadZ < 0) {
            aheadZ += 0x38000;
        } else if (aheadZ >= 0x38000) {
            aheadZ -= 0x38000;
        }
        RequestWorldBlocksAround((WorldProbe *)&aheadX);
        RequestWorldMeshesAround((WorldProbe *)&curPlaceX, viewAngle);
        GetWorldMeshPlace((WorldProbe *)&aheadX, 0, &columnUsed, &rowLocal);
        ReadNearestWorldBlock(columnUsed, rowLocal);
        FinishReadWorldBlock();
        UnpackWorldMeshes();
        lastWait = blockWaitFrames;
        blockWaitFrames = CountPendingWorldBlocks() > 2 ? blockWaitFrames + 1 : 0;
        if (lastWait < 300 && blockWaitFrames >= 300) {
            SetWorldLoadWait(1);
        } else if (lastWait >= 300 && !blockWaitFrames) {
            SetWorldLoadWait(4);
        }
    }
    if (GetWorldDismountStep() == 2) {
        StepOffVehicle(0);
    } else if (worldStepOutStage == 1) {
        StepOffVehicle(worldStepOutDistance);
    }
    GetPlayerEntityPosition((int)place);
    worldBlockedDistance = 0x157c;
    underwaterFogStart = GetWorldMapKind() - 2 ? 0 : 0x3e80;
    if (isDrawn) {
        DrawWorldGround((EffectScratchWork *)lastPlace, (WorldProbe *)&curPlaceX, (WorldProbe *)place, viewAngle);
    }
    if (ShowsWorldPositionText()) {
        DrawWorldPositionText();
    }
}

/* WHAT IT DOES: Asks for the blocks around a place.
 * HOW: Makes a request for the 2 by 2 blocks that reach 16384 units to each side. Those that
 *      are loaded move to the front of the list, so that they are kept, and those that are on
 *      their way are left out. The others join the queue.
 * Entry: the place.
 * Exit: nothing. */
/* @implements 0x00746B72 ff7 RequestWorldBlocksAround */
void RequestWorldBlocksAround(WorldProbe *place)
{
    int lastRow;
    int theFirstRow;
    int theRow;
    int theColumn;
    int lastColumn;
    WorldBlockSlot *slotBefore;
    int cur_first_column;
    WorldBlockRequest *curPreviousRequest;
    WorldBlockRequest *requests;
    WorldBlockRequest *request;
    WorldBlockSlot *slot;

    cur_first_column = (place->x - 0x4000) / 0x8000;
    theFirstRow = (place->z - 0x4000) / 0x8000;
    lastColumn = (place->x + 0x4000) / 0x8000;
    lastRow = (place->z + 0x4000) / 0x8000;
    requests = 0;
    for (theRow = theFirstRow; theRow <= lastRow; theRow++) {
        for (theColumn = cur_first_column; theColumn <= lastColumn; theColumn++) {
            request = freeBlockRequests;
            if (!request) {
                ReportWorldError(10);
            }
            freeBlockRequests = (WorldBlockRequest *)request->next;
            request->next = (int)requests;
            requests = request;
            request->blockNumber = GetWorldBlockNumber(theColumn, theRow);
        }
    }
    slotBefore = 0;
    slot = loadedBlockSlots;
    while (slot) {
        curPreviousRequest = 0;
        for (request = requests; request && request->blockNumber != slot->blockNumber; curPreviousRequest = request, request = (WorldBlockRequest *)request->next) {
        }
        if (request) {
            if (curPreviousRequest) {
                curPreviousRequest->next = request->next;
            } else {
                requests = (WorldBlockRequest *)request->next;
            }
            request->next = (int)freeBlockRequests;
            freeBlockRequests = request;
            if (slotBefore) {
                slotBefore->next = slot->next;
                slot->next = (int)loadedBlockSlots;
                loadedBlockSlots = slot;
                slot = (WorldBlockSlot *)slotBefore->next;
            } else {
                slotBefore = slot;
                slot = (WorldBlockSlot *)slot->next;
            }
        } else {
            slotBefore = slot;
            slot = (WorldBlockSlot *)slot->next;
        }
    }
    for (slot = pendingBlockSlots; slot; slot = (WorldBlockSlot *)slot->next) {
        curPreviousRequest = 0;
        for (request = requests; request && request->blockNumber != slot->blockNumber; curPreviousRequest = request, request = (WorldBlockRequest *)request->next) {
        }
        if (request) {
            if (curPreviousRequest) {
                curPreviousRequest->next = request->next;
            } else {
                requests = (WorldBlockRequest *)request->next;
            }
            request->next = (int)freeBlockRequests;
            freeBlockRequests = request;
        }
    }
    for (request = requests; request; request = QueueWorldBlockRequest(request)) {
    }
}

/* WHAT IT DOES: Gives the number of a block from its column and row.
 * HOW: Goes over the edges of the map, which has 9 by 7 blocks.
 * Entry: the column and the row.
 * Exit: 0 to 62. */
/* @implements 0x00746DE0 ff7 GetWorldBlockNumber */
int GetWorldBlockNumber(s16 column, s16 row)
{
    if (column < 0) {
        column += 9;
    }
    if (column >= 9) {
        column -= 9;
    }
    if (row < 0) {
        row += 7;
    }
    if (row >= 7) {
        row -= 7;
    }
    return row * 9 + column;
}

/* WHAT IT DOES: Gives a request for a block its slot and puts it into the queue.
 * HOW: Without a free slot the request is dropped.
 * Entry: the request.
 * Exit: the request that came after it in its old list. */
/* @implements 0x00746E44 ff7 QueueWorldBlockRequest */
WorldBlockRequest *QueueWorldBlockRequest(WorldBlockRequest *request)
{
    WorldBlockRequest *next;
    WorldBlockSlot *slot;

    next = 0;
    slot = TakeWorldBlockSlot();
    if (slot) {
        request->slot = (int)slot - (int)&worldBlockSlots[0].next >> 3;
        worldBlockSlots[request->slot].blockNumber = request->blockNumber;
        next = (WorldBlockRequest *)request->next;
        request->next = (int)queuedBlockRequests;
        queuedBlockRequests = request;
    } else {
        next = (WorldBlockRequest *)request->next;
        request->next = (int)freeBlockRequests;
        freeBlockRequests = request;
    }
    return next;
}

/* WHAT IT DOES: Takes a slot for a new block.
 * HOW: Takes a free one, or the last of the loaded ones, which was not needed for the longest
 *      time. The only loaded one is never taken. The slot joins the list of those that wait to
 *      be read.
 * Entry: nothing.
 * Exit: the slot or 0. */
/* @implements 0x00746EC6 ff7 TakeWorldBlockSlot */
WorldBlockSlot *TakeWorldBlockSlot(void)
{
    WorldBlockSlot *thisPrevious;
    WorldBlockSlot *slot;

    slot = 0;
    if (freeBlockSlots) {
        slot = freeBlockSlots;
        freeBlockSlots = (WorldBlockSlot *)slot->next;
    } else {
        slot = loadedBlockSlots;
        if (slot) {
            for (thisPrevious = 0; slot->next; thisPrevious = slot, slot = (WorldBlockSlot *)slot->next) {
            }
            if (thisPrevious) {
                thisPrevious->next = 0;
            } else {
                slot = 0;
            }
        }
    }
    if (slot) {
        slot->next = (int)pendingBlockSlots;
        pendingBlockSlots = slot;
    }
    return slot;
}

/* WHAT IT DOES: Reads the block that is nearest to a mesh.
 * HOW: Only when nothing is being read and the file loader is free. The number of each block is
 *      taken apart by 4 instead of 9 and compared with the column and row of a mesh, so the
 *      order is not really by distance.
 * Entry: column and row of the mesh.
 * Exit: nothing. */
/* @implements 0x00746F59 ff7 ReadNearestWorldBlock */
void ReadNearestWorldBlock(s16 column, s16 row)
{
    int oneRowGap;
    WorldBlockRequest *nearestBefore;
    int nearestDistance;
    WorldBlockRequest *curNearest;
    int theColumnGap;
    int theRow;
    int theColumn;
    WorldBlockRequest *thisPrevious;
    WorldBlockRequest *request;
    int distance;

    if (!blockReadTimer && (queuedBlockRequests && ClaimWorldLoader(0))) {
        nearestBefore = 0;
        curNearest = nearestBefore;
        nearestDistance = 0x7fff;
        thisPrevious = 0;
        for (request = queuedBlockRequests; request; thisPrevious = request, request = (WorldBlockRequest *)request->next) {
            theRow = request->blockNumber / 4;
            theColumn = request->blockNumber - theRow * 4;
            theColumnGap = theColumn - column > 0 ? theColumn - column : -(theColumn - column);
            if (theColumnGap > 18) {
                theColumnGap = 36 - theColumnGap;
            }
            oneRowGap = theRow - row > 0 ? theRow - row : -(theRow - row);
            if (oneRowGap > 14) {
                oneRowGap = 28 - oneRowGap;
            }
            distance = theColumnGap + oneRowGap;
            if (nearestDistance > distance) {
                nearestDistance = distance;
                curNearest = request;
                nearestBefore = thisPrevious;
            }
        }
        if (!curNearest) {
            ReportWorldError(34);
        }
        TakeWorldBlockRequest(curNearest, nearestBefore);
    }
}

/* WHAT IT DOES: Takes a request out of the queue and reads its block.
 * HOW: The request goes back to the free ones.
 * Entry: the request and the one before it in the queue, or 0.
 * Exit: nothing. */
/* @implements 0x007470BA ff7 TakeWorldBlockRequest */
void TakeWorldBlockRequest(WorldBlockRequest *request, WorldBlockRequest *previous)
{
    if (previous) {
        previous->next = request->next;
    } else {
        queuedBlockRequests = (WorldBlockRequest *)request->next;
    }
    ReadWorldBlock(request);
    request->next = (int)freeBlockRequests;
    freeBlockRequests = request;
}

/* WHAT IT DOES: Reads a block of the map from the file.
 * HOW: On the overworld the blocks 50, 41, 42, 60, 47 and 48 are replaced by 63 to 68 as the
 *      story goes on. Under water the file has 3 by 4 blocks, in the snowfield 2 by 2; the
 *      number is worked out from the column and row on the overworld.
 * Entry: the request with block and slot.
 * Exit: nothing. */
/* @implements 0x007470FC ff7 ReadWorldBlock */
void ReadWorldBlock(WorldBlockRequest *request)
{
    int fileBlock;
    int theBlockF;
    int curBlockE;
    int blockD;
    int blockC;
    int secondChoice;
    int firstChoice;
    int snowRowWord;
    int snowColumn;
    int seaRow;
    int thisSeaColumn;
    int mapKind;
    int oneFilePlace;

    mapKind = GetWorldMapKind();
    if (!mapKind) {
        if (worldChangeStage > 0 && request->blockNumber == 50) {
            firstChoice = 63;
        } else {
            if (worldChangeStage > 1 && request->blockNumber == 41) {
                secondChoice = 64;
            } else {
                if (worldChangeStage > 1 && request->blockNumber == 42) {
                    blockC = 65;
                } else {
                    if (worldChangeStage > 2 && request->blockNumber == 60) {
                        blockD = 66;
                    } else {
                        if (worldChangeStage > 3 && request->blockNumber == 47) {
                            curBlockE = 67;
                        } else {
                            if (worldChangeStage > 3 && request->blockNumber == 48) {
                                theBlockF = 68;
                            } else {
                                theBlockF = request->blockNumber;
                            }
                            curBlockE = theBlockF;
                        }
                        blockD = curBlockE;
                    }
                    blockC = blockD;
                }
                secondChoice = blockC;
            }
            firstChoice = secondChoice;
        }
        fileBlock = firstChoice;
    } else {
        fileBlock = request->blockNumber;
    }
    worldFileBlock = fileBlock;
    oneFilePlace = worldFileBlock;
    if (mapKind == 2) {
        seaRow = worldFileBlock / 9 - 2;
        if (seaRow < 0) {
            seaRow += 4;
        } else if (seaRow > 3) {
            seaRow -= 4;
        }
        thisSeaColumn = worldFileBlock % 9 - 3;
        if (thisSeaColumn < 0) {
            thisSeaColumn += 3;
        } else if (thisSeaColumn > 2) {
            thisSeaColumn -= 3;
        }
        oneFilePlace = seaRow * 3 + thisSeaColumn;
    } else if (mapKind == 3) {
        snowRowWord = worldFileBlock / 9;
        if (snowRowWord >= 3) {
            snowRowWord -= 7;
        }
        if (snowRowWord < 0) {
            snowRowWord += 2;
        } else if (snowRowWord > 1) {
            snowRowWord -= 2;
        }
        snowColumn = worldFileBlock % 9;
        if (snowColumn >= 4) {
            snowColumn -= 9;
        }
        if (snowColumn < 0) {
            snowColumn += 2;
        } else if (snowColumn > 1) {
            snowColumn -= 2;
        }
        oneFilePlace = snowColumn + snowRowWord * 2;
    }
    ReadWorldFile(GetWorldFilePath(0, mapKind), oneFilePlace * 0xb800, 0xb800, (MemoryBlock *)((int)worldBlockData + request->slot * 0xb800), 0);
    blockReadTimer = worldFrameStep * 5;
    readingBlockSlot = request->slot;
    MarkWorldBlockRead();
}

/* WHAT IT DOES: Takes over a block that has been read.
 * HOW: The slot moves from the waiting to the loaded ones, and the meshes that wait for the
 *      block are queued for unpacking. The next block is only read when a count of up to five
 *      steps has run out.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0074738D ff7 FinishReadWorldBlock */
void FinishReadWorldBlock(void)
{
    WorldBlockSlot *thisPrevious;
    WorldBlockSlot *slot;

    if (blockReadTimer < worldFrameStep * 5 && readingBlockSlot >= 0) {
        thisPrevious = 0;
        for (slot = pendingBlockSlots; slot && (int)slot != (int)&worldBlockSlots[0].next + readingBlockSlot * 8; thisPrevious = slot, slot = (WorldBlockSlot *)slot->next) {
        }
        if (!slot) {
            ReportWorldError(11);
        }
        if (thisPrevious) {
            thisPrevious->next = slot->next;
        } else {
            pendingBlockSlots = (WorldBlockSlot *)slot->next;
        }
        slot->next = (int)loadedBlockSlots;
        loadedBlockSlots = slot;
        QueueWorldBlockMeshes(slot);
        readingBlockSlot = -1;
    }
    blockReadTimer -= blockReadTimer && blockReadTimer < worldFrameStep * 5;
}

/* WHAT IT DOES: Marks the block as read and gives the file loader free.
 * HOW: The reading waits for the file, so this comes right after it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00747482 ff7 MarkWorldBlockRead */
void MarkWorldBlockRead(void)
{
    if (readingBlockSlot >= 0) {
        blockReadTimer = worldFrameStep * 5 - 1;
        ReleaseWorldLoader(0);
    }
}

/* WHAT IT DOES: Counts the slots that wait for their block.
 * HOW: Walks the list.
 * Entry: nothing.
 * Exit: the number. */
/* @implements 0x007474AA ff7 CountPendingWorldBlocks */
s16 CountPendingWorldBlocks(void)
{
    int count;
    WorldBlockSlot *slot;

    count = 0;
    for (slot = pendingBlockSlots; slot; count++, slot = (WorldBlockSlot *)slot->next) {
    }
    return count;
}

/* WHAT IT DOES: Queues all waiting meshes of a block for unpacking.
 * HOW: A block has 4 by 4 meshes.
 * Entry: the slot of the block.
 * Exit: nothing. */
/* @implements 0x007474E2 ff7 QueueWorldBlockMeshes */
void QueueWorldBlockMeshes(WorldBlockSlot *slot)
{
    WorldMesh *mesh;

    for (mesh = waitingWorldMeshes; mesh; mesh = (WorldMesh *)mesh->next) {
        if ((mesh->row >> 2) * 9 + (mesh->column >> 2) == slot->blockNumber) {
            QueueWorldMeshUnpack(mesh);
        }
    }
}

/* WHAT IT DOES: Queues a mesh for unpacking.
 * HOW: Does nothing when the same mesh is in the queue. The new one comes to the front.
 * Entry: the mesh.
 * Exit: nothing. */
/* @implements 0x00747534 ff7 QueueWorldMeshUnpack */
void QueueWorldMeshUnpack(WorldMesh *mesh)
{
    WorldUnpackRequest *request;

    for (request = queuedUnpackRequests; request && (request->mesh->column != mesh->column || request->mesh->row != mesh->row); request = (WorldUnpackRequest *)request->next) {
    }
    if (!request) {
        if (!freeUnpackRequests) {
            ReportWorldError(22);
        }
        request = freeUnpackRequests;
        freeUnpackRequests = (WorldUnpackRequest *)request->next;
        request->next = (int)queuedUnpackRequests;
        queuedUnpackRequests = request;
        request->mesh = mesh;
    }
}

/* WHAT IT DOES: Unpacks meshes from the queue.
 * HOW: Unpacks all of them at the start of the map and later one in each frame. A mesh whose
 *      block is not loaded stays in the queue; as long as that is so at the start of the map,
 *      the loop goes round without an end.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007475C8 ff7 UnpackWorldMeshes */
void UnpackWorldMeshes(void)
{
    WorldBlockSlot *slot_kept;
    int block;
    WorldMesh *onePrevious;
    int isDone;
    WorldUnpackRequest *entry;
    WorldMesh *mesh;

    for (isDone = 0; queuedUnpackRequests && !isDone; isDone = isWorldGroundStarted) {
        entry = queuedUnpackRequests;
        if (!entry->mesh) {
            ReportWorldError(12);
        }
        block = (entry->mesh->row >> 2) * 9 + (entry->mesh->column >> 2);
        for (slot_kept = loadedBlockSlots; slot_kept && slot_kept->blockNumber != block; slot_kept = (WorldBlockSlot *)slot_kept->next) {
        }
        if (slot_kept) {
            PrepareWorldMesh(entry->mesh, slot_kept);
            onePrevious = 0;
            for (mesh = waitingWorldMeshes; mesh && mesh != entry->mesh; onePrevious = mesh, mesh = (WorldMesh *)mesh->next) {
            }
            if (!mesh) {
                ReportWorldError(23);
            }
            if (onePrevious) {
                onePrevious->next = mesh->next;
            } else {
                waitingWorldMeshes = (WorldMesh *)mesh->next;
            }
            mesh->next = (int)loadedWorldMeshes;
            loadedWorldMeshes = mesh;
            queuedUnpackRequests = (WorldUnpackRequest *)entry->next;
            entry->next = (int)freeUnpackRequests;
            freeUnpackRequests = entry;
        }
    }
    isWorldGroundStarted = 1;
}

/* WHAT IT DOES: Unpacks one mesh and finds its parts.
 * HOW: A block starts with the places of its 16 meshes. An unpacked mesh has two counts, the
 *      triangles, the corner points and the normals, and at most 4608 bytes. The texture
 *      corners are moved 1 towards the middle.
 * Entry: the mesh and the slot of its block.
 * Exit: nothing. */
/* @implements 0x0074771A ff7 PrepareWorldMesh */
void PrepareWorldMesh(WorldMesh *mesh, WorldBlockSlot *slot)
{
    WorldMeshHeader *header;
    WorldMeshHeader *unpacked;
    u32 *blockData;

    blockData = (u32 *)((int)worldBlockData + ((int)slot - (int)&worldBlockSlots[0].next >> 3) * 0xb800);
    unpacked = (WorldMeshHeader *)(((int)mesh - (int)&worldMeshRecords[0].next) / 24 * 0x1200 + (int)worldMeshData);
    *(int *)&blockData += (blockData[((mesh->row & 3) * 4 | mesh->column & 3)] >> 2) * 4;
    UnpackWorldMesh((u8 *)blockData, (u8 *)unpacked);
    header = unpacked;
    mesh->triangles = (WorldTriangle *)((int)header + 4);
    mesh->triangleCount = header->triangleCount;
    mesh->vertices = (WorldVertex *)((int)mesh->triangles + mesh->triangleCount * 12);
    mesh->normals = (int)mesh->vertices + header->vertexCount * 8;
    ShrinkWorldTextureCorners(mesh->triangles, (int)mesh->triangles + mesh->triangleCount * 12, 1);
}

/* WHAT IT DOES: Asks for the meshes in view around a place.
 * HOW: Does nothing while 16 meshes or more wait. Marks the meshes in view among the 5 by 5
 *      around, takes away those that are loaded or on their way, and takes a mesh for each that
 *      is left. When its block is loaded it is queued for unpacking; else the block is asked
 *      for.
 * Entry: the place and the angle of the view.
 * Exit: nothing. */
/* @implements 0x0074780A ff7 RequestWorldMeshesAround */
void RequestWorldMeshesAround(WorldProbe *place, s16 viewAngle)
{
    WorldBlockSlot *loadedBlockHeld;
    s16 columnKept;
    s16 block;
    s16 centreRow;
    s16 rowStep;
    s16 columnStep;
    int isWantedHeld[25];
    s16 thisCentreColumn;
    WorldBlockRequest *request;
    s16 ownMeshRow;
    WorldMesh *theMesh;

    if (DropOldWorldMeshes() >= 16) {
    } else {
        GetWorldMeshPlace(place, 0, &thisCentreColumn, &centreRow);
        FindVisibleWorldMeshes(place, viewAngle, isWantedHeld);
        for (theMesh = loadedWorldMeshes; theMesh; theMesh = (WorldMesh *)theMesh->next) {
            if (GetWorldMeshOffset(theMesh, thisCentreColumn, centreRow, &columnStep, &rowStep)) {
                *(int *)((char *)isWantedHeld + (rowStep + 2) * 20 + columnStep * 4 + 8) = 0;
            }
        }
        for (theMesh = waitingWorldMeshes; theMesh; theMesh = (WorldMesh *)theMesh->next) {
            if (GetWorldMeshOffset(theMesh, thisCentreColumn, centreRow, &columnStep, &rowStep)) {
                *(int *)((char *)isWantedHeld + (rowStep + 2) * 20 + columnStep * 4 + 8) = 0;
            }
        }
        for (rowStep = 0; rowStep < 5; rowStep++) {
            for (columnStep = 0; columnStep < 5; columnStep++) {
                if (*(int *)((char *)isWantedHeld + rowStep * 20 + columnStep * 4)) {
                    columnKept = columnStep + thisCentreColumn + (-2);
                    if (columnKept < 0) {
                        columnKept += 36;
                    } else if (columnKept >= 36) {
                        columnKept -= 36;
                    }
                    ownMeshRow = rowStep + centreRow + (-2);
                    if (ownMeshRow < 0) {
                        ownMeshRow += 28;
                    } else if (ownMeshRow >= 28) {
                        ownMeshRow -= 28;
                    }
                    theMesh = TakeWorldMesh();
                    if (theMesh) {
                        theMesh->column = columnKept;
                        theMesh->row = ownMeshRow;
                        *(int *)&block = (ownMeshRow >> 2) * 9 + (columnKept >> 2);
                        loadedBlockHeld = FindLoadedWorldBlock(block);
                        if (loadedBlockHeld) {
                            QueueWorldMeshUnpack(theMesh);
                        } else {
                            if (!IsWorldBlockPending(block)) {
                                if (!freeBlockRequests) {
                                    ReportWorldError(15);
                                }
                                request = freeBlockRequests;
                                freeBlockRequests = (WorldBlockRequest *)request->next;
                                request->blockNumber = block;
                                QueueWorldBlockRequest(request);
                            }
                        }
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Finds the slot of a loaded block.
 * HOW: Moves it to the front of the list, so that it is kept longest.
 * Entry: the number of the block.
 * Exit: the slot or 0. */
/* @implements 0x00747AB6 ff7 FindLoadedWorldBlock */
WorldBlockSlot *FindLoadedWorldBlock(s16 blockNumber)
{
    WorldBlockSlot *thisPrevious;
    WorldBlockSlot *slot;

    thisPrevious = 0;
    for (slot = loadedBlockSlots; slot && slot->blockNumber != blockNumber; thisPrevious = slot, slot = (WorldBlockSlot *)slot->next) {
    }
    if (slot && thisPrevious) {
        thisPrevious->next = slot->next;
        slot->next = (int)loadedBlockSlots;
        loadedBlockSlots = slot;
    }
    return slot;
}

/* WHAT IT DOES: Tells whether a block is on its way.
 * HOW: Looks through the slots that wait for their block.
 * Entry: the number of the block.
 * Exit: 1 or 0. */
/* @implements 0x00747B22 ff7 IsWorldBlockPending */
int IsWorldBlockPending(s16 blockNumber)
{
    WorldBlockSlot *slot;

    for (slot = pendingBlockSlots; slot && slot->blockNumber != blockNumber; slot = (WorldBlockSlot *)slot->next) {
    }
    return slot != 0;
}

/* WHAT IT DOES: Gives up meshes that have waited for more than 150 frames.
 * HOW: They go back to the free ones and leave the queue for unpacking, too.
 * Entry: nothing.
 * Exit: the number of meshes that still wait. */
/* @implements 0x00747B5C ff7 DropOldWorldMeshes */
int DropOldWorldMeshes(void)
{
    int theCount;
    WorldMesh *meshBefore;
    WorldUnpackRequest *requestBefore;
    WorldUnpackRequest *entry;
    WorldMesh *mesh;

    theCount = 0;
    meshBefore = 0;
    mesh = waitingWorldMeshes;
    while (mesh) {
        if (mesh->waitFrames++ >= 150) {
            if (meshBefore) {
                meshBefore->next = mesh->next;
            } else {
                waitingWorldMeshes = (WorldMesh *)mesh->next;
            }
            mesh->next = (int)freeWorldMeshes;
            freeWorldMeshes = mesh;
            requestBefore = 0;
            for (entry = queuedUnpackRequests; entry && entry->mesh != mesh; requestBefore = entry, entry = (WorldUnpackRequest *)entry->next) {
            }
            if (entry) {
                if (requestBefore) {
                    requestBefore->next = entry->next;
                } else {
                    queuedUnpackRequests = (WorldUnpackRequest *)entry->next;
                }
                entry->next = (int)freeUnpackRequests;
                freeUnpackRequests = entry;
            }
            mesh = meshBefore ? (WorldMesh *)meshBefore->next : waitingWorldMeshes;
        } else {
            meshBefore = mesh;
            mesh = (WorldMesh *)mesh->next;
            theCount++;
        }
    }
    return theCount;
}

/* WHAT IT DOES: Marks which of the 5 by 5 meshes around a place are in view.
 * HOW: Makes two directions, 79 degrees to the left and to the right of the view, and takes the
 *      meshes between them. The 3 by 3 in the middle are always in.
 * Entry: the place, the angle of the view and the table for the 25 marks.
 * Exit: nothing. */
/* @implements 0x00747C84 ff7 FindVisibleWorldMeshes */
void FindVisibleWorldMeshes(WorldProbe *place, s16 viewAngle, void *isVisible)
{
    int leftCross;
    int thisLeftCrossY;
    int curUnused[2];
    int matrix[8];
    s16 ahead[2];
    s16 aheadZ[2];
    int insideX;
    int insideY;
    int placeZ;
    int oneNotUsed;
    s16 rowVal;
    s16 column;
    int myGapX;
    int thisOffsetY;
    int oneOffsetZ;
    int spare;
    int flag;
    int curZeroX;
    int oneMoveY;
    int oneZeroZ;
    int moveRest;
    s16 turn[2];
    s16 roll[2];
    int edgeB[4];
    int crossB;
    int thisRightCrossY;
    int unused_kept[2];
    int leftEdgeNow[4];

    ahead[0] = 0;
    ahead[1] = 0;
    aheadZ[0] = 0xf000;
    aheadZ[1] = 0;
    turn[0] = 0;
    turn[1] = 0;
    roll[0] = 0;
    roll[1] = 0;
    curZeroX = 0;
    oneMoveY = 0;
    oneZeroZ = 0;
    moveRest = 0;
    PsxTransMatrix((PsxMatrixNode *)matrix, (EffectScratchWork *)&curZeroX);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    turn[1] = -viewAngle + 896;
    PsxRotMatrix((EffectScratchVector *)turn, (PsxTurnMatrix *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxRotTrans((EffectScratchVector *)ahead, (EffectScratchWork *)leftEdgeNow, &flag);
    turn[1] = -viewAngle - 896;
    PsxRotMatrix((EffectScratchVector *)turn, (PsxTurnMatrix *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxRotTrans((EffectScratchVector *)ahead, (EffectScratchWork *)edgeB, &flag);
    insideX = (place->x & 0x1fff) - 0x1000;
    insideY = 0;
    placeZ = (place->z & 0x1fff) - 0x1000;
    thisOffsetY = 0;
    for (rowVal = 0xfffe; rowVal <= 2; rowVal++) {
        for (column = 0xfffe; column <= 2; column++) {
            if ((column > 0 ? column : -column) <= 1 && (rowVal > 0 ? rowVal : -rowVal) <= 1) {
                *(int *)((char *)isVisible + (rowVal + 2) * 20 + column * 4 + 8) = 1;
            } else {
                myGapX = (column << 13) - insideX;
                oneOffsetZ = (rowVal << 13) - placeZ;
                PsxOuterProduct12((ScaleWork *)leftEdgeNow, (ScaleWork *)&myGapX, (EffectScratchWork *)&leftCross);
                PsxOuterProduct12((ScaleWork *)edgeB, (ScaleWork *)&myGapX, (EffectScratchWork *)&crossB);
                *(int *)((char *)isVisible + (rowVal + 2) * 20 + column * 4 + 8) = thisLeftCrossY < 0 && thisRightCrossY > 0;
            }
        }
    }
}

/* WHAT IT DOES: Gives how many meshes one mesh is away from another and whether it is near.
 * HOW: Takes the shorter way over the edges of the map.
 * Entry: the mesh, column and row of the other one, and where the two numbers go.
 * Exit: 1 when both are at most 2, else 0. */
/* @implements 0x00747F04 ff7 GetWorldMeshOffset */
int GetWorldMeshOffset(WorldMesh *mesh, s16 columnArg, s16 rowArg, s16 *columnsOut, s16 *rowsOut)
{
    *columnsOut = mesh->column - columnArg;
    if (*columnsOut > 18) {
        *columnsOut -= 36;
    } else if (*columnsOut < -18) {
        *columnsOut += 36;
    }
    *rowsOut = mesh->row - rowArg;
    if (*rowsOut > 14) {
        *rowsOut -= 28;
    } else if (*rowsOut < -14) {
        *rowsOut += 28;
    }
    return (*columnsOut > 0 ? *columnsOut : -*columnsOut) <= 2 && (*rowsOut > 0 ? *rowsOut : -*rowsOut) <= 2;
}

/* WHAT IT DOES: Takes a mesh record for a new part of the ground.
 * HOW: Takes a free one, or the last of the loaded ones, which was not drawn for the longest
 *      time. The entities forget what they found in it. The record joins the list of those that
 *      wait.
 * Entry: nothing.
 * Exit: the mesh or 0. */
/* @implements 0x00748003 ff7 TakeWorldMesh */
WorldMesh *TakeWorldMesh(void)
{
    WorldMesh *previous;
    WorldMesh *theMesh;

    theMesh = 0;
    if (freeWorldMeshes) {
        theMesh = freeWorldMeshes;
        freeWorldMeshes = (WorldMesh *)theMesh->next;
    } else if (loadedWorldMeshes) {
        previous = 0;
        for (theMesh = loadedWorldMeshes; theMesh->next; previous = theMesh, theMesh = (WorldMesh *)theMesh->next) {
        }
        if (previous) {
            previous->next = 0;
        } else {
            loadedWorldMeshes = 0;
        }
        ForgetWorldMeshGround(theMesh->column, theMesh->row);
    }
    if (theMesh) {
        theMesh->next = (int)waitingWorldMeshes;
        waitingWorldMeshes = theMesh;
        theMesh->waitFrames = 0;
    }
    return theMesh;
}

/* WHAT IT DOES: Draws the meshes of the ground in view and finds the ground under the player's
 *      next place.
 * HOW: The step from the old to the new place is tried in 16 directions: eight that turn away
 *      to one side by more and more, and eight to the other. Each is a record with five places.
 *      A queue of up to 10 records starts with the first; the mesh of each is drawn, the places
 *      in it are tested, and a record that needs another mesh joins the queue. The first record
 *      of the present side whose five places all have ground gives the new place; the other
 *      side counts only after 8 frames without one, and becomes the present side. When none
 *      fits the step is taken back; on ground 14, a rope bridge, the player is then held for 5
 *      frames, in which wider turns are tried. After that the other loaded meshes in view are
 *      drawn. Meshes that were drawn move to the front of the list. When a mesh is missing the
 *      search ends and the player is not drawn.
 * Entry: the place in the last frame, the place to draw around, the wanted new place and the
 *        angle of the view.
 * Exit: nothing. */
/* @implements 0x007480BC ff7 DrawWorldGround */
void DrawWorldGround(EffectScratchWork *oldPlace, WorldProbe *place, WorldProbe *newPlace, s16 viewAngle)
{
    WorldProbe probes[16];
    int matrix[8];
    WorldProbe **queue_end_held;
    s16 curTurnStep;
    s16 theRow;
    int placeInside[2];
    s16 rowStep;
    WorldProbe **queueAtUsed;
    s16 columnStep;
    WorldProbe *probe;
    WorldProbe *queueHeld[10];
    s16 theStep[2];
    s16 stepZNow;
    WorldMesh *thisPrevious;
    int visible[25];
    s16 ownColumn;
    int foundPlace;
    s16 meshOffsetSpace[2];
    s16 meshOffsetZUsed;
    int distance;
    WorldProbe **thisQueued;
    WorldProbe *waiting;
    int theViewCentre[4];
    s16 turn[2];
    s16 turnZNow;
    WorldMesh *firstDrawnNow;
    WorldMesh *lastDrawnPtr;
    s16 playerColumnHeld;
    s16 centreRowLocal;
    s16 viewInside[2];
    s16 viewInsideZVar;
    WorldMesh *theMesh;

    foundPlace = 0;
    firstDrawnNow = 0;
    lastDrawnPtr = 0;
    wasWorldGroundSearched = 0;
    theStep[1] = 0;
    distance = newPlace->x - oldPlace->x;
    if (distance < -0x24000) {
        distance += 0x48000;
    } else if (distance >= 0x24000) {
        distance -= 0x48000;
    }
    theStep[0] = distance;
    distance = newPlace->z - oldPlace->z;
    if (distance < -0x1c000) {
        distance += 0x38000;
    } else if (distance >= 0x1c000) {
        distance -= 0x38000;
    }
    stepZNow = distance;
    PsxTransMatrix((PsxMatrixNode *)matrix, oldPlace);
    turnZNow = 0;
    turn[0] = turnZNow;
    GetWorldMeshPlace(place, (EffectScratchVector *)placeInside, &playerColumnHeld, &centreRowLocal);
    MoveWorldViewCentre(place, 0);
    GetWorldViewCentre((int)theViewCentre);
    GetWorldMeshPlace((WorldProbe *)theViewCentre, (EffectScratchVector *)viewInside, &ownColumn, &theRow);
    if (ownColumn - playerColumnHeld > 18) {
        ownColumn -= 36;
    } else if (ownColumn - playerColumnHeld < -18) {
        ownColumn += 36;
    }
    if (theRow - centreRowLocal > 14) {
        theRow -= 28;
    } else if (theRow - centreRowLocal < -14) {
        theRow += 28;
    }
    if (ownColumn > playerColumnHeld) {
        viewInside[0] += 0x2000;
    } else if (ownColumn < playerColumnHeld) {
        viewInside[0] -= 0x2000;
    }
    if (theRow > centreRowLocal) {
        viewInsideZVar += 0x2000;
    } else if (theRow < centreRowLocal) {
        viewInsideZVar -= 0x2000;
    }
    if (ShowsWorldPositionText()) {
        sprintf((int)worldPositionText, (int)worldPositionFormat, playerColumnHeld / 10, playerColumnHeld % 10, centreRowLocal / 10, centreRowLocal % 10, place->x & 0x1fff, place->z & 0x1fff);
    }
    turn[1] = 0;
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    distance = GetPlayerEntityModel() - 5 ? 200 : 350;
    *(int *)&curTurnStep = 0x500 << (worldStepOutStage == 1 || worldBridgeHold) >> 3;
    for (probe = probes; probe < &probes[8]; probe++) {
        SetWorldProbe(probe, (EffectScratchVector *)theStep, (EffectScratchVector *)turn, distance);
        turn[1] += curTurnStep;
    }
    turn[1] = 0;
    for (probe = &probes[8]; probe < &probes[16]; probe++) {
        SetWorldProbe(probe, (EffectScratchVector *)theStep, (EffectScratchVector *)turn, distance);
        turn[1] -= curTurnStep;
    }
    queueHeld[0] = probes;
    queue_end_held = &queueHeld[1];
    queueAtUsed = queueHeld;
    while (queueAtUsed < queue_end_held) {
        ownColumn = (*queueAtUsed)->column;
        theRow = (*queueAtUsed)->row;
        if (queueAtUsed == queueHeld) {
            ShowPlayerEntity();
        }
        queueAtUsed++;
        thisPrevious = 0;
        for (theMesh = loadedWorldMeshes; theMesh && (theMesh->column != ownColumn || theMesh->row != theRow); thisPrevious = theMesh, theMesh = (WorldMesh *)theMesh->next) {
        }
        if (!theMesh) {
            HidePlayerEntity();
            goto bridgeDone;
        }
        if (thisPrevious) {
            thisPrevious->next = theMesh->next;
        } else {
            loadedWorldMeshes = (WorldMesh *)theMesh->next;
        }
        theMesh->next = 0;
        if (!firstDrawnNow) {
            lastDrawnPtr = theMesh;
            firstDrawnNow = lastDrawnPtr;
        }
        if (!lastDrawnPtr) {
            ReportWorldError(17);
        }
        lastDrawnPtr->next = (int)theMesh;
        lastDrawnPtr = theMesh;
        GetWorldMeshOffset(theMesh, playerColumnHeld, centreRowLocal, &columnStep, &rowStep);
        meshOffsetSpace[0] = (columnStep << 13) - viewInside[0];
        meshOffsetSpace[1] = -viewInside[1];
        meshOffsetZUsed = (rowStep << 13) - viewInsideZVar;
        SetWorldPointMatrix((int)meshOffsetSpace);
        TurnWorldMeshVertices(theMesh->vertices, GetWorldCurveStart());
        PsxReadRotMatrix((PsxMatrixNode *)matrix);
        if (queueAtUsed == &queueHeld[1]) {
            SwingRopeBridge(playerColumnHeld, centreRowLocal);
        }
        waiting = TestWorldProbes(theMesh, (WorldProbe *)((int)probes + worldProbeSide * 0x780), ownColumn, theRow);
        if (waiting) {
            for (thisQueued = queueAtUsed; thisQueued < queue_end_held && ((*thisQueued)->column != waiting->column || (*thisQueued)->row != waiting->row); thisQueued++) {
            }
            if (thisQueued >= queue_end_held) {
                if (queue_end_held < &queueHeld[10]) {
                    *queue_end_held = waiting;
                    queue_end_held++;
                } else {
                    ReportWorldError(20);
                }
            }
        }
        waiting = TestWorldProbes(theMesh, (WorldProbe *)((int)probes + !worldProbeSide * 0x780), ownColumn, theRow);
        if (waiting) {
            for (thisQueued = queueAtUsed; thisQueued < queue_end_held && ((*thisQueued)->column != waiting->column || (*thisQueued)->row != waiting->row); thisQueued++) {
            }
            if (thisQueued >= queue_end_held) {
                if (queue_end_held < &queueHeld[10]) {
                    *queue_end_held = waiting;
                    queue_end_held++;
                } else {
                    ReportWorldError(21);
                }
            }
        }
        for (probe = probes; probe < &probes[16]; probe++) {
            for (waiting = probe; (u32)waiting < (int)probe + 240; *(int *)&waiting += 48) {
                if (waiting->column == ownColumn && (waiting->row == theRow && waiting->state == 1)) {
                    waiting->state = 4;
                }
            }
        }
        PsxSetRotMatrix((PsxTurnMatrix *)matrix);
        PlaceEntitiesOnMesh(theMesh);
        SetWorldPointMatrix((int)meshOffsetSpace);
        ProjectWorldMeshVertices();
        DrawWorldMeshTriangles(theMesh->triangles, (int)theMesh->triangles + theMesh->triangleCount * 12, theMesh->normals, AllocWorldPrims(theMesh->triangleCount));
    }
    for (probe = (WorldProbe *)((int)probes + worldProbeSide * 0x780); (u32)probe < (int)&probes[8] + worldProbeSide * 0x780 && (probe->state != 2 || (probe->stateWest != 2 || (probe->stateEast != 2 || (probe->stateNorth != 2 || probe->stateSouth != 2)))); probe++) {
    }
    if ((u32)probe < (int)&probes[8] + worldProbeSide * 0x780) {
        *(Block16 *)foundWorldPlace = *(Block16 *)probe;
        foundWorldHeight = probe->height;
        SetPlayerGroundInfo(probe->groundInfo);
        MovePlayerEntitySmoothly((WorldPosition *)foundWorldPlace);
        foundPlace = (int)foundWorldPlace;
        if (isChocoboPathWanted) {
            isChocoboPathWanted = 0;
            StartChocoboPath(probe->mesh, (WorldTriangle *)probe->triangle);
        }
        playerGroundMesh = probe->mesh;
        playerGroundTriangle = (WorldTriangle *)probe->triangle;
        playerTriangleCopy = (WorldTriangle *)probe->triangle;
        EaseActiveTurnOffset(probe->turn);
    } else if (probeSideFrames >= 8) {
        for (probe = (WorldProbe *)((int)probes + !worldProbeSide * 0x780); (u32)probe < (int)&probes[8] + !worldProbeSide * 0x780 && (probe->state != 2 || (probe->stateWest != 2 || (probe->stateEast != 2 || (probe->stateNorth != 2 || probe->stateSouth != 2)))); probe++) {
        }
        if ((u32)probe < (int)&probes[8] + !worldProbeSide * 0x780) {
            *(Block16 *)foundWorldPlace = *(Block16 *)probe;
            foundWorldHeight = probe->height;
            SetPlayerGroundInfo(probe->groundInfo);
            MovePlayerEntitySmoothly((WorldPosition *)foundWorldPlace);
            foundPlace = (int)foundWorldPlace;
            if (isChocoboPathWanted) {
                isChocoboPathWanted = 0;
                StartChocoboPath(probe->mesh, (WorldTriangle *)probe->triangle);
            }
            playerGroundMesh = probe->mesh;
            playerGroundTriangle = (WorldTriangle *)probe->triangle;
            playerTriangleCopy = (WorldTriangle *)probe->triangle;
            EaseActiveTurnOffset(probe->turn);
            worldProbeSide = !worldProbeSide;
            probeSideFrames = 0;
        }
    }
    wasWorldGroundSearched = 1;
    if (foundPlace && worldStepOutStage) {
        worldStepOutStage = 0;
    } else if (!foundPlace && worldStepOutStage == 2) {
        worldStepOutStage = 1;
    }
    worldBridgeHold -= worldBridgeHold > 0;
bridgeDone:
    if (!foundPlace) {
        RestorePlayerEntityPosition();
        if (GetPlayerTerrain() == 14) {
            worldBridgeHold = 5;
        }
    }
    probeSideFrames++;
    GetWorldMeshPlace(place, (EffectScratchVector *)placeInside, &ownColumn, &theRow);
    FindVisibleWorldMeshes(place, viewAngle, visible);
    thisPrevious = 0;
    theMesh = loadedWorldMeshes;
    while (theMesh) {
        if (GetWorldMeshOffset(theMesh, ownColumn, theRow, &columnStep, &rowStep) && *(int *)((char *)visible + (rowStep + 2) * 20 + columnStep * 4 + 8)) {
            meshOffsetSpace[0] = (columnStep << 13) - viewInside[0];
            meshOffsetSpace[1] = -viewInside[1];
            meshOffsetZUsed = (rowStep << 13) - viewInsideZVar;
            SetWorldPointMatrix((int)meshOffsetSpace);
            TurnWorldMeshVertices(theMesh->vertices, GetWorldCurveStart());
            PlaceEntitiesOnMesh(theMesh);
            SetWorldPointMatrix((int)meshOffsetSpace);
            ProjectWorldMeshVertices();
            DrawWorldMeshTriangles(theMesh->triangles, (int)theMesh->triangles + theMesh->triangleCount * 12, theMesh->normals, AllocWorldPrims(theMesh->triangleCount));
            if (thisPrevious) {
                thisPrevious->next = theMesh->next;
            } else {
                loadedWorldMeshes = (WorldMesh *)theMesh->next;
            }
            theMesh->next = 0;
            if (!firstDrawnNow) {
                lastDrawnPtr = theMesh;
                firstDrawnNow = lastDrawnPtr;
            }
            if (!lastDrawnPtr) {
                ReportWorldError(19);
            }
            lastDrawnPtr->next = (int)theMesh;
            lastDrawnPtr = theMesh;
            theMesh = thisPrevious ? (WorldMesh *)thisPrevious->next : loadedWorldMeshes;
            continue;
        }
        thisPrevious = theMesh;
        theMesh = (WorldMesh *)theMesh->next;
    }
    if (firstDrawnNow && lastDrawnPtr) {
        lastDrawnPtr->next = (int)loadedWorldMeshes;
        loadedWorldMeshes = firstDrawnNow;
    }
}

/* WHAT IT DOES: Tests the places of the eight directions on one side that lie in a given mesh.
 * HOW: Goes through 8 records of 5 places. A place in this mesh gets state 2 when ground is
 *      found there, else 3. While the player gets off something on a chocobo, the height must
 *      also be within 200 of the height now. Stops early when all places of the first record
 *      have ground.
 * Entry: the mesh, the records, and the column and row of the mesh.
 * Exit: the first place that still waits for another mesh, or 0. */
/* @implements 0x00748EC2 ff7 TestWorldProbes */
WorldProbe *TestWorldProbes(WorldMesh *mesh, WorldProbe *probes, s16 column, s16 row)
{
    int halving;
    WorldProbe *curWaiting;
    u8 myModel;
    WorldGroundCache *groundCache;
    int isComplete;
    int thisPlaceX;
    int placeYHeld;
    int notUsed[2];
    WorldProbe *probe;
    int theI;

    theI = 0;
    halving = 4;
    curWaiting = 0;
    GetPlayerEntityPosition((int)&thisPlaceX);
    groundCache = GetPlayerGroundCache();
    *(int *)&myModel = GetActiveEntityModel();
    if (GetWorldDismountStep() == 2 && IsPlayerOnChocobo()) {
        do {
            for (probe = probes + theI; (u32)probe < (int)probes + theI * 240 + 240; *(int *)&probe += 48) {
                if (probe->state == 1) {
                    if (probe->column == column && probe->row == row) {
                        probe->mesh = mesh;
                        probe->height = placeYHeld;
                        if (FindWorldGround(mesh, (int)probe + 16, groundCache, (s16 *)((int)probe + 40), (int *)((int)probe + 28), (s16 *)((int)probe + 42), myModel) && (probe->height - placeYHeld > 0 ? probe->height - placeYHeld : -(probe->height - placeYHeld)) < 200) {
                            probe->state = 2;
                        } else {
                            probe->state = 3;
                        }
                    } else if (!curWaiting) {
                        curWaiting = probe;
                    }
                }
            }
            isComplete = probes[theI].state == 2 && (probes[theI].stateWest == 2 && (probes[theI].stateEast == 2 && (probes[theI].stateNorth == 2 && probes[theI].stateSouth == 2)));
            if (!theI && isComplete) {
                break;
            }
            theI++;
            halving >>= 1;
        } while (theI < 8);
    } else {
        do {
            for (probe = probes + theI; (u32)probe < (int)probes + theI * 240 + 240; *(int *)&probe += 48) {
                if (probe->state == 1) {
                    if (probe->column == column && probe->row == row) {
                        probe->mesh = mesh;
                        probe->height = placeYHeld;
                        if (FindWorldGround(mesh, (int)probe + 16, groundCache, (s16 *)((int)probe + 40), (int *)((int)probe + 28), (s16 *)((int)probe + 42), myModel)) {
                            probe->state = 2;
                        } else {
                            probe->state = 3;
                        }
                    } else if (!curWaiting) {
                        curWaiting = probe;
                    }
                }
            }
            isComplete = probes[theI].state == 2 && (probes[theI].stateWest == 2 && (probes[theI].stateEast == 2 && (probes[theI].stateNorth == 2 && probes[theI].stateSouth == 2)));
            if (!theI && isComplete) {
                break;
            }
            theI++;
            halving >>= 1;
        } while (theI < 8);
    }
    return curWaiting;
}

/* WHAT IT DOES: Makes the five places that are tested for one direction of a step.
 * HOW: Turns the step by the angle and adds it to the old place. The other four lie the given
 *      distance to the west, east, north and south. All of them wait to be tested.
 * Entry: the record, the step, the angles and the distance.
 * Exit: nothing. */
/* @implements 0x00749273 ff7 SetWorldProbe */
void SetWorldProbe(WorldProbe *record, EffectScratchVector *step, EffectScratchVector *angles, int radius)
{
    int matrix[8];
    int thisPlaceX;
    int thisPlaceY;
    int placeZ;
    int thePlaceRest;
    int flag;
    WorldProbe *corner;

    PsxRotMatrix(angles, (PsxTurnMatrix *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    corner = record;
    PsxRotTrans(step, (EffectScratchWork *)&thisPlaceX, &flag);
    *(Block16 *)corner = *(Block16 *)&thisPlaceX;
    GetWorldMeshPlace(corner, (EffectScratchVector *)((int)corner + 16), (s16 *)((int)corner + 32), (s16 *)((int)corner + 34));
    corner->state = 1;
    corner->height = 0;
    corner->triangle = 0;
    corner->turn = angles->y;
    *(int *)&corner += 48;
    *(Block16 *)corner = *(Block16 *)&thisPlaceX;
    corner->x -= radius;
    GetWorldMeshPlace(corner, (EffectScratchVector *)((int)corner + 16), (s16 *)((int)corner + 32), (s16 *)((int)corner + 34));
    corner->state = 1;
    corner->height = 0;
    corner->triangle = 0;
    corner->turn = angles->y;
    *(int *)&corner += 48;
    *(Block16 *)corner = *(Block16 *)&thisPlaceX;
    corner->x += radius;
    GetWorldMeshPlace(corner, (EffectScratchVector *)((int)corner + 16), (s16 *)((int)corner + 32), (s16 *)((int)corner + 34));
    corner->state = 1;
    corner->height = 0;
    corner->triangle = 0;
    corner->turn = angles->y;
    *(int *)&corner += 48;
    *(Block16 *)corner = *(Block16 *)&thisPlaceX;
    corner->z -= radius;
    GetWorldMeshPlace(corner, (EffectScratchVector *)((int)corner + 16), (s16 *)((int)corner + 32), (s16 *)((int)corner + 34));
    corner->state = 1;
    corner->height = 0;
    corner->triangle = 0;
    corner->turn = angles->y;
    *(int *)&corner += 48;
    *(Block16 *)corner = *(Block16 *)&thisPlaceX;
    corner->z += radius;
    GetWorldMeshPlace(corner, (EffectScratchVector *)((int)corner + 16), (s16 *)((int)corner + 32), (s16 *)((int)corner + 34));
    corner->state = 1;
    corner->height = 0;
    corner->triangle = 0;
    corner->turn = angles->y;
}

/* WHAT IT DOES: Does nothing.
 * HOW: It is called when the place on the map should be shown as text, a help from the time the
 *      game was made.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00749508 ff7 DrawWorldPositionText */
void DrawWorldPositionText(void)
{
}

/* WHAT IT DOES: Asks for the path of the wild chocobo to start.
 * HOW: The path starts with the triangle on which the player is found next.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0074950D ff7 RequestChocoboPath */
void RequestChocoboPath(void)
{
    isChocoboPathWanted = 1;
}

/* WHAT IT DOES: Tells whether the search for the ground went through in this frame.
 * HOW: It stays 0 when a mesh was missing.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x0074951C ff7 IsWorldGroundFound */
int IsWorldGroundFound(void)
{
    return wasWorldGroundSearched;
}

/* WHAT IT DOES: Tells whether a mesh is loaded.
 * HOW: Looks through the loaded ones.
 * Entry: the column and the row.
 * Exit: 1 or 0. */
/* @implements 0x00749526 ff7 IsWorldMeshLoaded */
int IsWorldMeshLoaded(s16 columnArg, s16 rowArg)
{
    WorldMesh *mesh;

    for (mesh = loadedWorldMeshes; mesh && (mesh->column != columnArg || mesh->row != rowArg); mesh = (WorldMesh *)mesh->next) {
    }
    return mesh != 0;
}

/* WHAT IT DOES: Reads the four blocks around the player before the map starts.
 * HOW: They lie together in a second file, as one group for each start. On the overworld other
 *      groups are taken when blocks were replaced as the story went on. The four are marked as
 *      loaded and the other five slots as free.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0074956F ff7 LoadFirstWorldBlocks */
void LoadFirstWorldBlocks(void)
{
    int thisColumnStep;
    int filePlace;
    int ownMapKind;
    int theRow;
    int rowStep;
    int thisColumn;
    int place[2];
    int placeZ;
    int unused;

    GetPlayerEntityPosition((int)place);
    thisColumn = place[0] - 0x4000 >> 15;
    theRow = placeZ - 0x4000 >> 15;
    ownMapKind = GetWorldMapKind();
    if (ownMapKind == 2) {
        thisColumn -= 3;
        theRow -= 2;
    }
    if (thisColumn < 0) {
        thisColumn += worldGroupColumns[ownMapKind];
    }
    if (theRow < 0) {
        theRow += worldGroupRows[ownMapKind];
    }
    filePlace = worldGroupColumns[ownMapKind] * theRow + thisColumn;
    if (!ownMapKind) {
        if (worldChangeStage > 0 && (thisColumn >= 4 && (thisColumn <= 5 && (theRow >= 4 && theRow <= 5)))) {
            filePlace = thisColumn + theRow * 2 + 51;
        }
        if (worldChangeStage > 1 && (thisColumn >= 4 && (thisColumn <= 6 && (theRow >= 3 && theRow <= 4)))) {
            filePlace = (theRow - 3) * 3 + thisColumn + 63;
        }
        if (worldChangeStage > 2 && (thisColumn >= 5 && (thisColumn <= 6 && theRow >= 5))) {
            filePlace = thisColumn + theRow * 2 + 58;
        }
        if (worldChangeStage > 3 && (thisColumn >= 1 && (thisColumn <= 3 && (theRow >= 4 && theRow <= 5)))) {
            filePlace = (theRow - 4) * 3 + thisColumn + 76;
        }
    }
    ReadWorldFile(GetWorldFilePath(1, ownMapKind), filePlace * 0xb800 * 4, 0x2e000, worldBlockData, 0);
    freeBlockSlots = (WorldBlockSlot *)worldBlockSlotFive;
    loadedBlockSlots = (WorldBlockSlot *)&worldBlockSlots[0].next;
    worldBlockSlotFourNext = 0;
    for (rowStep = 0; rowStep < 2; rowStep++) {
        for (thisColumnStep = 0; thisColumnStep < 2; thisColumnStep++) {
            worldBlockSlots[thisColumnStep + rowStep * 2].blockNumber = ownMapKind == 2 ? ((theRow + rowStep) % 4 + 2) * 9 + (thisColumn + thisColumnStep) % 3 + 3 : ownMapKind == 3 ? (theRow + rowStep & 1) * 9 + (thisColumn + thisColumnStep & 1) : (theRow + rowStep) % 7 * 9 + (thisColumn + thisColumnStep) % 9;
        }
    }
}

/* WHAT IT DOES: Frees the block slots from a number on and gives their memory.
 * HOW: Clears the queue and the waiting slots; a loaded slot below the number stays. Reading
 *      must have been stopped. Nothing calls it.
 * Entry: the number of the first slot.
 * Exit: where the memory of that slot starts. */
/* @implements 0x007497FD ff7 FreeWorldBlockSlotsFrom */
int FreeWorldBlockSlotsFrom(s16 firstSlot)
{
    WorldBlockSlot *thisPreviousSlot;
    WorldBlockRequest *lastRequest;
    WorldBlockRequest *request;
    WorldBlockSlot *slot;

    if (isBlockLoadAllowed) {
        ReportWorldError(14);
    }
    lastRequest = 0;
    for (request = queuedBlockRequests; request; lastRequest = request, request = (WorldBlockRequest *)request->next) {
    }
    if (lastRequest) {
        lastRequest->next = (int)freeBlockRequests;
        freeBlockRequests = queuedBlockRequests;
        queuedBlockRequests = 0;
    }
    thisPreviousSlot = 0;
    for (slot = pendingBlockSlots; slot; thisPreviousSlot = slot, slot = (WorldBlockSlot *)slot->next) {
    }
    if (thisPreviousSlot) {
        thisPreviousSlot->next = (int)freeBlockSlots;
        freeBlockSlots = pendingBlockSlots;
        pendingBlockSlots = 0;
    }
    thisPreviousSlot = 0;
    slot = loadedBlockSlots;
    while (slot) {
        if ((u32)slot >= (int)&worldBlockSlots[0].next + firstSlot * 8) {
            if (thisPreviousSlot) {
                thisPreviousSlot->next = slot->next;
            } else {
                loadedBlockSlots = (WorldBlockSlot *)slot->next;
            }
            slot->next = (int)freeBlockSlots;
            freeBlockSlots = slot;
            slot = thisPreviousSlot ? (WorldBlockSlot *)thisPreviousSlot->next : loadedBlockSlots;
        } else {
            thisPreviousSlot = slot;
            slot = (WorldBlockSlot *)slot->next;
        }
    }
    return (int)worldBlockData + firstSlot * 0xb800;
}

/* WHAT IT DOES: Asks for the player to be moved ahead of the vehicle he leaves.
 * HOW: The next ground search does it, when the vehicle's own place was not found.
 * Entry: the distance.
 * Exit: nothing. */
/* @implements 0x0074994A ff7 SetWorldStepOut */
void SetWorldStepOut(int distance)
{
    worldStepOutStage = 2;
    worldStepOutDistance = distance;
}

/* WHAT IT DOES: Sets how many of the changes to the ground have come with the story.
 * HOW: 1 changes block 50, 2 also 41 and 42, 3 also 60, 4 also 47 and 48.
 * Entry: 0 to 4.
 * Exit: nothing. */
/* @implements 0x00749961 ff7 SetWorldChangeStage */
void SetWorldChangeStage(int stage)
{
    worldChangeStage = stage;
}

/* WHAT IT DOES: Gives the direction in which the ground under the player faces.
 * HOW: Adds the normals of the three corners of his triangle.
 * Entry: where the vector goes.
 * Exit: nothing. */
/* @implements 0x0074996E ff7 GetPlayerGroundNormal */
void GetPlayerGroundNormal(GroundNormal *normalOut)
{
    PsxShortVector *normalB;
    PsxShortVector *normalA;
    PsxShortVector *normalC;

    normalA = (PsxShortVector *)(playerGroundMesh->normals + playerGroundTriangle->vertexA * 8);
    normalB = (PsxShortVector *)(playerGroundMesh->normals + playerGroundTriangle->vertexB * 8);
    normalC = (PsxShortVector *)(playerGroundMesh->normals + playerGroundTriangle->vertexC * 8);
    normalOut->x = normalA->x + normalB->x + normalC->x;
    normalOut->y = normalA->y + normalB->y + normalC->y;
    normalOut->z = normalA->z + normalB->z + normalC->z;
}
