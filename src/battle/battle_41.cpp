#include "game.h"

/* WHAT IT DOES: Starts the effect of Cure and of a Potion.
 * HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there
 *      are five or more, and plays sound 6 from the side of their middle.
 * Entry: the target mask and the actor that acts.
 * Exit: nothing; the tasks are started. */
/* @implements 0x005D4300 ff7 StartCureEffect */
void StartCureEffect(int targets, int actor)
{
    ForEachTarget(targets, actor, CountTargets(targets) < 5 ? 0 : 10, (int)StartCureSparkles);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 6);
}

/* WHAT IT DOES: Starts the sparkles of Cure on one target.
 * HOW: Makes a task and gives it the row and the palette of the picture. The routine that
 *      throws the sparkles is shared by the healing effects.
 * Entry: the target.
 * Exit: nothing; the task is started. */
/* @implements 0x005D434F ff7 StartCureSparkles */
void StartCureSparkles(s16 target)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)ThrowHealSparkles)];
    task->valueB = target;
    task->valueC = 0;
    task->textureRow = 0;
    task->stepY = 0x7807;
    task->stepC = 58;
}

/* WHAT IT DOES: Throws the sparkles of the healing effects around a target for 30 frames.
 * HOW: Makes two sparkles in each frame, each at another body part, moved by up to 250 to any
 *      side and with a random size. At the end the target is told that it was hit.
 * Entry: none; works on the running task.
 * Exit: nothing; the task and new sparkle tasks are changed. */
/* @implements 0x005D439F ff7 ThrowHealSparkles */
void ThrowHealSparkles(void)
{
    ShownEffectTask *sparkle;
    int index;
    int notUsed;
    ShownEffectTask *shower;

    shower = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!battlePaused) {
        for (index = 0; index < 2; index++) {
            shower->valueC = (shower->valueC + (rand() & 3) + 1) % battleActorStates[shower->valueB].partCount;
            sparkle = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawHealSparkle)];
            GetActorBonePosition(shower->valueB, shower->valueC, (PointWork *)((int)sparkle + 4));
            sparkle->x += rand() % 500 - 250;
            sparkle->y += rand() % 500 - 250;
            sparkle->z += rand() % 500 - 250;
            sparkle->textureRow = shower->textureRow;
            sparkle->stepY = shower->stepY;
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

/* WHAT IT DOES: Draws one sparkle of the healing effects and moves it on.
 * HOW: Draws a picture of 31 by 31 that faces the camera and lies 500 nearer. Each frame shows
 *      the next column. The task ends after nine frames, or eight for the pictures of row 128.
 * Entry: none; works on the running task.
 * Exit: nothing; the sparkle is drawn. */
/* @implements 0x005D453A ff7 DrawHealSparkle */
void DrawHealSparkle(void)
{
    ShownEffectTask *task;
    ScreenSpriteRequest *sprite;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    sprite = (ScreenSpriteRequest *)GetScratchpad(0);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->stepZ, -500);
    sprite->y = 0xfff0;
    sprite->x = 0xfff0;
    sprite->u = healSparkleColumns[task->frame];
    sprite->v = task->textureRow;
    sprite->width = 31;
    sprite->height = 31;
    sprite->texturePage = task->stepC;
    sprite->palette = task->stepY;
    sprite->colour = 0x2e808080;
    sprite->texture = (int)GetBattleTexture(1, battleResources);
    DrawEffectSprite((SpriteRectRequest *)sprite, battleOrderingTable + 112, 12, 0);
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= (task->textureRow != 128) + 8) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Starts the effect of Cure2 and of an X-Potion.
 * HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there
 *      are five or more, and plays sound 8 from the side of their middle.
 * Entry: the target mask and the actor that acts.
 * Exit: nothing; the tasks are started. */
/* @implements 0x005D4659 ff7 StartCure2Effect */
void StartCure2Effect(int targets, int actor)
{
    ForEachTarget(targets, actor, CountTargets(targets) < 5 ? 0 : 10, (int)StartCure2Sparkles);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 8);
}

