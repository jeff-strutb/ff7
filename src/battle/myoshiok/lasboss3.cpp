#include "game.h"

/* WHAT IT DOES: Loads the pictures, models and sounds of Super Nova, the great attack of the
 *      last boss.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. First
 *      lets go of sprites of the battle and the stage parts 6 and 7 to make room. Asks for 56
 *      drawings of the folder weapon/s_nova with keep kind 0, then for eleven sounds.
 * Entry: nothing.
 * Exit: the drawing set and the sounds of Super Nova are loaded. */
/* @implements 0x00439970 ff7 LoadSuperNovaEffect */
void LoadSuperNovaEffect(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestRoom[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !superNovaDrawings) {
        FreeEffectSheets(battleResources);
        FreeStagePart(6, *(int *)battleResources);
        FreeStagePart(7, *(int *)battleResources);
        fileCount = 56;
        files = superNovaFiles;
        resourcePart = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("weapon/s_nova", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&superNovaDrawings, (void *)resourcePart);
        LoadSoundEffect(306, 0);
        LoadSoundEffect(304, 0);
        LoadSoundEffect(437, 0);
        LoadSoundEffect(250, 0);
        LoadSoundEffect(163, 0);
        LoadSoundEffect(130, 0);
        LoadSoundEffect(572, 0);
        LoadSoundEffect(393, 0);
        LoadSoundEffect(383, 0);
        LoadSoundEffect(386, 0);
        LoadSoundEffect(743, 0);
    }
}

/* WHAT IT DOES: Starts the effect of Super Nova.
 * HOW: Hands over to the routine that sets it up.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00439AE1 ff7 StartSuperNovaEffect */
void StartSuperNovaEffect(int targets, int caster)
{
    SetUpSuperNova(targets, caster);
}

/* WHAT IT DOES: Sets Super Nova up: loads everything, notes who takes part, and starts the task
 *      that waits for the stage.
 * HOW: Makes the matrix the camera's way is told in, without turn or shift. Loads the stage
 *      file apart and takes the memory for the drawing packets. Keeps the display flags of all
 *      ten actors to put them back later. Marks the camera as taken by an effect.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: the state of the effect is set. */
/* @implements 0x00439AF6 ff7 SetUpSuperNova */
void SetUpSuperNova(int targets, int caster)
{
    int unused;
    s16 slot;

    superNovaTargets = targets;
    superNovaCaster = caster;
    StartEffectTask((int)WaitForSuperNovaStage);
    PsxRotMatrixYXZ((EffectScratchVector *)superNovaCameraTurn, (PsxMatrix *)superNovaCameraMatrix);
    superNovaCameraMatrixZ = 0;
    superNovaCameraMatrixY = superNovaCameraMatrixZ;
    superNovaCameraMatrixX = superNovaCameraMatrixY;
    LoadSuperNovaEffect();
    superNovaStageFile = LoadSuperNovaStage();
    superNovaPacketBuffer = (PsxTexturedQuad *)GetPrimitiveBuffer();
    superNovaPacketBufferCopyA = superNovaPacketBuffer;
    superNovaPacketBufferCopyB = superNovaPacketBufferCopyA;
    for (slot = 0; slot < 10; slot++) {
        superNovaActorFlags[slot] = battleActorStates[slot].displayFlags;
    }
    superNovaSpaceShown = 0;
    superNovaFinished = 0;
    cinematicEffectActive = 1;
}

/* WHAT IT DOES: Task that waits until the rings of the stage stand apart, then starts the
 *      camera and the time line of Super Nova.
 * HOW: Compares the turns of the three stage nodes in pairs. As long as all three lie within
 *      256 of each other, 4096 being a full circle, it goes on waiting. Halts while the battle
 *      is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00439BDB ff7 WaitForSuperNovaStage */
void WaitForSuperNovaStage(void)
{
    s16 apartCount;
    s16 gap;
    s16 *task;

    task = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    if (battlePaused) {
        return;
    }
    apartCount = 0;
    gap = (stageNode1TurnZ & 0xfff) - (stageNode2TurnZ & 0xfff) >= 0 ? (stageNode1TurnZ & 0xfff) - (stageNode2TurnZ & 0xfff) : -((stageNode1TurnZ & 0xfff) - (stageNode2TurnZ & 0xfff));
    if (gap > 0x800) {
        gap = 0x1000 - gap;
    }
    if (gap > 256) {
        apartCount++;
    }
    gap = (stageNode1TurnZ & 0xfff) - (stageNode3TurnZ & 0xfff) >= 0 ? (stageNode1TurnZ & 0xfff) - (stageNode3TurnZ & 0xfff) : -((stageNode1TurnZ & 0xfff) - (stageNode3TurnZ & 0xfff));
    if (gap > 0x800) {
        gap = 0x1000 - gap;
    }
    if (gap > 256) {
        apartCount++;
    }
    gap = (stageNode2TurnZ & 0xfff) - (stageNode3TurnZ & 0xfff) >= 0 ? (stageNode2TurnZ & 0xfff) - (stageNode3TurnZ & 0xfff) : -((stageNode2TurnZ & 0xfff) - (stageNode3TurnZ & 0xfff));
    if (gap > 0x800) {
        gap = 0x1000 - gap;
    }
    if (gap > 256) {
        apartCount++;
    }
    if (apartCount) {
        StartSuperNovaCamera((int)superNovaCameraScript, (int)superNovaCameraMatrix, superNovaCaster);
        StartEffectTask((int)RunSuperNova);
        *task = 0xffff;
    }
}

/* WHAT IT DOES: Starts the task that moves the camera by a script.
 * HOW: Puts the script, the matrix and the actor into the record of the task.
 * Entry: the script, the matrix its places are told in, and the actor used where the script
 *        names none.
 * Exit: nothing. */
/* @implements 0x00439E10 ff7 StartSuperNovaCamera */
void StartSuperNovaCamera(int cameraScript, int matrix, int actor)
{
    ScriptedEffectTask *task;

    task = (ScriptedEffectTask *)&effectTasks[StartEffectTask((int)RunSuperNovaCamera)];
    task->script = (s16 *)cameraScript;
    task->parentMatrix = (PsxTurnMatrix *)matrix;
    task->actorOrPage = actor;
}

/* WHAT IT DOES: Moves the camera and the point it looks at by a script.
 * HOW: Bit 0x40 of a script word chooses the camera, otherwise the word is for the point looked
 *      at; the low six bits are the command. 0 waits; 1 sets a place; 2 moves evenly to a
 *      place; 3 goes along a line while the distance to the other point changes evenly; 4
 *      reaches a place with a movement that changes evenly; 5 reaches a place with a slow start
 *      or end; 6 ties the point to an actor and a body part, actor 0 being the one that
 *      attacks; 7 unties it; 8 sets the distance of the projection; 9 waits and leaves the
 *      camera to others. Any other word ends the task. Words are read until both points have
 *      frames to wait for. The places are then turned by the matrix and, when tied, added to
 *      the actor's place. Movement stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: the place of the camera and the point it looks at are set. */
/* @implements 0x00439E50 ff7 RunSuperNovaCamera */
void RunSuperNovaCamera(void)
{
    s16 scriptWord;
    PsxShortVector *theOtherEnd;
    EffectScratchVector *vector;
    int index;
    int curFlag;
    ScriptedEffectTask *task;
    EffectScratchWork *place;
    int progress;

    task = (ScriptedEffectTask *)&effectTasks[currentEffectTask];
    vector = (EffectScratchVector *)GetScratchpad(0);
    theOtherEnd = (PsxShortVector *)((int)vector + 8);
    place = (EffectScratchWork *)((int)theOtherEnd + 8);
    if (!battlePaused) {
        if (!task->frame) {
            superNovaEyeFramesLeft = 0;
            superNovaLookFramesLeft = 0;
            superNovaEyeActor = 0xffff;
            superNovaLookActor = 0xffff;
            task->frame = 1;
        }
        while (!superNovaEyeFramesLeft || !superNovaLookFramesLeft) {
            scriptWord = *task->script;
            task->script++;
            if (scriptWord & 0x40) {
                superNovaCameraPoint = (SuperNovaCameraPoint *)&superNovaEyeCommand;
                superNovaOtherCameraPoint = (SuperNovaCameraPoint *)&superNovaLookCommand;
            } else {
                superNovaCameraPoint = (SuperNovaCameraPoint *)&superNovaLookCommand;
                superNovaOtherCameraPoint = (SuperNovaCameraPoint *)&superNovaEyeCommand;
            }
            superNovaCameraPoint->command = scriptWord & ~0xc0;
            switch ((u32)superNovaCameraPoint->command) {
            case 0:
                superNovaCameraPoint->framesLeft = ReadSuperNovaCameraFrames((int *)((int)task + 12));
                break;
            case 1:
                superNovaCameraPoint->x = *task->script;
                task->script++;
                superNovaCameraPoint->y = *task->script;
                task->script++;
                superNovaCameraPoint->z = *task->script;
                task->script++;
                break;
            case 2:
                superNovaCameraPoint->framesLeft = ReadSuperNovaCameraFrames((int *)((int)task + 12));
                superNovaCameraPoint->stepX = (*task->script - superNovaCameraPoint->x) / superNovaCameraPoint->framesLeft;
                task->script++;
                superNovaCameraPoint->stepY = (*task->script - superNovaCameraPoint->y) / superNovaCameraPoint->framesLeft;
                task->script++;
                superNovaCameraPoint->stepZ = (*task->script - superNovaCameraPoint->z) / superNovaCameraPoint->framesLeft;
                task->script++;
                break;
            case 3:
                vector->x = superNovaOtherCameraPoint->x - superNovaCameraPoint->x;
                vector->y = superNovaOtherCameraPoint->y - superNovaCameraPoint->y;
                vector->z = superNovaOtherCameraPoint->z - superNovaCameraPoint->z;
                superNovaCameraPoint->distance = PsxSquareRoot0(vector->x * vector->x + vector->y * vector->y + vector->z * vector->z);
                *(Block8 *)((char *)superNovaCameraPoint + 24) = *(Block8 *)((char *)superNovaCameraPoint + 16);
                superNovaCameraPoint->framesLeft = ReadSuperNovaCameraFrames((int *)((int)task + 12));
                vector->x = *task->script;
                task->script++;
                vector->y = *task->script;
                task->script++;
                vector->z = *task->script;
                task->script++;
                superNovaCameraPoint->stepX = (vector->x - superNovaCameraPoint->x) / superNovaCameraPoint->framesLeft;
                superNovaCameraPoint->stepY = (vector->y - superNovaCameraPoint->y) / superNovaCameraPoint->framesLeft;
                superNovaCameraPoint->stepZ = (vector->z - superNovaCameraPoint->z) / superNovaCameraPoint->framesLeft;
                switch (superNovaOtherCameraPoint->command) {
                case 2:
                    theOtherEnd->x = superNovaOtherCameraPoint->x + superNovaOtherCameraPoint->stepX * superNovaOtherCameraPoint->framesLeft;
                    theOtherEnd->y = superNovaOtherCameraPoint->y + superNovaOtherCameraPoint->stepY * superNovaOtherCameraPoint->framesLeft;
                    theOtherEnd->z = superNovaOtherCameraPoint->z + superNovaOtherCameraPoint->stepZ * superNovaOtherCameraPoint->framesLeft;
                    break;
                default:
                    theOtherEnd->x = superNovaOtherCameraPoint->x;
                    theOtherEnd->y = superNovaOtherCameraPoint->y;
                    theOtherEnd->z = superNovaOtherCameraPoint->z;
                }
                vector->x -= theOtherEnd->x;
                vector->y -= theOtherEnd->y;
                vector->z -= theOtherEnd->z;
                superNovaCameraPoint->distanceStep = (PsxSquareRoot0(vector->x * vector->x + vector->y * vector->y + vector->z * vector->z) - superNovaCameraPoint->distance) / superNovaCameraPoint->framesLeft;
                break;
            case 4:
                superNovaCameraPoint->framesLeft = ReadSuperNovaCameraFrames((int *)((int)task + 12));
                vector->x = *task->script - superNovaCameraPoint->x;
                task->script++;
                vector->y = *task->script - superNovaCameraPoint->y;
                task->script++;
                vector->z = *task->script - superNovaCameraPoint->z;
                task->script++;
                superNovaCameraPoint->baseX = (vector->x - superNovaCameraPoint->stepX * superNovaCameraPoint->framesLeft) * 2 / (superNovaCameraPoint->framesLeft * superNovaCameraPoint->framesLeft);
                superNovaCameraPoint->baseY = (vector->y - superNovaCameraPoint->stepY * superNovaCameraPoint->framesLeft) * 2 / (superNovaCameraPoint->framesLeft * superNovaCameraPoint->framesLeft);
                superNovaCameraPoint->baseZ = (vector->z - superNovaCameraPoint->stepZ * superNovaCameraPoint->framesLeft) * 2 / (superNovaCameraPoint->framesLeft * superNovaCameraPoint->framesLeft);
                break;
            case 5:
                superNovaCameraPoint->framesLeft = ReadSuperNovaCameraFrames((int *)((int)task + 12));
                superNovaCameraPoint->easing = *task->script;
                task->script++;
                superNovaCameraPoint->distance = 0;
                superNovaCameraPoint->distanceStep = 0x1000 / superNovaCameraPoint->framesLeft;
                superNovaCameraPoint->baseX = superNovaCameraPoint->x;
                superNovaCameraPoint->baseY = superNovaCameraPoint->y;
                superNovaCameraPoint->baseZ = superNovaCameraPoint->z;
                superNovaCameraPoint->stepX = *task->script - superNovaCameraPoint->x;
                task->script++;
                superNovaCameraPoint->stepY = *task->script - superNovaCameraPoint->y;
                task->script++;
                superNovaCameraPoint->stepZ = *task->script - superNovaCameraPoint->z;
                task->script++;
                break;
            case 6:
                if (!(superNovaCameraPoint->actor = *task->script++)) {
                    superNovaCameraPoint->actor = task->actorOrPage;
                }
                superNovaCameraPoint->bone = *task->script;
                task->script++;
                break;
            case 7:
                superNovaCameraPoint->actor = 0xffff;
                break;
            case 9:
                superNovaCameraPoint->framesLeft = ReadSuperNovaCameraFrames((int *)((int)task + 12));
                break;
            case 8:
                battleViewDistance = *task->script;
                task->script++;
                break;
            default:
                task->state = 0xffff;
                return;
            }
        }
        superNovaCameraPoint = (SuperNovaCameraPoint *)&superNovaEyeCommand;
        superNovaOtherCameraPoint = (SuperNovaCameraPoint *)&superNovaLookCommand;
        for (index = 0; index < 2; index++) {
            switch ((u32)superNovaCameraPoint->command) {
            case 0:
                break;
            case 4:
                superNovaCameraPoint->stepX += superNovaCameraPoint->baseX;
                superNovaCameraPoint->stepY += superNovaCameraPoint->baseY;
                superNovaCameraPoint->stepZ += superNovaCameraPoint->baseZ;
            case 2:
                superNovaCameraPoint->x += superNovaCameraPoint->stepX;
                superNovaCameraPoint->y += superNovaCameraPoint->stepY;
                superNovaCameraPoint->z += superNovaCameraPoint->stepZ;
                break;
            case 3:
                superNovaCameraPoint->baseX += superNovaCameraPoint->stepX;
                superNovaCameraPoint->baseY += superNovaCameraPoint->stepY;
                superNovaCameraPoint->baseZ += superNovaCameraPoint->stepZ;
                superNovaCameraPoint->distance += superNovaCameraPoint->distanceStep;
                place->x = superNovaOtherCameraPoint->x - superNovaCameraPoint->baseX;
                place->y = superNovaOtherCameraPoint->y - superNovaCameraPoint->baseY;
                place->z = superNovaOtherCameraPoint->z - superNovaCameraPoint->baseZ;
                PsxVectorNormalS(place, vector);
                superNovaCameraPoint->x = superNovaOtherCameraPoint->x - (vector->x * superNovaCameraPoint->distance >> 12);
                superNovaCameraPoint->y = superNovaOtherCameraPoint->y - (vector->y * superNovaCameraPoint->distance >> 12);
                superNovaCameraPoint->z = superNovaOtherCameraPoint->z - (vector->z * superNovaCameraPoint->distance >> 12);
                break;
            case 5:
                superNovaCameraPoint->distance += superNovaCameraPoint->distanceStep;
                progress = superNovaCameraPoint->distance;
                progress = EaseSuperNovaCamera(progress, superNovaCameraPoint->easing);
                superNovaCameraPoint->x = superNovaCameraPoint->baseX + (superNovaCameraPoint->stepX * progress >> 12);
                superNovaCameraPoint->y = superNovaCameraPoint->baseY + (superNovaCameraPoint->stepY * progress >> 12);
                superNovaCameraPoint->z = superNovaCameraPoint->baseZ + (superNovaCameraPoint->stepZ * progress >> 12);
            }
            superNovaCameraPoint->framesLeft--;
            superNovaCameraPoint = (SuperNovaCameraPoint *)&superNovaLookCommand;
            superNovaOtherCameraPoint = (SuperNovaCameraPoint *)&superNovaEyeCommand;
        }
    }
    if (task->parentMatrix) {
        if (superNovaEyeCommand != 9) {
            PsxSetRotMatrix(task->parentMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)task->parentMatrix);
            if (superNovaEyeActor == -1) {
                PsxRotTrans((EffectScratchVector *)&superNovaEyeX, place, &curFlag);
                cameraEyeX = place->x;
                cameraEyeY = place->y;
                cameraEyeZ = place->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&superNovaEyeX, place);
                if (superNovaEyeBone != -1) {
                    GetActorBonePosition(superNovaEyeActor, superNovaEyeBone, (PointWork *)vector);
                } else {
                    vector->x = battleActorStates[superNovaEyeActor].x;
                    vector->y = battleActorStates[superNovaEyeActor].y;
                    vector->z = battleActorStates[superNovaEyeActor].z;
                }
                cameraEyeX = place->x + vector->x;
                cameraEyeY = place->y + vector->y;
                cameraEyeZ = place->z + vector->z;
                PsxSetRotMatrix(task->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)task->parentMatrix);
            }
        }
        if (superNovaLookCommand != 9) {
            if (superNovaLookActor == -1) {
                PsxRotTrans((EffectScratchVector *)&superNovaLookX, place, &curFlag);
                cameraTargetX = place->x;
                cameraTargetY = place->y;
                cameraTargetZ = place->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&superNovaLookX, place);
                if (superNovaLookBone != -1) {
                    GetActorBonePosition(superNovaLookActor, superNovaLookBone, (PointWork *)vector);
                } else {
                    vector->x = battleActorStates[superNovaLookActor].x;
                    vector->y = battleActorStates[superNovaLookActor].y;
                    vector->z = battleActorStates[superNovaLookActor].z;
                }
                cameraTargetX = place->x + vector->x;
                cameraTargetY = place->y + vector->y;
                cameraTargetZ = place->z + vector->z;
            }
        }
    } else {
        if (superNovaEyeCommand != 9) {
            *(int *)&cameraEyeX = superNovaEyeX;
            *(int *)&cameraEyeZ = superNovaEyeZ;
        }
        if (superNovaLookCommand != 9) {
            *(int *)&cameraTargetX = superNovaLookX;
            *(int *)&cameraTargetZ = superNovaLookZ;
        }
    }
}

