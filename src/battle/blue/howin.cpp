#include "game.h"

/* WHAT IT DOES: Loads the drawings of the enemy skill White Wind, unless they are loaded
 *      already.
 * HOW: Does nothing while the battle has no resources. Fills in a request with the folder
 *      BLUE/HOWIN and asks for one drawing; whiteWindDrawings remembers the set.
 * Entry: nothing.
 * Exit: nothing; whiteWindDrawings holds the set. */
/* @implements 0x005A0D30 ff7 LoadWhiteWindDrawings */
void LoadWhiteWindDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int pool;
    int requestWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !whiteWindDrawings) {
        fileCount = 1;
        theFileList = whiteWindFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("BLUE/HOWIN", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&whiteWindDrawings, (void *)pool);
    }
}

/* WHAT IT DOES: Starts the effect of the enemy skill White Wind.
 * HOW: Loads the drawings. Six pictures a frame are to start with one target, three with
 *      several. The wind comes from the actor that uses the skill when it is a target, or else
 *      from the middle one of the targets.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing; the running task is started. */
/* @implements 0x005A0DC0 ff7 StartWhiteWindEffect */
void StartWhiteWindEffect(int targets, int attacker)
{
    int oneCentreActor;
    int remaining;
    EffectTask *wind;
    int slot;

    LoadWhiteWindDrawings();
    remaining = CountTargets(targets);
    whiteWindPictureCount = remaining - 1 ? 3 : 6;
    whiteWindTargets = targets;
    if (targets & 1 << attacker) {
        oneCentreActor = attacker;
    } else {
        remaining = (remaining - 1) / 2;
        for (slot = 0; slot < 10; slot++) {
            if (targets & 1 << slot) {
                if (!remaining) {
                    oneCentreActor = slot;
                    break;
                }
                remaining--;
            }
        }
    }
    wind = &effectTasks[StartEffectTask((int)RunWhiteWind)];
    wind->x = oneCentreActor;
    GetActorBonePosition(oneCentreActor, battleActorStates[oneCentreActor].centerPart, (PointWork *)((int)wind + 8));
    wind->valueA = 0;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 129);
}

/* WHAT IT DOES: Runs White Wind: sends out the pictures for ten frames and then shows the hits.
 * HOW: The pictures of a frame leave the middle at equal angles, beginning at a random one,
 *      with a random size, speed and sideways turn. Frame 10 shows the hits and ends the task.
 * Entry: the running task.
 * Exit: nothing. */
/* @implements 0x005A0ED9 ff7 RunWhiteWind */
void RunWhiteWind(void)
{
    ShownEffectTask *pictureUsed;
    EffectScratchWork *scratchMemory;
    int i;
    int notUsed;
    EffectTask *effect;

    effect = &effectTasks[currentEffectTask];
    scratchMemory = (EffectScratchWork *)GetScratchpad(0);
    if (battlePaused) {
    } else {
        if (effect->frame < 10) {
            whiteWindAngleY = rand() & 0xfff;
            for (i = 0; i < whiteWindPictureCount; i++) {
                pictureUsed = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawWhiteWindPicture)];
                *(Block8 *)((char *)pictureUsed + 8) = *(Block8 *)((char *)effect + 8);
                pictureUsed->stepD = rand() % 0xc00 + 0x400;
                *(Block8 *)((char *)pictureUsed + 16) = *(Block8 *)whiteWindAngles;
                pictureUsed->valueD = (rand() % 600 + 200) * 16;
                pictureUsed->valueE = rand() % 100 - 50;
                whiteWindAngleY += 0x1000 / whiteWindPictureCount;
            }
        } else {
            for (i = 0; i < 10; i++) {
                if (whiteWindTargets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
            effect->state = 0xffff;
        }
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws one picture of White Wind and moves it along its curve.
 * HOW: The picture has its full brightness for 13 frames and fades in the next four. Its speed
 *      is turned by its angles and added to its place; it loses an eighth of the speed each
 *      frame, turns sideways, and leans over to a quarter turn.
 * Entry: the running task.
 * Exit: nothing; the packets are added behind whiteWindPacket. */
/* @implements 0x005A105D ff7 DrawWhiteWindPicture */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void DrawWhiteWindPicture(void)
{
    PsxMatrix *matrix;
    PointWork *move;
    MovingEffectTask *effect;
    s16 pictureCorner[2];
    u8 textureRect[4];
    u8 ownColour[4];
    s16 pageAndPalette[2];
    DrawingList *texturePointer;
    int theAge;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    pictureCorner[0] = 0xffc0;
    pictureCorner[1] = 0xffc0;
    textureRect[0] = 0;
    textureRect[1] = 0;
    textureRect[2] = 127;
    textureRect[3] = 127;
    ownColour[0] = 128;
    ownColour[1] = 128;
    ownColour[2] = 128;
    ownColour[3] = 46;
    pageAndPalette[0] = 172;
    pageAndPalette[1] = 0x3ff0;
    memset((void *)&texturePointer, 0, 4);
    texturePointer = GetSpriteOfSet(0, whiteWindDrawings);
    move = (PointWork *)GetScratchpad(0);
    matrix = (PsxMatrix *)((int)move + 8);
    theAge = effect->frame;
    if (theAge < 13) {
        ownColour[2] = 128;
        ownColour[1] = ownColour[2];
        ownColour[0] = ownColour[1];
    } else {
        theAge -= 13;
        if (theAge < 4) {
            ownColour[2] = theAge * -128 / 4 + 128;
            ownColour[1] = ownColour[2];
            ownColour[0] = ownColour[1];
        } else {
            effect->state = 0xffff;
            return;
        }
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)effect + 8), effect->stepD, 0);
    whiteWindPacket = DrawEffectSprite((SpriteRectRequest *)pictureCorner, battleOrderingTable + 112, 12, whiteWindPacket);
    if (!battlePaused) {
        effect->frame++;
        move->x = effect->valueD;
        move->y = 0;
        move->z = 0;
        PsxRotMatrixYXZ((EffectScratchVector *)((int)effect + 16), matrix);
        PsxApplyMatrixSV(matrix, (EffectScratchVector *)move, move);
        effect->z += move->x >> 4;
        effect->valueA += move->y >> 4;
        effect->stepX += move->z >> 4;
        effect->valueD -= effect->valueD * 512 >> 12;
        effect->valueC += (-0x400 - effect->valueC) * 512 >> 12;
        effect->stepZ += effect->target;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
