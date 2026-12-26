#include "game.h"

/* WHAT IT DOES: Loads the pictures and the model that the effects of Life, Life2 and Angel
 *      Whisper share.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for two drawings of the folder magic/aleiz with keep kind 0: the sprite of a mote of
 *      light and the model of a light.
 * Entry: nothing.
 * Exit: the set of the reviving effects is loaded. */
/* @implements 0x00564300 ff7 LoadReviveEffect */
void LoadReviveEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !reviveSet) {
        myDrawingCount = 2;
        drawings = reviveFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("magic/aleiz", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&reviveSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Life.
 * HOW: Loads the drawings if needed, chooses the first form and starts the scene with the
 *      creature and the sparks.
 * Entry: the mask of the targets and the actor that casts.
 * Exit: 0. */
/* @implements 0x00564390 ff7 StartLifeEffect */
int StartLifeEffect(int targets, int caster)
{
    LoadReviveEffect();
    reviveSecondForm = 0;
    StartLifeScene(targets, caster);
    return 0;
}

/* WHAT IT DOES: Starts the effect of the spell Life2.
 * HOW: Loads the drawings if needed, chooses the first form and starts the scene in the dark
 *      with the light.
 * Entry: the mask of the targets and the actor that casts.
 * Exit: 0. */
/* @implements 0x005643B6 ff7 StartLife2Effect */
int StartLife2Effect(int targets, int caster)
{
    LoadReviveEffect();
    reviveSecondForm = 0;
    StartLife2Scene(targets, caster);
    return 0;
}

/* WHAT IT DOES: Starts the effect of the enemy skill Angel Whisper.
 * HOW: The same scene as Life2, in its second form: on a single target the light comes from
 *      above.
 * Entry: the mask of the targets and the actor that casts.
 * Exit: 0. */
/* @implements 0x005643DC ff7 StartAngelWhisperEffect */
int StartAngelWhisperEffect(int targets, int caster)
{
    LoadReviveEffect();
    reviveSecondForm = 1;
    StartLife2Scene(targets, caster);
    return 0;
}

/* WHAT IT DOES: Starts the reviving effect when an enemy uses it.
 * HOW: The same scene as Life, in its second form: the sparks have another palette.
 * Entry: the mask of the targets and the actor that casts.
 * Exit: 0. */
/* @implements 0x00564402 ff7 StartEnemyReviveEffect */
int StartEnemyReviveEffect(int targets, int caster)
{
    LoadReviveEffect();
    reviveSecondForm = 1;
    StartLifeScene(targets, caster);
    return 0;
}

/* WHAT IT DOES: Starts the tasks of the scene of Life and plays its sound.
 * HOW: One task changes the packet buffer of the effects each frame, another sets the scene up.
 *      The sound comes from the side of the targets.
 * Entry: the mask of the targets and the actor that casts.
 * Exit: nothing; both are noted for the tasks. */
/* @implements 0x00564428 ff7 StartLifeScene */
void StartLifeScene(int targets, int caster)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)SetUpLifeScene);
    reviveTargets = targets;
    reviveCaster = caster;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 382);
}

/* WHAT IT DOES: Task that sets up the scene of Life in one frame: a creature that comes down
 *      and sparks around the targets.
 * HOW: Counts the targets. With one target the creature comes to 448 units above a body part of
 *      it, and glints fall in a square as wide as its body and 224 more, 950 at most. With
 *      several, the middle of the targets is used, 1568 units up, and sparks fly in a ring of
 *      radius 2688. The creature starts 672 units higher and looks against the direction of the
 *      caster.
 * Entry: the task slot that is running.
 * Exit: nothing; the task ends itself. */
