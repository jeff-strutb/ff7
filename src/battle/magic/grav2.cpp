#include "game.h"

/* WHAT IT DOES: Loads the sprites for the spell Demi2.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the flying ball, the electric sprite with its three pictures and the picture of the
 *      balls from the folder of the spell with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the effect is loaded. */
/* @implements 0x005AA880 ff7 LoadDemi2Effect */
void LoadDemi2Effect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !demi2Set) {
        myDrawingCount = 5;
        drawings = demi2Files;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("MAGIC/GRAV2", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&demi2Set, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Demi2 on the targets.
 * HOW: Loads the sprites if needed and starts one target every 8 frames.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005AA910 ff7 StartDemi2Effect */
void StartDemi2Effect(int targets, int user)
{
    LoadDemi2Effect();
    ForEachTarget(targets, user, 8, (int)StartDemi2OnTarget);
}

/* WHAT IT DOES: Starts Demi2 on one actor.
 * HOW: Keeps the target and the caster in the task.
 * Entry: the target and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005AA931 ff7 StartDemi2OnTarget */
void StartDemi2OnTarget(s16 target, s16 user)
{
    EffectTask *effect;

    effect = &effectTasks[StartEffectTask((int)RunDemi2)];
    effect->x = target;
    effect->y = user;
}

/* WHAT IT DOES: Leads the spell Demi2 on one target: a ball flies there and a ball of gravity
 *      opens.
 * HOW: On frame 0 the ball leaves the caster and needs 8 frames. On frame 8 the big ball, two
 *      rings at right angles and the electric sprite start at the target, the hit shows and the
 *      task ends. All of them are brought nearer to the camera by the radius of the target's
 *      body. It halts while the battle is paused.
 * Entry: none; reads the running effect task, whose x holds the target and whose y holds the
 *        caster.
 * Exit: nothing. */
/* @implements 0x005AA96A ff7 RunDemi2 */
void RunDemi2(void)
{
    MovingEffectTask *curPart;
    EffectTask *effect;
    s16 myTargetPlace[2];
    s16 targetZ;

    effect = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!effect->frame) {
            curPart = (MovingEffectTask *)&effectTasks[StartEffectTask((int)MoveDemi2Flight)];
            GetActorBonePosition(effect->y, battleActorStates[effect->y].centerPart, (PointWork *)((int)curPart + 8));
            GetActorBonePosition(effect->x, battleActorStates[effect->x].centerPart, (PointWork *)myTargetPlace);
            curPart->stepZ = (myTargetPlace[0] - curPart->z) / 8;
            curPart->valueB = (myTargetPlace[1] - curPart->valueA) / 8;
            curPart->valueC = (targetZ - curPart->stepX) / 8;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)curPart + 8)), 80);
        }
        if (effect->frame == 8) {
            curPart = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDemi2Ball)];
            GetActorBonePosition(effect->x, battleActorStates[effect->x].centerPart, (PointWork *)((int)curPart + 8));
            curPart->valueD = -battleActorStates[effect->x].bodyRadius;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)curPart + 8)), 75);
        }
        if (effect->frame == 8) {
            GetActorBonePosition(effect->x, battleActorStates[effect->x].centerPart, (PointWork *)myTargetPlace);
            curPart = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDemi2Ring)];
            *(Block8 *)((char *)curPart + 8) = *(Block8 *)myTargetPlace;
            curPart->valueD = -battleActorStates[effect->x].bodyRadius;
            curPart->valueC = 0;
            curPart->valueB = 0;
            curPart->stepZ = 0;
            curPart = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDemi2Ring)];
            *(Block8 *)((char *)curPart + 8) = *(Block8 *)myTargetPlace;
            curPart->valueD = -battleActorStates[effect->x].bodyRadius;
            curPart->stepZ = 0;
            curPart->valueB = 0x400;
            curPart->valueC = 0;
        }
        if (effect->frame == 8) {
            curPart = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDemi2Electricity)];
            GetActorBonePosition(effect->x, battleActorStates[effect->x].centerPart, (PointWork *)((int)curPart + 8));
            curPart->valueD = -battleActorStates[effect->x].bodyRadius;
        }
        if (effect->frame == 8) {
            ShowTargetHit(effect->x);
        }
        if (effect->frame >= 8) {
            effect->state = 0xffff;
        }
        effect->frame++;
    }
}

