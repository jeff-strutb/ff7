#include "game.h"

/* The first word of a primitive: the address of the next one and the length in words. */
#pragma pack(push, 1)
struct PrimTag {
    u32 addr : 24;
    u32 len : 8;
};
#pragma pack(pop)

/* WHAT IT DOES: Loads the sprites of the attack Time Damage of the Tonberry.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for two sprites of the folder SPECIAL/TIMEDMG with keep kind 0: the hand of a clock and
 *      a ball of light.
 * Entry: nothing.
 * Exit: the set of the attack is loaded. */
/* @implements 0x005894C0 ff7 LoadTimeDamageEffect */
void LoadTimeDamageEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !timeDamageSet) {
        myDrawingCount = 2;
        drawings = timeDamageFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/TIMEDMG", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&timeDamageSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the attack Time Damage, in which a clock appears and the
 *      picture around the target ripples.
 * HOW: Loads the set if needed and notes the size of the disc and the middle of the picture for
 *      the screen mode. Half of these numbers is noted too, for the parts that are counted in
 *      battle pixels.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00589550 ff7 StartTimeDamageEffect */
void StartTimeDamageEffect(int targets, int user)
{
    LoadTimeDamageEffect();
    switch (battleResolutionMode) {
    case 0:
        timeDamageDiscWidth = 120;
        timeDamageDiscHalf = 60;
        timeDamageScreenCentreX = 160;
        timeDamageScreenCentreY = 120;
        timeDamageHalfScreenCentreX = 80;
        timeDamageHalfScreenCentreY = 60;
        timeDamageLowResolution = 1;
        break;
    case 1:
        timeDamageDiscWidth = 120;
        timeDamageDiscHalf = 60;
        timeDamageScreenCentreX = 320;
        timeDamageScreenCentreY = 240;
        timeDamageHalfScreenCentreX = 160;
        timeDamageHalfScreenCentreY = 120;
        timeDamageLowResolution = 1;
        break;
    case 2:
        timeDamageDiscWidth = 240;
        timeDamageDiscHalf = 120;
        timeDamageScreenCentreX = 320;
        timeDamageScreenCentreY = 240;
        timeDamageHalfScreenCentreX = 160;
        timeDamageHalfScreenCentreY = 120;
        timeDamageLowResolution = 0;
    }
    StartTimeDamageOnTarget(targets, user);
}

/* WHAT IT DOES: Asks for a copy of the screen around the target, which the disc is then drawn
 *      with.
 * HOW: Gives back the texture of an earlier copy first. Then it takes a free place and asks for
 *      a square of the size of the disc with the point in its middle. The keep kind is set to 1
 *      and at once to 4.
 * Entry: the point on the screen.
 * Exit: the number of the copy is kept, -1 when there is none. */
/* @implements 0x00589669 ff7 CopyTimeDamageScreen */
void CopyTimeDamageScreen(int x, int y)
{
    PictureCopyRequest *request;
    s16 corner[2];
    s16 size[2];

    corner[0] = x - timeDamageDiscHalf;
    corner[1] = y - timeDamageDiscHalf;
    size[0] = timeDamageDiscWidth + 1;
    size[1] = timeDamageDiscWidth + 1;
    if (timeDamageScreenCopy >= 0) {
        ReleaseEffectTexture(timeDamageScreenCopy);
        timeDamageScreenCopy = -1;
    }
    if (battleResources) {
        request = TakeEffectTexture();
        if (request) {
            if (!battleScreenCopyOption) {
                request->copyKind = 0;
            }
            request->source = 0;
            request->colourKeyOn = 1;
            request->textureKind = 12;
            request->blendKind = 1;
            request->blendKind = 4;
            request->left = corner[0];
            request->top = corner[1];
            request->width = size[0];
            request->height = size[1];
            request->stepX = 1;
            request->stepY = 1;
            timeDamageScreenCopy = request->slot;
        }
    }
}

/* WHAT IT DOES: Starts the tasks of the effect for the first target.
 * HOW: Only the lowest target of the mask is used. Builds the disc, then starts the task that
 *      follows the target on the screen and the one that runs the effect; the state of the
 *      second one holds the number of the target.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00589797 ff7 StartTimeDamageOnTarget */
void StartTimeDamageOnTarget(int targets, int user)
{
    s16 *thisTask;
    int target;
    int place;
    int placeZ;

    timeDamageTargets = targets;
    for (target = 0; target < 10; target++) {
        if (targets & 1 << target) {
            GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)&place);
            break;
        }
    }
    BuildTimeDamageDisc();
    thisTask = (s16 *)(StartEffectTask((int)FollowTimeDamageTarget) * 32 + (int)&effectTasks[0].state);
    *(Block8 *)((char *)thisTask + 4) = *(Block8 *)&place;
    thisTask = (s16 *)(StartEffectTask((int)RunTimeDamage) * 32 + (int)&effectTasks[0].state);
    *thisTask = target;
    *(Block8 *)((char *)thisTask + 4) = *(Block8 *)&place;
}