/* WHAT IT DOES: Reads a number of frames from the camera script.
 * HOW: A number below 0 stands for an entry of a table of lengths. Nothing here fills that
 *      table.
 * Entry: the address of the place in the script.
 * Exit: the number of frames; the place in the script moves on by one word. */
/* @implements 0x0043AD72 ff7 ReadSuperNovaCameraFrames */
s16 ReadSuperNovaCameraFrames(int *scriptPlace)
{
    int frames;

    frames = *(s16 *)*scriptPlace;
    *scriptPlace += 2;
    if (frames < 0) {
        frames = superNovaCameraFrameTable[-frames];
    }
    return frames;
}

/* WHAT IT DOES: Bends an even progress into one with a slow start or a slow end.
 * HOW: The high byte of the kind says how often the sine of a quarter of a circle is taken, the
 *      low byte how much of the result is mixed with the even progress. Above 0 the end is
 *      slow, below 0 the start.
 * Entry: the progress, 0 to 0x1000, and the kind.
 * Exit: the bent progress. */
/* @implements 0x0043ADAC ff7 EaseSuperNovaCamera */
int EaseSuperNovaCamera(int progress, int easing)
{
    int evenProgress;
    int curTimes;
    int index;

    evenProgress = progress;
    if (easing > 0) {
        curTimes = easing >> 8;
        for (index = 0; index < curTimes; index++) {
            progress = PsxSin(progress / 4);
        }
    } else {
        easing = -easing;
        curTimes = easing >> 8;
        progress = 0x1000 - progress;
        for (index = 0; index < curTimes; index++) {
            progress = PsxSin(progress / 4);
        }
        progress = 0x1000 - progress;
    }
    curTimes = (easing & 0xff) + 1;
    progress = progress * curTimes + evenProgress * (256 - curTimes) >> 8;
    return progress;
}

/* WHAT IT DOES: Runs the time line of Super Nova: the stage falls away, a comet crosses space
 *      and strikes the planets, the sun swells and swallows them, and the nova reaches the
 *      targets.
 * HOW: The frame number is brought down segment by segment; tasks are started at fixed frames
 *      and get the values they need. The parts are, in frames: 20 getting ready and hiding the
 *      stage, 60 the stage falling apart before the stars, 20 hiding the actors, 60 a chart of
 *      the sky, 75 and 90 formulas and the comet, 135 the galaxy, 20 rest, 85 Pluto, 50 Saturn,
 *      95 Saturn's ring, 140 Jupiter, 20 rest, 120 the inner planets, 22 the sun changing
 *      shape, 365 the swelling sun with Mercury, Venus and the Earth, 20 bringing the actors
 *      back, 240 the sun over the party, 10 rest, 70 the nova, where the hits are shown on
 *      frame 30. In the part before the nova the three party members are shaken and pulled back
 *      along z, then put back. On the last frame the end flag is set: the stage gets its light
 *      back, the stage file and two sounds are freed, the effect pictures are loaded again and
 *      the task ends. Each empty if (0) is a test the compiler left out: no code of it is left,
 *      only a gap in the order the registers are used.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the frame count of the task goes up unless the battle is paused. */
