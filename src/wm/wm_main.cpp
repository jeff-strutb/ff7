/* @flags /Od /Ob1 */
#include "game.h"

/* WHAT IT DOES: Gets the number of an error in the world map and drops it.
 * HOW: Empty here; the numbers come from the time the game was made. The code after a report
 *      goes on as if nothing were wrong.
 * Entry: the number of the error.
 * Exit: nothing. */
/* @implements 0x00742B60 ff7 ReportWorldError */
void ReportWorldError(int errorNumber)
{
}

/* WHAT IT DOES: Gives which of the two drawing buffers is in use.
 * HOW: Reads the variable, which changes with each frame.
 * Entry: nothing.
 * Exit: 0 or 1. */
/* @implements 0x00742B65 ff7 GetWorldBufferIndex */
int GetWorldBufferIndex(void)
{
    return worldBufferIndex;
}

/* WHAT IT DOES: Gives room for a number of primitives.
 * HOW: Each takes 40 bytes of the present buffer of 133120 bytes. When it is full error 1 is
 *      reported, and the answer is what happens to lie on the stack.
 * Entry: how many.
 * Exit: the address of the first one. */
/* @implements 0x00742B6F ff7 AllocWorldPrims */
int AllocWorldPrims(int count)
{
    int firstPrim;

    if ((u32)(worldPrimNext + count * 40) < worldPrimStart + 0x20800) {
        firstPrim = worldPrimNext;
        worldPrimNext += count * 40;
    } else {
        ReportWorldError(1);
    }
    return firstPrim;
}

/* WHAT IT DOES: Makes the path of a file of the world map.
 * HOW: Folder and name start are fixed; then come the kind of map as one letter or digit and
 *      the ending.
 * Entry: the number of the ending and the kind of map.
 * Exit: the path, which lasts until the next call. */
