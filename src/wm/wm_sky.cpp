#include "game.h"

/* WHAT IT DOES: Lights the whole picture up for a moment.
 * HOW: The layer that darkens the picture is drawn bright for two frames; it only shows while
 *      the picture is partly dark.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00749A20 ff7 StartWorldFlash */
void StartWorldFlash(void)
{
    isWorldFlashOn = 1;
    isWorldFlashSecondFrame = 0;
}

/* WHAT IT DOES: Ends the light over the whole picture.
 * HOW: Clears its variable.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00749A39 ff7 StopWorldFlash */
void StopWorldFlash(void)
{
    isWorldFlashOn = 0;
}

/* WHAT IT DOES: Lights the whole picture up and notes that it came with sound effect 433.
 * HOW: Sets the note first.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00749A48 ff7 StartMarkedWorldFlash */
void StartMarkedWorldFlash(void)
{
    isMarkedFlashStarted = 1;
    StartWorldFlash();
}

/* WHAT IT DOES: Ends the light and clears the note.
 * HOW: It is done when the map starts and when a battle begins.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00749A5C ff7 ClearMarkedWorldFlash */
void ClearMarkedWorldFlash(void)
{
    isMarkedFlashStarted = 0;
    StopWorldFlash();
}

/* WHAT IT DOES: Tells whether the light with sound effect 433 was started.
 * HOW: Reads the variable.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x00749A70 ff7 WasMarkedWorldFlashStarted */
int WasMarkedWorldFlashStarted(void)
{
    return isMarkedFlashStarted;
}

/* WHAT IT DOES: Says that nobody holds the file loader.
 * HOW: Clears the bits of all owners.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00749A7A ff7 ResetWorldLoader */
void ResetWorldLoader(void)
{
    worldLoaderOwners = 0;
}

/* WHAT IT DOES: Takes the file loader for one owner when it is free.
 * HOW: Each owner has a bit; one with a higher number may push in before the others: 0 the
 *      blocks of the map, 2 the models, 3 the menu and battles. The reading of blocks or models
 *      is stopped then. An owner that has it already and is the highest gets it again.
 * Entry: the number of the owner.
 * Exit: 1 when he has it, else 0. */
/* @implements 0x00749A89 ff7 ClaimWorldLoader */
int ClaimWorldLoader(s16 owner)
{
    if (worldLoaderOwners & 1 << owner && !(worldLoaderOwners & ~((1 << owner + 1) - 1))) {
        return 1;
    }
    if (1 << owner > worldLoaderOwners) {
        if (worldLoaderOwners == 1) {
            CancelWorldBlockLoad();
        } else if (worldLoaderOwners & 4) {
            CancelWorldModelLoad();
        }
        worldLoaderOwners |= 1 << owner;
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Gives the file loader free.
 * HOW: Reports error 80 when the owner was not the highest one or did not have it. When the
 *      blocks are next they may be read again.
 * Entry: the number of the owner.
 * Exit: nothing. */
/* @implements 0x00749B1E ff7 ReleaseWorldLoader */
void ReleaseWorldLoader(s16 owner)
{
    u32 ownerBit;

    if (worldLoaderOwners & ~((1 << owner + 1) - 1) || !(worldLoaderOwners & 1 << owner)) {
        ReportWorldError(80);
    }
    worldLoaderOwners &= ~(1 << owner);
    if (owner) {
        for (ownerBit = 1 << owner - 1; ownerBit && !(worldLoaderOwners & ownerBit); ownerBit >>= 1) {
        }
        if (ownerBit == 1) {
            AllowWorldBlockLoad();
        }
    }
}

/* WHAT IT DOES: Starts the random numbers of the world map from a seed.
 * HOW: Makes 17 words from the top bits of a simple generator, fills up to 521 words with
 *      shifts and exclusive ors of earlier ones, copies them to worldRandomNumbers and mixes
 *      that three times.
 * Entry: the seed.
 * Exit: worldRandomPosition is 520, so the next number starts a new round. */
/* @implements 0x00749BC1 ff7 SeedWorldRandom */
void SeedWorldRandom(int seed)
{
    int bit;
    int index;
    u32 numbers[521];
    u32 bits;

    bits = 0;
    for (index = 0; index <= 16; index++) {
        for (bit = 0; bit < 32; bit++) {
            seed = seed * 0x5d588b65 + 1;
            bits = bits >> 1 | seed & ~0x7fffffff;
        }
        numbers[index] = bits;
    }
    numbers[16] = numbers[16] << 23 ^ numbers[0] >> 9 ^ numbers[15];
    for (index = 17; index <= 520; index++) {
        numbers[index] = numbers[index - 17] << 23 ^ numbers[index - 16] >> 9 ^ numbers[index - 1];
    }
    for (index = 0; index < 521; index++) {
        worldRandomNumbers[index] = numbers[index];
    }
    MixWorldRandom();
    MixWorldRandom();
    MixWorldRandom();
    worldRandomPosition = 520;
}

/* WHAT IT DOES: Makes the next 521 random numbers.
 * HOW: Each is joined by exclusive or with the one 32 places before it; the first 32 with those
 *      489 places later.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00749D33 ff7 MixWorldRandom */
void MixWorldRandom(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        worldRandomNumbers[i] ^= worldRandomNumbersAhead[i];
    }
    for (i = 32; i < 521; i++) {
        worldRandomNumbers[i] ^= worldRandomNumbersBack[i];
    }
}

/* WHAT IT DOES: Gives the next random number.
 * HOW: Makes new ones when all 521 were given out. Only the lower byte of each word is given.
 * Entry: nothing.
 * Exit: 0 to 255. */
/* @implements 0x00749DA8 ff7 GetWorldRandom */
int GetWorldRandom(void)
{
    worldRandomPosition++;
    if (worldRandomPosition >= 521) {
        MixWorldRandom();
        worldRandomPosition = 0;
    }
    return worldRandomNumbers[worldRandomPosition];
}

/* WHAT IT DOES: Gives the distance between two places over the edges of the map.
 * HOW: Adds the three distances along the axes; it is no straight line.
 * Entry: the two places.
 * Exit: the distance. */
/* @implements 0x00749DE3 ff7 GetWorldDistance */
int GetWorldDistance(WorldProbe *from, WorldPoint *to)
{
    int distanceZ;
    int distanceY;
    int distanceX;

    distanceX = from->x - to->x > 0 ? from->x - to->x : -(from->x - to->x);
    if (distanceX >= 0x24000) {
        distanceX = 0x48000 - distanceX;
    }
    distanceY = from->y - to->y > 0 ? from->y - to->y : -(from->y - to->y);
    distanceZ = from->z - to->z > 0 ? from->z - to->z : -(from->z - to->z);
    if (distanceZ >= 0x1c000) {
        distanceZ = 0x38000 - distanceZ;
    }
    return distanceX + distanceY + distanceZ;
}

/* WHAT IT DOES: Turns an offset around the upright axis.
 * HOW: The result takes the place of the offset.
 * Entry: the offset or 0, and the angle.
 * Exit: nothing. */
/* @implements 0x00749EC0 ff7 RotateWorldOffset */
void RotateWorldOffset(EffectScratchVector *offset, s16 angle)
{
    int turnedX;
    int turnedY;
    int theTurnedZ;
    int unused;
    int theMatrix[8];
    int flags;
    s16 angles[2];
    s16 anglesZUsed;

    if (offset) {
        theTurnedZ = 0;
        turnedY = theTurnedZ;
        turnedX = turnedY;
        anglesZUsed = 0;
        angles[0] = anglesZUsed;
        angles[1] = angle;
        PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)theMatrix);
        PsxSetRotMatrix((PsxTurnMatrix *)theMatrix);
        PsxTransMatrix((PsxMatrixNode *)theMatrix, (EffectScratchWork *)&turnedX);
        PsxSetTransMatrix((PsxMatrixNode *)theMatrix);
        PsxRotTrans(offset, (EffectScratchWork *)&turnedX, &flags);
        offset->x = turnedX;
        offset->y = turnedY;
        offset->z = theTurnedZ;
    }
}

/* WHAT IT DOES: Gives the angle of an offset in the plane.
 * HOW: Reads it from the table of angles by the ratio of the smaller to the larger part and
 *      puts it into the right eighth of the circle.
 * Entry: the parts to the east and to the south.
 * Exit: the angle, -2048 to 2048; 0 when both are 0. */
/* @implements 0x00749F69 ff7 GetWorldAngle */
s16 GetWorldAngle(int offsetX, int offsetZ)
{
    s16 angle;
    s16 spare;

    angle = 0;
    spare = 0;
    if (offsetX || offsetZ) {
        if (offsetZ >= 0) {
            if (offsetX >= 0) {
                angle = offsetX >= offsetZ ? 0x400 - worldAngleTable[offsetZ * 256 / offsetX] : worldAngleTable[offsetX * 256 / offsetZ];
            } else {
                angle = -offsetX <= offsetZ ? -worldAngleTable[-offsetX * 256 / offsetZ] : worldAngleTable[offsetZ * 256 / -offsetX] - 0x400;
            }
        } else if (offsetX < 0) {
            angle = -offsetX >= -offsetZ ? -worldAngleTable[-offsetZ * 256 / -offsetX] - 0x400 : worldAngleTable[-offsetX * 256 / -offsetZ] - 0x800;
        } else {
            angle = offsetX <= -offsetZ ? 0x800 - worldAngleTable[offsetX * 256 / -offsetZ] : worldAngleTable[-offsetZ * 256 / offsetX] + 0x400;
        }
    }
    return angle;
}

/* WHAT IT DOES: Gives the angle from one place to another.
 * HOW: Takes the straight difference; the edges of the map are not looked at.
 * Entry: the two places.
 * Exit: the angle. */
/* @implements 0x0074A0EE ff7 GetAngleToWorldPoint */
s16 GetAngleToWorldPoint(WorldProbe *from, WorldPoint *to)
{
    return GetWorldAngle(to->x - from->x, to->z - from->z);
}

/* WHAT IT DOES: Makes the polygon with the usual colour of the sky.
 * HOW: The two upper corners have one colour, the two lower ones another. The polygon is as
 *      wide as the screen and reaches down to 180.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0074A113 ff7 ResetWorldSky */
void ResetWorldSky(void)
{
    int unused;
    WorldSkyPolygon *polygon;

    polygon = (WorldSkyPolygon *)worldSkyPolygon;
    polygon->redB = usualSkyTopRed;
    polygon->redA = usualSkyTopRed;
    polygon->greenB = usualSkyTopGreen;
    polygon->greenA = usualSkyTopGreen;
    polygon->blueB = usualSkyTopBlue;
    polygon->blueA = usualSkyTopBlue;
    polygon->redD = usualSkyBottomRed;
    polygon->redC = usualSkyBottomRed;
    polygon->greenD = usualSkyBottomGreen;
    polygon->greenC = usualSkyBottomGreen;
    polygon->blueD = usualSkyBottomBlue;
    polygon->blueC = usualSkyBottomBlue;
    polygon->colourB = usualSkyTopRed << 16 | usualSkyTopGreen * 256 | usualSkyTopBlue;
    polygon->colourA = polygon->colourB;
    polygon->colourD = usualSkyBottomRed << 16 | usualSkyBottomGreen * 256 | usualSkyBottomBlue;
    polygon->colourC = polygon->colourD;
    polygon->colourA |= ~0x7fffffff;
    polygon->colourB |= ~0x7fffffff;
    polygon->colourC |= ~0x7fffffff;
    polygon->colourD |= ~0x7fffffff;
    polygon->cornerXd = worldScreenWidth;
    polygon->cornerXb = worldScreenWidth;
    polygon->cornerYd = worldScreenScale * 180;
    polygon->cornerYc = polygon->cornerYd;
    worldHorizon = 0;
}

/* WHAT IT DOES: Gives the polygon with the colour of the sky.
 * HOW: There is only one.
 * Entry: nothing.
 * Exit: the polygon. */
/* @implements 0x0074A2A5 ff7 GetWorldSkyPolygon */
WorldSkyPolygon *GetWorldSkyPolygon(void)
{
    return (WorldSkyPolygon *)worldSkyPolygon;
}

/* WHAT IT DOES: Always gives 0.
 * HOW: Nothing calls it; its purpose is not known.
 * Entry: nothing.
 * Exit: 0. */
/* @implements 0x0074A2AF ff7 GetZeroForSky */
int GetZeroForSky(void)
{
    return 0;
}

/* WHAT IT DOES: Gives the line of the horizon.
 * HOW: Reads the number that was worked out for this frame.
 * Entry: nothing.
 * Exit: the height on the screen. */
/* @implements 0x0074A2B6 ff7 GetWorldHorizon */
int GetWorldHorizon(void)
{
    return worldHorizon;
}

/* WHAT IT DOES: Finds the horizon and lays the colour of the sky above it.
 * HOW: Projects a point on the ground 16384 units ahead and takes the line 26 below it. The
 *      four corners reach from there up over the edge of the picture and lean with the view.
 * Entry: the angle of the view.
 * Exit: nothing. */
/* @implements 0x0074A2C0 ff7 PlaceWorldSky */
void PlaceWorldSky(s16 viewAngle)
{
    int turnedX;
    int turnedY;
    int cornerZ;
    int curUnused;
    int matrix[8];
    int theHorizon;
    float theInverseW;
    s16 offset[2];
    s16 myCornerOffsetZ;
    int curScreenMatrix[16];
    int flag;
    WorldSkyPolygon *polygon;
    float screenY;
    int curViewMatrix[16];
    s16 angles[2];
    s16 roll;
    int point_x;
    int curPointY;
    int ownPointZ;
    int myClipX;
    float curClipY;
    int spareVar;
    float clip_w_kept;

    polygon = (WorldSkyPolygon *)worldSkyPolygon;
    offset[0] = 0;
    offset[1] = -worldViewHeight;
    myCornerOffsetZ = 0xc000;
    RotateWorldOffset((EffectScratchVector *)offset, -viewAngle);
    SetWorldPointMatrix((int)offset);
    ownPointZ = 0;
    curPointY = ownPointZ;
    point_x = curPointY;
    PsxMatrixToTransposedFloat(PsxGetMatrix(), (Matrix4 *)curViewMatrix);
    MakePointToScreenMatrix((int)curViewMatrix, (int)curScreenMatrix);
    TransformPointToClip((int)curScreenMatrix, (int)&point_x, (int)&myClipX);
    theInverseW = 1.0f / (clip_w_kept * worldScreenScaleFloat);
    screenY = curClipY * theInverseW;
    theHorizon = (int)screenY + 26;
    worldHorizon = theHorizon;
    angles[1] = 0;
    angles[0] = angles[1];
    roll = GetWorldViewRoll();
    PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    turnedX = worldScreenLeft + 160;
    turnedY = theHorizon;
    cornerZ = 0;
    PsxTransMatrix((PsxMatrixNode *)matrix, (EffectScratchWork *)&turnedX);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    myCornerOffsetZ = 0;
    offset[0] = 0xff4c;
    offset[1] = -theHorizon - 24;
    PsxRotTrans((EffectScratchVector *)offset, (EffectScratchWork *)&turnedX, &flag);
    polygon->cornerXa = turnedX * worldScreenScale;
    polygon->cornerYa = turnedY * worldScreenScale;
    offset[0] = 180;
    offset[1] = -theHorizon - 24;
    PsxRotTrans((EffectScratchVector *)offset, (EffectScratchWork *)&turnedX, &flag);
    polygon->cornerXb = turnedX * worldScreenScale;
    polygon->cornerYb = turnedY * worldScreenScale;
    offset[0] = 0xff4c;
    offset[1] = 0;
    PsxRotTrans((EffectScratchVector *)offset, (EffectScratchWork *)&turnedX, &flag);
    polygon->cornerXc = turnedX * worldScreenScale;
    polygon->cornerYc = turnedY * worldScreenScale;
    offset[0] = 180;
    offset[1] = 0;
    PsxRotTrans((EffectScratchVector *)offset, (EffectScratchWork *)&turnedX, &flag);
    polygon->cornerXd = turnedX * worldScreenScale;
    polygon->cornerYd = turnedY * worldScreenScale;
}

