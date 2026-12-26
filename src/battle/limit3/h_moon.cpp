#include "game.h"

/* WHAT IT DOES: Loads the pictures of Howling Moon, one of the limit breaks of Red XIII.
 * HOW: Does nothing before the battle has its resources or when the set is there already. It
 *      asks for 4 entries from the folder `limit3/h_moon` of the battle data, with keep kind 0.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the effect is set. */
/* @implements 0x004CB090 ff7 LoadHowlingMoonDrawings */
void LoadHowlingMoonDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int loader;
    int optionWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !howlingMoonDrawings) {
        fileCount = 4;
        theFileList = howlingMoonFiles;
        loader = battleResources->drawingPool;
        options = (TextureSetOptions *)optionWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("limit3/h_moon", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&howlingMoonDrawings, (void *)loader);
    }
}

/* WHAT IT DOES: Starts Howling Moon; it stands in the table of limit break effects.
 * HOW: Loads the drawings and the sound of the howl and starts the effect.
 * Entry: the targets, one bit each; the attacker.
 * Exit: 0 always. */
/* @implements 0x004CB120 ff7 StartHowlingMoonAction */
int StartHowlingMoonAction(int targets, int attacker)
{
    LoadHowlingMoonDrawings();
    LoadSoundEffect(426, 0);
    StartHowlingMoon(targets, attacker);
    return 0;
}

/* WHAT IT DOES: Starts the effect of Howling Moon.
 * HOW: Starts the task that swaps the packet buffers and the one that sets the effect up, and
 *      notes the targets and the attacker.
 * Entry: the targets, one bit each; the attacker.
 * Exit: nothing; the tasks run. */
/* @implements 0x004CB14B ff7 StartHowlingMoon */
void StartHowlingMoon(int targets, int attacker)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    effectPacketPointer = (PsxTexturedPacket *)GetPrimitiveBuffer();
    StartEffectTask((int)SetUpHowlingMoonTask);
    howlingMoonTargets = targets;
    howlingMoonAttacker = attacker;
}

/* WHAT IT DOES: Starts the directing task of Howling Moon and its two sounds.
 * HOW: Runs once. The task is put at the middle of the attacker with a distance that follows
 *      from his radius, 1900 at most.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the directing task runs and this one ends. */
/* @implements 0x004CB196 ff7 SetUpHowlingMoonTask */
void SetUpHowlingMoonTask(void)
{
    ShownEffectTask *task;
    int distance;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DirectHowlingMoonTask)];
    GetActorBonePosition(howlingMoonAttacker, battleActorStates[howlingMoonAttacker].centerPart, (PointWork *)((int)task + 4));
    distance = battleActorStates[howlingMoonAttacker].bodyRadius + 384;
    if (distance > 0x76c) {
        distance = 0x76c;
    }
    task->valueC = distance;
    task->valueE = 0;
    PlayEffectSound(40, GetSoundPan((EffectScratchVector *)((int)task + 4)), 296);
    PlayEffectSound(41, GetSoundPan((EffectScratchVector *)((int)task + 4)), 426);
}

/* WHAT IT DOES: Directs Howling Moon: the red night, the moon behind the attacker, the dust
 *      round him and the hit.
 * HOW: In every frame it works out the direction to the camera, and a turn that lets the moon
 *      face it, in two steps: about the upright axis and then up or down. The stage goes red in
 *      eight frames, the moon starts at frame 2, 2400 above the attacker's feet. The frames 58
 *      to 60 start sixteen puffs of dust each. The hit is told at frame 65 and the task ends at
 *      frame 70.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004CB27D ff7 DirectHowlingMoonTask */
