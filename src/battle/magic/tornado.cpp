#include "game.h"

/* WHAT IT DOES: Loads the two models and one sprite of the spell Tornado.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the files of the folder MAGIC/TORNADO with keep kind 0.
 * Entry: nothing.
 * Exit: the drawing set of Tornado is loaded. */
/* @implements 0x005AB390 ff7 LoadTornadoEffect */
void LoadTornadoEffect(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestRoom[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !tornadoDrawings) {
        fileCount = 3;
        files = tornadoFiles;
        resourcePart = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("MAGIC/TORNADO", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&tornadoDrawings, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Tornado.
 * HOW: Loads the drawings if needed, takes the memory for the drawing packets and starts the
 *      tasks.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005AB420 ff7 StartTornadoEffect */
void StartTornadoEffect(int targets, int caster)
{
    LoadTornadoEffect();
    tornadoPacketPointer = (PsxTexturedPacket *)psxPacketBuffer;
    StartTornadoTasks(targets, caster);
}

/* WHAT IT DOES: Starts Tornado on every target of the spell.
 * HOW: The targets follow each other with a pause of 90 frames, as the effect keeps its state
 *      for one target only.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005AB444 ff7 StartTornadoTasks */
void StartTornadoTasks(int targets, int caster)
{
    ForEachTarget(targets, caster, 90, (int)StartTornadoOnTarget);
}

/* WHAT IT DOES: Starts the whirlwind of Tornado on one target and plays its sound.
 * HOW: Marks the places of all dots and streaks as free, puts the middle of the whirlwind on
 *      the ground below the target and sets the full brightness.
 * Entry: the target and the actor that casts the spell, which the task keeps but does not use.
 * Exit: nothing. */
/* @implements 0x005AB460 ff7 StartTornadoOnTarget */
void StartTornadoOnTarget(int target, s16 caster)
{
    EffectTask *task;
    int i;

    for (i = 0; i < 100; i++) {
        tornadoDots[i].state = 0xffff;
    }
    for (i = 0; i < 100; i++) {
        tornadoStreaks[i].state = 0xffff;
    }
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)&tornadoCentreX);
    tornadoCentreY = 0;
    tornadoBrightness = 0x1000;
    task = &effectTasks[StartEffectTask((int)RunTornado)];
    task->x = target;
    task->y = caster;
    PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&tornadoCentreX), 78);
}

/* WHAT IT DOES: Directs Tornado on one target: the stage gets darker, the whirlwind rises with
 *      dots and streaks that spin into it, and all of it fades.
 * HOW: Fades the stage a quarter to black over 4 frames. Frame 4 starts the funnel and the
 *      tasks of the dots and streaks. For 30 frames each frame starts a dot and every fifth one
 *      a streak, 5000 to 5999 from the middle at a chance angle. The hit is shown on frame 34;
 *      from there the brightness of dots and streaks sinks to nothing over 15 frames. On frame
 *      49 the tasks end. The stage does not get its light back here. Halts while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005AB53D ff7 RunTornado */
void RunTornado(void)
{
    int ownUnused;
    TornadoStreak *streak;
    int notUsed[2];
    EffectTask *effect;
    TornadoDot *dot;
    int unused;
    int time;

    effect = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (effect->frame == 4) {
            tornadoDotsTask = (s16 *)(StartEffectTask((int)RunTornadoDots) * 32 + (int)&effectTasks[0].state);
            *tornadoDotsTask = 0;
            tornadoStreaksTask = (s16 *)(StartEffectTask((int)RunTornadoStreaks) * 32 + (int)&effectTasks[0].state);
            *tornadoStreaksTask = 0;
            tornadoFunnelTask = StartEffectTask((int)DrawTornadoFunnel) * 32 + (int)&effectTasks[0].state;
            *(Block8 *)((char *)tornadoFunnelTask + 8) = *(Block8 *)&tornadoCentreX;
        }
        if (effect->frame == 34) {
            ShowTargetHit(effect->x);
        }
        if (!effect->frame) {
            FadeStageBrightness(0x400, 4);
            stageColourRed = 0;
            stageColourGreen = 0;
            stageColourBlue = 0;
        }
        time = effect->frame - 4;
        if (time >= 0) {
            if (time < 30) {
                if (!(time % 5)) {
                    streak = NewTornadoStreak();
                    if (streak) {
                        streak->radius = rand() % 1000 + 0x1388;
                        streak->height = 0;
                        streak->angle = rand() & 0xfff;
                    }
                }
                if (!(time % 1)) {
                    dot = NewTornadoDot();
                    if (dot) {
                        dot->radius = rand() % 1000 + 0x1388;
                        dot->height = 0;
                        dot->angle = rand() & 0xfff;
                        dot->state = 0;
                    }
                }
            } else {
                time -= 30;
                if (time < 15) {
                    tornadoBrightness = time * -0x1000 / 15 + 0x1000;
                } else {
                    *tornadoDotsTask = 0xffff;
                    *tornadoStreaksTask = 0xffff;
                }
            }
        }
        if (effect->frame == 49) {
            effect->state = 0xffff;
        }
        effect->frame++;
    }
}

