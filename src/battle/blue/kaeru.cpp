#include "game.h"

/* WHAT IT DOES: Loads the drawings of the enemy skill Frog Song, unless they are loaded
 *      already.
 * HOW: Does nothing while the battle has no resources. Fills in a request with the folder
 *      blue/kaeru and asks for 2 drawings; frogSongDrawings remembers the set.
 * Entry: nothing.
 * Exit: nothing; frogSongDrawings holds the set. */
/* @implements 0x0056FF40 ff7 LoadFrogSongDrawings */
void LoadFrogSongDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int pool;
    int requestWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !frogSongDrawings) {
        fileCount = 2;
        theFileList = frogSongFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("blue/kaeru", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&frogSongDrawings, (void *)pool);
    }
}

/* WHAT IT DOES: Starts the effect of the enemy skill Frog Song.
 * HOW: Loads the drawings first, then starts the tasks.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x0056FFD0 ff7 StartFrogSongEffect */
void StartFrogSongEffect(int targets, int attacker)
{
    LoadFrogSongDrawings();
    BeginFrogSong(targets, attacker);
}

/* WHAT IT DOES: Starts the tasks of Frog Song, takes its target and plays its sound.
 * HOW: The first task changes the packet buffer each frame. The first actor of the mask is the
 *      target. The ring of pictures begins again at its first place.
 * Entry: the mask of the targets and the actor that uses the skill, which is not used.
 * Exit: nothing; frogSongTarget is set. */
/* @implements 0x0056FFEA ff7 BeginFrogSong */
void BeginFrogSong(int targets, int attacker)
{
    int count;
    int slot;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    slot = 0;
    for (count = 0; slot < 10; slot++) {
        if (targets & 1 << slot) {
            count++;
            if (count == 1) {
                frogSongTarget = slot;
            }
        }
    }
    StartEffectTask((int)SetUpFrogSong);
    frogSongNextPicture = 0;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 155);
}

/* WHAT IT DOES: Sets up the two tasks of Frog Song at the target: the one for the pictures
 *      around it and the one for the notes.
 * HOW: Ends itself at once. The sizes come from the radius of the target, at most 1266. The
 *      pictures reach up to twice the height of the middle of the target.
 * Entry: frogSongTarget.
 * Exit: nothing; the tasks are started. */
/* @implements 0x00570090 ff7 SetUpFrogSong */
void SetUpFrogSong(void)
{
    MovingEffectTask *task;
    EffectTask *noteTask;
    int size;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunFrogSong)];
    GetActorBonePosition(frogSongTarget, battleActorStates[frogSongTarget].centerPart, (PointWork *)((int)task + 4));
    size = battleActorStates[frogSongTarget].bodyRadius + 224;
    if (size > 0x4f2) {
        size = 0x4f2;
    }
    task->stepX = size;
    task->stepY = task->stepX * 2;
    task->stepZ = -(task->y * 2);
    task->valueC = (size << 12) / 450;
    noteTask = &effectTasks[StartEffectTask((int)StartFrogSongNotes)];
    *(Block8 *)((char *)noteTask + 4) = *(Block8 *)((char *)task + 4);
    noteTask->stepX = (size << 12) / 0x5dc;
    noteTask->stepY = size;
}

/* WHAT IT DOES: Runs Frog Song: puts pictures at random places around the target and shows the
 *      hit.
 * HOW: Frames 18 to 53 each write four pictures into the ring of 222 and start a task that
 *      draws them. Frame 17 plays the second sound, frame 30 shows the hit, and frame 60 ends
 *      the effect.
 * Entry: the running task.
 * Exit: nothing. */
/* @implements 0x005701B4 ff7 RunFrogSong */
void RunFrogSong(void)
{
    MovingEffectTask *running;
    ShownEffectTask *pictureTask;
    int sizeFactor;
    int place;
    int number;
    int unused;

    if (battlePaused) {
    } else {
        running = (MovingEffectTask *)&effectTasks[currentEffectTask];
        if (running->frame > 17 && running->frame < 54) {
            place = frogSongNextPicture;
            pictureTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawFrogSongPictures)];
            pictureTask->valueD = place;
            for (number = 0; number < 4; number++) {
                sizeFactor = rand() % 0x1000 + 0x800;
                frogSongPictures[place].x = running->x + rand() % running->stepY - running->stepX;
                frogSongPictures[place].y = -(rand() % running->stepZ);
                frogSongPictures[place].z = running->z + rand() % running->stepY - running->stepX;
                frogSongPictures[place].size = running->valueC * sizeFactor >> 12;
                place++;
                if (place >= 222) {
                    place = 0;
                }
            }
            frogSongNextPicture = place;
        }
        if (running->frame == 17) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)running + 4)), 308);
        }
        if (running->frame == 30) {
            ShowTargetHit(frogSongTarget);
        }
        if (running->frame >= 60) {
            running->state = 0xffff;
        }
        running->frame++;
    }
}

