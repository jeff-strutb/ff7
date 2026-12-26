#include "game.h"

/* WHAT IT DOES: Loads the star sprite for the spell Mini.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for one sprite from the folder magic/minimam with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the effect is loaded. */
/* @implements 0x00574F00 ff7 LoadMiniEffect */
void LoadMiniEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !miniSet) {
        myDrawingCount = 1;
        drawings = miniFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("magic/minimam", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&miniSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Mini.
 * HOW: Loads the set if needed and starts the effect.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x00574F90 ff7 StartMiniEffect */
void StartMiniEffect(int targets, int user)
{
    LoadMiniEffect();
    StartMiniOnTargets(targets, user);
}

/* WHAT IT DOES: Starts Mini on every target and plays its sound.
 * HOW: One task changes the packet buffer of the effects each frame. The targets start one
 *      frame apart. The ring of stars starts at its beginning.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x00574FAA ff7 StartMiniOnTargets */
void StartMiniOnTargets(int targets, int user)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    ForEachTarget(targets, user, 1, (int)StartMiniOnTarget);
    miniNextStar = 0;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 308);
}

/* WHAT IT DOES: Starts Mini on one actor.
 * HOW: The stars cover the body: up to 224 outside its radius, 1266 at most, and half the
 *      height of its middle above and more below. Their size goes with the radius.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x00575009 ff7 StartMiniOnTarget */
void StartMiniOnTarget(int target)
{
    MovingEffectTask *effect;
    int thisRadius;

    effect = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunMini)];
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)effect + 4));
    thisRadius = battleActorStates[target].bodyRadius + 224;
    if (thisRadius > 0x4f2) {
        thisRadius = 0x4f2;
    }
    effect->stepX = thisRadius;
    effect->stepY = effect->stepX * 2;
    effect->stepZ = -(effect->y >> 1);
    effect->valueB = effect->stepZ * 4;
    effect->valueC = (thisRadius << 12) / 540;
    effect->valueD = target;
}

/* WHAT IT DOES: Covers one actor with stars and shows the hit of the spell Mini.
 * HOW: From frame 2 to frame 27, three stars a frame at random places round the body with
 *      random sizes. On frame 28 the hit shows with a second sound. The task ends on frame 35.
 *      It halts while the battle is paused.
 * Entry: none; reads the running effect task: stepX is the reach, stepY twice that, stepZ and
 *        valueB the reach in height, valueC the size, valueD the actor.
 * Exit: nothing. */
/* @implements 0x005750D8 ff7 RunMini */
void RunMini(void)
{
    MovingEffectTask *effect;
    ShownEffectTask *part;
    int share;
    int slot;
    int ownI;
    int unused;

    if (battlePaused) {
    } else {
        effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
        if (effect->frame > 1 && effect->frame < 28) {
            slot = miniNextStar;
            part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawMiniStars)];
            part->valueD = slot;
            for (ownI = 0; ownI < 3; ownI++) {
                share = rand() % 0x1000 + 0x800;
                miniStars[slot].x = effect->x + rand() % effect->stepY - effect->stepX;
                miniStars[slot].y = effect->y - rand() % effect->valueB + effect->stepZ;
                miniStars[slot].z = effect->z + rand() % effect->stepY - effect->stepX;
                miniStars[slot].size = effect->valueC * share >> 12;
                slot++;
                if (slot >= 444) {
                    slot = 0;
                }
            }
            miniNextStar = slot;
        }
        if (effect->frame == 28) {
            ShowTargetHit(effect->valueD);
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)effect + 4)), 177);
        }
        if (effect->frame >= 35) {
            effect->state = 0xffff;
        }
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws three stars of the spell Mini that were started together.
 * HOW: A sprite of 8 frames that faces the camera, moved towards it by a quarter of its size.
 *      The places are read from the ring of stars.
 * Entry: none; reads the running effect task, whose valueD is the first star.
 * Exit: nothing. */
/* @implements 0x005752B1 ff7 DrawMiniStars */
void DrawMiniStars(void)
{
    ShownEffectTask *stars;
    int ownStar;
    int i;

    stars = (ShownEffectTask *)&effectTasks[currentEffectTask];
    miniStarFrame = stars->frame;
    ownStar = stars->valueD;
    miniStarAnimation = GetSecondOfSet(0, miniSet);
    miniStarTexture = GetSpriteOfSet(0, miniSet);
    for (i = 0; i < 3; i++) {
        PlaceScaledBillboard((EffectScratchVector *)((int)&miniStars[0].x + ownStar * 8), miniStars[ownStar].size, -(miniStars[ownStar].size >> 2));
        effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&miniStarAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
        ownStar++;
        if (ownStar >= 444) {
            ownStar = 0;
        }
    }
    if (stars->frame >= 7) {
        stars->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        stars->frame++;
    }
}