/* WHAT IT DOES: Starts the sparkles of Cure2 on one target.
 * HOW: Makes a task and gives it the row and the palette of the picture. The routine that
 *      throws the sparkles is shared by the healing effects.
 * Entry: the target.
 * Exit: nothing; the task is started. */
/* @implements 0x005D46A8 ff7 StartCure2Sparkles */
void StartCure2Sparkles(s16 target)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)ThrowHealSparkles)];
    task->valueB = target;
    task->valueC = 0;
    task->textureRow = 64;
    task->stepY = 0x7947;
    task->stepC = 58;
}

/* WHAT IT DOES: Starts the effect of Cure3, of an Elixir and of a Megalixir.
 * HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there
 *      are five or more, and plays sound 69 from the side of their middle.
 * Entry: the target mask and the actor that acts.
 * Exit: nothing; the tasks are started. */
/* @implements 0x005D46F8 ff7 StartCure3Effect */
void StartCure3Effect(int targets, int actor)
{
    ForEachTarget(targets, actor, CountTargets(targets) < 5 ? 0 : 10, (int)StartCure3Sparkles);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 69);
}

/* WHAT IT DOES: Starts the sparkles of Cure3 on one target.
 * HOW: Makes a task. Row and palette are picked later, for each sparkle anew.
 * Entry: the target.
 * Exit: nothing; the task is started. */
/* @implements 0x005D4747 ff7 StartCure3Sparkles */
void StartCure3Sparkles(s16 target)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)ThrowCure3Sparkles)];
    task->valueB = target;
    task->valueC = 0;
    task->stepC = 58;
}

/* WHAT IT DOES: Throws the coloured sparkles of Cure3 around a target for 30 frames.
 * HOW: Makes two sparkles in each frame, each at another body part, moved by up to 250 to any
 *      side, with a random size, one of three pictures and one of five palettes. At the end the
 *      target is told that it was hit.
 * Entry: none; works on the running task.
 * Exit: nothing; the task and new sparkle tasks are changed. */
/* @implements 0x005D4787 ff7 ThrowCure3Sparkles */
void ThrowCure3Sparkles(void)
{
    ShownEffectTask *sparkle;
    int index;
    int notUsed;
    ShownEffectTask *shower;

    shower = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!battlePaused) {
        for (index = 0; index < 2; index++) {
            sparkle = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawHealSparkle)];
            shower->valueC = (shower->valueC + (rand() & 3) + 1) % battleActorStates[shower->valueB].partCount;
            GetActorBonePosition(shower->valueB, shower->valueC, (PointWork *)((int)sparkle + 4));
            sparkle->x += rand() % 500 - 250;
            sparkle->y += rand() % 500 - 250;
            sparkle->z += rand() % 500 - 250;
            sparkle->textureRow = rand() % 3 * 32;
            sparkle->stepY = cure3SparklePalettes[rand() % 5];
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

/* WHAT IT DOES: Starts the effect of Poisona and of an Antidote.
 * HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there
 *      are five or more, and plays sound 92 from the side of their middle.
 * Entry: the target mask and the actor that acts.
 * Exit: nothing; the tasks are started. */
/* @implements 0x005D4939 ff7 StartPoisonaEffect */
void StartPoisonaEffect(int targets, int actor)
{
    ForEachTarget(targets, actor, CountTargets(targets) < 5 ? 0 : 10, (int)StartPoisonaSparkles);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 92);
}

/* WHAT IT DOES: Starts the sparkles of Poisona on one target.
 * HOW: Makes a task. The row is picked later, for each sparkle anew.
 * Entry: the target.
 * Exit: nothing; the task is started. */
/* @implements 0x005D4988 ff7 StartPoisonaSparkles */
void StartPoisonaSparkles(s16 target)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)ThrowPoisonaSparkles)];
    task->valueB = target;
    task->valueC = 0;
    task->stepC = 58;
}