/* WHAT IT DOES: Builds the meshes of the effect: a disc of 16 by 16 quads and a row of 16
 *      triangles.
 * HOW: The points stand on 17 circles of 16 points. For each there is also a share from 1 in
 *      the middle to 0 at the rim, falling with the square; it tells how far the point bulges.
 *      Each quad keeps pointers to its four points and takes its texture place from them; it
 *      has room for two packets, but only the first is filled. The triangles only get their
 *      length, code and colour, and are not drawn.
 * Entry: nothing.
 * Exit: the points, their shares, the quads and the triangles are filled. */
/* @implements 0x0058985D ff7 BuildTimeDamageDisc */
void BuildTimeDamageDisc(void)
{
    int radius;
    int buffer;
    int spare;
    int column;
    int unusedValue;
    int ringHere;
    int thisUnused[4];
    TimeDamageQuad *theQuad;
    int bulgeShare;
    int unused[3];

    for (ringHere = 0; ringHere < 17; ringHere++) {
        radius = timeDamageDiscRadius * ringHere / 16;
        bulgeShare = (timeDamageDiscRadius - radius << 12) / timeDamageDiscRadius;
        bulgeShare = bulgeShare * bulgeShare >> 12;
        for (column = 0; column < 16; column++) {
            *(s16 *)((char *)timeDamagePoints + ringHere * 64 + column * 4) = radius * PsxSin((column << 12) / 16) >> 12;
            *(s16 *)((char *)timeDamagePoints + ringHere * 64 + column * 4 + 2) = radius * PsxCos((column << 12) / 16) >> 12;
            *(int *)((char *)timeDamageBulgeShares + ringHere * 64 + column * 4) = bulgeShare;
        }
    }
    for (ringHere = 0; ringHere < 16; ringHere++) {
        for (column = 0; column < 16; column++) {
            theQuad = (TimeDamageQuad *)((int)&timeDamageQuads[0].firstCorner + ringHere * 0x600 + column * 96);
            theQuad->innerPoint = (TimeDamageInnerPoint *)((int)&timeDamagePoints[0].firstX + ringHere * 64 + column * 4);
            theQuad->innerNextPoint = (TimeDamageInnerNextPoint *)((int)&timeDamagePoints[0].firstX + ringHere * 64 + (column + 1) % 16 * 4);
            theQuad->outerPoint = (TimeDamageOuterPoint *)((int)&timeDamagePoints[0].firstX + (ringHere + 1) * 64 + column * 4);
            theQuad->outerNextPoint = (TimeDamageOuterNextPoint *)((int)&timeDamagePoints[0].firstX + (ringHere + 1) * 64 + (column + 1) % 16 * 4);
            for (buffer = 0; buffer < 1; buffer++) {
                *(int *)((char *)theQuad + buffer * 40 + 16) = *(int *)((char *)theQuad + buffer * 40 + 16) & 0xffffff | 0x9000000;
                *(u8 *)((char *)theQuad + buffer * 40 + 23) = 44;
                *(u8 *)((char *)theQuad + buffer * 40 + 28) = (theQuad->innerPoint->x + timeDamageDiscRadius) * battlePixelScale;
                *(u8 *)((char *)theQuad + buffer * 40 + 29) = (theQuad->innerPoint->y + timeDamageDiscRadius) * battlePixelScale;
                *(u8 *)((char *)theQuad + buffer * 40 + 36) = (theQuad->innerNextPoint->x + timeDamageDiscRadius) * battlePixelScale;
                *(u8 *)((char *)theQuad + buffer * 40 + 37) = (theQuad->innerNextPoint->y + timeDamageDiscRadius) * battlePixelScale;
                *(u8 *)((char *)theQuad + buffer * 40 + 44) = (theQuad->outerPoint->x + timeDamageDiscRadius) * battlePixelScale;
                *(u8 *)((char *)theQuad + buffer * 40 + 45) = (theQuad->outerPoint->y + timeDamageDiscRadius) * battlePixelScale;
                *(u8 *)((char *)theQuad + buffer * 40 + 52) = (theQuad->outerNextPoint->x + timeDamageDiscRadius) * battlePixelScale;
                *(u8 *)((char *)theQuad + buffer * 40 + 53) = (theQuad->outerNextPoint->y + timeDamageDiscRadius) * battlePixelScale;
                *(u8 *)((char *)theQuad + buffer * 40 + 22) = 128;
                *(u8 *)((char *)theQuad + buffer * 40 + 21) = 128;
                *(u8 *)((char *)theQuad + buffer * 40 + 20) = 128;
                *(s16 *)((char *)theQuad + buffer * 40 + 38) = 268;
            }
        }
    }
    for (ringHere = 0; ringHere < 1; ringHere++) {
        for (column = 0; column < 16; column++) {
            ((PrimTag *)((char *)timeDamageTriangles + ringHere * 320 + column * 20))->len = 4;
            *(u8 *)((char *)timeDamageTriangles + ringHere * 320 + column * 20 + 7) = 32;
            *(u8 *)((char *)timeDamageTriangles + ringHere * 320 + column * 20 + 6) = 0;
            *(u8 *)((char *)timeDamageTriangles + ringHere * 320 + column * 20 + 5) = 0;
            *(u8 *)((char *)timeDamageTriangles + ringHere * 320 + column * 20 + 4) = 0;
        }
    }
}

