#include "game.h"

/* WHAT IT DOES: Loads the drawings of the eerie cloud: one sprite from the folder
 *      special/ayasii.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x00531F50 ff7 LoadEerieCloudDrawings */
void LoadEerieCloudDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !eerieCloudDrawings) {
        fileCount = 1;
        files = eerieCloudFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("special/ayasii", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&eerieCloudDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the eerie cloud, an attack of an enemy: pictures appear and vanish
 *      everywhere around the targets.
 * HOW: Loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x00531FE0 ff7 PlayEerieCloud */
void PlayEerieCloud(int targetMask, int attacker)
{
    LoadEerieCloudDrawings();
    StartEerieCloud(targetMask, attacker);
}

/* WHAT IT DOES: Remembers the targets and starts the task and the sound of the eerie cloud.
 * HOW: The sound comes from the side of the targets. The list of pictures starts at its
 *      beginning.
 * Entry: the mask of the targets and the acting actor, who is not used.
 * Exit: nothing. */
/* @implements 0x00531FFA ff7 StartEerieCloud */
void StartEerieCloud(int targetMask, int attacker)
{
    StartEffectTask((int)BeginEerieCloud);
    eerieTargets = targetMask;
    eerieNextPlace = 0;
    PlayEffectSound(32, GetTargetsSoundPan(targetMask), 162);
}

/* WHAT IT DOES: Sets up the space the eerie cloud fills around the targets.
 * HOW: Runs once and ends itself. The space is 0x1180 wide and deep around the middle of the
 *      targets and reaches from the ground up.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the main task is started. */
/* @implements 0x0053203A ff7 BeginEerieCloud */
void BeginEerieCloud(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunEerieCloud)];
    GetTargetsCentre(eerieTargets, (PointWork *)((int)task + 4));
    task->y = 0xfac0;
    task->stepX = 0x8c0;
    task->stepY = task->stepX * 2;
    task->stepZ = -(task->y >> 1);
    task->valueB = task->stepZ * 2 + task->stepZ;
    task->stepZ += task->stepZ;
    task->valueC = 0x27d2;
}

/* WHAT IT DOES: Runs the eerie cloud frame by frame.
 * HOW: In each of the frames 2 to 32 four pictures of random size are put at random places in
 *      the space and one task is started that draws all four. The list of 222 places is used
 *      round and round. Frame 40 tells the battle of the hits; the task ends at 48.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005320F8 ff7 RunEerieCloud */
void RunEerieCloud(void)
{
    MovingEffectTask *thisTask;
    ShownEffectTask *newTask;
    int theSize;
    int sizeFactor;
    int place;
    int count;

    if (battlePaused) {
    } else {
        thisTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
        if (thisTask->frame > 1 && thisTask->frame < 33) {
            place = eerieNextPlace;
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawEeriePictures)];
            newTask->valueD = place;
            for (count = 0; count < 4; count++) {
                sizeFactor = rand() % 0x1000 + 0x800;
                eeriePlaces[place].x = thisTask->x + rand() % thisTask->stepY - thisTask->stepX;
                eeriePlaces[place].y = thisTask->y - rand() % thisTask->valueB + thisTask->stepZ;
                eeriePlaces[place].z = thisTask->z + rand() % thisTask->stepY - thisTask->stepX;
                theSize = thisTask->valueC * sizeFactor >> 12;
                eeriePlaces[place].size = theSize;
                place++;
                if (place >= 222) {
                    place = 0;
                }
            }
            eerieNextPlace = place;
        }
        if (thisTask->frame == 40) {
            for (count = 0; count < 10; count++) {
                if (eerieTargets & 1 << count) {
                    ShowTargetHit(count);
                }
            }
        }
        if (thisTask->frame >= 48) {
            thisTask->state = 0xffff;
        }
        thisTask->frame++;
    }
}

/* WHAT IT DOES: Draws four pictures of the eerie cloud.
 * HOW: Plays the sprite once, 12 frames, at the four places that belong to the task.
 * Entry: none; reads the running effect task; valueD is the first of the places.
 * Exit: nothing. */
/* @implements 0x005322ED ff7 DrawEeriePictures */
void DrawEeriePictures(void)
{
    ShownEffectTask *task;
    int place;
    int count;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    eerieCloudFrame = task->frame;
    place = task->valueD;
    eerieCloudAnimation = GetSecondOfSet(0, eerieCloudDrawings);
    eerieCloudTexture = GetSpriteOfSet(0, eerieCloudDrawings);
    for (count = 0; count < 4; count++) {
        PlaceScaledBillboard((EffectScratchVector *)(place * 16 + (int)&eeriePlaces[0].x), eeriePlaces[place].size, -(eeriePlaces[place].size >> 2));
        effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&eerieCloudAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
        place++;
        if (place >= 222) {
            place = 0;
        }
    }
    if (task->frame >= 11) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}