/* WHAT IT DOES: Prepares the clouds and the meteor in the sky.
 * HOW: The clouds are up to three pieces of a picture 64 high. The meteor is not shown at
 *      first.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0074A593 ff7 InitWorldClouds */
void InitWorldClouds(void)
{
    int buffer;
    WorldSkyQuad *quad;

    for (buffer = 0; buffer < 1; buffer++) {
        for (quad = (WorldSkyQuad *)(buffer * 144 + (int)worldCloudQuads); (u32)quad < buffer * 144 + (int)worldCloudQuadsEnd; quad++) {
            quad->colourBlue = 64;
            quad->colourGreen = 64;
            quad->colourRed = 64;
            quad->colour = -0x7f808081;
            quad->textureVb = 0;
            quad->textureVa = 0;
            quad->textureVd = 63;
            quad->textureVc = 63;
            quad->list = worldCloudList;
        }
        quad = (WorldSkyQuad *)worldMeteorQuad;
        quad->list = worldMeteorList;
    }
    isMeteorShown = 0;
}

/* WHAT IT DOES: Draws a piece of cloud or the meteor.
 * HOW: Brings the corners to the size of the screen and draws it far away, behind the ground.
 * Entry: the quad; its corners are changed.
 * Exit: nothing. */
/* @implements 0x0074A653 ff7 DrawWorldSkyPicture */
void DrawWorldSkyPicture(WorldSkyQuad *quad)
{
    ScreenVertex *theFourthVertex;
    ScreenVertex *thirdVertex;
    ScreenVertex *secondVertex;
    ScreenVertex *firstVertex;
    float curTopV;
    float rightU;
    float myLeftU;
    float bottomV;

    myLeftU = (float)quad->textureUa * quad->list->texelWidth;
    rightU = (float)quad->textureUb * quad->list->texelWidth;
    curTopV = (float)quad->textureVa * quad->list->texelHeight;
    bottomV = (float)quad->textureVc * quad->list->texelHeight;
    quad->screenXa *= worldScreenScale;
    quad->screenYa *= worldScreenScale;
    quad->screenXb *= worldScreenScale;
    quad->screenYb *= worldScreenScale;
    quad->screenXc *= worldScreenScale;
    quad->screenYc *= worldScreenScale;
    quad->screenXd *= worldScreenScale;
    quad->screenYd *= worldScreenScale;
    if (ReserveSpritePrimitives(1, quad->list) && IsWorldDrawingOn()) {
        firstVertex = quad->list->currentVertices;
        firstVertex->x = (float)quad->screenXa;
        firstVertex->y = (float)quad->screenYa;
        firstVertex->z = 0x3f7fbe77;
        firstVertex->rhw = 0x3f800000;
        firstVertex->colour = quad->colour;
        firstVertex->specular = -0x1000000;
        firstVertex->u = *(int *)&myLeftU;
        firstVertex->v = *(int *)&curTopV;
        secondVertex = quad->list->currentVertices + 1;
        secondVertex->x = (float)quad->screenXb;
        secondVertex->y = (float)quad->screenYb;
        secondVertex->z = 0x3f7fbe77;
        secondVertex->rhw = 0x3f800000;
        secondVertex->colour = quad->colour;
        secondVertex->specular = -0x1000000;
        secondVertex->u = *(int *)&rightU;
        secondVertex->v = *(int *)&curTopV;
        thirdVertex = quad->list->currentVertices + 2;
        thirdVertex->x = (float)quad->screenXc;
        thirdVertex->y = (float)quad->screenYc;
        thirdVertex->z = 0x3f7fbe77;
        thirdVertex->rhw = 0x3f800000;
        thirdVertex->colour = quad->colour;
        thirdVertex->specular = -0x1000000;
        thirdVertex->u = *(int *)&myLeftU;
        thirdVertex->v = *(int *)&bottomV;
        theFourthVertex = quad->list->currentVertices + 3;
        theFourthVertex->x = (float)quad->screenXd;
        theFourthVertex->y = (float)quad->screenYd;
        theFourthVertex->z = 0x3f7fbe77;
        theFourthVertex->rhw = 0x3f800000;
        theFourthVertex->colour = quad->colour;
        theFourthVertex->specular = -0x1000000;
        theFourthVertex->u = *(int *)&rightU;
        theFourthVertex->v = *(int *)&bottomV;
    }
}

/* WHAT IT DOES: Draws the clouds and the picture in the sky.
 * HOW: The clouds follow the view more slowly than the ground, by the distance at which the
 *      ground curves down, and go round after 256. They are drawn in two or three pieces, by
 *      where the picture starts again. The meteor stands at one angle of the view and is only
 *      drawn when it is in the picture. Twelve corners are turned with the view first.
 * Entry: the angle of the view.
 * Exit: nothing. */
/* @implements 0x0074A958 ff7 DrawWorldClouds */
void DrawWorldClouds(s16 viewAngle)
{
    WorldSkyQuad *curMeteorQuad;
    s16 screenXaNow;
    s16 screenYaHeld;
    int restLeftTop[2];
    s16 oneScreenXb;
    s16 screenYbKept;
    int myUnusedLeftBottom[2];
    s16 screenXcHeld;
    s16 myScreenYc;
    int depthFirstSeamTopUsed[2];
    s16 firstSeamBottomX;
    s16 theScreenYd;
    int theDepthFirstSeamBottom[2];
    s16 screenXeHeld;
    s16 screenYe;
    int depthSeamTop[2];
    s16 screenXf;
    s16 thisSeamBottomY;
    int theDepthSeamBottom[2];
    s16 screen_xg_here;
    s16 theRightTopY;
    int spareRightTop[2];
    s16 screenXhNow;
    s16 ownScreenYh;
    int restRightBottom[2];
    int curScreenXi;
    s16 oneScreenYi;
    int depthMeteorLeftTop[2];
    s16 myScreenXj;
    s16 myMeteorLeftBottomY;
    int spareMeteorLeftBottom[2];
    int theScreenXk;
    s16 thisMeteorRightTopY;
    int depthMeteorRightTop[2];
    s16 own_screen_xl;
    s16 screenYlVal;
    int spareMeteorRightBottom[2];
    int matrix[4];
    int myMatrixShift[2];
    int notUsed[2];
    int curveStartUsed;
    int i;
    int bufferIndex;
    int bottomHere;
    s16 oneCornerA[4];
    s16 curCornerB[2];
    int cornerDepthB;
    s16 cornerCRoom[2];
    int curCornerZC;
    s16 thisCornerD[2];
    int myCornerDepthD;
    s16 cornerENow[2];
    int unusedCornerE;
    s16 cornerF[2];
    int spareCornerF;
    s16 cornerG[2];
    int spareCornerG;
    s16 cornerHKept[2];
    int unusedCornerH;
    s16 meteorCornerA[2];
    int thisCornerDepthI;
    s16 meteorCornerB[2];
    int ownCornerDepthJ;
    s16 meteorCornerC[2];
    int thisCornerDepthK;
    s16 meteorCornerD[2];
    int spareCornerLWord;
    int thisOrderEntry;
    int flags;
    s16 angles[2];
    s16 roll;
    int oneCloudStep;
    WorldSkyQuad *quad;

    bufferIndex = GetWorldBufferIndex();
    quad = (WorldSkyQuad *)worldCloudQuads;
    thisOrderEntry = GetWorldSkyOrderEntry();
    if (thisOrderEntry) {
        curveStartUsed = GetWorldCurveStart();
        if (!curveStartUsed) {
            curveStartUsed = 1;
        }
        bottomHere = GetWorldHorizon() - 44 - (curveStartUsed >> 8);
        if (viewAngle - worldCloudAngle > 0x800) {
            viewAngle -= 0x1000;
        } else if (worldCloudAngle - viewAngle > 0x800) {
            viewAngle += 0x1000;
        }
        oneCloudStep = (viewAngle - worldCloudAngle) * curveStartUsed / 0x2710;
        worldCloudPosition -= oneCloudStep;
        if (worldCloudPosition < 0) {
            worldCloudPosition += 256;
        } else if (worldCloudPosition > 255) {
            worldCloudPosition -= 256;
        }
        worldCloudAngle += oneCloudStep * 0x2710 / curveStartUsed;
        worldCloudAngle &= 0xfff;
        curCornerB[0] = 0xff60;
        oneCornerA[0] = curCornerB[0];
        thisCornerD[0] = worldCloudPosition - 352;
        cornerCRoom[0] = thisCornerD[0];
        cornerF[0] = worldCloudPosition - 96;
        cornerENow[0] = cornerF[0];
        cornerHKept[0] = 160;
        cornerG[0] = cornerHKept[0];
        cornerG[1] = bottomHere - 64;
        cornerENow[1] = cornerG[1];
        cornerCRoom[1] = cornerENow[1];
        oneCornerA[1] = cornerCRoom[1];
        cornerHKept[1] = bottomHere;
        cornerF[1] = cornerHKept[1];
        thisCornerD[1] = cornerF[1];
        curCornerB[1] = thisCornerD[1];
        meteorCornerB[0] = (-viewAngle << 20 >> 20) * (curveStartUsed - 500) / 0x2710 - 72;
        meteorCornerA[0] = meteorCornerB[0];
        meteorCornerD[0] = meteorCornerA[0] + 144;
        meteorCornerC[0] = meteorCornerD[0];
        meteorCornerC[1] = bottomHere - 112;
        meteorCornerA[1] = meteorCornerC[1];
        meteorCornerD[1] = bottomHere - 48;
        meteorCornerB[1] = meteorCornerD[1];
        angles[1] = 0;
        angles[0] = angles[1];
        roll = GetWorldViewRoll();
        PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)matrix);
        PsxSetRotMatrix((PsxTurnMatrix *)matrix);
        *(int *)((char *)myMatrixShift + 2) = worldScreenLeft + 160;
        *(int *)((char *)myMatrixShift + 6) = 40;
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
        for (i = 0; i < 12; i++) {
            PsxRotTrans((EffectScratchVector *)((int)oneCornerA + i * 8), (EffectScratchWork *)((int)&screenXaNow + i * 16), &flags);
        }
        if (worldCloudPosition < 192) {
            quad->screenXa = screenXaNow;
            quad->screenXc = oneScreenXb;
            quad->screenXb = screenXeHeld;
            quad->screenXd = screenXf;
            quad->screenYa = screenYaHeld;
            quad->screenYc = screenYbKept;
            quad->screenYb = screenYe;
            quad->screenYd = thisSeamBottomY;
            quad->textureUc = 192 - worldCloudPosition;
            quad->textureUa = quad->textureUc;
            quad->textureUd = 255;
            quad->textureUb = 255;
            DrawWorldSkyPicture(quad);
        } else {
            quad->screenXa = screenXaNow;
            quad->screenXc = oneScreenXb;
            quad->screenXb = screenXcHeld;
            quad->screenXd = firstSeamBottomX;
            quad->screenYa = screenYaHeld;
            quad->screenYc = screenYbKept;
            quad->screenYb = myScreenYc;
            quad->screenYd = theScreenYd;
            quad->textureUc = 255 - worldCloudPosition + 192;
            quad->textureUa = quad->textureUc;
            quad->textureUd = 255;
            quad->textureUb = 255;
            DrawWorldSkyPicture(quad);
            quad++;
            quad->screenXa = screenXcHeld;
            quad->screenXc = firstSeamBottomX;
            quad->screenXb = screenXeHeld;
            quad->screenXd = screenXf;
            quad->screenYa = myScreenYc;
            quad->screenYc = theScreenYd;
            quad->screenYb = screenYe;
            quad->screenYd = thisSeamBottomY;
            quad->textureUc = 0;
            quad->textureUa = 0;
            quad->textureUd = 255;
            quad->textureUb = 255;
            DrawWorldSkyPicture(quad);
        }
        quad++;
        quad->screenXa = screenXeHeld;
        quad->screenXc = screenXf;
        quad->screenXb = screen_xg_here;
        quad->screenXd = screenXhNow;
        quad->screenYa = screenYe;
        quad->screenYc = thisSeamBottomY;
        quad->screenYb = theRightTopY;
        quad->screenYd = ownScreenYh;
        quad->textureUc = 0;
        quad->textureUa = 0;
        quad->textureUd = 255 - worldCloudPosition;
        quad->textureUb = quad->textureUd;
        DrawWorldSkyPicture(quad);
        if (isMeteorShown && (theScreenXk > worldScreenLeft && curScreenXi < worldScreenTop + 320)) {
            curMeteorQuad = (WorldSkyQuad *)worldMeteorQuad;
            curMeteorQuad->screenXa = curScreenXi;
            curMeteorQuad->screenYa = oneScreenYi;
            curMeteorQuad->screenXc = myScreenXj;
            curMeteorQuad->screenYc = myMeteorLeftBottomY;
            curMeteorQuad->screenXb = theScreenXk;
            curMeteorQuad->screenYb = thisMeteorRightTopY;
            curMeteorQuad->screenXd = own_screen_xl;
            curMeteorQuad->screenYd = screenYlVal;
            DrawWorldSkyPicture(curMeteorQuad);
        }
    }
}

/* WHAT IT DOES: Shows or hides the meteor in the sky.
 * HOW: A script sets it.
 * Entry: 1 or 0.
 * Exit: nothing. */
/* @implements 0x0074AFC2 ff7 SetMeteorShown */
void SetMeteorShown(int isShown)
{
    isMeteorShown = isShown;
}

/* WHAT IT DOES: Clears the 16 special places of the map.
 * HOW: None is active and none is chosen. Then sets the usual light.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0074AFCF ff7 ResetWorldPoints */