/* WHAT IT DOES: Draws the four pictures of one frame of Frog Song.
 * HOW: Plays one frame of the animation each frame and ends at frame 11.
 * Entry: the running task, which holds the first of its pictures.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x00570387 ff7 DrawFrogSongPictures */
void DrawFrogSongPictures(void)
{
    ShownEffectTask *task;
    int place;
    int number;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    frogSongPictureFrame = task->frame;
    place = task->valueD;
    frogSongPictureAnimation = GetSecondOfSet(0, frogSongDrawings);
    frogSongPictureTexture = GetSpriteOfSet(0, frogSongDrawings);
    for (number = 0; number < 4; number++) {
        PlaceScaledBillboard((EffectScratchVector *)((int)&frogSongPictures[0].x + place * 8), frogSongPictures[place].size, -(frogSongPictures[place].size >> 2));
        effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&frogSongPictureAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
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

/* WHAT IT DOES: Sends out the notes of Frog Song and works out the turn that makes their circle
 *      face the camera.
 * HOW: Turns the front vector to the level direction of the camera and keeps the matrix. Frames
 *      1 to 20 each start a note, an eighth of a turn from the one before.
 * Entry: the running task, with the size and the speed.
 * Exit: nothing; frogSongNoteMatrix is set. */
/* @implements 0x005704A1 ff7 StartFrogSongNotes */
void StartFrogSongNotes(void)
{
    EffectTask *task;
    MovingEffectTask *noteTask;
    int theToCameraX;
    int theToCameraY;
    int toCameraZ;
    int unused[2];
    int theAxis[4];
    int myCameraDirection[4];
    int turnAngle;

    task = &effectTasks[currentEffectTask];
    theToCameraX = cameraEyeX - task->x;
    theToCameraY = 0;
    toCameraZ = cameraEyeZ - task->z;
    PsxVectorNormal((EffectScratchWork *)&theToCameraX, (EffectScratchWork *)myCameraDirection);
    turnAngle = AngleBetweenVectors((ScaleWork *)frogSongForward, (ScaleWork *)myCameraDirection, (EffectScratchWork *)theAxis);
    BuildAxisAngleMatrix(turnAngle, (PsxMatrix *)frogSongNoteMatrix, (EffectScratchWork *)theAxis);
    if (battlePaused) {
    } else {
        if (task->frame >= 1 && task->frame <= 20) {
            noteTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFrogSongNote)];
            *(Block8 *)((char *)noteTask + 4) = *(Block8 *)((char *)task + 4);
            noteTask->stepX = task->stepX;
            noteTask->stepZ = (7 - (task->frame & 7)) * 512;
            noteTask->valueB = 96;
            noteTask->stepC = task->stepY >> 2;
            noteTask->valueC = noteTask->stepC;
        }
        if (task->frame > 20) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one note of Frog Song as it winds outwards.
 * HOW: The distance grows by the same step and the angle by 96 each frame. The colour is only
 *      set from frame 8, when the note gets dark; a younger note takes the one that was set
 *      last. The task ends at frame 12.
 * Entry: the running task.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x005705F8 ff7 DrawFrogSongNote */
void DrawFrogSongNote(void)
{
    int matrix[8];
    MovingEffectTask *task;
    s16 place[2];
    s16 placeZ;
    s16 angles[2];
    s16 oneTurnZ;
    u8 level;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    angles[0] = 0;
    angles[1] = 0;
    oneTurnZ = task->stepZ;
    place[0] = 0;
    place[1] = -task->valueC;
    placeZ = 0;
    PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)matrix);
    PsxApplyMatrixSV((PsxMatrix *)matrix, (EffectScratchVector *)place, (PointWork *)place);
    PsxApplyMatrixSV((PsxMatrix *)frogSongNoteMatrix, (EffectScratchVector *)place, (PointWork *)place);
    place[0] += task->x;
    place[1] += task->y;
    placeZ += task->z;
    if (task->frame >= 8) {
        level = 128 - (task->frame - 8) * 32;
        frogSongNoteBlue = level;
        frogSongNoteGreen = frogSongNoteBlue;
        frogSongNoteRed = frogSongNoteGreen;
    }
    PlaceScaledBillboard((EffectScratchVector *)place, task->stepX, -(task->stepX >> 2));
    frogSongNoteAnimation = GetSecondOfSet(1, frogSongDrawings);
    frogSongNoteTexture = GetSpriteOfSet(1, frogSongDrawings);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&frogSongNoteAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 12) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->stepZ += task->valueB;
        task->valueC += task->stepC;
        task->frame++;
    }
}
