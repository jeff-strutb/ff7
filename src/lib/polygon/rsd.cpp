#include "game.h"

/* WHAT IT DOES: Says whether models, animations and textures are converted from their source
 *      text files while they are loaded.
 * HOW: Returns the switch, which is on when the program starts.
 * Entry: nothing.
 * Exit: returns 1 or 0. */
/* @implements 0x00673C50 ff7 GetSourceConversion */
int GetSourceConversion(void)
{
    return convertsModelSources;
}

/* WHAT IT DOES: Switches the conversion of source files on or off.
 * HOW: Stores the switch.
 * Entry: 1 for on, 0 for off.
 * Exit: nothing. */
/* @implements 0x00673C5A ff7 SetSourceConversion */
void SetSourceConversion(int isOn)
{
    convertsModelSources = isOn;
}

/* WHAT IT DOES: Gives the flags that new load options start with.
 * HOW: Returns the stored value; it is 0x20 when the program starts.
 * Entry: nothing.
 * Exit: returns the flags. */
/* @implements 0x00673C67 ff7 GetDefaultLoadFlags */
int GetDefaultLoadFlags(void)
{
    return defaultLoadFlags;
}

/* WHAT IT DOES: Sets the flags that new load options start with.
 * HOW: Stores the value.
 * Entry: the flags.
 * Exit: nothing. */
/* @implements 0x00673C71 ff7 SetDefaultLoadFlags */
void SetDefaultLoadFlags(int flags)
{
    defaultLoadFlags = flags;
}

/* WHAT IT DOES: Fills the options for loading a model with the defaults.
 * HOW: Clears all 116 bytes, then sets the default flags, the switch for source files, texture
 *      on, no blending, scale 1 and the loading of the models of a skeleton's parts. Files are
 *      opened for reading.
 * Entry: the options, or 0 to do nothing.
 * Exit: the options are set. */
/* @implements 0x00673C7E ff7 InitLoadOptions */
void InitLoadOptions(GraphicsLoadOptions *options)
{
    if (options) {
        ClearMemory(116, (int)options);
        options->flags = GetDefaultLoadFlags();
        options->startsActive = 1;
        options->convertsSource = GetSourceConversion();
        options->usesTexture = 1;
        options->textureKind = 2;
        options->matrixCount = 0;
        options->blendMode = 4;
        options->spareValue = 0;
        options->scale = 1.0f;
        options->openMode = 0;
        options->loadsParts = 1;
    }
}

/* WHAT IT DOES: Fills the options for loading a model that is mixed with the picture behind it.
 * HOW: Like the plain defaults, but with one matrix, the given blend mode and bit 0 of the
 *      driver bits. The flags stay 0.
 * Entry: the blend mode, the options or 0.
 * Exit: the options are set. */
/* @implements 0x00673D06 ff7 InitBlendLoadOptions */
void InitBlendLoadOptions(int blendKind, GraphicsLoadOptions *options)
{
    if (options) {
        ClearMemory(116, (int)options);
        options->startsActive = 1;
        options->convertsSource = GetSourceConversion();
        options->usesTexture = 1;
        options->matrixCount = 1;
        options->blendMode = blendKind;
        options->optionBits = 1;
        options->spareValue = 0;
        options->scale = 1.0f;
        options->loadsParts = 1;
    }
}

/* WHAT IT DOES: Sets the blend mode in the options for loading a model.
 * HOW: Stores it if there are options.
 * Entry: the blend mode, the options or 0.
 * Exit: nothing. */
/* @implements 0x00673D79 ff7 SetLoadBlendMode */
void SetLoadBlendMode(int blendKind, GraphicsLoadOptions *options)
{
    if (options) {
        options->blendMode = blendKind;
    }
}

/* WHAT IT DOES: Frees a model with its matrices, its polygon set and its resource.
 * HOW: The polygon set is taken out of the drawing layer before it is freed.
 * Entry: the model or 0, the graphics record.
 * Exit: nothing. */
/* @implements 0x00673D8D ff7 FreeModel */
void FreeModel(int *model, GraphicsState *graphics)
{
    if (model) {
        FreeMatrixSet((MatrixSet *)*model);
        if (model[1]) {
            RemoveFromLayer((PolygonSet *)model[1], graphics);
            FreePolygonSet((PolygonSet *)model[1]);
        }
        FreeModelResource((ModelResource *)model[2]);
        FreeMemory((int)model, "C:\\lib\\src\\polygon\\rsd.cpp", 113);
    }
}