void ResetWorldPoints(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        worldPointHeights[i].isActive = 0;
        worldPointHeights[i].height = 0;
    }
    selectedWorldPoint = 0;
    SetUsualWorldLight();
}

/* WHAT IT DOES: Sets the usual light of the map.
 * HOW: The even light is a little blue and darker under water, and the ground gets the light
 *      from above there.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0074B01D ff7 SetUsualWorldLight */
void SetUsualWorldLight(void)
{
    if (GetWorldMapKind() == 2) {
        PsxSetBackColour(32, 32, 48);
    } else {
        PsxSetBackColour(64, 64, 64);
    }
    PsxSetFarColour(0, 0, 0);
    SetWorldGroundLight(GetWorldMapKind() == 2);
}

/* WHAT IT DOES: Chooses the special place that the next commands work on.
 * HOW: Does nothing for a wrong number.
 * Entry: the number, 0 to 15, and 1 or 0 to switch it on or off; -1 leaves that.
 * Exit: nothing. */
/* @implements 0x0074B06E ff7 SelectWorldPoint */
void SelectWorldPoint(int pointNumber, int isActive)
{
    if (pointNumber >= 0 && pointNumber < 16) {
        selectedWorldPoint = (WorldPoint *)(pointNumber * 36 + (int)worldPoints);
        if (isActive != -1) {
            selectedWorldPoint->isActive = isActive;
        }
    }
}

/* WHAT IT DOES: Puts the chosen place into a mesh.
 * HOW: Its place inside the mesh stays.
 * Entry: the column and the row; nothing is done for a wrong one.
 * Exit: nothing. */
/* @implements 0x0074B0A1 ff7 SetWorldPointMesh */
void SetWorldPointMesh(int column, int row)
{
    if (selectedWorldPoint && (column >= 0 && (column < 36 && (row >= 0 && row < 28)))) {
        selectedWorldPoint->x &= 0x1fff;
        selectedWorldPoint->z &= 0x1fff;
        selectedWorldPoint->x |= column << 13;
        selectedWorldPoint->z |= row << 13;
    }
}

/* WHAT IT DOES: Sets where the chosen place lies inside its mesh.
 * HOW: The mesh stays.
 * Entry: the way to the east and to the south, 0 to 8191.
 * Exit: nothing. */
/* @implements 0x0074B124 ff7 SetWorldPointOffset */
void SetWorldPointOffset(int insideX, int insideZ)
{
    if (selectedWorldPoint) {
        selectedWorldPoint->x &= ~0x1fff;
        selectedWorldPoint->z &= ~0x1fff;
        selectedWorldPoint->x |= insideX & 0x1fff;
        selectedWorldPoint->z |= insideZ & 0x1fff;
    }
}

/* WHAT IT DOES: Sets the colour of the light near the chosen place.
 * HOW: Writes the three parts.
 * Entry: red, green and blue.
 * Exit: nothing. */
/* @implements 0x0074B194 ff7 SetWorldPointLight */
void SetWorldPointLight(int red, int green, int blue)
{
    if (selectedWorldPoint) {
        selectedWorldPoint->lightRed = red;
        selectedWorldPoint->lightGreen = green;
        selectedWorldPoint->lightBlue = blue;
    }
}

/* WHAT IT DOES: Sets how far beyond its reach the chosen place still changes the light.
 * HOW: One unit is 1024.
 * Entry: the distance.
 * Exit: nothing. */
/* @implements 0x0074B1C5 ff7 SetWorldPointFadeRange */
void SetWorldPointFadeRange(int fadeRange)
{
    if (selectedWorldPoint) {
        selectedWorldPoint->fadeRange = fadeRange;
    }
}

/* WHAT IT DOES: Sets the reach of the chosen place, inside which its light is full.
 * HOW: One unit is 1024.
 * Entry: the distance.
 * Exit: nothing. */
/* @implements 0x0074B1DE ff7 SetWorldPointRadius */
void SetWorldPointRadius(int radius)
{
    if (selectedWorldPoint) {
        selectedWorldPoint->radius = radius;
    }
}

/* WHAT IT DOES: Sets the colour of the upper sky near the chosen place.
 * HOW: Writes the three parts.
 * Entry: red, green and blue.
 * Exit: nothing. */
/* @implements 0x0074B1F7 ff7 SetWorldPointSkyTop */
void SetWorldPointSkyTop(int red, int green, int blue)
{
    if (selectedWorldPoint) {
        selectedWorldPoint->skyTopRed = red;
        selectedWorldPoint->skyTopGreen = green;
        selectedWorldPoint->skyTopBlue = blue;
    }
}

/* WHAT IT DOES: Sets the colour of the lower sky near the chosen place.
 * HOW: Writes the three parts.
 * Entry: red, green and blue.
 * Exit: nothing. */
/* @implements 0x0074B228 ff7 SetWorldPointSkyBottom */
void SetWorldPointSkyBottom(int red, int green, int blue)
{
    if (selectedWorldPoint) {
        selectedWorldPoint->skyBottomRed = red;
        selectedWorldPoint->skyBottomGreen = green;
        selectedWorldPoint->skyBottomBlue = blue;
    }
}

/* WHAT IT DOES: Sets the light and the background colours near special places of the world map.
 * HOW: Goes through 16 records. Within the reach of one, the light and the two background
 *      colours are mixed from the usual colour and the colour of the record, by the distance.
 *      Colour parts stop at 255. When no record is near, the usual light is set again.
 * Entry: the place to compare with.
 * Exit: nothing. */
/* @implements 0x0074B259 ff7 UpdateWorldPointLight */
void UpdateWorldPointLight(WorldProbe *place)
{
    u8 upperColour[4];
    s16 lightRed;
    s16 lightGreen[2];
    int unusedWord;
    s16 light_blue_kept;
    int notUsed[4];
    int range;
    int i;
    int bufferIndex;
    int theIsInside;
    u32 thisGreen;
    int oneNear;
    int distance;
    WorldSkyPolygon *polygonHere;
    u32 ownRed;
    u32 oneBlue;
    u8 lowerColour[4];
    WorldPoint *thePoint;

    oneNear = 0;
    theIsInside = 0;
    bufferIndex = GetWorldBufferIndex();
    polygonHere = (WorldSkyPolygon *)worldSkyPolygon;
    for (i = 0; i < 16; i++) {
        thePoint = (WorldPoint *)(i * 36 + (int)worldPoints);
        if (thePoint->isActive) {
            distance = GetWorldDistance(place, thePoint) - thePoint->radius * 0x400;
            if (distance < 0) {
                distance = 0;
                theIsInside = 1;
            }
            range = thePoint->fadeRange * 0x400;
            if (distance < range) {
                oneNear = 1;
                lightRed = distance * usualGroundLightRed / range + (range - distance) * thePoint->lightRed * 7 / range;
                lightGreen[1] = distance * usualGroundLightGreen / range + (range - distance) * thePoint->lightGreen * 7 / range;
                light_blue_kept = distance * usualGroundLightBlue / range + (range - distance) * thePoint->lightBlue * 7 / range;
                SetWorldGroundLightColour((WorldLightColour *)&lightRed);
                SetWorldGroundLight(2);
                ownRed = (distance * usualSkyTopRed + (range - distance) * thePoint->skyTopRed) / range;
                if (ownRed > 255) {
                    ownRed = 255;
                }
                upperColour[2] = ownRed;
                polygonHere->redB = upperColour[2];
                polygonHere->redA = upperColour[2];
                thisGreen = (distance * usualSkyTopGreen + (range - distance) * thePoint->skyTopGreen) / range;
                if (thisGreen > 255) {
                    thisGreen = 255;
                }
                upperColour[1] = thisGreen;
                polygonHere->greenB = upperColour[1];
                polygonHere->greenA = upperColour[1];
                oneBlue = (distance * usualSkyTopBlue + (range - distance) * thePoint->skyTopBlue) / range;
                if (oneBlue > 255) {
                    oneBlue = 255;
                }
                upperColour[0] = oneBlue;
                polygonHere->blueB = upperColour[0];
                polygonHere->blueA = upperColour[0];
                ownRed = (distance * usualSkyBottomRed + (range - distance) * thePoint->skyBottomRed) / range;
                if (ownRed > 255) {
                    ownRed = 255;
                }
                lowerColour[2] = ownRed;
                polygonHere->redD = lowerColour[2];
                polygonHere->redC = lowerColour[2];
                thisGreen = (distance * usualSkyBottomGreen + (range - distance) * thePoint->skyBottomGreen) / range;
                if (thisGreen > 255) {
                    thisGreen = 255;
                }
                lowerColour[1] = thisGreen;
                polygonHere->greenD = lowerColour[1];
                polygonHere->greenC = lowerColour[1];
                oneBlue = (distance * usualSkyBottomBlue + (range - distance) * thePoint->skyBottomBlue) / range;
                if (oneBlue > 255) {
                    oneBlue = 255;
                }
                lowerColour[0] = oneBlue;
                polygonHere->blueD = lowerColour[0];
                polygonHere->blueC = lowerColour[0];
                lowerColour[3] = 128;
                upperColour[3] = lowerColour[3];
                polygonHere->colourB = *(int *)upperColour;
                polygonHere->colourA = *(int *)upperColour;
                polygonHere->colourD = *(int *)lowerColour;
                polygonHere->colourC = *(int *)lowerColour;
            }
        }
    }
    if (!oneNear) {
        SetWorldGroundLight(3);
        ResetWorldSky();
    }
}

/* WHAT IT DOES: Gives the distance from a place to the chosen special place.
 * HOW: Without a chosen one the answer is 0.
 * Entry: the place.
 * Exit: the distance. */
/* @implements 0x0074B5DF ff7 GetSelectedPointDistance */
int GetSelectedPointDistance(WorldProbe *place)
{
    return selectedWorldPoint ? GetWorldDistance(place, selectedWorldPoint) : 0;
}

/* WHAT IT DOES: Gives the angle from a place to the chosen special place.
 * HOW: Without a chosen one the answer is 0.
 * Entry: the place.
 * Exit: the angle. */
/* @implements 0x0074B611 ff7 GetSelectedPointAngle */
s16 GetSelectedPointAngle(WorldProbe *place)
{
    return selectedWorldPoint ? GetAngleToWorldPoint(place, selectedWorldPoint) : 0;
}

/* WHAT IT DOES: Makes the picture dark and clears the two layers of snow.
 * HOW: Layer 0 is the one that darkens the picture and can go up to 255, the layers of snow go
 *      up to 128.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0074B647 ff7 ResetWorldFadeLayers */
void ResetWorldFadeLayers(void)
{
    snowLayerSpeedB = 0;
    snowLayerSpeedA = snowLayerSpeedB;
    worldFadeSpeeds[0] = snowLayerSpeedA;
    snowLayerFramesB = 0;
    snowLayerFramesA = snowLayerFramesB;
    fadeLayerHoldTimes[0] = snowLayerFramesA;
    worldFadeLevels[0] = 255;
    snowLayerLevelB = 0;
    snowLayerLevelA = snowLayerLevelB;
    worldFadeLimits[0] = 255;
    snowLayerLimitB = 128;
    snowLayerLimitA = snowLayerLimitB;
}

/* WHAT IT DOES: Moves and draws the layer that darkens the picture and the two layers of snow.
 * HOW: The dark layer covers the screen and changes faster the darker it is. While the light
 *      over the picture is on it is drawn bright instead, for two frames. The snow layers show
 *      a picture that swings from side to side and moves down with the count that is left of
 *      their time. When the time of a layer is over it fades away.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0074B6CC ff7 UpdateWorldFadeLayers */