/* WHAT IT DOES: Runs the attack: copies the screen, starts the disc, the lights and the clock,
 *      and shows the hit.
 * HOW: The stage goes dark by a quarter first. On frame 4 the screen is copied, the disc
 *      starts, and with it four rings of lights, each leaning an eighth of a turn more than the
 *      one before, the hands of the clock and the sound. On frame 39 the target shows its hit,
 *      the copy of the screen is given back and the task ends. The part behind if (0) would
 *      show the copied picture as a square that wanders over the screen; the compiler left it
 *      out. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00589CA8 ff7 RunTimeDamage */
void RunTimeDamage(void)
{
    int height;
    int theDepth;
    int top;
    int theLeft;
    int v;
    int textureU;
    int tint;
    int width;
    MovingEffectTask *childKept;
    int ring;
    EffectTask *taskNow;
    int unusedNow;

    taskNow = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (0) {
            theLeft = timeDamageTestCounter % 512;
            timeDamageTestCounter++;
            top = 0;
            width = 256;
            height = 256;
            textureU = 0;
            v = 0;
            theDepth = 0;
            tint = -1;
            if (GetEffectTexture(timeDamageScreenCopy)) {
                AddFlatTexturedRect(theLeft, top, width, height, textureU, v, theDepth, 0x3f800000, tint, 0, GetEffectTexture(timeDamageScreenCopy));
            }
        }
        if (!taskNow->frame) {
            FadeStageBrightness(0x400, 4);
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
        }
        if (taskNow->frame == 4) {
            CopyTimeDamageScreen(timeDamageCentreX, timeDamageCentreY);
            childKept = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunTimeDamageDisc)];
            *(Block8 *)((char *)childKept + 4) = *(Block8 *)((char *)taskNow + 4);
            for (ring = 0; ring < 4; ring++) {
                childKept = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTimeDamageLightRing)];
                childKept->state = 0;
                childKept->stepY = 0;
                childKept->stepX = 0;
                childKept->stepZ = ring * 0x800 / 4;
                *(Block8 *)((char *)childKept + 4) = *(Block8 *)((char *)taskNow + 4);
            }
            childKept = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTimeDamageClockHands)];
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)taskNow + 4)), 385);
        }
        if (taskNow->frame == 39) {
            ShowTargetHit(taskNow->state);
            taskNow->state = 0xffff;
            if (timeDamageScreenCopy >= 0) {
                ReleaseEffectTexture(timeDamageScreenCopy);
                timeDamageScreenCopy = -1;
            }
        }
        taskNow->frame++;
    }
}

