#include "game.h"

/* Sets or clears the semi transparency bit of a primitive. The value is the code byte, read back. */
#define SET_SEMI_TRANS(p, on) ((on) ? ((p)->code = (p)->code | 2) : ((p)->code = (p)->code & ~2))

/* WHAT IT DOES: Loads the drawings of the enemy skill Death Force, unless they are loaded
 *      already.
 * HOW: Does nothing while the battle has no resources. Fills in a request with the folder
 *      blue/dethfo and asks for 2 drawings; deathForceDrawings remembers the set.
 * Entry: nothing.
 * Exit: nothing; deathForceDrawings holds the set. */
/* @implements 0x0056F220 ff7 LoadDeathForceDrawings */
void LoadDeathForceDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int pool;
    int requestWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !deathForceDrawings) {
        fileCount = 2;
        theFileList = deathForceFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("blue/dethfo", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&deathForceDrawings, (void *)pool);
    }
}

/* WHAT IT DOES: Starts the effect of the enemy skill Death Force.
 * HOW: Loads the drawings first, then starts the tasks.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x0056F2B0 ff7 StartDeathForceEffect */
void StartDeathForceEffect(int targets, int attacker)
{
    LoadDeathForceDrawings();
    BeginDeathForce(targets, attacker);
}

/* WHAT IT DOES: Starts the tasks of Death Force, takes its target and plays its sound.
 * HOW: The first task changes the packet buffer each frame. The first actor of the mask is the
 *      target.
 * Entry: the mask of the targets and the actor that uses the skill, which is not used.
 * Exit: nothing; deathForceTarget is set. */
/* @implements 0x0056F2CA ff7 BeginDeathForce */
void BeginDeathForce(int targets, int attacker)
{
    int count;
    int slot;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    slot = 0;
    for (count = 0; slot < 10; slot++) {
        if (targets & 1 << slot) {
            count++;
            if (count == 1) {
                deathForceTarget = slot;
            }
        }
    }
    StartEffectTask((int)SetUpDeathForce);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 361);
}

/* WHAT IT DOES: Sets up the task that runs Death Force at the target.
 * HOW: Ends itself at once. The size of the effect is the radius of the target and 384, at most
 *      1900.
 * Entry: deathForceTarget.
 * Exit: nothing; the running task is started. */
/* @implements 0x0056F366 ff7 SetUpDeathForce */
void SetUpDeathForce(void)
{
    ShownEffectTask *task;
    int size;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunDeathForce)];
    GetActorBonePosition(deathForceTarget, battleActorStates[deathForceTarget].centerPart, (PointWork *)((int)task + 4));
    size = battleActorStates[deathForceTarget].bodyRadius + 384;
    if (size > 0x76c) {
        size = 0x76c;
    }
    task->valueD = size;
}

/* WHAT IT DOES: Runs Death Force: the waving picture on the screen, the light at the target,
 *      the dark stage and the hit.
 * HOW: The wave of the picture dies down for 20 frames, rests, and swells again from frame 50.
 *      The picture gets bright over 16 frames and dark from frame 58. Frame 21 starts the
 *      light, frame 55 shows the hit. The stage is black from frame 12 to 62 and the effect
 *      ends at 70.
 * Entry: the running task.
 * Exit: nothing. */
