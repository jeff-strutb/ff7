#include "game.h"

/* WHAT IT DOES: Empties the list of the effects on the road.
 * HOW: Marks all 100 places as not used and strings them together, each pointing to the next.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00652140 ff7 ResetHighwayEffects */
void ResetHighwayEffects(void)
{
    int i;

    for (i = 0; i < 100; i++) {
        highwayEffectLinks[i].placeNumber = 0xffff;
        highwayEffectLinks[i].isActive = 0;
    }
    firstFreeHighwayEffect = 0;
    for (i = 0; i < 100; i++) {
        nextHighwayEffectPlace[i] = i + 1;
    }
}

/* WHAT IT DOES: Puts a new effect on the road.
 * HOW: Copies the pattern of 220 bytes into a free place, marks it as used, and makes the
 *      object that shows it. The object hangs on the root, or on the object of another effect
 *      when its number is given. One place is always kept free.
 * Entry: the pattern; the number of the effect to hang it on, 0 for none.
 * Exit: returns the number of the place, or -1 when all are taken. */
/* @implements 0x006521BA ff7 AddHighwayEffect */
s16 AddHighwayEffect(HighwayEffectPattern *pattern, s16 parentPlace)
{
    s16 place;
    s16 model;

    if (highwayEffectCount < 99) {
        highwayEffectCount++;
        place = TakeHighwayEffectPlace();
        *(Block220 *)((char *)highwayEffectPool + place * 220) = *(Block220 *)pattern;
        model = pattern->modelNumber;
        highwayEffectLinks[place].placeNumber = place;
        highwayEffectLinks[place].isActive = 1;
        if (!parentPlace) {
            highwayEffectLinks[place].node = (int)((Object *)highwayNodes)->AddHighwayNode(model, highwayNodes, pattern->placeX, pattern->placeY, pattern->placeZ, pattern->angleX, pattern->angleY, pattern->angleZ);
        } else {
            highwayEffectLinks[place].node = (int)((Object *)highwayNodes)->AddHighwayNode(model, (PsxTurnMatrix *)highwayEffectLinks[parentPlace].node, pattern->placeX, pattern->placeY, pattern->placeZ, pattern->angleX, pattern->angleY, pattern->angleZ);
        }
    } else {
        place = 0xffff;
    }
    return place;
}

/* WHAT IT DOES: Takes an effect off the road.
 * HOW: Frees its object and gives its place back. Does nothing when the effect is gone already.
 * Entry: the effect.
 * Exit: nothing. */
/* @implements 0x00652306 ff7 RemoveHighwayEffect */
void RemoveHighwayEffect(HighwayEffect *effect)
{
    if (effect->placeNumber != -1) {
        highwayEffectCount--;
        ((Object *)effect->node)->FreeHighwayNode();
        GiveBackHighwayEffectPlace(effect->placeNumber);
        effect->placeNumber = 0xffff;
        effect->isActive = 0;
    }
}

/* WHAT IT DOES: Takes a free place for an effect.
 * HOW: The first free place is taken and the next one in the chain moves up.
 * Entry: nothing.
 * Exit: returns the number of the place. */
/* @implements 0x00652365 ff7 TakeHighwayEffectPlace */
s16 TakeHighwayEffectPlace(void)
{
    s16 place;

    place = firstFreeHighwayEffect;
    firstFreeHighwayEffect = nextHighwayEffectPlace[firstFreeHighwayEffect];
    return place;
}

/* WHAT IT DOES: Gives the place of an effect back.
 * HOW: Puts it in front of the chain of free places.
 * Entry: the number of the place.
 * Exit: nothing. */
/* @implements 0x00652391 ff7 GiveBackHighwayEffectPlace */
void GiveBackHighwayEffectPlace(s16 place)
{
    nextHighwayEffectPlace[place] = firstFreeHighwayEffect;
    firstFreeHighwayEffect = place;
}

/* WHAT IT DOES: Moves and draws all effects on the road.
 * HOW: Kind 1 follows an actor along the road, falls behind and rises faster and faster, and is
 *      gone after 11 frames. Kinds 2 and 3 stand still and change between three pictures, for 3
 *      and for 2 frames. Kind 4 is thrown up, falls and turns, and is gone after 61 frames. A
 *      new effect clears its counters on its first frame, unless it is marked as begun. Then
 *      the object gets place and turn and is drawn, even when the effect was removed in this
 *      frame.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006523B4 ff7 RunHighwayEffects */
