#include "game.h"

/* WHAT IT DOES: Starts the effect of a Tranquilizer.
 * HOW: Hands its values on. One attack of the enemies has the same effect.
 * Entry: the target mask and the actor that acts.
 * Exit: nothing; the effect is started. */
/* @implements 0x005D6DE0 ff7 StartTranquilizerEffect */
void StartTranquilizerEffect(int targets, int actor)
{
    StartTranquilizerTargets(targets, actor);
}

/* WHAT IT DOES: Starts the falling pictures of a Tranquilizer on every target at once and plays
 *      the sound.
 * HOW: The sound comes from the side of the middle of the targets.
 * Entry: the target mask and the actor that acts.
 * Exit: nothing; the tasks are started. */
/* @implements 0x005D6DF5 ff7 StartTranquilizerTargets */
void StartTranquilizerTargets(int targets, int actor)
{
    ForEachTarget(targets, actor, 0, (int)StartTranquilizerFall);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 286);
}

/* WHAT IT DOES: Starts the falling pictures of a Tranquilizer over one target.
 * HOW: Keeps the target in the first word of the task and the place of its middle behind it.
 * Entry: the target.
 * Exit: nothing; the task is started. */
/* @implements 0x005D6E2D ff7 StartTranquilizerFall */
void StartTranquilizerFall(int target)
{
    s16 *task;

    task = (s16 *)(StartEffectTask((int)DropTranquilizerFlakes) * 32 + (int)&effectTasks[0].state);
    *task = target;
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)task + 4));
}

/* WHAT IT DOES: Lets three pictures a frame fall on a target, for 30 frames.
 * HOW: Each starts about 2,000 above the ground, at a random place within 1,000 of the target,
 *      and with a random first picture. Then the target is told that it was hit.
 * Entry: none; works on the running task.
 * Exit: nothing; the task and new tasks are changed. */
/* @implements 0x005D6E7E ff7 DropTranquilizerFlakes */
void DropTranquilizerFlakes(void)
{
    ShownEffectTask *newTask;
    EffectScratchWork *notUsed;
    int i;
    EffectTask *shower;
    int distance;
    int oneAngle;

    shower = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        notUsed = (EffectScratchWork *)GetScratchpad(0);
        if (shower->frame < 30) {
            for (i = 0; i < 3; i++) {
                newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)MoveTranquilizerFlake)];
                oneAngle = rand() & 0xfff;
                distance = rand() % 1000;
                newTask->x = shower->x + (PsxSin(oneAngle) * distance >> 12);
                newTask->y = rand() % 100 - 0x834;
                newTask->z = shower->z + (PsxCos(oneAngle) * distance >> 12);
                newTask->stepY = 100;
                newTask->valueC = 0x1000;
                newTask->state = rand() & 7;
            }
        } else {
            ShowTargetHit(shower->state);
            shower->state = 0xffff;
        }
        shower->frame++;
    }
}

/* WHAT IT DOES: Draws one falling picture of a Tranquilizer and moves it on.
 * HOW: Grows brighter in the first five frames. Eight pictures follow each other. It falls at a
 *      steady speed and ends below the ground.
 * Entry: none; works on the running task.
 * Exit: nothing; the picture is drawn and moved. */
/* @implements 0x005D6FCF ff7 MoveTranquilizerFlake */
void MoveTranquilizerFlake(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    tranquilizerSpriteTexture = GetBattleTexture(1, battleResources);
    if (task->frame < 5) {
        tranquilizerSpriteBlue = task->frame * 128 / 5;
        tranquilizerSpriteGreen = tranquilizerSpriteBlue;
        *(u8 *)&tranquilizerSpriteColour = tranquilizerSpriteGreen;
    } else {
        tranquilizerSpriteColour = 0x2e808080;
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueC, 0);
    tranquilizerSpriteColumn = (task->frame + task->state & 7) * 32;
    tranquilizerPacketPointer = DrawEffectSprite((SpriteRectRequest *)tranquilizerSprite, battleOrderingTable + 112, 12, tranquilizerPacketPointer);
    if (!battlePaused) {
        task->frame++;
        task->y += task->stepY;
        task->stepY = task->stepY;
        if (task->y > 0) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Starts the effect of limit attack 57, Cait Sith's Mog Dance, with its targets
 *      and its actor.
 * HOW: Hands its values on.
 * Entry: the target mask and the actor that acts.
 * Exit: always 0. */
/* @implements 0x005D70F0 ff7 StartLimitEffect57 */
int StartLimitEffect57(int targets, int actor)
{
    StartMogDanceTasks(targets, actor);
    return 0;
}

/* WHAT IT DOES: Starts the sparkles that heal the targets of the Mog Dance.
 * HOW: Starts them on every target, with a pause of 10 frames between them when there are five
 *      or more, and plays sound 8 on a channel of its own.
 * Entry: the target mask and the actor that acts.
 * Exit: nothing; the tasks are started. */
/* @implements 0x005D7107 ff7 StartMogDanceHealing */
void StartMogDanceHealing(int targets, int actor)
{
    ForEachTarget(targets, actor, CountTargets(targets) < 5 ? 0 : 10, (int)StartMogDanceSparkles);
    PlayEffectSound(41, GetTargetsSoundPan(targets), 8);
}

/* WHAT IT DOES: Starts the sparkles of the Mog Dance on one target.
 * HOW: Makes a task. Row and palette are picked later, for each sparkle anew.
 * Entry: the target.
 * Exit: nothing; the task is started. */
/* @implements 0x005D7156 ff7 StartMogDanceSparkles */
void StartMogDanceSparkles(s16 target)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)ThrowMogDanceSparkles)];
    task->valueB = target;
    task->valueC = 0;
    task->stepC = 58;
}