/* @implements 0x00564485 ff7 SetUpLifeScene */
void SetUpLifeScene(void)
{
    MovingEffectTask *creature;
    ShownEffectTask *lightTask;
    int onlyTarget;
    int targetCount;
    int ownSlot;
    int thisRadius;
    s16 curHeadPoint[4];

    ownSlot = 0;
    for (targetCount = 0; ownSlot < 10; ownSlot++) {
        if (reviveTargets & 1 << ownSlot) {
            targetCount++;
            if (targetCount == 1) {
                onlyTarget = ownSlot;
            }
        }
    }
    creature = (MovingEffectTask *)&effectTasks[currentEffectTask];
    creature->state = 0xffff;
    creature = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunLifeCreature)];
    if (targetCount == 1) {
        GetActorBonePosition(onlyTarget, battleActorStates[onlyTarget].centerPart, (PointWork *)((int)creature + 4));
        GetActorBonePosition(onlyTarget, battleActorStates[onlyTarget].attachPart10, (PointWork *)curHeadPoint);
        creature->y = curHeadPoint[1] - 448;
        thisRadius = battleActorStates[onlyTarget].bodyRadius + 224;
        if (thisRadius > 950) {
            thisRadius = 950;
        }
        lightTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunLifeGlintShower)];
        *(Block8 *)((char *)lightTask + 4) = *(Block8 *)((char *)creature + 4);
        lightTask->stepY = thisRadius;
        lightTask->stepZ = thisRadius * 2;
    } else {
        GetTargetsCentre(reviveTargets, (PointWork *)((int)creature + 4));
        creature->y = 0xf9e0;
        thisRadius = 0xa80;
        lightTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunLifeSparkRing)];
        *(Block8 *)((char *)lightTask + 4) = *(Block8 *)((char *)creature + 4);
        lightTask->stepY = thisRadius;
    }
    creature->y -= 672;
    creature->stepX = battleActorStates[reviveCaster].turnY + 0x800 & 0xfff;
    creature->valueC = 42;
}

/* WHAT IT DOES: Task that shows the creature of the spell Life, moves it and shows the hits.
 * HOW: On frame 1 a message puts the creature in the battle, on frame 32 another takes it away.
 *      It sinks for 15 frames and rises for 15 frames from frame 33. The targets are hit on
 *      frame 40, and the task ends on frame 45. It does not stop while the battle is paused.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0056467F ff7 RunLifeCreature */
void RunLifeCreature(void)
{
    MovingEffectTask *task;
    int slot;
    ImpactRecord *theMessage;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (task->frame == 1) {
        theMessage = NewEffectMessage(1);
        *(Block8 *)((char *)theMessage + 4) = *(Block8 *)((char *)task + 4);
        theMessage->angle = task->stepX;
    } else if (task->frame == 32) {
        NewEffectMessage(2);
    }
    if (task->frame > 1 && task->frame < 17) {
        summonActorY += task->valueC;
    }
    if (task->frame > 32 && task->frame < 48) {
        summonActorY -= task->valueC;
    }
    if (task->frame == 40) {
        for (slot = 0; slot < 10; slot++) {
            if (reviveTargets & 1 << slot) {
                ShowTargetHit(slot);
            }
        }
    }
    if (task->frame >= 45) {
        task->state = 0xffff;
    }
    task->frame++;
}

/* WHAT IT DOES: Task that throws sparks out of the middle of several targets.
 * HOW: On frames 18 to 21 it starts 16 sparks. Each flies level in any direction to a ring of
 *      the given radius, up to 448 units further out, a sixteenth of the way in a frame, and
 *      first goes up at 250 to 309 a frame. Its size is chosen by chance. The fall is a
 *      twenty-fourth of the height. The task ends on frame 45.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005647B4 ff7 RunLifeSparkRing */
void RunLifeSparkRing(void)
{
    EffectTask *thisTask;
    MovingEffectTask *spark;
    int factorHeld;
    int baseSizeHere;
    int i;
    int directionX;
    int directionY;
    int myDirectionZ;
    int unused;

    thisTask = &effectTasks[currentEffectTask];
    if (thisTask->frame >= 18 && thisTask->frame <= 21) {
        baseSizeHere = 0x22aa;
        for (i = 0; i < 16; i++) {
            spark = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunLifeSpark)];
            *(Block8 *)((char *)spark + 4) = *(Block8 *)((char *)thisTask + 4);
            directionX = rand() % 0x1000 - 0x800;
            directionY = 0;
            myDirectionZ = rand() % 0x1000 - 0x800;
            PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
            factorHeld = thisTask->stepY + rand() % 448;
            spark->stepX = spark->x + (factorHeld * directionX >> 12);
            spark->stepY = 0;
            spark->stepZ = spark->z + (factorHeld * myDirectionZ >> 12);
            spark->stepX = (spark->stepX - spark->x) / 16;
            spark->stepY = -(rand() % 60 + 250);
            spark->stepZ = (spark->stepZ - spark->z) / 16;
            factorHeld = rand() % 0xc00 + 0xa00;
            spark->valueC = baseSizeHere * factorHeld >> 12;
            spark->valueD = -spark->y / 24;
        }
    }
    if (thisTask->frame >= 45) {
        thisTask->state = 0xffff;
    }
    thisTask->frame++;
}