/* WHAT IT DOES: Moves the disc of the copied screen: it bulges, then ripples, then lies still
 *      again.
 * HOW: The bulge rises to 1500 in 10 frames, stays for 5 and goes back in 5. In these last 5
 *      frames the ripples grow to an eighth, stay for 15 frames and fade in 10. The ripples run
 *      outward because their phase goes back by 512 a frame. Nothing moves while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00589F1E ff7 RunTimeDamageDisc */
void RunTimeDamageDisc(void)
{
    int notUsed[2];
    int wavePhase;
    int myStrength;
    EffectTask *disc;
    int time;
    int theBulge;

    disc = &effectTasks[currentEffectTask];
    time = disc->frame;
    if (time < 10) {
        theBulge = time * 0x5dc / 10;
        wavePhase = 0;
        myStrength = 0;
    } else {
        time -= 10;
        if (time < 5) {
            theBulge = 0x5dc;
            wavePhase = 0;
            myStrength = 0;
        } else {
            time -= 5;
            if (time < 5) {
                theBulge = time * -0x5dc / 5 + 0x5dc;
                wavePhase = -disc->frame * 512;
                myStrength = time * 512 / 5;
            } else {
                time -= 5;
                if (time < 15) {
                    theBulge = 0;
                    wavePhase = -disc->frame * 512;
                    myStrength = 512;
                } else {
                    time -= 15;
                    if (time < 10) {
                        theBulge = 0;
                        wavePhase = -disc->frame * 512;
                        myStrength = time * -512 / 10 + 512;
                    } else {
                        disc->state = 0xffff;
                        return;
                    }
                }
            }
        }
    }
    ShapeTimeDamageDisc(theBulge, wavePhase, myStrength);
    DrawTimeDamageDisc(timeDamageCentreX, timeDamageCentreY);
    if (!battlePaused) {
        disc->frame++;
    }
}

/* WHAT IT DOES: Draws the disc with the copy of the screen on it.
 * HOW: Puts the present points of each quad, moved to the middle of the disc, into its packet
 *      and draws it with the copied picture as texture. All quads share one fixed depth, 0.95.
 * Entry: the middle of the disc on the screen.
 * Exit: nothing. */
