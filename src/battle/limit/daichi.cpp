#include "game.h"

/* WHAT IT DOES: Loads the drawings of this limit break: 2 models and sprites from the folder
 *      LIMIT/DAICHI.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x0045AD60 ff7 LoadBreathOfEarthDrawings */
void LoadBreathOfEarthDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !breathOfEarthDrawings) {
        fileCount = 2;
        files = breathOfEarthFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("LIMIT/DAICHI", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&breathOfEarthDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the pictures and the sound of Aerith's limit break Breath of the Earth.
 * HOW: Loads the drawings when needed, gives back all trails and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x0045ADF0 ff7 PlayBreathOfEarth */
int PlayBreathOfEarth(int targetMask, int actor)
{
    LoadBreathOfEarthDrawings();
    breathOfEarthTrailCount = 0;
    StartBreathOfEarth(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts Breath of the Earth for every target and plays its sound.
 * HOW: Goes through the targets without a pause; the sound comes from the side of their middle.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0045AE16 ff7 StartBreathOfEarth */
void StartBreathOfEarth(int targetMask, int actor)
{
    breathOfEarthPacketPointer = (PsxTexturedQuad *)GetPrimitiveBuffer();
    ForEachTarget(targetMask, actor, 0, (int)StartBreathOfEarthOnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targetMask), 475);
}

/* WHAT IT DOES: Starts the task that runs Breath of the Earth on one target.
 * HOW: The state of the task is the target; the place of the part effects are aimed at is kept
 *      8 bytes into the task.
 * Entry: the target.
 * Exit: nothing. */
/* @implements 0x0045AE58 ff7 StartBreathOfEarthOnTarget */
void StartBreathOfEarthOnTarget(int target)
{
    s16 *taskState;

    taskState = (s16 *)(StartEffectTask((int)RunBreathOfEarth) * 32 + (int)&effectTasks[0].state);
    *taskState = target;
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)taskState + 8));
}

/* WHAT IT DOES: Starts two lights that circle round one target, and tells the battle of the
 *      effect.
 * HOW: In frame 0 two lights start at opposite sides, 3000 units away, each with a trail of its
 *      own from the list. In frame 15 the battle is told and the task ends.
 * Entry: the task slot of the running effect (currentEffectTask); its state is the target.
 * Exit: nothing. */
/* @implements 0x0045AEA9 ff7 RunBreathOfEarth */
void RunBreathOfEarth(void)
{
    CircleEffectTask *newTask;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            breathOfEarthStartAngle = 0;
        }
        if (!task->frame) {
            newTask = (CircleEffectTask *)&effectTasks[StartEffectTask((int)DrawBreathOfEarthLight)];
            *(Block8 *)((char *)newTask + 8) = *(Block8 *)((char *)task + 8);
            newTask->trail = (BreathOfEarthTrail *)(breathOfEarthTrailCount * 172 + (int)breathOfEarthTrails);
            breathOfEarthTrailCount++;
            newTask->radius = 0xbb8;
            newTask->radiusStep = 0xffad;
            newTask->angle = breathOfEarthStartAngle;
        }
        if (!task->frame) {
            newTask = (CircleEffectTask *)&effectTasks[StartEffectTask((int)DrawBreathOfEarthLight)];
            *(Block8 *)((char *)newTask + 8) = *(Block8 *)((char *)task + 8);
            newTask->trail = (BreathOfEarthTrail *)(breathOfEarthTrailCount * 172 + (int)breathOfEarthTrails);
            breathOfEarthTrailCount++;
            newTask->radius = 0xf448;
            newTask->radiusStep = 83;
            newTask->angle = breathOfEarthStartAngle;
            breathOfEarthStartAngle ^= 0x800;
        }
        if (task->frame == 15) {
            ShowTargetHit(task->state);
        }
        if (task->frame == 15) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Moves a light round a circle, starts sparks at it, and draws its trail.
 * HOW: Two steps are done for each frame. In the first 30 steps the circle gets smaller, from
 *      3000 to about 500 units, and the trail gets longer, up to 20 points; in the next 60 the
 *      light rises 2000 units, and after 40 of them the trail gets shorter again. Then the slot
 *      is freed. The smaller the circle, the faster it turns. Each step puts the place into the
 *      ring of 21 of the trail. One spark starts for each frame, up to 300 units away. The
 *      trail is drawn from the ring, brighter with the steps and darker as it gets shorter.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0045B03F ff7 DrawBreathOfEarthLight */
