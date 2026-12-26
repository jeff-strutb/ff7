#include "game.h"

/* WHAT IT DOES: Loads the sprite of the song.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for one sprite of the folder SPECIAL/UTAGOE with keep kind 0: a musical note.
 * Entry: nothing.
 * Exit: the set of the song is loaded. */
/* @implements 0x00530CA0 ff7 LoadSongEffect */
void LoadSongEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !songSet) {
        myDrawingCount = 1;
        drawings = songFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/UTAGOE", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&songSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the tasks of the song and plays its sound.
 * HOW: Starts the task that changes the packet buffers of the effects and the one that prepares
 *      the notes. The sound comes from the side of the middle of the targets.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00530D30 ff7 StartSongNotes */
void StartSongNotes(int targets, int user)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)PrepareSong);
    songTargets = targets;
    songSinger = user;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 367);
}

/* WHAT IT DOES: Notes where the singer is and what field the notes fly to, and starts the task
 *      that runs the song.
 * HOW: The field is 5120 units wide and deep, with the middle of the targets in its middle, and
 *      2304 units high from the ground up. Ends at once.
 * Entry: none; reads the running effect task.
 * Exit: the new task holds the middle of the field, its half and full width, its height and the
 *        size of the notes. */
/* @implements 0x00530D8D ff7 PrepareSong */
void PrepareSong(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    GetActorBonePosition(songSinger, battleActorStates[songSinger].centerPart, (PointWork *)&songSingerX);
    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunSong)];
    GetTargetsCentre(songTargets, (PointWork *)((int)task + 4));
    task->y = 0xfa00;
    task->stepX = 0xa00;
    task->stepY = task->stepX * 2;
    task->stepZ = -(task->y >> 1);
    task->valueB = task->stepZ * 2 + task->stepZ;
    task->stepZ += task->stepZ;
    task->valueC = 0xa3d;
}

/* WHAT IT DOES: Runs the song: the notes, the light of the stage and the hits.
 * HOW: From frame 2 to 39 two notes a frame leave the middle of the singer for random places of
 *      the field, which they reach in 21 frames. Each gets a random growth and a random pace of
 *      its sway. The width of the sway is made from a number that is never set, so it is
 *      whatever lies in that place. The stage gets dark by a quarter in 8 frames and light
 *      again from frame 52 on. On frame 53 all targets show their hit. Ends on frame 60. Halts
 *      while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00530E73 ff7 RunSong */
void RunSong(void)
{
    MovingEffectTask *running;
    MovingEffectTask *child;
    int distanceSquaredKept;
    int randomSize;
    int curI;
    int goalZ;
    int goalY;
    int goalX;
    int curWayX;
    int curWayY;
    int wayZ;
    int unused;
    s16 darkness;

    if (battlePaused) {
    } else {
        running = (MovingEffectTask *)&effectTasks[currentEffectTask];
        if (running->frame > 1 && running->frame < 40) {
            for (curI = 0; curI < 2; curI++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSongNote)];
                *(Block8 *)((char *)child + 4) = *(Block8 *)&songSingerX;
                child->valueA = 0;
                goalX = running->x + rand() % running->stepY - running->stepX;
                goalY = running->y - rand() % running->valueB + running->stepZ;
                goalZ = running->z + rand() % running->stepY - running->stepX;
                curWayX = goalX - songSingerX;
                curWayY = goalY - songSingerY;
                wayZ = goalZ - songSingerZ;
                child->stepX = curWayX / 21;
                child->stepY = curWayY / 21;
                child->stepZ = wayZ / 21;
                child->valueC = 0;
                randomSize = rand() % 0x1000 + 0x800;
                child->stepC = (running->valueC * randomSize >> 12) / 13;
                child->valueD = PsxSquareRoot0(distanceSquaredKept) >> 5;
                child->valueB = rand() % 96 + 220;
                child->stepD = child->valueB;
            }
        }
        if (running->frame < 8) {
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
            darkness = running->frame * 128;
        } else if (running->frame >= 52) {
            darkness = 0x400 - (running->frame - 52) * 128;
            if (darkness < 0) {
                darkness = 0;
            }
        } else {
            darkness = 0x400;
        }
        if (running->frame == 53) {
            for (curI = 0; curI < 10; curI++) {
                if (songTargets & 1 << curI) {
                    ShowTargetHit(curI);
                }
            }
        }
        if (running->frame >= 60) {
            darkness = 0;
            running->state = 0xffff;
        }
        stageFadeLevel = darkness;
        running->frame++;
    }
}

/* WHAT IT DOES: Moves and draws one note.
 * HOW: A sprite that faces the camera, moved toward it by a quarter of its size. It grows for
 *      13 frames, gets darker by 16 a frame from frame 14 on and ends on frame 22. On its
 *      straight way it sways up and down along a sine wave; the last sway is kept so that only
 *      the change is added, and the sway gets wider by a sixteenth each frame. Nothing moves
 *      while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053115B ff7 DrawSongNote */
void DrawSongNote(void)
{
    MovingEffectTask *task;
    int notUsed[2];
    s16 sway;
    u8 brightness;

    songNoteAnimation = GetSecondOfSet(0, songSet);
    songNoteTexture = GetSpriteOfSet(0, songSet);
    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (task->frame >= 14) {
        brightness = 128 - (task->frame - 14) * 16;
    } else {
        brightness = 128;
    }
    songNoteBlue = brightness;
    songNoteGreen = songNoteBlue;
    songNoteRed = songNoteGreen;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueC, -(task->valueC >> 2));
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&songNoteAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 22) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        *(int *)&sway = (task->valueD * PsxSin(task->stepD) >> 12) - task->valueA;
        task->y -= sway;
        task->valueA = sway;
        task->valueD += task->valueD >> 4;
        task->stepD += task->valueB;
        if (task->frame < 13) {
            task->valueC += task->stepC;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Starts the effect of an enemy attack in which a song is sung; no enemy uses it.
 * HOW: Starts the tasks first and loads the sprite after that.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00531342 ff7 StartSongEffect */
void StartSongEffect(int targets, int user)
{
    StartSongNotes(targets, user);
    LoadSongEffect();
}