/* @implements 0x0058A0A6 ff7 DrawTimeDamageDisc */
void DrawTimeDamageDisc(int centreX, int centreY)
{
    int spoke;
    int ring;

    for (ring = 0; ring < 16; ring++) {
        for (spoke = 0; spoke < 16; spoke++) {
            *(s16 *)((char *)timeDamageQuads + ring * 1536 + spoke * 96 + timeDamagePacketBuffer * 40 + 24) = *(s16 *)*(int *)((char *)timeDamageQuads + ring * 1536 + spoke * 96) + centreX;
            *(s16 *)((char *)timeDamageQuads + ring * 1536 + spoke * 96 + timeDamagePacketBuffer * 40 + 26) = *(s16 *)((char *)*(int *)((char *)timeDamageQuads + ring * 1536 + spoke * 96) + 2) + centreY;
            *(s16 *)((char *)timeDamageQuads + ring * 1536 + spoke * 96 + timeDamagePacketBuffer * 40 + 32) = *(s16 *)*(int *)((char *)timeDamageQuads + ring * 1536 + spoke * 96 + 4) + centreX;
            *(s16 *)((char *)timeDamageQuads + ring * 1536 + spoke * 96 + timeDamagePacketBuffer * 40 + 34) = *(s16 *)((char *)*(int *)((char *)timeDamageQuads + ring * 1536 + spoke * 96 + 4) + 2) + centreY;
            *(s16 *)((char *)timeDamageQuads + ring * 1536 + spoke * 96 + timeDamagePacketBuffer * 40 + 40) = *(s16 *)*(int *)((char *)timeDamageQuads + ring * 1536 + spoke * 96 + 8) + centreX;
            *(s16 *)((char *)timeDamageQuads + ring * 1536 + spoke * 96 + timeDamagePacketBuffer * 40 + 42) = *(s16 *)((char *)*(int *)((char *)timeDamageQuads + ring * 1536 + spoke * 96 + 8) + 2) + centreY;
            *(s16 *)((char *)timeDamageQuads + ring * 1536 + spoke * 96 + timeDamagePacketBuffer * 40 + 48) = *(s16 *)*(int *)((char *)timeDamageQuads + ring * 1536 + spoke * 96 + 12) + centreX;
            *(s16 *)((char *)timeDamageQuads + ring * 1536 + spoke * 96 + timeDamagePacketBuffer * 40 + 50) = *(s16 *)((char *)*(int *)((char *)timeDamageQuads + ring * 1536 + spoke * 96 + 12) + 2) + centreY;
            ((int (*)(int, int))SetPrimitiveDepth)(0x3f733333, *(int *)&timeDamageInverseW);
            SetPrimitiveSprite(11, 4, (int)GetEffectTexture(timeDamageScreenCopy));
            SetPrimitiveSprite(11, 1, (int)GetEffectTexture(timeDamageScreenCopy));
            DrawPsxPrimitive((PsxPacket *)((int)&timeDamageQuads[0].firstCorner + ring * 0x600 + spoke * 96 + timeDamagePacketBuffer * 40 + 16));
        }
    }
}

/* WHAT IT DOES: Works out where the points of the disc are on the screen.
 * HOW: Each point is placed on its circle and lifted by its share of the bulge, then projected
 *      with a matrix that stands four times the screen distance away and is four times as
 *      large. When there are ripples, its distance from the middle is changed by a sine wave
 *      that runs over the distance. The outermost circle keeps its place, as only the 16 inner
 *      ones are worked out.
 * Entry: the height of the bulge, the phase of the ripples and their strength.
 * Exit: the points of the disc are set. */