void DrawBreathOfEarthLight(void)
{
    EffectTask *newTask;
    int theProgress;
    int height;
    int index;
    CircleEffectTask *task;
    int brightness;
    int steps;

    task = (CircleEffectTask *)&effectTasks[currentEffectTask];
    if (!(breathOfEarthLightPlaceReady & 1)) {
        breathOfEarthLightPlaceReady |= 1;
        breathOfEarthLightPlace = GetScratchpad(0);
    }
    if (!task->frame) {
        task->trail->pointX = task->radius * PsxCos(task->angle) >> 12;
        task->trail->pointY = 0;
        task->trail->pointZ = -task->radius * PsxSin(task->angle) >> 12;
        task->trail->length = 0;
        task->trail->nextPoint = 1;
    }
    if (!battlePaused) {
        for (index = 0; index < 2; index++) {
            task->angle += 0x1f400 / task->radius;
            steps = task->frame;
            if (steps < 30) {
                theProgress = (steps << 12) / 30;
                task->radius += task->radiusStep;
                height = 0 * steps >> 12;
                if (task->trail->length < 20) {
                    task->trail->length++;
                }
                brightness = theProgress;
            } else {
                steps -= 30;
                if (steps < 60) {
                    theProgress = (steps << 12) / 60;
                    height = theProgress * -0x7d0 >> 12;
                    if (steps > 40 && task->trail->length > 0) {
                        task->trail->length--;
                    }
                    brightness = (task->trail->length << 12) / 20;
                } else {
                    task->state = 0xffff;
                    return;
                }
            }
            breathOfEarthLightPlace->corner0X = task->centreX + (task->radius * PsxCos(task->angle) >> 12);
            *(s16 *)((char *)task->trail + 4 + task->trail->nextPoint * 8) = breathOfEarthLightPlace->corner0X;
            breathOfEarthLightPlace->corner0Y = height;
            *(s16 *)((char *)task->trail + 6 + task->trail->nextPoint * 8) = height;
            breathOfEarthLightPlace->corner0Z = task->centerZ - (task->radius * PsxSin(task->angle) >> 12);
            *(s16 *)((char *)task->trail + 8 + task->trail->nextPoint * 8) = breathOfEarthLightPlace->corner0Z;
            task->trail->nextPoint = (task->trail->nextPoint + 1) % 21;
            task->frame++;
        }
        for (index = 0; index < 1; index++) {
            newTask = &effectTasks[StartEffectTask((int)DrawBreathOfEarthSpark)];
            newTask->z = breathOfEarthLightPlace->corner0X + rand() % 600 + (-300);
            newTask->valueA = breathOfEarthLightPlace->corner0Y + rand() % 600 + (-300);
            newTask->stepX = breathOfEarthLightPlace->corner0Z + rand() % 600 + (-300);
        }
    }
    DrawBreathOfEarthTrail(task->trail, brightness);
}

/* WHAT IT DOES: Draws one spark that a circling light leaves behind.
 * HOW: Plays the sprite frame by frame, facing the camera, and ends the task after its last
 *      frame.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0045B3F7 ff7 DrawBreathOfEarthSpark */
