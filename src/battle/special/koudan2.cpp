#include "game.h"

/* A rotation and a move, 30 bytes. */
#pragma pack(push, 1)
struct EffectMatrix {
    s16 m[3][3];
    int t[3];
};
#pragma pack(pop)
/* A vector of four 16 bit values. */
struct EffectVector {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
};
/* The task slot of this effect, 32 bytes of effectTasks. */
struct LightBulletTask {
    s16 state;
    s16 frame;
    EffectVector pos;
    EffectVector step;
};
/* The model that is drawn: its two resources. */
extern SpriteFrameRequest koudan2BallSprite;
/* The model of the flash, and the angles it is turned by. */
extern ModelDrawRequest koudan2FlashModel;
extern EffectVector koudan2FlashTurn;
void DrawKoudan2Flash(void);

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named
 *      KOUDAN2, light bullet, unless they are there already.
 * HOW: Asks for the 19 files of the folder SPECIAL/KOUDAN2 with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x0052B890 ff7 LoadKoudan2Drawings */
void LoadKoudan2Drawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !koudan2Set) {
        fileCount = 19;
        drawings = koudan2Files;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/KOUDAN2", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&koudan2Set, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that shoots three balls of light at its
 *      target. The game's name for its files is KOUDAN2, light bullet.
 * HOW: Only calls the next routine.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0052B920 ff7 StartKoudan2Effect */
void StartKoudan2Effect(int targets, int attacker)
{
    StartKoudan2Targets(targets, attacker);
}

/* WHAT IT DOES: Starts the Koudan2 attack on all its targets.
 * HOW: Loads the drawings, starts the effect on each target with 4 frames between them and
 *      plays sound 392 where the attacker stands.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0052B935 ff7 StartKoudan2Targets */
void StartKoudan2Targets(int targets, int attacker)
{
    LoadKoudan2Drawings();
    ForEachTarget(targets, attacker, 4, (int)StartKoudan2OnTarget);
    PlayBattleSoundAtActor(392, attacker, 64);
}

/* WHAT IT DOES: Starts the balls of light of the Koudan2 attack for one target.
 * HOW: The task gets the place of the attacker's ninth attach part, the middle of the target
 *      and its number.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0052B96A ff7 StartKoudan2OnTarget */
void StartKoudan2OnTarget(int victim, int attacker)
{
    EffectTask *started;

    started = &effectTasks[StartEffectTask((int)RunKoudan2)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart8, (PointWork *)((int)started + 4));
    GetActorBonePosition(victim, battleActorStates[victim].centerPart, (PointWork *)((int)started + 12));
    started->target = victim;
}

/* WHAT IT DOES: Runs the Koudan2 attack on one target frame by frame.
 * HOW: Frame 0 lets the stage go black in 10 frames. Frames 0, 3 and 6 send off a ball that
 *      takes 15 frames. The target is hit on frame 20; on frame 25 a flash starts there with
 *      sound 393. From frame 19 to 37 three sparks a frame fly off the target in random
 *      directions, and until frame 27 three pieces a frame as well. The stage gets its light
 *      back from frame 40 and the task ends after 50. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052B9E0 ff7 RunKoudan2 */
void RunKoudan2(void)
{
    s16 ownTurn[2];
    s16 myTurnZ;
    int depthFlags;
    s16 arm[2];
    s16 offsetZNow;
    int matrix[4];
    int theShiftXY[2];
    int shiftDepth[2];
    MovingEffectTask *child;
    int notUsed;
    s16 i;
    MovingEffectTask *effect;
    int spare[3];
    s16 angle;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!effect->frame) {
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
            FadeStageBrightness(0x1000, 10);
        }
        if (effect->frame < 9 && !(effect->frame % 3)) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKoudan2Ball)];
            child->x = effect->x;
            child->y = effect->y;
            child->z = effect->z;
            child->stepX = (effect->stepX - effect->x) / 15;
            child->stepY = (effect->stepY - effect->y) / 15;
            child->stepZ = (effect->stepZ - effect->z) / 15;
        }
        if (effect->frame == 20) {
            ShowTargetHit(effect->target);
        }
        if (effect->frame == 25) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKoudan2Flash)];
            GetActorBonePosition(effect->target, battleActorStates[effect->target].centerPart, (PointWork *)((int)child + 4));
            PlayBattleSoundAtActor(393, effect->target, 64);
        }
        if (effect->frame > 18 && effect->frame < 38) {
            for (i = 0; i < 3; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKoudan2Spark)];
                GetActorBonePosition(effect->target, battleActorStates[effect->target].centerPart, (PointWork *)((int)child + 4));
                child->x += rand() % 0x640 - 800;
                child->y += rand() % 0x640 - 800;
                child->z += rand() % 0x640 - 800;
                child->stepD = rand() % 3;
                angle = rand() % 0x1000;
                arm[0] = PsxCos(angle) * 120 >> 12;
                arm[1] = PsxSin(angle) * 120 >> 12;
                offsetZNow = 0;
                myTurnZ = 0;
                ownTurn[0] = myTurnZ;
                ownTurn[1] = rand() % 0x1000;
                PsxRotMatrixYXZ((EffectScratchVector *)ownTurn, (PsxMatrix *)matrix);
                *(int *)((char *)shiftDepth + 2) = 0;
                *(int *)((char *)theShiftXY + 6) = *(int *)((char *)shiftDepth + 2);
                *(int *)((char *)theShiftXY + 2) = *(int *)((char *)theShiftXY + 6);
                PsxSetRotMatrix((PsxTurnMatrix *)matrix);
                PsxSetTransMatrix((PsxMatrixNode *)matrix);
                PsxRotTransSV((EffectScratchVector *)arm, (EffectScratchVector *)((int)child + 12), &depthFlags);
            }
        }
        if (effect->frame > 18 && effect->frame < 28) {
            for (i = 0; i < 3; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKoudan2Piece)];
                GetActorBonePosition(effect->target, battleActorStates[effect->target].centerPart, (PointWork *)((int)child + 4));
                child->x += rand() % 0x640 - 800;
                child->y += rand() % 0x640 - 800;
                child->z += rand() % 0x640 - 800;
                child->stepD = rand() % 7;
                child->valueD = rand() % 3 * 0x800 + 0x1000;
                angle = rand() % 0x1000;
                arm[0] = PsxCos(angle) * 60 >> 12;
                arm[1] = PsxSin(angle) * 60 >> 12;
                offsetZNow = 0;
                myTurnZ = 0;
                ownTurn[0] = myTurnZ;
                ownTurn[1] = rand() % 0x1000;
                PsxRotMatrixYXZ((EffectScratchVector *)ownTurn, (PsxMatrix *)matrix);
                *(int *)((char *)shiftDepth + 2) = 0;
                *(int *)((char *)theShiftXY + 6) = *(int *)((char *)shiftDepth + 2);
                *(int *)((char *)theShiftXY + 2) = *(int *)((char *)theShiftXY + 6);
                PsxSetRotMatrix((PsxTurnMatrix *)matrix);
                PsxSetTransMatrix((PsxMatrixNode *)matrix);
                PsxRotTransSV((EffectScratchVector *)arm, (EffectScratchVector *)((int)child + 12), &depthFlags);
            }
        }
        if (effect->frame == 40) {
            FadeStageBrightness(0, 10);
        }
        effect->frame++;
        if (effect->frame == 50) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one piece of light that flies off the target of the Koudan2 attack.
 * HOW: Shows one of seven pictures, moves it on and lets it grow. It gets brighter and then
 *      darker as half a sine wave and ends after 16 frames. Stands still while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052BF90 ff7 DrawKoudan2Piece */
