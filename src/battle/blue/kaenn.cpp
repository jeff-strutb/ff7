#include "game.h"

/* WHAT IT DOES: Loads the drawings of an attack that throws four flames, unless they are loaded
 *      already.
 * HOW: Does nothing while the battle has no resources. Fills in a request with the folder
 *      BLUE/KAENN and asks for 2 drawings; fourFlamesDrawings remembers the set.
 * Entry: nothing.
 * Exit: nothing; fourFlamesDrawings holds the set. */
/* @implements 0x004D3E80 ff7 LoadFourFlamesDrawings */
void LoadFourFlamesDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int pool;
    int requestWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !fourFlamesDrawings) {
        fileCount = 2;
        theFileList = fourFlamesFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("BLUE/KAENN", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&fourFlamesDrawings, (void *)pool);
    }
}

/* WHAT IT DOES: Starts the effect of an attack that throws flames from four places of the
 *      attacker's body.
 * HOW: Loads the drawings first, then starts the task. Its drawings are those of the enemy
 *      skill Flame Thrower. Which attack uses it is not known.
 * Entry: the mask of the targets and the attacker.
 * Exit: nothing. */
/* @implements 0x004D3F10 ff7 StartFourFlamesEffect */
void StartFourFlamesEffect(int targets, int attacker)
{
    LoadFourFlamesDrawings();
    BeginFourFlames(targets, attacker);
}

/* WHAT IT DOES: Notes the targets and the attacker of the four flames and starts the running
 *      task.
 * HOW: Only stores the two values and starts the task.
 * Entry: the mask of the targets and the attacker.
 * Exit: nothing. */
/* @implements 0x004D3F2A ff7 BeginFourFlames */
void BeginFourFlames(int targets, int attacker)
{
    fourFlamesTargets = targets;
    fourFlamesAttacker = attacker;
    StartEffectTask((int)RunFourFlames);
}

/* WHAT IT DOES: Runs the four flames: sends bits of flame out of four nozzles, plays the sounds
 *      and shows the hits.
 * HOW: The nozzles hang on bone 2 of the attacker. For 58 frames each nozzle sends two bits a
 *      frame; their way leads forward and fans out by the place of the nozzle. The hits are
 *      shown at frame 50. Frame 78 plays sound 0 and ends the task. The pointer to the work
 *      memory is fetched once, with a bit that remembers it.
 * Entry: the running task.
 * Exit: nothing. */