/* WHAT IT DOES: Task of one spark of the spell Life that flies in a bow and falls.
 * HOW: Draws a sprite of the shared effect sheet that faces the camera and shows a new picture
 *      every second frame. Ends after 14 frames or when it goes below the ground. The second
 *      form of the effect sets another palette, which then stays set. Nothing moves while the
 *      battle is paused.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005649AB ff7 RunLifeSpark */
void RunLifeSpark(void)
{
    MovingEffectTask *task;

    if (reviveSecondForm) {
        lifeSparkPalette = 0x7947;
    }
    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    lifeSparkColumn = (task->frame >> 1) * 32;
    lifeSparkTexture = GetBattleTexture(1, battleResources);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueC, -(task->valueC >> 4));
    effectPacketPointer = DrawEffectSprite((SpriteRectRequest *)lifeSparkRequest, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 14) {
        task->state = 0xffff;
    }
    if (task->y > 0) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->stepY += task->valueD;
        task->valueD -= task->valueD >> 4;
        task->frame++;
    }
}

/* WHAT IT DOES: Task that lets glints fall over a single target of the spell Life.
 * HOW: On frames 18 to 28 it starts two glints at any place of a square around the target, 200
 *      to 300 units over the noted point, with a size chosen by chance. The speed goes with the
 *      width of the square. The task ends on frame 45.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x00564AFF ff7 RunLifeGlintShower */
void RunLifeGlintShower(void)
{
    ShownEffectTask *thisTask;
    ShownEffectTask *glint;
    int sizeFactor;
    int baseSize;
    int theI;

    thisTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (thisTask->frame >= 18 && thisTask->frame <= 28) {
        baseSize = 0x22aa;
        for (theI = 0; theI < 2; theI++) {
            glint = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunLifeGlint)];
            sizeFactor = rand() % 0xc00 + 0xa00;
            glint->x = thisTask->x + rand() % thisTask->stepZ - thisTask->stepY;
            glint->y = thisTask->y + rand() % 100 + (-300);
            glint->z = thisTask->z + rand() % thisTask->stepZ - thisTask->stepY;
            glint->stepY = baseSize * sizeFactor >> 12;
            glint->valueB = thisTask->stepY / 6 + rand() % 100;
        }
    }
    if (thisTask->frame >= 45) {
        thisTask->state = 0xffff;
    }
    thisTask->frame++;
}

/* WHAT IT DOES: Task of one glint of the spell Life that sinks and slows down.
 * HOW: Draws a sprite of the shared effect sheet that faces the camera and goes round through
 *      eight pictures. The speed loses an eighth each frame; the task ends after 10 frames. The
 *      second form of the effect sets another palette, which then stays set.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x00564C66 ff7 RunLifeGlint */
void RunLifeGlint(void)
{
    ShownEffectTask *task;

    if (reviveSecondForm) {
        lifeGlintPalette = 0x7947;
    }
    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    lifeGlintColumn = (task->frame & 7) * 32;
    lifeGlintTexture = GetBattleTexture(1, battleResources);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->stepY, -(task->stepY >> 4));
    effectPacketPointer = DrawEffectSprite((SpriteRectRequest *)lifeGlintRequest, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 10) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->y += task->valueB;
        task->valueB -= task->valueB >> 3;
        task->frame++;
    }
}

/* WHAT IT DOES: Starts the tasks of the scene of Life2 and Angel Whisper.
 * HOW: One task changes the packet buffer of the effects each frame, another sets the scene up.
 * Entry: the mask of the targets and the actor that casts.
 * Exit: nothing; both are noted for the tasks. */
/* @implements 0x00564D66 ff7 StartLife2Scene */
void StartLife2Scene(int targets, int caster)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)SetUpLife2Scene);
    reviveTargets = targets;
    reviveCaster = caster;
}

/* WHAT IT DOES: Task that sets up the scene of Life2 or Angel Whisper in one frame: the
 *      darkness and the light on the targets.
 * HOW: With one target the light stands on it with a width of 700; in the second form it hangs
 *      2560 units higher and is the light that shines down. With several targets the light of
 *      the first form stands in their middle, 1400 wide and with one mote more in each frame.
 *      The sound is the same in all cases.
 * Entry: the task slot that is running.
 * Exit: nothing; the task ends itself. */
