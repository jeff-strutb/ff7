#include "game.h"

/* WHAT IT DOES: Loads the sprites for the spell Demi.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the flying ball, the dark ball and the electric sprite with its three pictures from
 *      the folder of the spell with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the effect is loaded. */
/* @implements 0x005B5690 ff7 LoadDemiEffect */
void LoadDemiEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !demiSet) {
        myDrawingCount = 5;
        drawings = demiFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("MAGIC/GRAV1", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&demiSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Demi on the targets.
 * HOW: Loads the sprites if needed and starts one target every 8 frames.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005B5720 ff7 StartDemiEffect */
void StartDemiEffect(int targets, int user)
{
    LoadDemiEffect();
    ForEachTarget(targets, user, 8, (int)StartDemiOnTarget);
}

/* WHAT IT DOES: Lets a ball of Demi fly from the caster to one target.
 * HOW: The way from the middle of the caster to the middle of the target is cut into 24 steps.
 *      A sound plays at the caster.
 * Entry: the target and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005B5741 ff7 StartDemiOnTarget */
void StartDemiOnTarget(int target, int user)
{
    MovingEffectTask *ball;

    ball = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunDemi)];
    GetActorBonePosition(user, battleActorStates[user].centerPart, (PointWork *)((int)ball + 4));
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)ball + 12));
    ball->stepX = (ball->stepX - ball->x) / 24;
    ball->stepY = (ball->stepY - ball->y) / 24;
    ball->stepZ = (ball->stepZ - ball->z) / 24;
    ball->valueD = target;
    PlayEffectSound(32, GetSoundPan((EffectScratchVector *)(user * 0x1aec + (int)&battleActorStates[0].x)), 80);
}

/* WHAT IT DOES: Moves the ball of Demi and shows the hit when it arrives.
 * HOW: Three steps a frame, and a picture stays behind at each: they start on frames 2, 1 and
 *      0, so that the trail is even. After 8 frames the electric sprite and the dark ball start
 *      at the target, the hit shows, a sound plays and the task ends. It halts while the battle
 *      is paused.
 * Entry: none; reads the running effect task, which holds the place, the step and the target.
 * Exit: nothing. */
/* @implements 0x005B5839 ff7 RunDemi */
void RunDemi(void)
{
    ShownEffectTask *part;
    int spare;
    MovingEffectTask *flight;

    flight = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawDemiTrail)];
    *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)flight + 4);
    part->frame = 2;
    flight->x += flight->stepX;
    flight->y += flight->stepY;
    flight->z += flight->stepZ;
    part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawDemiTrail)];
    *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)flight + 4);
    part->frame = 1;
    flight->x += flight->stepX;
    flight->y += flight->stepY;
    flight->z += flight->stepZ;
    part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawDemiTrail)];
    *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)flight + 4);
    flight->x += flight->stepX;
    flight->y += flight->stepY;
    flight->z += flight->stepZ;
    flight->frame++;
    if (flight->frame >= 8) {
        part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawDemiElectricity)];
        *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)flight + 4);
        part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawDemiBall)];
        *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)flight + 4);
        part->valueC = 512;
        part->stepC = 720;
        ShowTargetHit(flight->valueD);
        PlayEffectSound(32, GetSoundPan((EffectScratchVector *)(flight->valueD * 0x1aec + (int)&battleActorStates[0].x)), 30);
        flight->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one picture of the trail of Demi's ball.
 * HOW: The animation moves on by 3 frames at a time and ends after frame 4. Nothing is drawn
 *      behind the camera.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B5A8E ff7 DrawDemiTrail */
void DrawDemiTrail(void)
{
    PsxTurnMatrix *billboard;
    EffectTask *trail;

    trail = &effectTasks[currentEffectTask];
    demiTrailAnimation = GetSecondOfSet(0, demiSet);
    demiTrailTexture = GetSpriteOfSet(0, demiSet);
    demiTrailFrame = trail->frame;
    billboard = PlaceScaledBillboard((EffectScratchVector *)((int)trail + 4), 0x800, 0);
    if (billboard->transZ > 0) {
        demiPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&demiTrailAnimation, battleOrderingTable + 112, 12, demiPacketPointer);
    }
    if (!battlePaused) {
        trail->frame += 3;
        if (trail->frame >= 5) {
            trail->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the dark ball of Demi that swells over the target and shrinks again.
 * HOW: Its size grows by a step that gets 40 smaller each frame, for 36 frames. The bigger it
 *      is, the nearer to the camera it is drawn. Nothing is drawn behind the camera.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B5B5C ff7 DrawDemiBall */
void DrawDemiBall(void)
{
    PsxTurnMatrix *matrix;
    ShownEffectTask *ball;

    ball = (ShownEffectTask *)&effectTasks[currentEffectTask];
    demiBallAnimation = GetSecondOfSet(1, demiSet);
    demiBallTexture = GetSpriteOfSet(1, demiSet);
    matrix = PlaceScaledBillboard((EffectScratchVector *)((int)ball + 4), ball->valueC, -(ball->valueC >> 4));
    if (matrix->transZ > 0) {
        demiPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&demiBallAnimation, battleOrderingTable + 112, 12, demiPacketPointer);
    }
    if (!battlePaused) {
        ball->valueC += ball->stepC;
        ball->stepC -= 40;
        ball->frame++;
        if (ball->frame >= 36) {
            ball->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the electric sprite round the dark ball of Demi.
 * HOW: 12 frames, shown three times. Its three pictures are put into the animation each time.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B5C51 ff7 DrawDemiElectricity */
void DrawDemiElectricity(void)
{
    EffectTask *electricity;

    electricity = &effectTasks[currentEffectTask];
    demiElectricFrame = electricity->frame % 12;
    demiElectricAnimation = GetSecondOfSet(2, demiSet);
    demiElectricTexture = GetSpriteOfSet(2, demiSet);
    if (demiElectricAnimation) {
        demiElectricAnimation->cornerStore = (PictureCorner *)GetSpriteOfSet(2, demiSet);
        *(int *)((char *)demiElectricAnimation + 36) = (int)GetSpriteOfSet(3, demiSet);
        *(int *)((char *)demiElectricAnimation + 40) = (int)GetSpriteOfSet(4, demiSet);
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)electricity + 4), 0x1000, -200);
    demiPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&demiElectricAnimation, battleOrderingTable + 112, 12, demiPacketPointer);
    if (!battlePaused) {
        electricity->frame++;
        if (electricity->frame >= 36) {
            electricity->state = 0xffff;
        }
    }
}