/* @implements 0x0056F406 ff7 RunDeathForce */
void RunDeathForce(void)
{
    ShownEffectTask *task;
    MovingEffectTask *lightTask;
    int light;
    int myPhase;
    int lineStep;
    int theWaveHeight;
    s16 fadeLevel;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    lineStep = 32;
    myPhase = task->frame * 128;
    if (task->frame <= 20) {
        theWaveHeight = PsxCos(task->frame * 51);
        theWaveHeight = theWaveHeight * 128 >> 12;
    } else if (task->frame >= 50) {
        theWaveHeight = PsxSin((task->frame - 50) * 51);
        theWaveHeight = theWaveHeight * 256 >> 12;
    } else {
        theWaveHeight = 0;
    }
    if (task->frame < 16) {
        light = task->frame * 8;
    } else if (task->frame >= 58) {
        light = 128 - (task->frame - 58) * 10;
    } else {
        light = 128;
    }
    if (task->frame == 21) {
        lightTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDeathForceLight)];
        *(Block8 *)((char *)lightTask + 4) = *(Block8 *)((char *)task + 4);
        lightTask->stepX = 0;
        lightTask->stepY = 132;
        lightTask->stepZ = 0;
        lightTask->valueB = 48;
        lightTask->valueC = 0;
        lightTask->stepC = 0xffae;
        lightTask->valueD = (task->valueD << 12) / 800;
        lightTask->stepD = task->valueD;
    }
    DrawDeathForcePicture(theWaveHeight, lineStep, myPhase, light);
    if (task->frame < 12) {
        stageColourBlue = 0;
        stageColourGreen = stageColourBlue;
        stageColourRed = stageColourGreen;
        fadeLevel = task->frame * 256;
    } else if (task->frame >= 62) {
        fadeLevel = 0xc00 - (task->frame - 62) * 384;
    } else {
        fadeLevel = 0xc00;
    }
    if (task->frame >= 70) {
        fadeLevel = 0;
        task->state = 0xffff;
    }
    stageFadeLevel = fadeLevel;
    if (battlePaused) {
    } else {
        if (task->frame == 55) {
            ShowTargetHit(deathForceTarget);
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the tumbling light of Death Force and lets sparks fly from it.
 * HOW: The model turns about all three axes, fades in over 8 frames and out from frame 16, and
 *      ends at 24. For 20 frames it starts four sparks a frame at random places around the
 *      target.
 * Entry: the running task.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x0056F660 ff7 DrawDeathForceLight */
void DrawDeathForceLight(void)
{
    s16 turns[2];
    s16 angleZ;
    MovingEffectTask *task;
    ShownEffectTask *sparkTaskHeld;
    int spreadWidth;
    int theSpread;
    int baseSize;
    int number;
    int matrixNow[4];
    int placeXY[2];
    int placeZ[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    turns[0] = task->stepX;
    turns[1] = task->stepZ;
    angleZ = task->valueC;
    PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)matrixNow);
    *(int *)((char *)placeXY + 2) = task->x;
    *(int *)((char *)placeXY + 6) = task->y;
    *(int *)((char *)placeZ + 2) = task->z;
    scaleZ = task->valueD;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrixNow, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrixNow, (PsxMatrixNode *)matrixNow);
    PsxSetRotMatrix((PsxTurnMatrix *)matrixNow);
    PsxSetTransMatrix((PsxMatrixNode *)matrixNow);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(1, deathForceDrawings);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (task->frame < 8) {
        request->fade = 0x1000 - task->frame * 512;
    } else if (task->frame >= 16) {
        request->fade = (task->frame - 16) * 512;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 24) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (task->frame < 20) {
            baseSize = (task->stepD << 12) / 350;
            theSpread = task->stepD;
            spreadWidth = theSpread * 2;
            for (number = 0; number < 4; number++) {
                sparkTaskHeld = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawDeathForceSpark)];
                *(Block8 *)((char *)sparkTaskHeld + 4) = *(Block8 *)((char *)task + 4);
                sparkTaskHeld->x += rand() % spreadWidth - theSpread;
                sparkTaskHeld->y += rand() % spreadWidth - theSpread;
                sparkTaskHeld->z += rand() % spreadWidth - theSpread;
                sparkTaskHeld->valueD = rand() % 0x1000 + 0x800;
                sparkTaskHeld->valueD = sparkTaskHeld->valueD * baseSize >> 12;
            }
        }
        task->stepX += task->stepY;
        task->stepZ += task->valueB;
        task->valueC += task->stepC;
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one spark of Death Force.
 * HOW: Moves through the eight pictures of the spark that stand side by side in the shared
 *      effect texture, one a frame.
 * Entry: the running task, with the place and the size.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x0056F96D ff7 DrawDeathForceSpark */
void DrawDeathForceSpark(void)
{
    ShownEffectTask *task;

    deathForceSparkTexture = GetBattleTexture(1, battleResources);
    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    deathForceSparkColumn = task->frame * 32;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueD, -(task->valueD >> 4));
    effectPacketPointer = DrawEffectSprite((SpriteRectRequest *)deathForceSparkPicture, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 7) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws a picture of 166 lines as strips, each moved sideways by a wave.
 * HOW: For each line it takes the wave value for the running phase and scales it. The strip is
 *      written as a sprite, then as a textured quad at the place and size that the screen mode
 *      (battleResolutionMode) asks for. The quad is made semi transparent and drawn. The macro
 *      tests a constant at run time, and the comma keeps the compiler from working it out.
 * Entry: the height of the wave (0 is none), the phase step for a line, the first phase, the
 *        brightness.
 * Exit: nothing. */