void UpdateWorldFadeLayers(void)
{
    ScreenVertex *fadeVertexDRef;
    ScreenVertex *fadeVertexC;
    ScreenVertex *fadeVertexB;
    ScreenVertex *oneFadeVertexA;
    ScreenVertex *snowVertexD;
    ScreenVertex *thirdSnowVertex;
    ScreenVertex *curSecondSnowVertex;
    ScreenVertex *ownFirstSnowVertex;
    float sizeV;
    float sizeU;
    float topVHere;
    float leftUValue;
    int i;
    int bufferIndex;
    int ownColour[1];
    int thisLeft;
    int thisTop;

    bufferIndex = GetWorldBufferIndex();
    thisLeft = worldScreenLeft;
    thisTop = worldScreenTop;
    for (i = 0; i < 3; i++) {
        *(u8 *)ownColour = worldFadeLevels[i];
        *(u8 *)((char *)ownColour + 1) = ownColour[0];
        *(u8 *)((char *)ownColour + 2) = *(u8 *)((char *)ownColour + 1);
        *(u8 *)((char *)ownColour + 3) = worldFadeLevels[i];
        if (worldFadeSpeeds[i]) {
            worldFadeLevels[i] += i ? worldFadeSpeeds[i] : worldFadeSpeeds[i] * (worldFadeLevels[i] + 128) >> 8;
            if (worldFadeLevels[i] <= 0) {
                worldFadeLevels[i] = 0;
                worldFadeSpeeds[i] = 0;
            } else if (worldFadeLevels[i] >= worldFadeLimits[i]) {
                worldFadeLevels[i] = worldFadeLimits[i];
                worldFadeSpeeds[i] = 0;
            }
        }
        if (worldFadeLevels[i]) {
            if (i) {
                if (ReserveSpritePrimitives(1, (DrawingList *)worldFadeLists[i]) && IsWorldDrawingOn()) {
                    leftUValue = (float)worldFadeLayerOffsets[i].left * 0.00390625f;
                    topVHere = (float)worldFadeLayerOffsets[i].top * 0.00390625f;
                    sizeU = (float)worldScreenWidth * 0.00390625f;
                    sizeV = (float)(u32)worldScreenHeight * 0.00390625f;
                    *(u8 *)((char *)ownColour + 3) = 128;
                    ownFirstSnowVertex = (ScreenVertex *)*(int *)((char *)worldFadeLists[i] + 112);
                    ownFirstSnowVertex->x = (float)thisLeft;
                    ownFirstSnowVertex->y = (float)thisTop;
                    ownFirstSnowVertex->z = 0;
                    ownFirstSnowVertex->rhw = 0x3f800000;
                    ownFirstSnowVertex->colour = ownColour[0];
                    ownFirstSnowVertex->specular = -0x1000000;
                    ownFirstSnowVertex->u = *(int *)&leftUValue;
                    ownFirstSnowVertex->v = *(int *)&topVHere;
                    curSecondSnowVertex = (ScreenVertex *)(*(int *)((char *)worldFadeLists[i] + 112) + 32);
                    curSecondSnowVertex->x = (float)thisLeft;
                    curSecondSnowVertex->y = (float)(u32)worldScreenHeight + (float)thisTop;
                    curSecondSnowVertex->z = 0;
                    curSecondSnowVertex->rhw = 0x3f800000;
                    curSecondSnowVertex->colour = ownColour[0];
                    curSecondSnowVertex->specular = -0x1000000;
                    curSecondSnowVertex->u = *(int *)&leftUValue;
                    *(float *)&curSecondSnowVertex->v = topVHere + sizeV;
                    thirdSnowVertex = (ScreenVertex *)(*(int *)((char *)worldFadeLists[i] + 112) + 64);
                    thirdSnowVertex->x = (float)worldScreenWidth + (float)thisLeft;
                    thirdSnowVertex->y = (float)thisTop;
                    thirdSnowVertex->z = 0;
                    thirdSnowVertex->rhw = 0x3f800000;
                    thirdSnowVertex->colour = ownColour[0];
                    thirdSnowVertex->specular = -0x1000000;
                    *(float *)&thirdSnowVertex->u = leftUValue + sizeU;
                    thirdSnowVertex->v = *(int *)&topVHere;
                    snowVertexD = (ScreenVertex *)(*(int *)((char *)worldFadeLists[i] + 112) + 96);
                    snowVertexD->x = (float)worldScreenWidth + (float)thisLeft;
                    snowVertexD->y = (float)(u32)worldScreenHeight + (float)thisTop;
                    snowVertexD->z = 0;
                    snowVertexD->rhw = 0x3f800000;
                    snowVertexD->colour = ownColour[0];
                    snowVertexD->specular = -0x1000000;
                    *(float *)&snowVertexD->u = leftUValue + sizeU;
                    *(float *)&snowVertexD->v = topVHere + sizeV;
                }
            } else {
                if (ReserveSpritePrimitives(1, (DrawingList *)worldFadeLists[0]) && IsWorldDrawingOn()) {
                    if (isWorldFlashOn) {
                        *(u8 *)ownColour = worldFadeLevels[i];
                        *(u8 *)((char *)ownColour + 1) = ownColour[0];
                        *(u8 *)((char *)ownColour + 2) = *(u8 *)((char *)ownColour + 1);
                        *(u8 *)((char *)ownColour + 3) = 255;
                        if (!isWorldFlashSecondFrame) {
                            isWorldFlashSecondFrame = 1;
                        } else {
                            isWorldFlashSecondFrame = 0;
                            isWorldFlashOn = 0;
                        }
                    } else {
                        *(u8 *)ownColour = 0;
                        *(u8 *)((char *)ownColour + 1) = ownColour[0];
                        *(u8 *)((char *)ownColour + 2) = *(u8 *)((char *)ownColour + 1);
                    }
                    oneFadeVertexA = (ScreenVertex *)*(int *)((char *)worldFadeLists[0] + 112);
                    oneFadeVertexA->x = (float)thisLeft;
                    oneFadeVertexA->y = (float)thisTop;
                    oneFadeVertexA->z = 0;
                    oneFadeVertexA->rhw = 0x3f800000;
                    oneFadeVertexA->colour = ownColour[0];
                    oneFadeVertexA->specular = -0x1000000;
                    fadeVertexB = (ScreenVertex *)(*(int *)((char *)worldFadeLists[0] + 112) + 32);
                    fadeVertexB->x = (float)thisLeft;
                    fadeVertexB->y = (float)(u32)worldScreenHeight + (float)thisTop;
                    fadeVertexB->z = 0;
                    fadeVertexB->rhw = 0x3f800000;
                    fadeVertexB->colour = ownColour[0];
                    fadeVertexB->specular = -0x1000000;
                    fadeVertexC = (ScreenVertex *)(*(int *)((char *)worldFadeLists[0] + 112) + 64);
                    fadeVertexC->x = (float)worldScreenWidth + (float)thisLeft;
                    fadeVertexC->y = (float)thisTop;
                    fadeVertexC->z = 0;
                    fadeVertexC->rhw = 0x3f800000;
                    fadeVertexC->colour = ownColour[0];
                    fadeVertexC->specular = -0x1000000;
                    fadeVertexDRef = (ScreenVertex *)(*(int *)((char *)worldFadeLists[0] + 112) + 96);
                    fadeVertexDRef->x = (float)worldScreenWidth + (float)thisLeft;
                    fadeVertexDRef->y = (float)(u32)worldScreenHeight + (float)thisTop;
                    fadeVertexDRef->z = 0;
                    fadeVertexDRef->rhw = 0x3f800000;
                    fadeVertexDRef->colour = ownColour[0];
                    fadeVertexDRef->specular = -0x1000000;
                }
            }
        }
        if (fadeLayerHoldTimes[i]) {
            fadeLayerHoldTimes[i]--;
            if (!fadeLayerHoldTimes[i]) {
                StartFadeLayerOut(i);
            }
        }
    }
    snowLayerLeftA = PsxSin(GetGameTimerTicks() * 16 & 0xfff) >> 3;
    snowLayerTopA = snowLayerFramesA * 8;
    snowLayerLeftB = PsxCos(GetGameTimerTicks() * 16 & 0xfff) >> 4;
    snowLayerTopB = snowLayerFramesB * 4;
}

/* WHAT IT DOES: Starts to make the picture bright.
 * HOW: Does nothing when it is bright already.
 * Entry: the speed, and a number that is not used.
 * Exit: nothing. */
/* @implements 0x0074BD22 ff7 StartWorldFadeIn */
void StartWorldFadeIn(int speed, int unusedNumber)
{
    int unused;

    if (worldFadeLevels[0] > 0) {
        worldFadeSpeeds[0] = -speed;
    } else {
        worldFadeSpeeds[0] = 0;
    }
}

/* WHAT IT DOES: Starts to make the picture dark.
 * HOW: Does nothing when it is dark already.
 * Entry: the speed, and a number that is not used.
 * Exit: nothing. */
/* @implements 0x0074BD49 ff7 StartWorldFadeOut */
void StartWorldFadeOut(int speed, int unusedNumber)
{
    int unused;

    if (worldFadeLevels[0] < worldFadeLimits[0]) {
        worldFadeSpeeds[0] = speed;
    } else {
        worldFadeSpeeds[0] = 0;
    }
}

/* WHAT IT DOES: Lets a layer come.
 * HOW: By 16 in each frame, until its limit is reached.
 * Entry: the layer.
 * Exit: nothing. */
/* @implements 0x0074BD73 ff7 StartFadeLayerIn */
void StartFadeLayerIn(int layer)
{
    worldFadeSpeeds[layer] = worldFadeLevels[layer] < worldFadeLimits[layer] ? 16 : 0;
}

/* WHAT IT DOES: Lets a layer go.
 * HOW: By 16 in each frame, until it is gone.
 * Entry: the layer.
 * Exit: nothing. */
/* @implements 0x0074BD9F ff7 StartFadeLayerOut */
void StartFadeLayerOut(int layer)
{
    worldFadeSpeeds[layer] = worldFadeLevels[layer] > 0 ? -16 : 0;
}

/* WHAT IT DOES: Lets a layer of snow come for 100 frames.
 * HOW: After that it goes away by itself.
 * Entry: the layer, 1 or 2.
 * Exit: nothing. */
/* @implements 0x0074BDC2 ff7 ShowSnowLayer */
void ShowSnowLayer(int layer)
{
    StartFadeLayerIn(layer);
    fadeLayerHoldTimes[layer] = 100;
}

/* WHAT IT DOES: Tells whether the picture has become dark or bright.
 * HOW: The speed of the layer is 0 then.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x0074BDE1 ff7 IsWorldFadeDone */
int IsWorldFadeDone(void)
{
    return !worldFadeSpeeds[0];
}

/* WHAT IT DOES: Prepares the colours from which the fog under water is made.
 * HOW: Takes 256 colours of 15 bits apart into their parts and draws 256 small random numbers.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0074BDF2 ff7 InitUnderwaterFog */
void InitUnderwaterFog(void)
{
    u32 coloursStartHeld;
    int index;
    FogColourParts *parts;
    s16 pictureCornerSpace[2];
    s16 pictureSize[2];
    s16 *colour;

    pictureCornerSpace[0] = 0;
    pictureCornerSpace[1] = 480;
    pictureSize[0] = 256;
    pictureSize[1] = 1;
    colour = (s16 *)underwaterFogOlderColours;
    coloursStartHeld = (u32)underwaterFogOlderColours;
    for (parts = (FogColourParts *)underwaterFogParts; (int)parts < coloursStartHeld; parts++) {
        parts->red = *colour * 0x400 & 0x7c00;
        parts->green = *colour * 32 & 0x7c00;
        parts->blue = *colour & 0x7c00;
        colour++;
    }
    for (index = 0; index < 256; index++) {
        underwaterFogNoise[index] = GetWorldRandom() * 4;
    }
}

/* WHAT IT DOES: Makes the colours of the fog under water.
 * HOW: Makes the older 256 colours of 15 bits for a depth, with small random numbers against
 *      stripes. Then fills the table that is used here, whatever the depth: blue at first, with
 *      green and red that get less, and in the second half blue gets less too, down to black.
 *      Both the pixels and the floats are filled.
 * Entry: the depth of the fog, 0 to 15.
 * Exit: nothing. */
/* @implements 0x0074BEB1 ff7 MakeUnderwaterFog */
void MakeUnderwaterFog(int fogDepth)
{
    int *noise;
    int green;
    s16 curMatrix[2];
    s16 theMatrixB[2];
    s16 theMatrixC[2];
    s16 myMatrixD[2];
    s16 rowD[4];
    int shift[2];
    u32 end;
    int red_now;
    int myBlue;
    int ownI;
    s16 *oneColour;
    int mixedRed;
    int thisPartGreen;
    int partBlue;
    int unused;
    int flagsNow;
    EffectScratchVector *theParts;
    int theNoiseValue;
    s16 corner[2];
    s16 size[2];

    corner[0] = 0;
    corner[1] = fogDepth + 480;
    size[0] = 256;
    size[1] = 1;
    rowD[0] = underwaterFogScales[fogDepth] * 32;
    theMatrixC[0] = rowD[0];
    curMatrix[0] = theMatrixC[0];
    myMatrixD[1] = 0;
    myMatrixD[0] = myMatrixD[1];
    theMatrixC[1] = myMatrixD[0];
    theMatrixB[1] = theMatrixC[1];
    theMatrixB[0] = theMatrixB[1];
    curMatrix[1] = theMatrixB[0];
    *(int *)((char *)rowD + 2) = 0;
    *(int *)((char *)rowD + 6) = 0;
    *(int *)((char *)shift + 2) = underwaterFogShifts[fogDepth] * 32;
    PsxSetRotMatrix((PsxTurnMatrix *)curMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curMatrix);
    oneColour = (s16 *)underwaterFogOlderColours;
    noise = &underwaterFogNoise[0];
    end = (u32)underwaterFogOlderColours;
    ownI = 0;
    for (theParts = (EffectScratchVector *)underwaterFogParts; (int)theParts < end; *(int *)&theParts += 8) {
        PsxRotTrans(theParts, (EffectScratchWork *)&mixedRed, &flagsNow);
        theNoiseValue = *noise;
        noise++;
        mixedRed += theNoiseValue;
        thisPartGreen += theNoiseValue;
        partBlue += theNoiseValue;
        *oneColour = mixedRed >> 10 & 0x1f | thisPartGreen >> 5 & 0x3e0 | partBlue & 0x7c00;
        oneColour++;
    }
    green = 187;
    red_now = green;
    myBlue = 255;
    for (ownI = 0; ownI < 256; ownI++) {
        *(u8 *)((char *)underwaterFogPixels + ownI * 4 + 2) = red_now;
        *(u8 *)((char *)underwaterFogPixels + ownI * 4 + 1) = green;
        *(u8 *)((char *)underwaterFogPixels + ownI * 4) = myBlue;
        *(u8 *)((char *)underwaterFogPixels + ownI * 4 + 3) = 255;
        if (ownI < 128) {
            red_now -= 2;
            if (red_now < 0) {
                red_now = 0;
            }
        } else {
            myBlue -= 2;
            if (myBlue < 0) {
                myBlue = 0;
            }
        }
        green--;
        if (green < 0) {
            green = 0;
        }
    }
    for (ownI = 0; ownI < 256; ownI++) {
        underwaterFogColours[ownI].red = (float)*(u8 *)((char *)underwaterFogPixels + ownI * 4 + 2);
        underwaterFogColours[ownI].green = (float)*(u8 *)((char *)underwaterFogPixels + ownI * 4 + 1);
        underwaterFogColours[ownI].blue = (float)*(u8 *)((char *)underwaterFogPixels + ownI * 4);
        underwaterFogColours[ownI].alpha = 0x437f0000;
    }
}

/* WHAT IT DOES: Clears the great snake in the swamp and prepares its twelve parts.
 * HOW: The first four parts take the pictures 7 to 4, the last four the pictures 3 to 0, and
 *      those between picture 3. Forgets the ground it found and the side from which the swamp
 *      was entered.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0074C147 ff7 InitMidgarZolom */
void InitMidgarZolom(void)
{
    int i;
    int kept;
    MidgarZolomQuad *quad;

    for (i = 0; i < 12; i++) {
        quad = (MidgarZolomQuad *)(i * 48 + (int)midgarZolomQuads);
        quad->colour = -0x7f7f7f80;
        quad->palette = i < 4 ? 7 - i : i >= 8 ? 12 - i - 1 : 3;
        quad->textureUc = (i < 4 ? 7 - i : i >= 8 ? 12 - i - 1 : 3) * 16;
        quad->textureUa = quad->textureUc;
        quad->textureVb = 0;
        quad->textureVa = 0;
        quad->textureUd = quad->textureUa + 15;
        quad->textureUb = quad->textureUd;
        quad->textureVd = quad->textureVa + 15;
        quad->textureVc = quad->textureVd;
        quad->list = (int)midgarZolomList;
    }
    midgarZolomTurn = 0;
    midgarZolomTurnFrames = midgarZolomTurn;
    swampEntrySide = 0;
    isMidgarZolomStarted = swampEntrySide;
    hasMidgarZolomGround = isMidgarZolomStarted;
    for (kept = 0; kept < 6; kept++) {
        midgarZolomGround[kept].triangle = 0;
    }
}

/* WHAT IT DOES: Lets the great snake come.
 * HOW: Does nothing when it is there already.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0074C2CD ff7 StartMidgarZolom */
void StartMidgarZolom(void)
{
    if (!isMidgarZolomStarted) {
        PlaceNewMidgarZolom();
        isMidgarZolomStarted = 1;
    }
}

/* WHAT IT DOES: Puts the great snake at its start in the swamp.
 * HOW: There are two starts, a northern and a southern one; it takes the one farther from the
 *      player. The whole track gets this place.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0074C2EA ff7 PlaceNewMidgarZolom */