/* @implements 0x0058A36D ff7 ShapeTimeDamageDisc */
void ShapeTimeDamageDisc(int bulge, int phase, int strength)
{
    int stretch;
    int myRadius;
    int unusedHeld;
    int middleYValue;
    int myFromMiddle;
    int afterCorners;
    int spoke;
    int middleX;
    int i;
    EffectScratchVector *vertex;
    int spare;
    int projectionFlags;
    ScratchCorners *corners;
    int depthCue;

    vertex = (EffectScratchVector *)GetScratchpad(0);
    corners = (ScratchCorners *)((int)vertex + 8);
    afterCorners = (int)corners + 4;
    timeDamageDiscDistance = PsxReadGeomScreen() * 4;
    PsxReadGeomOffset(&middleX, &middleYValue);
    middleX = timeDamageScreenCentreX;
    middleYValue = timeDamageScreenCentreY;
    PsxSetRotMatrix((PsxTurnMatrix *)timeDamageDiscMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)timeDamageDiscMatrix);
    for (i = 0; i < 16; i++) {
        myRadius = timeDamageDiscRadius * i / 16;
        for (spoke = 0; spoke < 16; spoke++) {
            vertex->x = myRadius * PsxSin((spoke << 12) / 16) >> 12;
            vertex->y = myRadius * PsxCos((spoke << 12) / 16) >> 12;
            vertex->z = bulge * *(int *)((char *)timeDamageBulgeShares + i * 64 + spoke * 4) >> 12;
            PsxRotTransPersKeepDepth(vertex, corners, (EffectScratchWork *)&depthCue, &projectionFlags);
            if (strength) {
                corners->corner0X -= middleX;
                corners->corner0Y -= middleYValue;
                myFromMiddle = PsxSquareRoot0(corners->corner0X * corners->corner0X + corners->corner0Y * corners->corner0Y);
                stretch = (PsxSin(myFromMiddle * 100 + phase) * strength >> 12) + 0x1000;
                corners->corner0X = (corners->corner0X * stretch >> 12) + middleX;
                corners->corner0Y = (corners->corner0Y * stretch >> 12) + middleYValue;
            }
            *(s16 *)((char *)timeDamagePoints + i * 64 + spoke * 4) = corners->corner0X - middleX;
            *(s16 *)((char *)timeDamagePoints + i * 64 + spoke * 4 + 2) = corners->corner0Y - middleYValue;
        }
    }
}

/* WHAT IT DOES: Draws one ring of 16 balls of light that turns around the target.
 * HOW: The balls stand on a circle that waves up and down four times on its way round. Each is
 *      projected to the screen and drawn as a sprite of its own around the middle of the disc.
 *      For 10 frames the ring grows to a radius of 1000 and gets brighter; it stays for 25
 *      frames; then it grows to 5000 and fades in 10 frames. It turns about all three axes
 *      until frame 35. In the low screen modes with camera view 2 the middle of the picture is
 *      taken at half its place. The task ends at the end of the fading. Nothing moves while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0058A599 ff7 DrawTimeDamageLightRing */