/* @implements 0x0043AE8B ff7 RunSuperNova */
void RunSuperNova(void)
{
    s16 ringTurn[2];
    s16 ringTurnZUsed;
    int notUsed;
    s16 place[2];
    s16 placeZ;
    int turnMatrixUsed[72];
    MovingEffectTask *partRef;
    int thisUnused;
    s16 slot;
    int unused;
    EffectTask *task_now;
    s16 pullTime;
    s16 time;

    task_now = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    time = task_now->frame - 1;
    time = time;
    if (time < 20) {
        if (time == 1) {
            PlayEffectSound(40, 64, 41);
        }
        if (!time) {
            superNovaTriangleOrder = (s16 *)superNovaSharedOrder;
            superNovaPieceAges = (s16 *)superNovaSharedAges;
            superNovaPieceOffsets = (SuperNovaPieceOffset *)superNovaSharedOffsets;
            superNovaPieceSpeeds = (SuperNovaPieceSpeed *)superNovaSharedSpeeds;
            battleActorStates[superNovaCaster].requestFlags = battleActorStates[superNovaCaster].requestFlags | 2;
        }
        if (time == 1) {
            place[0] = 0;
            place[1] = 0;
            placeZ = 0x8300;
            StartSuperNovaTriangleSort((int *)((int)superNovaStageFile + (superNovaStageFile->projectionMatrix & 0x7fffffff)), (EffectScratchVector *)place);
            if (0) {
                /* left out by the compiler */
            }
        }
        if (time == 19) {
            stageHideFlags |= 7;
        }
    } else {
        time -= 20;
        if (time < 60) {
            if (!time) {
                PlayEffectSound(32, 64, 740);
                PlayEffectSound(40, 64, 503);
                PlayEffectSound(41, 64, 676);
            }
            if (!time) {
                partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DropSuperNovaStage)];
                PlaceSuperNovaStars();
                StartEffectTask((int)DrawSuperNovaStars);
                superNovaSpaceShown = 1;
                partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaSky)];
                partRef->x = 0;
                partRef->y = 0;
                partRef->z = 0;
                partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaNebula)];
                partRef->x = 0xbb8;
                partRef->y = 0;
                partRef->z = 0xbb8;
                partRef->stepC = 0;
                partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaNebula)];
                partRef->x = 0xf830;
                partRef->y = 0;
                partRef->z = 0xf830;
                partRef->stepC = 1;
            }
        } else {
            time -= 60;
            if (time < 20) {
                if (time == 19) {
                    for (slot = 0; slot < 10; slot++) {
                        battleActorStates[slot].displayFlags |= 6;
                    }
                }
            } else {
                time -= 20;
                if (time < 60) {
                    if (time == 10) {
                        PlayEffectSound(40, 64, 724);
                    }
                    if (time == 10) {
                        partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaSkyChart)];
                        partRef->x = 0;
                        partRef->y = 400;
                        partRef->z = 0xfa0;
                    }
                } else {
                    time -= 60;
                    if (time < 75) {
                        if (!time) {
                            PlayEffectSound(40, 64, 680);
                        }
                        if (!time) {
                            partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunSuperNovaSlidingRows)];
                            partRef->stepC = 0;
                        }
                        if (time == 50) {
                            partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunSuperNovaFormulaRows)];
                            partRef->stepC = 0;
                        }
                    } else {
                        time -= 75;
                        if (time < 90) {
                            if (!time) {
                                PlayEffectSound(41, 64, 306);
                            }
                            if (!time) {
                                partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaFormulaPicture)];
                                partRef->x = 0xfd44;
                                partRef->y = 0xfe70;
                                partRef->z = 0xfa0;
                                partRef->stepC = 0;
                                partRef->valueC = 30;
                            }
                            if (time == 30) {
                                partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaFormulaPicture)];
                                partRef->x = 0;
                                partRef->y = 100;
                                partRef->z = 0xfa0;
                                partRef->stepC = 1;
                                partRef->valueC = 30;
                            }
                            if (!time) {
                                partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaComet)];
                                partRef->x = 0;
                                partRef->y = 0xec78;
                                partRef->z = 0xd8f0;
                                partRef->stepX = 0xffff;
                                partRef->stepY = 27;
                                partRef->stepZ = 0xffca;
                                superNovaCometStartScaleX = 0x1000;
                                superNovaCometStartScaleY = 0x1000;
                                superNovaCometStartScaleZ = 0;
                                superNovaCometEndScaleX = 0x1000;
                                superNovaCometEndScaleY = 0x1000;
                                superNovaCometEndScaleZ = 0x1000;
                                partRef->stepD = 90;
                            }
                        } else {
                            time -= 90;
                            if (time < 135) {
                                if (!time) {
                                    PlayEffectSound(42, 64, 652);
                                }
                                if (time == 15) {
                                    PlayEffectSound(40, 64, 306);
                                }
                                if (time == 115) {
                                    PlayEffectSound(40, 64, 304);
                                }
                                if (!time) {
                                    partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaGalaxy)];
                                    superNovaGalaxyTiltX = 256;
                                    superNovaGalaxyTiltY = 0;
                                    superNovaGalaxyTiltZ = 0;
                                    partRef->x = 0;
                                    partRef->y = 0;
                                    partRef->z = 0xb1e0;
                                    partRef->stepX = 0;
                                    partRef->stepY = 0;
                                    partRef->stepZ = 0x800;
                                    partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaComet)];
                                    partRef->x = 0xff6a;
                                    partRef->y = 0xf60a;
                                    partRef->z = 0xc5cc;
                                    partRef->stepX = 0xffff;
                                    partRef->stepY = 27;
                                    partRef->stepZ = 0xffca;
                                    superNovaCometStartScaleX = 0x1000;
                                    superNovaCometStartScaleY = 0x1000;
                                    superNovaCometStartScaleZ = 0x1000;
                                    superNovaCometEndScaleX = 0;
                                    superNovaCometEndScaleY = 0;
                                    superNovaCometEndScaleZ = 0;
                                    partRef->stepD = 90;
                                }
                                if (time == 115) {
                                    partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)FlashSuperNovaWhite)];
                                    partRef->stepC = 60;
                                }
                            } else {
                                time -= 135;
                                if (time < 20) {
                                    if (0) {
                                        /* left out by the compiler */
                                    }
                                    if (time == 9) {
                                        superNovaJupiterModel = GetDrawingOfSet(9, superNovaDrawings);
                                        superNovaJupiterFromShape = (int)superNovaJupiterWholeShape;
                                        superNovaJupiterToShape = (int)superNovaJupiterStruckShape;
                                        superNovaJupiterBend = 0;
                                        if (superNovaJupiterModel) {
                                            ForEachVertexWithNormal((int)BendSuperNovaJupiterVertex, (DrawnPolygonSet *)superNovaJupiterModel->contents);
                                        }
                                    }
                                    if (0) {
                                        /* left out by the compiler */
                                    }
                                    if (0) {
                                        /* left out by the compiler */
                                    }
                                } else {
                                    time -= 20;
                                    if (time < 85) {
                                        if (!time) {
                                            PlayEffectSound(32, 64, 741);
                                        }
                                        if (time == 30) {
                                            PlayEffectSound(40, 64, 437);
                                        }
                                        if (time == 50) {
                                            PlayEffectSound(40, 64, 657);
                                        }
                                        if (!time) {
                                            superNovaTriangleOrder = (s16 *)superNovaPlutoOrder;
                                            superNovaPieceAges = (s16 *)superNovaPlutoAges;
                                            superNovaPieceOffsets = (SuperNovaPieceOffset *)superNovaPlutoOffsets;
                                            superNovaPieceSpeeds = (SuperNovaPieceSpeed *)superNovaPlutoSpeeds;
                                            partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaPluto)];
                                            partRef->x = 0;
                                            partRef->y = 0;
                                            partRef->z = 0;
                                            place[0] = 0;
                                            place[1] = 0;
                                            placeZ = 0x2710;
                                            StartSuperNovaTriangleSort((int *)superNovaPlutoTriangles, (EffectScratchVector *)place);
                                            partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaComet)];
                                            partRef->x = 0;
                                            partRef->y = 0;
                                            partRef->z = 0x2ee0;
                                            partRef->stepX = 0;
                                            partRef->stepY = 0;
                                            partRef->stepZ = 0xff10;
                                            partRef->stepD = 85;
                                            superNovaCometStartScaleX = 0x3f00;
                                            superNovaCometStartScaleY = 0x3f00;
                                            superNovaCometStartScaleZ = 0x3f00;
                                            superNovaCometEndScaleX = 0;
                                            superNovaCometEndScaleY = 0;
                                            superNovaCometEndScaleZ = 0;
                                        }
                                        if (time == 20) {
                                            partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaCaption)];
                                            partRef->x = 500;
                                            partRef->y = 200;
                                            partRef->z = 0xfa0;
                                            partRef->stepC = 0;
                                        }
                                        if (time == 50) {
                                            partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaPlutoFlash)];
                                            partRef->x = 0;
                                            partRef->y = 0;
                                            partRef->z = 0;
                                            partRef->valueD = 0x3000;
                                        }
                                        if (0) {
                                            /* left out by the compiler */
                                        }
                                        if (0) {
                                            /* left out by the compiler */
                                        }
                                    } else {
                                        time -= 85;
                                        if (time < 50) {
                                            if (!time) {
                                                PlayEffectSound(40, 64, 111);
                                            }
                                            if (!time) {
                                                partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaSaturn)];
                                                partRef->x = 0;
                                                partRef->y = 0;
                                                partRef->z = 0;
                                            }
                                            if (!time) {
                                                partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaCaption)];
                                                partRef->x = 500;
                                                partRef->y = 200;
                                                partRef->z = 0xfa0;
                                                partRef->stepC = 1;
                                            }
                                            if (0) {
                                                /* left out by the compiler */
                                            }
                                            if (0) {
                                                /* left out by the compiler */
                                            }
                                        } else {
                                            time -= 50;
                                            if (time < 95) {
                                                if (time == 40) {
                                                    PlayEffectSound(40, 64, 437);
                                                }
                                                if (time == 70 || (time == 75 || time == 80)) {
                                                    PlayEffectSound(40, 64, 250);
                                                }
                                                if (!time) {
                                                    partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaMissingModel)];
                                                    partRef->x = 0;
                                                    partRef->y = 0;
                                                    partRef->z = 0;
                                                    ringTurn[0] = 0;
                                                    ringTurn[1] = 0;
                                                    ringTurnZUsed = 256;
                                                    PsxRotMatrix((EffectScratchVector *)ringTurn, (PsxTurnMatrix *)turnMatrixUsed);
                                                    partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaSaturnRing)];
                                                    place[0] = 0x7d0;
                                                    place[1] = 0;
                                                    placeZ = 0;
                                                    PsxApplyMatrixSV((PsxMatrix *)turnMatrixUsed, (EffectScratchVector *)place, (PointWork *)place);
                                                    partRef->x = place[0];
                                                    partRef->y = place[1];
                                                    partRef->z = placeZ + 0x7d0;
                                                    for (slot = 0; slot < 32; slot++) {
                                                        partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaIceBlock)];
                                                        partRef->x = slot * 130 - 580;
                                                        partRef->y = rand() % 500 * 2 + (-500);
                                                        partRef->z = rand() % 0x9c4 * 2 + 1000;
                                                        partRef->stepX = rand() % 0x400;
                                                        partRef->stepY = rand() % 0x400;
                                                        partRef->stepZ = rand() % 0x400;
                                                        PsxApplyMatrixSV((PsxMatrix *)turnMatrixUsed, (EffectScratchVector *)((int)partRef + 4), (PointWork *)((int)partRef + 4));
                                                        partRef->stepC = rand() % 3;
                                                        partRef->stepD = (slot * 24 >> 4) + 45;
                                                    }
                                                    partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaComet)];
                                                    superNovaCometTask = partRef;
                                                    partRef->x = 0xbf94;
                                                    partRef->y = 0;
                                                    partRef->z = 0xee93;
                                                    PsxApplyMatrixSV((PsxMatrix *)turnMatrixUsed, (EffectScratchVector *)((int)partRef + 4), (PointWork *)((int)partRef + 4));
                                                    partRef->stepX = 0x6400;
                                                    partRef->stepY = 0;
                                                    partRef->stepZ = 0x3e80;
                                                    PsxApplyMatrixSV((PsxMatrix *)turnMatrixUsed, (EffectScratchVector *)((int)partRef + 12), (PointWork *)((int)partRef + 12));
                                                    partRef->stepX = (partRef->stepX - partRef->x) / 95;
                                                    partRef->stepY = (partRef->stepY - partRef->y) / 95;
                                                    partRef->stepZ = (partRef->stepZ - partRef->z) / 95;
                                                    partRef->stepD = 95;
                                                    superNovaCometStartScaleX = 0x4f00;
                                                    superNovaCometStartScaleY = 0x4f00;
                                                    superNovaCometStartScaleZ = 0x7e00;
                                                    superNovaCometEndScaleX = 0x4f00;
                                                    superNovaCometEndScaleY = 0x4f00;
                                                    superNovaCometEndScaleZ = 0x7e00;
                                                }
                                                if (0) {
                                                    /* left out by the compiler */
                                                }
                                            } else {
                                                time -= 95;
                                                if (time < 140) {
                                                    if (!time) {
                                                        PlayEffectSound(40, 64, 279);
                                                        PlayEffectSound(41, 64, 115);
                                                    }
                                                    if (time == 70) {
                                                        PlayEffectSound(42, 64, 163);
                                                    }
                                                    if (time == 100) {
                                                        PlayEffectSound(40, 64, 130);
                                                    }
                                                    if (!time) {
                                                        partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaJupiter)];
                                                        partRef->x = 0;
                                                        partRef->y = 0;
                                                        partRef->z = 0;
                                                        partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaComet)];
                                                        partRef->x = 0;
                                                        partRef->y = 0;
                                                        partRef->z = 0x61a8;
                                                        partRef->stepX = 0;
                                                        partRef->stepY = 0;
                                                        partRef->stepZ = 0xfe9b;
                                                        partRef->stepD = 100;
                                                        superNovaCometStartScaleX = 0x1000;
                                                        superNovaCometStartScaleY = 0x1000;
                                                        superNovaCometStartScaleZ = 0x2000;
                                                        superNovaCometEndScaleX = 0x1000;
                                                        superNovaCometEndScaleY = 0x1000;
                                                        superNovaCometEndScaleZ = 0x2000;
                                                    }
                                                    if (time == 5) {
                                                        partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaCaption)];
                                                        partRef->x = 500;
                                                        partRef->y = 200;
                                                        partRef->z = 0xfa0;
                                                        partRef->stepC = 2;
                                                    }
                                                    if (time >= 100 && (time < 130 && !(time % 1))) {
                                                        partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaJupiterRay)];
                                                        partRef->x = 0;
                                                        partRef->y = 0;
                                                        partRef->z = 0;
                                                        partRef->stepX = 512 - rand() % 0x400;
                                                        partRef->stepY = 0;
                                                        partRef->stepZ = rand() % 0x1000;
                                                        partRef->valueD = rand() % 0x1f00 + 0x6000;
                                                    }
                                                    if (time == 120) {
                                                        partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaJupiterFlash)];
                                                        partRef->x = 0;
                                                        partRef->y = 0;
                                                        partRef->z = 0;
                                                        partRef->valueD = 0x7f00;
                                                    }
                                                    if (time == 139) {
                                                        partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)FadeSuperNovaFromWhite)];
                                                        partRef->stepC = 40;
                                                    }
                                                } else {
                                                    time -= 140;
                                                    if (time < 20) {
                                                    } else {
                                                        time -= 20;
                                                        if (time < 120) {
                                                            if (!time) {
                                                                PlayEffectSound(40, 64, 572);
                                                            }
                                                            if (time == 90) {
                                                                PlayEffectSound(40, 64, 393);
                                                            }
                                                            if (!time) {
                                                                partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaFarPlanet)];
                                                                partRef->x = 0;
                                                                partRef->y = 0;
                                                                partRef->z = 0;
                                                                partRef->valueD = 0x3000;
                                                                partRef->stepC = 0;
                                                                partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaFarPlanet)];
                                                                partRef->x = 0x5dc;
                                                                partRef->y = 600;
                                                                partRef->z = 0x7d0;
                                                                partRef->valueD = 0x2000;
                                                                partRef->stepC = 1;
                                                                partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaPlanet)];
                                                                partRef->x = 0xf8f8;
                                                                partRef->y = 0;
                                                                partRef->z = 0x1f40;
                                                                partRef->valueD = 0x4000;
                                                                partRef->stepC = 0;
                                                                partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaPlanet)];
                                                                partRef->x = 0x708;
                                                                partRef->y = 0xfda8;
                                                                partRef->z = 0x2ee0;
                                                                partRef->valueD = 0x4000;
                                                                partRef->stepC = 1;
                                                                partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaMeteorite)];
                                                                partRef->x = 0xff38;
                                                                partRef->y = 400;
                                                                partRef->z = 0x3a98;
                                                                partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaComet)];
                                                                partRef->x = 400;
                                                                partRef->y = 800;
                                                                partRef->z = 0x4e20;
                                                                partRef->stepX = 0xfffb;
                                                                partRef->stepY = 0xfff6;
                                                                partRef->stepZ = 0xfea8;
                                                                partRef->stepD = 60;
                                                                superNovaCometStartScaleX = 0x3000;
                                                                superNovaCometStartScaleY = 0x3000;
                                                                superNovaCometStartScaleZ = 0x6000;
                                                                superNovaCometEndScaleX = 0;
                                                                superNovaCometEndScaleY = 0;
                                                                superNovaCometEndScaleZ = 0;
                                                            }
                                                            if (0) {
                                                                /* left out by the compiler */
                                                            }
                                                            if (time == 90) {
                                                                partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaLensFlare)];
                                                                partRef->x = 0;
                                                                partRef->y = 0;
                                                                partRef->z = 0;
                                                                partRef->stepX = 300;
                                                                partRef->stepY = 0xfed4;
                                                                partRef->stepZ = 0xfed4;
                                                                partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)FadeSuperNovaFromWhite)];
                                                                partRef->stepC = 20;
                                                            }
                                                            if (time == 119) {
                                                                superNovaSunShape = 0;
                                                                superNovaSunShapeStep = 1;
                                                                superNovaSunModel = GetDrawingOfSet(18, superNovaDrawings);
                                                                if (superNovaSunModel) {
                                                                    ForEachVertexWithNormal((int)BendSuperNovaSunVertex, (DrawnPolygonSet *)superNovaSunModel->contents);
                                                                }
                                                            }
                                                        } else {
                                                            time -= 120;
                                                            if (time < 22) {
                                                                if (!time) {
                                                                    PlayEffectSound(40, 64, 383);
                                                                }
                                                                if (!time) {
                                                                    partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaChangingSun)];
                                                                    partRef->x = 0;
                                                                    partRef->y = 0;
                                                                    partRef->z = 0;
                                                                }
                                                            } else {
                                                                time -= 22;
                                                                if (time < 365) {
                                                                    if (time == 8) {
                                                                        PlayEffectSound(40, 64, 386);
                                                                        PlayEffectSound(41, 64, 743);
                                                                    }
                                                                    if (!time) {
                                                                        superNovaTriangleOrder = (s16 *)superNovaSharedOrder;
                                                                        superNovaPieceAges = (s16 *)superNovaSharedAges;
                                                                        superNovaPieceOffsets = (SuperNovaPieceOffset *)superNovaSharedOffsets;
                                                                        superNovaPieceSpeeds = (SuperNovaPieceSpeed *)superNovaSharedSpeeds;
                                                                        partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaSwellingSun)];
                                                                        partRef->x = 0;
                                                                        partRef->y = 0;
                                                                        partRef->z = 0;
                                                                        partRef->valueD = 512;
                                                                    }
                                                                    if (time == 8) {
                                                                        partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaSunStreak)];
                                                                        partRef->x = 0;
                                                                        partRef->y = 0;
                                                                        partRef->z = 0;
                                                                    }
                                                                    if (time == 10) {
                                                                        partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaShockRing)];
                                                                        partRef->x = 0;
                                                                        partRef->y = 0;
                                                                        partRef->z = 0;
                                                                    }
                                                                    if (time == 18) {
                                                                        partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaSunBurst)];
                                                                        partRef->x = 0;
                                                                        partRef->y = 0;
                                                                        partRef->z = 0;
                                                                    }
                                                                    if (time == 65) {
                                                                        partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaCaption)];
                                                                        partRef->x = 500;
                                                                        partRef->y = 200;
                                                                        partRef->z = 0xfa0;
                                                                        partRef->stepC = 3;
                                                                    }
                                                                    if (time == 65) {
                                                                        partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaMercury)];
                                                                        partRef->x = 0;
                                                                        partRef->y = 0;
                                                                        partRef->z = 900;
                                                                        place[0] = 0;
                                                                        place[1] = 0;
                                                                        placeZ = 0x7d00;
                                                                        PsxRotMatrix((EffectScratchVector *)superNovaMercuryBreakTurn, (PsxTurnMatrix *)turnMatrixUsed);
                                                                        PsxApplyMatrixSV((PsxMatrix *)turnMatrixUsed, (EffectScratchVector *)place, (PointWork *)place);
                                                                        StartSuperNovaTriangleSort((int *)superNovaMercuryTriangles, (EffectScratchVector *)place);
                                                                    }
                                                                    if (time == 155) {
                                                                        partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaCaption)];
                                                                        partRef->x = 500;
                                                                        partRef->y = 200;
                                                                        partRef->z = 0xfa0;
                                                                        partRef->stepC = 4;
                                                                    }
                                                                    if (time == 155) {
                                                                        partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaVenus)];
                                                                        partRef->x = 0;
                                                                        partRef->y = 0;
                                                                        partRef->z = 0x672;
                                                                        place[0] = 0;
                                                                        place[1] = 0;
                                                                        placeZ = 0x8300;
                                                                        PsxRotMatrix((EffectScratchVector *)superNovaVenusBreakTurn, (PsxTurnMatrix *)turnMatrixUsed);
                                                                        PsxApplyMatrixSV((PsxMatrix *)turnMatrixUsed, (EffectScratchVector *)place, (PointWork *)place);
                                                                        StartSuperNovaTriangleSort((int *)superNovaVenusTriangles, (EffectScratchVector *)place);
                                                                    }
                                                                    if (time == 245) {
                                                                        partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaEarth)];
                                                                        partRef->x = 0;
                                                                        partRef->y = 0;
                                                                        partRef->z = 0xdac;
                                                                    }
                                                                    if (time == 345) {
                                                                        partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)FlashSuperNovaWhite)];
                                                                        partRef->stepC = 60;
                                                                    }
                                                                } else {
                                                                    time -= 365;
                                                                    if (time < 20) {
                                                                        if (!time) {
                                                                            for (slot = 0; slot < 10; slot++) {
                                                                                battleActorStates[slot].displayFlags = superNovaActorFlags[slot];
                                                                                battleActorStates[slot].requestFlags = battleActorStates[slot].requestFlags | 4;
                                                                            }
                                                                            superNovaSpaceShown = 0;
                                                                        }
                                                                        if (0) {
                                                                            /* left out by the compiler */
                                                                        }
                                                                        if (0) {
                                                                            /* left out by the compiler */
                                                                        }
                                                                    } else {
                                                                        time -= 20;
                                                                        if (time < 240) {
                                                                            if (0) {
                                                                                /* left out by the compiler */
                                                                            }
                                                                            if (!time) {
                                                                                partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaPartySun)];
                                                                                partRef->x = 0;
                                                                                partRef->y = 0xf060;
                                                                                partRef->z = 0xe0c0;
                                                                                partRef->valueD = 0x2000;
                                                                                partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunSuperNovaRocks)];
                                                                            }
                                                                            if (time >= 140) {
                                                                                pullTime = time - 140;
                                                                                if (!pullTime) {
                                                                                    for (slot = 0; slot < 3; slot++) {
                                                                                        superNovaPartyDepths[slot] = battleActorStates[slot].z;
                                                                                    }
                                                                                }
                                                                                for (slot = 0; slot < 3; slot++) {
                                                                                    if (time + slot & 1) {
                                                                                        battleActorStates[slot].z = superNovaPartyDepths[slot] + pullTime * 500 / 100 + 10;
                                                                                    } else {
                                                                                        battleActorStates[slot].z = superNovaPartyDepths[slot] + pullTime * 500 / 100 + (-10);
                                                                                    }
                                                                                }
                                                                                if (time == 239) {
                                                                                    for (slot = 0; slot < 3; slot++) {
                                                                                        battleActorStates[slot].z = superNovaPartyDepths[slot];
                                                                                    }
                                                                                }
                                                                            }
                                                                            if (time == 220) {
                                                                                partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)FlashSuperNovaWhite)];
                                                                                partRef->stepC = 50;
                                                                            }
                                                                        } else {
                                                                            time -= 240;
                                                                            if (time < 10) {
                                                                                if (0) {
                                                                                    /* left out by the compiler */
                                                                                }
                                                                                if (time == 9) {
                                                                                    for (slot = 0; slot < 256; slot++) {
                                                                                        superNovaSpecks[slot].state = 0;
                                                                                    }
                                                                                }
                                                                            } else {
                                                                                time -= 10;
                                                                                if (time < 70) {
                                                                                    if (!time) {
                                                                                        PlayEffectSound(41, 64, 0);
                                                                                        PlayEffectSound(32, 64, 742);
                                                                                        PlayEffectSound(41, 64, 688);
                                                                                    }
                                                                                    if (!time) {
                                                                                        partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaBackdrop)];
                                                                                        partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaClouds)];
                                                                                        partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaCore)];
                                                                                        partRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunSuperNovaSpecks)];
                                                                                        stageColourBlue = 0;
                                                                                        stageColourGreen = stageColourBlue;
                                                                                        stageColourRed = stageColourGreen;
                                                                                        FadeStageBrightness(0x1000, 1);
                                                                                    }
                                                                                    if (time == 30) {
                                                                                        for (slot = 0; slot < 10; slot++) {
                                                                                            if (superNovaTargets & 1 << slot) {
                                                                                                ShowTargetHit(slot);
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                    if (0) {
                                                                                        /* left out by the compiler */
                                                                                    }
                                                                                    if (time == 69) {
                                                                                        superNovaFinished = 1;
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    task_now->frame++;
    if (superNovaFinished) {
        FadeStageBrightness(0, 30);
        stageHideFlags &= 0xf8;
        cinematicEffectActive = 0;
        task_now->state = 0xffff;
        FreeMemory((int)superNovaStageFile, "C:\\FF7\\src\\battle\\myoshiok\\lasboss3.cpp", 0x1324);
        UnloadSoundEffect(306, 15);
        UnloadSoundEffect(304, 15);
        DropFirstLayerTextures();
        LoadEffectSheets(battleResources);
    }
}

/* WHAT IT DOES: Task that starts with a white screen and lets it fade.
 * HOW: Adds white to the screen. The brightness follows a sine from 20 steps down to 0 in the
 *      last 20 frames of the task's time; the steps are set back to 20 at the end.
 * Entry: none; reads the running effect task, whose length was given at the start.
 * Exit: nothing. */
/* @implements 0x0043CBBD ff7 FadeSuperNovaFromWhite */
void FadeSuperNovaFromWhite(void)
{
    u8 whiteness;
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    *(s16 *)&whiteness = PsxSin(superNovaWhiteFadeStep * 51) * 255 >> 12;
    battlePacketPointer = AddScreenColour(whiteness, whiteness, whiteness);
    if (battlePaused) {
    } else {
        if (task->frame >= task->stepC - 20) {
            superNovaWhiteFadeStep--;
        }
        task->frame++;
        if (task->frame == task->stepC) {
            superNovaWhiteFadeStep = 20;
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task that lets the screen go white and come back.
 * HOW: Adds white to the screen. The brightness goes up over 20 frames, stays, and goes down
 *      over the last 20 frames of the task's time, along a sine.
 * Entry: none; reads the running effect task, whose length was given at the start.
 * Exit: nothing. */
/* @implements 0x0043CC7C ff7 FlashSuperNovaWhite */
void FlashSuperNovaWhite(void)
{
    u8 whiteness;
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    *(s16 *)&whiteness = PsxSin(superNovaWhiteFlashStep * 51) * 255 >> 12;
    battlePacketPointer = AddScreenColour(whiteness, whiteness, whiteness);
    if (battlePaused) {
    } else {
        if (task->frame < 20) {
            superNovaWhiteFlashStep++;
        }
        if (task->frame >= task->stepC - 20) {
            superNovaWhiteFlashStep--;
        }
        task->frame++;
        if (task->frame == task->stepC) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the specks of light that fly at the viewer during the nova.
 * HOW: Up to 256 specks, each one dot on the screen; eight new ones a frame. Each comes nearer
 *      by 600 a frame and lives for 20 frames. The middle of the screen is moved to 160, 90
 *      while they are drawn. They fade from frame 60 and the task ends on frame 70. Stands
 *      still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0043CD50 ff7 RunSuperNovaSpecks */
void RunSuperNovaSpecks(void)
{
    int myClipFlag;
    PsxPacket *packet;
    int speckDepth;
    int oldOffsetYHere;
    int screenMiddleX;
    s16 i;
    s16 brightness;
    int screenDepth;
    EffectTask *oneTask;

    oneTask = &effectTasks[currentEffectTask];
    brightness = oneTask->frame - 60;
    if (brightness < 0) {
        brightness = 128;
    } else {
        brightness = PsxCos(brightness * 102) * 128 >> 12;
    }
    PsxReadGeomOffset(&screenMiddleX, &oldOffsetYHere);
    PsxSetGeomOffset(160, 90);
    PsxSetRotMatrix((PsxTurnMatrix *)superNovaSpeckMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)superNovaSpeckMatrix);
    UpdateGteMatrices();
    for (i = 0; i < 256; i++) {
        if (superNovaSpecks[i].state == 1) {
            packet = (PsxPacket *)superNovaPacketBuffer;
            speckDepth = PsxRotTransPers((EffectScratchVector *)(i * 12 + (int)&superNovaSpecks[0].x), (EffectScratchVector *)((int)packet + 8), &screenDepth, &myClipFlag);
            if (speckDepth > 0) {
                packet->tag = packet->tag & 0xffffff | 0x2000000;
                packet->code = 104;
                packet->blue = brightness;
                packet->green = brightness;
                packet->red = brightness;
                DrawPsxPrimitive(packet);
            }
        }
    }
    PsxSetGeomOffset(screenMiddleX, oldOffsetYHere);
    if (battlePaused) {
    } else {
        for (i = 0; i < 8; i++) {
            AddSuperNovaSpeck();
        }
        for (i = 0; i < 256; i++) {
            if (superNovaSpecks[i].state) {
                superNovaSpecks[i].z -= 600;
                superNovaSpecks[i].age++;
                if (superNovaSpecks[i].age == 20) {
                    superNovaSpecks[i].state = 0;
                }
            }
        }
        oneTask->frame++;
        if (oneTask->frame == 70) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Starts one speck of light at a chance place far away.
 * HOW: Takes the first free place of 256; does nothing when there is none. The speck starts
 *      12000 away, up to 1500 to each side.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0043CF9D ff7 AddSuperNovaSpeck */
void AddSuperNovaSpeck(void)
{
    s16 index;
    s16 chance;

    for (index = 0; index < 256; index++) {
        if (!superNovaSpecks[index].state) {
            chance = rand() % 0x1000;
            superNovaSpecks[index].state = 1;
            superNovaSpecks[index].age = 0;
            superNovaSpecks[index].x = rand() % 0xbb8 - 0x5dc;
            superNovaSpecks[index].y = rand() % 0xbb8 - 0x5dc;
            superNovaSpecks[index].z = 0x2ee0;
            break;
        }
    }
}

/* WHAT IT DOES: Starts the task that puts the triangles of a model in order of their distance
 *      from a point.
 * HOW: Notes the model and the number of its triangles.
 * Entry: the model, a list of corners with its length in front and then the triangles; the
 *        point.
 * Exit: superNovaSortModel and superNovaTriangleCount are set. */
/* @implements 0x0043D071 ff7 StartSuperNovaTriangleSort */
void StartSuperNovaTriangleSort(int *model, EffectScratchVector *point)
{
    EffectTask *thisTask;
    s16 *triangles;
    int vertices;

    superNovaSortModel = model;
    vertices = (int)superNovaSortModel + 4;
    triangles = (s16 *)(vertices + *superNovaSortModel);
    superNovaTriangleCount = *triangles;
    thisTask = &effectTasks[StartEffectTask((int)SortSuperNovaTriangles)];
    thisTask->x = point->x;
    thisTask->y = point->y;
    thisTask->z = point->z;
}

/* WHAT IT DOES: Task that finds the order in which the triangles of a model break off, nearest
 *      to the given point first.
 * HOW: The first frame sets the triangles' ages, speeds and offsets to 0. Each later frame
 *      finds the next 64 by looking through all that are left; the ages serve as marks and are
 *      cleared at the end. By a slip the second and third corner are read from the work memory
 *      and not from the model, so only the first corner counts.
 * Entry: none; reads the running effect task.
 * Exit: superNovaTriangleOrder is filled. */
/* @implements 0x0043D0EE ff7 SortSuperNovaTriangles */
void SortSuperNovaTriangles(void)
{
    s16 firstPlace;
    s16 myLastPlace;
    u32 oneNearestDistance;
    s16 candidate;
    s16 index;
    s16 *triangleWords;
    int curUnused;
    EffectTask *task;
    u32 squaredDistance;
    SuperNovaTriangleGap *difference;
    PsxShortVector *cornerC;
    s16 myNearest;
    int corners;
    PsxShortVector *ownCornerB;
    ScratchCorners *cornerA;
    PsxShortVector *centre;

    task = &effectTasks[currentEffectTask];
    if (!task->frame) {
        for (index = 0; index < superNovaTriangleCount; index++) {
            superNovaPieceAges[index] = 0;
            superNovaPieceSpeeds[index].z = 0;
            superNovaPieceSpeeds[index].y = 0;
            superNovaPieceSpeeds[index].x = 0;
            superNovaPieceOffsets[index].z = 0;
            superNovaPieceOffsets[index].y = 0;
            superNovaPieceOffsets[index].x = 0;
        }
        task->frame++;
    } else {
        cornerA = GetScratchpad(0);
        ownCornerB = (PsxShortVector *)((int)cornerA + 8);
        cornerC = (PsxShortVector *)((int)ownCornerB + 8);
        centre = (PsxShortVector *)((int)cornerC + 8);
        difference = (SuperNovaTriangleGap *)((int)centre + 8);
        corners = (int)superNovaSortModel + 4;
        triangleWords = (s16 *)(corners + *superNovaSortModel);
        triangleWords += 2;
        firstPlace = (task->frame - 1) * 64;
        myLastPlace = firstPlace + 64;
        if (myLastPlace > superNovaTriangleCount) {
            myLastPlace = superNovaTriangleCount;
        }
        for (index = firstPlace; index < myLastPlace; index++) {
            oneNearestDistance = -1;
            for (candidate = 0; candidate < superNovaTriangleCount; candidate++) {
                if (!superNovaPieceAges[candidate]) {
                    cornerA = (ScratchCorners *)(corners + triangleWords[candidate * 8]);
                    centre->x = (cornerA->corner0X + ownCornerB->x + cornerC->x) / 3;
                    centre->y = (cornerA->corner0Y + ownCornerB->y + cornerC->y) / 3;
                    centre->z = (cornerA->corner0Z + ownCornerB->z + cornerC->z) / 3;
                    difference->x = centre->x - task->x;
                    difference->y = centre->y - task->y;
                    difference->z = centre->z - task->z;
                    squaredDistance = difference->x * difference->x + difference->y * difference->y + difference->z * difference->z;
                    if (squaredDistance < oneNearestDistance) {
                        oneNearestDistance = squaredDistance;
                        myNearest = candidate;
                    }
                }
            }
            superNovaTriangleOrder[index] = myNearest;
            superNovaPieceAges[myNearest] = 1;
        }
        task->frame++;
        if (index == superNovaTriangleCount) {
            for (index = 0; index < superNovaTriangleCount; index++) {
                superNovaPieceAges[index] = 0;
            }
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Shows one of two pictures of formulas at a fixed place of the screen.
 * HOW: Drawn without the camera, 4000 away. Gets bright and dark again along a sine over the
 *      time given at the start.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0043D44F ff7 DrawSuperNovaFormulaPicture */
void DrawSuperNovaFormulaPicture(void)
{
    int myModelMatrix[4];
    int shiftXY[2];
    int matrixDepth[2];
    s16 brightness;
    ShownEffectTask *picture;

    picture = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PsxRotMatrix((EffectScratchVector *)superNovaFormulaTurn, (PsxTurnMatrix *)myModelMatrix);
    PsxScaleMatrix((PsxMatrix *)myModelMatrix, (ScaleWork *)superNovaFormulaScale);
    *(int *)((char *)shiftXY + 2) = picture->x;
    *(int *)((char *)shiftXY + 6) = picture->y;
    *(int *)((char *)matrixDepth + 2) = picture->z;
    PsxSetRotMatrix((PsxTurnMatrix *)myModelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)myModelMatrix);
    superNovaFormulaAnimation = GetSecondOfSet(superNovaFormulaDrawings[picture->stepC], superNovaDrawings);
    superNovaFormulaTexture = GetSpriteOfSet(superNovaFormulaDrawings[picture->stepC], superNovaDrawings);
    brightness = PsxSin(0x800 / picture->valueC * picture->frame) * 128 >> 12;
    if (brightness > 128) {
        brightness = 128;
    }
    superNovaFormulaBlue = brightness;
    superNovaFormulaGreen = superNovaFormulaBlue;
    superNovaFormulaRed = superNovaFormulaGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&superNovaFormulaAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        picture->frame++;
        if (picture->frame == picture->valueC) {
            picture->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Starts four rows of formulas, one every fifth frame.
 * HOW: The rows stand below each other, 140 apart, the last one a row lower. Ends itself after
 *      the fourth. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0043D5C4 ff7 RunSuperNovaFormulaRows */
void RunSuperNovaFormulaRows(void)
{
    ShownEffectTask *thisRow;
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!(task->frame % 5)) {
            thisRow = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaFormulaRow)];
            thisRow->x = 200;
            thisRow->y = task->stepC * 140 + (task->stepC - 3 ? 0 : 140) + (-300);
            thisRow->z = 0xfa0;
            thisRow->stepC = task->stepC;
            task->stepC++;
            if (task->stepC == 4) {
                task->state = 0xffff;
            }
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Shows one row of formulas for 30 frames.
 * HOW: The row's number chooses the frame of the sprite. Drawn without the camera; gets bright
 *      and dark again along a sine.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0043D6AE ff7 DrawSuperNovaFormulaRow */
void DrawSuperNovaFormulaRow(void)
{
    int myModelMatrix[4];
    int shiftXY[2];
    int matrixDepth[2];
    s16 brightness;
    ShownEffectTask *row;

    row = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PsxRotMatrix((EffectScratchVector *)superNovaFormulaRowTurn, (PsxTurnMatrix *)myModelMatrix);
    PsxScaleMatrix((PsxMatrix *)myModelMatrix, (ScaleWork *)superNovaFormulaRowScale);
    *(int *)((char *)shiftXY + 2) = row->x;
    *(int *)((char *)shiftXY + 6) = row->y;
    *(int *)((char *)matrixDepth + 2) = row->z;
    PsxSetRotMatrix((PsxTurnMatrix *)myModelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)myModelMatrix);
    superNovaFormulaRowAnimation = GetSecondOfSet(52, superNovaDrawings);
    superNovaFormulaRowTexture = GetSpriteOfSet(52, superNovaDrawings);
    superNovaFormulaRowFrame = row->stepC;
    brightness = PsxSin(row->frame * 68) * 128 >> 12;
    if (brightness > 128) {
        brightness = 128;
    }
    superNovaFormulaRowBlue = brightness;
    superNovaFormulaRowGreen = superNovaFormulaRowBlue;
    superNovaFormulaRowRed = superNovaFormulaRowGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&superNovaFormulaRowAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        row->frame++;
        if (row->frame == 30) {
            row->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Starts four rows of formulas that slide in from the left, one every tenth
 *      frame.
 * HOW: Each row gets its number of frames as if it had started with the first, so that all go
 *      out together. Ends itself after the fourth. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0043D802 ff7 RunSuperNovaSlidingRows */
void RunSuperNovaSlidingRows(void)
{
    MovingEffectTask *thisRow;
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!(task->frame % 10)) {
            thisRow = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaSlidingRow)];
            thisRow->x = 0xf448;
            thisRow->y = task->stepC * 100 - 800;
            thisRow->z = 0xfa0;
            thisRow->stepX = 350;
            thisRow->frame = task->stepC * 10;
            thisRow->stepC = task->stepC;
            thisRow->stepD = 0;
            task->stepC++;
            if (task->stepC == 4) {
                task->state = 0xffff;
            }
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Moves and shows one row of formulas that slides in.
 * HOW: Moves to the right for eight frames, by an eighth less each frame. The row's number
 *      chooses the frame of the sprite. Drawn without the camera; fades along a cosine and ends
 *      at frame 50.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0043D8F4 ff7 DrawSuperNovaSlidingRow */
void DrawSuperNovaSlidingRow(void)
{
    int myModelMatrix[4];
    int shiftXY[2];
    int matrixDepth[2];
    s16 brightness;
    MovingEffectTask *row;

    row = (MovingEffectTask *)&effectTasks[currentEffectTask];
    PsxRotMatrix((EffectScratchVector *)superNovaSlidingRowTurn, (PsxTurnMatrix *)myModelMatrix);
    PsxScaleMatrix((PsxMatrix *)myModelMatrix, (ScaleWork *)superNovaSlidingRowScale);
    *(int *)((char *)shiftXY + 2) = row->x;
    *(int *)((char *)shiftXY + 6) = row->y;
    *(int *)((char *)matrixDepth + 2) = row->z;
    PsxSetRotMatrix((PsxTurnMatrix *)myModelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)myModelMatrix);
    UpdateGteMatrices();
    superNovaSlidingRowAnimation = GetSecondOfSet(50, superNovaDrawings);
    superNovaSlidingRowTexture = GetSpriteOfSet(50, superNovaDrawings);
    superNovaSlidingRowFrame = row->stepC;
    brightness = PsxCos(row->frame * 20) * 256 >> 12;
    if (brightness > 128) {
        brightness = 128;
    }
    superNovaSlidingRowBlue = brightness;
    superNovaSlidingRowGreen = superNovaSlidingRowBlue;
    superNovaSlidingRowRed = superNovaSlidingRowGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&superNovaSlidingRowAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        if (row->stepD++ < 8) {
            row->x += row->stepX;
            row->stepX -= row->stepX / 8;
        }
        row->frame++;
        if (row->frame == 50) {
            row->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the turning model in the middle of the nova.
 * HOW: Drawn without the camera, 4000 away, with the middle of the screen at 160, 90; turns
 *      slowly about z. Fades from frame 60 and ends on frame 70.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0043DAA1 ff7 DrawSuperNovaCore */
void DrawSuperNovaCore(void)
{
    int modelMatrix[4];
    int matrixShift[2];
    int shiftZ[2];
    int oldOffsetY;
    int myOldOffsetX;
    s16 brightnessNow;
    EffectTask *oneTask;

    oneTask = &effectTasks[currentEffectTask];
    brightnessNow = oneTask->frame - 60;
    if (brightnessNow < 0) {
        brightnessNow = 128;
    } else {
        brightnessNow = PsxCos(brightnessNow * 102) * 128 >> 12;
    }
    PsxReadGeomOffset(&myOldOffsetX, &oldOffsetY);
    PsxSetGeomOffset(160, 90);
    superNovaCoreTurnZ = oneTask->frame * 4;
    PsxRotMatrix((EffectScratchVector *)superNovaCoreTurn, (PsxTurnMatrix *)modelMatrix);
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)superNovaCoreScale);
    *(int *)((char *)matrixShift + 2) = 0;
    *(int *)((char *)matrixShift + 6) = 0;
    *(int *)((char *)shiftZ + 2) = 0xfa0;
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
    superNovaCoreModel = GetDrawingOfSet(36, superNovaDrawings);
    superNovaCoreFade = brightnessNow;
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaCoreModel, battleOrderingTable + 112, 12, battlePacketPointer);
    PsxSetGeomOffset(myOldOffsetX, oldOffsetY);
    if (battlePaused) {
    } else {
        oneTask->frame++;
        if (oneTask->frame == 70) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws two layers of the nova's glow that turn against each other.
 * HOW: The same sprite twice, 6000 away, without the camera. The colour is set between the two,
 *      so the first layer fades one frame later than the second. Fades from frame 60 and ends
 *      on frame 70.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0043DBFD ff7 DrawSuperNovaClouds */
void DrawSuperNovaClouds(void)
{
    s16 theTurn[2];
    s16 angleZ;
    int modelMatrix[4];
    int matrixShift[2];
    int shiftZ[2];
    int oldOffsetY;
    int myOldOffsetX;
    s16 brightnessNow;
    EffectTask *oneTask;

    oneTask = &effectTasks[currentEffectTask];
    brightnessNow = oneTask->frame - 60;
    if (brightnessNow < 0) {
        brightnessNow = 128;
    } else {
        brightnessNow = PsxCos(brightnessNow * 102) * 128 >> 12;
    }
    PsxReadGeomOffset(&myOldOffsetX, &oldOffsetY);
    PsxSetGeomOffset(160, 90);
    theTurn[0] = 0;
    theTurn[1] = 0;
    angleZ = oneTask->frame * 8;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)modelMatrix);
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)superNovaCloudsScale);
    *(int *)((char *)matrixShift + 2) = 0;
    *(int *)((char *)matrixShift + 6) = 0;
    *(int *)((char *)shiftZ + 2) = 0x1770;
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
    superNovaCloudsAnimation = GetSecondOfSet(35, superNovaDrawings);
    superNovaCloudsTexture = GetSpriteOfSet(35, superNovaDrawings);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&superNovaCloudsAnimation, battleOrderingTable + 0x4070, 1, battlePacketPointer);
    theTurn[0] = 0;
    theTurn[1] = 0;
    angleZ = -oneTask->frame * 8;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)modelMatrix);
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)superNovaCloudsScale);
    *(int *)((char *)matrixShift + 2) = 0;
    *(int *)((char *)matrixShift + 6) = 0;
    *(int *)((char *)shiftZ + 2) = 0x1770;
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
    superNovaCloudsBlue = brightnessNow;
    superNovaCloudsGreen = superNovaCloudsBlue;
    superNovaCloudsRed = superNovaCloudsGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&superNovaCloudsAnimation, battleOrderingTable + 0x4070, 1, battlePacketPointer);
    PsxSetGeomOffset(myOldOffsetX, oldOffsetY);
    if (battlePaused) {
    } else {
        oneTask->frame++;
        if (oneTask->frame == 70) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the still picture behind the nova.
 * HOW: Drawn without the camera, 6000 away, with the middle of the screen at 160, 90. Fades
 *      from frame 60 and ends on frame 70.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0043DE20 ff7 DrawSuperNovaBackdrop */
void DrawSuperNovaBackdrop(void)
{
    int spare;
    int modelMatrix[4];
    int matrixShift[2];
    int shiftZ[2];
    int oldOffsetY;
    int myOldOffsetX;
    s16 brightnessNow;
    EffectTask *oneTask;

    oneTask = &effectTasks[currentEffectTask];
    brightnessNow = oneTask->frame - 60;
    if (brightnessNow < 0) {
        brightnessNow = 128;
    } else {
        brightnessNow = PsxCos(brightnessNow * 102) * 128 >> 12;
    }
    PsxReadGeomOffset(&myOldOffsetX, &oldOffsetY);
    PsxSetGeomOffset(160, 90);
    PsxRotMatrix((EffectScratchVector *)superNovaBackdropTurn, (PsxTurnMatrix *)modelMatrix);
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)superNovaBackdropScale);
    *(int *)((char *)matrixShift + 2) = 0;
    *(int *)((char *)matrixShift + 6) = 0;
    *(int *)((char *)shiftZ + 2) = 0x1770;
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
    superNovaBackdropAnimation = GetSecondOfSet(34, superNovaDrawings);
    superNovaBackdropTexture = GetSpriteOfSet(34, superNovaDrawings);
    superNovaBackdropBlue = brightnessNow;
    superNovaBackdropGreen = superNovaBackdropBlue;
    superNovaBackdropRed = superNovaBackdropGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&superNovaBackdropAnimation, battleOrderingTable + 0x4070, 1, battlePacketPointer);
    PsxSetGeomOffset(myOldOffsetX, oldOffsetY);
    if (battlePaused) {
    } else {
        oneTask->frame++;
        if (oneTask->frame == 70) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Starts the rocks that are torn from the ground while the sun stands over the
 *      party.
 * HOW: One rock every second frame, of a chance kind, place and size. For 140 frames they rise
 *      straight up. After that they fly along z, away from the sun, and lose their speed more
 *      slowly. The task ends on frame 220. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0043DF98 ff7 RunSuperNovaRocks */
void RunSuperNovaRocks(void)
{
    int height;
    int rockSize;
    MovingEffectTask *rock;
    s16 curDepth;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    if (task->frame < 140) {
        if (!(task->frame % 2)) {
            rock = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaRock)];
            curDepth = rand() % 0xfa0;
            rock->x = rand() % 0x1770 - 0xbb8;
            rock->y = 0;
            rock->z = curDepth - 1000;
            rock->stepX = 0;
            rock->stepY = -500 - rand() % 0x5dc;
            rock->stepZ = 0;
            if (0) {
                rockSize = 0x4000;
            } else {
                rockSize = rand() % 0x3800 + 0x800;
            }
            rock->valueD = *(u16 *)&rockSize;
            rock->stepD = 0;
            rock->stepC = rand() % 3;
            rock->valueC = 20;
        }
    } else {
        superNovaRockDrag = 0xf00;
        if (!(task->frame % 2)) {
            rock = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaRock)];
            rock->x = rand() % 0x2710 - 0x1388;
            if (0) {
                height = 0;
            } else {
                height = rand() % 500 - 500;
            }
            rock->y = height;
            rock->z = rand() % 0x7d0 - 0x7d0;
            rock->stepX = 0;
            rock->stepY = -50 - rand() % 200;
            rock->stepZ = 780 - rand() % 400;
            rock->valueD = rand() % 0x2c00 + 0x400;
            rock->stepD = 0;
            rock->stepC = rand() % 3;
            rock->valueC = 20;
        }
    }
    task->frame++;
    if (task->frame == 220) {
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Moves and draws one rock.
 * HOW: Tumbles about all three axes. The speed is multiplied by the common drag each frame. In
 *      its last 8 frames it is drawn see-through and fades along a sine.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0043E225 ff7 DrawSuperNovaRock */
void DrawSuperNovaRock(void)
{
    s16 theTurn[2];
    s16 angleZ;
    int matrix[4];
    int myMatrixShift[2];
    int matrixDepth[2];
    s16 framesLeft;
    MovingEffectTask *ownRock;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    ownRock = (MovingEffectTask *)&effectTasks[currentEffectTask];
    theTurn[0] = ownRock->frame * -256;
    theTurn[1] = ownRock->frame * 100;
    angleZ = ownRock->frame * 20;
    PsxRotMatrixYXZ((EffectScratchVector *)theTurn, (PsxMatrix *)matrix);
    scaleZ = ownRock->valueD;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    *(int *)((char *)myMatrixShift + 2) = ownRock->x;
    *(int *)((char *)myMatrixShift + 6) = ownRock->y;
    *(int *)((char *)matrixDepth + 2) = ownRock->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    superNovaRockModel = GetDrawingOfSet(superNovaRockDrawings[ownRock->stepC], superNovaDrawings);
    if (ownRock->frame < ownRock->valueC - 8) {
        superNovaRockFlags = 0;
        superNovaRockFade = 128;
    } else {
        framesLeft = ownRock->valueC - ownRock->frame;
        superNovaRockFlags = 8;
        superNovaRockFade = PsxSin(framesLeft * 128) * 128 >> 12;
    }
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaRockModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        ownRock->stepX = ownRock->stepX * superNovaRockDrag >> 12;
        ownRock->stepY = ownRock->stepY * superNovaRockDrag >> 12;
        ownRock->stepZ = ownRock->stepZ * superNovaRockDrag >> 12;
        ownRock->stepY += ownRock->stepD;
        ownRock->x += ownRock->stepX;
        ownRock->y += ownRock->stepY;
        ownRock->z += ownRock->stepZ;
        ownRock->frame++;
        if (ownRock->frame == ownRock->valueC) {
            ownRock->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the sun that comes over the party and starts the sparks it throws off.
 * HOW: Draws the same model twice with different turns: solid behind everything, then
 *      see-through over it. It grows by 64 each frame. Each frame starts three sparks on the
 *      ground at its edge, which move away from it in a chance direction. The task ends on
 *      frame 240.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0043E47C ff7 DrawSuperNovaPartySun */
void DrawSuperNovaPartySun(void)
{
    s16 ownTurn[2];
    s16 myTurnZ;
    int ownUnused;
    s16 outwardRoom[2];
    s16 outwardZ;
    int myModelMatrix[4];
    int shiftXY[2];
    int matrixDepthSpace[2];
    EffectTask *spark;
    s16 i;
    ShownEffectTask *theSun;
    int unused[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    theSun = (ShownEffectTask *)&effectTasks[currentEffectTask];
    ownTurn[0] = theSun->frame * 32;
    ownTurn[1] = theSun->frame * 16;
    myTurnZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)ownTurn, (PsxMatrix *)myModelMatrix);
    scaleZ = theSun->valueD;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)myModelMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = theSun->x;
    *(int *)((char *)shiftXY + 6) = theSun->y;
    *(int *)((char *)matrixDepthSpace + 2) = theSun->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myModelMatrix, (PsxMatrixNode *)myModelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)myModelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)myModelMatrix);
    superNovaPartySunModel = GetDrawingOfSet(38, superNovaDrawings);
    superNovaPartySunFlags = 0;
    superNovaPartySunFade = 128;
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaPartySunModel, battleOrderingTable + 0x406c, 0, battlePacketPointer);
    ownTurn[0] = theSun->frame * 32;
    ownTurn[1] = theSun->frame * -32;
    myTurnZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)ownTurn, (PsxMatrix *)myModelMatrix);
    scaleZ = theSun->valueD;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)myModelMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = theSun->x;
    *(int *)((char *)shiftXY + 6) = theSun->y;
    *(int *)((char *)matrixDepthSpace + 2) = theSun->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myModelMatrix, (PsxMatrixNode *)myModelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)myModelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)myModelMatrix);
    superNovaPartySunModel = GetDrawingOfSet(38, superNovaDrawings);
    superNovaPartySunFlags = 8;
    superNovaPartySunFade = 128;
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaPartySunModel, battleOrderingTable + 80, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        for (i = 0; i < 3; i++) {
            spark = &effectTasks[StartEffectTask((int)DrawSuperNovaSunSpark)];
            ownTurn[0] = 0;
            ownTurn[1] = rand() % 0x800 - 0x400;
            myTurnZ = 0;
            PsxRotMatrix((EffectScratchVector *)ownTurn, (PsxTurnMatrix *)myModelMatrix);
            outwardRoom[0] = 0;
            outwardRoom[1] = 0;
            outwardZ = theSun->valueD / 2 + 500;
            PsxApplyMatrixSV((PsxMatrix *)myModelMatrix, (EffectScratchVector *)outwardRoom, (PointWork *)outwardRoom);
            spark->x = theSun->x + outwardRoom[0];
            spark->y = 0;
            spark->z = theSun->z + outwardZ;
            outwardRoom[0] = 0;
            outwardRoom[1] = 0;
            outwardZ = 200;
            PsxApplyMatrixSV((PsxMatrix *)myModelMatrix, (EffectScratchVector *)outwardRoom, (PointWork *)((int)spark + 12));
        }
        theSun->valueD += 64;
        theSun->frame++;
        if (theSun->frame == 240) {
            theSun->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws one spark thrown off by the sun.
 * HOW: Faces the camera, moves outwards and rises faster by 50 each frame. The task ends after
 *      20 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0043E7CE ff7 DrawSuperNovaSunSpark */
void DrawSuperNovaSunSpark(void)
{
    MovingEffectTask *spark;

    spark = (MovingEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)spark + 4), 0x1000, 0);
    superNovaSunSparkAnimation = GetSecondOfSet(37, superNovaDrawings);
    superNovaSunSparkTexture = GetSpriteOfSet(37, superNovaDrawings);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&superNovaSunSparkAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        spark->x += spark->stepX;
        spark->y += spark->stepY;
        spark->z += spark->stepZ;
        spark->stepY += -50;
        spark->frame++;
        if (spark->frame == 20) {
            spark->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the Earth before the swelling sun.
 * HOW: Stands still at half its size for 119 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0043E8D2 ff7 DrawSuperNovaEarth */
void DrawSuperNovaEarth(void)
{
    int spare;
    int modelMatrix[4];
    int matrixShift[2];
    int shiftZ[2];
    EffectTask *earth_cur;
    int unusedKept[8];

    earth_cur = &effectTasks[currentEffectTask];
    PsxRotMatrixYXZ((EffectScratchVector *)superNovaEarthTurn, (PsxMatrix *)modelMatrix);
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)superNovaEarthScale);
    *(int *)((char *)matrixShift + 2) = earth_cur->x;
    *(int *)((char *)matrixShift + 6) = earth_cur->y;
    *(int *)((char *)shiftZ + 2) = earth_cur->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)modelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
    superNovaEarthModel = GetDrawingOfSet(30, superNovaDrawings);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaEarthModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        earth_cur->frame++;
        if (earth_cur->frame == 119) {
            earth_cur->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws Venus, which breaks into triangles before the swelling sun.
 * HOW: Shown whole for 30 frames. Then 20 triangles break off each frame for 16 frames, those
 *      nearest to the sun's side first, and fly outwards. The task ends on frame 90. Stands
 *      still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0043E9C9 ff7 DrawSuperNovaVenus */
void DrawSuperNovaVenus(void)
{
    int ownUnused;
    int myModelMatrix[4];
    int shiftXY[2];
    int matrixDepthSpace[2];
    s16 index;
    s16 curBreakTime;
    EffectTask *venus;
    int unused[8];

    venus = &effectTasks[currentEffectTask];
    superNovaVenusPieces = (int)superNovaVenusTriangles;
    superNovaVenusModel = GetDrawingOfSet(29, superNovaDrawings);
    PsxRotMatrixYXZ((EffectScratchVector *)superNovaVenusTurn, (PsxMatrix *)myModelMatrix);
    PsxScaleMatrix((PsxMatrix *)myModelMatrix, (ScaleWork *)superNovaVenusScale);
    *(int *)((char *)shiftXY + 2) = venus->x;
    *(int *)((char *)shiftXY + 6) = venus->y;
    *(int *)((char *)matrixDepthSpace + 2) = venus->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myModelMatrix, (PsxMatrixNode *)myModelMatrix);
    if (venus->frame <= 30) {
        PsxSetRotMatrix((PsxTurnMatrix *)myModelMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)myModelMatrix);
        battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaVenusModel, battleOrderingTable + 112, 12, battlePacketPointer);
    } else {
        SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(43, superNovaDrawings));
        battlePacketPointer = DrawSuperNovaPlanetPieces((SuperNovaPlanetRequest *)&superNovaVenusPieces, battleOrderingTable + 112, 12, (int)battlePacketPointer, superNovaPieceOffsets, superNovaPieceAges, (PsxMatrix *)myModelMatrix);
    }
    if (battlePaused) {
    } else {
        if (venus->frame == 30) {
            SetSuperNovaPieceSpeeds((int *)superNovaVenusTriangles, 2);
        }
        if (venus->frame >= 30 && venus->frame < 46) {
            curBreakTime = venus->frame - 30;
            for (index = 0; index < 20; index++) {
                superNovaPieceAges[superNovaTriangleOrder[(curBreakTime * 20 + index)]] = 1;
            }
        }
        if (venus->frame >= 30) {
            MoveSuperNovaPieces();
        }
        venus->frame++;
        if (venus->frame == 90) {
            venus->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the triangles of a planet that breaks apart.
 * HOW: Each triangle turns about its own middle by its age and is moved by its offset.
 *      Triangles outside the view are left out. One that has broken off is drawn from both
 *      sides. The colour is the one of the triangle, or one for all when bit 0x80 of the flags
 *      is not set.
 * Entry: the request with the model; the depth table, the shift for it and the next packet,
 *        which are not used; the offsets and ages of the triangles; the planet's matrix.
 * Exit: the memory of the drawing packet. */
/* @implements 0x0043EBC1 ff7 DrawSuperNovaPlanetPieces */
PsxTexturedPacket *DrawSuperNovaPlanetPieces(SuperNovaPlanetRequest *request, int orderingTable, int depthShift, int nextPacket, SuperNovaPieceOffset *offset, s16 *ages, PsxMatrix *planetMatrix)
{
    int averageDepthHere[2];
    PsxTurnMatrix *curJoinedMatrix;
    int unusedHeld;
    PsxTexturedPacket *packet;
    PsxTurnMatrix *turnMatrix;
    int index;
    ScratchCorners *theCorners;
    SuperNovaPlanetTriangle *triangle;
    int notUsed[2];
    int curClipFlag;
    int facing[2];
    s16 brightness;
    int spare;
    int count;
    PsxShortVector *cornerCHeld;
    int vertices;
    s16 thePageBits;
    PsxShortVector *cornerB;
    int unusedNow;
    PsxShortVector *cornerA;
    int work_end_now;

    theCorners = GetScratchpad(0);
    turnMatrix = (PsxTurnMatrix *)((int)theCorners + 40);
    curJoinedMatrix = (PsxTurnMatrix *)((int)turnMatrix + 30);
    work_end_now = (int)curJoinedMatrix + 30;
    vertices = (int)request->model + 4;
    triangle = (SuperNovaPlanetTriangle *)(vertices + *request->model);
    packet = (PsxTexturedPacket *)GetPrimitiveBuffer();
    count = triangle->corner0;
    *(int *)&triangle += 2;
    thePageBits = triangle->corner0 & 0x19f | request->texturePage;
    *(int *)&triangle += 2;
    for (index = 0; index < count; index++) {
        cornerA = (PsxShortVector *)(vertices + triangle->corner0);
        cornerB = (PsxShortVector *)(vertices + triangle->corner1);
        cornerCHeld = (PsxShortVector *)(vertices + triangle->corner2);
        theCorners->corner0X = ages[index] * 256;
        theCorners->corner0Y = ages[index] * 128;
        theCorners->corner0Z = 0;
        PsxRotMatrix((EffectScratchVector *)theCorners, turnMatrix);
        theCorners->centerX = (cornerA->x + cornerB->x + cornerCHeld->x) / 3;
        theCorners->centerY = (cornerA->y + cornerB->y + cornerCHeld->y) / 3;
        theCorners->centerZ = (cornerA->z + cornerB->z + cornerCHeld->z) / 3;
        theCorners->corner0X = cornerA->x - theCorners->centerX;
        theCorners->corner0Y = cornerA->y - theCorners->centerY;
        theCorners->corner0Z = cornerA->z - theCorners->centerZ;
        theCorners->corner1X = cornerB->x - theCorners->centerX;
        theCorners->corner1Y = cornerB->y - theCorners->centerY;
        theCorners->corner1Z = cornerB->z - theCorners->centerZ;
        theCorners->corner2X = cornerCHeld->x - theCorners->centerX;
        theCorners->corner2Y = cornerCHeld->y - theCorners->centerY;
        theCorners->corner2Z = cornerCHeld->z - theCorners->centerZ;
        turnMatrix->transX = theCorners->centerX + offset->x;
        turnMatrix->transY = theCorners->centerY + offset->y;
        turnMatrix->transZ = theCorners->centerZ + offset->z;
        PsxCompMatrix(planetMatrix, (char *)turnMatrix, (PsxMatrixNode *)curJoinedMatrix);
        PsxSetRotMatrix(curJoinedMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)curJoinedMatrix);
        UpdateGteMatrices();
        GteLoadVertices(theCorners, (TracedPoint *)((int)theCorners + 8), (TracedPoint *)((int)theCorners + 16));
        GteTransformTriangle();
        GteStoreFlag(&curClipFlag);
        if (!(curClipFlag & 0x60000)) {
            GteStoreFacing(facing);
            if (facing[0] > 0 || ages[index] > 0) {
                packet->tag = 0x7000000;
                GteStoreAverageDepth(averageDepthHere);
                packet->uv0 = triangle->uv0;
                packet->uv1 = triangle->uv1;
                packet->uv2 = triangle->uv2;
                packet->texturePage = thePageBits;
                if (request->flags & 0x80) {
                    brightness = triangle->brightness & 0xff;
                    packet->colour = brightness << 16 | 0x24000000 | brightness * 256 | brightness;
                } else {
                    brightness = request->fade;
                    packet->colour = brightness << 16 | 0x24000000 | brightness * 256 | brightness;
                }
                DrawPsxPrimitive((PsxPacket *)packet);
            }
        }
        offset++;
        triangle++;
    }
    return packet;
}

/* WHAT IT DOES: Gives each triangle of a planet the speed it flies off with.
 * HOW: The speed is the place of the first corner, seen from the planet's middle, divided by a
 *      number.
 * Entry: the model and the number to divide by.
 * Exit: superNovaPieceSpeeds is filled. */
/* @implements 0x0043EFC0 ff7 SetSuperNovaPieceSpeeds */
void SetSuperNovaPieceSpeeds(int *model, s16 divisor)
{
    int ownUnused;
    s16 index;
    s16 *triangles;
    s16 count;
    int vertices;
    PsxShortVector *corner;

    superNovaSortModel = model;
    vertices = (int)superNovaSortModel + 4;
    triangles = (s16 *)(vertices + *superNovaSortModel);
    count = *triangles;
    triangles += 2;
    for (index = 0; index < count; index++) {
        corner = (PsxShortVector *)(vertices + triangles[index * 8]);
        superNovaPieceSpeeds[index].x = corner->x / divisor;
        superNovaPieceSpeeds[index].y = corner->y / divisor;
        superNovaPieceSpeeds[index].z = corner->z / divisor;
    }
}

/* WHAT IT DOES: Moves the triangles of a planet that have broken off.
 * HOW: Adds the speed to the offset, takes a tenth off the speed and makes the triangle one
 *      frame older.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0043F08F ff7 MoveSuperNovaPieces */
void MoveSuperNovaPieces(void)
{
    s16 index;

    for (index = 0; index < superNovaTriangleCount; index++) {
        if (superNovaPieceAges[index] > 0) {
            superNovaPieceOffsets[index].x += superNovaPieceSpeeds[index].x;
            superNovaPieceOffsets[index].y += superNovaPieceSpeeds[index].y;
            superNovaPieceOffsets[index].z += superNovaPieceSpeeds[index].z;
            superNovaPieceSpeeds[index].x -= superNovaPieceSpeeds[index].x / 10;
            superNovaPieceSpeeds[index].y -= superNovaPieceSpeeds[index].y / 10;
            superNovaPieceSpeeds[index].z -= superNovaPieceSpeeds[index].z / 10;
            superNovaPieceAges[index]++;
        }
    }
}

/* WHAT IT DOES: Draws Mercury, which breaks into triangles before the swelling sun.
 * HOW: Shown whole for 30 frames. Then 20 triangles break off each frame for 16 frames, those
 *      nearest to the sun's side first, and fly outwards. The task ends on frame 90. Stands
 *      still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0043F21E ff7 DrawSuperNovaMercury */
void DrawSuperNovaMercury(void)
{
    int ownUnused;
    int myModelMatrix[4];
    int shiftXY[2];
    int matrixDepthSpace[2];
    s16 index;
    s16 curBreakTime;
    EffectTask *mercury;
    int unused[8];

    mercury = &effectTasks[currentEffectTask];
    superNovaMercuryPieces = (int)superNovaMercuryTriangles;
    superNovaMercuryModel = GetDrawingOfSet(28, superNovaDrawings);
    PsxRotMatrixYXZ((EffectScratchVector *)superNovaMercuryTurn, (PsxMatrix *)myModelMatrix);
    PsxScaleMatrix((PsxMatrix *)myModelMatrix, (ScaleWork *)superNovaMercuryScale);
    *(int *)((char *)shiftXY + 2) = mercury->x;
    *(int *)((char *)shiftXY + 6) = mercury->y;
    *(int *)((char *)matrixDepthSpace + 2) = mercury->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myModelMatrix, (PsxMatrixNode *)myModelMatrix);
    if (mercury->frame <= 30) {
        PsxSetRotMatrix((PsxTurnMatrix *)myModelMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)myModelMatrix);
        battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaMercuryModel, battleOrderingTable + 112, 12, battlePacketPointer);
    } else {
        SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(41, superNovaDrawings));
        battlePacketPointer = DrawSuperNovaPlanetPieces((SuperNovaPlanetRequest *)&superNovaMercuryPieces, battleOrderingTable + 112, 12, (int)battlePacketPointer, superNovaPieceOffsets, superNovaPieceAges, (PsxMatrix *)myModelMatrix);
    }
    if (battlePaused) {
    } else {
        if (mercury->frame == 30) {
            SetSuperNovaPieceSpeeds((int *)superNovaMercuryTriangles, 2);
        }
        if (mercury->frame >= 30 && mercury->frame < 46) {
            curBreakTime = mercury->frame - 30;
            for (index = 0; index < 20; index++) {
                superNovaPieceAges[superNovaTriangleOrder[(curBreakTime * 20 + index)]] = 1;
            }
        }
        if (mercury->frame >= 30) {
            MoveSuperNovaPieces();
        }
        mercury->frame++;
        if (mercury->frame == 90) {
            mercury->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the burst with which the sun begins to swell.
 * HOW: Shows a model for each frame, over everything and facing the camera; the second frame is
 *      a white screen instead and the fifth is faded. The task ends after 6 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0043F416 ff7 DrawSuperNovaSunBurst */
void DrawSuperNovaSunBurst(void)
{
    EffectTask *burst;

    burst = &effectTasks[currentEffectTask];
    if (burst->frame == 1) {
        battlePacketPointer = AddScreenColour(255, 255, 255);
    } else {
        PlaceScaledBillboard((EffectScratchVector *)((int)burst + 4), 0x7f00, 0);
        superNovaBurstModel = GetDrawingOfSet(superNovaBurstDrawings[burst->frame], superNovaDrawings);
        superNovaBurstFade = burst->frame - 4 ? 0 : 0x1000;
        battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaBurstModel, battleOrderingTable + 0x4084, 3, battlePacketPointer);
    }
    if (battlePaused) {
    } else {
        burst->frame++;
        if (burst->frame == 6) {
            burst->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a ring of light that spreads from the sun.
 * HOW: Faces the camera, 1000 nearer than the sun, and grows along a sine to three times its
 *      size. The task ends after 8 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0043F50C ff7 DrawSuperNovaShockRing */
void DrawSuperNovaShockRing(void)
{
    EffectTask *ring;

    ring = &effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)ring + 4), PsxSin(ring->frame * 128) * 0x3000 >> 12, -1000);
    superNovaShockRingFade = 0;
    superNovaShockRingModel = GetDrawingOfSet(27, superNovaDrawings);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaShockRingModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        ring->frame++;
        if (ring->frame == 8) {
            ring->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a thin streak of light across the sun.
 * HOW: Faces the camera, 1000 nearer than the sun. Gets wider along a sine while its height,
 *      never more than 32 of 4096, goes to nothing. The task ends after 8 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0043F5CE ff7 DrawSuperNovaSunStreak */
void DrawSuperNovaSunStreak(void)
{
    EffectTask *streak;
    int scaleX;
    int streakHeight;
    int scaleZ;
    int unusedKept;

    streak = &effectTasks[currentEffectTask];
    scaleX = PsxSin(streak->frame * 128) << 12 >> 12;
    streakHeight = PsxCos(streak->frame * 128) * 32 >> 12;
    scaleZ = 0;
    PlaceTurnedSpriteScaled((EffectScratchVector *)((int)streak + 4), (EffectScratchVector *)superNovaStreakTurn, (ScaleWork *)&scaleX, -1000);
    superNovaStreakFade = 0;
    superNovaStreakModel = GetDrawingOfSet(11, superNovaDrawings);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaStreakModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        streak->frame++;
        if (streak->frame == 8) {
            streak->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the sun that swells and swallows the inner planets.
 * HOW: Draws the same model twice with different turns, solid and then see-through, and over it
 *      two pictures of the corona that turn against each other, a little smaller. From frame 24
 *      it grows by 18 each frame; the task ends on frame 364.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0043F6BD ff7 DrawSuperNovaSwellingSun */
void DrawSuperNovaSwellingSun(void)
{
    s16 theTurn[2];
    s16 angleZ;
    int curUnused;
    int matrix[4];
    int myMatrixShift[2];
    int matrixDepth[2];
    ShownEffectTask *curSun;
    int unused[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    curSun = (ShownEffectTask *)&effectTasks[currentEffectTask];
    theTurn[0] = curSun->frame * 32;
    theTurn[1] = curSun->frame * 16;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)theTurn, (PsxMatrix *)matrix);
    scaleZ = curSun->valueD;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    *(int *)((char *)myMatrixShift + 2) = curSun->x;
    *(int *)((char *)myMatrixShift + 6) = curSun->y;
    *(int *)((char *)matrixDepth + 2) = curSun->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    superNovaSwellingSunModel = GetDrawingOfSet(38, superNovaDrawings);
    superNovaSwellingSunFlags = 0;
    superNovaSwellingSunFade = 128;
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaSwellingSunModel, battleOrderingTable + 240, 12, battlePacketPointer);
    theTurn[0] = curSun->frame * 32;
    theTurn[1] = curSun->frame * -32;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)theTurn, (PsxMatrix *)matrix);
    scaleZ = curSun->valueD;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    *(int *)((char *)myMatrixShift + 2) = curSun->x;
    *(int *)((char *)myMatrixShift + 6) = curSun->y;
    *(int *)((char *)matrixDepth + 2) = curSun->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    superNovaSwellingSunModel = GetDrawingOfSet(38, superNovaDrawings);
    superNovaSwellingSunFlags = 8;
    superNovaSwellingSunFade = 128;
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaSwellingSunModel, battleOrderingTable + 80, 12, battlePacketPointer);
    theTurn[0] = 0;
    theTurn[1] = 0;
    angleZ = curSun->frame * 16;
    PlaceTurnedSprite((EffectScratchVector *)((int)curSun + 4), (EffectScratchVector *)theTurn, curSun->valueD * 0xf80 >> 12, 0);
    superNovaSwellingSunModel = GetDrawingOfSet(21, superNovaDrawings);
    superNovaSwellingSunFade = 64;
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaSwellingSunModel, battleOrderingTable + 112, 12, battlePacketPointer);
    theTurn[0] = 0;
    theTurn[1] = 0;
    angleZ = curSun->frame * -16;
    PlaceTurnedSprite((EffectScratchVector *)((int)curSun + 4), (EffectScratchVector *)theTurn, curSun->valueD * 0xf80 >> 12, 0);
    superNovaSwellingSunModel = GetDrawingOfSet(22, superNovaDrawings);
    superNovaSwellingSunFade = 64;
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaSwellingSunModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        if (curSun->frame >= 24) {
            curSun->valueD += 18;
        }
        curSun->frame++;
        if (curSun->frame == 364) {
            curSun->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves one corner of the sun between two of its shapes.
 * HOW: Goes the way from one shape to the next in three steps.
 * Entry: the number of the corner, its place in the model, which is not used, and the corner
 *        that is drawn.
 * Exit: the corner that is drawn is set. */
/* @implements 0x0043FA16 ff7 BendSuperNovaSunVertex */
void BendSuperNovaSunVertex(int vertexIndex, int modelPlace, FloatVector *shownPlace)
{
    int notUsed;
    PsxShortVector *fromPlace;
    PsxShortVector *theToPlace;
    int thirds;

    fromPlace = (PsxShortVector *)(superNovaSunShapes[superNovaSunShape] + vertexIndex * 8);
    theToPlace = (PsxShortVector *)(superNovaSunNextShapes[superNovaSunShape] + vertexIndex * 8);
    thirds = superNovaSunShapeStep;
    shownPlace->x = (float)(fromPlace->x + (theToPlace->x - fromPlace->x) * thirds / 3);
    shownPlace->y = (float)(fromPlace->y + (theToPlace->y - fromPlace->y) * thirds / 3);
    shownPlace->z = (float)(fromPlace->z + (theToPlace->z - fromPlace->z) * thirds / 3);
}

/* WHAT IT DOES: Draws the sun while it changes its shape, with its corona.
 * HOW: The sun goes through seven shapes, three frames each, and gets brighter along a sine.
 *      The corona is drawn see-through at a slightly smaller scale. The task ends on frame 20.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0043FAE5 ff7 DrawSuperNovaChangingSun */
void DrawSuperNovaChangingSun(void)
{
    int curUnused[2];
    int matrix[4];
    int myMatrixShift[2];
    int matrixDepth[2];
    int thisUnused[3];
    EffectTask *curSun;
    int unused[7];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    curSun = &effectTasks[currentEffectTask];
    PsxRotMatrixYXZ((EffectScratchVector *)superNovaSunTurn, (PsxMatrix *)matrix);
    scaleZ = 0x4000;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxRotMatrixYXZ((EffectScratchVector *)superNovaSunTurn, (PsxMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    *(int *)((char *)myMatrixShift + 2) = curSun->x;
    *(int *)((char *)myMatrixShift + 6) = curSun->y;
    *(int *)((char *)matrixDepth + 2) = curSun->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    superNovaSunFlags = 0;
    superNovaSunModel = GetDrawingOfSet(18, superNovaDrawings);
    superNovaSunFade = (PsxSin(curSun->frame * 46) * 128 >> 12) + 127;
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaSunModel, battleOrderingTable + 112, 12, battlePacketPointer);
    PsxRotMatrixYXZ((EffectScratchVector *)superNovaCoronaTurn, (PsxMatrix *)matrix);
    scaleZ = 0x3c00;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    *(int *)((char *)myMatrixShift + 2) = curSun->x;
    *(int *)((char *)myMatrixShift + 6) = curSun->y;
    *(int *)((char *)matrixDepth + 2) = curSun->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    PsxSetFarColour(0, 0, 0);
    superNovaCoronaFlags = 136;
    superNovaCoronaModel = GetDrawingOfSet(19, superNovaDrawings);
    superNovaCoronaFade = 0;
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaCoronaModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        curSun->frame++;
        if (curSun->frame == 20) {
            curSun->state = 0xffff;
        } else if (curSun->frame == 21) {
        } else {
            superNovaSunModel = GetDrawingOfSet(18, superNovaDrawings);
            superNovaSunShape = curSun->frame / 3;
            superNovaSunShapeStep = curSun->frame % 3;
            if (superNovaSunModel) {
                ForEachVertexWithNormal((int)BendSuperNovaSunVertex, (DrawnPolygonSet *)superNovaSunModel->contents);
            }
        }
    }
}

/* WHAT IT DOES: Draws the reflections of the sun in the lens.
 * HOW: Six pictures lie on a line that starts at the sun as the camera sees it. The line moves
 *      on by less each frame. The pictures fade along a cosine and the task ends after 30
 *      frames. A list gives each picture its frame and palette.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0043FD77 ff7 DrawSuperNovaLensFlare */
void DrawSuperNovaLensFlare(void)
{
    int myClipFlag;
    s16 sunSeen[2];
    s16 thisSunSeenZ;
    int modelMatrix[4];
    int matrixShift[2];
    int shiftZ[2];
    s16 indexKept;
    MovingEffectTask *flareHere;

    flareHere = (MovingEffectTask *)&effectTasks[currentEffectTask];
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTransSV((EffectScratchVector *)superNovaFlareSource, (EffectScratchVector *)sunSeen, &myClipFlag);
    for (indexKept = 1; indexKept < 7; indexKept++) {
        PsxRotMatrix((EffectScratchVector *)superNovaFlareTurn, (PsxTurnMatrix *)modelMatrix);
        PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)superNovaFlareScale);
        *(int *)((char *)matrixShift + 2) = sunSeen[0] + flareHere->x * indexKept / 6;
        *(int *)((char *)matrixShift + 6) = sunSeen[1] + flareHere->y * indexKept / 6;
        *(int *)((char *)shiftZ + 2) = thisSunSeenZ + flareHere->z * indexKept / 6;
        PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
        superNovaFlareAnimation = GetSecondOfSet(17, superNovaDrawings);
        superNovaFlareTexture = GetSpriteOfSet(17, superNovaDrawings);
        superNovaFlareFrame = superNovaFlarePictures[indexKept] - 1 | 0x8000;
        superNovaFlarePalette = (superNovaFlarePictures[indexKept] - 1) * 64;
        superNovaFlareBlue = PsxCos(flareHere->frame * 34) * 128 >> 12;
        superNovaFlareGreen = superNovaFlareBlue;
        superNovaFlareRed = superNovaFlareGreen;
        battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&superNovaFlareAnimation, battleOrderingTable + 0x4084, 3, battlePacketPointer);
    }
    if (battlePaused) {
    } else {
        flareHere->stepX -= flareHere->stepX / 6;
        flareHere->stepY -= flareHere->stepY / 6;
        flareHere->stepZ -= flareHere->stepZ / 6;
        flareHere->x += flareHere->stepX;
        flareHere->y += flareHere->stepY;
        flareHere->z += flareHere->stepZ;
        flareHere->frame++;
        if (flareHere->frame == 30) {
            flareHere->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the great rock in the picture of the inner planets.
 * HOW: Stands still; on frame 90, when the picture changes, it is put to another place. The
 *      task ends on frame 118.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0044000F ff7 DrawSuperNovaMeteorite */
void DrawSuperNovaMeteorite(void)
{
    int spare;
    int modelMatrix[4];
    int matrixShift[2];
    int shiftZ[2];
    EffectTask *meteoritePtr;
    int unused_kept[8];

    meteoritePtr = &effectTasks[currentEffectTask];
    PsxRotMatrixZYX((ShownEffectTask *)superNovaMeteoriteTurn, (PsxMatrixNode *)modelMatrix);
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)superNovaMeteoriteScale);
    *(int *)((char *)matrixShift + 2) = meteoritePtr->x;
    *(int *)((char *)matrixShift + 6) = meteoritePtr->y;
    *(int *)((char *)shiftZ + 2) = meteoritePtr->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)modelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
    superNovaMeteoriteModel = GetDrawingOfSet(12, superNovaDrawings);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaMeteoriteModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        if (meteoritePtr->frame == 90) {
            meteoritePtr->x = 0xff38;
            meteoritePtr->y = 900;
            meteoritePtr->z = 0x3e80;
        }
        meteoritePtr->frame++;
        if (meteoritePtr->frame == 118) {
            meteoritePtr->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the Earth or Mars as a still model.
 * HOW: The task's number chooses the planet, and its size was given at the start. The task ends
 *      on frame 118.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0044012D ff7 DrawSuperNovaPlanet */
void DrawSuperNovaPlanet(void)
{
    int myModelMatrix[4];
    int shiftXY[2];
    int matrixDepth[2];
    int unused;
    ShownEffectTask *onePlanet;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    onePlanet = (ShownEffectTask *)&effectTasks[currentEffectTask];
    scaleZ = onePlanet->valueD;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxRotMatrixYXZ((EffectScratchVector *)superNovaPlanetTurn, (PsxMatrix *)myModelMatrix);
    PsxScaleMatrix((PsxMatrix *)myModelMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = onePlanet->x;
    *(int *)((char *)shiftXY + 6) = onePlanet->y;
    *(int *)((char *)matrixDepth + 2) = onePlanet->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myModelMatrix, (PsxMatrixNode *)myModelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)myModelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)myModelMatrix);
    superNovaPlanetModel = GetDrawingOfSet(superNovaPlanetDrawings[onePlanet->stepC], superNovaDrawings);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaPlanetModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        onePlanet->frame++;
        if (onePlanet->frame == 118) {
            onePlanet->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the far sun or Mercury as a picture that faces the camera.
 * HOW: The task's number chooses the picture. The sun is always put 20000 away, wherever the
 *      camera is. The task ends on frame 118.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00440245 ff7 DrawSuperNovaFarPlanet */
void DrawSuperNovaFarPlanet(void)
{
    PsxTurnMatrix *matrix;
    ShownEffectTask *picture;

    picture = (ShownEffectTask *)&effectTasks[currentEffectTask];
    matrix = PlaceScaledBillboard((EffectScratchVector *)((int)picture + 4), picture->valueD, 0);
    if (!picture->stepC) {
        matrix->transZ = 0x4e20;
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
    }
    superNovaFarPlanetAnimation = GetSecondOfSet(superNovaFarPlanetDrawings[picture->stepC], superNovaDrawings);
    superNovaFarPlanetTexture = GetSpriteOfSet(superNovaFarPlanetDrawings[picture->stepC], superNovaDrawings);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&superNovaFarPlanetAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        picture->frame++;
        if (picture->frame == 118) {
            picture->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the light that grows over the screen when Jupiter is struck.
 * HOW: Faces the camera and grows along a sine to its full size over 20 frames, drawn over
 *      everything.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0044033B ff7 DrawSuperNovaJupiterFlash */
void DrawSuperNovaJupiterFlash(void)
{
    int curFlag;
    int matrix[4];
    int shiftRoom[4];
    ShownEffectTask *flash;
    int unused[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    flash = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)flash + 4), (EffectScratchWork *)((char *)shiftRoom + 2), &curFlag);
    PsxRotMatrixYXZ((EffectScratchVector *)superNovaJupiterFlashTurn, (PsxMatrix *)matrix);
    scaleZ = PsxSin(flash->frame * 51) * flash->valueD >> 12;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    superNovaJupiterFlashModel = GetDrawingOfSet(11, superNovaDrawings);
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaJupiterFlashModel, battleOrderingTable + 0x4084, 3, battlePacketPointer);
    if (battlePaused) {
    } else {
        flash->frame++;
        if (flash->frame == 20) {
            flash->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the light that flashes over the screen when Pluto is struck.
 * HOW: Faces the camera and grows along a sine over 30 frames while it fades to black, drawn
 *      over everything.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0044046E ff7 DrawSuperNovaPlutoFlash */
void DrawSuperNovaPlutoFlash(void)
{
    int curFlag;
    int matrix[4];
    int shiftRoom[4];
    ShownEffectTask *flash;
    int unused[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    flash = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)flash + 4), (EffectScratchWork *)((char *)shiftRoom + 2), &curFlag);
    PsxRotMatrixYXZ((EffectScratchVector *)superNovaPlutoFlashTurn, (PsxMatrix *)matrix);
    scaleZ = PsxSin(flash->frame * 34) * flash->valueD >> 12;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    superNovaPlutoFlashFade = PsxSin(flash->frame * 34) << 12 >> 12;
    superNovaPlutoFlashModel = GetDrawingOfSet(11, superNovaDrawings);
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaPlutoFlashModel, battleOrderingTable + 0x4084, 3, battlePacketPointer);
    if (battlePaused) {
    } else {
        flash->frame++;
        if (flash->frame == 30) {
            flash->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one ray of light that shoots out of Jupiter.
 * HOW: Points in a chance direction. Its size along its own x axis goes up and down along a
 *      sine over 45 frames while it fades to black; the other two sizes stay the same.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004405C1 ff7 DrawSuperNovaJupiterRay */
void DrawSuperNovaJupiterRay(void)
{
    int flag;
    int modelMatrix[4];
    int matrixShift[4];
    ShownEffectTask *rayHere;
    int unusedKept[8];

    rayHere = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)rayHere + 4), (EffectScratchWork *)((char *)matrixShift + 2), &flag);
    PsxRotMatrixZYX((ShownEffectTask *)((int)rayHere + 12), (PsxMatrixNode *)modelMatrix);
    superNovaRayScale = PsxSin(rayHere->frame * 45) * rayHere->valueD >> 12;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&superNovaRayScale);
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
    superNovaRayFade = PsxSin(rayHere->frame * 22) << 12 >> 12;
    superNovaRayModel = GetDrawingOfSet(10, superNovaDrawings);
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaRayModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        rayHere->frame++;
        if (rayHere->frame == 45) {
            rayHere->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves one corner of Jupiter between its whole and its struck shape.
 * HOW: Goes the way from one shape to the other in 256ths.
 * Entry: the number of the corner, its place in the model, which is not used, and the corner
 *        that is drawn.
 * Exit: the corner that is drawn is set. */
/* @implements 0x0044070A ff7 BendSuperNovaJupiterVertex */
void BendSuperNovaJupiterVertex(int vertexIndex, int modelPlace, FloatVector *shownPlace)
{
    int notUsed;
    PsxShortVector *wholePlace;
    PsxShortVector *theStruckPlace;
    int bendPart;

    wholePlace = (PsxShortVector *)(superNovaJupiterFromShape + vertexIndex * 8);
    theStruckPlace = (PsxShortVector *)(superNovaJupiterToShape + vertexIndex * 8);
    bendPart = superNovaJupiterBend;
    shownPlace->x = (float)(wholePlace->x + ((theStruckPlace->x - wholePlace->x) * bendPart >> 8));
    shownPlace->y = (float)(wholePlace->y + ((theStruckPlace->y - wholePlace->y) * bendPart >> 8));
    shownPlace->z = (float)(wholePlace->z + ((theStruckPlace->z - wholePlace->z) * bendPart >> 8));
}

/* WHAT IT DOES: Draws Jupiter, which comes nearer, is dented by the comet and glows.
 * HOW: Grows evenly to four times its size over 70 frames, then by 128 each frame. From frame
 *      70 it takes half of what is left of the way to its struck shape each frame. From frame
 *      85 it gets brighter until the task ends on frame 139.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004407BA ff7 DrawSuperNovaJupiter */
void DrawSuperNovaJupiter(void)
{
    int myModelMatrix[4];
    int shiftXY[2];
    int matrixDepth[2];
    int thisUnused[2];
    s16 oneStep;
    EffectTask *jupiter;
    int unused[7];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    jupiter = &effectTasks[currentEffectTask];
    oneStep = jupiter->frame < 70 ? jupiter->frame : 70;
    scaleX = (oneStep << 14) / 70;
    curScaleY = (oneStep << 14) / 70;
    scaleZ = (oneStep << 14) / 70;
    oneStep = jupiter->frame - 70;
    if (oneStep > 0) {
        scaleX += oneStep * 128;
        curScaleY += oneStep * 128;
        scaleZ += oneStep * 128;
    }
    PsxRotMatrixZYX((ShownEffectTask *)superNovaJupiterTurn, (PsxMatrixNode *)myModelMatrix);
    PsxScaleMatrix((PsxMatrix *)myModelMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = jupiter->x;
    *(int *)((char *)shiftXY + 6) = jupiter->y;
    *(int *)((char *)matrixDepth + 2) = jupiter->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myModelMatrix, (PsxMatrixNode *)myModelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)myModelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)myModelMatrix);
    if (jupiter->frame >= 85) {
        superNovaJupiterFade = (jupiter->frame - 85) * 127 / 54 + 128;
    }
    superNovaJupiterModel = GetDrawingOfSet(9, superNovaDrawings);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaJupiterModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        if (jupiter->frame >= 70) {
            oneStep = (256 - superNovaJupiterBend) / 2;
            if (oneStep > 0) {
                superNovaJupiterBend += oneStep;
                if (superNovaJupiterModel) {
                    ForEachVertexWithNormal((int)BendSuperNovaJupiterVertex, (DrawnPolygonSet *)superNovaJupiterModel->contents);
                }
            }
        }
        jupiter->frame++;
        if (jupiter->frame == 139) {
            jupiter->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one block of ice of Saturn's ring until the comet reaches it, then starts
 *      its explosion.
 * HOW: Stands still for the time given at the start. Its turn is not read from its own record
 *      but from that of the last explosion, or from an empty record before the first one, so
 *      the chance turn it was given is not used.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004409DC ff7 DrawSuperNovaIceBlock */
void DrawSuperNovaIceBlock(void)
{
    int modelMatrix[4];
    int matrixShift[2];
    int shiftZ[2];

    superNovaIceTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!superNovaIceTask->frame) {
        superNovaLastExplosion = (ShownEffectTask *)superNovaEmptyExplosion;
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)superNovaLastExplosion + 12), (PsxMatrix *)modelMatrix);
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)superNovaIceScale);
    *(int *)((char *)matrixShift + 2) = superNovaIceTask->x;
    *(int *)((char *)matrixShift + 6) = superNovaIceTask->y;
    *(int *)((char *)shiftZ + 2) = superNovaIceTask->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)modelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
    superNovaIceModel = GetDrawingOfSet(superNovaIceDrawings[superNovaIceTask->stepC], superNovaDrawings);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaIceModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        superNovaIceTask->frame++;
        if (superNovaIceTask->frame == superNovaIceTask->stepD) {
            superNovaLastExplosion = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawSuperNovaIceExplosion)];
            superNovaLastExplosion->x = superNovaIceTask->x;
            superNovaLastExplosion->y = superNovaIceTask->y;
            superNovaLastExplosion->z = superNovaIceTask->z;
            superNovaLastExplosion->valueD = 0;
            superNovaLastExplosion->stepD = 0;
            superNovaIceTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ball of light of a block of ice that explodes.
 * HOW: Faces the camera, 500 nearer, and grows by a quarter of what is left to its full size
 *      each frame. It ends when the comet's task has ended.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00440B92 ff7 DrawSuperNovaIceExplosion */