/* @implements 0x004D3F4D ff7 RunFourFlames */
void RunFourFlames(void)
{
    int matrix[8];
    int nozzle;
    EffectTask *theTask;

    theTask = &effectTasks[currentEffectTask];
    if (!(fourFlamesRunReady & 1)) {
        fourFlamesRunReady |= 1;
        fourFlamesRunWork = GetScratchpad(0);
    }
    if (battlePaused) {
    } else {
        if (!theTask->frame) {
            ClearFourFlames();
            StartEffectTask((int)UpdateFourFlames);
        }
        if (!theTask->frame) {
            PlayEffectSound(32, 64, 136);
        }
        if (theTask->frame >= 0 && theTask->frame < 58) {
            GetActorBoneMatrix(fourFlamesAttacker, 2, (PsxTurnMatrix *)matrix);
            MakeMatrixRelative((PsxTurnMatrix *)battleCameraMatrix, (PsxTurnMatrix *)matrix, (PsxTurnMatrix *)((int)fourFlamesRunWork + 32));
            PsxSetRotMatrix((PsxTurnMatrix *)((int)fourFlamesRunWork + 32));
            PsxSetTransMatrix((PsxMatrixNode *)((int)fourFlamesRunWork + 32));
            for (nozzle = 0; nozzle < 4; nozzle++) {
                PsxRotTrans((EffectScratchVector *)((int)&fourFlamesNozzles[0].x + nozzle * 8), (EffectScratchWork *)((int)fourFlamesRunWork + 16), (int *)((int)fourFlamesRunWork + 64));
                fourFlamesRunWork->corner0X = fourFlamesRunWork->corner2X;
                fourFlamesRunWork->corner0Y = fourFlamesRunWork->corner2Z;
                fourFlamesRunWork->corner0Z = fourFlamesRunWork->corner3X;
                fourFlamesRunWork->corner1X = fourFlamesNozzles[nozzle].x * 8;
                fourFlamesRunWork->corner1Y = fourFlamesNozzles[nozzle].y * 8;
                fourFlamesRunWork->corner1Z = 0x960;
                PsxApplyRotMatrix((EffectScratchVector *)((int)fourFlamesRunWork + 8), (EffectScratchWork *)((int)fourFlamesRunWork + 16));
                fourFlamesRunWork->corner1X = fourFlamesRunWork->corner2X;
                fourFlamesRunWork->corner1Y = fourFlamesRunWork->corner2Z;
                fourFlamesRunWork->corner1Z = fourFlamesRunWork->corner3X;
                EmitFourFlames(fourFlamesRunWork, (PsxShortVector *)((int)fourFlamesRunWork + 8), theTask->frame, 2);
            }
        }
        if (theTask->frame == 50) {
            for (nozzle = 0; nozzle < 10; nozzle++) {
                if (fourFlamesTargets & 1 << nozzle) {
                    ShowTargetHit(nozzle);
                }
            }
        }
        if (theTask->frame == 78) {
            PlayEffectSound(32, 64, 0);
            theTask->state = 0xffff;
        }
        theTask->frame++;
    }
}

/* WHAT IT DOES: Moves and draws all bits of flame of the four flames.
 * HOW: Goes through the 200 places. The task ends when no bit is left and no more than two
 *      effect tasks run.
 * Entry: the running task.
 * Exit: nothing. */
/* @implements 0x004D4201 ff7 UpdateFourFlames */
void UpdateFourFlames(void)
{
    int bit;
    s16 *taskState;
    int liveBits;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    liveBits = 0;
    for (bit = 0; bit < 200; bit++) {
        if (fourFlamesBits[bit].state != -1) {
            DrawFourFlamesBit(&fourFlamesBits[bit]);
            liveBits++;
        }
    }
    if (!liveBits && effectTaskCount <= 2) {
        *taskState = 0xffff;
    }
}

/* WHAT IT DOES: Draws one bit of flame of the four flames and moves it.
 * HOW: The bit swings out along its way by the sine of its age and gets a height that grows on
 *      its own. A bit below the ground is put at a random height just above it. The ten frames
 *      of the picture are spread over its life. A quarter of the height is worked out for a bit
 *      that sinks, but not used. The bit is free again at the end of its life.
 * Entry: the bit.
 * Exit: nothing; the packets are added behind fourFlamesPacket. */
/* @implements 0x004D428B ff7 DrawFourFlamesBit */
void DrawFourFlamesBit(FourFlamesBit *bit)
{
    int drift;
    int swing;

    if (!(fourFlamesDrawReady & 1)) {
        fourFlamesDrawReady |= 1;
        fourFlamesDrawWork = (EffectScratchVector *)GetScratchpad(0);
    }
    fourFlamesAnimation = GetSecondOfSet(0, fourFlamesDrawings);
    fourFlamesTexture = GetSpriteOfSet(0, fourFlamesDrawings);
    if (fourFlamesAnimation) {
        fourFlamesAnimation->cornerStore = (PictureCorner *)GetSpriteOfSet(0, fourFlamesDrawings);
        *(int *)((char *)fourFlamesAnimation + 36) = (int)GetSpriteOfSet(1, fourFlamesDrawings);
    }
    swing = PsxSin(bit->swingRate * bit->age / 20);
    drift = bit->drift < 0 ? bit->drift : bit->drift / 4;
    fourFlamesDrawWork->y = bit->startY + (bit->wayY * swing >> 12) + bit->drift;
    if (fourFlamesDrawWork->y > 0) {
        fourFlamesDrawWork->y = -rand() % 100;
    }
    fourFlamesDrawWork->x = bit->startX + (bit->wayX * swing >> 12);
    fourFlamesDrawWork->z = bit->startZ + (bit->wayZ * swing >> 12);
    fourFlamesFrame = bit->age * 10 / bit->life;
    PlaceScaledBillboard(fourFlamesDrawWork, 0x1800, -384);
    fourFlamesPacket = DrawEffectSpriteFrame((SpriteFrameRequest *)&fourFlamesAnimation, battleOrderingTable + 112, 12, fourFlamesPacket);
    if (!battlePaused) {
        bit->age++;
        if (bit->age >= bit->life) {
            bit->state = 0xffff;
        } else {
            bit->drift += bit->driftSpeed;
            bit->driftSpeed += bit->driftChange;
        }
    }
}

