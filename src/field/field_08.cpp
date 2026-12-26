#include "game.h"

/* WHAT IT DOES: Shows or hides single parts of a field model.
 * HOW: The first byte of the effect tells how many pairs follow; each pair holds the number of
 *      a part and whether it is shown. Numbers past the last part are left out. In field 461
 *      all parts are hidden first; elsewhere those that are not named stay shown. All parts are
 *      switched off and then on again as the list says.
 * Entry: the model, the list of its parts, the bytes of the effect.
 * Exit: always 1. */
/* @implements 0x0064E620 ff7 ShowModelParts */
int ShowModelParts(ModelScene *model, ModelPartList *partList, ModelEffectBytes *values)
{
    int isShown;
    int part;
    int curPairCount;
    int bones;
    int iNow;
    ModelPartList *list;

    list = partList;
    bones = (int)model->skeleton;
    partList->restart = 1;
    if (fieldNumber == 461) {
        for (iNow = 0; iNow < partList->count; iNow++) {
            partList[iNow].shown = 0;
        }
    }
    ForEachSkeletonPart((int)list, (int)HideModelPart, (Skeleton *)bones);
    curPairCount = values->value0;
    if (curPairCount > 0) {
        for (iNow = 0; iNow < curPairCount; iNow++) {
            part = *(u8 *)((char *)values + iNow * 2 + 1);
            if (part >= partList->count) {
                continue;
            }
            isShown = *(u8 *)((char *)values + iNow * 2 + 2);
            partList[part].shown = isShown;
        }
    }
    partList->restart = 1;
    ForEachSkeletonPart((int)list, (int)ShowListedModelPart, (Skeleton *)bones);
    return 1;
}