void DrawSuperNovaIceExplosion(void)
{
    ShownEffectTask *explosion;

    explosion = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)explosion + 4), explosion->valueD, -500);
    superNovaIceExplosionModel = GetDrawingOfSet(8, superNovaDrawings);
    superNovaIceExplosionFade = 0;
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaIceExplosionModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        explosion->valueD += (0x1000 - explosion->valueD) / 4;
        if (!superNovaCometTask->state) {
            explosion->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws Saturn's ring close to the camera.
 * HOW: A still, see-through model, shown for 95 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00440C65 ff7 DrawSuperNovaSaturnRing */
void DrawSuperNovaSaturnRing(void)
{
    int myModelMatrix[4];
    int shiftXY[2];
    int matrixDepth[2];
    int unused;
    EffectTask *ring;

    ring = &effectTasks[currentEffectTask];
    PsxRotMatrixZYX((ShownEffectTask *)superNovaRingTurn, (PsxMatrixNode *)myModelMatrix);
    PsxScaleMatrix((PsxMatrix *)myModelMatrix, (ScaleWork *)superNovaRingScale);
    *(int *)((char *)shiftXY + 2) = ring->x;
    *(int *)((char *)shiftXY + 6) = ring->y;
    *(int *)((char *)matrixDepth + 2) = ring->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myModelMatrix, (PsxMatrixNode *)myModelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)myModelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)myModelMatrix);
    superNovaRingModel = GetDrawingOfSet(4, superNovaDrawings);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaRingModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        ring->frame++;
        if (ring->frame == 95) {
            ring->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task of a still model near Saturn's ring that is not shown.
 * HOW: Sets the matrix and draws for 95 frames, but its request never gets a model, so nothing
 *      is seen of it.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00440D5C ff7 DrawSuperNovaMissingModel */
void DrawSuperNovaMissingModel(void)
{
    int myModelMatrix[4];
    int shiftXY[2];
    int matrixDepth[2];
    int unused;
    EffectTask *oneTask;

    oneTask = &effectTasks[currentEffectTask];
    PsxRotMatrixZYX((ShownEffectTask *)superNovaMissingModelTurn, (PsxMatrixNode *)myModelMatrix);
    PsxScaleMatrix((PsxMatrix *)myModelMatrix, (ScaleWork *)superNovaMissingModelScale);
    *(int *)((char *)shiftXY + 2) = oneTask->x;
    *(int *)((char *)shiftXY + 6) = oneTask->y;
    *(int *)((char *)matrixDepth + 2) = oneTask->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myModelMatrix, (PsxMatrixNode *)myModelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)myModelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)myModelMatrix);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)superNovaMissingModelRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        oneTask->frame++;
        if (oneTask->frame == 95) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws Saturn with its ring.
 * HOW: Two still models at the same place, shown for 48 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00440E3D ff7 DrawSuperNovaSaturn */
