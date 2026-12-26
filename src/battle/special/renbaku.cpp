#include "game.h"

/* WHAT IT DOES: Loads the pictures of the enemy attack that sets off a chain of explosions.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the two files of the folder special/renbaku with keep kind 0: the sprite and a
 *      second texture.
 * Entry: nothing.
 * Exit: the set of the chain of explosions is loaded. */
/* @implements 0x0052FD80 ff7 LoadChainExplosionEffect */
void LoadChainExplosionEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !chainExplosionSet) {
        myDrawingCount = 2;
        drawings = chainExplosionFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("special/renbaku", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&chainExplosionSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack that sets off a chain of explosions.
 * HOW: Loads the pictures and starts the tasks.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0052FE10 ff7 StartChainExplosionEffect */
void StartChainExplosionEffect(int targets, int attacker)
{
    LoadChainExplosionEffect();
    StartChainExplosionTasks(targets, attacker);
}

/* WHAT IT DOES: Starts the tasks of the chain of explosions.
 * HOW: Starts the task that gives the effects their packet buffer and the one that sets up the
 *      way, notes the targets and starts the list of explosions from the beginning.
 * Entry: the mask of the targets and the actor that attacks; the attacker is not used.
 * Exit: nothing. */
/* @implements 0x0052FE2A ff7 StartChainExplosionTasks */
void StartChainExplosionTasks(int targets, int attacker)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)SetUpChainExplosion);
    chainExplosionTargets = targets;
    chainExplosionNext = 0;
}

/* WHAT IT DOES: Works out the way the chain of explosions takes across the battle.
 * HOW: Ends its own task and starts the one that sets off the explosions. The way runs from the
 *      side of the camera through the middle of the targets on the ground, 3744 before and
 *      behind it, in 30 steps. A second direction across the way is kept for the swinging. The
 *      explosions spread 864 to each side.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052FE6C ff7 SetUpChainExplosion */
void SetUpChainExplosion(void)
{
    int notUsed[8];
    MovingEffectTask *runner;
    int unused[3];
    int wayLength;
    int startPlaceNow[1];
    int startZ;
    int unusedNow[3];
    int stepLengthHere;

    runner = (MovingEffectTask *)&effectTasks[currentEffectTask];
    runner->state = 0xffff;
    runner = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunChainExplosion)];
    GetTargetsCentre(chainExplosionTargets, (PointWork *)((int)runner + 4));
    runner->stepY = rand() % 60 + 200;
    runner->stepX = runner->stepY;
    runner->stepZ = 864;
    runner->valueB = runner->stepZ * 2;
    runner->valueC = 0x170a;
    wayLength = 0xea0;
    chainExplosionWayX = runner->x - cameraEyeX;
    chainExplosionWayY = 0;
    chainExplosionWayZ = runner->z - cameraEyeZ;
    PsxVectorNormal((EffectScratchWork *)&chainExplosionWayX, (EffectScratchWork *)&chainExplosionWayX);
    *(s16 *)startPlaceNow = runner->x - (wayLength * chainExplosionWayX >> 12);
    *(s16 *)((char *)startPlaceNow + 2) = runner->y;
    *(s16 *)&startZ = runner->z - (wayLength * chainExplosionWayZ >> 12);
    stepLengthHere = wayLength * 2 / 30;
    runner->valueD = stepLengthHere;
    chainExplosionSideX = -chainExplosionWayZ;
    chainExplosionSideY = 0;
    chainExplosionSideZ = chainExplosionWayX;
    chainExplosionStepX = stepLengthHere * chainExplosionWayX >> 12;
    chainExplosionStepY = 0;
    chainExplosionStepZ = stepLengthHere * chainExplosionWayZ >> 12;
    *(int *)&chainExplosionWayPlaceX = startPlaceNow[0];
    *(int *)&chainExplosionWayPlaceZ = startZ;
    *(Block8 *)((char *)runner + 4) = *(Block8 *)&chainExplosionWayPlaceX;
    *(Block8 *)&chainExplosionPointX = *(Block8 *)((char *)runner + 4);
}

/* WHAT IT DOES: Moves the point where the explosions go off and sets off four of them on every
 *      frame.
 * HOW: Frames 2 to 34 put four new explosions in the list at random places around the point,
 *      each with a random size of half to one and a half. Every fourth frame plays the sound of
 *      an explosion on the side where the point is. The point goes along the way and swings
 *      from side to side with a sine. Frame 37 shows the hits on all targets; ends on frame 43.
 *      Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00530041 ff7 RunChainExplosion */