void PlaceNewMidgarZolom(void)
{
    int place[2];
    int placeZ;
    int unused;
    MidgarZolomPoint *trackPoint;

    GetPlayerEntityPosition((int)place);
    if (placeZ < 0x23a98) {
        for (trackPoint = (MidgarZolomPoint *)midgarZolomTrack; (u32)trackPoint < (int)&chocoboWalkDistances[0]; trackPoint++) {
            trackPoint->x = 0x2008;
            trackPoint->z = 0x6338;
            trackPoint->height = 0;
            trackPoint->angle = 0;
        }
    } else {
        for (trackPoint = (MidgarZolomPoint *)midgarZolomTrack; (u32)trackPoint < (int)&chocoboWalkDistances[0]; trackPoint++) {
            trackPoint->x = 0x1d4c;
            trackPoint->z = 0x11f8;
            trackPoint->height = 0;
            trackPoint->angle = 0;
        }
    }
    midgarZolomAngle = 0x400;
    midgarZolomNow = (MidgarZolomPoint *)midgarZolomTrack;
}

/* WHAT IT DOES: Gives the side from which the player came into the swamp.
 * HOW: Reads the variable.
 * Entry: nothing.
 * Exit: 1 from the east, 0 from the west. */
/* @implements 0x0074C39E ff7 GetSwampEntrySide */
int GetSwampEntrySide(void)
{
    return swampEntrySide;
}

/* WHAT IT DOES: Finds the ground under the great snake when it is on a given mesh.
 * HOW: Uses the kept triangles. When there is no ground it may stand on, the height is 0.
 * Entry: the mesh.
 * Exit: nothing. */
/* @implements 0x0074C3A8 ff7 PlaceMidgarZolom */
void PlaceMidgarZolom(WorldMesh *mesh)
{
    s16 theRow;
    int placeInside[2];
    s16 thisColumn;
    int place[2];
    int placeZ;
    int unused;

    if (IsMidgarZolomActive()) {
        place[0] = midgarZolomNow->x + 0x34000;
        placeZ = midgarZolomNow->z + 0x20000;
        GetWorldMeshPlace((WorldProbe *)place, (EffectScratchVector *)placeInside, &thisColumn, &theRow);
        if (thisColumn == mesh->column && theRow == mesh->row) {
            hasMidgarZolomGround = FindWorldGround(mesh, (int)placeInside, (WorldGroundCache *)&midgarZolomGround[0].triangle, (s16 *)((int)midgarZolomNow + 6), 0, 0, 100);
            if (!hasMidgarZolomGround) {
                midgarZolomNow->height = 0;
            }
        }
    }
}

/* WHAT IT DOES: Tells whether the great snake is there and the player is near the swamp.
 * HOW: The player must be in an area of 8 by 8 meshes.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x0074C45B ff7 IsMidgarZolomActive */
int IsMidgarZolomActive(void)
{
    int place[2];
    int placeZ;
    int unused;

    GetPlayerEntityPosition((int)place);
    return isMidgarZolomStarted && (place[0] >= 0x30000 && (place[0] < 0x40000 && (placeZ >= 0x1c000 && placeZ < 0x2c000)));
}

/* WHAT IT DOES: Moves the great snake and draws it, and starts what happens when it catches the
 *      player.
 * HOW: When it has no ground it may stand on, it is pulled towards the middle and turns round.
 *      It catches the player within 200, on foot or on a chocobo; then script 7 of the map runs
 *      and it goes away. Notes from which side the player comes into the swamp, also while it
 *      is not there.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0074C4B1 ff7 UpdateMidgarZolom */
void UpdateMidgarZolom(void)
{
    int ownGapX;
    int theDistance;
    int theTerrain;
    int playerPlace[2];
    int placeZ;
    int unused;
    int model;

    GetPlayerEntityPosition((int)playerPlace);
    if (IsMidgarZolomActive()) {
        if (!hasMidgarZolomGround) {
            midgarZolomNow->x = midgarZolomNow->x * 63 + 0x2710 >> 6;
            midgarZolomNow->z = midgarZolomNow->z * 63 + 0x3a98 >> 6;
            midgarZolomAngle = midgarZolomNow->angle + 0x800;
        }
        hasMidgarZolomGround = 0;
        if (playerPlace[0] - midgarZolomNow->x - 0x34000 > 0) {
            ownGapX = playerPlace[0] - midgarZolomNow->x - 0x34000;
        } else {
            ownGapX = -(playerPlace[0] - midgarZolomNow->x - 0x34000);
        }
        theDistance = ownGapX + (placeZ - midgarZolomNow->z - 0x20000 > 0 ? placeZ - midgarZolomNow->z - 0x20000 : -(placeZ - midgarZolomNow->z - 0x20000));
        if (theDistance > 200 || (!IsPlayerModelInMask(7) && !IsPlayerOnChocobo())) {
            MoveMidgarZolom();
        } else {
            CallWorldSystemScript(7);
            isMidgarZolomStarted = 0;
        }
        DrawMidgarZolom();
    }
    theTerrain = GetPlayerTerrain() & 0x1f;
    model = GetPlayerEntityModel();
    if (model != lastPlayerModel) {
        theTerrain = lastPlayerTerrain;
    }
    lastPlayerModel = model;
    if (theTerrain == 7 && !lastPlayerTerrain) {
        swampEntrySide = playerPlace[0] > 0x36000;
    }
    lastPlayerTerrain = theTerrain;
}

/* WHAT IT DOES: Moves the great snake one step of 100 units.
 * HOW: While the player is in the swamp on foot or on a chocobo it hunts him: it tries to turn
 *      to both sides by an angle that gets larger the nearer it is, and takes the way that
 *      brings it nearer. Within 300 it goes straight on. Else it turns by chance every now and
 *      then. Its last 48 places are kept as its track.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0074C67F ff7 MoveMidgarZolom */
void MoveMidgarZolom(void)
{
    int gapXc;
    int leftGapZ;
    int gapXb;
    int turnBase;
    int curGapZa;
    int gapXa;
    s16 thisTurn;
    s16 newDistance;
    int playerPlace[2];
    int thePlayerPlaceZ;
    int unused;
    s16 turnZero;
    s16 distance;
    s16 curStep[2];
    s16 thisStepZ;
    MidgarZolomPoint *theNextPoint;

    curStep[1] = 0;
    curStep[0] = curStep[1];
    thisStepZ = 100;
    RotateWorldOffset((EffectScratchVector *)curStep, midgarZolomAngle);
    theNextPoint = midgarZolomNow + 1;
    if ((u32)theNextPoint >= (int)&chocoboWalkDistances[0]) {
        theNextPoint = (MidgarZolomPoint *)midgarZolomTrack;
    }
    theNextPoint->x = midgarZolomNow->x + curStep[0];
    theNextPoint->z = midgarZolomNow->z + thisStepZ;
    theNextPoint->angle = midgarZolomAngle;
    if ((IsPlayerModelInMask(7) || IsPlayerOnChocobo()) && GetPlayerTerrain() == 7) {
        turnZero = 0;
        GetPlayerEntityPosition((int)playerPlace);
        playerPlace[0] -= 0x34000;
        thePlayerPlaceZ -= 0x20000;
        if (theNextPoint->x - playerPlace[0] > 0) {
            gapXa = theNextPoint->x - playerPlace[0];
        } else {
            gapXa = -(theNextPoint->x - playerPlace[0]);
        }
        if (theNextPoint->z - thePlayerPlaceZ > 0) {
            curGapZa = theNextPoint->z - thePlayerPlaceZ;
        } else {
            curGapZa = -(theNextPoint->z - thePlayerPlaceZ);
        }
        distance = gapXa + curGapZa;
        if (distance > 300) {
            turnBase = 0x493e0 / distance;
        } else {
            turnBase = 0;
        }
        thisTurn = turnBase;
        curStep[1] = 0;
        curStep[0] = curStep[1];
        thisStepZ = 100;
        RotateWorldOffset((EffectScratchVector *)curStep, midgarZolomAngle + thisTurn);
        if (midgarZolomNow->x + curStep[0] - playerPlace[0] > 0) {
            gapXb = midgarZolomNow->x + curStep[0] - playerPlace[0];
        } else {
            gapXb = -(midgarZolomNow->x + curStep[0] - playerPlace[0]);
        }
        if (midgarZolomNow->z + thisStepZ - thePlayerPlaceZ > 0) {
            leftGapZ = midgarZolomNow->z + thisStepZ - thePlayerPlaceZ;
        } else {
            leftGapZ = -(midgarZolomNow->z + thisStepZ - thePlayerPlaceZ);
        }
        newDistance = gapXb + leftGapZ;
        if (newDistance < distance) {
            theNextPoint->x = midgarZolomNow->x + curStep[0];
            theNextPoint->z = midgarZolomNow->z + thisStepZ;
            theNextPoint->angle = midgarZolomAngle + thisTurn;
        }
        curStep[1] = 0;
        curStep[0] = curStep[1];
        thisStepZ = 100;
        RotateWorldOffset((EffectScratchVector *)curStep, midgarZolomAngle - thisTurn);
        if (midgarZolomNow->x + curStep[0] - playerPlace[0] > 0) {
            gapXc = midgarZolomNow->x + curStep[0] - playerPlace[0];
        } else {
            gapXc = -(midgarZolomNow->x + curStep[0] - playerPlace[0]);
        }
        newDistance = gapXc + (midgarZolomNow->z + thisStepZ - thePlayerPlaceZ > 0 ? midgarZolomNow->z + thisStepZ - thePlayerPlaceZ : -(midgarZolomNow->z + thisStepZ - thePlayerPlaceZ));
        if (newDistance < distance) {
            theNextPoint->x = midgarZolomNow->x + curStep[0];
            theNextPoint->z = midgarZolomNow->z + thisStepZ;
            theNextPoint->angle = midgarZolomAngle - thisTurn;
        }
        midgarZolomAngle = theNextPoint->angle;
    } else if (midgarZolomTurnFrames-- <= 0) {
        midgarZolomTurnFrames = GetWorldRandom() + 64 >> 2;
        midgarZolomTurn = GetWorldRandom() - 128 >> 2;
    }
    midgarZolomNow = theNextPoint;
    midgarZolomAngle += midgarZolomTurn;
    if (midgarZolomAngle < 0) {
        midgarZolomAngle += 0x1000;
    } else if (midgarZolomAngle >= 0x1000) {
        midgarZolomAngle -= 0x1000;
    }
}

/* WHAT IT DOES: Draws the twelve parts of the great snake.
 * HOW: Starts near the oldest place of the track and goes four places on for each part. A part
 *      is left out when its mesh is not loaded or when it is more than 30000 away.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0074CADC ff7 DrawMidgarZolom */
void DrawMidgarZolom(void)
{
    int gap;
    int bufferIndex;
    WorldGroundQuad *theQuad;
    MidgarZolomPartPoint *trackPointPointer;
    int viewCentre[2];
    int thisCentreZ;
    int unused;

    bufferIndex = GetWorldBufferIndex();
    GetWorldViewCentre((int)viewCentre);
    trackPointPointer = (MidgarZolomPartPoint *)((int)midgarZolomNow - 8);
    if ((u32)trackPointPointer < (int)midgarZolomTrack) {
        trackPointPointer = (MidgarZolomPartPoint *)midgarZolomTrackLast;
    }
    for (theQuad = (WorldGroundQuad *)midgarZolomQuads; (u32)theQuad < (int)&snowStormStart; theQuad++) {
        trackPointPointer += 4;
        if ((u32)trackPointPointer >= (int)&chocoboWalkDistances[0]) {
            trackPointPointer -= 48;
        }
        if (IsWorldMeshLoaded((trackPointPointer->x >> 13) + 26, (trackPointPointer->z >> 13) + 16)) {
            gap = trackPointPointer->x + 0x34000 - viewCentre[0];
            if (gap < -0x7530 || gap > 0x7530) {
                continue;
            }
            theQuad->offsetX = gap;
            gap = trackPointPointer->z + 0x20000 - thisCentreZ;
            if (gap < -0x7530 || gap > 0x7530) {
                continue;
            }
            theQuad->offsetZ = gap;
            DrawWorldGroundQuad(300, 300, trackPointPointer->height - GetHorizonDrop(theQuad->offsetX, theQuad->offsetZ) * 4, trackPointPointer->angle + 0x800, theQuad, 0);
        }
    }
}

/* WHAT IT DOES: Clears the path of the wild chocobo.
 * HOW: No search runs, no path is there and no chocobo walks.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0074CC47 ff7 ResetChocoboPath */
void ResetChocoboPath(void)
{
    chocoboPathLast = 0;
    chocoboPathNow = chocoboPathLast;
    pathBorder = 0;
    pathMeshesEnd = 0;
    worldPathTriangle = 0;
    chocoboWalkKind = 0;
    chocoboPathState = chocoboWalkKind;
    chocoboWalkPointC = 0;
    chocoboWalkPointB = chocoboWalkPointC;
    chocoboWalkPoints[0] = (u32)chocoboWalkPointB;
    isChocoboPathAwaited = 0;
}

/* WHAT IT DOES: Continues the path of triangles in the next mesh.
 * HOW: Only for the mesh the search waits for. Finds the triangle right behind the border and
 *      marks the edge through which it was entered. When there is no triangle a chocobo can
 *      walk on, or it was used, the search has to go back.
 * Entry: the mesh, now loaded.
 * Exit: nothing. */
/* @implements 0x0074CCBE ff7 ExtendChocoboPath */
void ExtendChocoboPath(WorldMesh *mesh)
{
    int myEntryEdge;
    WorldTriangle *triangle;
    int theHeight;

    if (pathBorder && (mesh && (pathNextColumn == mesh->column && pathNextRow == mesh->row))) {
        ClearPathMarks(mesh);
        if (FindWorldGround(mesh, (int)&pathNextPlaceX, 0, (s16 *)&theHeight, (int *)&triangle, 0, 0) && (!(triangle->groundHigh & 0x40) && ((triangle->groundLow & 0xe0) != 224 && 0x321b6f83 >> (triangle->groundLow & 0x1f) & 1))) {
            chocoboPathNow++;
            if ((u32)chocoboPathNow < (int)worldCloudQuads) {
                myEntryEdge = 0;
                switch (pathBorder) {
                case 1:
                    if (mesh->vertices[triangle->vertexA].x > 0x1ff6 && mesh->vertices[triangle->vertexB].x > 0x1ff6) {
                        myEntryEdge = 1;
                    } else if (mesh->vertices[triangle->vertexB].x > 0x1ff6 && mesh->vertices[triangle->vertexC].x > 0x1ff6) {
                        myEntryEdge = 2;
                    } else if (mesh->vertices[triangle->vertexC].x > 0x1ff6 && mesh->vertices[triangle->vertexA].x > 0x1ff6) {
                        myEntryEdge = 4;
                    }
                    break;
                case 2:
                    if (mesh->vertices[triangle->vertexA].z > 0x1ff6 && mesh->vertices[triangle->vertexB].z > 0x1ff6) {
                        myEntryEdge = 1;
                    } else if (mesh->vertices[triangle->vertexB].z > 0x1ff6 && mesh->vertices[triangle->vertexC].z > 0x1ff6) {
                        myEntryEdge = 2;
                    } else if (mesh->vertices[triangle->vertexC].z > 0x1ff6 && mesh->vertices[triangle->vertexA].z > 0x1ff6) {
                        myEntryEdge = 4;
                    }
                    break;
                case 3:
                    if (mesh->vertices[triangle->vertexA].x < 10 && mesh->vertices[triangle->vertexB].x < 10) {
                        myEntryEdge = 1;
                    } else if (mesh->vertices[triangle->vertexB].x < 10 && mesh->vertices[triangle->vertexC].x < 10) {
                        myEntryEdge = 2;
                    } else if (mesh->vertices[triangle->vertexC].x < 10 && mesh->vertices[triangle->vertexA].x < 10) {
                        myEntryEdge = 4;
                    }
                    break;
                case 4:
                    if (mesh->vertices[triangle->vertexA].z < 10 && mesh->vertices[triangle->vertexB].z < 10) {
                        myEntryEdge = 1;
                    } else if (mesh->vertices[triangle->vertexB].z < 10 && mesh->vertices[triangle->vertexC].z < 10) {
                        myEntryEdge = 2;
                    } else if (mesh->vertices[triangle->vertexC].z < 10 && mesh->vertices[triangle->vertexA].z < 10) {
                        myEntryEdge = 4;
                    }
                }
                if (!myEntryEdge) {
                    ReportWorldError(72);
                }
                chocoboPathNow->mesh = mesh;
                chocoboPathNow->triangle = triangle;
                chocoboPathNow->triedEdges = myEntryEdge;
                pathBorder = 0;
            } else {
                ReportWorldError(73);
            }
        } else {
            pathBorder = -1;
        }
    }
}