/* WHAT IT DOES: Throws the coloured sparkles of the Mog Dance around a target for 30 frames.
 * HOW: Makes two sparkles in each frame, each at another body part, moved by up to 250 to any
 *      side, with a random size, one of three pictures and one of five palettes. At the end the
 *      target is told that it was hit.
 * Entry: none; works on the running task.
 * Exit: nothing; the task and new sparkle tasks are changed. */
/* @implements 0x005D7196 ff7 ThrowMogDanceSparkles */
void ThrowMogDanceSparkles(void)
{
    ShownEffectTask *sparkle;
    int index;
    int notUsed;
    ShownEffectTask *shower;

    shower = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!battlePaused) {
        for (index = 0; index < 2; index++) {
            sparkle = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawMogDanceSparkle)];
            shower->valueC = (shower->valueC + (rand() & 3) + 1) % battleActorStates[shower->valueB].partCount;
            GetActorBonePosition(shower->valueB, shower->valueC, (PointWork *)((int)sparkle + 4));
            sparkle->x += rand() % 500 - 250;
            sparkle->y += rand() % 500 - 250;
            sparkle->z += rand() % 500 - 250;
            sparkle->textureRow = rand() % 3 * 32;
            sparkle->stepY = mogDanceSparklePalettes[rand() % 5];
            sparkle->stepZ = (rand() & 0xfff) + 0x1000;
            sparkle->stepC = shower->stepC;
        }
        shower->frame++;
        if (shower->frame >= 30) {
            ShowTargetHit(shower->valueB);
            shower->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one sparkle of the Mog Dance and moves it on.
 * HOW: Draws a picture of 31 by 31 that faces the camera and lies 500 nearer. Each frame shows
 *      the next column. The task ends after nine frames, or eight for the pictures of row 128.
 * Entry: none; works on the running task.
 * Exit: nothing; the sparkle is drawn. */
/* @implements 0x005D7348 ff7 DrawMogDanceSparkle */
void DrawMogDanceSparkle(void)
{
    ShownEffectTask *task;
    ScreenSpriteRequest *sprite;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    sprite = (ScreenSpriteRequest *)GetScratchpad(0);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->stepZ, -500);
    sprite->y = 0xfff0;
    sprite->x = 0xfff0;
    sprite->u = mogDanceSparkleColumns[task->frame];
    sprite->v = task->textureRow;
    sprite->width = 31;
    sprite->height = 31;
    sprite->texturePage = task->stepC;
    sprite->palette = task->stepY;
    sprite->colour = 0x2e808080;
    sprite->texture = (int)GetBattleTexture(1, battleResources);
    effectPacketPointer = DrawEffectSprite((SpriteRectRequest *)sprite, battleOrderingTable + 112, 12, effectPacketPointer);
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= (task->textureRow != 128) + 8) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Starts the tasks of the Mog Dance and notes its targets and its actor.
 * HOW: One task changes the packet buffers, another sets the scene in the next frame.
 * Entry: the target mask and the actor that acts.
 * Exit: nothing; the tasks are started. */
/* @implements 0x005D7471 ff7 StartMogDanceTasks */
void StartMogDanceTasks(int targets, int actor)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)PlaceMogDance);
    mogDanceTargets = targets;
    mogDanceActor = actor;
}

/* WHAT IT DOES: Finds the place for the dancing moogle and starts the dance.
 * HOW: The place is 900 along z from the middle of the targets; the side depends on whether the
 *      actor is turned by half a circle. The task then ends itself.
 * Entry: none; works on the running task.
 * Exit: nothing; the task of the dance is started. */
/* @implements 0x005D74B2 ff7 PlaceMogDance */
void PlaceMogDance(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = &effectTasks[StartEffectTask((int)RunMogDance)];
    GetTargetsCentre(mogDanceTargets, (PointWork *)((int)task + 4));
    task->stepX = battleActorStates[mogDanceActor].turnY;
    if (task->stepX == 0x800) {
        task->z += 900;
    } else {
        task->z -= 900;
    }
}

/* WHAT IT DOES: Runs the Mog Dance frame by frame.
 * HOW: Frame 6 shows the moogle, with a turn of half a circle against the actor. Five steps
 *      between frame 21 and 50 have a sound, frame 36 turns it round, frame 48 starts the
 *      healing and frame 50 takes it away.
 * Entry: none; works on the running task.
 * Exit: nothing; the task and messages to the battle are changed. */
/* @implements 0x005D7556 ff7 RunMogDance */
void RunMogDance(void)
{
    EffectTask *task;
    int notUsed;
    ImpactRecord *message;

    if (battlePaused) {
    } else {
        task = &effectTasks[currentEffectTask];
        if (task->frame == 6) {
            message = NewEffectMessage(1);
            *(Block8 *)((char *)message + 4) = *(Block8 *)((char *)task + 4);
            message->angle = task->stepX + 0x800;
        }
        if (task->frame == 21 || (task->frame == 29 || (task->frame == 37 || (task->frame == 44 || task->frame == 50)))) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 611);
        }
        if (task->frame == 36) {
            effectCreatureTurnY += 0x800;
        }
        if (task->frame == 50) {
            NewEffectMessage(2);
            task->state = 0xffff;
        }
        if (task->frame == 48) {
            StartMogDanceHealing(mogDanceTargets, mogDanceActor);
        }
        task->frame++;
    }
}
