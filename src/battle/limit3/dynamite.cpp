#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of Dynamite, one of Cid's limit breaks.
 * HOW: Does nothing before the battle has its resources or when the set is there already. It
 *      asks for 3 entries from the folder `limit3/dynamite` of the battle data, with keep kind
 *      0.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the effect is set. */
/* @implements 0x004B5090 ff7 LoadDynamiteDrawings */
void LoadDynamiteDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int loader;
    int optionWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !dynamiteDrawings) {
        fileCount = 3;
        theFileList = dynamiteFiles;
        loader = battleResources->drawingPool;
        options = (TextureSetOptions *)optionWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("LIMIT3/DYNAMITE", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&dynamiteDrawings, (void *)loader);
    }
}

/* WHAT IT DOES: Starts Dynamite; it stands in the table of limit break effects.
 * HOW: Loads the drawings, sets where the end of the fuse is and which way its sparks point,
 *      takes the place for packets and starts the effect.
 * Entry: the targets, one bit each; the attacker.
 * Exit: 0 always. */
/* @implements 0x004B5120 ff7 StartDynamiteAction */
int StartDynamiteAction(int targets, int attacker)
{
    LoadDynamiteDrawings();
    dynamiteFuseX = 0;
    dynamiteFuseY = 0xff4c;
    dynamiteFuseZ = 0;
    dynamiteSparkX = 0;
    dynamiteSparkY = 0;
    dynamiteSparkZ = 80;
    dynamitePacketPointer = (PsxTexturedPacket *)psxPacketBuffer;
    StartDynamite(targets, attacker);
    return 0;
}

/* WHAT IT DOES: Reads how a bone of an actor is turned in the present frame of its animation.
 * HOW: Takes the animation from the list of the actor or from the one of its weapon, goes to
 *      the present frame and reads three angles in degrees, which are turned into angles with
 *      4096 to a full circle. Without a model or an animation the angles are 0.
 * Entry: the actor; the bone, counted from 1; where the angles go.
 * Exit: nothing; the three angles are set. */
/* @implements 0x004B517C ff7 GetDynamiteHandAngles */
void GetDynamiteHandAngles(int actor, int bone, EffectScratchVector *angles)
{
    float degrees;
    int animation;
    int unused;
    int motionIndex;
    int present;
    int ownModel;

    bone--;
    angles->x = 0;
    angles->y = 0;
    angles->z = 0;
    present = battleActorStates[actor].animationFrame;
    ownModel = battleActorStates[actor].model;
    if (ownModel) {
        animation = 0;
        motionIndex = battleActorStates[actor].animationIndex;
        if (battleActorStates[actor].weaponAnimationSet) {
            if (motionIndex >= 0 && motionIndex < *(int *)((char *)ownModel + 16)) {
                animation = *(int *)((char *)*(int *)((char *)ownModel + 20) + motionIndex * 4);
            }
        } else if (motionIndex >= 0 && motionIndex < *(int *)((char *)ownModel + 8)) {
            animation = *(int *)((char *)*(int *)((char *)ownModel + 12) + motionIndex * 4);
        }
        if (animation) {
            *(int *)&degrees = *(int *)((char *)*(int *)((char *)*(int *)((char *)animation + 20) + battleActorStates[actor].animationFrame * 8 + 4) + bone * 12);
            angles->x = (int)(degrees * 11.377778f);
            *(int *)&degrees = *(int *)((char *)*(int *)((char *)*(int *)((char *)animation + 20) + battleActorStates[actor].animationFrame * 8 + 4) + bone * 12 + 4);
            angles->y = (int)(degrees * 11.377778f);
            *(int *)&degrees = *(int *)((char *)*(int *)((char *)*(int *)((char *)animation + 20) + battleActorStates[actor].animationFrame * 8 + 4) + bone * 12 + 8);
            angles->z = (int)(degrees * 11.377778f);
        }
    }
}

/* WHAT IT DOES: Starts the effect of Dynamite.
 * HOW: Notes the targets; the task is given their middle and the attacker.
 * Entry: the targets, one bit each; the attacker.
 * Exit: nothing; the task runs. */