/* WHAT IT DOES: Frees the model a pointer names and clears the pointer.
 * HOW: Does nothing if there is no pointer or no model.
 * Entry: address of the pointer, the graphics record.
 * Exit: nothing. */
/* @implements 0x00673DF3 ff7 FreeModelAt */
void FreeModelAt(int *modelPlace, GraphicsState *graphics)
{
    if (modelPlace && *modelPlace) {
        FreeModel((int *)*modelPlace, graphics);
        *modelPlace = 0;
    }
}

/* WHAT IT DOES: Makes a model from a resource that is given or that is loaded from a resource
 *      file by name.
 * HOW: Goes to the folder of the options if there is one. Loads the resource with its textures
 *      and polygons unless it is given; a failure is reported with folder and name and the
 *      model is freed. Then a matrix set with a unity world matrix is made if the model has
 *      textures, the blend modes and textures of the drawing states are set up, the polygon set
 *      is prepared for the driver and put in the drawing layer. The old folder is set again at
 *      the end. The options are tested for 0 at the start only: without them the load itself
 *      reads from address 0.
 * Entry: the resource or 0, the options, name of the resource file, the graphics record.
 * Exit: returns the model, or 0 if it could not be made. */
/* @implements 0x00673E21 ff7 BuildModel */
int BuildModel(int givenResource, GraphicsLoadOptions *options, int fileName, GraphicsState *graphics)
{
    int worldMatrix;
    int matrixSet;
    int thisNoState;
    s8 *folderName;
    int separator_local;
    int message[50];
    int savedFolder[50];
    int thisModel;
    PolygonBlendOptions *driverOptions;
    int isShown;
    int converts;
    ModelResource *resource;
    int curMatrixCount;
    int scale;
    PolygonSet *polygonSet;

    isShown = 1;
    converts = GetSourceConversion();
    scale = 0x3f800000;
    curMatrixCount = 1;
    driverOptions = 0;
    if (options) {
        isShown = options->startsActive;
        converts = options->convertsSource;
        scale = *(int *)((char *)options + 56);
        curMatrixCount = options->matrixCount;
        driverOptions = (PolygonBlendOptions *)((int)options + 28);
        if (options->path) {
            ChangeFileDirectory((GraphicsLoadOptions *)((int)options + 64), (s8 *)options->path, (u8 *)savedFolder);
        }
    }
    polygonSet = 0;
    thisModel = (int)AllocateClearedMemory(1, 12, "C:\\lib\\src\\polygon\\rsd.cpp", 162);
    if (thisModel) {
        if (givenResource) {
            resource = (ModelResource *)givenResource;
        } else {
            resource = ReadModelResource((GraphicsLoadOptions *)((int)options + 64), fileName);
            if (resource) {
                if (LoadResourceParts(options, scale, resource)) {
                } else {
                    FreeModelResource(resource);
                    resource = 0;
                    separator_local = (int)noSeparatorText;
                    folderName = (s8 *)noFolderText;
                    if (options->path) {
                        separator_local = (int)folderSeparatorText;
                        folderName = (s8 *)options->path;
                    }
                    sprintf((int)message, (int)"ERROR: COULD NOT LOAD RSD DATA %s%s%s\n", (int)folderName, separator_local, fileName);
                    LogText((char *)message);
                    FreeModelAt(&thisModel, graphics);
                }
            }
        }
        if (resource) {
            *(int *)((char *)thisModel + 8) = (int)resource;
            if (resource) {
                matrixSet = 0;
                thisNoState = 0;
                if (options->usesTexture) {
                    matrixSet = (int)NewMatrixSet(curMatrixCount);
                    if (matrixSet) {
                        worldMatrix = (int)NewMatrix();
                        if (worldMatrix) {
                            SetTransformMatrix(0, worldMatrix, matrixSet, graphics);
                        }
                    }
                }
                *(int *)thisModel = matrixSet;
                if (*(int *)((char *)resource + 28) > 0) {
                    RenewPolygonBlendModes((RenewedPolygonData *)*resource->polygonSets);
                    SetPolygonBlendMode(driverOptions, (BlendedPolygonData *)*resource->polygonSets, (int)graphics);
                    MakePolygonTextures(options, *(int *)((char *)resource + 12), (int *)*(int *)((char *)resource + 24), (TexturedPolygonData *)*resource->polygonSets, graphics);
                    polygonSet = PreparePolygonSet((MemoryBlock *)matrixSet, (RenderStateForm *)thisNoState, (PreparedPolygonData *)*resource->polygonSets, options, graphics);
                    if (polygonSet) {
                        *(int *)((char *)thisModel + 4) = (int)polygonSet;
                        AddToLayer(*(int *)((char *)thisModel + 4), graphics);
                        *(int *)polygonSet = isShown;
                        if (curMatrixCount > 0) {
                            *(int *)&polygonSet->heldObject = 1;
                        }
                    }
                }
            }
        }
    }
    if (options && options->path) {
        ChangeFileDirectory((GraphicsLoadOptions *)((int)options + 64), (s8 *)savedFolder, 0);
    }
    return thisModel;
}