/* WHAT IT DOES: Takes the marks of an older search off the triangles of a mesh.
 * HOW: Does it once for each mesh in a search; the meshes that are done are kept in a list of
 *      20.
 * Entry: the mesh.
 * Exit: nothing. */
/* @implements 0x0074D0F7 ff7 ClearPathMarks */
void ClearPathMarks(WorldMesh *mesh)
{
    WorldTriangle *triangle;
    int *entry;

    if (mesh) {
        for (entry = (int *)pathMeshes; (u32)entry < (int)pathMeshesEnd && *entry != (int)mesh; entry++) {
        }
        if ((u32)entry >= (int)pathMeshesEnd) {
            if ((u32)pathMeshesEnd >= (int)&swampEntrySide) {
                ReportWorldError(71);
            }
            *pathMeshesEnd = (int)mesh;
            pathMeshesEnd++;
            for (triangle = mesh->triangles; (u32)triangle < (int)mesh->triangles + mesh->triangleCount * 12; triangle++) {
                triangle->groundHigh &= 0xbf;
            }
        }
    }
}

/* WHAT IT DOES: Starts the search for the path of a wild chocobo.
 * HOW: Does nothing while a search runs. When the player stands in the part of the map around
 *      the swamp and east of it, the path leads to a fixed place there, else out of the
 *      picture, in the direction of the view.
 * Entry: the mesh and the triangle the path starts on.
 * Exit: nothing. */
/* @implements 0x0074D1AB ff7 StartChocoboPath */
void StartChocoboPath(WorldMesh *mesh, WorldTriangle *triangle)
{
    int place[2];
    int placeZ;
    int unused;

    if (!chocoboPathState || (chocoboPathState == 2 || chocoboPathState == 3)) {
        chocoboPathNow = (ChocoboPathPoint *)chocoboPath;
        chocoboPathNow->mesh = mesh;
        chocoboPathNow->triangle = triangle;
        chocoboPathNow->triedEdges = 0;
        chocoboPathLast = 0;
        pathBorder = 0;
        pathMeshesEnd = (int *)pathMeshes;
        ClearPathMarks(mesh);
        if (triangle) {
            triangle->groundHigh |= 0x40;
        }
        worldPathTriangle = 0;
        chocoboPathState = 1;
        GetPlayerEntityPosition((int)place);
        isPathToFixedPlace = place[0] >= 0x36000 && (place[0] < 0x40000 && (placeZ >= 0x1c000 && placeZ < 0x26000));
    }
}

/* WHAT IT DOES: Chooses a triangle of the path and puts the active entity at its middle.
 * HOW: Works only when a path was found. Way 3 takes the wild chocobo as the active entity. The
 *      model gives the slot that keeps the choice. Way 1 takes the last triangle, way 2 the
 *      third or the last if that comes first, and way 3 the first in the same way.
 * Entry: the way, 1 to 3: 1 comes to the player, 2 and 3 go away.
 * Exit: nothing. */
/* @implements 0x0074D29A ff7 PlaceChocoboOnPath */
void PlaceChocoboOnPath(int walkKind)
{
    int slot;
    int model;
    int curPlace[4];

    if (chocoboPathState == 2) {
        model = GetActiveEntityModel();
        slot = model == 41 ? 1 : model == 42 ? 2 : 0;
        switch (walkKind) {
        case 1:
            chocoboWalkPoints[slot] = (u32)chocoboPathLast;
            chocoboWalkMarks[slot] = 5;
            GetPathPointPlace((ChocoboPathPoint *)chocoboWalkPoints[slot], (WorldProbe *)curPlace);
            PlaceActiveEntity((WorldPosition *)curPlace);
            break;
        case 2:
            chocoboWalkPoints[slot] = (ChocoboPathPoint *)chocoboPath + 2 < chocoboPathLast ? (u32)((ChocoboPathPoint *)chocoboPath + 2) : (u32)chocoboPathLast;
            chocoboWalkMarks[slot] = 7;
            GetPathPointPlace((ChocoboPathPoint *)chocoboWalkPoints[slot], (WorldProbe *)curPlace);
            PlaceActiveEntity((WorldPosition *)curPlace);
            break;
        case 3:
            chocoboWalkPoints[slot] = (u32)chocoboPathLast > (int)chocoboPath ? (u32)chocoboPath : (u32)chocoboPathLast;
            SelectEntityByModel(4);
            GetPathPointPlace((ChocoboPathPoint *)chocoboWalkPoints[slot], (WorldProbe *)curPlace);
            PlaceActiveEntity((WorldPosition *)curPlace);
            chocoboWalkMarks[slot] = 7;
        }
        chocoboWalkKind = walkKind;
    }
}

/* WHAT IT DOES: Gives the middle of a triangle of the path as a place on the map.
 * HOW: Takes the mean of the three corners; the height is 0.
 * Entry: the entry of the path and where the place goes, or 0.
 * Exit: nothing. */
/* @implements 0x0074D412 ff7 GetPathPointPlace */
void GetPathPointPlace(ChocoboPathPoint *pathPoint, WorldProbe *placeOut)
{
    WorldVertex *oneVertices;
    WorldTriangle *triangle;

    if (placeOut) {
        triangle = pathPoint->triangle;
        oneVertices = pathPoint->mesh->vertices;
        placeOut->x = (oneVertices[triangle->vertexA].x + oneVertices[triangle->vertexB].x + oneVertices[triangle->vertexC].x) / 3 + (pathPoint->mesh->column << 13);
        placeOut->y = 0;
        placeOut->z = (oneVertices[triangle->vertexA].z + oneVertices[triangle->vertexB].z + oneVertices[triangle->vertexC].z) / 3 + (pathPoint->mesh->row << 13);
    }
}

/* WHAT IT DOES: Does what comes when a chocobo reached the end of its way.
 * HOW: The wild chocobo that runs away goes off the map. One that came to the player lets its
 *      rider get off, or runs function 5 of its model. One that rides away goes off the map
 *      with its rider.
 * Entry: the number of the walker, 0 to 2.
 * Exit: nothing. */
/* @implements 0x0074D4DE ff7 EndChocoboWalk */
void EndChocoboWalk(int walker)
{
    SelectEntityByModel(chocoboWalkKind == 3 ? 4 : walker == 1 ? 41 : walker - 2 ? 38 : 42);
    switch (chocoboWalkKind) {
    case 3:
        RemoveActiveWorldEntity();
        chocoboWalkKind = 0;
        break;
    case 1:
        if (HasActiveEntityRider()) {
            MakeActiveEntityPlayer();
            RequestWorldDismount();
        } else {
            CallEntityScript(GetActiveEntityModel(), 5);
        }
        break;
    case 2:
        RemoveActiveEntityRider();
        RemoveActiveWorldEntity();
    }
}

/* WHAT IT DOES: Runs the search for the path and the walk of the chocobos.
 * HOW: When scripts wait for a path, a found one moves the camera and starts script 8 of the
 *      map; without one the player gets the control back. A wild chocobo that shall run away
 *      starts as soon as there is a result.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0074D58B ff7 UpdateChocoboPath */
void UpdateChocoboPath(void)
{
    RunChocoboPathSearch();
    if (isChocoboPathAwaited) {
        if (chocoboPathState == 3) {
            isChocoboPathAwaited = 0;
            chocoboPathState = 0;
            SetWorldPlayerControl(1, 5);
        } else if (chocoboPathState == 2) {
            SetWorldCameraMode(1);
            SetForcedViewDistance(0x1770);
            SetForcedViewPitch(0x5dc);
            CallWorldSystemScript(8);
            isChocoboPathAwaited = 0;
        }
    }
    if (chocoboWalkKind == 3 && ((chocoboPathState == 2 || chocoboPathState == 3) && (!chocoboWalkMarks[0] && !chocoboWalkMarksB))) {
        PlaceChocoboOnPath(3);
    }
    MoveChocobosOnPath();
}

/* WHAT IT DOES: Goes on with the search for the path.
 * HOW: Only calls the routine that does it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0074D646 ff7 RunChocoboPathSearch */
void RunChocoboPathSearch(void)
{
    SearchChocoboPath();
}

/* WHAT IT DOES: Goes one step on with the search for the path.
 * HOW: Goes from triangle to triangle over their edges, one step in a call. Each entry keeps
 *      which of the three edges were tried. At first the edge that faces best is taken, then
 *      the better one of the two others; when all were tried it goes one entry back. The path
 *      is found when the last triangle was not drawn, as it is out of the picture then, when
 *      the next mesh is not loaded, or when the list of 40 is full. On the way to the fixed
 *      place it does not matter whether the triangle is drawn. When the search goes back over
 *      the start there is no path.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0074D650 ff7 SearchChocoboPath */
void SearchChocoboPath(void)
{
    WorldTriangle *triangle;
    int resultHere;
    int edge;

    resultHere = 1;
    if (chocoboPathNow && (!pathBorder && (!worldPathTriangle || isPathToFixedPlace))) {
        triangle = chocoboPathNow->triangle;
        worldPathTriangle = triangle;
        switch (chocoboPathNow->triedEdges & 7) {
        case 0:
            edge = GetBestPathEdge(chocoboPathNow);
            chocoboPathNow->triedEdges |= edge;
            switch (edge) {
            case 1:
                resultHere = CrossPathEdge(triangle->vertexA, triangle->vertexB);
                break;
            case 2:
                resultHere = CrossPathEdge(triangle->vertexB, triangle->vertexC);
                break;
            case 4:
                resultHere = CrossPathEdge(triangle->vertexC, triangle->vertexA);
            }
            break;
        case 6:
            chocoboPathNow->triedEdges = 7;
            resultHere = CrossPathEdge(triangle->vertexA, triangle->vertexB);
            break;
        case 5:
            chocoboPathNow->triedEdges = 7;
            resultHere = CrossPathEdge(triangle->vertexB, triangle->vertexC);
            break;
        case 3:
            chocoboPathNow->triedEdges = 7;
            resultHere = CrossPathEdge(triangle->vertexC, triangle->vertexA);
            break;
        case 4:
            if (IsFirstEdgeBetter(triangle->vertexA, triangle->vertexB, triangle->vertexC)) {
                chocoboPathNow->triedEdges = 5;
                resultHere = CrossPathEdge(triangle->vertexA, triangle->vertexB);
            } else {
                chocoboPathNow->triedEdges = 6;
                resultHere = CrossPathEdge(triangle->vertexB, triangle->vertexC);
            }
            break;
        case 1:
            if (IsFirstEdgeBetter(triangle->vertexB, triangle->vertexC, triangle->vertexA)) {
                chocoboPathNow->triedEdges = 3;
                resultHere = CrossPathEdge(triangle->vertexB, triangle->vertexC);
            } else {
                chocoboPathNow->triedEdges = 5;
                resultHere = CrossPathEdge(triangle->vertexC, triangle->vertexA);
            }
            break;
        case 2:
            if (IsFirstEdgeBetter(triangle->vertexC, triangle->vertexA, triangle->vertexB)) {
                chocoboPathNow->triedEdges = 6;
                resultHere = CrossPathEdge(triangle->vertexC, triangle->vertexA);
            } else {
                chocoboPathNow->triedEdges = 3;
                resultHere = CrossPathEdge(triangle->vertexA, triangle->vertexB);
            }
            break;
        case 7:
            chocoboPathNow--;
            if ((u32)chocoboPathNow < (int)chocoboPath) {
                resultHere = 4;
            }
        }
    } else if (pathBorder < 0) {
        pathBorder = 0;
        chocoboPathNow--;
        if ((u32)chocoboPathNow < (int)chocoboPath) {
            resultHere = 4;
        }
    } else {
        pathBorder = 0;
        if (chocoboPathNow) {
            resultHere = 3;
        }
    }
    if (resultHere == 3 || resultHere == 4) {
        chocoboPathLast = chocoboPathNow;
        chocoboPathNow = 0;
        if ((u32)chocoboPathLast >= (int)worldCloudQuads) {
            chocoboPathLast--;
        }
        chocoboPathState = (resultHere != 3) + 2;
    }
}

/* WHAT IT DOES: Goes over an edge of the present triangle to the next one.
 * HOW: Looks for another triangle with the same two corners in the mesh. It must not be marked,
 *      must not have trigger 7 and must be ground for a chocobo. When there is none and both
 *      corners lie on the border of the mesh, the place behind the border is noted and the
 *      search waits for the next mesh.
 * Entry: the two corners.
 * Exit: 0 went over, 1 no way, 2 waits for the next mesh, 3 the list is full. */