/* @implements 0x004B52FD ff7 StartDynamite */
void StartDynamite(int targets, int attacker)
{
    EffectTask *newTask;

    dynamiteTargets = targets;
    newTask = &effectTasks[StartEffectTask((int)DirectDynamiteTask)];
    GetTargetsCentre(targets, (PointWork *)((int)newTask + 12));
    newTask->otherActor = attacker;
}

/* WHAT IT DOES: Directs Dynamite: the stick in the hand, the burning fuse, the throw and the
 *      blast.
 * HOW: The stick shows in the hand from frame 17 and its fuse sounds at frame 42. At frame 70
 *      it leaves the hand so that it reaches the middle of the targets in twenty frames. At
 *      frame 90 the blast and twenty pieces start with a sound. The hit is told at frame 110
 *      and the task ends at frame 120.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B5349 ff7 DirectDynamiteTask */
void DirectDynamiteTask(void)
{
    MovingEffectTask *newTask;
    int notUsed;
    s16 i;
    MovingEffectTask *effect;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!effect->frame) {
            LoadSoundEffect(278, 0);
            LoadSoundEffect(250, 0);
        }
        if (effect->frame == 17) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHeldDynamiteTask)];
            newTask->otherActor = effect->otherActor;
        }
        if (effect->frame == 42) {
            PlayBattleSoundAtActor(278, effect->otherActor, 64);
        }
        if (effect->frame == 70) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawThrownDynamiteTask)];
            GetActorBonePosition(effect->otherActor, battleActorStates[effect->otherActor].attachPart9, (PointWork *)((int)newTask + 4));
            newTask->valueC = PsxArcTan(effect->stepX - newTask->x, effect->stepZ - newTask->z);
            newTask->stepX = (effect->stepX - newTask->x) / 20;
            newTask->stepY = 0xff38;
            newTask->stepZ = (effect->stepZ - newTask->z) / 20;
        }
        if (effect->frame == 110) {
            for (i = 0; i < 10; i++) {
                if (dynamiteTargets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        if (effect->frame == 90) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDynamiteBlastTask)];
            newTask->x = effect->stepX;
            newTask->y = 0;
            newTask->z = effect->stepZ;
            for (i = 0; i < 20; i++) {
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDynamitePieceTask)];
                newTask->x = effect->stepX;
                newTask->z = effect->stepZ;
                newTask->y = 0;
                RandomPointOnSphere(-300, 50, (PointWork *)((int)newTask + 12));
                newTask->stepD = rand() % 3;
            }
            PlayBattleSoundAtActor(250, -1, 64);
        }
        effect->frame++;
        if (effect->frame == 120) {
            effect->state = 0xffff;
            UnloadSoundEffect(278, 15);
            UnloadSoundEffect(250, 15);
        }
    }
}

/* WHAT IT DOES: Draws the stick of dynamite as it flies through the air.
 * HOW: It turns over as it goes, rises and falls again with a pull of 20 a frame, and has the
 *      sparks of the fuse with it.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B564A ff7 DrawThrownDynamiteTask */