/* WHAT IT DOES: Loads a model from its resource file.
 * HOW: Builds the model without a ready resource.
 * Entry: the options, name of the file, the graphics record.
 * Exit: returns the model, or 0. */
/* @implements 0x0067412A ff7 LoadModel */
int LoadModel(GraphicsLoadOptions *options, int fileName, GraphicsState *graphics)
{
    return BuildModel(0, options, fileName, graphics);
}

/* WHAT IT DOES: Shows or hides a model.
 * HOW: Writes the switch at the start of the model's polygon set.
 * Entry: 1 to show, 0 to hide; the model.
 * Exit: nothing. */
/* @implements 0x00674145 ff7 ShowModel */
void ShowModel(int isShown, ShownModel *model)
{
    if (model && model->polygonSet) {
        *model->polygonSet = isShown;
    }
}

/* WHAT IT DOES: Makes the camera matrix the world matrix of a model.
 * HOW: Only a model whose matrix set has a 0 in its first field, so no table of matrices, is
 *      changed.
 * Entry: the model, the graphics record.
 * Exit: nothing. */
/* @implements 0x00674164 ff7 GiveModelCameraMatrix */
void GiveModelCameraMatrix(int *model, GraphicsState *graphics)
{
    int *matrixSet;

    if (model) {
        matrixSet = (int *)*model;
        if (matrixSet) {
            if (*matrixSet) {
            } else {
                SetTransformMatrix(0, (int)graphics->cameraMatrix, (int)matrixSet, graphics);
            }
        }
    }
}

/* WHAT IT DOES: Sets the world matrix of a model.
 * HOW: Hands the matrix to the driver for the matrix set of the model, if it has one.
 * Entry: the matrix, the model, the graphics record.
 * Exit: nothing. */
/* @implements 0x006741A6 ff7 SetModelMatrix */
void SetModelMatrix(int matrix, int *model, GraphicsState *graphics)
{
    int matrixSet;

    if (model) {
        matrixSet = *model;
        if (matrixSet) {
            SetTransformMatrix(0, matrix, matrixSet, graphics);
        }
    }
}

/* WHAT IT DOES: Puts a matrix in one place of the table of matrices of a model.
 * HOW: Hands the values on for the matrix set of the model.
 * Entry: kind of matrix, number of the place, the matrix, the model.
 * Exit: nothing. */
/* @implements 0x006741D8 ff7 SetModelMatrixEntry */
void SetModelMatrixEntry(int matrixKind, int index, int matrix, int *model)
{
    if (model) {
        SetMatrixSetEntry(matrixKind, index, matrix, (MatrixSetEntries *)*model);
    }
}

/* WHAT IT DOES: Gives all vertices of a model one colour.
 * HOW: Works on the model's polygon set.
 * Entry: the colour, the model.
 * Exit: nothing. */
/* @implements 0x006741FD ff7 SetModelColour */
void SetModelColour(int colour, int model)
{
    SetPolygonSetColour(colour, *(int *)((char *)model + 4));
}

/* WHAT IT DOES: Gives the vertices of a model their kept colours back.
 * HOW: Works on the model's polygon set.
 * Entry: the model.
 * Exit: nothing. */
/* @implements 0x00674215 ff7 RestoreModelColours */
void RestoreModelColours(int model)
{
    RestorePolygonSetColours(*(int *)((char *)model + 4));
}

/* WHAT IT DOES: Clears a request for a list of models and sets it to search the folder.
 * HOW: Allocates the request if none is given.
 * Entry: the request or 0.
 * Exit: returns the request, or 0 if there is no memory. */