/* @implements 0x0074D9EE ff7 CrossPathEdge */
int CrossPathEdge(u8 cornerA, u8 cornerB)
{
    s16 firstZ;
    s16 edgeXb;
    s16 edgeXa;
    s16 edgeZb;
    int ownSharedEdge;
    int result;
    WorldTriangle *oneTriangle;

    ownSharedEdge = 0;
    for (oneTriangle = chocoboPathNow->mesh->triangles; (u32)oneTriangle < (int)chocoboPathNow->mesh->triangles + chocoboPathNow->mesh->triangleCount * 12 && !ownSharedEdge; oneTriangle++) {
        if (oneTriangle != chocoboPathNow->triangle) {
            if ((cornerA == oneTriangle->vertexA && cornerB == oneTriangle->vertexB) || (cornerA == oneTriangle->vertexB && cornerB == oneTriangle->vertexA)) {
                ownSharedEdge = 1;
            } else if ((cornerA == oneTriangle->vertexB && cornerB == oneTriangle->vertexC) || (cornerA == oneTriangle->vertexC && cornerB == oneTriangle->vertexB)) {
                ownSharedEdge = 2;
            } else if ((cornerA == oneTriangle->vertexC && cornerB == oneTriangle->vertexA) || (cornerA == oneTriangle->vertexA && cornerB == oneTriangle->vertexC)) {
                ownSharedEdge = 4;
            }
        }
    }
    oneTriangle--;
    if (ownSharedEdge) {
        if (!(oneTriangle->groundHigh & 0x40) && ((oneTriangle->groundLow & 0xe0) != 224 && 0x321b6f83 >> (oneTriangle->groundLow & 0x1f) & 1)) {
            oneTriangle->groundHigh |= 0x40;
            chocoboPathNow++;
            if ((u32)chocoboPathNow < (int)worldCloudQuads) {
                chocoboPathNow->mesh = (WorldMesh *)*(int *)((char *)chocoboPathNow - 12);
                chocoboPathNow->triangle = oneTriangle;
                chocoboPathNow->triedEdges = ownSharedEdge;
                result = 0;
            } else {
                result = 3;
            }
        } else {
            result = 1;
        }
    } else if ((u32)chocoboPathNow < (int)chocoboPathLastEntry) {
        edgeXa = chocoboPathNow->mesh->vertices[cornerA].x;
        firstZ = chocoboPathNow->mesh->vertices[cornerA].z;
        edgeXb = chocoboPathNow->mesh->vertices[cornerB].x;
        edgeZb = chocoboPathNow->mesh->vertices[cornerB].z;
        pathNextColumn = chocoboPathNow->mesh->column;
        pathNextRow = chocoboPathNow->mesh->row;
        pathNextPlaceY = 0;
        result = 2;
        if (edgeXa < 10 && edgeXb < 10) {
            pathNextColumn--;
            if (pathNextColumn < 0) {
                pathNextColumn = 35;
            }
            pathNextPlaceX = 0x1ff6;
            pathNextPlaceZ = firstZ + edgeZb >> 1;
            pathBorder = 1;
        } else if (firstZ < 10 && edgeZb < 10) {
            pathNextRow--;
            if (pathNextRow < 0) {
                pathNextRow = 27;
            }
            pathNextPlaceX = edgeXa + edgeXb >> 1;
            pathNextPlaceZ = 0x1ff6;
            pathBorder = 2;
        } else if (edgeXa > 0x1ff6 && edgeXb > 0x1ff6) {
            pathNextColumn++;
            if (pathNextColumn >= 36) {
                pathNextColumn = 0;
            }
            pathNextPlaceX = 10;
            pathNextPlaceZ = firstZ + edgeZb >> 1;
            pathBorder = 3;
        } else if (firstZ > 0x1ff6 && edgeZb > 0x1ff6) {
            pathNextRow++;
            if (pathNextRow >= 28) {
                pathNextRow = 0;
            }
            pathNextPlaceX = edgeXa + edgeXb >> 1;
            pathNextPlaceZ = 10;
            pathBorder = 4;
        } else {
            result = 1;
        }
    } else {
        result = 3;
    }
    return result;
}

/* WHAT IT DOES: Compares two edges of a triangle for the path.
 * HOW: On the way to the fixed place the edge nearer to it is better. Else it is the one
 *      farther from the player.
 * Entry: the three corners; the first edge goes from A to B, the second from B to C.
 * Exit: 1 when the first edge is better, else 0. */
/* @implements 0x0074DE86 ff7 IsFirstEdgeBetter */
int IsFirstEdgeBetter(u8 cornerA, u8 cornerB, u8 cornerC)
{
    int playerGapXb;
    int secondGapZa;
    int playerGapXa;
    int thisGoalGapZb;
    int gapXb;
    int myGoalGapZa;
    int gapXa;
    WorldVertex *theVertices;
    int place[2];
    int placeZ;
    int unused;

    theVertices = chocoboPathNow->mesh->vertices;
    if (isPathToFixedPlace) {
        place[0] = 0x3a681;
        placeZ = 0x2195f;
        if (place[0] - (theVertices[cornerA].x + theVertices[cornerB].x >> 1) - (chocoboPathNow->mesh->column << 13) > 0) {
            gapXa = place[0] - (theVertices[cornerA].x + theVertices[cornerB].x >> 1) - (chocoboPathNow->mesh->column << 13);
        } else {
            gapXa = -(place[0] - (theVertices[cornerA].x + theVertices[cornerB].x >> 1) - (chocoboPathNow->mesh->column << 13));
        }
        if (placeZ - (theVertices[cornerA].z + theVertices[cornerB].z >> 1) - (chocoboPathNow->mesh->row << 13) > 0) {
            myGoalGapZa = placeZ - (theVertices[cornerA].z + theVertices[cornerB].z >> 1) - (chocoboPathNow->mesh->row << 13);
        } else {
            myGoalGapZa = -(placeZ - (theVertices[cornerA].z + theVertices[cornerB].z >> 1) - (chocoboPathNow->mesh->row << 13));
        }
        if (place[0] - (theVertices[cornerB].x + theVertices[cornerC].x >> 1) - (chocoboPathNow->mesh->column << 13) > 0) {
            gapXb = place[0] - (theVertices[cornerB].x + theVertices[cornerC].x >> 1) - (chocoboPathNow->mesh->column << 13);
        } else {
            gapXb = -(place[0] - (theVertices[cornerB].x + theVertices[cornerC].x >> 1) - (chocoboPathNow->mesh->column << 13));
        }
        if (placeZ - (theVertices[cornerB].z + theVertices[cornerC].z >> 1) - (chocoboPathNow->mesh->row << 13) > 0) {
            thisGoalGapZb = placeZ - (theVertices[cornerB].z + theVertices[cornerC].z >> 1) - (chocoboPathNow->mesh->row << 13);
        } else {
            thisGoalGapZb = -(placeZ - (theVertices[cornerB].z + theVertices[cornerC].z >> 1) - (chocoboPathNow->mesh->row << 13));
        }
        return gapXa + myGoalGapZa < gapXb + thisGoalGapZb;
    }
    GetPlayerEntityPosition((int)place);
    if (place[0] - (theVertices[cornerA].x + theVertices[cornerB].x >> 1) - (chocoboPathNow->mesh->column << 13) > 0) {
        playerGapXa = place[0] - (theVertices[cornerA].x + theVertices[cornerB].x >> 1) - (chocoboPathNow->mesh->column << 13);
    } else {
        playerGapXa = -(place[0] - (theVertices[cornerA].x + theVertices[cornerB].x >> 1) - (chocoboPathNow->mesh->column << 13));
    }
    if (placeZ - (theVertices[cornerA].z + theVertices[cornerB].z >> 1) - (chocoboPathNow->mesh->row << 13) > 0) {
        secondGapZa = placeZ - (theVertices[cornerA].z + theVertices[cornerB].z >> 1) - (chocoboPathNow->mesh->row << 13);
    } else {
        secondGapZa = -(placeZ - (theVertices[cornerA].z + theVertices[cornerB].z >> 1) - (chocoboPathNow->mesh->row << 13));
    }
    if (place[0] - (theVertices[cornerB].x + theVertices[cornerC].x >> 1) - (chocoboPathNow->mesh->column << 13) > 0) {
        playerGapXb = place[0] - (theVertices[cornerB].x + theVertices[cornerC].x >> 1) - (chocoboPathNow->mesh->column << 13);
    } else {
        playerGapXb = -(place[0] - (theVertices[cornerB].x + theVertices[cornerC].x >> 1) - (chocoboPathNow->mesh->column << 13));
    }
    return playerGapXa + secondGapZa > playerGapXb + (placeZ - (theVertices[cornerB].z + theVertices[cornerC].z >> 1) - (chocoboPathNow->mesh->row << 13) > 0 ? placeZ - (theVertices[cornerB].z + theVertices[cornerC].z >> 1) - (chocoboPathNow->mesh->row << 13) : -(placeZ - (theVertices[cornerB].z + theVertices[cornerC].z >> 1) - (chocoboPathNow->mesh->row << 13)));
}

/* WHAT IT DOES: Gives the edge of a triangle that faces best.
 * HOW: Compares the angles from the middle of the triangle to the middles of its edges with the
 *      wanted angle: the one to the fixed place, or the one of the view.
 * Entry: the entry of the path.
 * Exit: 1, 2 or 4 for the first, second or third edge. */
/* @implements 0x0074E4C5 ff7 GetBestPathEdge */
int GetBestPathEdge(ChocoboPathPoint *pathPoint)
{
    int middle[2];
    int middleZ;
    int notUsed;
    int smallest;
    int angle;
    int mapPlace[2];
    int mapPlaceZ;
    int unused;
    WorldVertex *verticesHere;
    WorldTriangle *theTriangle;
    int edge;
    int targetHere[2];
    int targetZ;
    int unusedNow;
    int turn;

    theTriangle = pathPoint->triangle;
    verticesHere = pathPoint->mesh->vertices;
    edge = 1;
    angle = GetWorldViewAngle();
    middle[0] = (verticesHere[theTriangle->vertexA].x + verticesHere[theTriangle->vertexB].x + verticesHere[theTriangle->vertexC].x) / 3;
    middleZ = (verticesHere[theTriangle->vertexA].z + verticesHere[theTriangle->vertexB].z + verticesHere[theTriangle->vertexC].z) / 3;
    if (isPathToFixedPlace) {
        mapPlace[0] = middle[0] + (pathPoint->mesh->column << 13);
        mapPlaceZ = middleZ + (pathPoint->mesh->row << 13);
        targetHere[0] = 0x3a681;
        targetZ = 0x2195f;
        angle = GetAngleToWorldPoint((WorldProbe *)mapPlace, (WorldPoint *)targetHere);
    } else {
        angle = GetWorldViewAngle();
    }
    targetHere[0] = verticesHere[theTriangle->vertexA].x + verticesHere[theTriangle->vertexB].x >> 1;
    targetZ = verticesHere[theTriangle->vertexA].z + verticesHere[theTriangle->vertexB].z >> 1;
    smallest = GetAngleToWorldPoint((WorldProbe *)middle, (WorldPoint *)targetHere) - angle & 0xfff;
    if (smallest >= 0x800) {
        smallest = 0x1000 - smallest;
    }
    targetHere[0] = verticesHere[theTriangle->vertexB].x + verticesHere[theTriangle->vertexC].x >> 1;
    targetZ = verticesHere[theTriangle->vertexB].z + verticesHere[theTriangle->vertexC].z >> 1;
    turn = GetAngleToWorldPoint((WorldProbe *)middle, (WorldPoint *)targetHere) - angle & 0xfff;
    if (turn >= 0x800) {
        turn = 0x1000 - turn;
    }
    if (smallest > turn) {
        smallest = turn;
        edge = 2;
    }
    targetHere[0] = verticesHere[theTriangle->vertexC].x + verticesHere[theTriangle->vertexA].x >> 1;
    targetZ = verticesHere[theTriangle->vertexC].z + verticesHere[theTriangle->vertexA].z >> 1;
    turn = GetAngleToWorldPoint((WorldProbe *)middle, (WorldPoint *)targetHere) - angle & 0xfff;
    if (turn >= 0x800) {
        turn = 0x1000 - turn;
    }
    if (smallest > turn) {
        edge = 4;
    }
    return edge;
}

/* WHAT IT DOES: Lets the chocobos walk along the path.
 * HOW: Up to three walk, each with its own marks: bit 0 needs a new goal, bit 1 walks forward,
 *      bit 2 waits to be placed, bit 3 walks. A goal lies half way between the middles of two
 *      triangles. A chocobo goes 120 units in a frame, and when the goal gets farther away
 *      again it takes the next one. Within 2000 of the fixed place it is done at once. When the
 *      last one that rides away is gone the camera and the control go back to the player.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0074E769 ff7 MoveChocobosOnPath */
