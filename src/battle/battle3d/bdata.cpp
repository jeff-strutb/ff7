#include "game.h"

/* WHAT IT DOES: Sets the options for loading a battle model to their defaults.
 * HOW: Clears the record of 68 bytes. The height of the root is to change its sign, and
 *      textured polygons have the short form.
 * Entry: the options.
 * Exit: the options are set. */
/* @implements 0x005DFD30 ff7 InitModelOptions */
void InitModelOptions(ModelLoadOptions *options)
{
    ClearMemory(68, (int)options);
    options->longTexturedForm = 0;
    options->flipHeight = 1;
    options->oneByDefault = 1;
}

/* WHAT IT DOES: Gives the path of the folder with the battle data.
 * HOW: Reads the global that holds it.
 * Entry: nothing.
 * Exit: the path, or 0 when none is set. */
/* @implements 0x005DFD61 ff7 GetBattleDataDir */
s8 *GetBattleDataDir(void)
{
    return battleDataDir;
}

/* WHAT IT DOES: Sets the path of the folder with the battle data.
 * HOW: Keeps the pointer; the text is not copied.
 * Entry: the path.
 * Exit: nothing. */
/* @implements 0x005DFD6B ff7 SetBattleDataDir */
void SetBattleDataDir(s8 *path)
{
    battleDataDir = path;
}

/* WHAT IT DOES: Makes the battle data folder the current one and remembers the old one.
 * HOW: Clears the record of 204 bytes. When a folder is set and not empty, changes to it; the
 *      record then starts with the answer of that change and goes on with the path of the old
 *      folder.
 * Entry: the record for the old folder.
 * Exit: the record is filled in for LeaveBattleDataDir. */
/* @implements 0x005DFD78 ff7 EnterBattleDataDir */
void EnterBattleDataDir(int *savedFolder)
{
    s8 *folder;

    ClearMemory(204, (int)savedFolder);
    folder = GetBattleDataDir();
    if (folder && *folder) {
        *savedFolder = ChangeDiskDirectory(folder, (u8 *)((int)savedFolder + 4));
    }
}

/* WHAT IT DOES: Makes the folder current again that was current before EnterBattleDataDir.
 * HOW: Does nothing when the change to the battle folder did not work.
 * Entry: the record with the old folder.
 * Exit: nothing. */
/* @implements 0x005DFDC1 ff7 LeaveBattleDataDir */
void LeaveBattleDataDir(int *savedFolder)
{
    if (*savedFolder) {
        ChangeDiskDirectory((s8 *)((int)savedFolder + 4), 0);
    }
}

/* WHAT IT DOES: Puts the folder of the battle data on disk in front of a file name.
 * HOW: Without a file name the path of the folder alone is written.
 * Entry: the file name or 0, the place for the path.
 * Exit: the place for the path. */
/* @implements 0x005DFDDF ff7 MakeBattleDiskPath */
int MakeBattleDiskPath(int fileName, int result)
{
    if (fileName) {
        sprintf(result, (int)battleDiskPathFormat, (int)GetBattleDataDir(), fileName);
    } else {
        sprintf(result, (int)"%s", (int)GetBattleDataDir());
    }
    return result;
}

/* WHAT IT DOES: Gives the folder that the battle files have inside their archive.
 * HOW: Reads the global that holds it.
 * Entry: nothing.
 * Exit: the path, or 0 when none is set. */
/* @implements 0x005DFE21 ff7 GetBattleArchiveDir */
s8 *GetBattleArchiveDir(void)
{
    return battleArchiveDir;
}

/* WHAT IT DOES: Sets the folder that the battle files have inside their archive.
 * HOW: Keeps the pointer; the text is not copied. Without archives the battle sets the folder
 *      on disk here.
 * Entry: the path.
 * Exit: nothing. */
/* @implements 0x005DFE2B ff7 SetBattleArchiveDir */
void SetBattleArchiveDir(char *path)
{
    battleArchiveDir = (s8 *)path;
}

/* WHAT IT DOES: Makes the battle folder of the archive the current one and remembers the old
 *      one.
 * HOW: Works like EnterBattleDataDir, but the file settings say whether the folder is on disk
 *      or in an archive.
 * Entry: the file settings, the record for the old folder.
 * Exit: the record is filled in for LeaveBattleArchiveDir. */
/* @implements 0x005DFE38 ff7 EnterBattleArchiveDir */
void EnterBattleArchiveDir(GraphicsLoadOptions *settings, int *savedFolder)
{
    s8 *folder;

    ClearMemory(204, (int)savedFolder);
    folder = GetBattleArchiveDir();
    if (folder && *folder) {
        *savedFolder = ChangeFileDirectory(settings, folder, (u8 *)((int)savedFolder + 4));
    }
}

/* WHAT IT DOES: Makes the folder current again that was current before EnterBattleArchiveDir.
 * HOW: Does nothing when the change to the battle folder did not work.
 * Entry: the file settings, the record with the old folder.
 * Exit: nothing. */
/* @implements 0x005DFE85 ff7 LeaveBattleArchiveDir */
void LeaveBattleArchiveDir(GraphicsLoadOptions *settings, int *savedFolder)
{
    if (*savedFolder) {
        ChangeFileDirectory(settings, (s8 *)((int)savedFolder + 4), 0);
    }
}

/* WHAT IT DOES: Puts the battle folder of the archive in front of a file name or of the name of
 *      a folder with effects.
 * HOW: Without a name the path of the battle folder alone is written.
 * Entry: the name or 0, the place for the path.
 * Exit: the place for the path. */
/* @implements 0x005DFEA7 ff7 MakeBattleDataPath */
void *MakeBattleDataPath(char *name, void *result)
{
    if (name) {
        sprintf((int)result, (int)battleArchivePathFormat, (int)GetBattleArchiveDir(), (int)name);
    } else {
        sprintf((int)result, (int)"%s", (int)GetBattleArchiveDir());
    }
    return result;
}

