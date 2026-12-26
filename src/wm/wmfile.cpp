#include "game.h"

/* WHAT IT DOES: Tells whether a texture of the overworld is one of the 22 that change with
 *      time.
 * HOW: Goes through their list. Their pictures come from the moving textures and are not loaded
 *      or freed by themselves.
 * Entry: the number of the texture.
 * Exit: 1 or 0. */
/* @implements 0x0074F490 ff7 IsMovingTextureNumber */
int IsMovingTextureNumber(int texture)
{
    int i;

    for (i = 0; i < 22; i++) {
        if (texturesNotLoaded[i] == texture) {
            return 1;
        }
    }
    return 0;
}

/* WHAT IT DOES: Reads a file of the world map from its archive.
 * HOW: Takes only the name and the ending of the path and looks for them in archive 5.
 * Entry: the name, the size, where the data goes, and a number that is not used.
 * Exit: 0 when it was read, 1 when there is no such file. */
/* @implements 0x0074F4CB ff7 ReadWorldArchiveFile */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int ReadWorldArchiveFile(char *path, int size, int target, int unusedNumber)
{
    int drive;
    int folder[64];
    int ending[64];
    void *theArchiveFile;
    int fileName[64];

    _splitpath((int)path, (int)&drive, (int)folder, (int)fileName, (int)ending);
    strcat((char *)fileName, (const char *)ending);
    theArchiveFile = (void *)FindArchiveFile((char *)fileName, 5);
    if (theArchiveFile) {
        ReadArchiveFile(theArchiveFile, 5, target, size);
        return 0;
    }
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Reads a part of a file of the world map.
 * HOW: Opens it, goes to the start, reads and closes it. Nothing calls it.
 * Entry: the name, the start, the size, where the data goes, and a number that is not used.
 * Exit: 0 when it was read, 1 when the file could not be opened. */
/* @implements 0x0074F57D ff7 ReadWorldFile */
int ReadWorldFile(void *fileName, int start, int size, MemoryBlock *target, int unusedNumber)
{
    int file;

    file = 0;
    file = (int)OpenGameFile(0, fileName);
    if (file) {
        SeekGameFile((GameFile *)file, start);
        ReadGameFile(size, (int)target, (GameFile *)file);
        CloseGameFile((void *)file);
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Loads the models for a set of the world map.
 * HOW: Frees the older set first. The set says which table of models is used: 0 the start of
 *      the story, 1 to 8 later parts, 9 and 10 only the ship and the cannon, 11 under water, 12
 *      the snowfield. For each model it loads the skeleton and all animations and makes them as
 *      large as the table says. Only the chocobo gets the light of the figures. The barrier is
 *      mixed with what lies behind it.
 * Entry: the set, 0 to 12.
 * Exit: nothing. */
/* @implements 0x0074F5DC ff7 LoadWorldModels */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void LoadWorldModels(int mapSet)
{
    int skeletonFlags;
    int myOptions[12];
    SceneLights *theLights;
    int ownNotUsed;
    int scaleNow;
    int unusedWord;
    int animationOptionsNow;
    int thisFromArchive;
    int archiveNumberKept;
    int thisNameRoutine;
    int spareUsed[2];
    int myMoreFlags;
    int notUsed[6];
    Skeleton *skeleton;
    int myJ;
    int i;
    int thisConvertedName[50];
    SkeletonAnimation *animationPointer;
    GraphicsState *graphics;
    u8 texturePath[256];
    int skeletonName[64];
    int ownBaseName[50];

    graphics = GetGraphicsState();
    i = 0;
    myJ = 0;
    if (worldModelCount) {
        FreeWorldModels();
    }
    switch (mapSet) {
    case 0:
        worldModelTable = (WorldModelEntry *)worldModelsSetZero;
        worldModelCount = 10;
        break;
    case 1:
        worldModelTable = (WorldModelEntry *)worldModelsSetOne;
        worldModelCount = 13;
        break;
    case 2:
        worldModelTable = (WorldModelEntry *)worldModelsSetTwo;
        worldModelCount = 13;
        break;
    case 3:
        worldModelTable = (WorldModelEntry *)worldModelsSetThree;
        worldModelCount = 13;
        break;
    case 4:
        worldModelTable = (WorldModelEntry *)worldModelsSetFour;
        worldModelCount = 13;
        break;
    case 5:
        worldModelTable = (WorldModelEntry *)worldModelsSetFive;
        worldModelCount = 13;
        break;
    case 6:
        worldModelTable = (WorldModelEntry *)worldModelsSetSix;
        worldModelCount = 13;
        break;
    case 7:
        worldModelTable = (WorldModelEntry *)worldModelsSetSeven;
        worldModelCount = 12;
        break;
    case 8:
        worldModelTable = (WorldModelEntry *)worldModelsSetEight;
        worldModelCount = 12;
        break;
    case 9:
    case 10:
        worldModelTable = (WorldModelEntry *)worldModelsShipAndCannon;
        worldModelCount = 2;
        break;
    case 11:
        worldModelTable = (WorldModelEntry *)worldModelsUnderwater;
        worldModelCount = 7;
        break;
    case 12:
        worldModelTable = (WorldModelEntry *)worldModelsSnowfield;
        worldModelCount = 3;
    }
    for (i = 0; i < worldModelCount; i++) {
        InitLoadOptions((GraphicsLoadOptions *)myOptions);
        thisFromArchive = 1;
        archiveNumberKept = 5;
        thisNameRoutine = 0;
        texturePath[0] = 0;
        strcpy((char *)skeletonName, (const char *)worldModelTable[i].skeletonFile);
        worldModelSlotParts[i].scale = (float)(u32)worldModelTable[i].size > 512.0f ? (float)(u32)worldModelTable[i].size / 512.0f : 1.0f;
        worldModelSlotParts[i].scale *= 15.2f;
        scaleNow = *(int *)((char *)worldModelSlotParts + i * 184 + 52);
        myOptions[0] = 0x2100000;
        if (mapSet == 11 && (i == 1 || (i == 2 || i == 4))) {
            myMoreFlags |= 1;
            myMoreFlags |= 2;
        }
        if (!strcmp((const char *)worldModelTable[i].name, (const char *)"choko")) {
            theLights = worldModelLight;
        } else {
            theLights = 0;
        }
        if (!strcmp((const char *)worldModelTable[i].name, (const char *)"barrier")) {
            SetLoadBlendMode(0, (GraphicsLoadOptions *)myOptions);
            worldModelSlotParts[i].isBlended = 1;
        } else {
            worldModelSlotParts[i].isBlended = 0;
        }
        skeletonFlags = 0;
        skeleton = (Skeleton *)LoadSkeletonText((int)&animationOptionsNow, skeletonFlags, (int)skeletonName);
        if (skeleton) {
            PrepareSkeleton((int)texturePath, (int)skeleton, (int)myOptions, (int)graphics);
            ShowSkeleton(1, (int)skeleton);
            worldModelSlotParts[i].skeleton = (int)skeleton;
            worldModelSlotParts[i].isDrawn = 0;
            InitModelPlacement((ModelPlacement *)(i * 184 + (int)worldModelSlotPlacements));
            worldModelSlotParts[i].animations = (int)AllocateMemory(worldModelTable[i].animationCount * 4, "C:\\FF7\\src\\wm\\wmfile.cpp", 277);
            worldModelSlotParts[i].animationCount = worldModelTable[i].animationCount;
            for (myJ = 0; myJ < worldModelTable[i].animationCount; myJ++) {
                RemoveFileExtension((void *)worldModelTable[i].animationFiles[myJ], (s8 *)ownBaseName);
                sprintf((int)thisConvertedName, (int)modelAnimationPattern, (int)ownBaseName, (int)modelAnimationEnding);
                if (ConvertAnimationText((PathBuffer *)worldModelTable[i].animationFiles[myJ], thisConvertedName)) {
                    animationPointer = LoadAnimation((GraphicsLoadOptions *)&animationOptionsNow, thisConvertedName);
                    if (animationPointer) {
                        *(int *)((char *)worldModelSlotParts[i].animations + myJ * 4) = (int)animationPointer;
                        ((int (*)(int, int))ScaleAnimation)(*(int *)((char *)worldModelSlotParts + i * 184 + 52), (int)animationPointer);
                    }
                }
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Loads the figure of the player with its animations.
 * HOW: Works like the loading of the other models, with one model from one of three tables. The
 *      figure gets the light for figures.
 * Entry: 0 Cloud, 1 Tifa, 2 Cid.
 * Exit: nothing. */
/* @implements 0x0074FC15 ff7 LoadWorldPlayerModel */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void LoadWorldPlayerModel(int figure)
{
    int skeletonFlags;
    int myOptions[12];
    SceneLights *theLights;
    int spareUsed;
    int scaleNow;
    int unusedWord;
    int animationOptionsNow;
    int thisFromArchive;
    int archiveNumberKept;
    int thisNameRoutine;
    int notUsed[9];
    Skeleton *skeleton;
    int myJ;
    int i;
    int thisConvertedName[50];
    SkeletonAnimation *animationPointer;
    GraphicsState *graphics;
    u8 texturePath[256];
    int skeletonName[64];
    int ownBaseName[50];

    graphics = GetGraphicsState();
    i = 0;
    myJ = 0;
    if (worldPlayerModelCount) {
        FreeWorldPlayerModel();
    }
    switch (figure) {
    case 0:
        worldPlayerModelTable = (WorldPlayerModelEntry *)worldModelOfCloud;
        worldPlayerModelCount = 1;
        break;
    case 1:
        worldPlayerModelTable = (WorldPlayerModelEntry *)worldModelOfTifa;
        worldPlayerModelCount = 1;
        break;
    case 2:
        worldPlayerModelTable = (WorldPlayerModelEntry *)worldModelOfCid;
        worldPlayerModelCount = 1;
    }
    for (i = 0; i < worldPlayerModelCount; i++) {
        InitLoadOptions((GraphicsLoadOptions *)myOptions);
        thisFromArchive = 1;
        archiveNumberKept = 5;
        thisNameRoutine = 0;
        texturePath[0] = 0;
        strcpy((char *)skeletonName, (const char *)worldPlayerModelTable[i].skeletonFile);
        playerModelSlotParts[i].scale = (float)(u32)worldPlayerModelTable[i].size > 512.0f ? (float)(u32)worldPlayerModelTable[i].size / 512.0f : 1.0f;
        playerModelSlotParts[i].scale *= 15.2f;
        scaleNow = *(int *)((char *)playerModelSlotParts + i * 184 + 52);
        playerModelSlotParts[i].isBlended = 0;
        myOptions[0] = 0x2100000;
        theLights = worldModelLight;
        skeletonFlags = 0;
        skeleton = (Skeleton *)LoadSkeletonText((int)&animationOptionsNow, skeletonFlags, (int)skeletonName);
        if (skeleton) {
            PrepareSkeleton((int)texturePath, (int)skeleton, (int)myOptions, (int)graphics);
            ShowSkeleton(1, (int)skeleton);
            playerModelSlotParts[i].skeleton = (int)skeleton;
            playerModelSlotParts[i].isDrawn = 0;
            InitModelPlacement((ModelPlacement *)(i * 184 + (int)playerModelSlotPlacement));
            playerModelSlotParts[i].animations = (int)AllocateMemory(worldPlayerModelTable[i].animationCount * 4, "C:\\FF7\\src\\wm\\wmfile.cpp", 410);
            playerModelSlotParts[i].animationCount = worldPlayerModelTable[i].animationCount;
            for (myJ = 0; myJ < worldPlayerModelTable[i].animationCount; myJ++) {
                RemoveFileExtension((void *)worldPlayerModelTable[i].animationFiles[myJ], (s8 *)ownBaseName);
                sprintf((int)thisConvertedName, (int)playerAnimationPattern, (int)ownBaseName, (int)playerAnimationEnding);
                if (ConvertAnimationText((PathBuffer *)worldPlayerModelTable[i].animationFiles[myJ], thisConvertedName)) {
                    animationPointer = LoadAnimation((GraphicsLoadOptions *)&animationOptionsNow, thisConvertedName);
                    if (animationPointer) {
                        *(int *)((char *)playerModelSlotParts[i].animations + myJ * 4) = (int)animationPointer;
                        ((int (*)(int, int))ScaleAnimation)(*(int *)((char *)playerModelSlotParts + i * 184 + 52), (int)animationPointer);
                    }
                }
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Gives the number of models that are loaded for the map.
 * HOW: The player's figure does not count.
 * Entry: nothing.
 * Exit: the number. */
/* @implements 0x00750090 ff7 GetWorldModelCount */
int GetWorldModelCount(void)
{
    return worldModelCount;
}

/* WHAT IT DOES: Frees the models of the map with their animations.
 * HOW: Frees the skeleton, each animation and the list of animations. The number of models
 *      stays.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075009A ff7 FreeWorldModels */
void FreeWorldModels(void)
{
    int animationNumber;
    int modelNumber;

    for (modelNumber = 0; modelNumber < worldModelCount; modelNumber++) {
        if (worldModelSlotParts[modelNumber].skeleton) {
            FreeSkeleton((Skeleton *)worldModelSlotParts[modelNumber].skeleton);
            worldModelSlotParts[modelNumber].skeleton = 0;
            for (animationNumber = 0; animationNumber < worldModelTable[modelNumber].animationCount; animationNumber++) {
                if (*(int *)((char *)worldModelSlotParts[modelNumber].animations + animationNumber * 4)) {
                    FreeAnimation(*(int *)((char *)worldModelSlotParts[modelNumber].animations + animationNumber * 4));
                    *(int *)((char *)worldModelSlotParts[modelNumber].animations + animationNumber * 4) = 0;
                }
            }
        }
        FreeMemory(worldModelSlotParts[modelNumber].animations, "C:\\FF7\\src\\wm\\wmfile.cpp", 466);
        worldModelSlotParts[modelNumber].animations = 0;
        worldModelSlotParts[modelNumber].isDrawn = 0;
    }
}

/* WHAT IT DOES: Frees the figure of the player with its animations.
 * HOW: Frees the skeleton, each animation and the list of animations.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007501CD ff7 FreeWorldPlayerModel */
void FreeWorldPlayerModel(void)
{
    int animationNumber;
    int modelNumber;

    for (modelNumber = 0; modelNumber < worldPlayerModelCount; modelNumber++) {
        if (playerModelSlotParts[modelNumber].skeleton) {
            FreeSkeleton((Skeleton *)playerModelSlotParts[modelNumber].skeleton);
            playerModelSlotParts[modelNumber].skeleton = 0;
            for (animationNumber = 0; animationNumber < worldPlayerModelTable[modelNumber].animationCount; animationNumber++) {
                if (*(int *)((char *)playerModelSlotParts[modelNumber].animations + animationNumber * 4)) {
                    FreeAnimation(*(int *)((char *)playerModelSlotParts[modelNumber].animations + animationNumber * 4));
                    *(int *)((char *)playerModelSlotParts[modelNumber].animations + animationNumber * 4) = 0;
                }
            }
        }
        FreeMemory(playerModelSlotParts[modelNumber].animations, "C:\\FF7\\src\\wm\\wmfile.cpp", 490);
        playerModelSlotParts[modelNumber].animations = 0;
        playerModelSlotParts[modelNumber].isDrawn = 0;
    }
}

/* WHAT IT DOES: Gives the kind of map that belongs to a set of models.
 * HOW: Sets 0 and 9 are the overworld at the start, sets 1 to 8 and 10 the overworld later,
 *      which adds 128 for another picture of the map. Set 11 is under water, set 12 the
 *      snowfield.
 * Entry: the set.
 * Exit: 0, 128, 2 or 3; not defined for other sets. */
/* @implements 0x00750300 ff7 GetMapKindOfSet */
int GetMapKindOfSet(int mapSet)
{
    int mapKind;

    switch (mapSet) {
    case 0:
    case 9:
        mapKind = 0;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
        mapKind = 128;
        break;
    case 11:
        mapKind = 2;
        break;
    case 12:
        mapKind = 3;
    }
    return mapKind;
}

/* WHAT IT DOES: Loads pictures, textures, lights and models for a set of the world map.
 * HOW: Pictures, textures and lights are only loaded when the kind of map changes; the models
 *      are loaded each time.
 * Entry: the set, 0 to 12.
 * Exit: nothing. */
/* @implements 0x00750376 ff7 LoadWorldGraphics */
void LoadWorldGraphics(int mapSet)
{
    int notUsed;
    int mapKind;
    GraphicsState *oneGraphics;
    int unusedToo;

    unusedToo = 0;
    notUsed = 0;
    mapKind = GetMapKindOfSet(mapSet);
    oneGraphics = GetGraphicsState();
    SetSourceConversion(0);
    if (loadedWorldMapKind != (mapKind & 0xf)) {
        if (worldTextureCount) {
            FreeWorldPictures();
        }
        loadedWorldMapKind = mapKind & 0xf;
        LoadWorldPictures(mapKind);
        if (worldGroundLight) {
            FreeWorldGroundLight();
        }
        worldGroundLight = CreateWorldGroundLight(mapKind & 0xf);
        if (worldModelLight) {
            FreeWorldModelLight();
        }
        worldModelLight = CreateWorldModelLight(mapKind & 0xf);
    }
    LoadWorldModels(mapSet);
}

/* WHAT IT DOES: Loads the textures of the ground for a kind of map.
 * HOW: The overworld has 282, the sea floor 8 and the snowfield 4. For the overworld the 108
 *      pictures of the moving textures follow; the first picture of each, one in eight for the
 *      first 40 pictures and one in four after them, is put in the place of its texture. For
 *      the snowfield the two pictures of falling snow follow. Also chooses the routine for the
 *      fog of this kind of map.
 * Entry: the kind of map: 0, 2 or 3.
 * Exit: nothing. */
/* @implements 0x00750433 ff7 LoadWorldTextures */
void LoadWorldTextures(int mapKind)
{
    int optionsUsed[9];
    int folder;
    int thisUnused;
    int stateFlags;
    int unused[5];
    int isArchived;
    int curArchiveNumber;
    int nameRoutine;
    int unusedUsed[9];
    int movingTexture;
    u32 iCur;
    int isFirst;
    int *thisFileNames;
    GraphicsState *oneGraphics;

    thisFileNames = 0;
    oneGraphics = GetGraphicsState();
    isFirst = 0;
    movingTexture = 0;
    InitBlendLoadOptions(4, (GraphicsLoadOptions *)optionsUsed);
    isArchived = 1;
    curArchiveNumber = 5;
    nameRoutine = 0;
    switch (mapKind) {
    case 0:
        mapKindNumber = 143;
        worldTextureCount = 282;
        thisFileNames = (int *)overworldTextureFiles;
        worldTextureOrigins = (WorldTextureOrigin *)overworldTextureOrigins;
        folder = (int)overworldTextureFolder;
        worldDrawRoutine = (int)DrawOverworld;
        break;
    case 2:
        mapKindNumber = 7;
        worldTextureCount = 8;
        thisFileNames = (int *)underwaterTextureFiles;
        worldTextureOrigins = (WorldTextureOrigin *)underwaterTextureOrigins;
        folder = (int)underwaterTextureFolder;
        worldDrawRoutine = (int)DrawUnderwaterMap;
        break;
    case 3:
        mapKindNumber = 5;
        worldTextureCount = 4;
        thisFileNames = (int *)snowfieldTextureFiles;
        worldTextureOrigins = (WorldTextureOrigin *)snowfieldTextureOrigins;
        folder = (int)snowfieldTextureFolder;
        worldDrawRoutine = (int)DrawSnowfield;
    }
    stateFlags |= 2;
    SetLoadBlendMode(4, (GraphicsLoadOptions *)optionsUsed);
    for (iCur = 0; iCur < worldTextureCount; iCur++) {
        if (!IsMovingTextureNumber(iCur)) {
            worldTextures[iCur] = (int)CreateSprite(1, 6, (GraphicsLoadOptions *)optionsUsed, (char *)thisFileNames[iCur], (SoftwareRenderer *)oneGraphics->spriteKit);
        }
    }
    if (!mapKind && worldTextureCount) {
        thisFileNames = (int *)movingTextureFiles;
        folder = (int)movingTextureFolder;
        stateFlags |= 2;
        SetLoadBlendMode(4, (GraphicsLoadOptions *)optionsUsed);
        for (iCur = 0; iCur < 108; iCur++) {
            isFirst = 0;
            if (iCur < 40 && iCur % 8) {
                isFirst = 0;
            } else if (iCur >= 40 && iCur % 4) {
                isFirst = 0;
            } else {
                isFirst = 1;
            }
            movingTexturePictures[iCur] = (int)CreateSprite(1, 6, (GraphicsLoadOptions *)optionsUsed, (char *)thisFileNames[iCur], (SoftwareRenderer *)oneGraphics->spriteKit);
            if (isFirst) {
                worldTextures[movingTextureNumbers[movingTexture]] = movingTexturePictures[iCur];
                movingTexture++;
            }
        }
    } else if (mapKind == 3) {
        InitBlendLoadOptions(4, (GraphicsLoadOptions *)optionsUsed);
        isArchived = 1;
        curArchiveNumber = 5;
        nameRoutine = 0;
        folder = (int)fallingSnowFolder;
        SetLoadBlendMode(1, (GraphicsLoadOptions *)optionsUsed);
        for (iCur = 0; iCur < 2; iCur++) {
            snowLists[iCur] = (int)(CreateSprite(1, 12, (GraphicsLoadOptions *)optionsUsed, !iCur ? "snow4.tim" : "snow5.tim", (SoftwareRenderer *)oneGraphics->spriteKit));
        }
    }
}

/* WHAT IT DOES: Loads the pictures of the world map that are not ground: maps, shadow, effects,
 *      clouds and the great snake.
 * HOW: The effects are loaded four times, once for each way of blending. There is no shadow
 *      under water. The colour of the sky, the clouds, the meteor and the great snake are only
 *      loaded for the overworld. Then loads the textures of the ground.
 * Entry: the kind of map; 128 more takes the later picture of the map.
 * Exit: nothing. */
/* @implements 0x00750785 ff7 LoadWorldPictures */
void LoadWorldPictures(int mapKind)
{
    int name;
    int optionsKept[9];
    int folder;
    int unusedValue;
    int stateFlags;
    int thisUnused[5];
    int isArchived;
    int archiveHere;
    int nameRoutineHere;
    int unused[8];
    int pictureFlagsUsed;
    int blendWay;
    GraphicsState *oneGraphics;

    oneGraphics = GetGraphicsState();
    InitBlendLoadOptions(4, (GraphicsLoadOptions *)optionsKept);
    isArchived = 1;
    archiveHere = 5;
    nameRoutineHere = 0;
    folder = (int)worldPictureFolder;
    blendWay = 0;
    SetLoadBlendMode(blendWay, (GraphicsLoadOptions *)optionsKept);
    if (mapKind & 0x80) {
        name = (int)"midlmap2.tim";
        mapKind &= 0xf;
    } else {
        name = (int)"midlmap.tim";
    }
    worldMapPicture = CreateSprite(1, 12, (GraphicsLoadOptions *)optionsKept, (char *)name, (SoftwareRenderer *)oneGraphics->spriteKit);
    name = (int)"radar.tim";
    radarPicture = CreateSprite(1, 12, (GraphicsLoadOptions *)optionsKept, (char *)name, (SoftwareRenderer *)oneGraphics->spriteKit);
    name = (int)"map.tim";
    radarMarkers = CreateSprite(1, 12, (GraphicsLoadOptions *)optionsKept, (char *)name, (SoftwareRenderer *)oneGraphics->spriteKit);
    pictureFlagsUsed |= 0x4000;
    worldFadeLists[0] = (int)CreateSprite(1, 8, (GraphicsLoadOptions *)optionsKept, 0, (SoftwareRenderer *)oneGraphics->spriteKit);
    pictureFlagsUsed &= ~0x4000;
    stateFlags |= 2;
    SetLoadBlendMode(1, (GraphicsLoadOptions *)optionsKept);
    radarViewCone = CreateSprite(1, 2, (GraphicsLoadOptions *)optionsKept, 0, (SoftwareRenderer *)oneGraphics->spriteKit);
    if (mapKind != 2) {
        name = (int)"shadow.tim";
        SetLoadBlendMode(0, (GraphicsLoadOptions *)optionsKept);
        worldShadowPicture = CreateSprite(1, 12, (GraphicsLoadOptions *)optionsKept, (char *)name, (SoftwareRenderer *)oneGraphics->spriteKit);
    }
    name = (int)"dfx.tim";
    SetLoadBlendMode(0, (GraphicsLoadOptions *)optionsKept);
    worldEffectListMixed = CreateSprite(1, 12, (GraphicsLoadOptions *)optionsKept, (char *)name, (SoftwareRenderer *)oneGraphics->spriteKit);
    name = (int)"dfx.tim";
    SetLoadBlendMode(1, (GraphicsLoadOptions *)optionsKept);
    worldEffectListAdded = CreateSprite(1, 12, (GraphicsLoadOptions *)optionsKept, (char *)name, (SoftwareRenderer *)oneGraphics->spriteKit);
    name = (int)"dfx.tim";
    SetLoadBlendMode(2, (GraphicsLoadOptions *)optionsKept);
    worldEffectListTaken = CreateSprite(1, 12, (GraphicsLoadOptions *)optionsKept, (char *)name, (SoftwareRenderer *)oneGraphics->spriteKit);
    name = (int)"dfx.tim";
    SetLoadBlendMode(3, (GraphicsLoadOptions *)optionsKept);
    worldEffectListQuarter = CreateSprite(1, 12, (GraphicsLoadOptions *)optionsKept, (char *)name, (SoftwareRenderer *)oneGraphics->spriteKit);
    if (!mapKind) {
        name = (int)"midg.tim";
        SetLoadBlendMode(4, (GraphicsLoadOptions *)optionsKept);
        midgarZolomList = CreateSprite(1, 12, (GraphicsLoadOptions *)optionsKept, (char *)name, (SoftwareRenderer *)oneGraphics->spriteKit);
        worldSkyList = CreateSprite(1, 10, (GraphicsLoadOptions *)optionsKept, 0, (SoftwareRenderer *)oneGraphics->spriteKit);
        name = (int)"wm_kumo.tim";
        SetLoadBlendMode(1, (GraphicsLoadOptions *)optionsKept);
        worldCloudList = CreateSprite(1, 12, (GraphicsLoadOptions *)optionsKept, (char *)name, (SoftwareRenderer *)oneGraphics->spriteKit);
        name = (int)"meteo.tim";
        worldMeteorList = CreateSprite(1, 12, (GraphicsLoadOptions *)optionsKept, (char *)name, (SoftwareRenderer *)oneGraphics->spriteKit);
    }
    LoadWorldTextures(mapKind);
}

/* WHAT IT DOES: Frees all pictures and textures of the world map.
 * HOW: The number of textures tells which kind of map is loaded: 282 the overworld, 4 the
 *      snowfield. The places of the moving textures are only cleared, as their pictures are
 *      freed on their own.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00750AD1 ff7 FreeWorldPictures */
void FreeWorldPictures(void)
{
    u32 i;

    FreeSpriteAt((int *)&worldMapPicture);
    FreeSpriteAt((int *)&radarPicture);
    FreeSpriteAt((int *)&radarViewCone);
    FreeSpriteAt((int *)&worldShadowPicture);
    FreeSpriteAt((int *)&worldEffectListMixed);
    FreeSpriteAt((int *)&worldEffectListAdded);
    FreeSpriteAt((int *)&worldEffectListTaken);
    FreeSpriteAt((int *)&worldEffectListQuarter);
    FreeSpriteAt((int *)&radarMarkers);
    FreeSpriteAt(&worldFadeLists[0]);
    for (i = 0; i < worldTextureCount; i++) {
        if (!IsMovingTextureNumber(i)) {
            if (worldTextures[i]) {
                FreeSpriteAt((int *)((int)&worldTextures[0] + i * 4));
            }
        } else {
            worldTextures[i] = 0;
        }
    }
    if (worldTextureCount == 282) {
        for (i = 0; i < 108; i++) {
            if (movingTexturePictures[i]) {
                FreeSpriteAt((int *)((int)&movingTexturePictures[0] + i * 4));
            }
        }
        FreeSpriteAt((int *)&midgarZolomList);
        FreeSpriteAt((int *)&worldSkyList);
        FreeSpriteAt((int *)&worldCloudList);
        FreeSpriteAt((int *)&worldMeteorList);
    } else if (worldTextureCount == 4) {
        for (i = 0; i < 2; i++) {
            if (snowLists[i]) {
                FreeSpriteAt((int *)((int)&snowLists[0] + i * 4));
            }
        }
    }
    worldTextureCount = 0;
    mapKindNumber = worldTextureCount;
}

/* WHAT IT DOES: Reads a whole packed file and unpacks it.
 * HOW: Calls a routine after that when one is given. Nothing calls it.
 * Entry: the name, a number that is not used, where the data goes, and the routine or 0.
 * Exit: the size of the packed file. */
/* @implements 0x00750C8D ff7 ReadPackedWorldFile */
int ReadPackedWorldFile(void *fileName, int unusedNumber, u8 *target, int afterwards)
{
    MemoryBlock *packed;
    int size;

    packed = LoadWholeFile(&size, (char *)fileName);
    if (packed) {
        UnpackLzss((u8 *)packed, target);
        if (afterwards) {
            ((int (*)())afterwards)();
        }
        FreeMemory((int)packed, "C:\\FF7\\src\\wm\\wmfile.cpp", 920);
    }
    return size;
}

/* WHAT IT DOES: Says that no models are loaded.
 * HOW: Clears both numbers and frees nothing. Nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00750CE2 ff7 ResetWorldModelCounts */
void ResetWorldModelCounts(void)
{
    worldPlayerModelCount = 0;
    worldModelCount = worldPlayerModelCount;
}