void DrawBreathOfEarthSpark(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    breathOfEarthSparkAnimation = GetSecondOfSet(0, breathOfEarthDrawings);
    breathOfEarthSparkTexture = GetSpriteOfSet(0, breathOfEarthDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 8), 0x1000, 0);
    breathOfEarthSparkFrame = task->frame;
    breathOfEarthPacketPointer = (PsxTexturedQuad *)DrawEffectSpriteFrame((SpriteFrameRequest *)&breathOfEarthSparkAnimation, battleOrderingTable + 112, 12, (PsxTexturedPacket *)breathOfEarthPacketPointer);
    if (!battlePaused && breathOfEarthSparkAnimation) {
        task->frame++;
        if (task->frame >= breathOfEarthSparkAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the trail of a circling light as a ribbon 200 units high.
 * HOW: Goes from the oldest point of the ring to the newest and draws a textured face between
 *      each two. The first and the last face have pictures of their own that round off the
 *      ends. A face is left out when its projection fails.
 * Entry: the trail and its brightness (0x1000 is full).
 * Exit: nothing. */
/* @implements 0x0045B4C8 ff7 DrawBreathOfEarthTrail */
void DrawBreathOfEarthTrail(BreathOfEarthTrail *trail, int brightness)
{
    DrawingList *texture;
    PsxQuadShorts *packet;
    int point;
    int index;
    int newer;

    if (!(breathOfEarthRibbonReady & 1)) {
        breathOfEarthRibbonReady |= 1;
        breathOfEarthRibbon = (QuadCorners *)GetScratchpad(0);
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    breathOfEarthRibbon->faceColour = brightness * 128 >> 12;
    breathOfEarthRibbon->faceColour = breathOfEarthRibbon->faceColour << 16 | 0x2e000000 | breathOfEarthRibbon->faceColour * 256 | breathOfEarthRibbon->faceColour;
    UpdateGteMatrices();
    packet = (PsxQuadShorts *)GetPrimitiveBuffer();
    point = (trail->nextPoint + 21 - trail->length - 1) % 21;
    for (index = 0; index < trail->length; index++) {
        newer = (point + 1) % 21;
        breathOfEarthRibbon->corner0X = *(s16 *)((char *)trail + point * 8 + 4);
        breathOfEarthRibbon->corner0Y = *(s16 *)((char *)trail + point * 8 + 6) - 100;
        breathOfEarthRibbon->corner0Z = *(s16 *)((char *)trail + point * 8 + 8);
        breathOfEarthRibbon->corner1X = *(s16 *)((char *)trail + point * 8 + 4);
        breathOfEarthRibbon->corner1Y = *(s16 *)((char *)trail + point * 8 + 6) + 100;
        breathOfEarthRibbon->corner1Z = *(s16 *)((char *)trail + point * 8 + 8);
        breathOfEarthRibbon->corner2X = *(s16 *)((char *)trail + newer * 8 + 4);
        breathOfEarthRibbon->corner2Y = *(s16 *)((char *)trail + newer * 8 + 6) - 100;
        breathOfEarthRibbon->corner2Z = *(s16 *)((char *)trail + newer * 8 + 8);
        breathOfEarthRibbon->corner3X = *(s16 *)((char *)trail + newer * 8 + 4);
        breathOfEarthRibbon->corner3Y = *(s16 *)((char *)trail + newer * 8 + 6) + 100;
        breathOfEarthRibbon->corner3Z = *(s16 *)((char *)trail + newer * 8 + 8);
        breathOfEarthRibbon->faceDepth = (int)PsxRotAverage4(breathOfEarthRibbon, (SmokeEffectTask *)((int)breathOfEarthRibbon + 8), (TrailEdge *)((int)breathOfEarthRibbon + 16), (SmokeEffectTask *)((int)breathOfEarthRibbon + 24), (int)breathOfEarthRibbon + 36, (int *)((int)breathOfEarthRibbon + 40));
        if (!(breathOfEarthRibbon->faceFlags & 0x60000)) {
            packet->tag = 0x9000000;
            packet->colour = breathOfEarthRibbon->faceColour;
            if (!index) {
                packet->uv0 = 0x3f40;
                packet->uv1 = 0x3f7f;
                packet->uv2 = 64;
                packet->uv3 = 127;
            } else if (index == trail->length - 1) {
                packet->uv0 = 64;
                packet->uv1 = 127;
                packet->uv2 = 0x3f40;
                packet->uv3 = 0x3f7f;
            } else {
                packet->uv0 = 0;
                packet->uv1 = 63;
                packet->uv2 = 0x3f00;
                packet->uv3 = 0x3f3f;
            }
            packet->palette = 0x7848;
            packet->texturePage = 45;
            texture = GetSpriteOfSet(1, breathOfEarthDrawings);
            if (texture) {
                SetPrimitiveSprite(11, 1, (int)texture);
            }
            DrawPsxPrimitive((PsxPacket *)packet);
        }
        point = newer;
    }
}