/* WHAT IT DOES: Throws the sparkles of Poisona around a target for 16 frames.
 * HOW: Makes two sparkles in each frame, each at another body part, with a random size and one
 *      of two pictures. The places are moved by a random number of which only some bits are
 *      kept, so they fall on a coarse grid. At the end the target is told that it was hit.
 * Entry: none; works on the running task.
 * Exit: nothing; the task and new sparkle tasks are changed. */
/* @implements 0x005D49C8 ff7 ThrowPoisonaSparkles */
void ThrowPoisonaSparkles(void)
{
    ShownEffectTask *sparkle;
    int index;
    int notUsed;
    ShownEffectTask *shower;

    shower = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!battlePaused) {
        for (index = 0; index < 2; index++) {
            sparkle = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawHealSparkle)];
            shower->valueC = (shower->valueC + (rand() & 3) + 1) % battleActorStates[shower->valueB].partCount;
            GetActorBonePosition(shower->valueB, shower->valueC, (PointWork *)((int)sparkle + 4));
            sparkle->x += (rand() & 0x1f4) - 250;
            sparkle->y += (rand() & 0x1f4) - 250;
            sparkle->z += (rand() & 0x1f4) - 250;
            sparkle->textureRow = (rand() & 1) * 96 + 32;
            sparkle->stepY = 0x7887;
            sparkle->stepZ = (rand() & 0xfff) + 0x1000;
            sparkle->stepC = shower->stepC;
        }
        if (shower->frame++ >= 15) {
            ShowTargetHit(shower->valueB);
            shower->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Starts the effect of Regen.
 * HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there
 *      are five or more, and plays sound 91 from the side of their middle.
 * Entry: the target mask and the actor that acts.
 * Exit: nothing; the tasks are started. */
/* @implements 0x005D4B59 ff7 StartRegenEffect */
void StartRegenEffect(int targets, int actor)
{
    ForEachTarget(targets, actor, CountTargets(targets) < 5 ? 0 : 10, (int)StartRegenSparkles);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 91);
}

/* WHAT IT DOES: Starts the sparkles of Regen on one target.
 * HOW: Makes a task and gives it the row and the palette of the picture. The routine that
 *      throws the sparkles is shared by the healing effects.
 * Entry: the target.
 * Exit: nothing; the task is started. */
/* @implements 0x005D4BA8 ff7 StartRegenSparkles */
void StartRegenSparkles(s16 target)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)ThrowHealSparkles)];
    task->valueB = target;
    task->valueC = 0;
    task->textureRow = 96;
    task->stepY = 0x7887;
    task->stepC = 58;
}

/* WHAT IT DOES: Starts the effect of an Ether.
 * HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there
 *      are five or more, and plays sound 31 from the side of their middle.
 * Entry: the target mask and the actor that acts.
 * Exit: nothing; the tasks are started. */
/* @implements 0x005D4BF8 ff7 StartEtherEffect */
void StartEtherEffect(int targets, int actor)
{
    ForEachTarget(targets, actor, CountTargets(targets) < 5 ? 0 : 10, (int)StartEtherSparkles);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 31);
}

/* WHAT IT DOES: Starts the sparkles of an Ether on one target.
 * HOW: Makes a task and gives it the row and the palette of the picture. The routine that
 *      throws the sparkles is shared by the healing effects.
 * Entry: the target.
 * Exit: nothing; the task is started. */
/* @implements 0x005D4C47 ff7 StartEtherSparkles */
void StartEtherSparkles(s16 target)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)ThrowHealSparkles)];
    task->valueB = target;
    task->valueC = 0;
    task->textureRow = 0;
    task->stepY = 0x7a47;
    task->stepC = 58;
}

/* WHAT IT DOES: Starts the effect of a Turbo Ether.
 * HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there
 *      are five or more, and plays sound 31 from the side of their middle.
 * Entry: the target mask and the actor that acts.
 * Exit: nothing; the tasks are started. */
/* @implements 0x005D4C97 ff7 StartTurboEtherEffect */
void StartTurboEtherEffect(int targets, int actor)
{
    ForEachTarget(targets, actor, CountTargets(targets) < 5 ? 0 : 10, (int)StartTurboEtherSparkles);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 31);
}

