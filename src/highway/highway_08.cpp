#include "game.h"

/* WHAT IT DOES: Makes the list for the models beside the road.
 * HOW: Counts the file names once, then takes room for a model and a mark for each and clears
 *      them.
 * Entry: nothing.
 * Exit: returns this. */
/* @implements 0x00659A20 ff7 Object::MakeHighwayModelList */
HighwayModelTable *Object::MakeHighwayModelList(void)
{
    int count;
    int theI;

    if (!highwayModelCount) {
        count = 0;
        while (highwayModelNames[count]) {
            count++;
        }
        highwayModelCount = count;
    }
    ((HighwayModelTable *)this)->models = (int *)AllocSnowboardMemory(highwayModelCount * 4);
    ((HighwayModelTable *)this)->ownMarks = (int)AllocSnowboardMemory(highwayModelCount);
    for (theI = 0; theI < highwayModelCount; theI++) {
        *(u8 *)((char *)((HighwayModelTable *)this)->ownMarks + theI) = 0;
        ((HighwayModelTable *)this)->models[theI] = 0;
    }
    return (HighwayModelTable *)this;
}

/* WHAT IT DOES: Frees the models beside the road and their list.
 * HOW: Frees only the models an entry loaded itself, not those it shares with an earlier one.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00659AC7 ff7 Object::FreeHighwayModelList */
void Object::FreeHighwayModelList(void)
{
    u8 *marks;
    int *models;
    int i;

    for (i = 0; i < highwayModelCount; i++) {
        if (((HighwayModelsFree *)this)->ownMarks[i] && ((HighwayModelsFree *)this)->models[i]) {
            FreeModel((int *)((HighwayModelsFree *)this)->models[i], GetGraphicsState());
        }
        ((HighwayModelsFree *)this)->models[i] = 0;
        ((HighwayModelsFree *)this)->ownMarks[i] = 0;
    }
    models = ((HighwayModelsFree *)this)->models;
    FreeSnowboardMemory((int)models);
    marks = ((HighwayModelsFree *)this)->ownMarks;
    FreeSnowboardMemory((int)marks);
}

/* WHAT IT DOES: Loads every model named in the list of file names.
 * HOW: The number of a name decides the scale (9 for the four parts of the backdrop, 2 for the
 *      rest) and the blend mode (1 for 148 to 151, 153 to 155 and 170 to 172, 6 for the rest).
 *      A name that stood earlier in the list shares the model already loaded. The folder is
 *      changed for the time of the loading.
 * Entry: this = the list of models, with room for all of them
 * Exit: the first list holds the models, the second a 1 for each model that this entry loaded
 *        itself */
/* @implements 0x00659B72 ff7 Object::LoadHighwayModels */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void Object::LoadHighwayModels(void)
{
    int earlier;
    u8 oldDirectory[200];
    int unusedZero;
    GraphicsLoadOptions curOptions;
    void *path;
    int theI;
    int usualBlend;

    usualBlend = 6;
    unusedZero = 0;
    InitLoadOptions(&curOptions);
    curOptions.convertsSource = highwayConvertsSource;
    curOptions.flags |= 0x20;
    curOptions.flags |= 0x8000000;
    curOptions.flags |= 0x2000000;
    path = GetHighwayPath();
    ChangeDiskDirectory((s8 *)path, oldDirectory);
    for (theI = 0; theI < highwayModelCount; theI++) {
        if (theI == 163 || theI == 165 || theI == 167 || theI == 174) {
            curOptions.scale = 9.0f;
        } else {
            curOptions.scale = 2.0f;
        }
        if (theI == 153 || theI == 154 || theI == 155 || theI == 148 || theI == 149 || theI == 150 || theI == 151 || theI == 170 || theI == 171 || theI == 172) {
            SetLoadBlendMode(1, &curOptions);
        } else {
            SetLoadBlendMode(usualBlend, &curOptions);
        }
        for (earlier = 0; earlier < theI; earlier++) {
            if (!strcmp((const char *)highwayModelNames[theI], (const char *)highwayModelNames[earlier])) {
                (*(int **)this)[theI] = (*(int **)this)[earlier];
                goto next;
            }
        }
        if (highwayUsesArchive) {
            curOptions.fromArchive = 1;
            curOptions.archiveNumber = 8;
            curOptions.nameRoutine = 0;
        }
        (*(int **)this)[theI] = LoadModel(&curOptions, highwayModelNames[theI], GetGraphicsState());
        if ((*(int **)this)[theI]) {
            (*(u8 **)((int)this + 4))[theI] = 1;
        }
    next:;
    }
    ChangeDiskDirectory((s8 *)oldDirectory, 0);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Gives a model by its number.
 * HOW: Looks it up in the list of the loaded ones.
 * Entry: the number of the model.
 * Exit: returns the model, or 0 when the number is too high or nothing is loaded. */
/* @implements 0x00659E34 ff7 Object::GetHighwayModel */
int Object::GetHighwayModel(int modelNumber)
{
    if (!*(int *)this || modelNumber >= highwayModelCount) {
        return 0;
    }
    return *(int *)((char *)*(int *)this + modelNumber * 4);
}