/* @implements 0x00742BC0 ff7 GetWorldFilePath */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void *GetWorldFilePath(int ending, int mapKind)
{
    u8 kindLetter[4];

    strcpy(worldFilePath, (const char *)dataPath);
    strcat(worldFilePath, (const char *)"wm/WM");
    kindLetter[0] = mapKind < 10 ? mapKind + 48 : mapKind + 55;
    kindLetter[1] = 0;
    strcat(worldFilePath, (const char *)kindLetter);
    strcat(worldFilePath, (const char *)worldFileEndings[ending]);
    return worldFilePath;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Makes the name of a file of the world map inside its archive.
 * HOW: The same name as in GetWorldFilePath without the folder.
 * Entry: the number of the ending and the kind of map.
 * Exit: the name, which lasts until the next call. */
/* @implements 0x00742CAC ff7 GetWorldArchiveName */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int GetWorldArchiveName(int ending, int mapKind)
{
    u8 kindLetter[4];

    strcpy(worldArchiveName, (const char *)"WM");
    kindLetter[0] = mapKind < 10 ? mapKind + 48 : mapKind + 55;
    kindLetter[1] = 0;
    strcat(worldArchiveName, (const char *)kindLetter);
    strcat(worldArchiveName, (const char *)worldArchiveEndings[ending]);
    return (int)worldArchiveName;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Lets the picture of the world map shake, or stops it.
 * HOW: A script sets it.
 * Entry: 1 or 0.
 * Exit: nothing. */
/* @implements 0x00742D75 ff7 SetWorldShake */
void SetWorldShake(int isShaking)
{
    isWorldShaking = isShaking;
}

/* WHAT IT DOES: Gives the entry of the order table in which the sky is hung.
 * HOW: The depth is always 2500 and is held below 4096. Without a sky the answer is 0.
 * Entry: nothing.
 * Exit: the address of the entry or 0. */
/* @implements 0x00742D82 ff7 GetWorldSkyOrderEntry */
int GetWorldSkyOrderEntry(void)
{
    int depth;

    depth = 0x9c4;
    if (depth > 0xfff) {
        depth = 0xfff;
    }
    return isWorldSkyShown ? worldOrderTable + depth * 4 : 0;
}

/* WHAT IT DOES: Finds the triangle under a place that a model may stand on.
 * HOW: First tries the up to six triangles found last. When none of them lies under the place
 *      it goes through the whole mesh. Of several triangles over each other it takes the one
 *      nearest to the present height, but for the airship, the Tiny Bronco and under water the
 *      lowest. A new find moves the kept ones on by one. When a triangle is there but the model
 *      may not stand on it, nothing counts as found.
 * Entry: the mesh, the place inside it, the kept triangles or 0, the present height, and the
 *        model.
 * Exit: 1 when ground was found, else 0; height, triangle and kind of ground are written where
 *        asked for. */
/* @implements 0x00742DC7 ff7 FindWorldGround */
int FindWorldGround(WorldMesh *mesh, int place, WorldGroundCache *keptGround, s16 *heightInOut, int *triangleOut, s16 *infoOut, u8 model)
{
    int thisCloseness;
    int thisHeightGap;
    int groundInfo;
    int found_height_val;
    WorldTriangle *found;
    int mySmallest;
    WorldTriangle *triangle;
    int info;
    PsxShortVector *placeInside;
    WorldGroundCache *kept;
    int distance;
    int hits;
    int oldHeightHere;
    int curHeight;

    placeInside = (PsxShortVector *)worldScratch;
    *(Block8 *)placeInside = *(Block8 *)place;
    oldHeightHere = *heightInOut;
    mySmallest = 0x7fffffff;
    hits = 0;
    found = 0;
    if (keptGround) {
        for (kept = keptGround; (u32)kept < (int)keptGround + 48 && hits <= 0; kept++) {
            if (kept->triangle && (kept->column == mesh->column && (kept->row == mesh->row && GetTriangleHeight(kept->triangle, placeInside, &curHeight)))) {
                groundInfo = kept->triangle->groundLow | kept->triangle->groundHigh * 256;
                found_height_val = curHeight;
                hits = -1;
                if (CanModelStandOnGround(groundInfo, model)) {
                    found = kept->triangle;
                    hits = 1;
                }
            }
        }
    }
    if (!hits) {
        for (triangle = mesh->triangles; (u32)triangle < (int)mesh->triangles + mesh->triangleCount * 12; triangle++) {
            if (GetTriangleHeight(triangle, placeInside, &curHeight)) {
                info = triangle->groundLow | triangle->groundHigh * 256;
                if (model != 3 && (model != 5 && worldMapKind != 2)) {
                    if (curHeight - oldHeightHere > 0) {
                        thisHeightGap = curHeight - oldHeightHere;
                    } else {
                        thisHeightGap = -(curHeight - oldHeightHere);
                    }
                    thisCloseness = thisHeightGap;
                } else {
                    thisCloseness = curHeight;
                }
                distance = thisCloseness;
                if (mySmallest > distance) {
                    hits++;
                    mySmallest = distance;
                    found = triangle;
                    groundInfo = info;
                    found_height_val = curHeight;
                }
            }
        }
        if (hits) {
            if (keptGround && found) {
                for (kept = keptGround + 4; (u32)kept >= (int)keptGround; kept--) {
                    *(Block8 *)((char *)kept + 8) = *(Block8 *)kept;
                }
                keptGround->triangle = found;
                keptGround->column = mesh->column;
                keptGround->row = mesh->row;
            }
            if (!CanModelStandOnGround(groundInfo, model)) {
                found = 0;
                hits = 0;
            }
        }
    }
    if (infoOut) {
        *infoOut = groundInfo;
    }
    if (heightInOut) {
        *heightInOut = found_height_val;
    }
    if (triangleOut) {
        *triangleOut = (int)found;
    }
    return hits > 0;
}

/* WHAT IT DOES: Tells whether a model may stand on a kind of ground.
 * HOW: Each model has a mask with one bit for each of the 32 kinds. A player who is on a rope
 *      bridge, ground 13 or 14, may only go on along it. The masks are others while something
 *      is being left, and then ground with trigger 7 is no place to stand. The player's own
 *      chocobo has a mask for each colour. The airship can go everywhere in the air but land
 *      only on grass. Model number 100 stands for the great snake, which stays in the swamp.
 * Entry: the bits of the ground and the model.
 * Exit: 1 or 0. */
/* @implements 0x0074308A ff7 CanModelStandOnGround */
int CanModelStandOnGround(int groundInfo, u8 model)
{
    int isOpenGround;
    int isOnBridge;

    isOpenGround = (groundInfo & 0xe0) != 224;
    isOnBridge = (GetPlayerTerrain() == 13 || GetPlayerTerrain() == 14) && GetPlayerEntityModel() == model;
    switch (model) {
    case 0:
    case 1:
    case 2:
        return (isOnBridge ? 0x20006000 : 0x721b6f83) >> (groundInfo & 0x1f) & 1;
        break;
    case 4:
        if (GetWorldDismountStep() == 2) {
            return (isOnBridge ? 0x20006000 : 0x321b6f83) >> (groundInfo & 0x1f) & 1 && isOpenGround;
            break;
        }
        return (isOnBridge ? 0x20006000 : 0x321b6f83) >> (groundInfo & 0x1f) & 1;
        break;
    case 19:
        if (GetWorldDismountStep() == 2) {
            return (isOnBridge ? 0x20006000 : 0x321b6f83) >> (groundInfo & 0x1f) & 1 && isOpenGround;
            break;
        }
        return (isOnBridge ? 0x20006000 : chocoboGroundMasks[GetWorldChocoboColour()]) >> (groundInfo & 0x1f) & 1;
        break;
    case 3:
        if (GetWorldDismountStep() == 2) {
            return 0x21b6f83 >> (groundInfo & 0x1f) & 1 && isOpenGround;
            break;
        }
        return worldLiftDirection >= 0 ? 1 : !(groundInfo & 0x1f);
        break;
    case 5:
        if (HasPlayerEntityFreeHeight()) {
            if (GetWorldDismountStep() == 2) {
                return 112 >> (groundInfo & 0x1f) & 1;
                break;
            }
            return worldLiftDirection >= 0 ? 1 : 112 >> (groundInfo & 0x1f) & 1;
            break;
        }
        if (GetWorldDismountStep() == 2) {
            return 0x20800 >> (groundInfo & 0x1f) & 1;
            break;
        }
        return 112 >> (groundInfo & 0x1f) & 1;
        break;
    case 6:
        if (GetWorldDismountStep() == 2) {
            return 0x21b6f83 >> (groundInfo & 0x1f) & 1 && isOpenGround;
            break;
        }
        return 0x331b6f13 >> (groundInfo & 0x1f) & 1;
        break;
    case 13:
        if (GetWorldDismountStep() == 2) {
            return 0x21b6f83 >> (groundInfo & 0x1f) & 1 && isOpenGround;
            break;
        }
        return 0x4048008 >> (groundInfo & 0x1f) & 1;
        break;
    case 8:
        return 0x4040008 >> (groundInfo & 0x1f) & 1;
        break;
    case 100:
        return (groundInfo & 0x1f) == 7;
        break;
    default:
        return 1;
    }
}

/* WHAT IT DOES: Gives the way the map is looked at.
 * HOW: Reads the variable.
 * Entry: nothing.
 * Exit: 0 and 1 from above with north up, 2 from behind, 3 in flight. */
/* @implements 0x0074344E ff7 GetWorldViewMode */
int GetWorldViewMode(void)
{
    return worldViewMode;
}

/* WHAT IT DOES: Gives the angle the view is turned to.
 * HOW: Brings it into one turn of 4096.
 * Entry: nothing.
 * Exit: the angle. */
/* @implements 0x00743458 ff7 GetWorldViewAngle */
int GetWorldViewAngle(void)
{
    return worldViewAngle & 0xfff;
}

/* WHAT IT DOES: Sets the angle the view turns to.
 * HOW: The shown angle follows over some frames.
 * Entry: the angle.
 * Exit: nothing. */
/* @implements 0x00743467 ff7 SetWorldViewAngleTarget */
void SetWorldViewAngleTarget(int angle)
{
    worldViewAngleTarget = angle & 0xfff;
}

/* WHAT IT DOES: Turns the view at once.
 * HOW: Sets the shown and the wanted angle.
 * Entry: the angle.
 * Exit: nothing. */
/* @implements 0x00743479 ff7 SetWorldViewAngle */
void SetWorldViewAngle(int angle)
{
    worldViewAngleTarget = angle & 0xfff;
    worldViewAngle = worldViewAngleTarget;
}

/* WHAT IT DOES: Sets whether scripts lead the camera.
 * HOW: Mode 1 starts from the distance and pitch of the present way of looking.
 * Entry: 0 normal, 1 scripts change angle, distance and pitch, 2 the centre is kept.
 * Exit: nothing. */
/* @implements 0x00743497 ff7 SetWorldCameraMode */
void SetWorldCameraMode(int cameraMode)
{
    worldCameraMode = cameraMode;
    if (cameraMode == 1) {
        forcedViewDistance = worldViewDistances[worldViewMode];
        forcedViewPitch = worldViewPitches[worldViewMode];
    }
}

/* WHAT IT DOES: Tells whether scripts lead the camera or the centre is kept.
 * HOW: Reads the variable.
 * Entry: nothing.
 * Exit: 0 to 2. */
/* @implements 0x007434CF ff7 GetWorldCameraMode */
int GetWorldCameraMode(void)
{
    return worldCameraMode;
}

/* WHAT IT DOES: Gives how far the view leans to the side.
 * HOW: Reads the variable.
 * Entry: nothing.
 * Exit: the angle. */
/* @implements 0x007434D9 ff7 GetWorldViewRoll */
int GetWorldViewRoll(void)
{
    return worldViewRoll;
}

/* WHAT IT DOES: Sets how far the view leans to the side.
 * HOW: Writes the variable.
 * Entry: the angle.
 * Exit: nothing. */
/* @implements 0x007434E3 ff7 SetWorldViewRoll */
void SetWorldViewRoll(int roll)
{
    worldViewRoll = roll;
}

/* WHAT IT DOES: Gives the kind of map.
 * HOW: Reads the variable.
 * Entry: nothing.
 * Exit: 0 the overworld, 2 under water, 3 the snowfield. */
/* @implements 0x007434F0 ff7 GetWorldMapKind */
int GetWorldMapKind(void)
{
    return worldMapKind;
}

/* WHAT IT DOES: Makes the matrix that leads from things at a place to the view.
 * HOW: Turns the place with the view and adds the shift of the view. The height is always that
 *      of the view, whatever comes in.
 * Entry: the place from the centre of the view.
 * Exit: the matrix is the present one of the library. */
/* @implements 0x007434FA ff7 SetWorldPointMatrix */
void SetWorldPointMatrix(int place)
{
    int matrix[8];
    int moved[4];
    int flags;
    s16 oneOffset[2];
    int offsetZHeld;

    *(Block8 *)oneOffset = *(Block8 *)place;
    oneOffset[1] = -worldViewHeight;
    PsxSetRotMatrix((PsxTurnMatrix *)worldViewTurn);
    PsxSetTransMatrix((PsxMatrixNode *)worldViewShift);
    PsxRotTrans((EffectScratchVector *)oneOffset, (EffectScratchWork *)moved, &flags);
    PsxTransMatrix((PsxMatrixNode *)matrix, (EffectScratchWork *)moved);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
}

/* WHAT IT DOES: Makes the matrix of the view the present one.
 * HOW: Sets its turn and its shift.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00743567 ff7 SetWorldViewMatrix */
void SetWorldViewMatrix(void)
{
    PsxSetRotMatrix((PsxTurnMatrix *)worldViewTurn);
    PsxSetTransMatrix((PsxMatrixNode *)worldViewShift);
}

/* WHAT IT DOES: Gives the pitch of the view as it was worked out last.
 * HOW: Reads the variable.
 * Entry: nothing.
 * Exit: the angle. */
/* @implements 0x00743586 ff7 GetWorldViewPitch */
s16 GetWorldViewPitch(void)
{
    return worldViewPitch;
}

/* WHAT IT DOES: Sets the way the map is looked at.
 * HOW: Remembers the old one. From above the view turns back to north, but not in the
 *      snowfield. The middle of the picture goes to 120, or to 160 for the other ways.
 * Entry: 0 and 1 from above, 2 from behind, 3 in flight.
 * Exit: nothing. */
/* @implements 0x00743591 ff7 SetWorldViewMode */
void SetWorldViewMode(int mode)
{
    lastWorldViewMode = worldViewMode;
    worldViewMode = mode;
    if ((!worldViewMode || worldViewMode == 1) && worldMapKind != 3) {
        worldViewAngleTarget = 0;
    }
    worldScreenCentreTarget = worldViewMode ? 160 : 120;
    viewModeUnreadValue = (worldViewMode != 3) * 120;
}

/* WHAT IT DOES: Takes the control over the player away, or gives it back.
 * HOW: Only the one who took it can give it back, unless number 6 took it. Then the view starts
 *      to glide back to the player.
 * Entry: 1 to give it back, 0 to take it, and a number for the one who asks.
 * Exit: nothing. */
/* @implements 0x007435F8 ff7 SetWorldPlayerControl */
void SetWorldPlayerControl(int hasControl, int owner)
{
    int place[4];

    if (hasControl) {
        if (owner == worldControlOwner || worldControlOwner == 6) {
            worldPlayerControl = 1;
            GetPlayerEntityPosition((int)place);
            MoveWorldViewCentre((WorldProbe *)place, owner != 3 || worldControlOwner == 6);
        }
    } else {
        worldPlayerControl = 0;
        worldControlOwner = owner;
    }
}

/* WHAT IT DOES: Tells whether the player may move.
 * HOW: Reads the variable.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x00743676 ff7 HasWorldPlayerControl */
int HasWorldPlayerControl(void)
{
    return worldPlayerControl;
}

/* WHAT IT DOES: Sets the angle the player's figure turns to when no button is held.
 * HOW: It is kept from the direction of the view, not from north.
 * Entry: the angle.
 * Exit: nothing. */
/* @implements 0x00743680 ff7 SetWorldWalkAngle */
void SetWorldWalkAngle(s16 angle)
{
    worldWalkAngle = angle + worldViewAngleTarget + (-0x800);
}

/* WHAT IT DOES: Tells whether the place on the map is to be shown as text.
 * HOW: The variable behind it is never changed, so the answer is always 1.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x0074369C ff7 ShowsWorldPositionText */
int ShowsWorldPositionText(void)
{
    return !isPositionTextHidden;
}

/* WHAT IT DOES: Gives the distance from which the ground curves down.
 * HOW: Reads the variable; it gets smaller while the airship rises.
 * Entry: nothing.
 * Exit: the distance. */
/* @implements 0x007436AD ff7 GetWorldCurveStart */
int GetWorldCurveStart(void)
{
    return worldCurveStart;
}

/* WHAT IT DOES: Lets the airship take off or land.
 * HOW: Writes the variable.
 * Entry: 1 to take off, -1 to land.
 * Exit: nothing. */
/* @implements 0x007436B7 ff7 SetWorldLiftDirection */
void SetWorldLiftDirection(int direction)
{
    worldLiftDirection = direction;
}

/* WHAT IT DOES: Tells whether the airship takes off or lands.
 * HOW: Reads the variable.
 * Entry: nothing.
 * Exit: 1 takes off, -1 lands, 0 neither. */
/* @implements 0x007436C4 ff7 GetWorldLiftDirection */
int GetWorldLiftDirection(void)
{
    return worldLiftDirection;
}

/* WHAT IT DOES: Works out turn and place of a model in the view.
 * HOW: Turns the model around x, z and y and then with the view. For 30 frames after a battle
 *      that could not start, the player's model lies at half the shift, which brings it near;
 *      at the end the old music starts again. The place of the model is moved over into the
 *      matrix.
 * Entry: the model with its place from the centre of the view, the angles, the matrix and
 *        whether it is the player's.
 * Exit: the matrix is set; the place in the model is 0. */
/* @implements 0x007436CE ff7 PlaceWorldModelInView */
void PlaceWorldModelInView(WorldModelSlot *model, EffectScratchVector *angles, PsxMatrixNode *matrix, int isPlayer)
{
    s16 thisMatrix[2];
    s16 thisMatrixB[2];
    s16 thisMatrixC[2];
    s16 theMatrixD[2];
    s16 rowD;
    int spare[3];
    int flag;
    int shiftX;
    int shiftYWord;
    int shiftZ;
    int unusedKept;
    s16 curPlace[2];
    s16 placeZHeld;

    rowD = 0x1000;
    thisMatrixC[0] = rowD;
    thisMatrix[0] = thisMatrixC[0];
    theMatrixD[1] = 0;
    theMatrixD[0] = theMatrixD[1];
    thisMatrixC[1] = theMatrixD[0];
    thisMatrixB[1] = thisMatrixC[1];
    thisMatrixB[0] = thisMatrixB[1];
    thisMatrix[1] = thisMatrixB[0];
    PsxRotMatrixX(angles->x, (PsxMatrix *)thisMatrix);
    PsxRotMatrixZ(angles->z, (PsxMatrix *)thisMatrix);
    PsxRotMatrixY(angles->y, (PsxMatrix *)thisMatrix);
    PsxMulMatrix0((PsxMatrix *)worldViewTurn, (PsxMatrix *)thisMatrix, (PsxTurnMatrix *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)worldViewTurn);
    if (lockedBattleFrames > 0 && isPlayer) {
        shiftX = worldViewShiftX / 2;
        shiftYWord = worldViewShiftY / 2;
        shiftZ = worldViewShiftZ / 2;
        lockedBattleFrames--;
        if (!lockedBattleFrames) {
            PlayWorldMusic(lastWorldMusic);
        }
    } else {
        shiftX = worldViewShiftX;
        shiftYWord = worldViewShiftY;
        shiftZ = worldViewShiftZ;
    }
    PsxTransMatrix(matrix, (EffectScratchWork *)&shiftX);
    PsxSetTransMatrix(matrix);
    curPlace[0] = (int)model->x;
    curPlace[1] = (int)model->y;
    placeZHeld = (int)model->z;
    PsxRotTrans((EffectScratchVector *)curPlace, (EffectScratchWork *)&shiftX, &flag);
    model->z = 0.0f;
    model->y = 0.0f;
    model->x = 0.0f;
    PsxTransMatrix(matrix, (EffectScratchWork *)&shiftX);
}

/* WHAT IT DOES: Lets the submarine come up to the overworld.
 * HOW: Takes the control away and fades out; the submarine rises faster and faster.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0074387B ff7 StartSubmarineRise */
void StartSubmarineRise(void)
{
    worldMapState = 5;
    submarineSpeed = 20;
    SetWorldFieldEntry(0);
    SetWorldPlayerControl(0, 0);
    StartWorldFadeOut(16, 1);
}

/* WHAT IT DOES: Lets the submarine go down to the underwater map.
 * HOW: Takes the control away and fades out; the submarine sinks faster and faster.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007438B6 ff7 StartSubmarineDive */
void StartSubmarineDive(void)
{
    worldMapState = 4;
    submarineSpeed = -20;
    SetWorldFieldEntry(0);
    SetWorldPlayerControl(0, 0);
    StartWorldFadeOut(16, 1);
}

/* WHAT IT DOES: Leaves the map for a field at once, without a fade.
 * HOW: Sets the place in the field and ends the map in this frame.
 * Entry: the entry number of the place.
 * Exit: nothing. */
/* @implements 0x007438F1 ff7 LeaveWorldForField */
void LeaveWorldForField(int entryNumber)
{
    SetWorldFieldEntry(entryNumber);
    worldMapState = 8;
}

/* WHAT IT DOES: Leaves the map for a field with a fade.
 * HOW: When the map is still starting its start is ended first. Does nothing when the map ends
 *      already.
 * Entry: the entry number of the place.
 * Exit: nothing. */
/* @implements 0x0074390C ff7 EnterFieldFromWorld */
void EnterFieldFromWorld(int entryNumber)
{
    if (worldMapState < 1) {
        forcedViewPitch = 0;
        forcedViewDistance = forcedViewPitch;
        isWorldSkyShown = 1;
        worldMapState = 1;
    }
    if (worldMapState == 1) {
        worldMapState = 2;
        SetWorldPlayerControl(0, 0);
        SetWorldFieldEntry(entryNumber);
        StartWorldFadeOut(16, 1);
        isWorldLeavingForField = 1;
        SetWorldFrameSkipOn(0);
    }
}

/* WHAT IT DOES: Ends the map with a battle.
 * HOW: When the map is still starting its start is ended first. While battles are locked
 *      nothing starts: for 30 frames the player's model comes near to the view instead, and the
 *      next battle is put off.
 * Entry: the battle with its flags.
 * Exit: nothing. */
/* @implements 0x0074398D ff7 StartWorldBattle */
void StartWorldBattle(int battle)
{
    if (worldMapState < 1) {
        forcedViewPitch = 0;
        forcedViewDistance = forcedViewPitch;
        isWorldSkyShown = 1;
        worldMapState = 1;
    }
    if (worldMapState == 1 || worldMapState == 2) {
        if (!battlesLocked) {
            worldMapState = 3;
            SetWorldPlayerControl(0, 0);
            SetWorldBattle(battle);
            if (WasMarkedWorldFlashStarted()) {
                ClearMarkedWorldFlash();
            }
            SetWorldDrawingOn(1);
            SetWorldFrameSkipOn(0);
        } else {
            lockedBattleFrames = 30;
            DelayWorldEncounters();
        }
    }
}

/* WHAT IT DOES: Ends the map with reason 2, after which the program goes on to the ending.
 * HOW: When the map is still starting its start is ended first.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00743A35 ff7 LeaveWorldForEnding */
void LeaveWorldForEnding(void)
{
    if (worldMapState < 1) {
        forcedViewPitch = 0;
        forcedViewDistance = forcedViewPitch;
        isWorldSkyShown = 1;
        worldMapState = 1;
    }
    if (worldMapState == 1) {
        worldMapState = 3;
        SetWorldPlayerControl(0, 0);
        SetWorldExitKindTwo();
    }
}

/* WHAT IT DOES: Packs the way of looking and the choice of the map picture into four bits.
 * HOW: Bits 0 and 1 are the way of looking, bits 2 and 3 come from GetWorldRadarMode.
 * Entry: nothing.
 * Exit: the packed value. */
/* @implements 0x00743A8F ff7 GetWorldMapOptions */
int GetWorldMapOptions(void)
{
    return worldViewMode & 3 | GetWorldRadarMode() * 4 & 0xc;
}

/* WHAT IT DOES: Sets the way of looking and the choice of the map picture from four bits.
 * HOW: Bits 0 and 1 are the way of looking, bits 2 and 3 the map picture.
 * Entry: the bits.
 * Exit: nothing. */
/* @implements 0x00743AAF ff7 SetWorldMapOptions */
void SetWorldMapOptions(int options)
{
    SetWorldViewMode(options & 3);
    SetWorldRadarMode(options >> 2 & 3);
}

/* WHAT IT DOES: Gives the text of a message number.
 * HOW: The file starts with the number of texts, then come their places from the start of the
 *      file.
 * Entry: the number.
 * Exit: the text, or 0 for a wrong number. */
/* @implements 0x00743AD5 ff7 GetWorldMessageText */
u8 *GetWorldMessageText(s16 textNumber)
{
    if (textNumber >= 0 && textNumber < worldMessageCount) {
        return (u8 *)(worldMessageOffsets[textNumber] + (int)&worldMessageCount);
    }
    return 0;
}

/* WHAT IT DOES: Clears the wait for blocks of the map.
 * HOW: Sets its stage to 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00743B06 ff7 ResetWorldLoadWait */
void ResetWorldLoadWait(void)
{
    worldLoadWaitStage = 0;
}

/* WHAT IT DOES: Holds the map while blocks are missing, or lets it go on.
 * HOW: 1 takes the control away and fades out, 4 gives it back and fades in.
 * Entry: 1 or 4.
 * Exit: nothing. */
/* @implements 0x00743B15 ff7 SetWorldLoadWait */
void SetWorldLoadWait(int stage)
{
    switch (stage) {
    case 1:
        SetWorldPlayerControl(0, 4);
        StartWorldFadeOut(4, 1);
        break;
    case 4:
        SetWorldPlayerControl(1, 4);
        StartWorldFadeIn(16, 1);
        stage = 0;
    }
    worldLoadWaitStage = stage;
}

/* WHAT IT DOES: Moves the wait for blocks on.
 * HOW: Stage 1 waits for the end of the fade, stage 2 until the game's timer moves by 4 or 5
 *      between two frames; stage 3 waits for the blocks.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00743B73 ff7 UpdateWorldLoadWait */
void UpdateWorldLoadWait(void)
{
    int now;
    int bufferIndex;

    bufferIndex = GetWorldBufferIndex();
    switch (worldLoadWaitStage) {
    case 1:
        if (IsWorldFadeDone()) {
            worldLoadWaitStage = 2;
        }
        break;
    case 2:
        now = GetGameTimerTicks();
        if (now - worldLoadWaitTicks > 3 && now - worldLoadWaitTicks < 6) {
            worldLoadWaitStage = 3;
        }
        worldLoadWaitTicks = now;
    }
}

/* WHAT IT DOES: Sets how fast a script turns the view.
 * HOW: Counts in camera mode 0 and 1.
 * Entry: the angle for each frame.
 * Exit: nothing. */
/* @implements 0x00743BE6 ff7 SetWorldViewTurnSpeed */
void SetWorldViewTurnSpeed(int speed)
{
    worldViewTurnSpeed = speed;
}

/* WHAT IT DOES: Sets how fast a script raises or lowers the view.
 * HOW: Counts in camera mode 1.
 * Entry: the angle for each frame.
 * Exit: nothing. */
/* @implements 0x00743BF3 ff7 SetWorldViewPitchSpeed */
void SetWorldViewPitchSpeed(int speed)
{
    worldViewPitchSpeed = speed;
}

/* WHAT IT DOES: Sets how fast a script moves the view away or nearer.
 * HOW: Counts in camera mode 1.
 * Entry: the distance for each frame.
 * Exit: nothing. */
/* @implements 0x00743C00 ff7 SetWorldViewZoomSpeed */
void SetWorldViewZoomSpeed(int speed)
{
    worldViewZoomSpeed = speed;
}

/* WHAT IT DOES: Moves the view as the scripts asked.
 * HOW: In camera mode 0 only the angle changes and the forced distance and pitch are cleared.
 *      In mode 1 the distance is held between 1000 and 15000 and the pitch between 1152 and
 *      1920.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00743C0D ff7 UpdateWorldCameraMode */
void UpdateWorldCameraMode(void)
{
    switch (worldCameraMode) {
    case 0:
        worldViewAngleTarget += worldViewTurnSpeed;
        forcedViewPitch = 0;
        forcedViewDistance = forcedViewPitch;
        break;
    case 1:
        worldViewAngleTarget += worldViewTurnSpeed;
        forcedViewDistance += worldViewZoomSpeed;
        if (forcedViewDistance > 0x3a98) {
            forcedViewDistance = 0x3a98;
        } else if (forcedViewDistance < 1000) {
            forcedViewDistance = 1000;
        }
        forcedViewPitch += worldViewPitchSpeed;
        if (forcedViewPitch > 0x780) {
            forcedViewPitch = 0x780;
        } else if (forcedViewPitch < 0x480) {
            forcedViewPitch = 0x480;
        }
    }
}

/* WHAT IT DOES: Sets a distance of the view that replaces the normal one.
 * HOW: 0 gives the normal one back.
 * Entry: the distance.
 * Exit: nothing. */
/* @implements 0x00743CEB ff7 SetForcedViewDistance */
void SetForcedViewDistance(int distance)
{
    forcedViewDistance = distance;
}

/* WHAT IT DOES: Sets a pitch of the view that replaces the normal one.
 * HOW: 0 gives the normal one back.
 * Entry: the angle.
 * Exit: nothing. */
/* @implements 0x00743CF8 ff7 SetForcedViewPitch */
void SetForcedViewPitch(int pitch)
{
    forcedViewPitch = pitch;
}

/* WHAT IT DOES: Sets the colour of the player's chocobo.
 * HOW: The colour decides where it can go.
 * Entry: 0 to 4.
 * Exit: nothing. */
/* @implements 0x00743D05 ff7 SetWorldChocoboColour */
void SetWorldChocoboColour(int colour)
{
    worldChocoboColour = colour;
}

/* WHAT IT DOES: Gives the colour of the player's chocobo.
 * HOW: Reads the variable.
 * Entry: nothing.
 * Exit: 0 to 4. */
/* @implements 0x00743D12 ff7 GetWorldChocoboColour */
int GetWorldChocoboColour(void)
{
    return worldChocoboColour;
}

/* WHAT IT DOES: Does nothing.
 * HOW: Its purpose is not known.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00743D1C ff7 WorldFrameIdle */
void WorldFrameIdle(void)
{
}

/* WHAT IT DOES: Clears the state of the map when it runs for the first time after the module
 *      was entered.
 * HOW: A second variable remembers that this was done.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00743D21 ff7 ResetWorldStateOnce */
void ResetWorldStateOnce(void)
{
    if (!isWorldMapStarted && !isWorldStateReset) {
        worldMapState = 0;
        isWorldStateReset = 1;
    }
}

/* WHAT IT DOES: Runs the world map for one frame, with its start and its end.
 * HOW: On the first frame it works out the kind of map from the way it was entered: 2 under
 *      water for entries 30, 31, 42 and 56 or after a dive, 3 the snowfield from entry 60 on,
 *      and else 0; when it goes on after a battle the kind is the saved one. The story stage
 *      gives the set of music and models. Then everything is reset, the scripts of the start
 *      run and the first blocks are read. A normal frame moves the player, runs the scripts,
 *      draws the ground and all else, and holds the airship and the submarine at least 200
 *      above the ground. The height of the view follows the player slowly. While the menu is
 *      open only the state goes on. From state 6 on the scripts for the end run, the state is
 *      saved and the map is done.
 * Entry: the reason why the map ended last, the place it is entered from and the battle, all
 *        changed at the end, and a number that nothing reads.
 * Exit: which of the two buffers was drawn. */
/* @implements 0x00743D4C ff7 RunWorldMapFrame */
int RunWorldMapFrame(int *exitKind, int *startPlace, int *battle, int keptArgument)
{
    int curKindByEntry;
    int myLandKind;
    int theMapKind;
    int groundHeight;
    int thePlayerPlace;
    int playerHeight;
    int notUsed[2];
    int storyStage;
    int heightGap;

    ResetWorldStateOnce();
    worldFrameArgument = 0;
    worldFrameArgument = keptArgument;
    if (worldMapState < 9) {
        if (!isWorldMapStarted) {
            if (*exitKind) {
                theMapKind = GetSavedWorldMapKind();
            } else {
                if (worldMapState != 6 && (*startPlace != 30 && (*startPlace != 31 && (*startPlace != 42 && *startPlace != 56)))) {
                    if (worldMapState != 7 && *startPlace >= 60) {
                        myLandKind = 3;
                    } else {
                        myLandKind = 0;
                    }
                    curKindByEntry = myLandKind;
                } else {
                    curKindByEntry = 2;
                }
                theMapKind = curKindByEntry;
            }
            worldMapKind = theMapKind;
            storyStage = GetWorldStoryStage();
            LoadWorldMapData(!*exitKind && (*startPlace >= 36 && *startPlace <= 39) ? (storyStage > 0) + 9 : !worldMapKind ? storyStage : worldMapKind + 9);
            StopWorldSounds();
            SetHighwindUpgraded(storyStage == 3 || (storyStage == 4 || (storyStage == 6 || storyStage == 8)));
            worldViewMode = 0;
            InitWorldRadar();
            ResetWorldBlocks();
            LoadWorldState(exitKind, startPlace, worldMapKind != 3);
            if (worldMapKind == 2) {
                SetWorldViewMode(2);
            }
            viewModeUnreadValue = 0;
            SetWorldFlightCamera();
            ResetWorldPrims();
            ResetWorldLoader();
            ResetWorldPoints();
            ResetWorldFadeLayers();
            ResetChocoboPath();
            ResetWorldEncounters();
            SetWorldEncountersOn(1);
            ResetWorldLoadWait();
            StartWorldMessages((FieldSection *)worldMessageFile);
            InitMidgarZolom();
            InitWorldClouds();
            ResetWorldEffects();
            ClearWorldEntityDrawKinds();
            ResetWorldBoarding();
            SetWorldMusicVolume(127);
            StartWorldScripts((int)worldScriptFile);
            CallWorldSystemScript(0);
            RunWorldScripts();
            worldFlightHeight = GetPlayerEntityModel() - 3 ? 0x7d0 : 0xfa0;
            if (*exitKind == 1 || (*exitKind == 2 || (worldMapState == 7 || worldMapState == 6))) {
                BoardSavedVehicle();
            }
            if (worldMapState == 7 || worldMapState == 6) {
                SetWorldStepOut(0xbb8);
            }
            if (worldMapKind == 2) {
                SetPlayerEntityFreeHeight(1);
                SetPlayerEntityHeight(-0xbb8);
            }
            LoadFirstWorldBlocks();
            GetWorldModel(GetPartyLeaderModel());
            if (GetWorldMusic() < 6) {
                SetWorldMusicChangeOn(1);
            }
            if (GetWorldMusic()) {
                RestartWorldMusic();
            } else {
                PlayWorldMusic(1);
            }
            MoveWorldPlayer();
            worldMapState = -15;
            isWorldMapStarted = 1;
        }
        if (worldMapState < 6) {
            if (!worldMenuOpen) {
                SetWorldScreenOffset();
                AnimateWorldTextures(worldFrameStep - (worldFrameStep == 1));
                worldViewBlocked = 0;
                StartWorldEntityFrame();
                GetPlayerEntityPosition((int)&thePlayerPlace);
                heightGap = playerHeight - worldViewHeight > 0 ? playerHeight - worldViewHeight : -(playerHeight - worldViewHeight);
                if (worldCameraMode != 2) {
                    worldViewHeight = !IsPlayerEntityMoving() && heightGap <= 200 ? heightGap > 50 ? worldViewHeight + (playerHeight > worldViewHeight ? 50 : -50) : playerHeight : worldViewHeight * 7 + playerHeight >> 3;
                }
                MoveWorldPlayer();
                UpdateWorldCameraMode();
                GetPlayerEntityPosition((int)&thePlayerPlace);
                UpdateWorldPointLight((WorldProbe *)&thePlayerPlace);
                RunWorldScripts();
                MakeWorldViewMatrix(worldViewAngle);
                UpdateWorldBlocks(worldViewAngle, 1);
                CallTerrainScript();
                LiftBlockedWorldView();
            }
            UpdateWorldMapState();
            if (!worldMenuOpen) {
                if (worldMapState < 9) {
                    UpdateWorldMessages();
                }
                UpdateRopeBridges();
                if ((worldViewMode == 3 && !worldLiftDirection) || (worldMapKind == 2 && IsWorldGroundFound())) {
                    GetPlayerEntityPosition((int)&thePlayerPlace);
                    groundHeight = GetPlayerGroundHeight();
                    isPlayerClearOfGround = playerHeight > groundHeight + 200;
                    if (!isPlayerClearOfGround && !worldLiftDirection) {
                        if (IsPlayerModelInMask(0x2000)) {
                            SetPlayerEntityHeight(groundHeight + 200 > -0xbb8 ? -0xbb8 : groundHeight + 200);
                        } else {
                            if (GetPlayerEntityModel() == 3 || groundHeight < 0x7d0) {
                                SetPlayerEntityHeight(groundHeight + 200);
                            } else {
                                RestorePlayerEntityPosition();
                            }
                        }
                    }
                }
                PlaceWorldSky(worldViewAngle);
                DrawWorldClouds(worldViewAngle);
                UpdateWorldLoadWait();
                UpdateWorldFadeLayers();
                if (worldMapState < 9 && worldMapKind != 3) {
                    DrawWorldRadar(worldViewAngle);
                }
                UpdateWorldBoarding(0);
                UpdateChocoboPath();
                PsxSetGeomScreen(worldLensDistance);
                if (worldMapState >= 0) {
                    DrawWorldEntities();
                }
                UpdateWorldEffects();
                UpdateMidgarZolom();
                UpdateWorldModelLoad();
                if (worldMapState == 1) {
                    UpdateWorldEncounters();
                }
                DrawWorldSkyColour(worldFrameStep - (worldFrameStep == 1));
            }
        }
        if (worldMapState >= 6) {
            CallWorldSystemScript(1);
            while (AreWorldScriptsRunning()) {
                RunWorldScripts();
            }
            FinishWorldBlockLoad();
            EndWorldMap(exitKind, startPlace, battle);
            if (*exitKind == 1) {
                ClaimWorldLoader(3);
                RefreshWorldPartyStats();
            }
            StopWorldSounds();
            if (worldMapState == 9) {
                isWorldMapDone = 1;
            }
            isWorldMapStarted = 0;
        }
    }
    return GetWorldBufferIndex();
}

/* WHAT IT DOES: Reads the files of a map and gives all variables their first values.
 * HOW: Reads models, pictures, moving textures, scripts, texts, the entries to the fields, the
 *      angle table and the battle tables. Moving textures only belong to the overworld. Under
 *      water the fog is made as well.
 * Entry: the set: 0 to 8 by the story, 9 and 10 for the entries 36 to 39, 11 under water, 12
 *        the snowfield. The model set is given the same number.
 * Exit: nothing. */
/* @implements 0x007443A9 ff7 LoadWorldMapData */
void LoadWorldMapData(s16 mapSet)
{
    int notUsed;
    int i;
    int spare[2];
    int theNotSet;
    int unused[5];

    worldBuffers[0].primStart = worldPrimMemory;
    worldSecondBufferStart = worldPrimMemory + 0x20800;
    if (mapSet > 10) {
        worldFrameArgument = 0;
    }
    LoadWorldGraphics(mapSet);
    ResetWorldMusic(theNotSet);
    ChooseWorldMusicList(mapSet);
    ResetWorldModels();
    SetWorldModelSet(mapSet);
    ReadWorldArchiveFile("wm.ta", 0xe000, (int)&textureAnimationCount, 0);
    if (worldMapKind > 1) {
        textureAnimationCount = 0;
    }
    ReadWorldArchiveFile((char *)GetWorldArchiveName(3, worldMapKind), 0x7000, (int)worldScriptFile, 0);
    ReadWorldArchiveFile("mes", 0x1000, (int)&worldMessageCount, 0);
    ReadWorldArchiveFile("field.tbl", 0x600, (int)worldFieldEntries, 0);
    ReadWorldArchiveFile("atn.tbl", 0x400, (int)&worldAngleTable[0], 0);
    ReadWorldArchiveFile("enc_w.bin", 0x8a0, (int)&yuffieEncounters[0].level, 0);
    if (worldMapKind == 2) {
        InitUnderwaterFog();
        for (i = 1; i < 2; i++) {
            MakeUnderwaterFog(i);
        }
    }
    worldFrameStep = 2;
    worldPlayerControl = 1;
    worldControlOwner = 0;
    isWorldSkyShown = 0;
    isPlayerClearOfGround = 0;
    isPositionTextHidden = 0;
    forcedViewPitch = 0;
    worldScreenCentreTarget = 160;
    worldScreenCentreY = worldScreenCentreTarget;
    worldLiftDirection = 0;
    worldLiftSpeed = 0;
    worldLiftProgress = 0;
    worldViewRoll = 0;
    viewModeUnreadValue = 0;
    worldViewAngle = 0;
    worldViewAngleTarget = worldViewAngle;
    worldViewHeight = 0;
    viewLiftPitch = 0;
    worldPathTriangle = 0;
    presentViewPitch = 0x5dc;
    presentViewDistance = 0x2710;
    worldViewZoomSpeed = 0;
    worldViewPitchSpeed = worldViewZoomSpeed;
    worldViewTurnSpeed = worldViewPitchSpeed;
    worldWalkAngle = 0;
    lockedBattleFrames = 0;
    worldChocoboColour = 0;
    worldCurveStart = 0x1388;
    isWorldShaking = 0;
    worldBufferIndex = 0;
    worldCameraMode = 0;
    isWorldLeavingForField = 0;
}

/* WHAT IT DOES: Gives all primitives of both buffers their fixed parts.
 * HOW: Each buffer has 3328 of 40 bytes. All get length 9 and the code 52, a triangle with
 *      colours and texture. Also resets the sky.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0074464A ff7 ResetWorldPrims */
void ResetWorldPrims(void)
{
    int index;
    int buffer;
    WorldPrim *prim;

    for (buffer = 0; buffer < 2; buffer++) {
        for (index = 0; index < 0xd00; index++) {
            prim = (WorldPrim *)(worldBuffers[buffer].primStart + index * 40);
            prim->link = prim->link & 0xffffff | 0x9000000;
            prim->code = 52;
        }
    }
    ResetWorldSky();
}

/* WHAT IT DOES: Sets the offset of the world map's picture on the screen.
 * HOW: Changes to the other buffer first. Takes the height from worldScreenCentreY and doubles
 *      it unless worldScreenScale is 1. While isWorldShaking is set, two random values from
 *      GetWorldRandom are added, so that the picture shakes.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007446C5 ff7 SetWorldScreenOffset */
void SetWorldScreenOffset(void)
{
    int offsetY;
    int offsetX;

    SwapWorldBuffers();
    PsxSetGeomScreen(worldLensDistance);
    if (isWorldShaking) {
        if (worldScreenScale == 1) {
            offsetX = (GetWorldRandom() >> 6) - 2;
            offsetY = worldScreenCentreY + (GetWorldRandom() >> 6) + (-122);
        } else {
            offsetX = (GetWorldRandom() >> 6) * 2 + (-4);
            offsetY = (worldScreenCentreY - 122 + (GetWorldRandom() >> 6)) * 2;
        }
        PsxSetScreenCentre(offsetX, offsetY);
    } else {
        offsetY = worldScreenScale == 1 ? worldScreenCentreY - 120 : worldScreenCentreY * 2 + (-240);
        PsxSetScreenCentre(0, offsetY);
    }
}

/* WHAT IT DOES: Changes to the other of the two buffers.
 * HOW: Starts its room for primitives anew and points to its order table and its table for the
 *      frame.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0074478B ff7 SwapWorldBuffers */
void SwapWorldBuffers(void)
{
    worldBufferIndex = !worldBufferIndex;
    worldPrimStart = worldBuffers[worldBufferIndex].primStart;
    worldPrimNext = worldPrimStart;
    worldOrderTable = worldBufferIndex * 0x4074 + (int)worldOrderTables;
    worldFrameTable = worldBufferIndex * 0x4074 + (int)worldFrameTables;
}

/* WHAT IT DOES: Draws the colour of the sky behind the ground.
 * HOW: Takes the polygon of four corners that was made for this frame and draws it farther away
 *      than all else.
 * Entry: the frames gone by, which are not used.
 * Exit: nothing. */
/* @implements 0x007447F3 ff7 DrawWorldSkyColour */
void DrawWorldSkyColour(int frames)
{
    ScreenVertex *theFourthVertex;
    ScreenVertex *thirdVertex;
    ScreenVertex *secondVertex;
    ScreenVertex *firstVertex;
    WorldSkyPolygon *polygon;
    int depth;

    depth = 0x9c4;
    if (depth > 0xfff) {
        depth = 0xfff;
    }
    if (isWorldSkyShown && (ReserveSpritePrimitives(1, worldSkyList) && IsWorldDrawingOn())) {
        polygon = GetWorldSkyPolygon();
        firstVertex = worldSkyList->currentVertices;
        firstVertex->x = (float)polygon->cornerXa;
        firstVertex->y = (float)polygon->cornerYa;
        firstVertex->z = 0x3f7ff972;
        firstVertex->rhw = 0x3f800000;
        firstVertex->colour = polygon->colourA;
        firstVertex->specular = -0x1000000;
        secondVertex = worldSkyList->currentVertices + 1;
        secondVertex->x = (float)polygon->cornerXb;
        secondVertex->y = (float)polygon->cornerYb;
        secondVertex->z = 0x3f7ff972;
        secondVertex->rhw = 0x3f800000;
        secondVertex->colour = polygon->colourB;
        secondVertex->specular = -0x1000000;
        thirdVertex = worldSkyList->currentVertices + 2;
        thirdVertex->x = (float)polygon->cornerXc;
        thirdVertex->y = (float)polygon->cornerYc;
        thirdVertex->z = 0x3f7ff972;
        thirdVertex->rhw = 0x3f800000;
        thirdVertex->colour = polygon->colourC;
        thirdVertex->specular = -0x1000000;
        theFourthVertex = worldSkyList->currentVertices + 3;
        theFourthVertex->x = (float)polygon->cornerXd;
        theFourthVertex->y = (float)polygon->cornerYd;
        theFourthVertex->z = 0x3f7ff972;
        theFourthVertex->rhw = 0x3f800000;
        theFourthVertex->colour = polygon->colourD;
        theFourthVertex->specular = -0x1000000;
    }
}

/* WHAT IT DOES: Shows the next picture of water and other moving ground.
 * HOW: Each has its number of pictures and the time for one; the game's timer gives the
 *      picture. The address of the raw picture is still worked out but not used.
 * Entry: the frames gone by, which are not used.
 * Exit: nothing. */
/* @implements 0x007449C2 ff7 AnimateWorldTextures */
void AnimateWorldTextures(int frames)
{
    int unusedWord;
    u32 i;
    int notUsed;
    int rawPicture;
    TextureAnimation *animation;

    animation = (TextureAnimation *)textureAnimations;
    for (i = 0; i < textureAnimationCount; i++) {
        rawPicture = (int)&textureAnimationCount + (animation->picturesStart >> 2) * 4 + (animation->pictureSize >> 2) * ((u32)GetGameTimerTicks() / animation->pictureTime % animation->pictureCount) * 4;
        worldTextures[movingTextureNumbers[i]] = movingTexturePictures[movingTextureStarts[i] + (u32)GetGameTimerTicks() / animation->pictureTime % animation->pictureCount];
        animation++;
    }
}

/* WHAT IT DOES: Makes the matrix of the view from pitch, distance, angle and roll.
 * HOW: Turns the distance by the pitch to find where the camera stands, takes away the height
 *      of the view and reads the new pitch from a table of angles, so that the camera looks at
 *      the player. Then joins the angle and the roll.
 * Entry: the angle of the view.
 * Exit: the turn and shift of the view and its pitch are set. */
/* @implements 0x00744A8E ff7 MakeWorldViewMatrix */
void MakeWorldViewMatrix(s16 angle)
{
    int turnMatrix[8];
    int rollMatrix[8];
    int shiftXWord;
    int shift_y_cur;
    int shiftZValue;
    int notUsed;
    int camera;
    int cameraY;
    int cameraZ;
    int unusedNow;
    s16 angles[2];
    s16 anglesZUsed;
    int ratioValue;

    angles[0] = UpdateWorldLift();
    anglesZUsed = 0;
    angles[1] = anglesZUsed;
    PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)turnMatrix);
    shiftZValue = 0;
    shift_y_cur = shiftZValue;
    shiftXWord = shift_y_cur;
    PsxTransMatrix((PsxMatrixNode *)turnMatrix, (EffectScratchWork *)&shiftXWord);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    angles[1] = 0;
    angles[0] = angles[1];
    anglesZUsed = presentViewDistance;
    PsxRotTrans((EffectScratchVector *)angles, (EffectScratchWork *)&camera, &ratioValue);
    shiftXWord = 0;
    shift_y_cur = 0;
    ratioValue = cameraY * 16 - worldViewHeight;
    shiftZValue = presentViewDistance;
    PsxTransMatrix((PsxMatrixNode *)worldViewShift, (EffectScratchWork *)&shiftXWord);
    ratioValue = ratioValue * 256 / (cameraZ * 16);
    if (ratioValue < 0) {
        ratioValue = 0;
    } else if (ratioValue >= 512) {
        ratioValue = 511;
    }
    angles[0] = worldAngleTable[ratioValue] + 0x800;
    worldViewPitch = angles[0];
    angles[1] = angle;
    anglesZUsed = 0;
    PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)turnMatrix);
    angles[1] = 0;
    angles[0] = angles[1];
    anglesZUsed = worldViewRoll;
    PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)rollMatrix);
    PsxMulMatrix0((PsxMatrix *)rollMatrix, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)worldViewTurn);
}