void DrawKoudan2Piece(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    koudan2PieceSprite = GetSecondOfSet(15, koudan2Set);
    koudan2PieceTexture = GetSpriteOfSet(15, koudan2Set);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueD, 0);
    koudan2PieceFrame = task->stepD;
    koudan2PieceBlue = PsxSin(task->frame * 128) * 80 >> 12;
    koudan2PieceGreen = koudan2PieceBlue;
    koudan2PieceRed = koudan2PieceGreen;
    koudan2PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&koudan2PieceSprite, battleOrderingTable + 112, 12, koudan2PacketPointer);
    if (!battlePaused) {
        task->valueD += 384;
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->frame++;
        if (task->frame == 16) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one spark that flies off the target of the Koudan2 attack.
 * HOW: Shows one of three animations, 16 to 18, at twice its size, moves it on by its step and
 *      ends after the last frame. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052C0DB ff7 DrawKoudan2Spark */
void DrawKoudan2Spark(void)
{
    int firstDrawing;
    int drawingB;
    int thirdDrawing;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    firstDrawing = 16;
    drawingB = 17;
    thirdDrawing = 18;
    PlaceScaledBillboard((EffectScratchVector *)((int)oneTask + 4), 0x2000, 0);
    koudan2SparkFrame = oneTask->frame;
    koudan2SparkSprite = GetSecondOfSet(*(int *)((char *)&firstDrawing + oneTask->stepD * 4), koudan2Set);
    koudan2SparkTexture = GetSpriteOfSet(*(int *)((char *)&firstDrawing + oneTask->stepD * 4), koudan2Set);
    koudan2PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&koudan2SparkSprite, battleOrderingTable + 112, 12, koudan2PacketPointer);
    if (!battlePaused) {
        oneTask->x += oneTask->stepX;
        oneTask->y += oneTask->stepY;
        oneTask->z += oneTask->stepZ;
        if (koudan2SparkSprite) {
            oneTask->frame++;
            if (oneTask->frame >= koudan2SparkSprite->kind->frameCount) {
                oneTask->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Draws one ball of the Koudan2 attack with its parts and moves it on.
 * HOW: Eleven parts are drawn, each by its own case. A twelfth case is there and not reached.
 *      Part i stands at (6 - i) sixths of the place, so the last ones are past the origin. Each
 *      part is one picture, the second has two more and its first one swings in size. Then the
 *      place moves by its step, and the slot is freed at frame 15. Stands still while the
 *      battle is paused.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0052C215 ff7 DrawKoudan2Ball */
void DrawKoudan2Ball(void)
{
    s16 point[4];
    s16 i;
    LightBulletTask *slot;
    int unused;

    slot = (LightBulletTask *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    for (i = 0; i < 11; i++) {
        point[0] = slot->pos.x * (6 - i) / 6;
        point[1] = slot->pos.y * (6 - i) / 6;
        point[2] = slot->pos.z * (6 - i) / 6;
        switch (i) {
        case 0:
            koudan2BallSprite.animation = GetSecondOfSet(1, koudan2Set);
            koudan2BallSprite.texture = GetSpriteOfSet(1, koudan2Set);
            PlaceScaledBillboard((EffectScratchVector *)point, 0x1000, 0);
            koudan2PacketPointer = DrawEffectSpriteFrame(&koudan2BallSprite, battleOrderingTable + 112, 12, koudan2PacketPointer);
            break;
        case 1:
            koudan2BallSprite.animation = GetSecondOfSet(2, koudan2Set);
            koudan2BallSprite.texture = GetSpriteOfSet(2, koudan2Set);
            PlaceScaledBillboard((EffectScratchVector *)point, (PsxSin(slot->frame * 0x400) * 0x800 >> 12) + 0x2000, 0);
            koudan2PacketPointer = DrawEffectSpriteFrame(&koudan2BallSprite, battleOrderingTable + 112, 12, koudan2PacketPointer);
            koudan2BallSprite.animation = GetSecondOfSet(3, koudan2Set);
            koudan2BallSprite.texture = GetSpriteOfSet(3, koudan2Set);
            PlaceScaledBillboard((EffectScratchVector *)point, 0x1000, 0);
            koudan2PacketPointer = DrawEffectSpriteFrame(&koudan2BallSprite, battleOrderingTable + 112, 12, koudan2PacketPointer);
            koudan2BallSprite.animation = GetSecondOfSet(4, koudan2Set);
            koudan2BallSprite.texture = GetSpriteOfSet(4, koudan2Set);
            PlaceScaledBillboard((EffectScratchVector *)point, 0x1000, 0);
            koudan2PacketPointer = DrawEffectSpriteFrame(&koudan2BallSprite, battleOrderingTable + 112, 12, koudan2PacketPointer);
            break;
        case 2:
            koudan2BallSprite.animation = GetSecondOfSet(5, koudan2Set);
            koudan2BallSprite.texture = GetSpriteOfSet(5, koudan2Set);
            PlaceScaledBillboard((EffectScratchVector *)point, 0x1000, 0);
            koudan2PacketPointer = DrawEffectSpriteFrame(&koudan2BallSprite, battleOrderingTable + 112, 12, koudan2PacketPointer);
            break;
        case 3:
            koudan2BallSprite.animation = GetSecondOfSet(6, koudan2Set);
            koudan2BallSprite.texture = GetSpriteOfSet(6, koudan2Set);
            PlaceScaledBillboard((EffectScratchVector *)point, 0x1000, 0);
            koudan2PacketPointer = DrawEffectSpriteFrame(&koudan2BallSprite, battleOrderingTable + 112, 12, koudan2PacketPointer);
            break;
        case 4:
            koudan2BallSprite.animation = GetSecondOfSet(7, koudan2Set);
            koudan2BallSprite.texture = GetSpriteOfSet(7, koudan2Set);
            PlaceScaledBillboard((EffectScratchVector *)point, 0x1000, 0);
            koudan2PacketPointer = DrawEffectSpriteFrame(&koudan2BallSprite, battleOrderingTable + 112, 12, koudan2PacketPointer);
            break;
        case 5:
            koudan2BallSprite.animation = GetSecondOfSet(8, koudan2Set);
            koudan2BallSprite.texture = GetSpriteOfSet(8, koudan2Set);
            PlaceScaledBillboard((EffectScratchVector *)point, 0x1000, 0);
            koudan2PacketPointer = DrawEffectSpriteFrame(&koudan2BallSprite, battleOrderingTable + 112, 12, koudan2PacketPointer);
            break;
        case 6:
            koudan2BallSprite.animation = GetSecondOfSet(9, koudan2Set);
            koudan2BallSprite.texture = GetSpriteOfSet(9, koudan2Set);
            PlaceScaledBillboard((EffectScratchVector *)point, 0x1000, 0);
            koudan2PacketPointer = DrawEffectSpriteFrame(&koudan2BallSprite, battleOrderingTable + 112, 12, koudan2PacketPointer);
            break;
        case 7:
            koudan2BallSprite.animation = GetSecondOfSet(10, koudan2Set);
            koudan2BallSprite.texture = GetSpriteOfSet(10, koudan2Set);
            PlaceScaledBillboard((EffectScratchVector *)point, 0x1000, 0);
            koudan2PacketPointer = DrawEffectSpriteFrame(&koudan2BallSprite, battleOrderingTable + 112, 12, koudan2PacketPointer);
            break;
        case 8:
            koudan2BallSprite.animation = GetSecondOfSet(11, koudan2Set);
            koudan2BallSprite.texture = GetSpriteOfSet(11, koudan2Set);
            PlaceScaledBillboard((EffectScratchVector *)point, 0x1000, 0);
            koudan2PacketPointer = DrawEffectSpriteFrame(&koudan2BallSprite, battleOrderingTable + 112, 12, koudan2PacketPointer);
            break;
        case 9:
            koudan2BallSprite.animation = GetSecondOfSet(12, koudan2Set);
            koudan2BallSprite.texture = GetSpriteOfSet(12, koudan2Set);
            PlaceScaledBillboard((EffectScratchVector *)point, 0x1000, 0);
            koudan2PacketPointer = DrawEffectSpriteFrame(&koudan2BallSprite, battleOrderingTable + 112, 12, koudan2PacketPointer);
            break;
        case 10:
            koudan2BallSprite.animation = GetSecondOfSet(13, koudan2Set);
            koudan2BallSprite.texture = GetSpriteOfSet(13, koudan2Set);
            PlaceScaledBillboard((EffectScratchVector *)point, 0x1000, 0);
            koudan2PacketPointer = DrawEffectSpriteFrame(&koudan2BallSprite, battleOrderingTable + 112, 12, koudan2PacketPointer);
            break;
        case 11:
            koudan2BallSprite.animation = GetSecondOfSet(14, koudan2Set);
            koudan2BallSprite.texture = GetSpriteOfSet(14, koudan2Set);
            PlaceScaledBillboard((EffectScratchVector *)point, 0x1000, 0);
            koudan2PacketPointer = DrawEffectSpriteFrame(&koudan2BallSprite, battleOrderingTable + 112, 12, koudan2PacketPointer);
        }
    }
    if (battlePaused) {
        return;
    }
    slot->pos.x += slot->step.x;
    slot->pos.y += slot->step.y;
    slot->pos.z += slot->step.z;
    slot->frame++;
    if (slot->frame == 15) {
        slot->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws the flash of the Koudan2 attack.
 * HOW: A model that always faces the viewer: the place is projected, the matrix is cleared but
 *      for a size that grows by 800 for each frame from 4096, and a turn is multiplied in. The
 *      fade of the model follows the frame number, and the slot is freed at frame 15. Stands
 *      still while the battle is paused.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0052C92C ff7 DrawKoudan2Flash */
void DrawKoudan2Flash(void)
{
    int pers_flag;
    EffectMatrix rot_m;
    int curUnused;
    EffectMatrix matrix;
    s16 i;
    int thisUnused;
    LightBulletTask *slot;
    int unused[2];

    slot = (LightBulletTask *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    koudan2FlashModel.model = GetDrawingOfSet(0, koudan2Set);
    for (i = 0; i < 3; i++) {
        matrix.m[2][i] = 0;
        matrix.m[1][i] = 0;
        matrix.m[0][i] = 0;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)&slot->pos, (EffectScratchWork *)matrix.t, &pers_flag);
    matrix.m[2][2] = slot->frame * 800 + 0x1000;
    matrix.m[1][1] = matrix.m[2][2];
    matrix.m[0][0] = matrix.m[1][1];
    PsxRotMatrixYXZ((EffectScratchVector *)&koudan2FlashTurn, (PsxMatrix *)&rot_m);
    PsxMulMatrix((PsxTurnMatrix *)&matrix, (PsxMatrix *)&rot_m);
    PsxSetRotMatrix((PsxTurnMatrix *)&matrix);
    PsxSetTransMatrix((PsxMatrixNode *)&matrix);
    PsxSetFarColour(0, 0, 0);
    koudan2FlashModel.fade = slot->frame * 256;
    koudan2PacketPointer = DrawEffectModel(&koudan2FlashModel, battleOrderingTable + 112, 12, koudan2PacketPointer);
    if (battlePaused) {
        return;
    }
    slot->frame++;
    if (slot->frame == 15) {
        slot->state = 0xffff;
    }
}
