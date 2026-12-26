#include "game.h"

/* WHAT IT DOES: Takes memory for the lists that a field's tile section is unpacked into.
 * HOW: Takes room for 3000 small tiles, 3000 large tiles, 3000 pairs of state bytes and 2500
 *      runs, each only when it is not there yet, and sets both counts to 0. Nothing is known to
 *      call it.
 * Entry: nothing.
 * Exit: 1, or 0 when there is no memory. */
/* @implements 0x00620700 ff7 AllocFieldTileLists */
int AllocFieldTileLists(void)
{
    if (!smallTiles) {
        smallTiles = AllocateMemory(0xbb80, "C:\\FF7\\field\\src\\ad_data.cpp", 96);
    }
    if (!smallTiles) {
        return 0;
    }
    if (!largeTiles) {
        largeTiles = AllocateMemory(0xea60, "C:\\FF7\\field\\src\\ad_data.cpp", 100);
    }
    if (!largeTiles) {
        return 0;
    }
    if (!tileStates) {
        tileStates = AllocateMemory(0x1770, "C:\\FF7\\field\\src\\ad_data.cpp", 104);
    }
    if (!tileStates) {
        return 0;
    }
    if (!tileRuns) {
        tileRuns = AllocateMemory(0xea60, "C:\\FF7\\field\\src\\ad_data.cpp", 108);
    }
    if (!tileRuns) {
        return 0;
    }
    smallTileCount = 0;
    largeTileCount = 0;
    return 1;
}

/* WHAT IT DOES: Gives back the lists that a field's tile section is unpacked into.
 * HOW: Frees the small tiles, the large tiles, the state bytes and the runs, each when it is
 *      there.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006207DB ff7 FreeFieldTileLists */
void FreeFieldTileLists(void)
{
    if (smallTiles) {
        FreeMemory((int)smallTiles, "C:\\FF7\\field\\src\\ad_data.cpp", 123);
        smallTiles = 0;
    }
    if (largeTiles) {
        FreeMemory((int)largeTiles, "C:\\FF7\\field\\src\\ad_data.cpp", 128);
        largeTiles = 0;
    }
    if (tileStates) {
        FreeMemory((int)tileStates, "C:\\FF7\\field\\src\\ad_data.cpp", 133);
        tileStates = 0;
    }
    if (tileRuns) {
        FreeMemory((int)tileRuns, "C:\\FF7\\field\\src\\ad_data.cpp", 139);
        tileRuns = 0;
    }
}

/* WHAT IT DOES: Finds the first and the last texture page that the mixed tiles of the third
 *      layer use.
 * HOW: Looks through all tiles of the layer; only pages from 15 on hold mixed tiles. Without a
 *      third layer the first page is 255 and the last 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0062088B ff7 FindLayer3MixedPages */
void FindLayer3MixedPages(void)
{
    int tile;

    layer3FirstPage = 255;
    layer3LastPage = 0;
    if (layer3Loaded) {
        for (tile = 0; tile < layer3TileCount; tile++) {
            if (layer3Tiles[tile].blendPage >= 15) {
                if (layer3FirstPage > layer3Tiles[tile].blendPage) {
                    layer3FirstPage = layer3Tiles[tile].blendPage;
                }
                if (layer3LastPage < layer3Tiles[tile].blendPage) {
                    layer3LastPage = layer3Tiles[tile].blendPage;
                }
            }
        }
    }
}

/* WHAT IT DOES: Finds the first and the last texture page of the first layer, for the driver
 *      that needs its own pages.
 * HOW: Works only with that driver, and only for a field that has a first layer and no third
 *      one; otherwise the first page is 255 and the last 0. The search starts at tile 1 and
 *      leaves tile 0 out. Nothing is known to call it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00620976 ff7 FindLayer1Pages */
void FindLayer1Pages(void)
{
    int tile;

    if (!fieldDriverKind) {
    } else {
        layer1FirstPage = 255;
        layer1LastPage = 0;
        if (!layer3Loaded && layer1Loaded) {
            for (tile = 1; tile < layer1TileCount; tile++) {
                if (layer1FirstPage > *(u16 *)((char *)layer1Tiles + tile * 4188 + 0x1056)) {
                    layer1FirstPage = *(u16 *)((char *)layer1Tiles + tile * 4188 + 0x1056);
                }
                if (layer1LastPage < *(u16 *)((char *)layer1Tiles + tile * 4188 + 0x1056)) {
                    layer1LastPage = *(u16 *)((char *)layer1Tiles + tile * 4188 + 0x1056);
                }
            }
        }
    }
}

/* WHAT IT DOES: Tells whether a texture page belongs to the first layer, for the driver that
 *      needs its own pages.
 * HOW: Compares it with the first and the last page that were found. Nothing is known to call
 *      it.
 * Entry: the number of the page.
 * Exit: 1 when it does, else 0; always 0 with other drivers. */