/* WHAT IT DOES: Moves the ball of Demi2 from the caster to the target.
 * HOW: One step a frame for 8 frames; a picture of the trail starts at each place. It halts
 *      while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005AACCC ff7 MoveDemi2Flight */
void MoveDemi2Flight(void)
{
    int part;
    MovingEffectTask *flight;

    flight = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        flight->z += flight->stepZ;
        flight->valueA += flight->valueB;
        flight->stepX += flight->valueC;
        part = StartEffectTask((int)DrawDemi2Trail) * 32 + (int)&effectTasks[0].state;
        *(Block8 *)((char *)part + 8) = *(Block8 *)((char *)flight + 8);
        flight->frame++;
        if (flight->frame >= 8) {
            flight->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one picture of the trail of Demi2's ball.
 * HOW: A sprite of 5 frames that faces the camera. Nothing is drawn behind the camera.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005AAD8C ff7 DrawDemi2Trail */
void DrawDemi2Trail(void)
{
    PsxTurnMatrix *billboard;
    EffectTask *trail;

    trail = &effectTasks[currentEffectTask];
    demi2TrailAnimation = GetSecondOfSet(0, demi2Set);
    demi2TrailTexture = GetSpriteOfSet(0, demi2Set);
    billboard = PlaceScaledBillboard((EffectScratchVector *)((int)trail + 8), 0xd00, 0);
    if (billboard->transZ > 0) {
        demi2TrailFrame = trail->frame;
        demi2PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&demi2TrailAnimation, battleOrderingTable + 112, 12, demi2PacketPointer);
    }
    if (!battlePaused) {
        trail->frame++;
        if (trail->frame >= 5) {
            trail->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ball of Demi2 that closes on the target.
 * HOW: It shrinks from three times its size to nothing in 40 frames and gets brighter in the
 *      first 20. Nothing is drawn behind the camera.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005AAE59 ff7 DrawDemi2Ball */
void DrawDemi2Ball(void)
{
    PsxTurnMatrix *matrix;
    ShownEffectTask *ball;
    int age;
    int size;

    ball = (ShownEffectTask *)&effectTasks[currentEffectTask];
    size = ball->frame * -0x3000 / 40 + 0x3000;
    age = ball->frame;
    if (age < 20) {
        demi2BallBlue = age * 128 / 20;
        demi2BallGreen = demi2BallBlue;
        demi2BallRed = demi2BallGreen;
    } else {
        age -= 20;
        if (age < 20) {
            demi2BallBlue = 128;
            demi2BallGreen = demi2BallBlue;
            demi2BallRed = demi2BallGreen;
        } else {
            ball->state = 0xffff;
            return;
        }
    }
    demi2BallTexture = GetSpriteOfSet(4, demi2Set);
    matrix = PlaceScaledBillboard((EffectScratchVector *)((int)ball + 8), size, ball->valueD);
    if (matrix->transZ > 0) {
        demi2PacketPointer = DrawEffectSprite((SpriteRectRequest *)demi2BallRequest, battleOrderingTable + 112, 12, demi2PacketPointer);
    }
    if (!battlePaused) {
        ball->frame++;
    }
}

/* WHAT IT DOES: Draws a ring of 16 small balls that turns round the target of Demi2.
 * HOW: The ring has a radius of 500 and turns about all three axes. It lights up in 5 frames,
 *      stays for 15 and fades in 5.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005AAF88 ff7 DrawDemi2Ring */
void DrawDemi2Ring(void)
{
    int matrix[8];
    int i;
    MovingEffectTask *effect;
    s16 place[2];
    s16 placeZ;
    int theAge;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    theAge = effect->frame;
    if (theAge < 5) {
        demi2RingBlue = theAge * 128 / 5;
        demi2RingGreen = demi2RingBlue;
        demi2RingRed = demi2RingGreen;
    } else {
        theAge -= 5;
        if (theAge < 15) {
            demi2RingBlue = 128;
            demi2RingGreen = demi2RingBlue;
            demi2RingRed = demi2RingGreen;
        } else {
            theAge -= 15;
            if (theAge < 5) {
                demi2RingBlue = theAge * -128 / 5 + 128;
                demi2RingGreen = demi2RingBlue;
                demi2RingRed = demi2RingGreen;
            } else {
                effect->state = 0xffff;
                return;
            }
        }
    }
    demi2RingTexture = GetSpriteOfSet(4, demi2Set);
    for (i = 0; i < 16; i++) {
        place[0] = PsxSin((i << 12) / 16) * 500 >> 12;
        place[1] = PsxCos((i << 12) / 16) * 500 >> 12;
        placeZ = 0;
        PsxRotMatrixYXZ((EffectScratchVector *)((int)effect + 16), (PsxMatrix *)matrix);
        PsxApplyMatrixSV((PsxMatrix *)matrix, (EffectScratchVector *)place, (PointWork *)place);
        place[0] += effect->z;
        place[1] += effect->valueA;
        placeZ += effect->stepX;
        PlaceScaledBillboard((EffectScratchVector *)place, 0x600, effect->valueD);
        demi2PacketPointer = DrawEffectSprite((SpriteRectRequest *)demi2RingRequest, battleOrderingTable + 112, 12, demi2PacketPointer);
    }
    if (!battlePaused) {
        effect->stepZ += 80;
        effect->valueB += 64;
        effect->valueC += 80;
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws the electric sprite round the target of Demi2.
 * HOW: Twice its size, 12 frames in a loop. It lights up in 5 frames, stays for 35 and fades in
 *      5. Its three pictures are put into the animation each time.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005AB1C5 ff7 DrawDemi2Electricity */
void DrawDemi2Electricity(void)
{
    ShownEffectTask *electricity;
    int age;

    electricity = (ShownEffectTask *)&effectTasks[currentEffectTask];
    age = electricity->frame;
    if (age < 5) {
        demi2ElectricBlue = age * 128 / 5;
        demi2ElectricGreen = demi2ElectricBlue;
        demi2ElectricRed = demi2ElectricGreen;
    } else {
        age -= 5;
        if (age < 35) {
            demi2ElectricBlue = 128;
            demi2ElectricGreen = demi2ElectricBlue;
            demi2ElectricRed = demi2ElectricGreen;
        } else {
            age -= 35;
            if (age < 5) {
                demi2ElectricBlue = age * -128 / 5 + 128;
                demi2ElectricGreen = demi2ElectricBlue;
                demi2ElectricRed = demi2ElectricGreen;
            } else {
                electricity->state = 0xffff;
                return;
            }
        }
    }
    demi2ElectricAnimation = GetSecondOfSet(1, demi2Set);
    demi2ElectricTexture = GetSpriteOfSet(1, demi2Set);
    if (demi2ElectricAnimation) {
        demi2ElectricAnimation->cornerStore = (PictureCorner *)GetSpriteOfSet(1, demi2Set);
        *(int *)((char *)demi2ElectricAnimation + 36) = (int)GetSpriteOfSet(2, demi2Set);
        *(int *)((char *)demi2ElectricAnimation + 40) = (int)GetSpriteOfSet(3, demi2Set);
    }
    demi2ElectricFrame = electricity->frame % 12;
    PlaceScaledBillboard((EffectScratchVector *)((int)electricity + 8), 0x2000, electricity->valueD);
    demi2PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&demi2ElectricAnimation, battleOrderingTable + 112, 12, demi2PacketPointer);
    if (!battlePaused) {
        electricity->frame++;
    }
}