void DrawTimeDamageLightRing(void)
{
    EffectScratchWork *workUsed;
    PsxMatrixNode *ballMatrixKept;
    PsxTurnMatrix *ringMatrix;
    int thisMiddleY;
    int middleX;
    int ball;
    int thisDepthCue;
    MovingEffectTask *ring;
    EffectScratchVector *thePoint;
    int curRadius;
    int time;
    ScratchCorners *corners;
    int flags;

    ring = (MovingEffectTask *)&effectTasks[currentEffectTask];
    timeDamageLightAnimation = GetSecondOfSet(1, timeDamageSet);
    timeDamageLightTexture = GetSpriteOfSet(1, timeDamageSet);
    workUsed = (EffectScratchWork *)GetScratchpad(0);
    thePoint = (EffectScratchVector *)((int)workUsed + 8);
    ringMatrix = (PsxTurnMatrix *)((int)thePoint + 8);
    corners = (ScratchCorners *)((int)ringMatrix + 30);
    ballMatrixKept = (PsxMatrixNode *)((int)corners + 4);
    time = ring->frame;
    if (time < 10) {
        timeDamageLightBlue = time * 128 / 10;
        timeDamageLightGreen = timeDamageLightBlue;
        timeDamageLightRed = timeDamageLightGreen;
        curRadius = time * 1000 / 10;
    } else {
        time -= 10;
        if (time < 25) {
            timeDamageLightBlue = 128;
            timeDamageLightGreen = timeDamageLightBlue;
            timeDamageLightRed = timeDamageLightGreen;
            curRadius = 1000;
        } else {
            time -= 25;
            if (time < 10) {
                timeDamageLightBlue = time * -128 / 10 + 128;
                timeDamageLightGreen = timeDamageLightBlue;
                timeDamageLightRed = timeDamageLightGreen;
                curRadius = time * 0xfa0 / 10 + 1000;
            } else {
                ring->state = 0xffff;
                return;
            }
        }
    }
    PsxReadGeomOffset(&middleX, &thisMiddleY);
    if (timeDamageLowResolution && cameraViewNumber == 2) {
        middleX = timeDamageHalfScreenCentreX >> 1;
    } else {
        middleX = timeDamageHalfScreenCentreX;
    }
    thisMiddleY = timeDamageHalfScreenCentreY;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)ring + 12), (PsxMatrix *)ringMatrix);
    ringMatrix->transX = 0;
    ringMatrix->transY = 0;
    ringMatrix->transZ = PsxReadGeomScreen() * 5;
    for (ball = 0; ball < 16; ball++) {
        PsxSetRotMatrix(ringMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)ringMatrix);
        thePoint->x = PsxSin((ball << 12) / 16) * curRadius >> 12;
        thePoint->y = PsxSin((ball << 14) / 16) * curRadius >> 15;
        thePoint->z = PsxCos((ball << 12) / 16) * curRadius >> 12;
        PsxRotTransPersKeepDepth(thePoint, corners, (EffectScratchWork *)&thisDepthCue, &flags);
        ballMatrixKept->transX = corners->corner0X - timeDamageScreenCentreX + (timeDamageCentreX / 2 - middleX) * 5;
        ballMatrixKept->transY = corners->corner0Y - timeDamageScreenCentreY + (timeDamageCentreY / 2 - thisMiddleY) * 5;
        ballMatrixKept->transZ = ringMatrix->transZ;
        PsxSetRotMatrix((PsxTurnMatrix *)timeDamageLightMatrix);
        PsxSetTransMatrix(ballMatrixKept);
        timeDamagePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&timeDamageLightAnimation, battleOrderingTable + 0x4088, 0, timeDamagePacketPointer);
    }
    if (!battlePaused) {
        if (ring->frame < 35) {
            ring->stepX += 16;
            ring->stepY += 192;
            ring->stepZ += 64;
        }
        ring->frame++;
    }
}

/* WHAT IT DOES: Draws the two hands of the clock over the target.
 * HOW: One sprite is drawn twice: the long hand turns by 256 a frame, the hour hand twelve
 *      times slower and a little smaller in height. They get brighter for 10 frames, are solid
 *      for 25 and fade for 10. In the low screen modes with camera view 2 the middle of the
 *      picture is taken at half its place. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0058A932 ff7 DrawTimeDamageClockHands */