/* The angle worldViewAngle one step nearer to worldViewAngleTarget: a small step, or a large one when slowly is 0.
 * The steps are halved when worldFrameStep is 1. */
inline int FollowAngle(int slowly)
{
    return slowly ? worldFrameStep == 1 ? worldViewAngle * 31 + worldViewAngleTarget >> 5 : worldViewAngle * 15 + worldViewAngleTarget >> 4
                : worldFrameStep == 1 ? worldViewAngle * 7 + worldViewAngleTarget >> 3 : worldViewAngle * 3 + worldViewAngleTarget >> 2;
}

/* WHAT IT DOES: Moves the player on the world map from the buttons, and turns the view.
 * HOW: Reads the buttons unless movement is off. The player's model gives the speed, the
 *      direction buttons the movement and the heading, and two other buttons turn the view. The
 *      movement is turned by the angle of the view before use. In view mode 3 and under water
 *      the player also rises and sinks. The other buttons count when they are newly pressed:
 *      they change the way of looking and the map picture, open the menu and let the submarine
 *      dive or rise. On a rope bridge the step is led along the bridge. In the end the shown
 *      angle follows the wanted one by the shorter way.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00744C08 ff7 MoveWorldPlayer */
void MoveWorldPlayer(void)
{
    int thisWantedSpeed;
    int theTurnSteps;
    int theTurnedStep[2];
    int turnedStepZ;
    int notUsed;
    int stepX;
    int smoothShift;
    int climb;
    int matrixRoom[8];
    int isStrafingNow;
    int buttons;
    s16 oneStep[2];
    s16 stepVectorZNow;
    int flagsHere;
    int model;
    int placeXNow;
    int placeY;
    int vectorZ;
    int unusedKept;
    s16 anglesHeld[2];
    s16 anglesZKept;
    int fullSpeed;
    int leanWord;
    int theStepZ;

    theStepZ = 0;
    stepX = theStepZ;
    SelectPlayerEntity();
    model = GetPlayerEntityModel();
    if (worldPlayerControl && (isPositionTextHidden <= 0 && IsWorldGroundFound())) {
        buttons = GetButtonsHeld();
        if (worldViewMode != 2 && (worldViewMode != 3 && (worldMapKind != 3 && buttons & 0xc))) {
            SetWorldViewMode(2);
        }
        if (model == 5 && buttons & 0x40) {
            buttons &= ~0xf000;
        }
        if (IsPlayerModelInMask(0x2000) && (worldViewMode == 2 && (worldMapKind != 2 && buttons & 0x20))) {
            buttons &= ~0x4000;
        }
        if (IsPlayerOnChocobo()) {
            fullSpeed = worldFrameStep * 60;
        } else {
            switch (model) {
            case 3:
                fullSpeed = worldFrameStep * 120;
                break;
            case 5:
                fullSpeed = worldFrameStep * 60;
                break;
            case 6:
                fullSpeed = worldFrameStep * 45;
                break;
            default:
                fullSpeed = worldFrameStep * 30;
            }
        }
        if (((buttons & 1 && !(lastWorldButtons & 1)) || (buttons & 2 && !(lastWorldButtons & 2))) && (worldViewMode != 3 && (!forcedViewPitch && (worldMapKind != 2 && worldMapKind != 3)))) {
            SetWorldViewMode(worldViewMode ? 0 : 2);
            worldScreenCentreTarget = worldViewMode ? 160 : 120;
        }
        if (IsPlayerModelInMask(0x2000) && (worldViewMode == 2 && (worldMapKind != 2 && buttons & 0x20))) {
            buttons |= 0x1000;
        }
        worldPadAngle = 0xffff;
        if (buttons & 0x8000) {
            stepX = -fullSpeed;
            worldPadAngle = 0xfc00;
        }
        if (buttons & 0x2000) {
            stepX = fullSpeed;
            worldPadAngle = 0x400;
        }
        if (buttons & 0x1000) {
            if (worldPadAngle == -1) {
                theStepZ = -fullSpeed;
                worldPadAngle = 0x800;
            } else {
                stepX = stepX * 3 >> 2;
                theStepZ = fullSpeed * -3 >> 2;
                worldPadAngle += worldPadAngle >> 1;
            }
        }
        if (buttons & 0x4000) {
            if (worldPadAngle == -1) {
                theStepZ = fullSpeed;
                worldPadAngle = 0;
            } else {
                stepX = stepX * 3 >> 2;
                theStepZ = fullSpeed * 3 >> 2;
                worldPadAngle -= worldPadAngle >> 1;
            }
        }
        if (worldViewMode == 2 || (worldViewMode == 3 || worldMapKind == 3)) {
            isStrafingNow = worldViewMode == 3 && buttons & 0x80;
            if (worldMapKind == 3) {
                worldViewAngleTarget += UpdateSnowfield(buttons & 0xf000, buttons & 0x20 && !(lastWorldButtons & 0x20));
            } else if (!isStrafingNow) {
                theTurnSteps = (buttons & 4 ? 1 : 0) + (buttons & (worldViewMode == 2 && (worldMapKind != 2 && buttons & 0x4000) ? 0x2000 : 0x8000) ? 1 : 0);
                if (theTurnSteps) {
                    worldViewAngleTarget -= worldFrameStep * 8 * theTurnSteps * (buttons & 0x5000 ? 1 : 2) >> (worldMapKind == 2 && !(buttons & 4));
                }
                theTurnSteps = (buttons & 8 ? 1 : 0) + (buttons & (worldViewMode == 2 && (worldMapKind != 2 && buttons & 0x4000) ? 0x8000 : 0x2000) ? 1 : 0);
                if (theTurnSteps) {
                    worldViewAngleTarget += worldFrameStep * 8 * theTurnSteps * (buttons & 0x5000 ? 1 : 2) >> (worldMapKind == 2 && !(buttons & 8));
                }
            }
            if (worldViewAngleTarget < 0) {
                worldViewAngleTarget += 0x1000;
            } else if (worldViewAngleTarget >= 0x1000) {
                worldViewAngleTarget -= 0x1000;
            }
            leanWord = 0;
            if (buttons & 0x8000) {
                leanWord = 128;
            } else if (buttons & 0x2000) {
                leanWord = -128;
            }
            if (worldViewMode == 3 || worldMapKind == 2) {
                thisWantedSpeed = buttons & (isStrafingNow ? 0xf000 : 32) ? fullSpeed : 0;
                worldForwardSpeed = worldMapKind == 2 ? thisWantedSpeed : worldForwardSpeed * 3 + thisWantedSpeed >> 2;
                if (isStrafingNow) {
                    stepX = buttons & 0x8000 ? -worldForwardSpeed : buttons & 0x2000 ? worldForwardSpeed : 0;
                    theStepZ = buttons & 0x1000 ? -worldForwardSpeed : buttons & 0x4000 ? worldForwardSpeed : 0;
                } else {
                    stepX = 0;
                    theStepZ = -worldForwardSpeed;
                }
                if (!(buttons & 0x20)) {
                    leanWord = 0;
                }
            } else if (worldPadAngle != -1) {
                TurnActiveEntity(worldPadAngle - worldViewAngleTarget);
            }
            oneStep[0] = stepX;
            oneStep[1] = 0;
            stepVectorZNow = theStepZ;
            anglesZKept = 0;
            anglesHeld[0] = anglesZKept;
            anglesHeld[1] = -worldViewAngleTarget;
            PsxRotMatrix((EffectScratchVector *)anglesHeld, (PsxTurnMatrix *)matrixRoom);
            vectorZ = 0;
            placeY = vectorZ;
            placeXNow = placeY;
            PsxTransMatrix((PsxMatrixNode *)matrixRoom, (EffectScratchWork *)&placeXNow);
            PsxSetRotMatrix((PsxTurnMatrix *)matrixRoom);
            PsxSetTransMatrix((PsxMatrixNode *)matrixRoom);
            PsxRotTrans((EffectScratchVector *)oneStep, (EffectScratchWork *)theTurnedStep, &flagsHere);
            stepX = theTurnedStep[0];
            theStepZ = turnedStepZ;
            climb = 0;
            if (worldViewMode == 3 && !isStrafingNow) {
                GetPlayerEntityPosition((int)&placeXNow);
                if ((buttons & 0x1000 && (placeY > 500 && (isPlayerClearOfGround && GetPlayerTerrain() != 27))) || placeY > worldFlightHeight) {
                    RaiseActiveEntity(worldFrameStep * -50);
                    climb = 10;
                } else if (buttons & 0x4000 && placeY < worldFlightHeight - worldFrameStep * 50) {
                    RaiseActiveEntity(worldFrameStep * 50);
                    climb = -10;
                }
            }
            if (worldMapKind == 2) {
                GetPlayerEntityPosition((int)&placeXNow);
                if (buttons & 0x1000 && (placeY > -0x1388 && isPlayerClearOfGround)) {
                    RaiseActiveEntity(worldFrameStep * -30);
                    climb = 10;
                }
                if (buttons & 0x4000 && placeY < -0xbb8) {
                    RaiseActiveEntity(worldFrameStep * 30);
                    climb = -10;
                }
            }
            if (worldViewMode == 3) {
                smoothShift = (((IsActiveEntityMoving() && (worldViewRoll > 0 ? worldViewRoll : -worldViewRoll) >= 16) || leanWord) * 2 | worldFrameStep == 1) + 3;
                worldViewRoll = ((1 << smoothShift) - 1) * worldViewRoll + leanWord + (1 << smoothShift - 1) >> smoothShift;
                worldFlightClimb = worldFlightClimb * 3 + climb >> 2;
                SetPlayerEntityTilt(worldFlightClimb + 4, worldViewRoll * 4, -worldViewRoll * 2);
            }
            if (!leanWord && (worldViewRoll > 0 ? worldViewRoll : -worldViewRoll) <= 4) {
                worldViewRoll = 0;
            }
            if (worldMapKind == 3) {
            } else {
                if (worldPadAngle != -1) {
                    worldPadAngle += 0x800;
                    if (worldPadAngle > 0x800) {
                        worldPadAngle -= 0x1000;
                    }
                    if (!(buttons & 0x4000)) {
                        worldPadAngle >>= 1;
                    }
                    worldWalkAngle = worldPadAngle;
                } else {
                    worldPadAngle = worldWalkAngle;
                }
                TurnActiveEntity(0x800 - worldViewAngleTarget + (worldViewMode == 2 && worldMapKind != 2 ? worldPadAngle : 0));
            }
        } else {
            worldViewRoll >>= 1;
            if (worldPadAngle != -1) {
                TurnActiveEntity(worldPadAngle);
            }
        }
        if (model == 6) {
            if (buttons & 0xf000 && !(lastWorldButtons & 0xf000)) {
                SlideWorldVehiclePitch(8, 32);
            }
            if (!(buttons & 0xf000) && lastWorldButtons & 0xf000) {
                SlideWorldVehiclePitch(8, 0);
            }
        }
        if (IsPlayerModelInMask(0x2000) && (buttons & 0x40 && !(lastWorldButtons & 0x40))) {
            if (worldMapKind == 2 && GetPlayerTerrain() == 3) {
                StartSubmarineRise();
            } else {
                if (GetPlayerTerrain() == 3) {
                    StartSubmarineDive();
                }
            }
        }
        if ((buttons & 0x800 && !(lastWorldButtons & 0x800)) || (buttons & 0x100 && !(lastWorldButtons & 0x100))) {
            SetWorldRadarMode(!worldMapKind ? (GetWorldRadarMode() + 1) % 3 : !GetWorldRadarMode() * 2);
        }
        if (buttons & 0x10 && (!(lastWorldButtons & 0x10) && worldMapState == 1)) {
            if (model == 3) {
                CallWorldSystemScript(6);
            } else {
                if (IsPlayerModelInMask(71) && GetPlayerTerrain() != 14) {
                    StartWorldFadeOut(16, 1);
                    SetWorldPlayerControl(0, 1);
                    worldMapState = 2;
                    SetWorldFrameSkipOn(0);
                }
            }
        }
        if (buttons & 0xa00c) {
            GetWorldRandom();
        }
        lastWorldButtons = buttons;
        if (GetPlayerTerrain() == 14) {
            AddRopeBridgePush(&stepX, &theStepZ);
        }
        if (model == 5) {
            SetWorldVehicleSound(stepX | theStepZ ? 493 : -493);
        }
        MoveActiveEntity(stepX, theStepZ);
        StopActiveEntityAtOthers();
    }
    if (!worldPlayerControl && GetPlayerTerrain() == 14) {
        AddRopeBridgePush(&stepX, &theStepZ);
        MoveActiveEntity(stepX, theStepZ);
        StopActiveEntityAtOthers();
    }
    if (worldViewMode != 3) {
        worldScreenCentreY = worldScreenCentreY * 3 + worldScreenCentreTarget >> 2;
    }
    if (worldViewAngle < worldViewAngleTarget - 0x800) {
        worldViewAngle += 0x1000;
    } else if (worldViewAngle > worldViewAngleTarget + 0x800) {
        worldViewAngle -= 0x1000;
    }
    worldViewAngle = FollowAngle(3);
}