void RunHighwayEffects(void)
{
    HighwayEffect *entry;
    s8 turnMode;
    s8 hidden;
    HighwayEffectActor *theActor;
    int iNow;
    PsxTurnMatrix *thisNode;
    s16 unusedZero;
    HighwayEffectMotion *work;

    for (iNow = 0; iNow < 100; iNow++) {
        entry = (HighwayEffect *)(iNow * 220 + (int)highwayEffectPool);
        work = (HighwayEffectMotion *)((int)entry + 40);
        unusedZero = 0;
        if (entry->isActive) {
            turnMode = 2;
            hidden = 0;
            switch (work->kind) {
            case 1:
                theActor = (HighwayEffectActor *)(work->actorNumber * 424 + (int)&highwayActors[0].mode);
                if (!work->hasBegun) {
                    work->hasBegun = 1;
                    work->age = 0;
                    work->roadShift = 0;
                    work->heightSpeed = 0;
                }
                ((Object *)highwayRoad)->HighwayPlaceAt(highwayViewDistance + work->roadShift + (theActor->forward >> 8), theActor->sideways >> 8, entry, (EffectScratchVector *)((int)entry + 24));
                work->age++;
                work->roadShift -= 40;
                work->heightSpeed += rand() % 20;
                entry->placeY -= work->heightSpeed;
                if (work->age > 10) {
                    RemoveHighwayEffect(entry);
                }
                break;
            case 2:
                if (!work->hasBegun) {
                    work->hasBegun = 1;
                    work->age = 0;
                    work->roadShift = 0;
                    work->heightSpeed = 0;
                    work->pictureStep = 0;
                }
                work->pictureStep++;
                work->pictureStep %= 3;
                work->pictureModel = work->pictureStep + 170;
                ((Object *)entry->node)->ChangeHighwayNodeModel(work->pictureModel);
                work->age++;
                if (work->age > 2) {
                    RemoveHighwayEffect(entry);
                }
                break;
            case 3:
                if (!work->hasBegun) {
                    work->hasBegun = 1;
                    work->age = 0;
                    work->roadShift = 0;
                    work->heightSpeed = 0;
                    work->pictureStep = 0;
                }
                work->pictureStep++;
                work->pictureStep %= 3;
                work->pictureModel = work->pictureStep + 178;
                ((Object *)entry->node)->ChangeHighwayNodeModel(work->pictureModel);
                work->age++;
                if (work->age > 1) {
                    RemoveHighwayEffect(entry);
                }
                break;
            case 4:
                if (!work->hasBegun) {
                    work->hasBegun = 1;
                    work->age = 0;
                    work->roadShift = 0;
                    work->heightSpeed = -30;
                    work->pictureStep = 0;
                }
                work->pictureStep++;
                entry->angleY += 256;
                entry->placeY += work->heightSpeed;
                work->heightSpeed++;
                work->age++;
                if (work->age > 60) {
                    RemoveHighwayEffect(entry);
                }
            }
            thisNode = entry->node;
            if (turnMode == 2) {
                PsxRotMatrix((EffectScratchVector *)((int)entry + 24), thisNode);
            }
            thisNode->transX = entry->placeX;
            thisNode->transY = entry->placeY;
            thisNode->transZ = entry->placeZ;
            if (!hidden) {
                ((Object *)entry->node)->DrawHighwayNode(0);
            }
        }
    }
}

/* WHAT IT DOES: Starts an effect at a place on the road.
 * HOW: Fills the common pattern with place, kind and model number, marks it as begun so that
 *      its counters are not cleared, and adds it.
 * Entry: the place x, y, z; the kind; the number of the model.
 * Exit: returns the effect, or 0 when there is no room. */
/* @implements 0x00652794 ff7 StartHighwayEffect */
HighwaySmokePuff *StartHighwayEffect(int placeX, int placeY, int placeZ, s16 kind, s16 modelNumber)
{
    s16 place;

    highwayEffectPattern = placeX;
    highwayEffectPatternY = placeY;
    highwayEffectPatternZ = placeZ;
    highwayEffectPatternKind = kind;
    highwayEffectPatternBegun = 1;
    highwayEffectPatternModel = modelNumber;
    highwayEffectPatternSpare = 0;
    place = AddHighwayEffect((HighwayEffectPattern *)&highwayEffectPattern, 0);
    if (place >= 0) {
        return (HighwaySmokePuff *)(place * 220 + (int)highwayEffectPool);
    }
    return 0;
}