/* @implements 0x00564DA7 ff7 SetUpLife2Scene */
void SetUpLife2Scene(void)
{
    MovingEffectTask *lightTask;
    int spare;
    int count;
    int slot;
    int unused;

    slot = 0;
    for (count = 0; slot < 10; slot++) {
        if (reviveTargets & 1 << slot) {
            count++;
            if (count == 1) {
                life2OnlyTarget = slot;
            }
        }
    }
    lightTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    lightTask->state = 0xffff;
    if (count == 1) {
        if (reviveSecondForm) {
            lightTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunAngelWhisperLight)];
            GetActorBonePosition(life2OnlyTarget, battleActorStates[life2OnlyTarget].centerPart, (PointWork *)((int)lightTask + 4));
            lightTask->y = battleActorStates[life2OnlyTarget].y;
            lightTask->y -= 0xa00;
            PlayEffectSound(32, GetTargetsSoundPan(reviveTargets), 423);
        } else {
            lightTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunLife2Light)];
            GetActorBonePosition(life2OnlyTarget, battleActorStates[life2OnlyTarget].centerPart, (PointWork *)((int)lightTask + 4));
            lightTask->y = battleActorStates[life2OnlyTarget].y;
            PlayEffectSound(32, GetTargetsSoundPan(reviveTargets), 423);
        }
        lightTask->stepX = battleActorStates[life2OnlyTarget].turnY;
        lightTask->stepY = 700;
        lightTask->stepZ = 0;
    } else {
        lightTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunLife2Light)];
        GetTargetsCentre(reviveTargets, (PointWork *)((int)lightTask + 4));
        lightTask->y = battleActorStates[reviveCaster].y;
        lightTask->stepX = battleActorStates[reviveCaster].turnY;
        lightTask->stepY = 0x578;
        lightTask->stepZ = 1;
        PlayEffectSound(32, GetTargetsSoundPan(reviveTargets), 423);
    }
    lightTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunLife2Darkness)];
}

/* WHAT IT DOES: Task that makes the stage and all actors vanish for the scene of Life2 and
 *      brings them back.
 * HOW: On frame 0 it notes the look of the ten actors, takes away the cursor and their colours.
 *      Until frame 9 the actors and the stage fade to black. The targets come back on frames 38
 *      to 56, the others and the stage from frame 67. On frame 75 all actors get their noted
 *      look back. It stops while the battle is paused.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x00565023 ff7 RunLife2Darkness */