/* @implements 0x00674229 ff7 InitModelListRequest */
ModelListRequest *InitModelListRequest(ModelListRequest *request)
{
    if (request) {
        ClearMemory(16, (int)request);
    } else {
        request = (ModelListRequest *)AllocateClearedMemory(1, 16, "C:\\lib\\src\\polygon\\rsd.cpp", 377);
    }
    if (request) {
        request->searchesFolder = 1;
    }
    return request;
}

/* WHAT IT DOES: Frees a list of models and the models in it.
 * HOW: Frees each model, the table and the list.
 * Entry: the list or 0, the graphics record.
 * Exit: nothing. */
/* @implements 0x0067426F ff7 FreeModelList */
void FreeModelList(ModelList *modelList, GraphicsState *graphics)
{
    int i;

    if (modelList) {
        if (modelList->models) {
            for (i = 0; i < modelList->modelCount; i++) {
                FreeModel((int *)modelList->models[i], graphics);
            }
            FreeMemory((int)modelList->models, "C:\\lib\\src\\polygon\\rsd.cpp", 402);
        }
        FreeMemory((int)modelList, "C:\\lib\\src\\polygon\\rsd.cpp", 405);
    }
}

/* WHAT IT DOES: Makes an empty list for a number of models.
 * HOW: Allocates the list and a cleared table of pointers.
 * Entry: number of models, the graphics record.
 * Exit: returns the list, or 0 if there is no memory. */
/* @implements 0x006742EC ff7 CreateModelList */
int CreateModelList(int modelCount, GraphicsState *graphics)
{
    int modelList;

    modelList = (int)AllocateClearedMemory(1, 8, "C:\\lib\\src\\polygon\\rsd.cpp", 413);
    if (modelList) {
        *(int *)((char *)modelList + 4) = (int)AllocateClearedMemory(modelCount, 4, "C:\\lib\\src\\polygon\\rsd.cpp", 416);
        if (*(int *)((char *)modelList + 4)) {
            *(int *)modelList = modelCount;
        } else {
            FreeModelList((ModelList *)modelList, graphics);
            modelList = 0;
        }
    }
    return modelList;
}

/* WHAT IT DOES: Loads the models a request names, or all resource files of the folder.
 * HOW: Either lists the files that end in RSD or takes the names of the request. If the names
 *      hold folders, each is cut into folder and file name and the folder is entered before the
 *      model is loaded and left after it; the drive is left out. A model that does not load
 *      leaves an empty place in the list.
 * Entry: the request, the options, the graphics record.
 * Exit: returns the list of models, or 0. */