/* @implements 0x0056FA28 ff7 DrawDeathForcePicture */
void DrawDeathForcePicture(int waveHeight, int phaseStep, int firstPhase, int brightness)
{
    int quadWords[10];
    int stripSpace[5];
    int sideShift;
    int curStripTexture;
    PsxTexturedQuadBytes *ownQuad;
    int waveValue;
    int stripSize;
    s16 lineTop;
    int myPhase;
    int thisLine;
    int unused;
    s16 leftEdgeUsed;
    int oneColour;
    DeathForceStrip *sprite;

    sprite = (DeathForceStrip *)stripSpace;
    ownQuad = (PsxTexturedQuadBytes *)quadWords;
    SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(0, deathForceDrawings));
    myPhase = firstPhase;
    oneColour = (brightness << 16) + brightness * 256 + brightness;
    leftEdgeUsed = 77;
    lineTop = 0;
    curStripTexture = 0x3ff00000;
    stripSize = 0x200a6;
    for (thisLine = 0; thisLine < 166; thisLine++) {
        if (waveHeight) {
            waveValue = DeathForceSine(myPhase);
            myPhase += phaseStep;
            sideShift = waveHeight * waveValue >> 12;
        } else {
            sideShift = 0;
        }
        sprite->colour = oneColour;
        sprite->x = leftEdgeUsed + sideShift;
        sprite->y = lineTop;
        lineTop++;
        *(int *)((char *)sprite + 12) = curStripTexture;
        *(int *)((char *)sprite + 16) = stripSize;
        curStripTexture += 256;
        sprite->tag = sprite->tag & 0xffffff | 0x4000000;
        *(u8 *)((char *)sprite + 7) = 102;
        switch (battleResolutionMode) {
        case 0:
            ownQuad->x0 = sprite->x;
            ownQuad->y0 = sprite->y;
            ownQuad->x2 = sprite->x;
            ownQuad->y2 = sprite->y + sprite->height;
            ownQuad->x1 = sprite->x + sprite->width;
            ownQuad->y1 = sprite->y;
            ownQuad->x3 = sprite->x + sprite->width;
            ownQuad->y3 = sprite->y + sprite->height;
            break;
        case 1:
            sprite->x += 160;
            sprite->y += 120;
            ownQuad->x0 = sprite->x;
            ownQuad->y0 = sprite->y;
            ownQuad->x2 = sprite->x;
            ownQuad->y2 = sprite->y + sprite->height;
            ownQuad->x1 = sprite->x + sprite->width;
            ownQuad->y1 = sprite->y;
            ownQuad->x3 = sprite->x + sprite->width;
            ownQuad->y3 = sprite->y + sprite->height;
            break;
        case 2:
            sprite->x <<= 1;
            sprite->y <<= 1;
            ownQuad->x0 = sprite->x;
            ownQuad->y0 = sprite->y;
            ownQuad->x2 = sprite->x;
            ownQuad->y2 = sprite->y + sprite->height * 2;
            ownQuad->x1 = sprite->x + sprite->width * 2;
            ownQuad->y1 = sprite->y;
            ownQuad->x3 = sprite->x + sprite->width * 2;
            ownQuad->y3 = sprite->y + sprite->height * 2;
        }
        ownQuad->tag = ownQuad->tag & 0xffffff | 0x9000000;
        ownQuad->code = 44;
        ownQuad->red = sprite->colour;
        ownQuad->green = *(u8 *)((char *)sprite + 5);
        ownQuad->blue = *(u8 *)((char *)sprite + 6);
        ownQuad->u0 = sprite->u;
        ownQuad->v0 = sprite->v;
        ownQuad->u2 = sprite->u;
        ownQuad->v2 = sprite->v + sprite->height;
        ownQuad->u1 = sprite->u + sprite->width;
        ownQuad->v1 = sprite->v;
        ownQuad->u3 = sprite->u + sprite->width;
        ownQuad->v3 = sprite->v + sprite->height;
        SetPrimitiveDepth(0.5f, 1.0f);
        SET_SEMI_TRANS(ownQuad, (0, 1));
        DrawPsxPrimitive((PsxPacket *)ownQuad);
    }
}

/* WHAT IT DOES: Gives the sine of an angle from a table for a quarter of a turn.
 * HOW: Reads the table forwards or backwards and changes the sign in the second half of the
 *      turn.
 * Entry: the angle, 4096 for a whole turn.
 * Exit: the sine, 4096 for 1. */
/* @implements 0x0056FEB2 ff7 DeathForceSine */
int DeathForceSine(int angle)
{
    angle &= 0xfff;
    return angle < 0x800 ? (s16)(angle < 0x400 ? deathForceSineTable[angle] : deathForceSineTable[0x800 - angle]) : angle < 0xc00 ? -deathForceSineTableBack[angle] : -deathForceSineTable[0x1000 - angle];
}
