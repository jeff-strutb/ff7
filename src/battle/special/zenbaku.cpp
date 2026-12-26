#include "game.h"

/* WHAT IT DOES: Loads the sprites of the explosions of the item Right Arm.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for two sprites of the folder special/zenbaku with keep kind 0: an explosion and a cloud
 *      of smoke.
 * Entry: nothing.
 * Exit: the set of the explosions is loaded. */
/* @implements 0x00530560 ff7 LoadFullBlastEffect */
void LoadFullBlastEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !fullBlastSet) {
        myDrawingCount = 2;
        drawings = fullBlastFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("special/zenbaku", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&fullBlastSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the item Right Arm, which enemies also use for their
 *      attack Grenade.
 * HOW: Loads the set if needed and starts it.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005305F0 ff7 StartFullBlastEffect */
void StartFullBlastEffect(int targets, int user)
{
    LoadFullBlastEffect();
    StartFullBlastTasks(targets, user);
}

/* WHAT IT DOES: Starts the tasks of the explosions.
 * HOW: Starts the task that changes the packet buffers of the effects and the one that prepares
 *      the explosions, and begins with the first of the places.
 * Entry: the mask of the targets and the actor that attacks. The actor is not used.
 * Exit: nothing. */
/* @implements 0x0053060A ff7 StartFullBlastTasks */
void StartFullBlastTasks(int targets, int user)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)PrepareFullBlast);
    fullBlastTargets = targets;
    fullBlastNextPlace = 0;
}

/* WHAT IT DOES: Works out the field of the explosions and starts the task that runs them.
 * HOW: The field is 4928 units wide and deep, with the middle of the targets in its middle, and
 *      2016 units high from the ground up. Ends at once.
 * Entry: none; reads the running effect task.
 * Exit: the new task holds the middle of the field, its half and full width, its height and the
 *        size of the pictures. */
/* @implements 0x0053064C ff7 PrepareFullBlast */
void PrepareFullBlast(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunFullBlast)];
    GetTargetsCentre(fullBlastTargets, (PointWork *)((int)task + 4));
    task->y = 0xfac0;
    task->stepX = 0x9a0;
    task->stepY = task->stepX * 2;
    task->stepZ = -(task->y >> 1);
    task->valueB = task->stepZ * 2 + task->stepZ;
    task->stepZ += task->stepZ;
    task->valueC = 896;
}

/* WHAT IT DOES: Runs the explosions, their sounds and the hits.
 * HOW: From frame 2 to 36 it starts one task for an explosion and one for smoke each frame, and
 *      sets one or two random places with random sizes behind the number each task gets. As a
 *      task draws only one place, the second one is left out. The places are 444 and are used
 *      in a ring. The sound plays every second frame. On frame 44 all targets show their hit.
 *      Ends on frame 52. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053070A ff7 RunFullBlast */
void RunFullBlast(void)
{
    MovingEffectTask *running;
    ShownEffectTask *ownPicture;
    int newCount;
    int randomSize;
    int place;
    int thisI;
    int baseSize;

    if (battlePaused) {
    } else {
        running = (MovingEffectTask *)&effectTasks[currentEffectTask];
        if (running->frame > 1 && running->frame < 37) {
            place = fullBlastNextPlace;
            ownPicture = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawFullBlastExplosion)];
            ownPicture->valueD = place;
            baseSize = (running->valueC << 12) / 180;
            newCount = (rand() & 1) + 1;
            for (thisI = 0; thisI < newCount; thisI++) {
                randomSize = rand() % 0x1400 + 0x800;
                fullBlastPlaces[place].x = running->x + rand() % running->stepY - running->stepX;
                fullBlastPlaces[place].y = running->y - rand() % running->valueB + running->stepZ;
                fullBlastPlaces[place].z = running->z + rand() % running->stepY - running->stepX;
                fullBlastPlaces[place].size = baseSize * randomSize >> 12;
                place++;
                if (place >= 444) {
                    place = 0;
                }
            }
            ownPicture = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawFullBlastSmoke)];
            ownPicture->valueD = place;
            baseSize = (running->valueC << 12) / 200;
            newCount = (rand() & 1) + 1;
            for (thisI = 0; thisI < newCount; thisI++) {
                randomSize = rand() % 0x1100 + 0x700;
                fullBlastPlaces[place].x = running->x + rand() % running->stepY - running->stepX;
                fullBlastPlaces[place].y = running->y - rand() % running->valueB + running->stepZ;
                fullBlastPlaces[place].z = running->z + rand() % running->stepY - running->stepX;
                fullBlastPlaces[place].size = baseSize * randomSize >> 12;
                place++;
                if (place >= 444) {
                    place = 0;
                }
            }
            fullBlastNextPlace = place;
            if (!(running->frame & 1)) {
                PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)running + 4)), 124);
            }
        }
        if (running->frame == 44) {
            for (thisI = 0; thisI < 10; thisI++) {
                if (fullBlastTargets & 1 << thisI) {
                    ShowTargetHit(thisI);
                }
            }
        }
        if (running->frame >= 52) {
            running->state = 0xffff;
        }
        running->frame++;
    }
}

/* WHAT IT DOES: Draws one explosion.
 * HOW: The sprite faces the camera at its place and in its size, moved toward the camera by a
 *      sixteenth of the size. The loop over the places runs once. It ends after 16 frames.
 *      Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00530A6C ff7 DrawFullBlastExplosion */
void DrawFullBlastExplosion(void)
{
    ShownEffectTask *task;
    int place;
    int theI;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    fullBlastExplosionFrame = task->frame;
    place = task->valueD;
    fullBlastExplosionAnimation = GetSecondOfSet(0, fullBlastSet);
    fullBlastExplosionTexture = GetSpriteOfSet(0, fullBlastSet);
    for (theI = 0; theI < 1; theI++) {
        PlaceScaledBillboard((EffectScratchVector *)((int)&fullBlastPlaces[0].x + place * 8), fullBlastPlaces[place].size, -(fullBlastPlaces[place].size >> 4));
        effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&fullBlastExplosionAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
        place++;
        if (place >= 444) {
            place = 0;
        }
    }
    if (task->frame >= 15) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one cloud of smoke.
 * HOW: The sprite faces the camera at its place and in its size, moved toward the camera by a
 *      sixteenth of the size. The loop over the places runs once. It ends after 8 frames.
 *      Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00530B86 ff7 DrawFullBlastSmoke */
void DrawFullBlastSmoke(void)
{
    ShownEffectTask *task;
    int place;
    int theI;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    fullBlastSmokeFrame = task->frame;
    place = task->valueD;
    fullBlastSmokeAnimation = GetSecondOfSet(1, fullBlastSet);
    fullBlastSmokeTexture = GetSpriteOfSet(1, fullBlastSet);
    for (theI = 0; theI < 1; theI++) {
        PlaceScaledBillboard((EffectScratchVector *)((int)&fullBlastPlaces[0].x + place * 8), fullBlastPlaces[place].size, -(fullBlastPlaces[place].size >> 4));
        effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&fullBlastSmokeAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
        place++;
        if (place >= 444) {
            place = 0;
        }
    }
    if (task->frame >= 7) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}