/* WHAT IT DOES: Sets the camera for the point reached in taking off or landing.
 * HOW: From the ground to the full height the picture moves up, the lens gets wider, the
 *      distance goes from 10000 to 4000, and the ground curves down from 2500 on instead of
 *      5000.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00745A3D ff7 SetWorldFlightCamera */
void SetWorldFlightCamera(void)
{
    worldScreenCentreY = !lastWorldViewMode ? 120 - (worldLiftProgress * 30 >> 8) : 160 - (worldLiftProgress * 70 >> 8);
    worldLensDistance = 400 - (worldLiftProgress * 200 >> 8);
    presentViewDistance = 0x2710 - (worldLiftProgress * 0x1770 >> 8);
    worldCurveStart = 0x1388 - (worldLiftProgress * 0x9c4 >> 8);
}

/* WHAT IT DOES: Moves taking off and landing on and gives the pitch of the camera.
 * HOW: The speed grows in the first half and falls in the second, until 0 is reached. The
 *      player's height goes between the ground and the height of flight. After landing the old
 *      way of looking comes back. Distance and pitch of the view then follow their wanted
 *      values, the forced ones when there are any.
 * Entry: nothing.
 * Exit: the pitch, mixed with the one for flying. */
/* @implements 0x00745AD6 ff7 UpdateWorldLift */
int UpdateWorldLift(void)
{
    int mode;
    int myLastPlace;
    int lastPlaceY;
    int unusedHeld[2];
    int groundHeight;
    int myPlace[4];
    int wanted;

    if (worldLiftDirection) {
        if (!worldLiftSpeed) {
            if (worldLiftDirection > 0) {
                SetWorldViewMode(3);
                worldFlightHeight = GetPlayerEntityModel() - 3 ? 0x7d0 : 0xfa0;
            }
            worldLiftAngle = worldViewAngleTarget;
            if (worldLiftAngle >= 0x800) {
                worldLiftAngle -= 0x1000;
            }
        }
        worldLiftSpeed += worldFrameStep * ((worldLiftProgress < 128) * 2 + (-1));
        if (worldLiftSpeed) {
            worldLiftProgress += worldLiftSpeed;
            if (worldLiftProgress < 0) {
                worldLiftProgress = 0;
            } else if (worldLiftProgress > 256) {
                worldLiftProgress = 256;
            }
            SetWorldFlightCamera();
            GetPlayerEntityPosition((int)myPlace);
            GetPlayerEntityLastPosition((int)&myLastPlace);
            groundHeight = GetPlayerGroundHeight();
            HoldPlayerEntityHeight(groundHeight + (((worldLiftDirection > 0 ? worldFlightHeight : lastPlaceY) - groundHeight) * worldLiftProgress >> 8));
            if (!lastWorldViewMode || lastWorldViewMode == 1) {
                worldViewAngleTarget = worldLiftProgress * worldLiftAngle >> 8;
            }
        } else {
            if (worldLiftDirection < 0) {
                SetWorldViewMode(lastWorldViewMode);
                SetWorldPlayerControl(0, 2);
            }
            worldLiftDirection = 0;
        }
    }
    mode = worldLiftDirection < 0 && !lastWorldViewMode ? 0 : worldViewMode;
    wanted = forcedViewPitch ? forcedViewPitch : worldViewPitches[mode] + viewLiftPitch;
    presentViewPitch = worldFrameStep == 1 ? presentViewPitch * 7 + wanted >> 3 : presentViewPitch * 3 + wanted >> 2;
    wanted = forcedViewDistance ? forcedViewDistance : worldViewDistances[mode];
    presentViewDistance = worldFrameStep == 1 ? presentViewDistance * 7 + wanted >> 3 : presentViewDistance * 3 + wanted >> 2;
    return worldLiftProgress * ((worldViewHeight >> 5) + 0x6d6) + (256 - worldLiftProgress) * presentViewPitch >> 8;
}

