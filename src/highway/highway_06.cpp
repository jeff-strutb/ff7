#include "game.h"

/* WHAT IT DOES: Sets the backdrop of the chase to empty.
 * HOW: Clears the mark of the roll, the four parts and their switches.
 * Entry: nothing.
 * Exit: returns this. */
/* @implements 0x006590B0 ff7 Object::InitHighwayBackdrop */
HighwayBackdropStart *Object::InitHighwayBackdrop(void)
{
    int i;

    ((HighwayBackdropStart *)this)->roadRolls = 0;
    for (i = 0; i < 4; i++) {
        *(int *)((char *)this + i * 4 + 8) = 0;
        *(u8 *)((char *)this + i + 1) = 0;
    }
    return (HighwayBackdropStart *)this;
}

/* WHAT IT DOES: Makes the four parts of the backdrop.
 * HOW: Hangs the models 174, 165, 163 and 167 on the root at the origin. These four models are
 *      loaded at more than four times the size of the others.
 * Entry: nothing.
 * Exit: returns 1. */
/* @implements 0x006590F8 ff7 Object::MakeHighwayBackdrop */
u8 Object::MakeHighwayBackdrop(void)
{
    PsxTurnMatrix *root;

    root = highwayNodes;
    ((HighwayBackdropParts *)this)->layer1 = (int)((Object *)highwayNodes)->AddHighwayNode(174, root, 0, 0, 0, 0, 0, 0);
    ((HighwayBackdropParts *)this)->layer2 = (int)((Object *)highwayNodes)->AddHighwayNode(165, root, 0, 0, 0, 0, 0, 0);
    ((HighwayBackdropParts *)this)->layer3 = (int)((Object *)highwayNodes)->AddHighwayNode(163, root, 0, 0, 0, 0, 0, 0);
    ((HighwayBackdropParts *)this)->layer4 = (int)((Object *)highwayNodes)->AddHighwayNode(167, root, 0, 0, 0, 0, 0, 0);
    return 1;
}

/* WHAT IT DOES: Draws the parts of the backdrop that are switched on.
 * HOW: Each part is drawn without the move of the camera, so that it stays far away. A height
 *      and a second value are handed over for each part but not used.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006591A7 ff7 Object::DrawHighwayBackdropLayers */
void Object::DrawHighwayBackdropLayers(void)
{
    if (((HighwayBackdropLayers *)this)->showsLayer1) {
        ((Object *)((HighwayBackdropLayers *)this)->layer1)->DrawHighwayBackdropNode(-500, 0, ((HighwayBackdropLayers *)this)->roadRolls);
    }
    if (((HighwayBackdropLayers *)this)->showsLayer2) {
        ((Object *)((HighwayBackdropLayers *)this)->layer2)->DrawHighwayBackdropNode(-300, 0, ((HighwayBackdropLayers *)this)->roadRolls);
    }
    if (((HighwayBackdropLayers *)this)->showsLayer3) {
        ((Object *)((HighwayBackdropLayers *)this)->layer3)->DrawHighwayBackdropNode(0, 0, ((HighwayBackdropLayers *)this)->roadRolls);
    }
    if (((HighwayBackdropLayers *)this)->showsLayer4) {
        ((Object *)((HighwayBackdropLayers *)this)->layer4)->DrawHighwayBackdropNode(-500, 1, ((HighwayBackdropLayers *)this)->roadRolls);
    }
}