void DrawThrownDynamiteTask(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int moveZ[2];
    int spare;
    MovingEffectTask *current;
    int unused[8];
    int screenMatrix[8];

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    dynamiteThrownModel = GetDrawingOfSet(0, dynamiteDrawings);
    dynamiteThrownTurnZ = -current->frame * 512;
    dynamiteThrownTurnY = current->valueC + 0x400;
    PsxRotMatrix((EffectScratchVector *)dynamiteThrownAngles, (PsxTurnMatrix *)turnMatrix);
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)dynamiteThrownScale);
    *(int *)((char *)shiftXY + 2) = current->x;
    *(int *)((char *)shiftXY + 6) = current->y;
    *(int *)((char *)moveZ + 2) = current->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    PsxSetFarColour(0, 0, 0);
    dynamitePacketPointer = DrawEffectModel((ModelDrawRequest *)&dynamiteThrownModel, battleOrderingTable + 112, 12, dynamitePacketPointer);
    DrawDynamiteFuseSparks((PointWork *)((int)current + 4), (EffectScratchVector *)dynamiteThrownAngles, 0);
    if (battlePaused) {
    } else {
        current->x += current->stepX;
        current->y += current->stepY;
        current->z += current->stepZ;
        current->stepY += 20;
        current->frame++;
        if (current->frame == 20) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the sparks at the end of the burning fuse.
 * HOW: The end of the fuse is worked out from the place and the turn of the stick. Ten times it
 *      draws a line that is dark at the fuse and orange outside, and an orange dot, both in
 *      random directions and 100 to 199 long. All of them use the same place for the packet.
 * Entry: the place of the stick; its turn; the turn of the actor that holds it.
 * Exit: nothing; the packets are drawn. */
/* @implements 0x004B57DB ff7 DrawDynamiteFuseSparks */
void DrawDynamiteFuseSparks(PointWork *place, EffectScratchVector *stickAngles, s16 actorTurn)
{
    u8 kinds[4];
    s16 rotation[2];
    s16 angleZ;
    s16 fuseEnd[2];
    s16 fuseEndZNow;
    int oneClipFlags;
    PsxPacket *dot;
    int matrixNow[4];
    int placeXY[2];
    int placeZ[2];
    int farAway;
    s16 iNow;
    int screenPointNow[3];
    int sparkPlace[2];
    PsxShadedQuadBytes *line;

    PsxRotMatrix(stickAngles, (PsxTurnMatrix *)matrixNow);
    PsxRotMatrixY(actorTurn, (PsxMatrix *)matrixNow);
    *(int *)((char *)placeXY + 2) = place->x;
    *(int *)((char *)placeXY + 6) = place->y;
    *(int *)((char *)placeZ + 2) = place->z;
    PsxSetRotMatrix((PsxTurnMatrix *)matrixNow);
    PsxSetTransMatrix((PsxMatrixNode *)matrixNow);
    UpdateGteMatrices();
    PsxRotTransSV((EffectScratchVector *)&dynamiteFuseX, (EffectScratchVector *)fuseEnd, &oneClipFlags);
    for (iNow = 0; iNow < 10; iNow++) {
        rotation[0] = rand() % 0x1000;
        rotation[1] = rand() % 0x1000;
        angleZ = 0;
        PsxRotMatrixYXZ((EffectScratchVector *)rotation, (PsxMatrix *)matrixNow);
        *(int *)((char *)placeXY + 2) = fuseEnd[0];
        *(int *)((char *)placeXY + 6) = fuseEnd[1];
        *(int *)((char *)placeZ + 2) = fuseEndZNow;
        PsxSetRotMatrix((PsxTurnMatrix *)matrixNow);
        PsxSetTransMatrix((PsxMatrixNode *)matrixNow);
        UpdateGteMatrices();
        dynamiteSparkZ = rand() % 100 + 100;
        PsxRotTransSV((EffectScratchVector *)&dynamiteSparkX, (EffectScratchVector *)sparkPlace, &oneClipFlags);
        PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
        UpdateGteMatrices();
        line = (PsxShadedQuadBytes *)dynamitePacketPointer;
        line->tag = line->tag & 0xffffff | 0x4000000;
        line->code = 80;
        if (1) {
            line->code = line->code | 2;
            kinds[3] = line->code;
        } else {
            line->code = line->code & ~0x2;
            kinds[3] = line->code;
        }
        farAway = PsxTransformCorner0((ScratchCorners *)fuseEnd, (int)screenPointNow, &oneClipFlags);
        if (farAway > 0) {
            line->blue1 = 0;
            line->blue0 = 0;
            line->green0 = 0;
            line->red0 = 0;
            line->green1 = 64;
            line->red1 = 128;
            PsxTransformCorner1((EffectScratchVector *)sparkPlace, (int)screenPointNow, &oneClipFlags);
            DrawPsxPrimitive((PsxPacket *)line);
        }
        rotation[0] = rand() % 0x1000;
        rotation[1] = rand() % 0x1000;
        angleZ = 0;
        PsxRotMatrixYXZ((EffectScratchVector *)rotation, (PsxMatrix *)matrixNow);
        PsxSetRotMatrix((PsxTurnMatrix *)matrixNow);
        PsxSetTransMatrix((PsxMatrixNode *)matrixNow);
        UpdateGteMatrices();
        dynamiteSparkZ = rand() % 100 + 100;
        PsxRotTransSV((EffectScratchVector *)&dynamiteSparkX, (EffectScratchVector *)sparkPlace, &oneClipFlags);
        PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
        UpdateGteMatrices();
        dot = (PsxPacket *)dynamitePacketPointer;
        dot->tag = dot->tag & 0xffffff | 0x2000000;
        dot->code = 104;
        if (1) {
            dot->code = dot->code | 2;
            kinds[2] = dot->code;
        } else {
            dot->code = dot->code & ~0x2;
            kinds[2] = dot->code;
        }
        farAway = PsxTransformCorner0((ScratchCorners *)sparkPlace, (int)screenPointNow, &oneClipFlags);
        if (farAway > 0) {
            dot->red = 128;
            dot->green = 64;
            dot->blue = 0;
            DrawPsxPrimitive(dot);
        }
    }
}

/* WHAT IT DOES: Draws the stick of dynamite in the attacker's hand.
 * HOW: The hand's place and its turn in the present frame give the matrix; a small offset puts
 *      the stick between the fingers and two fixed angles tip it. From frame 25 the fuse
 *      sparks. The task ends at frame 53. The first reading of the hand's angles is thrown away
 *      by the second.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B5B53 ff7 DrawHeldDynamiteTask */
void DrawHeldDynamiteTask(void)
{
    int theClipFlags;
    s16 turns[2];
    s16 rollAngle;
    s16 gripRoom[2];
    s16 myGripZ;
    s16 stickPlace[2];
    s16 handPlaceZ;
    int notUsed;
    int curMatrix[4];
    int placeXY[2];
    int placeZ[2];
    int spare[3];
    EffectTask *current;
    int unused[9];
    int screenMatrix[8];
    s16 oneActorTurn;

    current = &effectTasks[currentEffectTask];
    dynamiteHeldModel = GetDrawingOfSet(0, dynamiteDrawings);
    GetActorBonePosition(current->otherActor, battleActorStates[current->otherActor].attachPart6, (PointWork *)stickPlace);
    turns[0] = *(s16 *)((char *)battleActorStates + current->otherActor * 6892 + battleActorStates[current->otherActor].attachPart6 * 52 + 402);
    turns[1] = *(s16 *)((char *)battleActorStates + current->otherActor * 6892 + battleActorStates[current->otherActor].attachPart6 * 52 + 404);
    rollAngle = *(s16 *)((char *)battleActorStates + current->otherActor * 6892 + battleActorStates[current->otherActor].attachPart6 * 52 + 406);
    oneActorTurn = battleActorStates[current->otherActor].turnY;
    GetDynamiteHandAngles(current->otherActor, battleActorStates[current->otherActor].attachPart6, (EffectScratchVector *)turns);
    PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)curMatrix);
    PsxRotMatrixY(oneActorTurn, (PsxMatrix *)curMatrix);
    gripRoom[0] = 20;
    gripRoom[1] = 0xffce;
    myGripZ = 0xffe2;
    *(int *)((char *)placeXY + 2) = stickPlace[0];
    *(int *)((char *)placeXY + 6) = stickPlace[1];
    *(int *)((char *)placeZ + 2) = handPlaceZ;
    PsxSetRotMatrix((PsxTurnMatrix *)curMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curMatrix);
    PsxRotTransSV((EffectScratchVector *)gripRoom, (EffectScratchVector *)stickPlace, &theClipFlags);
    turns[0] -= 600;
    rollAngle -= 400;
    PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)curMatrix);
    PsxRotMatrixY(oneActorTurn, (PsxMatrix *)curMatrix);
    PsxScaleMatrix((PsxMatrix *)curMatrix, (ScaleWork *)dynamiteHeldScale);
    *(int *)((char *)placeXY + 2) = stickPlace[0];
    *(int *)((char *)placeXY + 6) = stickPlace[1];
    *(int *)((char *)placeZ + 2) = handPlaceZ;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)curMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    PsxSetFarColour(0, 0, 0);
    dynamitePacketPointer = DrawEffectModel((ModelDrawRequest *)&dynamiteHeldModel, battleOrderingTable + 112, 12, dynamitePacketPointer);
    if (current->frame >= 25) {
        DrawDynamiteFuseSparks((PointWork *)stickPlace, (EffectScratchVector *)turns, oneActorTurn);
    }
    if (battlePaused) {
    } else {
        current->frame++;
        if (current->frame == 53) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a piece that the blast throws out and moves it.
 * HOW: The picture faces the camera and spins. The piece falls with a pull of 20 a frame and
 *      jumps up again from the ground. In the last eight of its thirty frames it is drawn
 *      see-through and gets darker.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B5E50 ff7 DrawDynamitePieceTask */
void DrawDynamitePieceTask(void)
{
    s16 turns[2];
    s16 angleZ;
    int matrix[8];
    s16 light;
    s16 diagonalX;
    s16 faceRowY[2];
    s16 diagonalY;
    s16 faceRowZ;
    s16 diagonalZ[8];
    s16 theI;
    int flags;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    dynamitePieceAnimation = GetSecondOfSet(2, dynamiteDrawings);
    dynamitePieceTexture = GetSpriteOfSet(2, dynamiteDrawings);
    for (theI = 0; theI < 3; theI++) {
        *(s16 *)((char *)&faceRowZ + theI * 2) = 0;
        faceRowY[theI + 1] = 0;
        *(s16 *)((char *)&diagonalX + theI * 2) = 0;
    }
    light = oneTask->frame < 22 ? 8 : 30 - oneTask->frame;
    turns[1] = 0;
    turns[0] = turns[1];
    angleZ = oneTask->stepC;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)oneTask + 4), (EffectScratchWork *)((char *)diagonalZ + 2), &flags);
    diagonalZ[0] = 0x800;
    diagonalY = diagonalZ[0];
    diagonalX = diagonalY;
    PsxRotMatrixYXZ((EffectScratchVector *)turns, (PsxMatrix *)matrix);
    PsxMulMatrix((PsxTurnMatrix *)&diagonalX, (PsxMatrix *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&diagonalX);
    PsxSetTransMatrix((PsxMatrixNode *)&diagonalX);
    dynamitePieceFrame = oneTask->stepD;
    dynamitePieceCode = light - 8 ? 46 : 44;
    dynamitePieceBlue = light * 16;
    dynamitePieceGreen = dynamitePieceBlue;
    dynamitePieceRed = dynamitePieceGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&dynamitePieceAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        oneTask->x += oneTask->stepX;
        oneTask->y += oneTask->stepY;
        oneTask->z += oneTask->stepZ;
        if (oneTask->y > 0) {
            oneTask->y = 0;
            oneTask->stepY *= -1;
        }
        oneTask->stepY += 20;
        oneTask->stepC += 512;
        oneTask->frame++;
        if (oneTask->frame == 30) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the blast of the dynamite.
 * HOW: It grows and turns evenly and fades to black in thirty frames.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004B60CA ff7 DrawDynamiteBlastTask */
void DrawDynamiteBlastTask(void)
{
    int ownUnused;
    s16 turns[2];
    s16 angleZ;
    int curUnused[3];
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    int spare[4];
    EffectTask *current;
    int unused;
    int viewMatrixRoom[12];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    current = &effectTasks[currentEffectTask];
    dynamiteBlastModel = GetDrawingOfSet(1, dynamiteDrawings);
    turns[1] = current->frame * 32;
    angleZ = 0;
    turns[0] = angleZ;
    PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)matrix);
    scaleZ = current->frame * 200 + 0x400;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    *(int *)((char *)placeXY + 2) = current->x;
    *(int *)((char *)placeXY + 6) = current->y;
    *(int *)((char *)placeZ + 2) = current->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)viewMatrixRoom);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrixRoom);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrixRoom);
    dynamiteBlastFade = current->frame * 120;
    dynamitePacketPointer = DrawEffectModel((ModelDrawRequest *)&dynamiteBlastModel, battleOrderingTable + 112, 12, dynamitePacketPointer);
    if (battlePaused) {
    } else {
        current->frame++;
        if (current->frame == 30) {
            current->state = 0xffff;
        }
    }
}