/* WHAT IT DOES: Works out the values of the characters again when the party changed.
 * HOW: Does so before a battle and before the menu.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00745D8A ff7 RefreshWorldPartyStats */
void RefreshWorldPartyStats(void)
{
    if (isPartyChanged == 1) {
        ComputePartyStats();
        UpdatePartyLimits();
        isPartyChanged = 0;
    }
}

/* WHAT IT DOES: Moves the state of the map on by one frame.
 * HOW: State 0 moves the view from its forced distance and pitch to the normal ones. State 2
 *      waits for the fade and then leaves for the field or opens and closes the menu. States 4
 *      and 5 move the submarine down or up and end in 6 or 7. State 3 ends the map. Below 0 the
 *      frames until the map starts are counted up.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00745DAC ff7 UpdateWorldMapState */
void UpdateWorldMapState(void)
{
    int place;
    int theHeight;
    int unused[2];

    switch (worldMapState) {
    case 0:
        if (forcedViewDistance) {
            forcedViewDistance += 80;
            if (forcedViewDistance >= worldViewDistances[worldViewMode] >> 1 && (worldMapKind != 2 && worldMapKind != 3)) {
                isWorldSkyShown = 1;
            }
            if (forcedViewDistance >= worldViewDistances[worldViewMode]) {
                forcedViewDistance = 0;
                if (!forcedViewPitch) {
                    worldMapState = 1;
                }
            }
        }
        if (forcedViewPitch) {
            forcedViewPitch += 3;
            if (forcedViewPitch >= worldViewPitches[worldViewMode]) {
                forcedViewPitch = 0;
                if (worldMapKind != 2 && worldMapKind != 3) {
                    isWorldSkyShown = 1;
                }
                if (!forcedViewDistance) {
                    worldMapState = 1;
                }
            }
        }
        break;
    case 2:
        if (IsWorldFadeDone()) {
            if (isWorldLeavingForField) {
                worldMapState = 3;
                isWorldLeavingForField = 0;
            } else if (!worldMenuOpen) {
                SaveWorldPlaceName(GetPlayerRegion());
                SaveWorldState();
                ClaimWorldLoader(3);
                RefreshWorldPartyStats();
                WorldMenuIdle();
                worldMenuOpen = 1;
                UpdateWorldFadeLayers();
            } else {
                ReleaseWorldLoader(3);
                SetWorldPlayerControl(1, 1);
                UpdateWorldPartyAfterMenu();
                ResetWorldPrims();
                SetWorldScreenOffset();
                StartWorldFadeIn(16, 1);
                worldMapState = 1;
                worldMenuOpen = 0;
                SetWorldFrameSkipOn(1);
            }
        }
        break;
    case 4:
    case 5:
        GetPlayerEntityPosition((int)&place);
        SetPlayerEntityHeight(theHeight + submarineSpeed);
        submarineSpeed += submarineSpeed >> 2;
        if (IsWorldFadeDone()) {
            worldMapState = (worldMapState != 4) + 6;
        }
        break;
    case 3:
        worldMapState = 9;
        break;
    default:
        if (worldMapState < 0) {
            worldMapState++;
            if (!worldMapState) {
                if (worldMapKind != 2 && worldMapKind != 3) {
                    isWorldSkyShown = 1;
                }
                worldMapState = 1;
                StartWorldFadeIn(16, 1);
            }
        }
    }
}