/* @implements 0x0067435E ff7 LoadModelList */
int LoadModelList(ModelListRequest *request, GraphicsLoadOptions *options, GraphicsState *graphics)
{
    MemoryBlock *drive;
    MemoryBlock *folderPart;
    MemoryBlock *filePathPointer;
    MemoryBlock *extensionNow;
    int fullPath;
    MemoryBlock *baseName;
    int curModel;
    int nameCount;
    FoundFileList *myFoundFiles;
    int savedFolder[50];
    int myI;
    int names;
    int modelList;

    modelList = 0;
    if (request) {
        if (options && options->path) {
            ChangeFileDirectory((GraphicsLoadOptions *)((int)options + 64), (s8 *)options->path, (u8 *)savedFolder);
        }
        nameCount = 0;
        names = 0;
        if (request->searchesFolder) {
            myFoundFiles = (FoundFileList *)ListDirectory(0, "*.RSD");
            if (myFoundFiles) {
                nameCount = *(int *)myFoundFiles;
                names = (int)MakeDirectoryNameTable(myFoundFiles);
            }
        } else {
            nameCount = request->nameCount;
            names = request->names;
        }
        if (options && options->path) {
            ChangeFileDirectory((GraphicsLoadOptions *)((int)options + 64), (s8 *)savedFolder, 0);
        }
        if (nameCount > 0 && (modelList = CreateModelList(nameCount, graphics)) != 0) {
            for (myI = 0; myI < nameCount; myI++) {
                if (request->namesHaveFolders) {
                    filePathPointer = AllocateMemory(260, "C:\\lib\\src\\polygon\\rsd.cpp", 490);
                    drive = AllocateMemory(3, "C:\\lib\\src\\polygon\\rsd.cpp", 491);
                    folderPart = AllocateMemory(256, "C:\\lib\\src\\polygon\\rsd.cpp", 492);
                    baseName = AllocateMemory(256, "C:\\lib\\src\\polygon\\rsd.cpp", 493);
                    extensionNow = AllocateMemory(256, "C:\\lib\\src\\polygon\\rsd.cpp", 494);
                    fullPath = *(int *)((char *)names + myI * 4);
                    _splitpath(fullPath, (int)drive, (int)folderPart, (int)baseName, (int)extensionNow);
                    _makepath((int)filePathPointer, 0, 0, (int)baseName, (int)extensionNow);
                    ChangeFileDirectory((GraphicsLoadOptions *)((int)options + 64), (s8 *)folderPart, (u8 *)savedFolder);
                    curModel = LoadModel(options, (int)filePathPointer, graphics);
                    if (curModel) {
                        *(int *)((char *)*(int *)((char *)modelList + 4) + myI * 4) = curModel;
                    }
                    ChangeFileDirectory((GraphicsLoadOptions *)((int)options + 64), (s8 *)savedFolder, 0);
                    FreeMemory((int)filePathPointer, "C:\\lib\\src\\polygon\\rsd.cpp", 519);
                    FreeMemory((int)drive, "C:\\lib\\src\\polygon\\rsd.cpp", 520);
                    FreeMemory((int)folderPart, "C:\\lib\\src\\polygon\\rsd.cpp", 521);
                    FreeMemory((int)baseName, "C:\\lib\\src\\polygon\\rsd.cpp", 522);
                    FreeMemory((int)extensionNow, "C:\\lib\\src\\polygon\\rsd.cpp", 523);
                } else {
                    curModel = LoadModel(options, *(int *)((char *)names + myI * 4), graphics);
                    if (curModel) {
                        *(int *)((char *)*(int *)((char *)modelList + 4) + myI * 4) = curModel;
                    }
                }
            }
        }
        if (request->searchesFolder) {
            FreeDirectoryList(myFoundFiles);
            FreeMemory(names, "C:\\lib\\src\\polygon\\rsd.cpp", 541);
        }
    }
    return modelList;
}

/* WHAT IT DOES: Shows or hides all models of a list.
 * HOW: Sets the switch of each model.
 * Entry: 1 to show, 0 to hide; the list.
 * Exit: nothing. */
/* @implements 0x006746DD ff7 ShowModelList */
void ShowModelList(int isShown, ModelList *modelList)
{
    int i;
    ShownModel *model;

    if (modelList) {
        for (i = 0; i < modelList->modelCount; i++) {
            model = (ShownModel *)modelList->models[i];
            ShowModel(isShown, model);
        }
    }
}

/* WHAT IT DOES: Makes the camera matrix the world matrix of all models of a list.
 * HOW: Goes through the list.
 * Entry: the list, the graphics record.
 * Exit: nothing. */
/* @implements 0x0067472A ff7 GiveModelListCameraMatrix */
void GiveModelListCameraMatrix(ModelList *modelList, GraphicsState *graphics)
{
    int i;

    if (modelList) {
        for (i = 0; i < modelList->modelCount; i++) {
            GiveModelCameraMatrix((int *)modelList->models[i], graphics);
        }
    }
}

/* WHAT IT DOES: Sets one world matrix for all models of a list.
 * HOW: Goes through the list.
 * Entry: the matrix, the list, the graphics record.
 * Exit: nothing. */
/* @implements 0x0067476F ff7 SetModelListMatrix */
void SetModelListMatrix(int matrix, ModelList *modelList, GraphicsState *graphics)
{
    int i;

    if (modelList) {
        for (i = 0; i < modelList->modelCount; i++) {
            SetModelMatrix(matrix, (int *)modelList->models[i], graphics);
        }
    }
}

/* WHAT IT DOES: Calls a routine for the polygon set of every model of a list.
 * HOW: The routine gets the value that is handed on and the polygon set.
 * Entry: the value to hand on, the routine, the list.
 * Exit: nothing. */
/* @implements 0x006747B8 ff7 ForEachModelInList */
void ForEachModelInList(int passedValue, int routine, ModelList *modelList)
{
    int i;

    if (modelList) {
        for (i = 0; i < modelList->modelCount; i++) {
            ((int (*)(int, int))routine)(passedValue, *(int *)((char *)modelList->models[i] + 4));
        }
    }
}