void DirectHowlingMoonTask(void)
{
    int matrix[8];
    ShownEffectTask *task;
    MovingEffectTask *part;
    int baseSize;
    int levelX;
    int myLevelY;
    int levelZ;
    int unused;
    int distance;
    int directionHere;
    int row;
    int thisTurnAxis[4];
    int curViewX;
    int eyeYKept;
    int eyeZWord;
    int unusedNow;
    int turn;
    s16 darkness;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    levelX = cameraEyeX - task->x;
    myLevelY = 0;
    levelZ = cameraEyeZ - task->z;
    PsxVectorNormal((EffectScratchWork *)&levelX, (EffectScratchWork *)&howlingMoonEyeX);
    turn = AngleBetweenVectors((ScaleWork *)howlingMoonAxis, (ScaleWork *)&howlingMoonEyeX, (EffectScratchWork *)thisTurnAxis);
    BuildAxisAngleMatrix(turn, (PsxMatrix *)howlingMoonFaceMatrix, (EffectScratchWork *)thisTurnAxis);
    curViewX = cameraEyeX - task->x;
    eyeYKept = cameraEyeY - task->y;
    eyeZWord = cameraEyeZ - task->z;
    PsxVectorNormal((EffectScratchWork *)&curViewX, (EffectScratchWork *)&curViewX);
    turn = AngleBetweenVectors((ScaleWork *)&howlingMoonEyeX, (ScaleWork *)&curViewX, (EffectScratchWork *)thisTurnAxis);
    BuildAxisAngleMatrix(turn, (PsxMatrix *)matrix, (EffectScratchWork *)thisTurnAxis);
    PsxMulMatrix2((PsxMatrix *)matrix, (PsxMatrixNode *)howlingMoonFaceMatrix);
    if (battlePaused) {
    } else {
        if (task->frame == 2) {
            task->valueE = 1;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHowlingMoonTask)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)battleActorStates + howlingMoonAttacker * 6892 + 358);
            part->y += 0xf6a0;
            part->valueC = task->valueC;
            part->stepC = 0xc80;
        }
        if (task->frame >= 58 && task->frame <= 60) {
            baseSize = 0xc80;
            for (row = 0; row < 16; row++) {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHowlingMoonDustTask)];
                *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)battleActorStates + howlingMoonAttacker * 6892 + 358);
                directionHere = rand() % 0x1000;
                distance = rand() % 80 + 200;
                part->x += PsxSin(directionHere) * distance >> 12;
                part->z += PsxCos(directionHere) * distance >> 12;
                distance = rand() % 50 + 80;
                part->stepX = PsxSin(directionHere) * distance >> 12;
                part->stepZ = PsxCos(directionHere) * distance >> 12;
                distance = rand() % 0x600 + 0xa00;
                part->valueC = baseSize * distance >> 12;
            }
        }
        if (task->frame < 8) {
            stageColourRed = 64;
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            darkness = task->frame * 256;
        } else if (task->frame >= 62) {
            darkness = 0x800 - (task->frame - 62) * 256;
        } else {
            darkness = 0x800;
        }
        if (task->frame == 65) {
            for (row = 0; row < 10; row++) {
                if (howlingMoonTargets & 1 << row) {
                    ShowTargetHit(row);
                }
            }
        }
        if (task->frame >= 70) {
            darkness = 0;
            stageColourRed = darkness;
            task->state = 0xffff;
            PlayEffectSound(40, GetSoundPan((EffectScratchVector *)((int)task + 4)), 0);
            UnloadSoundEffect(426, 15);
        }
        stageFadeLevel = darkness;
        task->frame++;
    }
}

/* WHAT IT DOES: Draws a puff of dust that goes off from the attacker.
 * HOW: It slows down by an eighth each frame and gets darker from frame 9 on. It runs for
 *      sixteen frames.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004CB68D ff7 DrawHowlingMoonDustTask */
void DrawHowlingMoonDustTask(void)
{
    MovingEffectTask *task;
    u8 brightness;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    howlingMoonDustFrame = task->frame;
    if (task->frame >= 9) {
        brightness = 96 - (task->frame - 9) * 16;
    } else {
        brightness = 96;
    }
    howlingMoonDustBlue = brightness;
    howlingMoonDustGreen = howlingMoonDustBlue;
    howlingMoonDustRed = howlingMoonDustGreen;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueC, -(task->valueC >> 3));
    howlingMoonDustAnimation = GetSecondOfSet(3, howlingMoonDrawings);
    howlingMoonDustTexture = GetSpriteOfSet(3, howlingMoonDrawings);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&howlingMoonDustAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 15) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->z += task->stepZ;
        task->stepX -= task->stepX >> 3;
        task->stepZ -= task->stepZ >> 3;
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the moon behind the attacker, which ripples as it appears and as it goes.
 * HOW: The moon stands away from the camera behind the attacker and faces the camera. In the
 *      first twelve frames the ripples die down, from frame 49 on they come again; meanwhile it
 *      is drawn see-through. Its brightness rises in eight frames and falls from frame 57.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004CB807 ff7 DrawHowlingMoonTask */
void DrawHowlingMoonTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int moveZ[2];
    ShownEffectTask *effect;
    int unused[2];
    HowlingMoonWork *work;
    s16 myTurns[2];
    s16 turnAboutZ;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    effect = (ShownEffectTask *)&effectTasks[currentEffectTask];
    myTurns[0] = 0;
    myTurns[1] = 0;
    turnAboutZ = 0;
    PsxRotMatrix((EffectScratchVector *)myTurns, (PsxTurnMatrix *)turnMatrix);
    PsxMulMatrix2((PsxMatrix *)howlingMoonFaceMatrix, (PsxMatrixNode *)turnMatrix);
    *(int *)((char *)shiftXY + 2) = effect->x - (effect->valueC * howlingMoonEyeX >> 12);
    *(int *)((char *)shiftXY + 6) = effect->y - (effect->valueC * howlingMoonEyeY >> 12);
    *(int *)((char *)moveZ + 2) = effect->z - (effect->valueC * howlingMoonEyeZ >> 12);
    scaleZ = effect->stepC;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    UpdateGteMatrices();
    work = (HowlingMoonWork *)GetScratchpad(0);
    work->rippleStep = 32;
    work->rippleStart = effect->frame * 128;
    if (effect->frame <= 12) {
        work->rippleWidth = PsxCos(effect->frame * 85);
        work->rippleWidth = work->rippleWidth * 0x800 >> 12;
        work->seeThrough = 1;
    } else if (effect->frame >= 49) {
        work->rippleWidth = PsxSin((effect->frame - 49) * 64);
        work->rippleWidth = work->rippleWidth * 0x800 >> 12;
        work->seeThrough = 1;
    } else {
        work->rippleWidth = 0;
        work->seeThrough = 0;
    }
    if (effect->frame < 8) {
        work->brightness = effect->frame * 12;
    } else if (effect->frame >= 57) {
        work->brightness = 96 - (effect->frame - 57) * 12;
    } else {
        work->brightness = 96;
    }
    DrawHowlingMoonStrips(work);
    if (effect->frame >= 65) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws the moon's picture in 255 strips that can be shifted sideways one by one.
 * HOW: Each strip is one row of the picture and 8 high. The shift follows a sine that moves on
 *      with each strip; without a width it is 0. A see-through moon uses another texture than a
 *      solid one.
 * Entry: the work area with the width, the step and the start of the ripple, the brightness and
 *        whether it is see-through.
 * Exit: nothing; the packets are drawn. */
/* @implements 0x004CBA58 ff7 DrawHowlingMoonStrips */
void DrawHowlingMoonStrips(HowlingMoonWork *moonWork)
{
    int leftTexture;
    int curUnused;
    int packetSpace[10];
    int ripple;
    int wave;
    int angle;
    int row;
    int ownRightEdge;
    PsxShadedQuad *quad;
    int leftX;
    int rightUvKept;
    int oneGrey;

    oneGrey = moonWork->brightness << 16 | moonWork->brightness * 256 | moonWork->brightness;
    quad = (PsxShadedQuad *)packetSpace;
    moonWork->upperLeftX = 0xfc00;
    moonWork->upperLeftY = 0xfc00;
    moonWork->upperLeftZ = 0;
    moonWork->upperRightX = 0x400;
    moonWork->upperRightY = 0xfc00;
    moonWork->upperRightZ = 0;
    moonWork->lowerLeftX = 0xfc00;
    moonWork->lowerLeftY = 0xfc08;
    moonWork->lowerLeftZ = 0;
    moonWork->lowerRightX = 0x400;
    moonWork->lowerRightY = 0xfc08;
    moonWork->lowerRightZ = 0;
    angle = moonWork->rippleStart;
    leftX = moonWork->upperLeftX;
    ownRightEdge = moonWork->upperRightX;
    if (moonWork->rippleWidth) {
        wave = PsxSin(angle);
        angle += moonWork->rippleStep;
        ripple = moonWork->rippleWidth * wave >> 12;
    } else {
        ripple = 0;
    }
    moonWork->upperLeftX += ripple;
    moonWork->upperRightX += ripple;
    leftTexture = 0x78080000;
    rightUvKept = 0x2c00ff;
    for (row = 0; row < 255; row++) {
        if (moonWork->rippleWidth) {
            wave = PsxSin(angle);
            angle += moonWork->rippleStep;
            ripple = moonWork->rippleWidth * wave >> 12;
        } else {
            ripple = 0;
        }
        moonWork->lowerLeftX = leftX + ripple;
        moonWork->lowerRightX = ownRightEdge + ripple;
        moonWork->depth = (int)PsxRotAverage4((QuadCorners *)((int)moonWork + 16), (SmokeEffectTask *)((int)moonWork + 24), (TrailEdge *)((int)moonWork + 32), (SmokeEffectTask *)((int)moonWork + 40), (int)moonWork + 4, (int *)((int)moonWork + 12));
        moonWork->upperLeftX = moonWork->lowerLeftX;
        moonWork->upperRightX = moonWork->lowerRightX;
        moonWork->upperLeftY = moonWork->lowerLeftY;
        moonWork->upperRightY = moonWork->lowerRightY;
        moonWork->lowerLeftY += 8;
        moonWork->lowerRightY += 8;
        wave = row * 256;
        quad->colour1 = leftTexture + wave;
        quad->colour2 = rightUvKept + wave;
        quad->colour3 = leftTexture + wave + 256;
        quad->uv3 = rightUvKept + wave + 256;
        quad->colour0 = oneGrey;
        quad->tag = quad->tag & 0xffffff | 0x9000000;
        if (moonWork->seeThrough) {
            *(u8 *)((char *)quad + 7) = 46;
            SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(1, howlingMoonDrawings));
        } else {
            *(u8 *)((char *)quad + 7) = 44;
            SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(0, howlingMoonDrawings));
        }
        DrawPsxPrimitive((PsxPacket *)quad);
    }
    effectPacketPointer = (PsxTexturedPacket *)quad;
}