/* @implements 0x00620A5F ff7 IsLayer1Page */
int IsLayer1Page(int page)
{
    if (!fieldDriverKind) {
        return 0;
    }
    if (page >= layer1FirstPage && page <= layer1LastPage) {
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Gives back the lists of the order in which the tiles are drawn.
 * HOW: Frees the list of each of the four layers when it is there.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00620A90 ff7 FreeTileOrderLists */
void FreeTileOrderLists(void)
{
    if (layer1Order) {
        FreeMemory((int)layer1Order, "C:\\FF7\\field\\src\\ad_data.cpp", 194);
        layer1Order = 0;
    }
    if (layer2Order) {
        FreeMemory((int)layer2Order, "C:\\FF7\\field\\src\\ad_data.cpp", 199);
        layer2Order = 0;
    }
    if (layer4Order) {
        FreeMemory((int)layer4Order, "C:\\FF7\\field\\src\\ad_data.cpp", 204);
        layer4Order = 0;
    }
    if (layer3Order) {
        FreeMemory((int)layer3Order, "C:\\FF7\\field\\src\\ad_data.cpp", 209);
        layer3Order = 0;
    }
}

/* WHAT IT DOES: Builds the tiles of the background and drops the answer.
 * HOW: Calls BuildFieldTiles. Nothing is known to call it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00620B43 ff7 RebuildFieldTiles */
void RebuildFieldTiles(void)
{
    BuildFieldTiles();
}

/* WHAT IT DOES: Stores the folder the fields are read from.
 * HOW: Copies the text.
 * Entry: the folder.
 * Exit: nothing. */
/* @implements 0x00620B4D ff7 SetFieldFolder */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void SetFieldFolder(int folder)
{
    strcpy(fieldFolder, (const char *)folder);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Reads the names of all fields from the text file maplist.dir.
 * HOW: Reads the file of the field folder line by line, takes the line end off and keeps 32
 *      letters of each name. There is room for 1200 names. Nothing is known to call it.
 * Entry: nothing.
 * Exit: 1, or 0 when the file, the memory or the names are missing. */
/* @implements 0x00620B7B ff7 ReadFieldNameListFile */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int ReadFieldNameListFile(void)
{
    int listFile[1];
    u8 line[128];

    if (fieldNameList) {
        FreeMemory((int)fieldNameList, "C:\\FF7\\field\\src\\ad_data.cpp", 234);
        fieldNameList = 0;
    }
    strcpy((char *)line, (const char *)fieldFolder);
    strcat((char *)line, (const char *)"maplist.dir");
    listFile[0] = (int)OpenFieldDataFile((char *)line, "rb");
    if (!listFile[0]) {
        return 0;
    }
    fieldNameList = AllocateMemory(0x9600, "C:\\FF7\\field\\src\\ad_data.cpp", 245);
    if (!fieldNameList) {
        return 0;
    }
    fieldNameCount = 0;
    while (!(*(int *)((char *)listFile[0] + 12) & 0x10)) {
        line[0] = 0;
        fgets((int)line, 127, listFile[0]);
        if (strlen((const char *)line) && *(s8 *)((char *)listFile + strlen((const char *)line) + 3) == 10) {
            *(u8 *)((char *)listFile + strlen((const char *)line) + 3) = 0;
        }
        strncpy((int)fieldNameList + fieldNameCount * 32, (int)line, 32);
        fieldNameCount++;
    }
    CloseFieldDataFile((void *)listFile[0]);
    if (!fieldNameCount) {
        return 0;
    }
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Reads the names of all fields from the archive.
 * HOW: The file MAPLIST of archive 1 holds the number of names and then 32 letters for each.
 *      There is room for 1200 names.
 * Entry: nothing.
 * Exit: 1, or 0 when the file, the memory or the names are missing. */
/* @implements 0x00620D26 ff7 LoadFieldNameList */
int LoadFieldNameList(void)
{
    u16 *theListStart;
    u32 index;
    int notUsed;
    void *listFile;
    u16 *source;
    int listSize;

    if (fieldNameList) {
        FreeMemory((int)fieldNameList, "C:\\FF7\\field\\src\\ad_data.cpp", 300);
        fieldNameList = 0;
    }
    listFile = (void *)FindArchiveFile("MAPLIST", 1);
    if (listFile) {
        listSize = GetArchiveFileSize(listFile, 1);
        source = (u16 *)AllocateMemory(listSize, "C:\\FF7\\field\\src\\ad_data.cpp", 308);
        theListStart = source;
        if (!source) {
            return 0;
        }
        ReadArchiveFile(listFile, 1, (int)source, listSize);
    } else {
        return 0;
    }
    fieldNameList = AllocateMemory(0x9600, "C:\\FF7\\field\\src\\ad_data.cpp", 334);
    if (!fieldNameList) {
        return 0;
    }
    fieldNameCount = *source;
    if (!fieldNameCount) {
        FreeMemory((int)source, "C:\\FF7\\field\\src\\ad_data.cpp", 341);
        return 0;
    }
    source++;
    for (index = 0; index < fieldNameCount; index++) {
        strncpy((int)fieldNameList + index * 32, (int)source, 32);
        source += 16;
    }
    FreeMemory((int)theListStart, "C:\\FF7\\field\\src\\ad_data.cpp", 355);
    return 1;
}

/* WHAT IT DOES: Gives back the list of the fields' names.
 * HOW: Frees the memory when there is one and forgets it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00620E94 ff7 FreeFieldNameList */
void FreeFieldNameList(void)
{
    if (fieldNameList) {
        FreeMemory((int)fieldNameList, "C:\\FF7\\field\\src\\ad_data.cpp", 365);
        fieldNameList = 0;
    }
}

/* WHAT IT DOES: Copies the name of a field from the list of fields.
 * HOW: Copies 32 letters and puts a zero behind them.
 * Entry: the number of the field and the room for the name, 33 bytes.
 * Exit: 1, or 0 when there is no list or no such field. */
/* @implements 0x00620EC4 ff7 GetFieldName */
int GetFieldName(u16 field, PathBuffer *nameRoom)
{
    if (!fieldNameList || field >= fieldNameCount) {
        return 0;
    }
    strncpy((int)nameRoom, (int)fieldNameList + field * 32, 32);
    nameRoom->nameEnd = 0;
    return 1;
}

/* WHAT IT DOES: Finds the palettes in the loaded field file.
 * HOW: Takes section 3.
 * Entry: a path that is not used.
 * Exit: always 1. */
/* @implements 0x00620F15 ff7 FindFieldPaletteSection */
int FindFieldPaletteSection(int unusedPath)
{
    fieldPaletteSection = GetFieldSection(3);
    return 1;
}

/* WHAT IT DOES: Reads a single file into memory.
 * HOW: Frees the file that was read before, takes memory for the length and two bytes more,
 *      reads all and puts a zero behind it. Nothing is known to call it, and nothing else uses
 *      the memory.
 * Entry: the path of the file.
 * Exit: 1, or 0 when the file or the memory is missing. */
/* @implements 0x00620F2E ff7 ReadWholeFieldFile */
int ReadWholeFieldFile(int path)
{
    void *file;
    int length;

    file = OpenFieldDataFile((char *)path, "rb");
    if (!file) {
        return 0;
    }
    if (wholeFieldFile) {
        FreeMemory((int)wholeFieldFile, "C:\\FF7\\field\\src\\ad_data.cpp", 433);
        wholeFieldFile = 0;
    }
    length = GetFileLength(file);
    wholeFieldFile = AllocateMemory(length + 2, "C:\\FF7\\field\\src\\ad_data.cpp", 439);
    if (!wholeFieldFile) {
        return 0;
    }
    ReadFileBytes(file, (int)wholeFieldFile, length);
    *(u8 *)((char *)wholeFieldFile + length) = 0;
    CloseFieldDataFile(file);
    return 1;
}

/* WHAT IT DOES: Takes the camera out of the loaded field file.
 * HOW: Takes section 1, copies the shift and the three axes into the camera that is used, keeps
 *      a second copy for the time after a movie, and sets the distance of the screen.
 * Entry: a path that is not used.
 * Exit: always 1. */
/* @implements 0x00620FF3 ff7 LoadFieldCamera */
int LoadFieldCamera(int unusedPath)
{
    u16 column;
    u16 row;

    fieldCameraSection = GetFieldSection(1);
    activeCamera = fieldCameraSection;
    for (row = 0; row < 3; row++) {
        fieldCameraOffset[row] = *(int *)((char *)activeCamera + row * 4 + 20);
        for (column = 0; column < 3; column++) {
            *(s16 *)((char *)fieldCamera + row * 6 + column * 2) = *(s16 *)((char *)activeCamera + row * 6 + column * 2);
        }
    }
    *(Block30 *)savedFieldCamera = *(Block30 *)fieldCamera;
    PsxSetGeomScreen(activeCamera->driftOrDistance);
    return 1;
}

/* WHAT IT DOES: Finds the battle tables in the loaded field file.
 * HOW: Takes section 6.
 * Entry: a path that is not used.
 * Exit: always 1. */
/* @implements 0x006210F2 ff7 FindFieldEncounterSection */
int FindFieldEncounterSection(int unusedPath)
{
    fieldEncounterSection = GetFieldSection(6);
    encounterTables = (s16 *)fieldEncounterSection;
    return 1;
}

/* WHAT IT DOES: Finds the tiles in the loaded field file.
 * HOW: Takes section 5 and frees the lists that tiles were unpacked into.
 * Entry: a path that is not used.
 * Exit: always 1. */
/* @implements 0x00621115 ff7 FindFieldTileSection */
int FindFieldTileSection(int unusedPath)
{
    fieldTileSection = GetFieldSection(5);
    FreeFieldTileLists();
    return 1;
}

/* WHAT IT DOES: Finds the exits, triggers and camera limits in the loaded field file.
 * HOW: Takes section 7.
 * Entry: a path that is not used.
 * Exit: always 1. */
/* @implements 0x00621133 ff7 FindFieldTriggerSection */
int FindFieldTriggerSection(int unusedPath)
{
    fieldTriggerSection = GetFieldSection(7);
    fieldTriggers = fieldTriggerSection;
    return 1;
}

/* WHAT IT DOES: Finds the walkmesh in the loaded field file.
 * HOW: Takes section 4.
 * Entry: a path that is not used.
 * Exit: always 1. */
/* @implements 0x00621156 ff7 FindFieldWalkmeshSection */
int FindFieldWalkmeshSection(int unusedPath)
{
    walkmeshSection = (u16 *)GetFieldSection(4);
    return 1;
}

/* WHAT IT DOES: Gives back the unpacked field file and the list of the field's models.
 * HOW: Calls the two routines that free them.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0062116F ff7 FreeFieldFileAndModelList */
void FreeFieldFileAndModelList(void)
{
    FreeFieldFile();
    FreeFieldModelList();
}

/* WHAT IT DOES: Finds every section of the loaded field that is needed to run it.
 * HOW: Still builds the path of the single file each section once was, but the sections come
 *      out of the one unpacked file. Finds the palettes, tiles, triggers, camera, battles and
 *      walkmesh and reads the list of models. Marks the tiles as ready made. The endings .ate,
 *      .bsx and .sta are never used.
 * Entry: nothing.
 * Exit: 1, or 0 when the field has no name or a section fails; fieldSectionsFound is 1 only
 *        when all went well. */
/* @implements 0x0062117E ff7 FindFieldSections */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int FindFieldSections(void)
{
    int thePath[64];
    int walkmeshEndingNow;
    int myTileEnding;
    int fieldEndingHere;
    int unusedEnding;
    int imageEndingNow;
    int myReadyEnding;
    int thisNameText[32];
    int baseText[65];
    int curInfEnding;
    int modelEnding;
    int singleModelEnding;
    int coloursEndingHere;
    int cameraEnding;
    int encEnding;
    int slash;
    int staEnding;

    imageEndingNow = (int)".mim";
    myTileEnding = (int)".map";
    walkmeshEndingNow = (int)".id";
    cameraEnding = (int)".ca";
    fieldEndingHere = (int)".ate";
    unusedEnding = (int)".bsx";
    staEnding = (int)".sta";
    curInfEnding = (int)".inf";
    encEnding = (int)".enc";
    singleModelEnding = (int)".fcr";
    myReadyEnding = (int)".fda";
    slash = (int)fieldPathSlash;
    coloursEndingHere = (int)".fpl";
    modelEnding = (int)".fcc";
    if (!GetFieldName(fieldNumber, (PathBuffer *)thisNameText)) {
        return 0;
    }
    fieldSectionsFound = 0;
    strcpy((char *)baseText, (const char *)fieldFolder);
    strcat((char *)baseText, (const char *)thisNameText);
    strcat((char *)baseText, (const char *)slash);
    strcat((char *)baseText, (const char *)thisNameText);
    strcpy((char *)thePath, (const char *)baseText);
    strcat((char *)thePath, (const char *)myReadyEnding);
    tilesComeReady = 1;
    if (!fieldUsesArchives) {
        strcpy((char *)thePath, (const char *)baseText);
        strcat((char *)thePath, (const char *)imageEndingNow);
        if (!FindFieldPaletteSection((int)thePath)) {
            return 0;
        }
    } else {
        strcpy((char *)thePath, (const char *)baseText);
        strcat((char *)thePath, (const char *)coloursEndingHere);
        if (!FindFieldPaletteSection((int)thePath)) {
            return 0;
        }
    }
    strcpy((char *)thePath, (const char *)baseText);
    strcat((char *)thePath, (const char *)myTileEnding);
    if (!FindFieldTileSection((int)thePath)) {
        return 0;
    }
    strcpy((char *)thePath, (const char *)baseText);
    strcat((char *)thePath, (const char *)curInfEnding);
    if (!FindFieldTriggerSection((int)thePath)) {
        return 0;
    }
    strcpy((char *)thePath, (const char *)baseText);
    strcat((char *)thePath, (const char *)cameraEnding);
    if (!LoadFieldCamera((int)thePath)) {
        return 0;
    }
    strcpy((char *)thePath, (const char *)baseText);
    strcat((char *)thePath, (const char *)encEnding);
    if (!FindFieldEncounterSection((int)thePath)) {
        return 0;
    }
    strcpy((char *)thePath, (const char *)baseText);
    strcat((char *)thePath, (const char *)walkmeshEndingNow);
    if (!FindFieldWalkmeshSection((int)thePath)) {
        return 0;
    }
    if (!fieldUsesArchives) {
        strcpy((char *)thePath, (const char *)baseText);
        strcat((char *)thePath, (const char *)singleModelEnding);
        if (!ReadFieldModelListFile((int)thePath)) {
            return 0;
        }
    } else {
        strcpy((char *)thePath, (const char *)baseText);
        strcat((char *)thePath, (const char *)modelEnding);
        if (!ReadFieldModelList((int)thePath)) {
            return 0;
        }
    }
    fieldSectionsFound = 1;
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Finds every section of the loaded field, for a background that is still to be
 *      built from its tiles.
 * HOW: The same as FindFieldSections, but the tiles are not marked as ready made and the images
 *      are always asked for. Nothing is known to call it.
 * Entry: nothing.
 * Exit: 1, or 0 when the field has no name or a section fails; fieldSectionsFound is 1 only
 *        when all went well. */
/* @implements 0x006217A5 ff7 FindFieldSectionsToBuild */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int FindFieldSectionsToBuild(void)
{
    int thePath[64];
    int walkmeshEndingNow;
    int myTileEnding;
    int fieldEndingHere;
    int unusedEnding;
    int imageEndingNow;
    int myReadyEnding;
    int thisNameText[32];
    int baseText[65];
    int curInfEnding;
    int modelEnding;
    int singleModelEnding;
    int coloursEndingHere;
    int cameraEnding;
    int encEnding;
    int slash;
    int staEnding;

    imageEndingNow = (int)".mim";
    myTileEnding = (int)".map";
    walkmeshEndingNow = (int)".id";
    cameraEnding = (int)".ca";
    fieldEndingHere = (int)".ate";
    unusedEnding = (int)".bsx";
    staEnding = (int)".sta";
    curInfEnding = (int)".inf";
    encEnding = (int)".enc";
    singleModelEnding = (int)".fcr";
    myReadyEnding = (int)".fda";
    slash = (int)fieldBuildPathSlash;
    coloursEndingHere = (int)".fpl";
    modelEnding = (int)".fcc";
    if (!GetFieldName(fieldNumber, (PathBuffer *)thisNameText)) {
        return 0;
    }
    fieldSectionsFound = 0;
    strcpy((char *)baseText, (const char *)fieldFolder);
    strcat((char *)baseText, (const char *)thisNameText);
    strcat((char *)baseText, (const char *)slash);
    strcat((char *)baseText, (const char *)thisNameText);
    tilesComeReady = 0;
    strcpy((char *)thePath, (const char *)baseText);
    strcat((char *)thePath, (const char *)imageEndingNow);
    if (!FindFieldPaletteSection((int)thePath)) {
        return 0;
    }
    strcpy((char *)thePath, (const char *)baseText);
    strcat((char *)thePath, (const char *)myTileEnding);
    if (!FindFieldTileSection((int)thePath)) {
        return 0;
    }
    strcpy((char *)thePath, (const char *)baseText);
    strcat((char *)thePath, (const char *)curInfEnding);
    if (!FindFieldTriggerSection((int)thePath)) {
        return 0;
    }
    strcpy((char *)thePath, (const char *)baseText);
    strcat((char *)thePath, (const char *)cameraEnding);
    if (!LoadFieldCamera((int)thePath)) {
        return 0;
    }
    strcpy((char *)thePath, (const char *)baseText);
    strcat((char *)thePath, (const char *)encEnding);
    if (!FindFieldEncounterSection((int)thePath)) {
        return 0;
    }
    strcpy((char *)thePath, (const char *)baseText);
    strcat((char *)thePath, (const char *)walkmeshEndingNow);
    if (!FindFieldWalkmeshSection((int)thePath)) {
        return 0;
    }
    if (!fieldUsesArchives) {
        strcpy((char *)thePath, (const char *)baseText);
        strcat((char *)thePath, (const char *)singleModelEnding);
        if (!ReadFieldModelListFile((int)thePath)) {
            return 0;
        }
    } else {
        strcpy((char *)thePath, (const char *)baseText);
        strcat((char *)thePath, (const char *)modelEnding);
        if (!ReadFieldModelList((int)thePath)) {
            return 0;
        }
    }
    fieldSectionsFound = 1;
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Finds the number of a field by its name and makes it the current field.
 * HOW: Compares 32 letters with every name of the list. Without a list or a name the number
 *      becomes 0; a name that is not found changes nothing. Nothing is known to call it.
 * Entry: the name.
 * Exit: nothing. */
/* @implements 0x00621CEE ff7 SetFieldNumberByName */
void SetFieldNumberByName(int nameText)
{
    u16 index;
    int isFound;

    isFound = 0;
    if (!fieldNameList || !nameText) {
        fieldNumber = 0;
    } else {
        for (index = 0; index < fieldNameCount && !isFound; index++) {
            if (!strncmp((int)fieldNameList + index * 32, nameText, 32)) {
                isFound = 1;
                fieldNumber = index;
            }
        }
    }
}

/* WHAT IT DOES: Spreads the tile section of a field into the lists of small tiles, large tiles,
 *      state bytes and runs.
 * HOW: The section starts with the places of its four parts, then come orders of three words:
 *      0x7FFF ends a layer, 0x7FFE ends a run of tiles with one texture page, anything else
 *      says in its third word how many tiles follow. The first layer takes 8 bytes a tile. The
 *      second takes 14 and gives every tile a run and a depth of its own. The third and fourth
 *      take 10 bytes a tile and are 32 pixels wide and high. Every tile starts with the colour
 *      128, 128, 128; in small tiles of the second layer the depth stands in the first two of
 *      these bytes. Nothing is known to call it.
 * Entry: the four lists to fill.
 * Exit: the lists and the counts of tiles and runs are set. */
/* @implements 0x00621D7E ff7 UnpackFieldTileSection */
void UnpackFieldTileSection(SmallTileEntry *smallList, TileStateEntry *stateList, LargeTileEntry *largeList, TileRunEntry *runList)
{
    u16 largeIndex;
    LargeFileTile *theLargeSource;
    u16 statePlace;
    PsxShortVector *orders;
    s16 thisRunLength;
    Layer1FileTile *smallSource;
    Layer2FileTile *deepSource;
    s16 unusedCount;
    u16 smallPlaceNow;
    int *partPlaceNow;
    s16 leftWord;
    s16 *texturePage;

    smallPlaceNow = 0;
    statePlace = 0;
    unusedCount = 0;
    largeIndex = 0;
    leftWord = 0;
    thisRunLength = 0;
    smallTileCount = 0;
    layer1SmallTileCount = 0;
    largeTileCount = 0;
    smallTilesCounted = 0;
    tileRunCount = 0;
    partPlaceNow = (int *)fieldTileSection;
    smallSource = (Layer1FileTile *)((int)fieldTileSection + *partPlaceNow);
    partPlaceNow = (int *)((int)fieldTileSection + 4);
    texturePage = (s16 *)((int)fieldTileSection + *partPlaceNow);
    partPlaceNow = (int *)((int)fieldTileSection + 8);
    deepSource = (Layer2FileTile *)((int)fieldTileSection + *partPlaceNow);
    partPlaceNow = (int *)((int)fieldTileSection + 12);
    theLargeSource = (LargeFileTile *)((int)fieldTileSection + *partPlaceNow);
    orders = (PsxShortVector *)((int)fieldTileSection + 16);
    while (1) {
        if (orders->x == 0x7fff) {
            *(int *)&orders += 2;
            break;
        }
        if (orders->x == 0x7ffe) {
            AddFieldTileRun(runList, tileRunCount, thisRunLength, smallTileCount - thisRunLength, 0, 1, *texturePage, 0);
            texturePage++;
            tileRunCount++;
            thisRunLength = 0;
        } else {
            leftWord = orders->z;
            if (leftWord) {
                thisRunLength += leftWord;
            }
            while (leftWord) {
                smallList[smallPlaceNow].redOrDepthLow = 128;
                smallList[smallPlaceNow].greenOrDepthHigh = 128;
                smallList[smallPlaceNow].blue = 128;
                smallList[smallPlaceNow].x = smallSource->x;
                smallList[smallPlaceNow].y = smallSource->y;
                smallList[smallPlaceNow].u = smallSource->u;
                smallList[smallPlaceNow].v = smallSource->v;
                smallList[smallPlaceNow].palette = smallSource->palette;
                smallSource++;
                smallPlaceNow++;
                statePlace++;
                leftWord--;
                smallTileCount++;
            }
        }
        *(int *)&orders += 6;
    }
    layer1SmallTileCount = smallTileCount;
    smallTilesCounted = layer1SmallTileCount;
    while (1) {
        if (orders->x == 0x7fff) {
            *(int *)&orders += 2;
            break;
        }
        leftWord = orders->z;
        while (leftWord) {
            AddFieldTileRun(runList, tileRunCount, 1, smallPlaceNow, 0, 1, deepSource->texturePage, 0);
            tileRunCount++;
            smallTilesCounted++;
            smallList[smallPlaceNow].redOrDepthLow = deepSource->depth & 0xff;
            smallList[smallPlaceNow].greenOrDepthHigh = (deepSource->depth & 0xff00) >> 8;
            smallList[smallPlaceNow].blue = 128;
            smallList[smallPlaceNow].x = deepSource->x;
            smallList[smallPlaceNow].y = deepSource->y;
            smallList[smallPlaceNow].u = deepSource->u;
            smallList[smallPlaceNow].v = deepSource->v;
            smallList[smallPlaceNow].palette = deepSource->palette;
            stateList[statePlace].mixAndGroup = deepSource->mixAndGroup;
            stateList[statePlace].stateMask = deepSource->stateMask;
            *(int *)&deepSource += 14;
            smallPlaceNow++;
            statePlace++;
            leftWord--;
            smallTileCount++;
        }
        *(int *)&orders += 6;
    }
    thisRunLength = 0;
    layer3FirstRun = tileRunCount;
    while (1) {
        if (orders->x == 0x7fff) {
            *(int *)&orders += 2;
            break;
        }
        if (orders->x == 0x7ffe) {
            AddFieldTileRun(runList, tileRunCount, thisRunLength, largeTileCount - thisRunLength, 0, 1, *texturePage, 0);
            texturePage++;
            tileRunCount++;
            thisRunLength = 0;
        } else {
            orders->y = largeTileCount;
            leftWord = orders->z;
            if (leftWord) {
                thisRunLength += leftWord;
            }
            while (leftWord) {
                largeList[largeIndex].red = 128;
                largeList[largeIndex].green = 128;
                largeList[largeIndex].blue = 128;
                largeList[largeIndex].x = theLargeSource->x;
                largeList[largeIndex].y = theLargeSource->y;
                largeList[largeIndex].u = theLargeSource->u;
                largeList[largeIndex].v = theLargeSource->v;
                largeList[largeIndex].width = 32;
                largeList[largeIndex].height = 32;
                largeList[largeIndex].palette = theLargeSource->palette;
                stateList[statePlace].mixAndGroup = theLargeSource->mixAndGroup;
                stateList[statePlace].stateMask = theLargeSource->stateMask;
                *(int *)&theLargeSource += 10;
                largeIndex++;
                statePlace++;
                leftWord--;
                largeTileCount++;
            }
        }
        *(int *)&orders += 6;
    }
    layer3LargeTileCount = largeTileCount;
    while (1) {
        if (orders->x == 0x7fff) {
            *(int *)&orders += 2;
            break;
        }
        if (orders->x == 0x7ffe) {
            AddFieldTileRun(runList, tileRunCount, thisRunLength, largeTileCount - thisRunLength, 0, 1, *texturePage, 0);
            texturePage++;
            tileRunCount++;
            thisRunLength = 0;
        } else {
            orders->y = largeTileCount;
            leftWord = orders->z;
            if (leftWord) {
                thisRunLength += leftWord;
            }
            while (leftWord) {
                largeList[largeIndex].red = 128;
                largeList[largeIndex].green = 128;
                largeList[largeIndex].blue = 128;
                largeList[largeIndex].x = theLargeSource->x;
                largeList[largeIndex].y = theLargeSource->y;
                largeList[largeIndex].u = theLargeSource->u;
                largeList[largeIndex].v = theLargeSource->v;
                largeList[largeIndex].width = 32;
                largeList[largeIndex].height = 32;
                largeList[largeIndex].palette = theLargeSource->palette;
                stateList[statePlace].mixAndGroup = theLargeSource->mixAndGroup;
                stateList[statePlace].stateMask = theLargeSource->stateMask;
                *(int *)&theLargeSource += 10;
                largeIndex++;
                statePlace++;
                leftWord--;
                largeTileCount++;
            }
        }
        *(int *)&orders += 6;
    }
}

/* WHAT IT DOES: Writes the small and large tiles of the field as text to the file sprite.tst,
 *      for checking.
 * HOW: One line for each tile with its place, texture corner, palette and depth. A line with
 *      the words Cover data comes before the first tile that has a depth. Nothing is known to
 *      call it.
 * Entry: nothing.
 * Exit: 1, or 0 when the file cannot be opened. */
/* @implements 0x0062267B ff7 WriteFieldSpriteList */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int WriteFieldSpriteList(void)
{
    u16 tile;
    void *thisFile;
    int headDue;
    int line[32];

    headDue = 1;
    thisFile = OpenFieldDataFile("sprite.tst", spriteListOpenMode);
    if (!thisFile) {
        return 0;
    }
    WriteFileBytes(thisFile, "BG Sprites\n", 11);
    for (tile = 0; tile < smallTileCount; tile++) {
        if ((*(u8 *)((char *)smallTiles + tile * 16 + 4) != 128 || *(u8 *)((char *)smallTiles + tile * 16 + 5) != 128) && headDue) {
            WriteFileBytes(thisFile, "Cover data\n", 11);
            headDue = 0;
        }
        sprintf((int)line, (int)smallTileLineFormat, tile, *(s16 *)((char *)smallTiles + tile * 16 + 8), *(s16 *)((char *)smallTiles + tile * 16 + 10), *(u8 *)((char *)smallTiles + tile * 16 + 12), *(u8 *)((char *)smallTiles + tile * 16 + 13), *(u16 *)((char *)smallTiles + tile * 16 + 14), *(u8 *)((char *)smallTiles + tile * 16 + 4) + *(u8 *)((char *)smallTiles + tile * 16 + 5) * 256);
        WriteFileBytes(thisFile, (char *)line, strlen((const char *)line));
    }
    for (tile = 0; tile < largeTileCount; tile++) {
        sprintf((int)line, (int)largeTileLineFormat, tile, *(s16 *)((char *)largeTiles + tile * 20 + 8), *(s16 *)((char *)largeTiles + tile * 20 + 10), *(u8 *)((char *)largeTiles + tile * 20 + 12), *(u8 *)((char *)largeTiles + tile * 20 + 13), *(u16 *)((char *)largeTiles + tile * 20 + 14), *(u8 *)((char *)largeTiles + tile * 20 + 4) + *(u8 *)((char *)largeTiles + tile * 20 + 5) * 256);
        WriteFileBytes(thisFile, (char *)line, strlen((const char *)line));
    }
    CloseFieldDataFile(thisFile);
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Writes the tiles of the first layer as text to the file bk.tst, for checking.
 * HOW: One line for each tile. Only the first 11 letters of the heading are written. Nothing is
 *      known to call it.
 * Entry: nothing.
 * Exit: 1, or 0 when the file cannot be opened. */
/* @implements 0x006229DA ff7 WriteFieldLayer1List */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int WriteFieldLayer1List(void)
{
    u16 tile;
    void *thisFile;
    int headDue;
    int line[120];

    headDue = 1;
    thisFile = OpenFieldDataFile("bk.tst", layer1ListOpenMode);
    if (!thisFile) {
        return 0;
    }
    WriteFileBytes(thisFile, "Background Data\n", 11);
    for (tile = 0; tile < layer1TileCount; tile++) {
        sprintf((int)line, (int)"# %d: page %d ,u %5f, v%5f, pal%d, x%d, y%d Depth%d texture%d z%5f\n", tile, *(u16 *)((char *)layer1Tiles + tile * 4188 + 0x105a), *(float *)((char *)layer1Tiles + tile * 4188 + 16), *(float *)((char *)layer1Tiles + tile * 4188 + 20), *(u16 *)((char *)layer1Tiles + tile * 4188 + 48), *(s16 *)((char *)layer1Tiles + tile * 4188), *(s16 *)((char *)layer1Tiles + tile * 4188 + 2), *(u16 *)((char *)layer1Tiles + tile * 4188 + 50), *(u16 *)((char *)layer1Tiles + tile * 4188 + 0x1056), *(float *)((char *)layer1Tiles + tile * 4188 + 4));
        WriteFileBytes(thisFile, (char *)line, strlen((const char *)line));
    }
    CloseFieldDataFile(thisFile);
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Writes the tiles of the second layer as text to the file cover.tst, for
 *      checking.
 * HOW: One line for each tile; a mixed tile shows the page of its mixed picture. Nothing is
 *      known to call it.
 * Entry: nothing.
 * Exit: 1, or 0 when the file cannot be opened. */
/* @implements 0x00622BED ff7 WriteFieldLayer2List */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int WriteFieldLayer2List(void)
{
    u16 shownPage;
    u16 index;
    void *myFile;
    int headDue;
    int line[120];

    headDue = 1;
    myFile = OpenFieldDataFile("cover.tst", layer2ListOpenMode);
    if (!myFile) {
        return 0;
    }
    WriteFileBytes(myFile, "Cover Data\n", 11);
    for (index = 0; index < layer2TileCount; index++) {
        if (*(int *)((char *)layer2Tiles + index * 4188 + 0x103c)) {
            shownPage = *(s16 *)((char *)layer2Tiles + index * 4188 + 0x1058);
        } else {
            shownPage = *(s16 *)((char *)layer2Tiles + index * 4188 + 0x1056);
        }
        sprintf((int)line, (int)"# %d: page %d ,mode %d,u %5f, v%5f, pal%d, x%d, y%d Depth%d texture%d z%5f\n", index, *(u16 *)((char *)layer2Tiles + index * 4188 + 0x105a), *(u16 *)((char *)layer2Tiles + index * 4188 + 0x1054), *(float *)((char *)layer2Tiles + index * 4188 + 16), *(float *)((char *)layer2Tiles + index * 4188 + 20), *(u16 *)((char *)layer2Tiles + index * 4188 + 48), *(s16 *)((char *)layer2Tiles + index * 4188), *(s16 *)((char *)layer2Tiles + index * 4188 + 2), *(u16 *)((char *)layer2Tiles + index * 4188 + 50), shownPage, *(float *)((char *)layer2Tiles + index * 4188 + 4));
        WriteFileBytes(myFile, (char *)line, strlen((const char *)line));
    }
    CloseFieldDataFile(myFile);
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Writes the tiles of the third layer as text to the file lower.tst, for
 *      checking.
 * HOW: One line for each tile; a mixed tile shows the page of its mixed picture. Only the first
 *      11 letters of the heading are written. Nothing is known to call it.
 * Entry: nothing.
 * Exit: 1, or 0 when there is no third layer or the file cannot be opened. */
/* @implements 0x00622E7D ff7 WriteFieldLayer3List */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int WriteFieldLayer3List(void)
{
    u16 shownPage;
    u16 index;
    void *myFile;
    int headDue;
    int line[120];

    headDue = 1;
    if (!layer3Loaded) {
        return 0;
    }
    myFile = OpenFieldDataFile("lower.tst", layer3ListOpenMode);
    if (!myFile) {
        return 0;
    }
    WriteFileBytes(myFile, "Lower Plain Data\n", 11);
    for (index = 0; index < layer3TileCount; index++) {
        if (layer3Tiles[index].blends) {
            shownPage = layer3Tiles[index].blendPage;
        } else {
            shownPage = layer3Tiles[index].page;
        }
        sprintf((int)line, (int)"# %d: page %d,mode %d,u %d, v %d, pal%d, x%d, y%d Depth%d texture%d z%5f\n", index, layer3Tiles[index].pixelMode, layer3Tiles[index].blendMode, layer3Tiles[index].blendPageX, layer3Tiles[index].blendPageY, layer3Tiles[index].palette, layer3Tiles[index].x, layer3Tiles[index].y, layer3Tiles[index].layerDepth, shownPage, layer3Tiles[index].depth);
        WriteFileBytes(myFile, (char *)line, strlen((const char *)line));
    }
    CloseFieldDataFile(myFile);
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Writes the tiles of the fourth layer as text to the file upper.tst, for
 *      checking.
 * HOW: One line for each tile; a mixed tile shows the page of its mixed picture. Only the first
 *      11 letters of the heading are written. Nothing is known to call it.
 * Entry: nothing.
 * Exit: 1, or 0 when there is no fourth layer or the file cannot be opened. */
/* @implements 0x00623116 ff7 WriteFieldLayer4List */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int WriteFieldLayer4List(void)
{
    u16 shownPage;
    u16 index;
    void *myFile;
    int headDue;
    int line[120];

    headDue = 1;
    if (!layer4Loaded) {
        return 0;
    }
    myFile = OpenFieldDataFile("upper.tst", layer4ListOpenMode);
    if (!myFile) {
        return 0;
    }
    WriteFileBytes(myFile, "Upper Plain Data\n", 11);
    for (index = 0; index < layer4TileCount; index++) {
        if (layer4Tiles[index].blends) {
            shownPage = layer4Tiles[index].blendPage;
        } else {
            shownPage = layer4Tiles[index].page;
        }
        sprintf((int)line, (int)"# %d: page %d,u %d, v%d, pal%d, x%d, y%d Depth%d texture%d z%5f\n", index, layer4Tiles[index].pixelMode, layer4Tiles[index].blendPageX, layer4Tiles[index].blendPageY, layer4Tiles[index].palette, layer4Tiles[index].x, layer4Tiles[index].y, layer4Tiles[index].layerDepth, shownPage, layer4Tiles[index].depth);
        WriteFileBytes(myFile, (char *)line, strlen((const char *)line));
    }
    CloseFieldDataFile(myFile);
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Stores one run: tiles that follow each other and use the same texture page.
 * HOW: The list has room for 2500 runs.
 * Entry: the list, the number of the run, how many tiles it has and which is the first, two
 *        marks, the texture page, and a texture window that is always 0.
 * Exit: 1, or 0 when the list is missing or full. */
/* @implements 0x0062338D ff7 AddFieldTileRun */
int AddFieldTileRun(TileRunEntry *runList, u16 run, s16 tileCount, s16 firstTile, int drawMark, int ditherMark, s16 texturePage, int textureWindow)
{
    if (run >= 0x9c4) {
        return 0;
    }
    if (!runList) {
        return 0;
    }
    runList[run].drawMark = drawMark;
    runList[run].ditherMark = ditherMark;
    runList[run].tileCount = tileCount;
    runList[run].firstTile = firstTile;
    runList[run].texturePage = texturePage;
    runList[run].textureWindow = textureWindow;
    return 1;
}

/* WHAT IT DOES: Paints the first tile layer of a field into one picture at double size.
 * HOW: Takes each small tile's place, palette and texture, finds its square in one of the two
 *      images, and writes every pixel's palette colour as a block of two by two into the
 *      picture of the first layer. The kind of pixels it stores for the layer is a local that
 *      was never set. Nothing is known to call it.
 * Entry: where the number of the last run goes, the two images.
 * Exit: 1, or 0 when there is no picture or no palette; the globals of the first layer describe
 *        the picture. */
/* @implements 0x00623443 ff7 PaintFieldLayer1Picture */
int PaintFieldLayer1Picture(s16 *lastRun, u8 *imageOne, u8 *imageTwo)
{
    int mixKind;
    u16 areaHeight;
    u32 rowLength;
    u16 index;
    int notUsed;
    s16 imageTop;
    u16 thisColumn;
    u16 fromColumn;
    int unused[4];
    u16 curRow;
    s16 tileTop;
    s16 thisPageY;
    s16 tileX;
    s16 pageLeft;
    int ownUsesSecond;
    s16 curPixelKind;
    MemoryBlock *picture;
    s16 sourceLeftUsed;
    int sourceTopWord;
    int areaRight;
    int unusedNow;
    int pixelModeHeld;
    u16 colourWord;
    int *pictureDataNow;
    u16 thePictureWidth;
    u16 run;

    picture = 0;
    pictureDataNow = 0;
    run = 0;
    ownUsesSecond = 0;
    thePictureWidth = fieldTriggers->cameraRight - fieldTriggers->cameraLeft;
    areaHeight = fieldTriggers->cameraBottom - fieldTriggers->cameraTop;
    layer1Picture = AllocFieldPicture(thePictureWidth * 2, areaHeight * 2);
    if (!layer1Picture) {
        return 0;
    }
    layer1Width = thePictureWidth * 2;
    layer1Height = areaHeight * 2;
    layer1Left = fieldTriggers->cameraLeft;
    layer1Top = fieldTriggers->cameraTop;
    layer1PixelKind = curPixelKind;
    layer1Palette = currentPalette;
    picture = layer1Picture;
    rowLength = layer1Width * 2;
    pictureDataNow = (int *)layer1Picture;
    run = 0;
    for (index = 0; index < layer1SmallTileCount; index++) {
        tileX = *(s16 *)((char *)smallTiles + index * 16 + 8) - layer1Left;
        tileTop = *(s16 *)((char *)smallTiles + index * 16 + 10) - layer1Top;
        GetPaletteRow(*(s16 *)((char *)smallTiles + index * 16 + 14), (s16 *)&currentPalette);
        layer1Palette = currentPalette;
        if (index >= *(u16 *)((char *)tileRuns + run * 24 + 4) + *(u16 *)((char *)tileRuns + run * 24 + 2)) {
            run++;
        }
        DecodeTexturePage(*(s16 *)((char *)tileRuns + run * 24), &pixelModeHeld, &pageLeft, &thisPageY, &mixKind);
        if (thisPageY == 256) {
            pageLeft = (pageLeft - imageTwoX) * 2 + (-0x800);
            ownUsesSecond = 1;
            imageTop = thisPageY - imageTwoY;
        } else {
            ownUsesSecond = 0;
            pageLeft = (pageLeft - imageOneX) * 2;
            imageTop = thisPageY - imageOneY;
        }
        SetRect((int)&sourceLeftUsed, pageLeft + *(u8 *)((char *)smallTiles + index * 16 + 12), imageTop + *(u8 *)((char *)smallTiles + index * 16 + 13), pageLeft + *(u8 *)((char *)smallTiles + index * 16 + 12) + 16, imageTop + *(u8 *)((char *)smallTiles + index * 16 + 13) + 16);
        if (!paletteColours) {
            return 0;
        }
        for (curRow = tileTop; curRow < tileTop + 16; curRow++) {
            if (!ownUsesSecond) {
                thisColumn = tileX;
                for (fromColumn = sourceLeftUsed; thisColumn < tileX + 16 && fromColumn < areaRight; thisColumn++, fromColumn++) {
                    colourWord = paletteColours[currentPalette * coloursPerPalette + imageOne[(sourceTopWord + curRow - tileTop) * imageOneWidth + fromColumn]].pixel;
                    pictureDataNow[(curRow * (rowLength >> 2) * 2 + thisColumn)] = colourWord << 16 | colourWord;
                    pictureDataNow[(curRow * (rowLength >> 2) * 2 + (rowLength >> 2) + thisColumn)] = colourWord << 16 | colourWord;
                }
            } else {
                thisColumn = tileX;
                for (fromColumn = sourceLeftUsed; thisColumn < tileX + 16 && fromColumn < areaRight; thisColumn++, fromColumn++) {
                    colourWord = paletteColours[currentPalette * coloursPerPalette + imageTwo[(sourceTopWord + curRow - tileTop) * imageTwoWidth + fromColumn]].pixel;
                    pictureDataNow[(curRow * (rowLength >> 2) * 2 + thisColumn)] = colourWord << 16 | colourWord;
                    pictureDataNow[(curRow * (rowLength >> 2) * 2 + (rowLength >> 2) + thisColumn)] = colourWord << 16 | colourWord;
                }
            }
        }
    }
    layer1Loaded = 1;
    *lastRun = run;
    return 1;
}

/* WHAT IT DOES: Makes the order in which the tiles of a layer are drawn.
 * HOW: In a field with palettes the tiles are listed palette by palette, two numbers beyond the
 *      last palette included, since mixed tiles that darken use one of those. In a field
 *      without palettes the order stays as it is.
 * Entry: the list to fill, the number of tiles, the tiles and the number of palettes.
 * Exit: the list is filled. */
/* @implements 0x00623A2A ff7 OrderTilesByPalette */
void OrderTilesByPalette(int *orderList, int tileCount, BackgroundTile *tileList, int palettes)
{
    int tile;
    int paletteRow;
    int listed;

    listed = 0;
    if (fieldImageKind == 1) {
        for (paletteRow = 0; paletteRow < palettes + 2; paletteRow++) {
            for (tile = 0; tile < tileCount; tile++) {
                if (tileList[tile].palette == paletteRow) {
                    orderList[listed] = tile;
                    listed++;
                }
            }
        }
    } else {
        for (tile = 0; tile < tileCount; tile++) {
            orderList[tile] = tile;
        }
    }
}

/* WHAT IT DOES: Changes the palette number of a pixel so that only see-through pixels have the
 *      number 0.
 * HOW: A pixel whose colour is one of the palette's black ones becomes 0. A pixel that is 0
 *      already, in a palette that has a black colour, becomes the number of the first black
 *      colour.
 * Entry: the pixel and the number of the palette.
 * Exit: the number to store. */
/* @implements 0x00623ADA ff7 MapBlackPaletteIndex */
u8 MapBlackPaletteIndex(u8 pixel, int palette)
{
    u16 black;

    for (black = 0; black < paletteBlackLists[palette].blackCount; black++) {
        if (pixel == *(int *)((char *)paletteBlackLists + palette * 1036 + black * 4 + 4)) {
            return 0;
        }
    }
    if (!pixel && paletteBlackLists[palette].firstBlack != 256) {
        return paletteBlackLists[palette].firstBlack;
    }
    return pixel;
}

/* WHAT IT DOES: Turns a depth in the field into the depth value of the screen, 0 to 1.
 * HOW: Finds the point in the field that lies at this place and depth and projects it with the
 *      camera's matrix. Very small and very large depths have fixed answers: below 1 it is
 *      0.0001, up to a quarter of the nearest depth a thousandth of the depth, from 0xFFF on
 *      0.9999. When the projection leaves the range, the depth is divided by 4096.
 * Entry: the camera, the depth and the place on the screen.
 * Exit: the depth value. */
/* @implements 0x00623B7F ff7 FieldDepthToZ */
float FieldDepthToZ(PsxTurnMatrix *camera, int depth, int screenX, int screenY)
{
    int screenPoint[2];
    float screenDepthKept;
    int unusedHeld;
    int shortPlaceSpace[2];
    int cameraMatrix[16];
    int worldPlaceKept[3];
    int cameraTurn[12];
    float moveXKept;
    float shiftDown;
    float moveZ;
    int one;
    int clipPlace[4];

    if (depth < 1) {
        return 0.0001f;
    }
    if ((float)depth <= fieldNearPlane / 4.0f) {
        return (float)depth / 1000.0f;
    }
    if (depth >= 0xfff) {
        return 0.9999f;
    }
    PsxScreenToWorld(screenX, screenY, depth, camera, (FloatVector *)worldPlaceKept, (PsxShortVector *)shortPlaceSpace);
    PsxMatrixToFloatColumns(camera, (Matrix4 *)cameraTurn);
    moveXKept = (float)camera->transX;
    shiftDown = (float)camera->transY;
    moveZ = (float)camera->transZ;
    one = 0x3f800000;
    TransposeMatrix((Matrix4 *)cameraTurn, (Matrix4 *)cameraMatrix);
    ProjectWorldPointToScreen((Matrix4 *)cameraMatrix, (int)worldPlaceKept, (ClipPoint *)clipPlace, (ScreenPoint *)screenPoint);
    if (screenDepthKept < 0.0f || screenDepthKept > 1.0f) {
        screenDepthKept = (float)depth / 4096.0f;
    }
    return screenDepthKept;
}

/* WHAT IT DOES: Writes a small square of one texture page to the file tst.tst, for checking.
 * HOW: Writes the first 16 pixels of the rows 176 to 191 of texture page 15. It does not look
 *      whether the file was opened. Nothing is known to call it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00629FE0 ff7 WriteTilePageSample */
void WriteTilePageSample(void)
{
    int unused;
    u16 row;
    void *fileNow;

    fileNow = OpenFieldDataFile("tst.tst", "wb");
    for (row = 176; row < 192; row++) {
        WriteFileBytes(fileNow, (char *)(firstMixedPage->pixels + row * 256), 16);
    }
    CloseFieldDataFile(fileNow);
}

/* WHAT IT DOES: Writes the built background of the current field to the file NAME\NAME.fda.
 * HOW: Writes the palette marks, then for each of the four layers a head and every tile's
 *      record, with depths and texture corners as whole numbers (times ten million), and last
 *      the texture pages that are in use. Nothing is known to call it.
 * Entry: nothing.
 * Exit: 1, or 0 when tilesComeReady is set, the field has no name or the file cannot be opened. */
/* @implements 0x0062A057 ff7 SaveFieldBackground */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int SaveFieldBackground(void)
{
    int thePath[32];
    int scaledValue;
    int ownUnused;
    int index;
    void *myFile;
    int nameText[9];
    s16 filler;

    filler = 0;
    if (tilesComeReady) {
        return 0;
    }
    if (!GetFieldName(fieldNumber, (PathBuffer *)nameText)) {
        return 0;
    }
    strcpy((char *)thePath, (const char *)fieldFolder);
    strcat((char *)thePath, (const char *)nameText);
    strcat((char *)thePath, (const char *)"\\");
    strcat((char *)thePath, (const char *)nameText);
    strcat((char *)thePath, (const char *)".fda");
    myFile = OpenFieldDataFile((char *)thePath, "wb");
    if (!myFile) {
        return 0;
    }
    WriteFileWord(myFile, 0);
    WriteFileWord(myFile, fieldImageKind);
    WriteFileByte(myFile, layer1Loaded);
    WriteFileBytes(myFile, "PALETTE", 7);
    for (index = 0; index < 20; index++) {
        WriteFileByte(myFile, paletteHasBlack[index]);
    }
    WriteFileWord(myFile, filler);
    WriteFileWord(myFile, filler);
    WriteFileBytes(myFile, "BACK", 4);
    if (layer1Loaded) {
        WriteFileWord(myFile, layer1Width);
        WriteFileWord(myFile, layer1Height);
        WriteFileWord(myFile, layer1TileCount);
        WriteFileWord(myFile, layer1PixelKind);
        WriteFileWord(myFile, filler);
        WriteFileWord(myFile, filler);
        for (index = 0; index < layer1TileCount; index++) {
            WriteFileWord(myFile, *(s16 *)((char *)layer1Tiles + index * 4188));
            WriteFileWord(myFile, *(s16 *)((char *)layer1Tiles + index * 4188 + 2));
            WriteFileWord(myFile, *(s16 *)((char *)layer1Tiles + index * 4188 + 8));
            WriteFileWord(myFile, *(s16 *)((char *)layer1Tiles + index * 4188 + 10));
            WriteFileWord(myFile, *(s16 *)((char *)layer1Tiles + index * 4188 + 12));
            WriteFileWord(myFile, *(s16 *)((char *)layer1Tiles + index * 4188 + 14));
            WriteFileWord(myFile, *(s16 *)((char *)layer1Tiles + index * 4188 + 24));
            WriteFileWord(myFile, *(s16 *)((char *)layer1Tiles + index * 4188 + 26));
            WriteFileWord(myFile, *(s16 *)((char *)layer1Tiles + index * 4188 + 44));
            WriteFileWord(myFile, *(s16 *)((char *)layer1Tiles + index * 4188 + 46));
            WriteFileWord(myFile, *(s16 *)((char *)layer1Tiles + index * 4188 + 48));
            WriteFileWord(myFile, *(s16 *)((char *)layer1Tiles + index * 4188 + 50));
            WriteFileByte(myFile, *(u8 *)((char *)layer1Tiles + index * 4188 + 52));
            WriteFileByte(myFile, *(u8 *)((char *)layer1Tiles + index * 4188 + 53));
            if (*(int *)((char *)layer1Tiles + index * 4188 + 0x103c)) {
                WriteFileByte(myFile, 1);
            } else {
                WriteFileByte(myFile, 0);
            }
            if (*(int *)((char *)layer1Tiles + index * 4188 + 0x1050)) {
                WriteFileByte(myFile, 1);
            } else {
                WriteFileByte(myFile, 0);
            }
            WriteFileWord(myFile, *(s16 *)((char *)layer1Tiles + index * 4188 + 0x1054));
            WriteFileWord(myFile, *(s16 *)((char *)layer1Tiles + index * 4188 + 0x1056));
            WriteFileWord(myFile, *(s16 *)((char *)layer1Tiles + index * 4188 + 0x1058));
            WriteFileWord(myFile, *(s16 *)((char *)layer1Tiles + index * 4188 + 0x105a));
            scaledValue = (int)(*(float *)((char *)layer1Tiles + index * 4188 + 4) * 10000000.0f);
            WriteFileLong(myFile, scaledValue);
            scaledValue = (int)(*(float *)((char *)layer1Tiles + index * 4188 + 16) * 10000000.0f);
            WriteFileLong(myFile, scaledValue);
            scaledValue = (int)(*(float *)((char *)layer1Tiles + index * 4188 + 20) * 10000000.0f);
            WriteFileLong(myFile, scaledValue);
            WriteFileWord(myFile, filler);
            WriteFileWord(myFile, filler);
        }
    }
    if (layer2Loaded) {
        WriteFileByte(myFile, 1);
    } else {
        WriteFileByte(myFile, 0);
    }
    if (layer2Loaded) {
        WriteFileWord(myFile, layer2Width);
        WriteFileWord(myFile, layer2Height);
        WriteFileWord(myFile, layer2TileCount);
        WriteFileWord(myFile, layer2FirstSolidPage);
        WriteFileWord(myFile, layer2EndSolidPage);
        WriteFileWord(myFile, layer2FirstPage);
        WriteFileWord(myFile, layer2EndPage);
        WriteFileWord(myFile, layer2FirstDirectPage);
        WriteFileWord(myFile, layer2EndDirectPage);
        WriteFileWord(myFile, layer2FirstDirectMixPage);
        WriteFileWord(myFile, layer2EndDirectMixPage);
        WriteFileWord(myFile, filler);
        WriteFileWord(myFile, filler);
        for (index = 0; index < layer2TileCount; index++) {
            WriteFileWord(myFile, *(s16 *)((char *)layer2Tiles + index * 4188));
            WriteFileWord(myFile, *(s16 *)((char *)layer2Tiles + index * 4188 + 2));
            WriteFileWord(myFile, *(s16 *)((char *)layer2Tiles + index * 4188 + 8));
            WriteFileWord(myFile, *(s16 *)((char *)layer2Tiles + index * 4188 + 10));
            WriteFileWord(myFile, *(s16 *)((char *)layer2Tiles + index * 4188 + 12));
            WriteFileWord(myFile, *(s16 *)((char *)layer2Tiles + index * 4188 + 14));
            WriteFileWord(myFile, *(s16 *)((char *)layer2Tiles + index * 4188 + 24));
            WriteFileWord(myFile, *(s16 *)((char *)layer2Tiles + index * 4188 + 26));
            WriteFileWord(myFile, *(s16 *)((char *)layer2Tiles + index * 4188 + 44));
            WriteFileWord(myFile, *(s16 *)((char *)layer2Tiles + index * 4188 + 46));
            WriteFileWord(myFile, *(s16 *)((char *)layer2Tiles + index * 4188 + 48));
            WriteFileWord(myFile, *(s16 *)((char *)layer2Tiles + index * 4188 + 50));
            WriteFileByte(myFile, *(u8 *)((char *)layer2Tiles + index * 4188 + 52));
            WriteFileByte(myFile, *(u8 *)((char *)layer2Tiles + index * 4188 + 53));
            if (*(int *)((char *)layer2Tiles + index * 4188 + 0x103c)) {
                WriteFileByte(myFile, 1);
            } else {
                WriteFileByte(myFile, 0);
            }
            if (*(int *)((char *)layer2Tiles + index * 4188 + 0x1050)) {
                WriteFileByte(myFile, 1);
            } else {
                WriteFileByte(myFile, 0);
            }
            WriteFileWord(myFile, *(s16 *)((char *)layer2Tiles + index * 4188 + 0x1054));
            WriteFileWord(myFile, *(s16 *)((char *)layer2Tiles + index * 4188 + 0x1056));
            WriteFileWord(myFile, *(s16 *)((char *)layer2Tiles + index * 4188 + 0x1058));
            WriteFileWord(myFile, *(s16 *)((char *)layer2Tiles + index * 4188 + 0x105a));
            scaledValue = (int)(*(float *)((char *)layer2Tiles + index * 4188 + 4) * 10000000.0f);
            WriteFileLong(myFile, scaledValue);
            scaledValue = (int)(*(float *)((char *)layer2Tiles + index * 4188 + 16) * 10000000.0f);
            WriteFileLong(myFile, scaledValue);
            scaledValue = (int)(*(float *)((char *)layer2Tiles + index * 4188 + 20) * 10000000.0f);
            WriteFileLong(myFile, scaledValue);
            WriteFileWord(myFile, filler);
            WriteFileWord(myFile, filler);
        }
    }
    if (layer3Loaded) {
        WriteFileByte(myFile, 1);
    } else {
        WriteFileByte(myFile, 0);
    }
    if (layer3Loaded) {
        WriteFileWord(myFile, layer3Width);
        WriteFileWord(myFile, layer3Height);
        WriteFileWord(myFile, layer3TileCount);
        WriteFileWord(myFile, layer3HeadWord);
        WriteFileWord(myFile, layer3FirstMixPage);
        WriteFileWord(myFile, layer3EndMixPage);
        WriteFileWord(myFile, layer3FirstDirectMixPage);
        WriteFileWord(myFile, layer3EndDirectMixPage);
        WriteFileWord(myFile, filler);
        WriteFileWord(myFile, filler);
        for (index = 0; index < layer3TileCount; index++) {
            WriteFileWord(myFile, layer3Tiles[index].x);
            WriteFileWord(myFile, layer3Tiles[index].y);
            WriteFileWord(myFile, layer3Tiles[index].sourceX);
            WriteFileWord(myFile, layer3Tiles[index].sourceY);
            WriteFileWord(myFile, layer3Tiles[index].pageX);
            WriteFileWord(myFile, layer3Tiles[index].pageY);
            WriteFileWord(myFile, layer3Tiles[index].blendPageX);
            WriteFileWord(myFile, layer3Tiles[index].blendPageY);
            WriteFileWord(myFile, layer3Tiles[index].width);
            WriteFileWord(myFile, layer3Tiles[index].height);
            WriteFileWord(myFile, layer3Tiles[index].palette);
            WriteFileWord(myFile, layer3Tiles[index].layerDepth);
            WriteFileByte(myFile, layer3Tiles[index].stateGroup);
            WriteFileByte(myFile, layer3Tiles[index].stateMask);
            if (layer3Tiles[index].blends) {
                WriteFileByte(myFile, 1);
            } else {
                WriteFileByte(myFile, 0);
            }
            if (layer3Tiles[index].fromSecondImage) {
                WriteFileByte(myFile, 1);
            } else {
                WriteFileByte(myFile, 0);
            }
            WriteFileWord(myFile, layer3Tiles[index].blendMode);
            WriteFileWord(myFile, layer3Tiles[index].page);
            WriteFileWord(myFile, layer3Tiles[index].blendPage);
            WriteFileWord(myFile, layer3Tiles[index].pixelMode);
            scaledValue = (int)(layer3Tiles[index].depth * 10000000.0f);
            WriteFileLong(myFile, scaledValue);
            scaledValue = (int)(layer3Tiles[index].textureU * 10000000.0f);
            WriteFileLong(myFile, scaledValue);
            scaledValue = (int)(layer3Tiles[index].textureV * 10000000.0f);
            WriteFileLong(myFile, scaledValue);
            WriteFileWord(myFile, filler);
            WriteFileWord(myFile, filler);
        }
    }
    if (layer4Loaded) {
        WriteFileByte(myFile, 1);
    } else {
        WriteFileByte(myFile, 0);
    }
    if (layer4Loaded) {
        WriteFileWord(myFile, layer4Width);
        WriteFileWord(myFile, layer4Height);
        WriteFileWord(myFile, layer4TileCount);
        WriteFileWord(myFile, layer4HeadWord);
        WriteFileWord(myFile, layer4FirstPage);
        WriteFileWord(myFile, layer4EndPage);
        WriteFileWord(myFile, layer4FirstDirectMixPage);
        WriteFileWord(myFile, layer4EndDirectMixPage);
        WriteFileWord(myFile, filler);
        WriteFileWord(myFile, filler);
        for (index = 0; index < layer4TileCount; index++) {
            WriteFileWord(myFile, layer4Tiles[index].x);
            WriteFileWord(myFile, layer4Tiles[index].y);
            WriteFileWord(myFile, layer4Tiles[index].sourceX);
            WriteFileWord(myFile, layer4Tiles[index].sourceY);
            WriteFileWord(myFile, layer4Tiles[index].pageX);
            WriteFileWord(myFile, layer4Tiles[index].pageY);
            WriteFileWord(myFile, layer4Tiles[index].blendPageX);
            WriteFileWord(myFile, layer4Tiles[index].blendPageY);
            WriteFileWord(myFile, layer4Tiles[index].width);
            WriteFileWord(myFile, layer4Tiles[index].height);
            WriteFileWord(myFile, layer4Tiles[index].palette);
            WriteFileWord(myFile, layer4Tiles[index].layerDepth);
            WriteFileByte(myFile, layer4Tiles[index].stateGroup);
            WriteFileByte(myFile, layer4Tiles[index].stateMask);
            if (layer4Tiles[index].blends) {
                WriteFileByte(myFile, 1);
            } else {
                WriteFileByte(myFile, 0);
            }
            if (layer4Tiles[index].fromSecondImage) {
                WriteFileByte(myFile, 1);
            } else {
                WriteFileByte(myFile, 0);
            }
            WriteFileWord(myFile, layer4Tiles[index].blendMode);
            WriteFileWord(myFile, layer4Tiles[index].page);
            WriteFileWord(myFile, layer4Tiles[index].blendPage);
            WriteFileWord(myFile, layer4Tiles[index].pixelMode);
            scaledValue = (int)(layer4Tiles[index].depth * 10000000.0f);
            WriteFileLong(myFile, scaledValue);
            scaledValue = (int)(layer4Tiles[index].textureU * 10000000.0f);
            WriteFileLong(myFile, scaledValue);
            scaledValue = (int)(layer4Tiles[index].textureV * 10000000.0f);
            WriteFileLong(myFile, scaledValue);
            WriteFileWord(myFile, filler);
            WriteFileWord(myFile, filler);
        }
    }
    WriteFileBytes(myFile, "TEXTURE", 7);
    for (index = 0; index < 42; index++) {
        WriteFileWord(myFile, *(s16 *)((char *)tilePages[index] + 12));
        if (*(int *)((char *)tilePages[index] + 12)) {
            WriteFileWord(myFile, *(s16 *)((char *)tilePages[index] + 24));
            WriteFileWord(myFile, *(s16 *)((char *)tilePages[index] + 26));
            if (*(u16 *)((char *)tilePages[index] + 26) == 1) {
                WriteFileBytes(myFile, (char *)*(int *)((char *)tilePages[index] + 4), 0x10000);
            } else {
                WriteFileBytes(myFile, (char *)*(int *)((char *)tilePages[index] + 4), 0x20000);
            }
        }
    }
    WriteFileBytes(myFile, "END", 3);
    CloseFieldDataFile(myFile);
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Reads the next 16-bit value of the finished background.
 * HOW: Hands on to TakeBackgroundWord; the file is not used, since the data lies in memory.
 * Entry: a file that is not used and the room for the value.
 * Exit: always 1. */
/* @implements 0x0062B551 ff7 ReadBackgroundWord */
int ReadBackgroundWord(int unusedFile, s16 *value)
{
    TakeBackgroundWord(value);
    return 1;
}

/* WHAT IT DOES: Takes a 16-bit value from the finished background in memory.
 * HOW: Copies it and moves the reading place on by 2.
 * Entry: the room for the value.
 * Exit: nothing. */
/* @implements 0x0062B567 ff7 TakeBackgroundWord */
void TakeBackgroundWord(s16 *value)
{
    *value = *(s16 *)backgroundReadPlace;
    *(int *)&backgroundReadPlace += 2;
}

/* WHAT IT DOES: Reads the next byte of the finished background.
 * HOW: Hands on to TakeBackgroundByte; the file is not used, since the data lies in memory.
 * Entry: a file that is not used and the room for the value.
 * Exit: always 1. */
/* @implements 0x0062B588 ff7 ReadBackgroundByte */
int ReadBackgroundByte(int unusedFile, u8 *value)
{
    TakeBackgroundByte(value);
    return 1;
}

/* WHAT IT DOES: Takes a byte from the finished background in memory.
 * HOW: Copies it and moves the reading place on by 1.
 * Entry: the room for the value.
 * Exit: nothing. */
/* @implements 0x0062B59E ff7 TakeBackgroundByte */
void TakeBackgroundByte(u8 *value)
{
    *value = backgroundReadPlace->streamByte;
    (*(int *)&backgroundReadPlace)++;
}

/* WHAT IT DOES: Reads the next 32-bit value of the finished background.
 * HOW: Hands on to TakeBackgroundLong; the file is not used, since the data lies in memory.
 * Entry: a file that is not used and the room for the value.
 * Exit: always 1. */
/* @implements 0x0062B5BD ff7 ReadBackgroundLong */
int ReadBackgroundLong(int unusedFile, int *value)
{
    TakeBackgroundLong(value);
    return 1;
}

/* WHAT IT DOES: Takes a 32-bit value from the finished background in memory.
 * HOW: Copies it and moves the reading place on by 4.
 * Entry: the room for the value.
 * Exit: nothing. */
/* @implements 0x0062B5D3 ff7 TakeBackgroundLong */
void TakeBackgroundLong(int *value)
{
    *value = *(int *)backgroundReadPlace;
    *(int *)&backgroundReadPlace += 4;
}

/* WHAT IT DOES: Reads the next bytes of the finished background.
 * HOW: Hands on to TakeBackgroundBytes; the file is not used, since the data lies in memory.
 * Entry: a file that is not used, the room for the bytes and their number.
 * Exit: always 1. */
/* @implements 0x0062B5F2 ff7 ReadBackgroundBytes */
int ReadBackgroundBytes(int unusedFile, int target, int byteCount)
{
    TakeBackgroundBytes(target, byteCount);
    return 1;
}

/* WHAT IT DOES: Takes a number of bytes from the finished background in memory.
 * HOW: Copies them and moves the reading place on by their number.
 * Entry: the room for the bytes and their number.
 * Exit: nothing. */
/* @implements 0x0062B60C ff7 TakeBackgroundBytes */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void TakeBackgroundBytes(int target, int byteCount)
{
    memcpy((void *)target, (const void *)backgroundReadPlace, byteCount);
    *(int *)&backgroundReadPlace += byteCount;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Passes over the next bytes of the finished background.
 * HOW: Hands on to PassBackgroundBytes; the file is not used, since the data lies in memory.
 * Entry: a file that is not used and the number of bytes.
 * Exit: nothing. */
/* @implements 0x0062B63E ff7 SkipBackgroundBytes */
void SkipBackgroundBytes(int unusedFile, int byteCount)
{
    PassBackgroundBytes(byteCount);
}

/* WHAT IT DOES: Moves the reading place in the finished background on.
 * HOW: Adds the number of bytes.
 * Entry: the number of bytes.
 * Exit: nothing. */
/* @implements 0x0062B64F ff7 PassBackgroundBytes */
void PassBackgroundBytes(int byteCount)
{
    *(int *)&backgroundReadPlace += byteCount;
}

/* WHAT IT DOES: Reads the finished background of the field: the four layers of tiles and the
 *      texture pages.
 * HOW: Reads section 8 of the field file from front to back, in the form SaveFieldBackground
 *      writes. Depths and texture corners are whole numbers that are divided by ten million.
 *      Takes memory for the tiles, their drawing order and the pages, a page having 256 by 256
 *      pixels of one or two bytes. Some tiles of the second layer get another depth: in field
 *      67 those of layer depth 251, in field 204 nine tiles, in field 117 tile 78. The last two
 *      are changed even when there is no second layer.
 * Entry: nothing.
 * Exit: 1, or 0 when the field has no name or no such section; the globals of the layers are
 *        set and tilesComeReady is 1. */
/* @implements 0x0062B661 ff7 LoadFieldBackground */
int LoadFieldBackground(void)
{
    int ownUnused[32];
    int scaledValue[2];
    int tile;
    int unsetFile;
    int theNameText[9];
    u16 word;
    int versionWord;
    int marker[32];

    word = 0;
    if (!GetFieldName(fieldNumber, (PathBuffer *)theNameText)) {
        return 0;
    }
    backgroundReadPlace = GetFieldSection(8);
    if (!backgroundReadPlace) {
        return 0;
    }
    tilesComeReady = 1;
    ReadBackgroundWord(unsetFile, (s16 *)&versionWord);
    ReadBackgroundWord(unsetFile, (s16 *)&fieldImageKind);
    ReadBackgroundByte(unsetFile, (u8 *)&layer1Loaded);
    ReadBackgroundBytes(unsetFile, (int)marker, 7);
    for (tile = 0; tile < 20; tile++) {
        ReadBackgroundByte(unsetFile, (u8 *)(tile + (int)&paletteHasBlack[0]));
    }
    ReadBackgroundWord(unsetFile, (s16 *)&word);
    ReadBackgroundWord(unsetFile, (s16 *)&word);
    ReadBackgroundBytes(unsetFile, (int)marker, 4);
    if (layer1Loaded) {
        ReadBackgroundWord(unsetFile, (s16 *)&layer1Width);
        ReadBackgroundWord(unsetFile, &layer1Height);
        ReadBackgroundWord(unsetFile, (s16 *)&layer1TileCount);
        ReadBackgroundWord(unsetFile, &layer1PixelKind);
        ReadBackgroundWord(unsetFile, (s16 *)&word);
        ReadBackgroundWord(unsetFile, (s16 *)&word);
        layer1Tiles = AllocateMemory(layer1TileCount * 0x105c, "C:\\FF7\\field\\src\\ad_data.cpp", 0xcc7);
        layer1Order = AllocateMemory(layer1TileCount * 4, "C:\\FF7\\field\\src\\ad_data.cpp", 0xcc9);
        for (tile = 0; tile < layer1TileCount; tile++) {
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer1Tiles + tile * 0x105c));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer1Tiles + tile * 0x105c + 2));
            if (layer1HighestY > *(s16 *)((char *)layer1Tiles + tile * 4188 + 2)) {
                layer1HighestY = *(s16 *)((char *)layer1Tiles + tile * 4188 + 2);
            }
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer1Tiles + tile * 0x105c + 8));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer1Tiles + tile * 0x105c + 10));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer1Tiles + tile * 0x105c + 12));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer1Tiles + tile * 0x105c + 14));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer1Tiles + tile * 0x105c + 24));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer1Tiles + tile * 0x105c + 26));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer1Tiles + tile * 0x105c + 44));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer1Tiles + tile * 0x105c + 46));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer1Tiles + tile * 0x105c + 48));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer1Tiles + tile * 0x105c + 50));
            ReadBackgroundByte(unsetFile, (u8 *)((int)layer1Tiles + tile * 0x105c + 52));
            ReadBackgroundByte(unsetFile, (u8 *)((int)layer1Tiles + tile * 0x105c + 53));
            ReadBackgroundByte(unsetFile, (u8 *)&word);
            if (word == 1) {
                *(int *)((char *)layer1Tiles + tile * 4188 + 0x103c) = 1;
            } else {
                *(int *)((char *)layer1Tiles + tile * 4188 + 0x103c) = 0;
            }
            ReadBackgroundByte(unsetFile, (u8 *)((int)layer1Tiles + tile * 0x105c + 0x1050));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer1Tiles + tile * 0x105c + 0x1054));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer1Tiles + tile * 0x105c + 0x1056));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer1Tiles + tile * 0x105c + 0x1058));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer1Tiles + tile * 0x105c + 0x105a));
            ReadBackgroundLong(unsetFile, scaledValue);
            *(float *)((char *)layer1Tiles + tile * 4188 + 4) = (float)(u32)scaledValue[0] / 10000000.0f;
            ReadBackgroundLong(unsetFile, scaledValue);
            *(float *)((char *)layer1Tiles + tile * 4188 + 16) = (float)(u32)scaledValue[0] / 10000000.0f;
            ReadBackgroundLong(unsetFile, scaledValue);
            *(float *)((char *)layer1Tiles + tile * 4188 + 20) = (float)(u32)scaledValue[0] / 10000000.0f;
            ReadBackgroundWord(unsetFile, (s16 *)&word);
            ReadBackgroundWord(unsetFile, (s16 *)&word);
        }
        OrderTilesByPalette((int *)layer1Order, layer1TileCount, (BackgroundTile *)layer1Tiles, paletteCount);
    }
    ReadBackgroundByte(unsetFile, (u8 *)&layer2Loaded);
    if (layer2Loaded) {
        ReadBackgroundWord(unsetFile, &layer2Width);
        ReadBackgroundWord(unsetFile, &layer2Height);
        ReadBackgroundWord(unsetFile, (s16 *)&layer2TileCount);
        ReadBackgroundWord(unsetFile, &layer2FirstSolidPage);
        ReadBackgroundWord(unsetFile, &layer2EndSolidPage);
        ReadBackgroundWord(unsetFile, &layer2FirstPage);
        ReadBackgroundWord(unsetFile, (s16 *)&layer2EndPage);
        ReadBackgroundWord(unsetFile, &layer2FirstDirectPage);
        ReadBackgroundWord(unsetFile, &layer2EndDirectPage);
        ReadBackgroundWord(unsetFile, &layer2FirstDirectMixPage);
        ReadBackgroundWord(unsetFile, &layer2EndDirectMixPage);
        ReadBackgroundWord(unsetFile, (s16 *)&word);
        ReadBackgroundWord(unsetFile, (s16 *)&word);
        layer2Tiles = AllocateMemory(layer2TileCount * 0x105c, "C:\\FF7\\field\\src\\ad_data.cpp", 0xd12);
        layer2Order = AllocateMemory(layer2TileCount * 4, "C:\\FF7\\field\\src\\ad_data.cpp", 0xd14);
        for (tile = 0; tile < layer2TileCount; tile++) {
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer2Tiles + tile * 0x105c));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer2Tiles + tile * 0x105c + 2));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer2Tiles + tile * 0x105c + 8));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer2Tiles + tile * 0x105c + 10));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer2Tiles + tile * 0x105c + 12));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer2Tiles + tile * 0x105c + 14));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer2Tiles + tile * 0x105c + 24));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer2Tiles + tile * 0x105c + 26));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer2Tiles + tile * 0x105c + 44));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer2Tiles + tile * 0x105c + 46));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer2Tiles + tile * 0x105c + 48));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer2Tiles + tile * 0x105c + 50));
            ReadBackgroundByte(unsetFile, (u8 *)((int)layer2Tiles + tile * 0x105c + 52));
            ReadBackgroundByte(unsetFile, (u8 *)((int)layer2Tiles + tile * 0x105c + 53));
            ReadBackgroundByte(unsetFile, (u8 *)&word);
            if (word == 1) {
                *(int *)((char *)layer2Tiles + tile * 4188 + 0x103c) = 1;
            } else {
                *(int *)((char *)layer2Tiles + tile * 4188 + 0x103c) = 0;
            }
            ReadBackgroundByte(unsetFile, (u8 *)((int)layer2Tiles + tile * 0x105c + 0x1050));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer2Tiles + tile * 0x105c + 0x1054));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer2Tiles + tile * 0x105c + 0x1056));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer2Tiles + tile * 0x105c + 0x1058));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer2Tiles + tile * 0x105c + 0x105a));
            ReadBackgroundLong(unsetFile, scaledValue);
            *(float *)((char *)layer2Tiles + tile * 4188 + 4) = (float)(u32)scaledValue[0] / 10000000.0f;
            ReadBackgroundLong(unsetFile, scaledValue);
            *(float *)((char *)layer2Tiles + tile * 4188 + 16) = (float)(u32)scaledValue[0] / 10000000.0f;
            ReadBackgroundLong(unsetFile, scaledValue);
            *(float *)((char *)layer2Tiles + tile * 4188 + 20) = (float)(u32)scaledValue[0] / 10000000.0f;
            ReadBackgroundWord(unsetFile, (s16 *)&word);
            ReadBackgroundWord(unsetFile, (s16 *)&word);
            if (fieldNumber == 67 && *(u16 *)((char *)layer2Tiles + tile * 4188 + 50) == 251) {
                *(int *)((char *)layer2Tiles + tile * 4188 + 4) = 0x3f71a9fc;
            }
        }
        OrderTilesByPalette((int *)layer2Order, layer2TileCount, (BackgroundTile *)layer2Tiles, paletteCount);
    }
    if (fieldNumber == 204) {
        for (tile = 0; tile < 9; tile++) {
            *(int *)((char *)layer2Tiles + field204FarTiles[tile] * 4188 + 4) = 0x3f7ecb53;
        }
    }
    if (fieldNumber == 117) {
        layer2Tiles->tile78Depth = 0x3f7851ec;
    }
    ReadBackgroundByte(unsetFile, (u8 *)&layer3Loaded);
    if (layer3Loaded) {
        ReadBackgroundWord(unsetFile, &layer3Width);
        ReadBackgroundWord(unsetFile, &layer3Height);
        ReadBackgroundWord(unsetFile, (s16 *)&layer3TileCount);
        ReadBackgroundWord(unsetFile, &layer3HeadWord);
        ReadBackgroundWord(unsetFile, &layer3FirstMixPage);
        ReadBackgroundWord(unsetFile, &layer3EndMixPage);
        ReadBackgroundWord(unsetFile, &layer3FirstDirectMixPage);
        ReadBackgroundWord(unsetFile, &layer3EndDirectMixPage);
        ReadBackgroundWord(unsetFile, (s16 *)&word);
        ReadBackgroundWord(unsetFile, (s16 *)&word);
        layer3Tiles = (BackgroundTile *)AllocateMemory(layer3TileCount * 0x105c, "C:\\FF7\\field\\src\\ad_data.cpp", 0xd6a);
        layer3Order = (s16 *)AllocateMemory(layer3TileCount * 4, "C:\\FF7\\field\\src\\ad_data.cpp", 0xd6c);
        for (tile = 0; tile < layer3TileCount; tile++) {
            layer3Tiles[tile].blendPage = 0;
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer3Tiles + tile * 0x105c));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer3Tiles + tile * 0x105c + 2));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer3Tiles + tile * 0x105c + 8));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer3Tiles + tile * 0x105c + 10));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer3Tiles + tile * 0x105c + 12));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer3Tiles + tile * 0x105c + 14));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer3Tiles + tile * 0x105c + 24));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer3Tiles + tile * 0x105c + 26));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer3Tiles + tile * 0x105c + 44));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer3Tiles + tile * 0x105c + 46));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer3Tiles + tile * 0x105c + 48));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer3Tiles + tile * 0x105c + 50));
            ReadBackgroundByte(unsetFile, (u8 *)((int)layer3Tiles + tile * 0x105c + 52));
            ReadBackgroundByte(unsetFile, (u8 *)((int)layer3Tiles + tile * 0x105c + 53));
            ReadBackgroundByte(unsetFile, (u8 *)&word);
            if (word == 1) {
                layer3Tiles[tile].blends = 1;
            } else {
                layer3Tiles[tile].blends = 0;
            }
            ReadBackgroundByte(unsetFile, (u8 *)((int)layer3Tiles + tile * 0x105c + 0x1050));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer3Tiles + tile * 0x105c + 0x1054));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer3Tiles + tile * 0x105c + 0x1056));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer3Tiles + tile * 0x105c + 0x1058));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer3Tiles + tile * 0x105c + 0x105a));
            ReadBackgroundLong(unsetFile, scaledValue);
            layer3Tiles[tile].depth = (float)(u32)scaledValue[0] / 10000000.0f;
            ReadBackgroundLong(unsetFile, scaledValue);
            layer3Tiles[tile].textureU = (float)(u32)scaledValue[0] / 10000000.0f;
            ReadBackgroundLong(unsetFile, scaledValue);
            layer3Tiles[tile].textureV = (float)(u32)scaledValue[0] / 10000000.0f;
            ReadBackgroundWord(unsetFile, (s16 *)&word);
            ReadBackgroundWord(unsetFile, (s16 *)&word);
        }
        OrderTilesByPalette((int *)layer3Order, layer3TileCount, layer3Tiles, paletteCount);
    }
    ReadBackgroundByte(unsetFile, (u8 *)&layer4Loaded);
    if (layer4Loaded) {
        ReadBackgroundWord(unsetFile, &layer4Width);
        ReadBackgroundWord(unsetFile, &layer4Height);
        ReadBackgroundWord(unsetFile, (s16 *)&layer4TileCount);
        ReadBackgroundWord(unsetFile, &layer4HeadWord);
        ReadBackgroundWord(unsetFile, &layer4FirstPage);
        ReadBackgroundWord(unsetFile, (s16 *)&layer4EndPage);
        ReadBackgroundWord(unsetFile, &layer4FirstDirectMixPage);
        ReadBackgroundWord(unsetFile, &layer4EndDirectMixPage);
        ReadBackgroundWord(unsetFile, (s16 *)&word);
        ReadBackgroundWord(unsetFile, (s16 *)&word);
        layer4Tiles = (BackgroundTile *)AllocateMemory(layer4TileCount * 0x105c, "C:\\FF7\\field\\src\\ad_data.cpp", 0xdb2);
        layer4Order = (s16 *)AllocateMemory(layer4TileCount * 4, "C:\\FF7\\field\\src\\ad_data.cpp", 0xdb4);
        for (tile = 0; tile < layer4TileCount; tile++) {
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer4Tiles + tile * 0x105c));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer4Tiles + tile * 0x105c + 2));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer4Tiles + tile * 0x105c + 8));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer4Tiles + tile * 0x105c + 10));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer4Tiles + tile * 0x105c + 12));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer4Tiles + tile * 0x105c + 14));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer4Tiles + tile * 0x105c + 24));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer4Tiles + tile * 0x105c + 26));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer4Tiles + tile * 0x105c + 44));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer4Tiles + tile * 0x105c + 46));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer4Tiles + tile * 0x105c + 48));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer4Tiles + tile * 0x105c + 50));
            ReadBackgroundByte(unsetFile, (u8 *)((int)layer4Tiles + tile * 0x105c + 52));
            ReadBackgroundByte(unsetFile, (u8 *)((int)layer4Tiles + tile * 0x105c + 53));
            ReadBackgroundByte(unsetFile, (u8 *)&word);
            if (word == 1) {
                layer4Tiles[tile].blends = 1;
            } else {
                layer4Tiles[tile].blends = 0;
            }
            ReadBackgroundByte(unsetFile, (u8 *)((int)layer4Tiles + tile * 0x105c + 0x1050));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer4Tiles + tile * 0x105c + 0x1054));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer4Tiles + tile * 0x105c + 0x1056));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer4Tiles + tile * 0x105c + 0x1058));
            ReadBackgroundWord(unsetFile, (s16 *)((int)layer4Tiles + tile * 0x105c + 0x105a));
            ReadBackgroundLong(unsetFile, scaledValue);
            layer4Tiles[tile].depth = (float)(u32)scaledValue[0] / 10000000.0f;
            ReadBackgroundLong(unsetFile, scaledValue);
            layer4Tiles[tile].textureU = (float)(u32)scaledValue[0] / 10000000.0f;
            ReadBackgroundLong(unsetFile, scaledValue);
            layer4Tiles[tile].textureV = (float)(u32)scaledValue[0] / 10000000.0f;
            ReadBackgroundWord(unsetFile, (s16 *)&word);
            ReadBackgroundWord(unsetFile, (s16 *)&word);
        }
        OrderTilesByPalette((int *)layer4Order, layer4TileCount, layer4Tiles, paletteCount);
    }
    SkipBackgroundBytes(unsetFile, 7);
    for (tile = 0; tile < 42; tile++) {
        ReadBackgroundWord(unsetFile, (s16 *)(tilePages[tile] + 12));
        if (*(int *)((char *)tilePages[tile] + 12)) {
            ReadBackgroundWord(unsetFile, (s16 *)(tilePages[tile] + 24));
            ReadBackgroundWord(unsetFile, (s16 *)(tilePages[tile] + 26));
            if (*(u16 *)((char *)tilePages[tile] + 26) == 1) {
                *(int *)((char *)tilePages[tile] + 4) = (int)AllocateClearedMemory(0x10000, 1, "C:\\FF7\\field\\src\\ad_data.cpp", 0xdf2);
                ReadBackgroundBytes(unsetFile, *(int *)((char *)tilePages[tile] + 4), 0x10000);
            } else {
                *(int *)((char *)tilePages[tile] + 4) = (int)AllocateClearedMemory(0x10000, 2, "C:\\FF7\\field\\src\\ad_data.cpp", 0xdff);
                ReadBackgroundBytes(unsetFile, *(int *)((char *)tilePages[tile] + 4), 0x20000);
            }
            *(int *)((char *)tilePages[tile] + 20) = 0;
            *(int *)((char *)tilePages[tile] + 16) = 0;
        }
    }
    return 1;
}