/* WHAT IT DOES: Does nothing.
 * HOW: It is called just before the menu opens.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00746044 ff7 WorldMenuIdle */
void WorldMenuIdle(void)
{
}

/* WHAT IT DOES: Looks at the player from farther above when ground is in the way.
 * HOW: Takes the mean of the last frames, so that a short block does not count. After 15
 *      frames, and while the player moves or the block has lasted 15 frames, the pitch goes
 *      down by 5 a frame to -350 at most, and back again when the way is free. Not under water.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00746049 ff7 LiftBlockedWorldView */
void LiftBlockedWorldView(void)
{
    if (worldMapState == 1 && worldMapKind != 2) {
        viewBlockedLevel = viewBlockedLevel * 7 + worldViewBlocked * 256 >> 3;
        isViewBlocked = viewBlockedLevel > 128;
        viewBlockedFrames = isViewBlocked ? viewBlockedFrames + 1 : 0;
        if (wasViewBlocked != isViewBlocked) {
            isViewLiftOn = 0;
            viewLiftWait = 15;
        }
        if ((IsPlayerEntityMoving() || viewBlockedFrames >= 15) && viewLiftWait-- < 0) {
            isViewLiftOn = 1;
        }
        if (isViewLiftOn) {
            if (isViewBlocked) {
                if (viewLiftPitch > -350) {
                    viewLiftPitch -= 5;
                }
            } else if (viewLiftPitch < 0) {
                viewLiftPitch += 5;
            }
        }
        wasViewBlocked = isViewBlocked;
    }
}

/* WHAT IT DOES: Gives the state of the map.
 * HOW: Reads the variable.
 * Entry: nothing.
 * Exit: below 0 before the start, 0 opening, 1 running, 2 fading out for the menu or a field, 3
 *        leaving, 4 diving, 5 rising, 6 to 8 leaving for the underwater map, the overworld or a
 *        field at once, 9 done. */
/* @implements 0x00746168 ff7 GetWorldMapState */
int GetWorldMapState(void)
{
    return worldMapState;
}