void MoveChocobosOnPath(void)
{
    int fixedGapX;
    int backMarks;
    int marks;
    int curMarksForward;
    int gapZValue;
    int theGapX;
    int modelByWalker;
    int myModel;
    int nextPlaceArea[2];
    int nextPlaceZNow;
    int notUsed;
    s16 stepRoom[2];
    s16 step_z_var;
    int i;
    int place[2];
    int placeZ;
    int unused;
    int distance;

    for (i = 0; i < 3; i++) {
        if (chocoboWalkMarks[i]) {
            if (chocoboWalkKind == 3) {
                myModel = 4;
            } else {
                if (i == 1) {
                    modelByWalker = 41;
                } else {
                    modelByWalker = i - 2 ? 38 : 42;
                }
                myModel = modelByWalker;
            }
            SelectEntityByModel(myModel);
            GetActiveEntityPosition((int)place);
            if (chocoboWalkMarks[i] & 4) {
                if (!place[0] && !placeZ) {
                    GetPathPointPlace((ChocoboPathPoint *)chocoboWalkPoints[i], (WorldProbe *)place);
                    PlaceActiveEntity((WorldPosition *)place);
                } else {
                    chocoboWalkMarks[i] += 4;
                }
            } else if (chocoboWalkMarks[i] & 8) {
                if (chocoboWalkMarks[i] & 1) {
                    chocoboWalkMarks[i] &= ~0x1;
                    chocoboWalkPoints[i] += ((chocoboWalkMarks[i] & 2) - 1) * 12;
                    GetPathPointPlace((ChocoboPathPoint *)chocoboWalkPoints[i], (WorldProbe *)(i * 16 + (int)&chocoboWalkGoals[0].x));
                    if (chocoboWalkPoints[i] > (int)chocoboPath && chocoboWalkPoints[i] < (int)chocoboPathLast) {
                        GetPathPointPlace((ChocoboPathPoint *)(chocoboWalkPoints[i] + (chocoboWalkMarks[i] & 2) * 12 + (-12)), (WorldProbe *)nextPlaceArea);
                        chocoboWalkGoals[i].x = nextPlaceArea[0] + chocoboWalkGoals[i].x >> 1;
                        chocoboWalkGoals[i].z = nextPlaceZNow + chocoboWalkGoals[i].z >> 1;
                    }
                    *(int *)((char *)chocoboWalkAngles + i * 4) = GetAngleToWorldPoint((WorldProbe *)place, (WorldPoint *)(i * 16 + (int)&chocoboWalkGoals[0].x));
                    chocoboWalkDistances[i] = 0x7fff;
                }
                stepRoom[1] = 0;
                stepRoom[0] = stepRoom[1];
                step_z_var = 120;
                SetActiveEntityDirection(chocoboWalkAngles[i].angle);
                RotateWorldOffset((EffectScratchVector *)stepRoom, chocoboWalkAngles[i].angle);
                MoveActiveEntity(stepRoom[0], step_z_var);
                if (place[0] - chocoboWalkGoals[i].x > 0) {
                    theGapX = place[0] - chocoboWalkGoals[i].x;
                } else {
                    theGapX = -(place[0] - chocoboWalkGoals[i].x);
                }
                if (placeZ - chocoboWalkGoals[i].z > 0) {
                    gapZValue = placeZ - chocoboWalkGoals[i].z;
                } else {
                    gapZValue = -(placeZ - chocoboWalkGoals[i].z);
                }
                distance = theGapX + gapZValue;
                if (distance > chocoboWalkDistances[i]) {
                    if (chocoboWalkMarks[i] & 2) {
                        if (chocoboWalkPoints[i] >= (int)chocoboPathLast) {
                            curMarksForward = 0;
                        } else {
                            curMarksForward = chocoboWalkMarks[i] | 1;
                        }
                        marks = curMarksForward;
                    } else {
                        if (chocoboWalkPoints[i] <= (int)chocoboPath + i * 12 + (i > 0) * 12) {
                            backMarks = 0;
                        } else {
                            backMarks = chocoboWalkMarks[i] | 1;
                        }
                        marks = backMarks;
                    }
                    chocoboWalkMarks[i] = marks;
                }
                chocoboWalkDistances[i] = distance;
                if (isPathToFixedPlace) {
                    if (place[0] - 0x3a681 > 0) {
                        fixedGapX = place[0] - 0x3a681;
                    } else {
                        fixedGapX = -(place[0] - 0x3a681);
                    }
                    if (fixedGapX + (placeZ - 0x2195f > 0 ? placeZ - 0x2195f : -(placeZ - 0x2195f)) < 0x7d0) {
                        chocoboWalkMarks[i] = 0;
                    }
                }
                if (!chocoboWalkMarks[i]) {
                    EndChocoboWalk(i);
                    if (chocoboWalkKind == 2 && (i == 2 || (i == 1 && !SelectEntityByModel(42)))) {
                        SetWorldCameraMode(0);
                        SetWorldPlayerControl(1, 5);
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Sets what the chocobos on the path shall do.
 * HOW: Writes the variable.
 * Entry: 0 nothing, 1 come to the player, 2 ride away, 3 the wild one runs away.
 * Exit: nothing. */
/* @implements 0x0074EBE4 ff7 SetChocoboPathStep */
void SetChocoboPathStep(int walkKind)
{
    chocoboWalkKind = walkKind;
}

/* WHAT IT DOES: Tells how the search for the path ended.
 * HOW: Reads the state of the search.
 * Entry: nothing.
 * Exit: 1 found, -1 not found, 0 not done. */
/* @implements 0x0074EBF1 ff7 GetChocoboPathResult */
int GetChocoboPathResult(void)
{
    return chocoboPathState == 2 ? 1 : chocoboPathState == 3 ? -1 : 0;
}

/* WHAT IT DOES: Tells whether a chocobo is on its way.
 * HOW: Looks at the marks of all three.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x0074EC1E ff7 IsChocoboWalking */
int IsChocoboWalking(void)
{
    return chocoboWalkMarks[0] || (chocoboWalkMarksB || chocoboWalkMarksC);
}

/* WHAT IT DOES: Lets the map wait for a path and then start script 8.
 * HOW: A search that runs goes on. Nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0074EC54 ff7 AwaitChocoboPath */
void AwaitChocoboPath(void)
{
    isChocoboPathAwaited = 1;
    if (chocoboPathState != 1) {
        chocoboPathState = 0;
    }
}

/* WHAT IT DOES: Clears the storm of the snowfield.
 * HOW: The number of the next marker comes from the saved state.
 * Entry: that number, 0 to 2.
 * Exit: nothing. */
/* @implements 0x0074EC76 ff7 ResetSnowfield */
void ResetSnowfield(int nextMarker)
{
    nextSnowMarker = nextMarker;
    snowStormFacing = 0;
    snowStormStart = snowStormFacing;
    snowStormLength = snowStormStart;
    snowStormCount = snowStormLength;
    snowStormTurn = snowStormCount;
}

/* WHAT IT DOES: Runs the storms of the snowfield and lets the player set markers.
 * HOW: A count goes down while the player walks. When it reaches the length of the storm the
 *      two layers of snow come and the view starts to turn, while the figure keeps its
 *      direction on the screen; then it goes down by itself. At 0 all numbers are drawn anew.
 *      Outside a storm a marker is set 300 away from the player, along the view; there are
 *      three, and the oldest one is moved.
 * Entry: the direction buttons that are held, and whether a marker is to be set.
 * Exit: the angle by which the view turns in this frame. */
/* @implements 0x0074ECC4 ff7 UpdateSnowfield */
int UpdateSnowfield(int walkButtons, int isMarking)
{
    int place[2];
    int placeZ;
    int unused;
    s16 curOffset[2];
    s16 offsetZHeld;
    s16 viewAngle;

    viewAngle = GetWorldViewAngle();
    if (snowStormCount == snowStormLength) {
        snowStormFacing = GetActiveEntityFacing() + viewAngle;
        ShowSnowLayer(1);
        ShowSnowLayer(2);
    } else if (snowStormCount < snowStormLength) {
        TurnActiveEntity(snowStormFacing - viewAngle);
    }
    snowStormCount -= walkButtons || snowStormCount < snowStormLength;
    if (snowStormCount <= 0) {
        snowStormStart = GetWorldRandom() + 128;
        snowStormCount = snowStormStart;
        snowStormLength = (GetWorldRandom() >> 3) + 64;
        snowStormTurn = ((GetWorldRandom() & 2) - 1) * 16;
    }
    if (snowStormCount >= snowStormLength && isMarking) {
        if (!SelectEntityByModel(nextSnowMarker + 21)) {
            AddWorldEntity();
            SetActiveEntityModel(nextSnowMarker + 21);
        }
        nextSnowMarker = (nextSnowMarker + 1) % 3;
        curOffset[1] = 0;
        curOffset[0] = curOffset[1];
        offsetZHeld = 300;
        RotateWorldOffset((EffectScratchVector *)curOffset, -viewAngle);
        GetPlayerEntityPosition((int)place);
        place[0] += curOffset[0];
        placeZ += offsetZHeld;
        PlaceActiveEntity((WorldPosition *)place);
        FaceActiveEntity(-viewAngle);
        SelectPlayerEntity();
    }
    return snowStormCount < snowStormLength ? snowStormTurn : 0;
}

/* WHAT IT DOES: Gives the number of the next marker in the snow.
 * HOW: Reads the variable.
 * Entry: nothing.
 * Exit: 0 to 2. */
/* @implements 0x0074EEBD ff7 GetSnowMarker */
int GetSnowMarker(void)
{
    return nextSnowMarker;
}

/* WHAT IT DOES: Sets the state of the rope bridges from the saved state.
 * HOW: A byte for each of the three gives how strongly it swings, the fourth byte the time of
 *      the swing.
 * Entry: the four bytes.
 * Exit: nothing. */
/* @implements 0x0074EEC9 ff7 SetRopeBridges */
void SetRopeBridges(u32 packed)
{
    ropeBridgeFirstSwing = packed & 0xff;
    ropeBridgeSecondSwing = packed >> 8 & 0xff;
    ropeBridgeThirdSwing = packed >> 16 & 0xff;
    ropeBridgeTime = packed >> 24 & 0xff;
    ropeBridgePushZ = 0;
    ropeBridgePushX = ropeBridgePushZ;
}

/* WHAT IT DOES: Gives the state of the rope bridges for the saved state.
 * HOW: Packs the four bytes into one word.
 * Entry: nothing.
 * Exit: the word. */
/* @implements 0x0074EF28 ff7 GetRopeBridges */
int GetRopeBridges(void)
{
    return ropeBridgeFirstSwing | ropeBridgeSecondSwing * 256 | ropeBridgeThirdSwing << 16 | ropeBridgeTime << 24;
}

/* WHAT IT DOES: Swings a rope bridge when the player's mesh holds one.
 * HOW: Turns the listed points of the mesh, already turned to the view, by a small angle around
 *      a line high above, so that the bridge moves to the side. Works out how far the player is
 *      pushed: to the side, most in the middle of the bridge. While he is held on the bridge he
 *      is pushed towards its middle instead.
 * Entry: column and row of the mesh.
 * Exit: nothing. */
/* @implements 0x0074EF57 ff7 SwingRopeBridge */
void SwingRopeBridge(s16 column, s16 row)
{
    int myNearGapX;
    int nearness;
    int theGapZ;
    int gapXHere;
    s16 push[2];
    s16 pushRest[2];
    FloatVector *oneVertex;
    int turnedPlace[2];
    int myTurnedPlaceZ;
    int thisUnused;
    int matrixSpace[8];
    s8 *vertexNumber;
    s16 myPoint[2];
    s16 curInsideZ;
    int placeXUsed;
    int resultY;
    int curPlaceZ;
    int unused;
    int pushStrength;
    int thisPhase;
    s16 angles[2];
    s16 roll;
    int flags;
    PsxShortVector *bridge;

    bridge = FindRopeBridge(column, row);
    if (bridge && bridge->height) {
        thisPhase = ropeBridgeTime * 64 & 0xfff;
        ropeBridgeTime++;
        angles[0] = 0;
        angles[1] = bridge->z;
        roll = bridge->height * PsxSin(thisPhase) >> 17;
        PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)matrixSpace);
        PsxSetRotMatrix((PsxTurnMatrix *)matrixSpace);
        curPlaceZ = 0;
        placeXUsed = curPlaceZ;
        resultY = 0x4e20;
        PsxTransMatrix((PsxMatrixNode *)matrixSpace, (EffectScratchWork *)&placeXUsed);
        PsxSetTransMatrix((PsxMatrixNode *)matrixSpace);
        for (vertexNumber = (s8 *)((int)bridge + 8); (u32)vertexNumber < (int)bridge + 20 && *vertexNumber >= 0; vertexNumber++) {
            oneVertex = &worldVertices[*vertexNumber];
            myPoint[0] = 0;
            myPoint[1] = (s16)(int)oneVertex->y - 0x4e20;
            curInsideZ = 0;
            PsxRotTrans((EffectScratchVector *)myPoint, (EffectScratchWork *)&placeXUsed, &flags);
            oneVertex->x = (float)placeXUsed + oneVertex->x;
            oneVertex->y = (float)resultY;
            oneVertex->z = (float)curPlaceZ + oneVertex->z;
        }
        GetPlayerEntityPosition((int)&placeXUsed);
        GetWorldMeshPlace((WorldProbe *)&placeXUsed, (EffectScratchVector *)myPoint, 0, 0);
        if (GetWorldBridgeHold()) {
            push[0] = 0;
            push[1] = 0;
            pushRest[0] = 40;
            pushRest[1] = 0;
            RotateWorldOffset((EffectScratchVector *)push, ((int (*)(int, int))GetWorldAngle)(bridge->x - myPoint[0], bridge->y - curInsideZ));
            ropeBridgePushX = push[0];
            ropeBridgePushZ = pushRest[0];
        } else {
            if (myPoint[0] - bridge->x > 0) {
                gapXHere = myPoint[0] - bridge->x;
            } else {
                gapXHere = -(myPoint[0] - bridge->x);
            }
            if (curInsideZ - bridge->y > 0) {
                theGapZ = curInsideZ - bridge->y;
            } else {
                theGapZ = -(curInsideZ - bridge->y);
            }
            if (0xdac - gapXHere - theGapZ < 0) {
                nearness = 0;
            } else {
                if (myPoint[0] - bridge->x > 0) {
                    myNearGapX = myPoint[0] - bridge->x;
                } else {
                    myNearGapX = -(myPoint[0] - bridge->x);
                }
                nearness = 0xdac - myNearGapX - (curInsideZ - bridge->y > 0 ? curInsideZ - bridge->y : -(curInsideZ - bridge->y));
            }
            pushStrength = bridge->height * nearness >> 12;
            angles[0] = 0;
            angles[1] = bridge->z;
            roll = pushStrength * PsxCos(thisPhase) >> 16;
            PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)matrixSpace);
            PsxSetRotMatrix((PsxTurnMatrix *)matrixSpace);
            myPoint[0] = 0;
            myPoint[1] = resultY - 0x4e20;
            curInsideZ = 0;
            PsxRotTrans((EffectScratchVector *)myPoint, (EffectScratchWork *)turnedPlace, &flags);
            ropeBridgePushX = turnedPlace[0] >> 4;
            ropeBridgePushZ = myTurnedPlaceZ >> 4;
        }
    } else {
        ropeBridgePushZ = 0;
        ropeBridgePushX = ropeBridgePushZ;
    }
}

/* WHAT IT DOES: Gives the rope bridge of a mesh.
 * HOW: The three bridges lie in the meshes 5 18, 4 17 and 4 14.
 * Entry: the column and the row.
 * Exit: the bridge or 0. */
/* @implements 0x0074F303 ff7 FindRopeBridge */
PsxShortVector *FindRopeBridge(s16 column, s16 row)
{
    return column == 5 && row == 18 ? (PsxShortVector *)ropeBridgeFirst : column == 4 && row == 17 ? (PsxShortVector *)ropeBridgeSecond : column == 4 && row == 14 ? (PsxShortVector *)ropeBridgeThird : 0;
}

/* WHAT IT DOES: Adds the push of the swinging bridge to the player's step.
 * HOW: Each of the two may be 0.
 * Entry: the step to the east and the step to the south.
 * Exit: nothing. */
/* @implements 0x0074F374 ff7 AddRopeBridgePush */
void AddRopeBridgePush(int *stepX, int *stepZ)
{
    if (stepX) {
        *stepX += ropeBridgePushX;
    }
    if (stepZ) {
        *stepZ += ropeBridgePushZ;
    }
}

/* WHAT IT DOES: Lets the rope bridges swing more while the player walks on them, and less with
 *      time.
 * HOW: Each frame of walking adds 10 up to about 100, each frame takes 1 off. The creaking
 *      sound starts with the walking and ends when a bridge comes to rest.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0074F3A5 ff7 UpdateRopeBridges */
void UpdateRopeBridges(void)
{
    s16 theRow;
    s16 thisColumn;
    int place[4];
    PsxShortVector *bridge;

    if (GetPlayerTerrain() == 14 && GetButtonsHeld() & 0xf000) {
        GetPlayerEntityPosition((int)place);
        GetWorldMeshPlace((WorldProbe *)place, 0, &thisColumn, &theRow);
        bridge = FindRopeBridge(thisColumn, theRow);
        if (bridge && bridge->height < 100) {
            bridge->height += 10;
        }
        SetWorldVehicleSound(203);
    }
    for (bridge = (PsxShortVector *)ropeBridgeFirst; (u32)bridge < (int)ropeBridgesEnd; *(int *)&bridge += 20) {
        bridge->height -= bridge->height > 0;
        if (bridge->height == 1) {
            SetWorldVehicleSound(-203);
        }
    }
}
