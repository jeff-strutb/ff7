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
extern SpriteFrameRequest koudan1BallSprite;
/* The model of the flash, and the angles it is turned by. */
extern ModelDrawRequest koudan1FlashModel;
extern EffectVector koudan1FlashTurn;
void DrawKoudan1Flash(void);

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named
 *      KOUDAN1, light bullet, unless they are there already.
 * HOW: Asks for the 18 files of the folder SPECIAL/KOUDAN1 with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x0052CAB0 ff7 LoadKoudan1Drawings */
void LoadKoudan1Drawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !koudan1Set) {
        fileCount = 18;
        drawings = koudan1Files;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/KOUDAN1", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&koudan1Set, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that shoots a ball of light at its
 *      target. The game's name for its files is KOUDAN1, light bullet.
 * HOW: Only calls the next routine.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0052CB40 ff7 StartKoudan1Effect */
void StartKoudan1Effect(int targets, int attacker)
{
    StartKoudan1Targets(targets, attacker);
}

/* WHAT IT DOES: Starts the Koudan1 attack on all its targets.
 * HOW: Loads the drawings, starts the effect on each target with 4 frames between them and
 *      plays sound 392 where the attacker stands.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0052CB55 ff7 StartKoudan1Targets */
void StartKoudan1Targets(int targets, int attacker)
{
    LoadKoudan1Drawings();
    ForEachTarget(targets, attacker, 4, (int)StartKoudan1OnTarget);
    PlayBattleSoundAtActor(392, attacker, 64);
}

/* WHAT IT DOES: Starts the ball of light of the Koudan1 attack for one target.
 * HOW: The task gets the place of the attacker's ninth attach part, the middle of the target
 *      and its number.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0052CB8A ff7 StartKoudan1OnTarget */
void StartKoudan1OnTarget(int victim, int attacker)
{
    EffectTask *started;

    started = &effectTasks[StartEffectTask((int)RunKoudan1)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart8, (PointWork *)((int)started + 4));
    GetActorBonePosition(victim, battleActorStates[victim].centerPart, (PointWork *)((int)started + 12));
    started->target = victim;
}

/* WHAT IT DOES: Runs the Koudan1 attack on one target frame by frame.
 * HOW: Frame 0 sends off the ball, which takes 20 frames. On frame 20 the target is hit and a
 *      flash starts with sound 393. From frame 19 to 27 three sparks a frame appear round the
 *      target, one of each kind. Ends after 40 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052CC00 ff7 RunKoudan1 */
void RunKoudan1(void)
{
    int curUnused[11];
    MovingEffectTask *child;
    int notUsed;
    s16 i;
    int spare[2];
    MovingEffectTask *current;
    int unused[4];

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!current->frame) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKoudan1Ball)];
            child->x = current->x;
            child->y = current->y;
            child->z = current->z;
            child->stepX = (current->stepX - current->x) / 20;
            child->stepY = (current->stepY - current->y) / 20;
            child->stepZ = (current->stepZ - current->z) / 20;
        }
        if (current->frame == 20) {
            ShowTargetHit(current->target);
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKoudan1Flash)];
            GetActorBonePosition(current->target, battleActorStates[current->target].centerPart, (PointWork *)((int)child + 4));
            PlayBattleSoundAtActor(393, current->target, 64);
        }
        if (current->frame > 18 && current->frame < 28) {
            for (i = 0; i < 3; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKoudan1Spark)];
                GetActorBonePosition(current->target, battleActorStates[current->target].centerPart, (PointWork *)((int)child + 4));
                child->x += rand() % 0x640 - 800;
                child->y += rand() % 0x640 - 800;
                child->z += rand() % 0x640 - 800;
                child->stepD = i;
            }
        }
        current->frame++;
        if (current->frame == 40) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one spark at the target of the Koudan1 attack.
 * HOW: Shows one of three animations, 15 to 17, at twice its size and ends after the last
 *      frame. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052CE85 ff7 DrawKoudan1Spark */