void RunLife2Darkness(void)
{
    EffectTask *task;
    int unused;
    int fadeLevel;
    int slot;
    s16 myStageFade;

    if (battlePaused) {
    } else {
        task = &effectTasks[currentEffectTask];
        if (!task->frame) {
            for (slot = 0; slot < 10; slot++) {
                life2SavedLooks[slot].transparency = battleActorStates[slot].transparency;
                life2SavedLooks[slot].pulseTimer = battleActorStates[slot].pulseTimer;
                life2SavedLooks[slot].red = battleActorStates[slot].red;
                life2SavedLooks[slot].green = battleActorStates[slot].green;
                life2SavedLooks[slot].blue = battleActorStates[slot].blue;
                battleActorStates[slot].displayFlags |= 1;
                battleActorStates[slot].transparency = 0;
                battleActorStates[slot].blue = 0;
                battleActorStates[slot].green = 0;
                battleActorStates[slot].red = 0;
            }
        }
        if (task->frame < 10) {
            fadeLevel = task->frame * 409;
            for (slot = 0; slot < 10; slot++) {
                battleActorStates[slot].transparency = fadeLevel;
            }
        } else if (task->frame >= 67) {
            fadeLevel = 0x1000 - (task->frame - 67) * 512;
            for (slot = 0; slot < 10; slot++) {
                if (reviveTargets & 1 << slot) {
                    continue;
                }
                battleActorStates[slot].transparency = fadeLevel;
            }
        }
        if (task->frame >= 38 && task->frame <= 56) {
            fadeLevel = 0x1000 - (task->frame - 38) * 227;
            for (slot = 0; slot < 10; slot++) {
                if (reviveTargets & 1 << slot) {
                    battleActorStates[slot].transparency = fadeLevel;
                }
            }
        }
        if (task->frame < 10) {
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
            myStageFade = task->frame * 409;
        } else if (task->frame >= 67) {
            myStageFade = 0x1000 - (task->frame - 67) * 512;
        } else {
            myStageFade = 0x1000;
        }
        stageFadeLevel = myStageFade;
        if (task->frame >= 75) {
            for (slot = 0; slot < 10; slot++) {
                battleActorStates[slot].displayFlags &= 0xfe;
                battleActorStates[slot].transparency = life2SavedLooks[slot].transparency;
                battleActorStates[slot].pulseTimer = life2SavedLooks[slot].pulseTimer;
                battleActorStates[slot].red = life2SavedLooks[slot].red;
                battleActorStates[slot].green = life2SavedLooks[slot].green;
                battleActorStates[slot].blue = life2SavedLooks[slot].blue;
            }
            stageFadeLevel = 0;
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Task that makes the light of Life2: beams that rise, motes that float up, and
 *      the creature.
 * HOW: On every third frame from 12 to 30 it starts a beam, turned half round, whose size goes
 *      with the width of the light. On frames 24 to 38 it starts four motes, or five for
 *      several targets, at any place inside the width, which rise. On frame 28 the creature
 *      starts, rising 80 a frame in the end. The targets are hit on frame 60 and the task ends
 *      on frame 75. It stops while the battle is paused.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005653F4 ff7 RunLife2Light */
void RunLife2Light(void)
{
    MovingEffectTask *task;
    MovingEffectTask *part;
    int factor;
    int fullWidth;
    int curHalfWidth;
    int theI;
    int theMoteCount;

    if (battlePaused) {
    } else {
        task = (MovingEffectTask *)&effectTasks[currentEffectTask];
        if (task->frame >= 10 && task->frame <= 32) {
            theI = task->frame % 3;
            if (!theI) {
                theI = (task->stepY << 12) / 700;
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunLife2Beam)];
                *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
                part->stepX = 0x800;
                part->stepY = theI >> 1;
                part->stepZ = theI / 8;
                part->valueB = theI / 3 * 2;
                part->valueC = part->valueB / 8;
            }
        }
        if (task->frame >= 24 && task->frame <= 38) {
            curHalfWidth = task->stepY;
            fullWidth = curHalfWidth * 2;
            theMoteCount = task->stepZ + 4;
            for (theI = 0; theI < theMoteCount; theI++) {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunLife2Mote)];
                *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
                part->x += rand() % fullWidth - curHalfWidth;
                part->y += -(rand() % 233);
                part->z += rand() % fullWidth - curHalfWidth;
                part->stepY = 0x555;
                factor = rand() % 0xc00 + 0x800;
                part->stepY = part->stepY * factor >> 12;
                part->stepZ = part->stepY >> 4;
                part->valueB = -(rand() % 120 + 100);
            }
        }
        if (task->frame == 28) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunLife2Creature)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
            part->stepX = task->stepX;
            part->valueC = 0xffb0;
        }
        if (task->frame == 60) {
            for (theI = 0; theI < 10; theI++) {
                if (reviveTargets & 1 << theI) {
                    ShowTargetHit(theI);
                }
            }
        }
        if (task->frame >= 75) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Task that shows the creature of Life2 and Angel Whisper and moves it up or
 *      down.
 * HOW: On frame 1 a message puts the creature in the battle, on frame 26 another takes it away.
 *      It moves at half its speed until frame 15 and then at its full speed. The task ends on
 *      frame 42. It stops while the battle is paused.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005656F9 ff7 RunLife2Creature */
void RunLife2Creature(void)
{
    MovingEffectTask *task;
    int notUsed;
    ImpactRecord *message;

    if (battlePaused) {
    } else {
        task = (MovingEffectTask *)&effectTasks[currentEffectTask];
        if (task->frame == 1) {
            message = NewEffectMessage(1);
            *(Block8 *)((char *)message + 4) = *(Block8 *)((char *)task + 4);
            message->angle = task->stepX;
        } else if (task->frame == 26) {
            NewEffectMessage(2);
        }
        if (task->frame > 1 && task->frame < 16) {
            summonActorY += task->valueC >> 1;
        } else if (task->frame >= 16) {
            summonActorY += task->valueC;
        }
        if (task->frame >= 42) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Task of one mote of light that floats up or down and fades.
 * HOW: Draws a sprite that faces the camera and gets darker by 6 of 128 each frame. The speed
 *      loses a sixteenth each frame. The task ends after 16 frames. The value that shrinks the
 *      mote is set by the starter but never taken off here.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005657F2 ff7 RunLife2Mote */
void RunLife2Mote(void)
{
    ShownEffectTask *task;
    u8 brightness;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->stepY, -(task->stepY >> 3));
    brightness = 128 - task->frame * 6;
    life2MoteBlue = brightness;
    life2MoteGreen = life2MoteBlue;
    life2MoteRed = life2MoteGreen;
    life2MoteAnimation = GetSecondOfSet(0, reviveSet);
    life2MoteTexture = GetSpriteOfSet(0, reviveSet);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&life2MoteAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 16) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->y += task->valueB;
        if (task->stepY < 0) {
            task->stepY = 0;
        }
        task->valueB -= task->valueB >> 4;
        task->frame++;
    }
}