void DrawSuperNovaSaturn(void)
{
    int myModelMatrix[4];
    int shiftXY[2];
    int matrixDepth[2];
    int unused[3];
    EffectTask *thisSaturn;

    thisSaturn = &effectTasks[currentEffectTask];
    PsxRotMatrixZYX((ShownEffectTask *)superNovaSaturnTurn, (PsxMatrixNode *)myModelMatrix);
    PsxScaleMatrix((PsxMatrix *)myModelMatrix, (ScaleWork *)superNovaSaturnScale);
    *(int *)((char *)shiftXY + 2) = thisSaturn->x;
    *(int *)((char *)shiftXY + 6) = thisSaturn->y;
    *(int *)((char *)matrixDepth + 2) = thisSaturn->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myModelMatrix, (PsxMatrixNode *)myModelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)myModelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)myModelMatrix);
    superNovaSaturnModel = GetDrawingOfSet(3, superNovaDrawings);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaSaturnModel, battleOrderingTable + 112, 12, battlePacketPointer);
    superNovaSaturnModel = GetDrawingOfSet(2, superNovaDrawings);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaSaturnModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        thisSaturn->frame++;
        if (thisSaturn->frame == 48) {
            thisSaturn->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Shows the caption with the name of a planet.
 * HOW: The task's number chooses the frame of the sprite. Drawn without the camera and before
 *      everything else; gets bright quickly and goes out again along a sine over 30 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00440F6E ff7 DrawSuperNovaCaption */
void DrawSuperNovaCaption(void)
{
    s16 brightness;
    int modelMatrix[4];
    int matrixShift[2];
    int shiftZ[2];
    ShownEffectTask *captionNow;

    captionNow = (ShownEffectTask *)&effectTasks[currentEffectTask];
    superNovaCaptionAnimation = GetSecondOfSet(46, superNovaDrawings);
    superNovaCaptionTexture = GetSpriteOfSet(46, superNovaDrawings);
    PsxRotMatrix((EffectScratchVector *)superNovaCaptionTurn, (PsxTurnMatrix *)modelMatrix);
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)superNovaCaptionScale);
    *(int *)((char *)matrixShift + 2) = captionNow->x;
    *(int *)((char *)matrixShift + 6) = captionNow->y;
    *(int *)((char *)shiftZ + 2) = captionNow->z;
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
    brightness = PsxSin(captionNow->frame * 68) * 512 >> 12;
    if (brightness > 128) {
        brightness = 128;
    }
    SetPrimitiveDepth(0.999f, 1.0f);
    superNovaCaptionBlue = brightness;
    superNovaCaptionGreen = superNovaCaptionBlue;
    superNovaCaptionRed = superNovaCaptionGreen;
    superNovaCaptionFrame = captionNow->stepC;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&superNovaCaptionAnimation, battleOrderingTable + 0x4084, 3, battlePacketPointer);
    if (battlePaused) {
    } else {
        captionNow->frame++;
        if (captionNow->frame == 30) {
            captionNow->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws Pluto, which bursts when the comet strikes it.
 * HOW: Shown whole for 50 frames. Then all 512 triangles break off at once and fly outwards.
 *      The task ends on frame 83. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004410D6 ff7 DrawSuperNovaPluto */
void DrawSuperNovaPluto(void)
{
    int myModelMatrix[4];
    int shiftXY[2];
    int matrixDepth[2];
    int unused;
    s16 indexValue;
    s16 time;
    EffectTask *pluto;

    pluto = &effectTasks[currentEffectTask];
    superNovaPlutoModel = 0;
    superNovaPlutoPieces = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)superNovaPlutoTurn, (PsxMatrix *)myModelMatrix);
    PsxScaleMatrix((PsxMatrix *)myModelMatrix, (ScaleWork *)superNovaPlutoScale);
    *(int *)((char *)shiftXY + 2) = pluto->x;
    *(int *)((char *)shiftXY + 6) = pluto->y;
    *(int *)((char *)matrixDepth + 2) = pluto->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myModelMatrix, (PsxMatrixNode *)myModelMatrix);
    if (pluto->frame <= 50) {
        superNovaPlutoModel = GetDrawingOfSet(1, superNovaDrawings);
        PsxSetRotMatrix((PsxTurnMatrix *)myModelMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)myModelMatrix);
        battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaPlutoModel, battleOrderingTable + 112, 12, battlePacketPointer);
    } else {
        superNovaPlutoPieces = (int)superNovaPlutoTriangles;
        SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(39, superNovaDrawings));
        battlePacketPointer = DrawSuperNovaPlanetPieces((SuperNovaPlanetRequest *)&superNovaPlutoPieces, battleOrderingTable + 112, 12, (int)battlePacketPointer, superNovaPieceOffsets, superNovaPieceAges, (PsxMatrix *)myModelMatrix);
    }
    if (battlePaused) {
    } else {
        if (pluto->frame == 50) {
            SetSuperNovaPieceSpeeds((int *)superNovaPlutoTriangles, 2);
        }
        if (pluto->frame >= 50 && pluto->frame < 51) {
            time = pluto->frame - 50;
            for (indexValue = 0; indexValue < 512; indexValue++) {
                superNovaPieceAges[superNovaTriangleOrder[(time * 512 + indexValue)]] = 1;
            }
        }
        if (pluto->frame >= 50) {
            MoveSuperNovaPieces();
        }
        pluto->frame++;
        if (pluto->frame == 83) {
            pluto->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws the comet.
 * HOW: Points the way it flies. Two layers of the same model turn against each other about that
 *      axis, the second two thirds as large. The size goes evenly from the first size to the
 *      last over the time given at the start; then the task ends.
 * Entry: none; reads the running effect task and the comet's sizes.
 * Exit: nothing. */
/* @implements 0x004412E5 ff7 DrawSuperNovaComet */
void DrawSuperNovaComet(void)
{
    int myModelMatrix[4];
    int shiftXY[2];
    int matrixDepth[2];
    int unused;
    MovingEffectTask *theComet;
    int directionMatrixHere[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    theComet = (MovingEffectTask *)&effectTasks[currentEffectTask];
    BuildDirectionMatrix((PsxMatrix *)((int)theComet + 12), (PsxMatrix *)directionMatrixHere);
    superNovaCometTurnZ = theComet->frame * 32;
    PsxRotMatrixYXZ((EffectScratchVector *)superNovaCometTurn, (PsxMatrix *)myModelMatrix);
    PsxMulMatrix0((PsxMatrix *)directionMatrixHere, (PsxMatrix *)myModelMatrix, (PsxTurnMatrix *)myModelMatrix);
    scaleX = superNovaCometStartScaleX + (superNovaCometEndScaleX - superNovaCometStartScaleX) * theComet->frame / theComet->stepD;
    curScaleY = superNovaCometStartScaleY + (superNovaCometEndScaleY - superNovaCometStartScaleY) * theComet->frame / theComet->stepD;
    scaleZ = superNovaCometStartScaleZ + (superNovaCometEndScaleZ - superNovaCometStartScaleZ) * theComet->frame / theComet->stepD;
    PsxScaleMatrix((PsxMatrix *)myModelMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = theComet->x;
    *(int *)((char *)shiftXY + 6) = theComet->y;
    *(int *)((char *)matrixDepth + 2) = theComet->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myModelMatrix, (PsxMatrixNode *)myModelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)myModelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)myModelMatrix);
    superNovaCometModel = GetDrawingOfSet(48, superNovaDrawings);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaCometModel, battleOrderingTable + 112, 12, battlePacketPointer);
    superNovaCometTurnZ = -theComet->frame * 32;
    PsxRotMatrixYXZ((EffectScratchVector *)superNovaCometTurn, (PsxMatrix *)myModelMatrix);
    PsxMulMatrix0((PsxMatrix *)directionMatrixHere, (PsxMatrix *)myModelMatrix, (PsxTurnMatrix *)myModelMatrix);
    scaleX -= scaleX / 3;
    curScaleY -= curScaleY / 3;
    scaleZ -= scaleZ / 3;
    PsxScaleMatrix((PsxMatrix *)myModelMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = theComet->x;
    *(int *)((char *)shiftXY + 6) = theComet->y;
    *(int *)((char *)matrixDepth + 2) = theComet->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myModelMatrix, (PsxMatrixNode *)myModelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)myModelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)myModelMatrix);
    superNovaCometModel = GetDrawingOfSet(48, superNovaDrawings);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaCometModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        theComet->x += theComet->stepX;
        theComet->y += theComet->stepY;
        theComet->z += theComet->stepZ;
        theComet->frame++;
        if (theComet->frame == theComet->stepD) {
            theComet->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the turning galaxy the comet comes through.
 * HOW: Grows evenly to six times its size over 90 frames. Spins about its own axis while the
 *      whole of it tilts slowly. The task ends on frame 135.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004415DB ff7 DrawSuperNovaGalaxy */
void DrawSuperNovaGalaxy(void)
{
    int myModelMatrix[4];
    int shiftXY[2];
    int matrixDepth[2];
    int thisUnused;
    s16 growTimeNow;
    int unused[3];
    MovingEffectTask *galaxy;
    int tiltMatrix[8];
    int theScaleX;
    int sizeYWord;
    int scaleZ;
    int unusedKept;

    galaxy = (MovingEffectTask *)&effectTasks[currentEffectTask];
    growTimeNow = galaxy->frame < 90 ? galaxy->frame : 90;
    theScaleX = growTimeNow * 0x6000 / 90;
    sizeYWord = growTimeNow * 0x6000 / 90;
    scaleZ = growTimeNow * 0x6000 / 90;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)galaxy + 12), (PsxMatrix *)myModelMatrix);
    PsxRotMatrixYXZ((EffectScratchVector *)&superNovaGalaxyTiltX, (PsxMatrix *)tiltMatrix);
    PsxMulMatrix2((PsxMatrix *)tiltMatrix, (PsxMatrixNode *)myModelMatrix);
    PsxScaleMatrix((PsxMatrix *)myModelMatrix, (ScaleWork *)&theScaleX);
    *(int *)((char *)shiftXY + 2) = galaxy->x;
    *(int *)((char *)shiftXY + 6) = galaxy->y;
    *(int *)((char *)matrixDepth + 2) = galaxy->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myModelMatrix, (PsxMatrixNode *)tiltMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)tiltMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)tiltMatrix);
    superNovaGalaxyModel = GetDrawingOfSet(47, superNovaDrawings);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaGalaxyModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        galaxy->stepX = galaxy->stepX;
        galaxy->stepY += 0xfff8;
        galaxy->stepZ = galaxy->stepZ;
        superNovaGalaxyTiltX += -3;
        superNovaGalaxyTiltY = superNovaGalaxyTiltY;
        superNovaGalaxyTiltZ += 2;
        galaxy->frame++;
        if (galaxy->frame == 135) {
            galaxy->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Shows the chart of the sky that glides upwards.
 * HOW: Drawn without the camera, behind the rest. Moves up by 20 each frame; gets bright and
 *      dark again along a sine over 60 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004417BD ff7 DrawSuperNovaSkyChart */
void DrawSuperNovaSkyChart(void)
{
    s16 brightness;
    int modelMatrix[4];
    int matrixShift[2];
    int shiftZ[2];
    EffectTask *chartUsed;

    chartUsed = &effectTasks[currentEffectTask];
    PsxRotMatrix((EffectScratchVector *)superNovaChartTurn, (PsxTurnMatrix *)modelMatrix);
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)superNovaChartScale);
    *(int *)((char *)matrixShift + 2) = chartUsed->x;
    *(int *)((char *)matrixShift + 6) = chartUsed->y;
    *(int *)((char *)shiftZ + 2) = chartUsed->z;
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
    brightness = PsxSin(chartUsed->frame * 34) * 128 >> 12;
    if (brightness > 128) {
        brightness = 128;
    }
    superNovaChartAnimation = GetSecondOfSet(49, superNovaDrawings);
    superNovaChartTexture = GetSpriteOfSet(49, superNovaDrawings);
    superNovaChartBlue = brightness;
    superNovaChartGreen = superNovaChartBlue;
    superNovaChartRed = superNovaChartGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&superNovaChartAnimation, battleOrderingTable + 0x4070, 1, battlePacketPointer);
    if (battlePaused) {
    } else {
        chartUsed->y -= 20;
        chartUsed->frame++;
        if (chartUsed->frame == 60) {
            chartUsed->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one of two nebulas among the stars.
 * HOW: A square of the screen, 64 or 127 dots a side, at a far point that follows only the turn
 *      of the camera, so it never comes nearer. The task's number chooses its picture, size and
 *      palette. The task ends when space is no longer shown.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00441917 ff7 DrawSuperNovaNebula */
void DrawSuperNovaNebula(void)
{
    int myClipFlag;
    int turnMatrix[4];
    int shiftXY[2];
    int matrixDepthNow[2];
    int unusedWord;
    int oneScreenDepth;
    s16 firstPalette;
    PsxTexturedQuad *ownQuad;
    int notUsed[2];
    float lastDepth;
    float lastInverseWKept;
    int theUnused[3];
    int oneDepth1;
    int inverse1;
    int unusedStore[3];
    int depth2Used;
    int inverseC;
    int spare[2];
    int depthAUsed;
    int inverse0Now;
    int depthWorkNow[2];
    ShownEffectTask *theNebula;
    int unused[8];
    s16 pageNumber;
    int unusedNow;

    theNebula = (ShownEffectTask *)&effectTasks[currentEffectTask];
    pageNumber = 59;
    firstPalette = 0x7f88;
    PsxRotMatrix((EffectScratchVector *)superNovaNebulaTurn, (PsxTurnMatrix *)turnMatrix);
    PsxMulMatrix0((PsxMatrix *)battleCameraMatrix, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
    *(int *)((char *)matrixDepthNow + 2) = 0;
    *(int *)((char *)shiftXY + 6) = *(int *)((char *)matrixDepthNow + 2);
    *(int *)((char *)shiftXY + 2) = *(int *)((char *)shiftXY + 6);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    UpdateGteMatrices();
    ownQuad = (PsxTexturedQuad *)GetPrimitiveBuffer();
    oneScreenDepth = PsxRotTransPersKeepDepth((EffectScratchVector *)((int)theNebula + 4), (ScratchCorners *)((int)ownQuad + 8), (EffectScratchWork *)depthWorkNow, &myClipFlag);
    lastDepth = PsxGetLastDepth();
    oneDepth1 = *(int *)&lastDepth;
    depth2Used = oneDepth1;
    depthAUsed = depth2Used;
    lastInverseWKept = PsxGetLastInverseW();
    inverse1 = *(int *)&lastInverseWKept;
    inverseC = inverse1;
    inverse0Now = inverseC;
    if (oneScreenDepth > 0 && !(myClipFlag & 0x60000)) {
        ownQuad->colour = 0x2e808080;
        ownQuad->tag = 0x9000000;
        ownQuad->palette = firstPalette + theNebula->stepC * 64;
        ownQuad->texturePage = pageNumber;
        ownQuad->u2 = 0;
        ownQuad->u0 = 0;
        ownQuad->u3 = superNovaNebulaSizes[theNebula->stepC];
        ownQuad->u1 = ownQuad->u3;
        ownQuad->v1 = superNovaNebulaTextureTops[theNebula->stepC];
        ownQuad->v0 = ownQuad->v1;
        ownQuad->v3 = superNovaNebulaTextureTops[theNebula->stepC] + superNovaNebulaSizes[theNebula->stepC];
        ownQuad->v2 = ownQuad->v3;
        ownQuad->x2 = ownQuad->x0;
        ownQuad->x3 = ownQuad->x0 + superNovaNebulaSizes[theNebula->stepC];
        ownQuad->x1 = ownQuad->x3;
        ownQuad->y1 = ownQuad->y0;
        ownQuad->y3 = ownQuad->y0 + superNovaNebulaSizes[theNebula->stepC];
        ownQuad->y2 = ownQuad->y3;
        SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(0, superNovaDrawings));
        SetPrimitiveCornerDepths(depthAUsed, inverse0Now, oneDepth1, inverse1, depth2Used, inverseC, *(int *)&lastDepth, *(int *)&lastInverseWKept);
        DrawPsxPrimitive((PsxPacket *)ownQuad);
    }
    if (battlePaused) {
    } else {
        theNebula->frame++;
        if (!superNovaSpaceShown) {
            theNebula->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Chooses the places and pictures of 200 stars.
 * HOW: Each star lies 10000 to 29999 away in a chance direction. Its picture is one of five, in
 *      one of three palettes.
 * Entry: nothing.
 * Exit: superNovaStarPlaces and superNovaStarPictures are filled. */
/* @implements 0x00441BEE ff7 PlaceSuperNovaStars */
void PlaceSuperNovaStars(void)
{
    s16 theTurn[2];
    s16 angleZ;
    s16 ahead[2];
    s16 aheadZ;
    int thisTurnMatrix[8];
    s16 theStar;
    int unused;

    for (theStar = 0; theStar < 200; theStar++) {
        ahead[0] = 0;
        ahead[1] = 0;
        aheadZ = rand() % 0x4e20 + 0x2710;
        theTurn[0] = rand() % 0x1000;
        theTurn[1] = rand() % 0x1000;
        angleZ = 0;
        PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)thisTurnMatrix);
        PsxApplyMatrixSV((PsxMatrix *)thisTurnMatrix, (EffectScratchVector *)ahead, (PointWork *)((int)superNovaStarPlaces + theStar * 8));
        superNovaStarPictures[theStar] = rand() % 5 + rand() % 3 * 16;
    }
}

/* WHAT IT DOES: Draws the stars of space.
 * HOW: Draws the 200 stars four times, each time a quarter of a circle further about y, so
 *      there are 800. Each is a square of 16 dots on the screen. They follow only the turn of
 *      the camera, so they never come nearer. The task ends when space is no longer shown.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00441CD3 ff7 DrawSuperNovaStars */
void DrawSuperNovaStars(void)
{
    s16 ownTurn[2];
    s16 myTurnZ;
    int myClipFlag[3];
    int turnMatrix[4];
    int shiftXY[2];
    int matrixDepthNow[2];
    int unusedWord;
    int oneScreenDepth;
    s16 firstPalette;
    PsxTexturedQuad *ownQuad;
    int notUsed[2];
    float lastDepth;
    float lastInverseWKept;
    s16 theStarIndex;
    int theUnused[2];
    int oneDepth1;
    int inverse1;
    s16 quarterHere;
    int unusedStore[2];
    int depth2Used;
    int inverseC;
    int spare[2];
    int depthAUsed;
    int inverse0Now;
    int depthWorkNow;
    s16 pictureLeft;
    EffectTask *taskUsed;
    int unused[8];
    s16 pageNumber;
    int unusedNow;

    taskUsed = &effectTasks[currentEffectTask];
    pageNumber = 59;
    firstPalette = 0x7848;
    for (quarterHere = 0; quarterHere < 4; quarterHere++) {
        ownTurn[0] = 0;
        ownTurn[1] = quarterHere * 0x400;
        myTurnZ = 0;
        PsxRotMatrix((EffectScratchVector *)ownTurn, (PsxTurnMatrix *)turnMatrix);
        PsxMulMatrix0((PsxMatrix *)battleCameraMatrix, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
        *(int *)((char *)matrixDepthNow + 2) = 0;
        *(int *)((char *)shiftXY + 6) = *(int *)((char *)matrixDepthNow + 2);
        *(int *)((char *)shiftXY + 2) = *(int *)((char *)shiftXY + 6);
        PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
        UpdateGteMatrices();
        for (theStarIndex = 0; theStarIndex < 200; theStarIndex++) {
            ownQuad = (PsxTexturedQuad *)GetPrimitiveBuffer();
            oneScreenDepth = PsxRotTransPersKeepDepth((EffectScratchVector *)((int)superNovaStarPlaces + theStarIndex * 8), (ScratchCorners *)((int)ownQuad + 8), (EffectScratchWork *)&depthWorkNow, myClipFlag);
            lastDepth = PsxGetLastDepth();
            oneDepth1 = *(int *)&lastDepth;
            depth2Used = oneDepth1;
            depthAUsed = depth2Used;
            lastInverseWKept = PsxGetLastInverseW();
            inverse1 = *(int *)&lastInverseWKept;
            inverseC = inverse1;
            inverse0Now = inverseC;
            if (oneScreenDepth > 0 && !(myClipFlag[0] & 0x60000)) {
                ownQuad->colour = 0x2e808080;
                ownQuad->tag = 0x9000000;
                ownQuad->palette = firstPalette + (superNovaStarPictures[theStarIndex] & 0xf0) * 4;
                ownQuad->texturePage = pageNumber;
                pictureLeft = (superNovaStarPictures[theStarIndex] & 0xf) * 16;
                ownQuad->u2 = pictureLeft;
                ownQuad->u0 = pictureLeft;
                ownQuad->u3 = pictureLeft + 16;
                ownQuad->u1 = ownQuad->u3;
                ownQuad->v1 = 0;
                ownQuad->v0 = 0;
                ownQuad->v3 = 16;
                ownQuad->v2 = 16;
                ownQuad->x2 = ownQuad->x0 - 8;
                ownQuad->x0 = ownQuad->x2;
                ownQuad->x3 = ownQuad->x0 + 16;
                ownQuad->x1 = ownQuad->x3;
                ownQuad->y1 = ownQuad->y0 - 8;
                ownQuad->y0 = ownQuad->y1;
                ownQuad->y3 = ownQuad->y0 + 16;
                ownQuad->y2 = ownQuad->y3;
                SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(0, superNovaDrawings));
                SetPrimitiveCornerDepths(depthAUsed, inverse0Now, oneDepth1, inverse1, depth2Used, inverseC, *(int *)&lastDepth, *(int *)&lastInverseWKept);
                DrawPsxPrimitive((PsxPacket *)ownQuad);
            }
        }
    }
    if (battlePaused) {
    } else {
        taskUsed->frame++;
        if (!superNovaSpaceShown) {
            taskUsed->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the sky of space that surrounds everything.
 * HOW: A large model that follows only the turn of the camera, drawn behind the rest. The task
 *      ends when space is no longer shown.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0044200C ff7 DrawSuperNovaSky */
void DrawSuperNovaSky(void)
{
    int modelMatrix[4];
    int matrixShift[2];
    int shiftZ[2];
    s16 *oneTask;

    oneTask = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    superNovaSkyModel = GetDrawingOfSet(45, superNovaDrawings);
    PsxRotMatrixYXZ((EffectScratchVector *)superNovaSkyTurn, (PsxMatrix *)modelMatrix);
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)superNovaSkyScale);
    PsxMulMatrix0((PsxMatrix *)battleCameraMatrix, (PsxMatrix *)modelMatrix, (PsxTurnMatrix *)modelMatrix);
    *(int *)((char *)matrixShift + 6) = 0;
    *(int *)((char *)matrixShift + 2) = *(int *)((char *)matrixShift + 6);
    *(int *)((char *)shiftZ + 2) = 0x7d0;
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&superNovaSkyModel, battleOrderingTable + 0x4070, 1, battlePacketPointer);
    if (battlePaused) {
    } else if (!superNovaSpaceShown) {
        *oneTask = 0xffff;
    }
}

/* WHAT IT DOES: Lets the stage fall apart into triangles that drop away from under the fight.
 * HOW: Takes the place of the stage part that uses the fourth matrix and draws it from the
 *      stage file of its own. For 40 frames two triangles come loose each frame, each pair
 *      faster than the one before. The task ends on frame 60. Stands still while the battle is
 *      paused, except for its turn.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004420E9 ff7 DropSuperNovaStage */
void DropSuperNovaStage(void)
{
    int notUsed;
    EffectTask *effect;
    int unused[8];

    effect = &effectTasks[currentEffectTask];
    stageNode3TurnZ += 4;
    stagePart3Height = 0xf63c;
    PsxRotMatrixYXZ((EffectScratchVector *)stagePart3Turn, (PsxMatrix *)stagePart3Matrix);
    JoinSuperNovaStageMatrix((PsxMatrixNode *)stagePart3Matrix);
    DrawSuperNovaStageModel(8, battleOrderingTable + 0x4070, 0, 0, (PsxMatrix *)stagePart3Matrix);
    if (battlePaused) {
    } else {
        if (effect->frame < 40) {
            superNovaPieceSpeeds[superNovaTriangleOrder[effect->frame * 2]].z = -(effect->frame + 1) * 30;
            superNovaPieceAges[superNovaTriangleOrder[effect->frame * 2]] = 1;
            superNovaPieceSpeeds[superNovaTriangleOrder[effect->frame * 2 + 1]].z = -(effect->frame + 1) * 30;
            superNovaPieceAges[superNovaTriangleOrder[effect->frame * 2 + 1]] = 1;
        }
        MoveSuperNovaStagePieces();
        effect->frame++;
        if (effect->frame == 60) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves the triangles of the stage that have come loose.
 * HOW: Only along z of the stage's model, at an even speed; makes each one frame older.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00442243 ff7 MoveSuperNovaStagePieces */
void MoveSuperNovaStagePieces(void)
{
    s16 index;

    for (index = 0; index < superNovaTriangleCount; index++) {
        if (superNovaPieceAges[index] > 0) {
            superNovaPieceOffsets[index].z += superNovaPieceSpeeds[index].z;
            superNovaPieceAges[index]++;
        }
    }
}

/* WHAT IT DOES: Joins the matrix of the stage part with the matrix it hangs on and makes it the
 *      present one.
 * HOW: Does the work in the small memory that camera and matrix routines share.
 * Entry: the matrix, with the one it hangs on and its own place behind it.
 * Exit: the matrix is joined and loaded for the next points. */
/* @implements 0x004422D1 ff7 JoinSuperNovaStageMatrix */
void JoinSuperNovaStageMatrix(PsxMatrixNode *node)
{
    int flag;
    int *work;

    work = battleWorkArea;
    *work = node->parent;
    *(Block30 *)((char *)work + 4) = *(Block30 *)*work;
    PsxMulMatrix2((PsxMatrix *)((int)work + 4), node);
    PsxSetRotMatrix((PsxTurnMatrix *)((int)work + 4));
    PsxSetTransMatrix((PsxMatrixNode *)((int)work + 4));
    PsxRotTrans((EffectScratchVector *)((int)node + 38), (EffectScratchWork *)((int)node + 18), &flag);
    PsxSetRotMatrix((PsxTurnMatrix *)node);
    PsxSetTransMatrix(node);
}

/* WHAT IT DOES: Draws one model of the stage while it falls apart.
 * HOW: Finds the model by its number in the stage file; the highest bit of its entry says that
 *      it is drawn see-through. The order the triangles come loose in is worked out from model
 *      6 of the file, while model 8 is drawn.
 * Entry: the number of the model, the depth table, the shift for it, more flags, and the matrix
 *        of the stage part.
 * Exit: the pointer to the next packet is moved on. */
/* @implements 0x00442369 ff7 DrawSuperNovaStageModel */
void DrawSuperNovaStageModel(int modelNumber, int orderingTable, int depthShift, int moreFlags, PsxMatrix *stageMatrix)
{
    BossModelRequest *request;
    int unused[8];
    int theBlendFlag;
    int *model;

    request = actorDrawWork;
    if (*(int *)((char *)superNovaStageFile + modelNumber * 4 + 4) & ~0x7fffffff) {
        theBlendFlag = 8;
    } else {
        theBlendFlag = 0;
    }
    model = (int *)((int)superNovaStageFile + (*(int *)((char *)superNovaStageFile + modelNumber * 4 + 4) & 0x7fffffff));
    request->model = model;
    request->flags = theBlendFlag | 0x180 | moreFlags;
    request->palette = 0;
    request->textureScroll = 0;
    request->fade = stageFadeLevel;
    request->texturePage = 32;
    SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(54, superNovaDrawings));
    SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(55, superNovaDrawings));
    battlePacketPointer = DrawSuperNovaStagePieces(request, orderingTable, depthShift, (int)battlePacketPointer, superNovaPieceOffsets, superNovaPieceAges, stageMatrix);
}

/* WHAT IT DOES: Draws the triangles of the stage while it falls apart.
 * HOW: Each triangle turns about its own middle by its age, shrinks by 200 of 4096 each frame
 *      and is moved by its offset; after 20 frames it is gone. Triangles outside the view are
 *      left out. One that has come loose is drawn from both sides. The colour is the one of the
 *      triangle, or one for all when bit 0x80 of the flags is not set.
 * Entry: the request with the model; the depth table, the shift for it and the next packet,
 *        which are not used; the offsets and ages of the triangles; the matrix of the stage
 *        part.
 * Exit: the memory of the drawing packet. */
/* @implements 0x0044246C ff7 DrawSuperNovaStagePieces */
PsxTexturedPacket *DrawSuperNovaStagePieces(BossModelRequest *request, int orderingTable, int depthShift, int nextPacket, SuperNovaPieceOffset *offset, s16 *ages, PsxMatrix *stageMatrix)
{
    int averageDepthHere[2];
    PsxTurnMatrix *curJoinedMatrix;
    int unusedHeld;
    PsxTexturedPacket *packet;
    PsxTurnMatrix *turnMatrix;
    int index;
    ScratchCorners *theCorners;
    SuperNovaStageTriangle *triangle;
    int notUsed[2];
    int curClipFlag;
    int facing[2];
    s16 brightness;
    int spare;
    int count;
    PsxShortVector *cornerCHeld;
    int vertices;
    s16 thePageBits;
    PsxShortVector *cornerB;
    int unusedNow;
    PsxShortVector *cornerA;
    ScaleWork *pieceScale;

    theCorners = GetScratchpad(0);
    turnMatrix = (PsxTurnMatrix *)((int)theCorners + 40);
    curJoinedMatrix = (PsxTurnMatrix *)((int)turnMatrix + 30);
    pieceScale = (ScaleWork *)((int)curJoinedMatrix + 30);
    vertices = (int)request->model + 4;
    triangle = (SuperNovaStageTriangle *)(vertices + *request->model);
    packet = (PsxTexturedPacket *)GetPrimitiveBuffer();
    count = triangle->corner0;
    *(int *)&triangle += 2;
    thePageBits = triangle->corner0 & 0x19f | request->texturePage;
    *(int *)&triangle += 2;
    for (index = 0; index < count; index++) {
        cornerA = (PsxShortVector *)(vertices + triangle->corner0);
        cornerB = (PsxShortVector *)(vertices + triangle->corner1);
        cornerCHeld = (PsxShortVector *)(vertices + triangle->corner2);
        if (ages[index] < 20) {
            theCorners->corner0X = ages[index] * 256;
            theCorners->corner0Y = ages[index] * 128;
            theCorners->corner0Z = 0;
            PsxRotMatrix((EffectScratchVector *)theCorners, turnMatrix);
            pieceScale->scaleZ = 0x1000 - ages[index] * 200;
            pieceScale->scaleY = pieceScale->scaleZ;
            pieceScale->scaleX = pieceScale->scaleY;
            PsxScaleMatrix((PsxMatrix *)turnMatrix, pieceScale);
            theCorners->centerX = (cornerA->x + cornerB->x + cornerCHeld->x) / 3;
            theCorners->centerY = (cornerA->y + cornerB->y + cornerCHeld->y) / 3;
            theCorners->centerZ = (cornerA->z + cornerB->z + cornerCHeld->z) / 3;
            theCorners->corner0X = cornerA->x - theCorners->centerX;
            theCorners->corner0Y = cornerA->y - theCorners->centerY;
            theCorners->corner0Z = cornerA->z - theCorners->centerZ;
            theCorners->corner1X = cornerB->x - theCorners->centerX;
            theCorners->corner1Y = cornerB->y - theCorners->centerY;
            theCorners->corner1Z = cornerB->z - theCorners->centerZ;
            theCorners->corner2X = cornerCHeld->x - theCorners->centerX;
            theCorners->corner2Y = cornerCHeld->y - theCorners->centerY;
            theCorners->corner2Z = cornerCHeld->z - theCorners->centerZ;
            turnMatrix->transX = theCorners->centerX + offset->x;
            turnMatrix->transY = theCorners->centerY + offset->y;
            turnMatrix->transZ = theCorners->centerZ + offset->z;
            PsxCompMatrix(stageMatrix, (char *)turnMatrix, (PsxMatrixNode *)curJoinedMatrix);
            PsxSetRotMatrix(curJoinedMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)curJoinedMatrix);
            UpdateGteMatrices();
            GteLoadVertices(theCorners, (TracedPoint *)((int)theCorners + 8), (TracedPoint *)((int)theCorners + 16));
            GteTransformTriangle();
            GteStoreFlag(&curClipFlag);
            if (!(curClipFlag & 0x60000)) {
                GteStoreFacing(facing);
                if (facing[0] > 0 || ages[index] > 0) {
                    packet->tag = 0x7000000;
                    GteStoreAverageDepth(averageDepthHere);
                    packet->uv0 = triangle->uv0;
                    packet->uv1 = triangle->uv1;
                    packet->uv2 = triangle->uv2;
                    packet->texturePage = thePageBits;
                    if (request->flags & 0x80) {
                        brightness = triangle->brightness & 0xff;
                        packet->colour = brightness << 16 | 0x24000000 | brightness * 256 | brightness;
                    } else {
                        brightness = request->fade;
                        packet->colour = brightness << 16 | 0x24000000 | brightness * 256 | brightness;
                    }
                    DrawPsxPrimitive((PsxPacket *)packet);
                }
            }
        }
        offset++;
        triangle++;
    }
    return packet;
}

/* WHAT IT DOES: Loads the stage file Super Nova takes apart.
 * HOW: Reads STAGE57.DAT from the battle data folder into new memory; the folder that was the
 *      current one is set again.
 * Entry: nothing.
 * Exit: the file in memory, or 0. */
/* @implements 0x004428C2 ff7 LoadSuperNovaStage */
MemoryBlock *LoadSuperNovaStage(void)
{
    int fileSize;
    MemoryBlock *stageFile;
    int folderRoom[51];

    stageFile = 0;
    EnterBattleDataDir(folderRoom);
    stageFile = LoadWholeFile(&fileSize, "STAGE57.DAT");
    LeaveBattleDataDir(folderRoom);
    return stageFile;
}