/* WHAT IT DOES: Gives a free place for a dot of the whirlwind.
 * HOW: Takes the first of 100 places that is free and sets its state, age and trail to 0.
 * Entry: nothing.
 * Exit: the dot, or 0 when all places are taken. */
/* @implements 0x005AB785 ff7 NewTornadoDot */
TornadoDot *NewTornadoDot(void)
{
    int index;

    for (index = 0; index < 100; index++) {
        if (tornadoDots[index].state == -1) {
            tornadoDots[index].state = 0;
            tornadoDots[index].age = 0;
            tornadoDots[index].trailIndex = 0;
            return &tornadoDots[index];
        }
    }
    return 0;
}

/* WHAT IT DOES: Gives a free place for a streak of the whirlwind.
 * HOW: Takes the first of 100 places that is free and sets its state, age and trail to 0.
 * Entry: nothing.
 * Exit: the streak, or 0 when all places are taken. */
/* @implements 0x005AB7F5 ff7 NewTornadoStreak */
TornadoStreak *NewTornadoStreak(void)
{
    int index;

    for (index = 0; index < 100; index++) {
        if (tornadoStreaks[index].state == -1) {
            tornadoStreaks[index].state = 0;
            tornadoStreaks[index].age = 0;
            tornadoStreaks[index].trailIndex = 0;
            return &tornadoStreaks[index];
        }
    }
    return 0;
}

/* WHAT IT DOES: Moves and draws all dots of the whirlwind.
 * HOW: Would end itself when its state is 1 and no dot is left, but nothing sets that state;
 *      the directing task ends it.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005AB865 ff7 RunTornadoDots */
void RunTornadoDots(void)
{
    int dotCount;
    int index;
    s16 *task;

    task = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    dotCount = 0;
    for (index = 0; index < 100; index++) {
        if (tornadoDots[index].state != -1) {
            DrawTornadoDot(&tornadoDots[index]);
            dotCount++;
        }
    }
    if (*task == 1 && !dotCount) {
        *task = 0xffff;
    }
}

/* WHAT IT DOES: Moves one dot of the whirlwind and draws it with its trail.
 * HOW: Three steps a frame: the nearer to the middle, the faster it goes round and rises, and
 *      it comes nearer until it is 400 away. The last eight places are kept in a ring; up to
 *      four of the last five are drawn, the older the darker. A place more than 30000 from the
 *      camera or behind it is left out. The dot goes after 50 frames. Stands still while the
 *      battle is paused.
 * Entry: the dot.
 * Exit: nothing. */