/* WHAT IT DOES: Task of one beam of light in the scene of Life2: a model that grows wider and
 *      flatter while it fades.
 * HOW: The width grows by a fixed step, the height shrinks by a step that gets a sixteenth
 *      smaller each frame, but not below 0. It fades from frame 2 in eight steps and ends after
 *      10 frames.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0056592D ff7 RunLife2Beam */
void RunLife2Beam(void)
{
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    MovingEffectTask *theTask;
    s16 curTurn[2];
    s16 turnZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    theTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    curTurn[0] = theTask->stepX;
    curTurn[1] = 0;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)curTurn, (PsxTurnMatrix *)matrix);
    *(int *)((char *)placeXY + 2) = theTask->x;
    *(int *)((char *)placeXY + 6) = theTask->y;
    *(int *)((char *)placeZ + 2) = theTask->z;
    scaleZ = theTask->stepY;
    scaleX = scaleZ;
    curScaleY = theTask->valueB;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(1, reviveSet);
    request->flags = 8;
    request->textureScroll = 0;
    request->texturePage = 32;
    request->palette = 0;
    if (theTask->frame >= 2) {
        request->fade = 128 - (theTask->frame - 2) * 16;
    } else {
        request->fade = 128;
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (theTask->frame >= 10) {
        theTask->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        theTask->stepY += theTask->stepZ;
        theTask->valueB -= theTask->valueC;
        if (theTask->valueB < 0) {
            theTask->valueB = 0;
        }
        theTask->valueC -= theTask->valueC >> 4;
        theTask->frame++;
    }
}

/* WHAT IT DOES: Task that makes the light of Angel Whisper on a single target: beams from
 *      above, motes that sink, and the creature.
 * HOW: The same times as the light of Life2, but the beams are not turned round, the motes
 *      start below the light and sink, and the creature starts 512 units lower and sinks 60 a
 *      frame in the end. The targets are hit on frame 60 and the task ends on frame 75.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x00565B0F ff7 RunAngelWhisperLight */
void RunAngelWhisperLight(void)
{
    MovingEffectTask *task;
    MovingEffectTask *part;
    int factor;
    int fullWidth;
    int curHalfWidth;
    int theI;
    int theMoteCount;

    if (battlePaused) {
    } else {
        task = (MovingEffectTask *)&effectTasks[currentEffectTask];
        if (task->frame >= 10 && task->frame <= 32) {
            theI = task->frame % 3;
            if (!theI) {
                theI = (task->stepY << 12) / 700;
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunLife2Beam)];
                *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
                part->stepX = 0;
                part->stepY = theI >> 1;
                part->stepZ = theI / 8;
                part->valueB = theI / 3 * 2;
                part->valueC = part->valueB / 8;
            }
        }
        if (task->frame >= 24 && task->frame <= 38) {
            curHalfWidth = task->stepY;
            fullWidth = curHalfWidth * 2;
            theMoteCount = task->stepZ + 4;
            for (theI = 0; theI < theMoteCount; theI++) {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunLife2Mote)];
                *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
                part->x += rand() % fullWidth - curHalfWidth;
                part->y += rand() % 233 + 100;
                part->z += rand() % fullWidth - curHalfWidth;
                part->stepY = 0x555;
                factor = rand() % 0xc00 + 0x800;
                part->stepY = part->stepY * factor >> 12;
                part->stepZ = part->stepY >> 4;
                part->valueB = rand() % 100 + 90;
            }
        }
        if (task->frame == 28) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunLife2Creature)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
            part->y += 512;
            part->stepX = task->stepX;
            part->valueC = 60;
        }
        if (task->frame == 60) {
            for (theI = 0; theI < 10; theI++) {
                if (reviveTargets & 1 << theI) {
                    ShowTargetHit(theI);
                }
            }
        }
        if (task->frame >= 75) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}
