#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named KOROSI,
 *      killing, unless they are there already.
 * HOW: Asks for the 2 files of the folder SPECIAL/KOROSI with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x00519060 ff7 LoadKorosiDrawings */
void LoadKorosiDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !korosiSet) {
        fileCount = 2;
        drawings = korosiFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("special/korosi", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&korosiSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that strikes its target three times and
 *      wraps it in a glow. The game's name for its files is KOROSI, killing.
 * HOW: Loads the drawings when needed and starts the tasks.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005190F0 ff7 StartKorosiEffect */
void StartKorosiEffect(int targets, int attacker)
{
    LoadKorosiDrawings();
    StartKorosiTasks(targets, attacker);
}

/* WHAT IT DOES: Starts the tasks of the Korosi attack and notes its target.
 * HOW: Starts the task that swaps the packet buffers. Only the first target of the mask is
 *      used. Sets the mark that the matrix of the strikes is still to be made.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0051910A ff7 StartKorosiTasks */
void StartKorosiTasks(int targets, int attacker)
{
    int found;
    int i;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    i = 0;
    for (found = 0; i < 10; i++) {
        if (targets & 1 << i) {
            found++;
            if (found == 1) {
                korosiTarget = i;
            }
        }
    }
    StartEffectTask((int)PlaceKorosi);
    korosiMatrixWanted = 1;
}

/* WHAT IT DOES: Finds the place and the size for the Korosi attack and starts its main task.
 * HOW: The size is the radius of the target plus 224, at most 1266. Brings the three directions
 *      of the strikes to length 1. The task runs only once.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00519194 ff7 PlaceKorosi */
void PlaceKorosi(void)
{
    MovingEffectTask *task;
    int i;
    int size;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunKorosi)];
    GetActorBonePosition(korosiTarget, battleActorStates[korosiTarget].centerPart, (PointWork *)((int)task + 4));
    size = battleActorStates[korosiTarget].bodyRadius + 224;
    if (size > 0x4f2) {
        size = 0x4f2;
    }
    task->stepX = size;
    task->stepY = size * 2;
    task->stepZ = -(task->y >> 1);
    task->valueB = task->stepZ * 2;
    task->valueC = 0;
    for (i = 0; i < 3; i++) {
        PsxVectorNormal((EffectScratchWork *)(i * 16 + (int)&korosiStrikeDirections[0].x), (EffectScratchWork *)(i * 16 + (int)&korosiStrikeDirections[0].x));
    }
}

/* WHAT IT DOES: Runs the Korosi attack frame by frame.
 * HOW: Frames 2, 6 and 9 show a strike on three sides of the target, at a random distance and
 *      in a random size. The first time a matrix is made that turns the strikes towards the
 *      camera. Sound 421 comes on frame 2, the glow with sound 420 on frame 12, and the hit
 *      with sound 424 on frame 35. The task ends on frame 40. Stands still while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005192A6 ff7 RunKorosi */
void RunKorosi(void)
{
    MovingEffectTask *task;
    EffectTask *started;
    s16 offset[2];
    s16 offsetZVar;
    int viewX;
    int wayY;
    int viewZNow;
    int theUnused;
    int baseSize;
    int ownFactor;
    int turnAxis[4];
    int viewDirectionKept[4];
    int angle;

    if (battlePaused) {
    } else {
        task = (MovingEffectTask *)&effectTasks[currentEffectTask];
        if (task->frame == 2 || (task->frame == 6 || task->frame == 9)) {
            if (korosiMatrixWanted) {
                viewX = cameraEyeX - task->x;
                wayY = 0;
                viewZNow = cameraEyeZ - task->z;
                PsxVectorNormal((EffectScratchWork *)&viewX, (EffectScratchWork *)viewDirectionKept);
                angle = AngleBetweenVectors((ScaleWork *)korosiForward, (ScaleWork *)viewDirectionKept, (EffectScratchWork *)turnAxis);
                BuildAxisAngleMatrix(angle, (PsxMatrix *)korosiMatrix, (EffectScratchWork *)turnAxis);
                korosiMatrixWanted = 0;
            }
            started = &effectTasks[StartEffectTask((int)DrawKorosiStrike)];
            *(Block8 *)((char *)started + 4) = *(Block8 *)((char *)task + 4);
            ownFactor = rand() % (task->stepX >> 1) + (task->stepX >> 1);
            offset[0] = korosiStrikeDirections[task->valueC].x * ownFactor >> 12;
            offset[1] = korosiStrikeDirections[task->valueC].y * ownFactor >> 12;
            offsetZVar = 0;
            PsxApplyMatrixSV((PsxMatrix *)korosiMatrix, (EffectScratchVector *)offset, (PointWork *)offset);
            started->x += offset[0];
            started->y += offset[1];
            started->z += offsetZVar;
            ownFactor = rand() % 0x800 + 0xa00;
            baseSize = (task->stepX << 12) / 350;
            started->stepX = baseSize * ownFactor >> 12;
            task->valueC++;
        }
        if (task->frame == 2) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 421);
        }
        if (task->frame == 12) {
            started = &effectTasks[StartEffectTask((int)DrawKorosiGlow)];
            *(Block8 *)((char *)started + 4) = *(Block8 *)((char *)task + 4);
            started->stepX = (task->stepX << 12) / 800;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 420);
        }
        if (task->frame == 35) {
            ShowTargetHit(korosiTarget);
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 424);
        }
        if (task->frame >= 40) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the glow round the target of the Korosi attack.
 * HOW: One fixed picture is brought nearer to the camera by a quarter of its size. It gets
 *      brighter for 6 frames, darker from frame 17 and ends on frame 25. Stands still while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051959A ff7 DrawKorosiGlow */
void DrawKorosiGlow(void)
{
    EffectTask *thisTask;
    PsxTurnMatrix *pictureMatrix;
    u8 brightness;

    thisTask = &effectTasks[currentEffectTask];
    if (thisTask->frame < 6) {
        brightness = thisTask->frame * 16;
    } else if (thisTask->frame >= 17) {
        brightness = 96 - (thisTask->frame - 17) * 12;
    } else {
        brightness = 96;
    }
    korosiGlowBlue = brightness;
    korosiGlowGreen = korosiGlowBlue;
    korosiGlowRed = korosiGlowGreen;
    korosiGlowSprite = GetSecondOfSet(1, korosiSet);
    korosiGlowTexture = GetSpriteOfSet(1, korosiSet);
    pictureMatrix = PlaceScaledBillboard((EffectScratchVector *)((int)thisTask + 4), thisTask->stepX, -(thisTask->stepX >> 2));
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&korosiGlowSprite, battleOrderingTable + 112, 12, effectPacketPointer);
    if (thisTask->frame >= 25) {
        thisTask->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        thisTask->frame++;
    }
}

/* WHAT IT DOES: Draws one strike on the target of the Korosi attack.
 * HOW: The picture is brought nearer to the camera by a quarter of its size, shows one frame
 *      after the other and ends on frame 11. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005196C4 ff7 DrawKorosiStrike */
void DrawKorosiStrike(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    korosiStrikeFrame = task->frame;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->stepX, -(task->stepX >> 2));
    korosiStrikeSprite = GetSecondOfSet(0, korosiSet);
    korosiStrikeTexture = GetSpriteOfSet(0, korosiSet);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&korosiStrikeSprite, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 11) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}