/* @implements 0x005AB8EB ff7 DrawTornadoDot */
void DrawTornadoDot(TornadoDot *dot)
{
    EffectScratchVector *theTurn;
    PsxMatrix *turnMatrix;
    int theTrailSlot;
    PsxTurnMatrix *spriteMatrix;
    int i;
    int unused;
    int trailLength;
    PointWork *curPlace;

    curPlace = (PointWork *)GetScratchpad(0);
    theTurn = (EffectScratchVector *)((int)curPlace + 8);
    turnMatrix = (PsxMatrix *)((int)theTurn + 8);
    tornadoDotTexture = GetSpriteOfSet(2, tornadoDrawings);
    if (!battlePaused) {
        for (i = 0; i < 3; i++) {
            dot->angle += 0x25000 / dot->radius;
            dot->height -= 0x3a98 / (dot->radius - 300);
            dot->radius -= (dot->height >> 3 > -110 ? dot->height >> 4 : -110) + 100;
            if (dot->radius < 400) {
                dot->radius = 400;
            }
            curPlace->x = dot->radius;
            curPlace->y = dot->height;
            curPlace->z = 0;
            theTurn->x = 0;
            theTurn->z = 0;
            theTurn->y = dot->angle;
            PsxRotMatrixYXZ(theTurn, turnMatrix);
            PsxApplyMatrixSV(turnMatrix, (EffectScratchVector *)curPlace, curPlace);
            *(s16 *)((char *)dot + dot->trailIndex * 8 + 12) = curPlace->x + tornadoCentreX;
            *(s16 *)((char *)dot + dot->trailIndex * 8 + 14) = curPlace->y;
            *(s16 *)((char *)dot + dot->trailIndex * 8 + 16) = curPlace->z + tornadoCentreZ;
            dot->trailIndex = dot->trailIndex + 1 & 7;
        }
    }
    trailLength = dot->age < 5 ? dot->age : 5;
    theTrailSlot = dot->trailIndex - trailLength & 7;
    for (i = 1; i < trailLength; i++) {
        spriteMatrix = PlaceScaledBillboard((EffectScratchVector *)((int)dot + theTrailSlot * 8 + 12), 0x1000, 0);
        if (spriteMatrix->transZ > 0 && spriteMatrix->transZ < 0x7530) {
            tornadoDotBlue = i * 128 / 5 * tornadoBrightness >> 12;
            tornadoDotGreen = tornadoDotBlue;
            tornadoDotRed = tornadoDotGreen;
            tornadoPacketPointer = DrawEffectSprite((SpriteRectRequest *)tornadoDotRequest, battleOrderingTable + 112, 12, tornadoPacketPointer);
        }
        theTrailSlot = theTrailSlot + 1 & 7;
    }
    if (!battlePaused) {
        dot->age++;
        if (dot->age > 50) {
            dot->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws all streaks of the whirlwind.
 * HOW: Would end itself when its state is 1 and no streak is left, but nothing sets that state;
 *      the directing task ends it. Counts its frames in a number nothing reads.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005ABBE1 ff7 RunTornadoStreaks */
void RunTornadoStreaks(void)
{
    int myStreakCount;
    int index;
    s16 *task;

    task = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    myStreakCount = 0;
    for (index = 0; index < 100; index++) {
        if (tornadoStreaks[index].state != -1) {
            DrawTornadoStreak(&tornadoStreaks[index]);
            myStreakCount++;
        }
    }
    if (*task == 1 && !myStreakCount) {
        *task = 0xffff;
    }
    if (!battlePaused) {
        tornadoStreakFrames++;
    }
}

/* WHAT IT DOES: Moves one streak of the whirlwind and draws it as a band 50 high.
 * HOW: Moves like a dot: three steps a frame, faster and higher the nearer it is to the middle.
 *      The band joins the last eight places; it begins black, gets brighter by 16 at each place
 *      and ends black again. The brightness of the whirlwind is worked in. The streak goes
 *      after 50 frames. Stands still while the battle is paused.
 * Entry: the streak.
 * Exit: nothing. */
/* @implements 0x005ABC81 ff7 DrawTornadoStreak */
void DrawTornadoStreak(TornadoStreak *streak)
{
    EffectScratchVector *ownTurn;
    int ownUnused;
    PsxMatrix *turnMatrix;
    DrawingList *averageDepth;
    int unused;
    int trailPlace;
    int indexKept;
    int nextSlot;
    int trailLength;
    PsxShadedQuad *quad;
    SmokeEffectTask *lowerEndKept;
    int cornerFlagKept;
    int colour_word_kept;
    PointWork *curPlace;
    TrailEdge *ownCornerC;
    SmokeEffectTask *oneLowerStart;
    QuadCorners *cornerA;
    int myDepthWork;

    curPlace = (PointWork *)GetScratchpad(0);
    ownTurn = (EffectScratchVector *)((int)curPlace + 8);
    cornerA = (QuadCorners *)((int)ownTurn + 8);
    oneLowerStart = (SmokeEffectTask *)((int)cornerA + 8);
    ownCornerC = (TrailEdge *)((int)oneLowerStart + 8);
    lowerEndKept = (SmokeEffectTask *)((int)ownCornerC + 8);
    turnMatrix = (PsxMatrix *)((int)lowerEndKept + 8);
    colour_word_kept = 0x3a000000;
    if (!battlePaused) {
        for (indexKept = 0; indexKept < 3; indexKept++) {
            streak->angle += 0x25000 / streak->radius;
            streak->height -= 0x3a98 / (streak->radius - 300);
            streak->radius -= (streak->height >> 3 > -110 ? streak->height >> 4 : -110) + 100;
            if (streak->radius < 400) {
                streak->radius = 400;
            }
            curPlace->x = streak->radius;
            curPlace->y = streak->height;
            curPlace->z = 0;
            ownTurn->x = 0;
            ownTurn->z = 0;
            ownTurn->y = streak->angle;
            PsxRotMatrixYXZ(ownTurn, turnMatrix);
            PsxApplyMatrixSV(turnMatrix, (EffectScratchVector *)curPlace, curPlace);
            *(s16 *)((char *)streak + streak->trailIndex * 8 + 12) = curPlace->x + tornadoCentreX;
            *(s16 *)((char *)streak + streak->trailIndex * 8 + 14) = curPlace->y;
            *(s16 *)((char *)streak + streak->trailIndex * 8 + 16) = curPlace->z + tornadoCentreZ;
            streak->trailIndex = streak->trailIndex + 1 & 7;
        }
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    trailLength = streak->age < 8 ? streak->age : 8;
    trailPlace = streak->trailIndex - trailLength & 7;
    for (indexKept = 1; indexKept < trailLength; indexKept++) {
        quad = (PsxShadedQuad *)tornadoPacketPointer;
        oneLowerStart->state = *(s16 *)((char *)streak + trailPlace * 8 + 12);
        cornerA->corner0X = oneLowerStart->state;
        cornerA->corner0Y = *(s16 *)((char *)streak + trailPlace * 8 + 14) - 25;
        oneLowerStart->frame = *(s16 *)((char *)streak + trailPlace * 8 + 14) + 25;
        oneLowerStart->x = *(s16 *)((char *)streak + trailPlace * 8 + 16);
        cornerA->corner0Z = oneLowerStart->x;
        nextSlot = trailPlace + 1 & 7;
        lowerEndKept->state = *(s16 *)((char *)streak + nextSlot * 8 + 12);
        ownCornerC->point0X = lowerEndKept->state;
        ownCornerC->point0Y = *(s16 *)((char *)streak + nextSlot * 8 + 14) - 25;
        lowerEndKept->frame = *(s16 *)((char *)streak + nextSlot * 8 + 14) + 25;
        lowerEndKept->x = *(s16 *)((char *)streak + nextSlot * 8 + 16);
        ownCornerC->point0Z = lowerEndKept->x;
        averageDepth = PsxRotAverage4(cornerA, oneLowerStart, ownCornerC, lowerEndKept, (int)&myDepthWork, &cornerFlagKept);
        if (!(cornerFlagKept & 0x60000)) {
            quad->tag = 0x8000000;
            quad->colour1 = colour_word_kept;
            quad->colour0 = colour_word_kept;
            if (indexKept == trailLength - 1) {
                colour_word_kept = 0x3a000000;
            } else {
                colour_word_kept += tornadoBrightness * 16 >> 12 << 16 | (tornadoBrightness * 16 >> 12) * 256 | tornadoBrightness * 16 >> 12;
            }
            quad->colour3 = colour_word_kept;
            quad->colour2 = colour_word_kept;
            DrawPsxPrimitive((PsxPacket *)quad);
        }
        trailPlace = nextSlot;
    }
    if (!battlePaused) {
        streak->age++;
        if (streak->age > 50) {
            streak->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the funnel of the whirlwind, which is made of two models.
 * HOW: Gets wider and brighter over 15 frames at its full height, 1.3 times the model. Then it
 *      fades over 30 frames while it grows on, and the task ends. Turns by 128 each frame.
 *      Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005AC0B2 ff7 DrawTornadoFunnel */
void DrawTornadoFunnel(void)
{
    PsxTurnMatrix *matrix;
    EffectTask *task;
    int time;
    ScaleWork *scale;

    task = &effectTasks[currentEffectTask];
    matrix = (PsxTurnMatrix *)GetScratchpad(0);
    scale = (ScaleWork *)((int)matrix + 30);
    time = task->frame;
    if (time < 15) {
        tornadoFunnelFade = time * 128 / 15;
        scale->scaleZ = time * 0x1500 / 15;
        scale->scaleX = scale->scaleZ;
        scale->scaleY = 0 * time / 15 + 0x1500;
    } else {
        time -= 15;
        if (time < 0) {
            tornadoFunnelFade = 128;
            scale->scaleZ = 0x1500;
            scale->scaleX = 0x1500;
            scale->scaleY = 0x1500;
        } else {
            time = time;
            if (time < 30) {
                tornadoFunnelFade = time * -128 / 30 + 128;
                scale->scaleZ = (time << 12) / 30 + 0x1500;
                scale->scaleX = scale->scaleZ;
                scale->scaleY = (time << 12) / 30 + 0x1500;
            } else {
                task->state = 0xffff;
                return;
            }
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)tornadoFunnelTurn, (PsxMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, scale);
    matrix->transX = task->z;
    matrix->transY = 0;
    matrix->transZ = task->stepX;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    tornadoFunnelModel = GetDrawingOfSet(0, tornadoDrawings);
    tornadoPacketPointer = DrawEffectModel((ModelDrawRequest *)&tornadoFunnelModel, battleOrderingTable + 112, 12, tornadoPacketPointer);
    tornadoFunnelModel = GetDrawingOfSet(1, tornadoDrawings);
    tornadoPacketPointer = DrawEffectModel((ModelDrawRequest *)&tornadoFunnelModel, battleOrderingTable + 112, 12, tornadoPacketPointer);
    if (!battlePaused) {
        tornadoFunnelTurnY -= -128;
        task->frame++;
    }
}
