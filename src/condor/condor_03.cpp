#include "game.h"

/* WHAT IT DOES: Loads the models of the units: a list of poses for each of the 29 kinds.
 * HOW: With the archive in use, the names are first changed to those in the archive. The models
 *      are loaded 16 times as large. Each kind has a request with the number of its models and
 *      their names.
 * Entry: the options for loading and the graphics record.
 * Exit: nothing; the 29 lists are filled. */
/* @implements 0x005FA1F0 ff7 LoadFortModels */
void LoadFortModels(GraphicsLoadOptions *loadOptions, GraphicsState *graphics)
{
    int ownUnused;
    int modelRequest;
    int theRequestOption;
    int requestCountHere;
    int requestNames;
    u16 index;
    int unused[32];

    if (condorUsesArchive) {
        NameFortModels();
        loadOptions->fromArchive = 1;
        loadOptions->archiveNumber = 6;
        loadOptions->nameRoutine = 0;
    }
    for (index = 0; index < 29; index++) {
        fortModels[index].modelCount = fortModelNames[index].modelCount;
        InitModelListRequest((ModelListRequest *)&modelRequest);
        requestCountHere = fortModels[index].modelCount;
        modelRequest = 0;
        requestNames = index * 124 + (int)&fortModelNames[0].firstName;
        theRequestOption = 1;
        loadOptions->scale = 16.0f;
        fortModels[index].models = (ModelList *)LoadModelList((ModelListRequest *)&modelRequest, loadOptions, graphics);
    }
}

/* WHAT IT DOES: Replaces the names of the models of the units by those they have in the
 *      archive.
 * HOW: In the archive the models are numbered through all kinds; each gets a name of two
 *      letters with the ending .rsd. The new name is written over the old path.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FA319 ff7 NameFortModels */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void NameFortModels(void)
{
    int curModelIndex;
    int kind;
    int modelNumber;
    int modelName[16];
    int total;

    modelNumber = 0;
    for (kind = 0; kind < 29; kind++) {
        total = fortModelNames[kind].modelCount;
        for (curModelIndex = 0; curModelIndex < total; curModelIndex++) {
            MakeFortModelName(modelNumber, (int)modelName);
            strcat((char *)modelName, (const char *)".rsd");
            strcpy((char *)*(int *)((char *)fortModelNames + kind * 124 + curModelIndex * 4 + 4), (const char *)modelName);
            modelNumber++;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Makes the name of two letters that belongs to the number of a model.
 * HOW: Counts AA, AB up to AZ, then BA and so on.
 * Entry: the number and the place for the name.
 * Exit: nothing; the name is written. */
/* @implements 0x005FA3E2 ff7 MakeFortModelName */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void MakeFortModelName(int modelNumber, int nameOut)
{
    u8 letters[4];

    letters[0] = modelNumber / 26 + 65;
    letters[1] = modelNumber - modelNumber / 26 * 26 + 65;
    letters[2] = 0;
    strcpy((char *)nameOut, (const char *)letters);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Frees the models of the units.
 * HOW: Frees the 29 lists.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x005FA43F ff7 FreeFortModels */
void FreeFortModels(GraphicsState *graphics)
{
    u16 kind;

    for (kind = 0; kind < 29; kind++) {
        FreeModelList(fortModels[kind].models, graphics);
    }
}

/* WHAT IT DOES: Draws the model of a unit, red while it dies.
 * HOW: Turns the matrix into floats and draws the pose of the unit from the list of its kind.
 *      Tint 1 is a steady dark red, which stays in the model; with a higher tint the red
 *      follows the time the unit still fades and the old colours are put back after drawing.
 *      Blended units are drawn in the second pass; with the software driver the blend mode 1 is
 *      forced for that time.
 * Entry: the graphics record, the unit, its matrix, whether it is blended, and the tint: 0 for
 *        none.
 * Exit: nothing. */
/* @implements 0x005FA489 ff7 DrawFortUnit */
void DrawFortUnit(GraphicsState *graphics, FortUnit *unit, PsxMatrix *unitMatrix, int isBlended, int tintKind)
{
    int worldMatrix[16];
    ModelList *models;
    u8 tintColour[4];

    if (tintKind == 1) {
        tintColour[2] = 128;
        tintColour[1] = 0;
        tintColour[0] = 0;
        tintColour[3] = 255;
    } else {
        tintColour[2] = unit->fadeTime * 2;
        tintColour[1] = 0;
        tintColour[0] = 0;
        tintColour[3] = 255;
    }
    PsxMatrixToFloat(unitMatrix, (Matrix4 *)worldMatrix);
    models = fortModels[unit->kind].models;
    SetModelListMatrix((int)worldMatrix, models, graphics);
    if (isBlended) {
        StartDrawPass(1, graphics);
        if (condorDriverKind) {
            UseBlendState(1, graphics);
            ForceBlendState(1, graphics);
        }
    } else {
        StartDrawPass(0, graphics);
    }
    if (tintKind) {
        SetModelColour(*(int *)tintColour, *(int *)((char *)*(int *)((char *)models + 4) + unit->pose * 4));
    }
    DrawModelPolygonSet(*(int *)((char *)*(int *)((char *)models + 4) + unit->pose * 4), graphics);
    if (tintKind > 1) {
        RestoreModelColours(*(int *)((char *)*(int *)((char *)models + 4) + unit->pose * 4));
    }
    if (isBlended && condorDriverKind) {
        StopForcedBlendState(graphics);
    }
}