void DrawTimeDamageClockHands(void)
{
    PsxTurnMatrix *matrix;
    int middleY;
    int theMiddleX;
    EffectScratchVector *curAngles;
    EffectTask *clock;
    int time;

    clock = &effectTasks[currentEffectTask];
    timeDamageHandAnimation = GetSecondOfSet(0, timeDamageSet);
    timeDamageHandTexture = GetSpriteOfSet(0, timeDamageSet);
    matrix = (PsxTurnMatrix *)GetScratchpad(0);
    curAngles = (EffectScratchVector *)((int)matrix + 30);
    time = clock->frame;
    if (time < 10) {
        timeDamageHandBlue = time * 128 / 10;
        timeDamageHandGreen = timeDamageHandBlue;
        timeDamageHandRed = timeDamageHandGreen;
        timeDamageHandCode = 46;
    } else {
        time -= 10;
        if (time < 25) {
            *(int *)&timeDamageHandRed = 0x2c808080;
        } else {
            time -= 25;
            if (time < 10) {
                timeDamageHandBlue = time * -128 / 10 + 128;
                timeDamageHandGreen = timeDamageHandBlue;
                timeDamageHandRed = timeDamageHandGreen;
                timeDamageHandCode = 46;
            } else {
                clock->state = 0xffff;
                return;
            }
        }
    }
    PsxReadGeomOffset(&theMiddleX, &middleY);
    if (timeDamageLowResolution && cameraViewNumber == 2) {
        theMiddleX = timeDamageHalfScreenCentreX >> 1;
    } else {
        theMiddleX = timeDamageHalfScreenCentreX;
    }
    middleY = timeDamageHalfScreenCentreY;
    curAngles->x = 0;
    curAngles->y = 0;
    curAngles->z = clock->frame * 256;
    PsxRotMatrixYXZ(curAngles, (PsxMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)timeDamageLongHandScale);
    matrix->transX = (timeDamageCentreX / 2 - theMiddleX) * 2;
    matrix->transY = (timeDamageCentreY / 2 - middleY) * 2;
    matrix->transZ = PsxReadGeomScreen() * 2;
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    timeDamagePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&timeDamageHandAnimation, battleOrderingTable + 0x4084, 0, timeDamagePacketPointer);
    curAngles->z = curAngles->z / 12;
    PsxRotMatrixYXZ(curAngles, (PsxMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)timeDamageHourHandScale);
    PsxSetRotMatrix(matrix);
    timeDamagePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&timeDamageHandAnimation, battleOrderingTable + 0x4084, 0, timeDamagePacketPointer);
    if (!battlePaused) {
        clock->frame++;
    }
}

/* WHAT IT DOES: Keeps the middle of the disc on the target and ends the effect.
 * HOW: Projects the place of the target every frame. When no other effect task is left, it
 *      gives the stage its light back and ends.
 * Entry: none; reads the running effect task.
 * Exit: the middle of the disc on the screen is set. */
/* @implements 0x0058ABC9 ff7 FollowTimeDamageTarget */
void FollowTimeDamageTarget(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    ProjectTimeDamageCentre((EffectScratchVector *)((int)task + 4), (ScratchCorners *)&timeDamageCentreX);
    task->frame ^= 1;
    if (effectTaskCount <= 1) {
        FadeStageBrightness(0, 4);
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Gives the place of a point on the screen, held so that the whole disc stays
 *      inside the battle picture.
 * HOW: Projects the point with the camera and notes its depth, then keeps both coordinates half
 *      a disc away from the edges.
 * Entry: the point and where the place is to go.
 * Exit: the place on the screen and the two values of the depth are set. */
/* @implements 0x0058AC29 ff7 ProjectTimeDamageCentre */
void ProjectTimeDamageCentre(EffectScratchVector *point, ScratchCorners *screenPlace)
{
    int projectionFlags;
    int depthCue;

    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTransPersKeepDepth(point, screenPlace, (EffectScratchWork *)&depthCue, &projectionFlags);
    timeDamageInverseW = PsxGetLastInverseW();
    timeDamageDepth = PsxGetLastDepth();
    if (screenPlace->corner0X < *(int *)&battleViewX + timeDamageDiscHalf) {
        screenPlace->corner0X = *(int *)&battleViewX + timeDamageDiscHalf;
    } else if (screenPlace->corner0X > battleViewRight - timeDamageDiscHalf) {
        screenPlace->corner0X = battleViewRight - timeDamageDiscHalf;
    }
    if (screenPlace->corner0Y < *(int *)&battleViewY + timeDamageDiscHalf) {
        screenPlace->corner0Y = *(int *)&battleViewY + timeDamageDiscHalf;
    } else if (screenPlace->corner0Y > battleViewBottom - timeDamageDiscHalf) {
        screenPlace->corner0Y = battleViewBottom - timeDamageDiscHalf;
    }
}