/* WHAT IT DOES: Starts the sparkles of a Turbo Ether on one target.
 * HOW: Makes a task and gives it the row and the palette of the picture. The routine that
 *      throws the sparkles is shared by the healing effects.
 * Entry: the target.
 * Exit: nothing; the task is started. */
/* @implements 0x005D4CE6 ff7 StartTurboEtherSparkles */
void StartTurboEtherSparkles(s16 target)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)ThrowHealSparkles)];
    task->valueB = target;
    task->valueC = 0;
    task->textureRow = 32;
    task->stepY = 0x7907;
    task->stepC = 58;
}

/* WHAT IT DOES: Starts the effect of a Phoenix Down.
 * HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there
 *      are five or more, and plays sound 382 from the side of their middle.
 * Entry: the target mask and the actor that acts.
 * Exit: nothing; the tasks are started. */
/* @implements 0x005D4D36 ff7 StartPhoenixDownEffect */
void StartPhoenixDownEffect(int targets, int actor)
{
    ForEachTarget(targets, actor, CountTargets(targets) < 5 ? 0 : 10, (int)StartPhoenixDownSparkles);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 382);
}

/* WHAT IT DOES: Starts the sparkles of a Phoenix Down on one target.
 * HOW: Makes a task and gives it the row and the palette of the picture. The routine that
 *      throws the sparkles is shared by the healing effects.
 * Entry: the target.
 * Exit: nothing; the task is started. */
/* @implements 0x005D4D88 ff7 StartPhoenixDownSparkles */
void StartPhoenixDownSparkles(s16 target)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)ThrowHealSparkles)];
    task->valueB = target;
    task->valueC = 0;
    task->textureRow = 32;
    task->stepY = 0x78c7;
    task->stepC = 58;
}

/* WHAT IT DOES: Starts a sparkle effect that belongs to an enemy's attack; which one is not
 *      known.
 * HOW: Starts the sparkles on every target at once, and plays sound 358 from the side of their
 *      middle.
 * Entry: the target mask and the actor that acts.
 * Exit: nothing; the tasks are started. */
/* @implements 0x005D4DD8 ff7 StartEnemySparkleEffect */
void StartEnemySparkleEffect(int targets, int actor)
{
    ForEachTarget(targets, actor, 0, (int)StartEnemySparkles);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 358);
}

/* WHAT IT DOES: Starts the sparkles of an enemy's attack on one target.
 * HOW: Makes a task and gives it the row and the palette of the picture. The routine that
 *      throws the sparkles is shared by the healing effects.
 * Entry: the target.
 * Exit: nothing; the task is started. */
/* @implements 0x005D4E10 ff7 StartEnemySparkles */
void StartEnemySparkles(s16 target)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)ThrowHealSparkles)];
    task->valueB = target;
    task->valueC = 0;
    task->textureRow = 0;
    task->stepY = 0x7a07;
    task->stepC = 58;
}

/* WHAT IT DOES: Starts the effect of a Hi-Potion.
 * HOW: Starts the sparkles on every target, with a pause of 10 frames between them when there
 *      are five or more, and plays sound 7 from the side of their middle.
 * Entry: the target mask and the actor that acts.
 * Exit: nothing; the tasks are started. */
/* @implements 0x005D4E60 ff7 StartHiPotionEffect */
void StartHiPotionEffect(int targets, int actor)
{
    ForEachTarget(targets, actor, CountTargets(targets) < 5 ? 0 : 10, (int)StartHiPotionSparkles);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 7);
}

/* WHAT IT DOES: Starts the sparkles of a Hi-Potion on one target.
 * HOW: Makes a task and gives it the row and the palette of the picture. The routine that
 *      throws the sparkles is shared by the healing effects.
 * Entry: the target.
 * Exit: nothing; the task is started. */
/* @implements 0x005D4EAF ff7 StartHiPotionSparkles */
void StartHiPotionSparkles(s16 target)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)ThrowHealSparkles)];
    task->valueB = target;
    task->valueC = 0;
    task->textureRow = 32;
    task->stepY = 0x7847;
    task->stepC = 58;
}