/* WHAT IT DOES: Marks all 200 bits of the four flames as free.
 * HOW: Writes -1 as the state of each.
 * Entry: nothing.
 * Exit: nothing; fourFlamesBits is cleared. */
/* @implements 0x004D44C7 ff7 ClearFourFlames */
void ClearFourFlames(void)
{
    int i;

    for (i = 0; i < 200; i++) {
        fourFlamesBits[i].state = 0xffff;
    }
}

/* WHAT IT DOES: Starts some bits of flame at one nozzle.
 * HOW: Each bit gets a life of 10 to 24 frames, a place within 50 of the nozzle, and a length
 *      of way that swings with the frame and has a random part. Two tests of a constant always
 *      take the random value. A bit is written without asking whether a free one was found.
 * Entry: the place of the nozzle, its direction, the frame number, the number of bits.
 * Exit: nothing; the bits are started. */
/* @implements 0x004D44FB ff7 EmitFourFlames */
void EmitFourFlames(ScratchCorners *nozzle, PsxShortVector *direction, int frame, int bitCount)
{
    int theRate;
    int slowing;
    FourFlamesBit *ownBit;
    int i;
    int length;

    for (i = 0; i < bitCount; i++) {
        ownBit = TakeFourFlamesBit();
        ownBit->life = rand() % 15 + 10;
        ownBit->startX = nozzle->corner0X + rand() % 100 + (-50);
        ownBit->startY = nozzle->corner0Y + rand() % 100 + (-50);
        ownBit->startZ = nozzle->corner0Z + rand() % 100 + (-50);
        length = (PsxSin((frame << 12) / 6) * 0x400 >> 12) + rand() % 0x400 + 0xe00;
        ownBit->wayX = direction->x * length >> 12;
        ownBit->wayY = direction->y * length >> 12;
        ownBit->wayZ = direction->z * length >> 12;
        ownBit->drift = 0;
        ownBit->driftSpeed = 75;
        if (0) {
            slowing = 10;
        } else {
            slowing = rand() % 5 + 5;
        }
        ownBit->driftChange = -slowing;
        if (0) {
            theRate = 0x480;
        } else {
            theRate = rand() % 128 + 0x400;
        }
        ownBit->swingRate = theRate;
    }
}

/* WHAT IT DOES: Finds a free bit of the four flames.
 * HOW: Takes the first with the state -1 and clears its state and its age.
 * Entry: nothing.
 * Exit: the bit, or 0 when all are in use. */
/* @implements 0x004D4692 ff7 TakeFourFlamesBit */
FourFlamesBit *TakeFourFlamesBit(void)
{
    int i;

    for (i = 0; i < 200; i++) {
        if (fourFlamesBits[i].state == -1) {
            fourFlamesBits[i].state = 0;
            fourFlamesBits[i].age = 0;
            return &fourFlamesBits[i];
        }
    }
    return 0;
}