void DrawKoudan1Spark(void)
{
    int firstDrawing;
    int drawingB;
    int thirdDrawing;
    EffectTask *oneTask;

    oneTask = &effectTasks[currentEffectTask];
    firstDrawing = 15;
    drawingB = 16;
    thirdDrawing = 17;
    PlaceScaledBillboard((EffectScratchVector *)((int)oneTask + 4), 0x2000, 0);
    koudan1SparkFrame = oneTask->frame;
    koudan1SparkSprite = GetSecondOfSet(*(int *)((char *)&firstDrawing + oneTask->pictureIndex * 4), koudan1Set);
    koudan1SparkTexture = GetSpriteOfSet(*(int *)((char *)&firstDrawing + oneTask->pictureIndex * 4), koudan1Set);
    koudan1PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&koudan1SparkSprite, battleOrderingTable + 112, 12, koudan1PacketPointer);
    if (!battlePaused && koudan1SparkSprite) {
        oneTask->frame++;
        if (oneTask->frame >= koudan1SparkSprite->kind->frameCount) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ball of the Koudan1 attack with its parts and moves it on.
 * HOW: Eleven parts are drawn, each by its own case. A twelfth case is there and not reached.
 *      Part i stands at (6 - i) sixths of the place, so the last ones are past the origin. Each
 *      part is one picture, the second has two more and its first one swings in size. Then the
 *      place moves by its step, and the slot is freed at frame 20. Stands still while the
 *      battle is paused.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0052CF80 ff7 DrawKoudan1Ball */
void DrawKoudan1Ball(void)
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
            koudan1BallSprite.animation = GetSecondOfSet(1, koudan1Set);
            koudan1BallSprite.texture = GetSpriteOfSet(1, koudan1Set);
            PlaceScaledBillboard((EffectScratchVector *)point, 0x1000, 0);
            koudan1PacketPointer = DrawEffectSpriteFrame(&koudan1BallSprite, battleOrderingTable + 112, 12, koudan1PacketPointer);
            break;
        case 1:
            koudan1BallSprite.animation = GetSecondOfSet(2, koudan1Set);
            koudan1BallSprite.texture = GetSpriteOfSet(2, koudan1Set);
            PlaceScaledBillboard((EffectScratchVector *)point, (PsxSin(slot->frame * 0x400) * 0x800 >> 12) + 0x2000, 0);
            koudan1PacketPointer = DrawEffectSpriteFrame(&koudan1BallSprite, battleOrderingTable + 112, 12, koudan1PacketPointer);
            koudan1BallSprite.animation = GetSecondOfSet(3, koudan1Set);
            koudan1BallSprite.texture = GetSpriteOfSet(3, koudan1Set);
            PlaceScaledBillboard((EffectScratchVector *)point, 0x1000, 0);
            koudan1PacketPointer = DrawEffectSpriteFrame(&koudan1BallSprite, battleOrderingTable + 112, 12, koudan1PacketPointer);
            koudan1BallSprite.animation = GetSecondOfSet(4, koudan1Set);
            koudan1BallSprite.texture = GetSpriteOfSet(4, koudan1Set);
            PlaceScaledBillboard((EffectScratchVector *)point, 0x1000, 0);
            koudan1PacketPointer = DrawEffectSpriteFrame(&koudan1BallSprite, battleOrderingTable + 112, 12, koudan1PacketPointer);
            break;
        case 2:
            koudan1BallSprite.animation = GetSecondOfSet(5, koudan1Set);
            koudan1BallSprite.texture = GetSpriteOfSet(5, koudan1Set);
            PlaceScaledBillboard((EffectScratchVector *)point, 0x1000, 0);
            koudan1PacketPointer = DrawEffectSpriteFrame(&koudan1BallSprite, battleOrderingTable + 112, 12, koudan1PacketPointer);
            break;
        case 3:
            koudan1BallSprite.animation = GetSecondOfSet(6, koudan1Set);
            koudan1BallSprite.texture = GetSpriteOfSet(6, koudan1Set);
            PlaceScaledBillboard((EffectScratchVector *)point, 0x1000, 0);
            koudan1PacketPointer = DrawEffectSpriteFrame(&koudan1BallSprite, battleOrderingTable + 112, 12, koudan1PacketPointer);
            break;
        case 4:
            koudan1BallSprite.animation = GetSecondOfSet(7, koudan1Set);
            koudan1BallSprite.texture = GetSpriteOfSet(7, koudan1Set);
            PlaceScaledBillboard((EffectScratchVector *)point, 0x1000, 0);
            koudan1PacketPointer = DrawEffectSpriteFrame(&koudan1BallSprite, battleOrderingTable + 112, 12, koudan1PacketPointer);
            break;
        case 5:
            koudan1BallSprite.animation = GetSecondOfSet(8, koudan1Set);
            koudan1BallSprite.texture = GetSpriteOfSet(8, koudan1Set);
            PlaceScaledBillboard((EffectScratchVector *)point, 0x1000, 0);
            koudan1PacketPointer = DrawEffectSpriteFrame(&koudan1BallSprite, battleOrderingTable + 112, 12, koudan1PacketPointer);
            break;
        case 6:
            koudan1BallSprite.animation = GetSecondOfSet(9, koudan1Set);
            koudan1BallSprite.texture = GetSpriteOfSet(9, koudan1Set);
            PlaceScaledBillboard((EffectScratchVector *)point, 0x1000, 0);
            koudan1PacketPointer = DrawEffectSpriteFrame(&koudan1BallSprite, battleOrderingTable + 112, 12, koudan1PacketPointer);
            break;
        case 7:
            koudan1BallSprite.animation = GetSecondOfSet(10, koudan1Set);
            koudan1BallSprite.texture = GetSpriteOfSet(10, koudan1Set);
            PlaceScaledBillboard((EffectScratchVector *)point, 0x1000, 0);
            koudan1PacketPointer = DrawEffectSpriteFrame(&koudan1BallSprite, battleOrderingTable + 112, 12, koudan1PacketPointer);
            break;
        case 8:
            koudan1BallSprite.animation = GetSecondOfSet(11, koudan1Set);
            koudan1BallSprite.texture = GetSpriteOfSet(11, koudan1Set);
            PlaceScaledBillboard((EffectScratchVector *)point, 0x1000, 0);
            koudan1PacketPointer = DrawEffectSpriteFrame(&koudan1BallSprite, battleOrderingTable + 112, 12, koudan1PacketPointer);
            break;
        case 9:
            koudan1BallSprite.animation = GetSecondOfSet(12, koudan1Set);
            koudan1BallSprite.texture = GetSpriteOfSet(12, koudan1Set);
            PlaceScaledBillboard((EffectScratchVector *)point, 0x1000, 0);
            koudan1PacketPointer = DrawEffectSpriteFrame(&koudan1BallSprite, battleOrderingTable + 112, 12, koudan1PacketPointer);
            break;
        case 10:
            koudan1BallSprite.animation = GetSecondOfSet(13, koudan1Set);
            koudan1BallSprite.texture = GetSpriteOfSet(13, koudan1Set);
            PlaceScaledBillboard((EffectScratchVector *)point, 0x1000, 0);
            koudan1PacketPointer = DrawEffectSpriteFrame(&koudan1BallSprite, battleOrderingTable + 112, 12, koudan1PacketPointer);
            break;
        case 11:
            koudan1BallSprite.animation = GetSecondOfSet(14, koudan1Set);
            koudan1BallSprite.texture = GetSpriteOfSet(14, koudan1Set);
            PlaceScaledBillboard((EffectScratchVector *)point, 0x1000, 0);
            koudan1PacketPointer = DrawEffectSpriteFrame(&koudan1BallSprite, battleOrderingTable + 112, 12, koudan1PacketPointer);
        }
    }
    if (battlePaused) {
        return;
    }
    slot->pos.x += slot->step.x;
    slot->pos.y += slot->step.y;
    slot->pos.z += slot->step.z;
    slot->frame++;
    if (slot->frame == 20) {
        slot->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws the flash of the Koudan1 attack.
 * HOW: A model that always faces the viewer: the place is projected, the matrix is cleared but
 *      for a size that grows by 800 for each frame from 4096, and a turn is multiplied in. The
 *      fade of the model follows the frame number, and the slot is freed at frame 15. Stands
 *      still while the battle is paused.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0052D697 ff7 DrawKoudan1Flash */
void DrawKoudan1Flash(void)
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
    koudan1FlashModel.model = GetDrawingOfSet(0, koudan1Set);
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
    PsxRotMatrixYXZ((EffectScratchVector *)&koudan1FlashTurn, (PsxMatrix *)&rot_m);
    PsxMulMatrix((PsxTurnMatrix *)&matrix, (PsxMatrix *)&rot_m);
    PsxSetRotMatrix((PsxTurnMatrix *)&matrix);
    PsxSetTransMatrix((PsxMatrixNode *)&matrix);
    PsxSetFarColour(0, 0, 0);
    koudan1FlashModel.fade = slot->frame * 256;
    koudan1PacketPointer = DrawEffectModel(&koudan1FlashModel, battleOrderingTable + 112, 12, koudan1PacketPointer);
    if (battlePaused) {
        return;
    }
    slot->frame++;
    if (slot->frame == 15) {
        slot->state = 0xffff;
    }
}