void RunChainExplosion(void)
{
    int notUsed[8];
    MovingEffectTask *runner;
    ShownEffectTask *groupUsed;
    int swing;
    int place;
    int thisI;
    int unused[2];
    s16 unusedZero;

    if (battlePaused) {
    } else {
        runner = (MovingEffectTask *)&effectTasks[currentEffectTask];
        if (runner->frame > 1 && runner->frame < 35) {
            place = chainExplosionNext;
            groupUsed = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawChainExplosionGroup)];
            groupUsed->valueD = place;
            for (thisI = 0; thisI < 4; thisI++) {
                swing = rand() % 0x1000 + 0x800;
                chainExplosions[place].x = runner->x + rand() % runner->valueB - runner->stepZ;
                chainExplosions[place].y = runner->y + rand() % runner->valueB - runner->stepZ;
                chainExplosions[place].z = runner->z + rand() % runner->valueB - runner->stepZ;
                chainExplosions[place].size = runner->valueC * swing >> 12;
                place++;
                if (place >= 311) {
                    place = 0;
                }
            }
            chainExplosionNext = place;
            if (!(runner->frame & 3)) {
                PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)runner + 4)), 124);
            }
        }
        if (runner->frame == 37) {
            for (thisI = 0; thisI < 10; thisI++) {
                if (chainExplosionTargets & 1 << thisI) {
                    ShowTargetHit(thisI);
                }
            }
        }
        if (runner->frame >= 43) {
            unusedZero = 0;
            runner->state = 0xffff;
        }
        chainExplosionWayPlaceX += chainExplosionStepX;
        chainExplosionWayPlaceY = 0;
        chainExplosionWayPlaceZ += chainExplosionStepZ;
        thisI = PsxSin(runner->stepX);
        runner->stepX += runner->stepY;
        place = runner->valueD * 8;
        swing = place * thisI >> 12;
        runner->x = (swing * chainExplosionSideX >> 12) + chainExplosionWayPlaceX;
        runner->z = (swing * chainExplosionSideZ >> 12) + chainExplosionWayPlaceZ;
        *(Block8 *)&chainExplosionPointX = *(Block8 *)((char *)runner + 4);
        runner->frame++;
    }
}

/* WHAT IT DOES: Draws four explosions of the chain.
 * HOW: Puts both loaded textures into the cut table of the sprite first. Each explosion moves
 *      on every frame by a thirty-second of its distance towards the point that sets them off,
 *      and is drawn a little nearer to the camera the larger it is. Ends after eight frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00530317 ff7 DrawChainExplosionGroup */
void DrawChainExplosionGroup(void)
{
    ShownEffectTask *task;
    int wayX;
    int thisWayY;
    int toPointZ;
    int unused;
    int distance;
    int curPlace;
    int countWord;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    chainExplosionFrame = task->frame;
    curPlace = task->valueD;
    chainExplosionAnimation = GetSecondOfSet(0, chainExplosionSet);
    chainExplosionTexture = GetSpriteOfSet(0, chainExplosionSet);
    if (chainExplosionAnimation) {
        chainExplosionAnimation->cornerStore = (PictureCorner *)GetSpriteOfSet(0, chainExplosionSet);
        *(int *)((char *)chainExplosionAnimation + 36) = (int)GetSpriteOfSet(1, chainExplosionSet);
    }
    for (countWord = 0; countWord < 4; countWord++) {
        if (!battlePaused) {
            wayX = chainExplosionPointX - chainExplosions[curPlace].x;
            thisWayY = chainExplosionPointY - chainExplosions[curPlace].y;
            toPointZ = chainExplosionPointZ - chainExplosions[curPlace].z;
            distance = PsxVectorNormal((EffectScratchWork *)&wayX, (EffectScratchWork *)&wayX);
            distance = PsxSquareRoot0(distance) >> 5;
            chainExplosions[curPlace].x += distance * wayX >> 12;
            chainExplosions[curPlace].y += distance * thisWayY >> 12;
            chainExplosions[curPlace].z += distance * toPointZ >> 12;
        }
        PlaceScaledBillboard((EffectScratchVector *)((int)&chainExplosions[0].x + curPlace * 8), chainExplosions[curPlace].size, -(chainExplosions[curPlace].size >> 3));
        effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&chainExplosionAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
        curPlace++;
        if (curPlace >= 311) {
            curPlace = 0;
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