/* WHAT IT DOES: Gives the path of the folder with the menu pictures.
 * HOW: Reads the global that holds it.
 * Entry: nothing.
 * Exit: the path. */
/* @implements 0x005DFEE9 ff7 GetMenuGraphicsDir */
int GetMenuGraphicsDir(void)
{
    return menuGraphicsDir;
}

/* WHAT IT DOES: Sets the path of the folder with the menu pictures.
 * HOW: Keeps the pointer; the text is not copied.
 * Entry: the path.
 * Exit: nothing. */
/* @implements 0x005DFEF3 ff7 SetMenuGraphicsDir */
void SetMenuGraphicsDir(int path)
{
    menuGraphicsDir = path;
}

/* WHAT IT DOES: Gives one corner of the shadow under an actor its colour: black, with more or
 *      less alpha.
 * HOW: When the device has the ability in bit 0 of its flags, corner 2 is black with an alpha
 *      of 255 and all others have 96, so that the shadow fades. Without it every corner has 96.
 * Entry: the number of the corner, the corner.
 * Exit: the colour of the corner is set. */
/* @implements 0x005DFF00 ff7 ColourShadowVertex */
void ColourShadowVertex(int vertexNumber, ShadowVertex *vertex)
{
    u8 colour[4];
    GraphicsState *state;

    *(int *)colour = vertex->colour;
    state = GetGraphicsState();
    if (state->deviceFlags & 1) {
        if (vertexNumber == 2) {
            colour[3] = 255;
            colour[2] = 0;
            colour[1] = 0;
            colour[0] = 0;
        } else {
            colour[3] = 96;
            colour[2] = 0;
            colour[1] = 0;
            colour[0] = 0;
        }
    } else {
        colour[3] = 96;
        colour[2] = 0;
        colour[1] = 0;
        colour[0] = 0;
    }
    vertex->colour = *(int *)colour;
}

/* WHAT IT DOES: Loads a model of a single part, such as a shadow or the mark over an actor,
 *      from a file with polygons only.
 * HOW: Reads the file from the battle folder on disk and builds the model straight from its
 *      polygons, without collecting textures first.
 * Entry: 1 for polygons of one colour each, 1 to make a matrix for the model, the blend mode,
 *        the file name, the picture or 0.
 * Exit: the model, or 0. */
/* @implements 0x005DFF6E ff7 LoadSinglePartModel */
int LoadSinglePartModel(int singleColour, int withMatrix, int blendMode, int fileName, TimImage *picture)
{
    int spareZero;
    int made;
    GraphicsLoadOptions *loadOptions;
    int pathHeld[50];
    int optionDataHere[17];
    int length;
    void *used;
    int unusedValue;
    MemoryBlock *fileData;
    int curLoadOptionBlock[29];
    ModelLoadOptions *options;

    options = (ModelLoadOptions *)optionDataHere;
    InitModelOptions(options);
    options->singleColour = singleColour;
    MakeBattleDiskPath(fileName, (int)pathHeld);
    unusedValue = 0;
    spareZero = 0;
    loadOptions = (GraphicsLoadOptions *)curLoadOptionBlock;
    InitLoadOptions(loadOptions);
    SetLoadBlendMode(blendMode, loadOptions);
    loadOptions->flags |= 0x2000000;
    if (withMatrix) {
        loadOptions->matrixCount = 1;
    }
    made = 0;
    fileData = LoadWholeFile(&length, (char *)pathHeld);
    if (fileData) {
        used = CreateModelTextureList(2, (int)picture);
        if (used) {
            *(int *)((char *)used + 4) = (int)pathHeld;
            made = BuildModelFromLmd(options, (int *)fileData, picture, loadOptions, (ModelTextureList *)used, (MemoryBlock *)pathHeld);
            FreeModelTextureList((ModelTextureList *)used);
        }
        FreeMemory((int)fileData, "C:\\FF7\\src\\battle\\battle3d\\bdata.cpp", 229);
    }
    return made;
}

/* WHAT IT DOES: Loads a model of a single part, such as the mark over the actor whose turn it
 *      is.
 * HOW: Loads it with a colour for each corner.
 * Entry: 1 to make a matrix for the model, the blend mode, the file name, the picture or 0.
 * Exit: the model, or 0. */
/* @implements 0x005E00C4 ff7 LoadBattleMarkModel */
int LoadBattleMarkModel(int withMatrix, int blendMode, char *fileName, TimImage *picture)
{
    return LoadSinglePartModel(0, withMatrix, blendMode, (int)fileName, picture);
}

/* WHAT IT DOES: Loads KAGE.DAT, the model of the shadow under the actors.
 * HOW: Blend mode 0. Every corner gets black with its alpha. The software driver gets polygons
 *      of one colour each and the draw flag 0x4000.
 * Entry: 1 to make a matrix for the model.
 * Exit: the model, or 0. */
/* @implements 0x005E00E3 ff7 LoadShadowModel */
int LoadShadowModel(int withMatrix)
{
    int drawFlags;
    int singleColour;
    int model;
    GraphicsState *ownState;
    int fileName;

    fileName = (int)"KAGE.DAT";
    singleColour = 0;
    ownState = GetGraphicsState();
    if (ownState->driverKind == 1) {
        singleColour = 1;
    }
    model = LoadSinglePartModel(singleColour, withMatrix, 0, fileName, 0);
    if (model) {
        ForEachVertex((int)ColourShadowVertex, *(int *)((char *)model + 4));
        if (singleColour) {
            drawFlags = 0x4000;
            SetModelDrawFlags(drawFlags, model);
        }
    }
    return model;
}
