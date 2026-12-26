#include "game.h"

/* WHAT IT DOES: Clears the field of the fort battle: units, explosions, numbers of damage and
 *      the red line.
 * HOW: Sets the view to 96 from the left at the upper end of the map. Marks all 70 places for
 *      units, the 8 for explosions and the 16 for numbers as free.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F2B60 ff7 ClearFortField */
void ClearFortField(void)
{
    int index;
    int entry;
    FortExplosion *blast;
    s16 *unitFlags;

    fortViewX = 96;
    fortViewY = 0;
    fortUnusedStartValue = 0;
    unitFlags = (s16 *)&fortUnits[0].flags;
    for (index = 0; index < 70; index++) {
        *unitFlags = 0;
        unitFlags += 60;
    }
    blast = (FortExplosion *)&fortExplosions[0].x;
    for (entry = 0; entry < 8; entry++) {
        blast->frame = 255;
        blast->frameTime = 0;
        *(int *)&blast += 16;
    }
    for (entry = 0; entry < 16; entry++) {
        damageNumbers[entry].frame = 0;
    }
    fortLimitRed = 0;
    fortLimitGreen = 0;
    fortLimitBlue = 0;
    fortLimitLeft = 0;
    fortLimitRight = 512;
    fortLimitRightY = 512;
    fortLimitLeftY = fortLimitRightY;
}

/* WHAT IT DOES: Puts the loaded pictures into the list of sheets the fort battle draws with.
 * HOW: Copies the 13 pictures and sets for each whether it is drawn in the first pass or in the
 *      second. The blended sheets 3, 4, 9 and 10, the shade behind the list of units and the
 *      red line belong to the second.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F2C54 ff7 AssignFortSheets */
void AssignFortSheets(void)
{
    int sheet;

    fortSheets[0].graphic = (DrawingList *)fortBlastSprite;
    fortSheets[0].drawPass = 0;
    fortUnitSheet = fortUnitSprite;
    fortUnitSheetPass = 0;
    fortCursorSheet = fortCursorSprite;
    fortCursorSheetPass = 0;
    fortBlendUnitSheet = fortBlendUnitSprite;
    fortBlendCursorSheet = fortBlendCursorSprite;
    fortBlendUnitSheetPass = 1;
    fortBlendCursorSheetPass = 1;
    fortMessageSheet = fortMessageSprite;
    fortNameSheet = fortNameSprite;
    fortExtraMessageSheet = fortExtraMessageSprite;
    fortPortraitSheet = fortPortraitSprite;
    fortMessageSheetPass = 0;
    fortNameSheetPass = 0;
    fortExtraMessageSheetPass = 0;
    fortPortraitSheetPass = 0;
    fortBlastSheet = fortBlendBlastSprite;
    fortBlastSheetPass = 1;
    fortFaintBlastSheet = fortFaintBlastSprite;
    fortListShade = fortListShadeSprite;
    fortLimitLine = fortLimitLineSprite;
    fortFaintBlastSheetPass = 1;
    fortListShadePass = 1;
    fortLimitLinePass = 1;
    for (sheet = 6; sheet < 7; sheet++) {
        fortLargeSheets[sheet].isLoaded = 0;
    }
    ClearFortSheetUse();
}

/* WHAT IT DOES: Marks all sheets as not drawn with.
 * HOW: Goes through the 13 sheets and the four parts of each large sheet that is loaded. Large
 *      sheets 2 and 3, the blended ones, are put in the second pass, the others in the first.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F2D78 ff7 ClearFortSheetUse */
void ClearFortSheetUse(void)
{
    u16 part;
    u16 sheet;

    for (sheet = 0; sheet < 13; sheet++) {
        fortSheets[sheet].isUsed = 0;
    }
    for (sheet = 0; sheet < 7; sheet++) {
        if (fortLargeSheets[sheet].isLoaded) {
            if (sheet != 2 && sheet != 3) {
                fortLargeSheets[sheet].drawPass = 0;
            } else {
                fortLargeSheets[sheet].drawPass = 1;
            }
            for (part = 0; part < 4; part++) {
                *(int *)((char *)fortLargeSheets + sheet * 56 + part * 12 + 4) = 0;
            }
        }
    }
}

/* WHAT IT DOES: Keeps the folder the files of the fort battle are read from.
 * HOW: Copies the text.
 * Entry: the path.
 * Exit: nothing. */
/* @implements 0x005F2E88 ff7 SetCondorPath */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void SetCondorPath(void *folderPath)
{
    strcpy(condorPath, (const char *)folderPath);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Loads a whole file of the fort battle into memory.
 * HOW: With the archive in use, only the name and the ending of the path count and the file is
 *      looked up in archive 6. Else the file is opened below the folder of the fort battle.
 *      Takes two bytes more than the file has and puts a 0 after its end.
 * Entry: the path of the file.
 * Exit: the memory with the file, or 0 when it is not found or there is no memory. */
/* @implements 0x005F2EB6 ff7 LoadCondorFile */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
MemoryBlock *LoadCondorFile(int filePath)
{
    int drive;
    int ownFolder[64];
    int endingRoom[64];
    void *file;
    void *archiveFile;
    MemoryBlock *memory;
    int nameText[64];
    int path[64];
    int size;

    memory = 0;
    if (!condorUsesArchive) {
        strcpy((char *)path, (const char *)condorPath);
        strcat((char *)path, (const char *)filePath);
        file = OpenFieldDataFile((char *)path, "rb");
        if (!file) {
            return 0;
        }
        size = GetFileLength(file);
        memory = AllocateMemory(size + 2, "C:\\FF7\\condor\\cd_init.cpp", 204);
        if (!memory) {
            return 0;
        }
        ReadFileBytes(file, (int)memory, size);
        *(u8 *)((char *)memory + size) = 0;
        CloseFieldDataFile(file);
    } else {
        _splitpath(filePath, (int)&drive, (int)ownFolder, (int)nameText, (int)endingRoom);
        strcat((char *)nameText, (const char *)endingRoom);
        archiveFile = (void *)FindArchiveFile((char *)nameText, 6);
        if (archiveFile) {
            size = GetArchiveFileSize(archiveFile, 6);
            memory = AllocateMemory(size + 2, "C:\\FF7\\condor\\cd_init.cpp", 221);
            if (!memory) {
                return 0;
            }
            ReadArchiveFile(archiveFile, 6, (int)memory, size);
            *(u8 *)((char *)memory + size) = 0;
        } else {
            return 0;
        }
    }
    return memory;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Reads the number of pieces of ground and loads the pieces.
 * HOW: Sets the view to its place at the start, 96 from the left and 408 from above. The number
 *      stands in the first two bytes of the file, low byte first. The pieces themselves come
 *      from vert.bin. Two places behind the list are worked out and never used.
 * Entry: the loaded file id.bin and the list for the pieces.
 * Exit: nothing; the list and its length are set. */
/* @implements 0x005F30D0 ff7 ReadFortGround */
void ReadFortGround(FortGroundHeader *groundFile, FortGroundPiece *groundPieces)
{
    int notUsed;
    int lateEnd;
    FortGroundHeader *reader;
    int listEnd;
    int thisUnused[4];
    FortGroundPiece *groundListRef;
    FortGroundHeader *ownEntries;
    int unused;

    fortViewX = 96;
    fortViewY = 408;
    groundListRef = groundPieces;
    listEnd = (int)groundPieces + 0x9800;
    lateEnd = (int)groundPieces + 0xd000;
    reader = groundFile;
    fortGroundCount = reader->countLow + reader->countHigh * 256;
    reader += 4;
    ownEntries = reader;
    LoadFortGroundPieces("data\\vert.bin", groundPieces);
}

/* WHAT IT DOES: Loads the camera of the fort battle and works out the matrix the map is seen
 *      with.
 * HOW: The file holds nine short numbers of the turn, three numbers of the move at 20 and the
 *      distance of the camera at 36. The matrix is then multiplied with a tilt of 70 in PSX
 *      angles and set as the present one.
 * Entry: the path of the file.
 * Exit: 1, or 0 when the file cannot be loaded. */
/* @implements 0x005F314A ff7 LoadFortCamera */
int LoadFortCamera(int filePath)
{
    u16 element;
    FortCameraFile *cameraFile;

    fortCameraFile = LoadCondorFile(filePath);
    if (!fortCameraFile) {
        return 0;
    }
    cameraFile = (FortCameraFile *)fortCameraFile;
    for (element = 0; element < 9; element++) {
        *(s16 *)((char *)fortMapMatrix + (element / 3) * 6 + (element % 3) * 2) = *(s16 *)((char *)cameraFile + element * 2);
    }
    for (element = 0; element < 3; element++) {
        fortMapMove[element] = *(int *)((char *)cameraFile + element * 4 + 20);
    }
    fortCameraDistance = cameraFile->distance;
    PsxSetGeomScreen(fortCameraDistance);
    PsxSetRotMatrix((PsxTurnMatrix *)&fortMapMatrix[0].turn);
    PsxSetTransMatrix((PsxMatrixNode *)&fortMapMatrix[0].turn);
    fortCameraPitch = 70;
    fortCameraYaw = 0;
    fortCameraRoll = 0;
    fortCameraX = 0;
    fortCameraY = 0;
    fortCameraZ = 0;
    PsxRotMatrix((EffectScratchVector *)&fortCameraPitch, (PsxTurnMatrix *)fortCameraMatrix);
    PsxTransMatrix((PsxMatrixNode *)fortCameraMatrix, (EffectScratchWork *)&fortCameraX);
    PsxMulMatrix2((PsxMatrix *)fortCameraMatrix, (PsxMatrixNode *)&fortMapMatrix[0].turn);
    PsxSetRotMatrix((PsxTurnMatrix *)&fortMapMatrix[0].turn);
    PsxSetTransMatrix((PsxMatrixNode *)&fortMapMatrix[0].turn);
    return 1;
}

/* WHAT IT DOES: Loads the ground of the map.
 * HOW: Loads the file with the number of pieces and has the pieces read.
 * Entry: the path of the file.
 * Exit: 1, or 0 when the file cannot be loaded. */
/* @implements 0x005F32E8 ff7 LoadFortGround */
int LoadFortGround(int filePath)
{
    fortGroundFile = LoadCondorFile(filePath);
    if (!fortGroundFile) {
        return 0;
    }
    ReadFortGround((FortGroundHeader *)fortGroundFile, (FortGroundPiece *)fortGround);
    return 1;
}

/* WHAT IT DOES: Loads the file with the kinds of units, the routes, the animations and the
 *      waves of enemies.
 * HOW: Keeps the whole file in memory; it starts with the places of its tables.
 * Entry: the path of the file.
 * Exit: 1, or 0 when the file cannot be loaded. */
/* @implements 0x005F3324 ff7 LoadFortData */
int LoadFortData(int filePath)
{
    fortData = LoadCondorFile(filePath);
    if (fortData) {
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Loads the file with the help picture.
 * HOW: Keeps the file as it is; the picture is made from it later.
 * Entry: the path of the file.
 * Exit: 1, or 0 when the file cannot be loaded. */
/* @implements 0x005F334C ff7 LoadFortHelp */
int LoadFortHelp(int filePath)
{
    fortHelpFile = LoadCondorFile(filePath);
    if (fortHelpFile) {
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Loads one more file of the fort battle.
 * HOW: Keeps the file in memory. Nothing calls it, and what the file is for is not known.
 * Entry: the path of the file.
 * Exit: 1, or 0 when the file cannot be loaded. */
/* @implements 0x005F3374 ff7 LoadFortSpareFile */
int LoadFortSpareFile(int filePath)
{
    fortSpareFile = LoadCondorFile(filePath);
    if (fortSpareFile) {
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Loads all pictures of the fort battle: the map, the explosions, the windows and
 *      the texts.
 * HOW: The map has eight pictures, map0 to map7. For the double size most sheets come in four
 *      parts, a to d, one for each quarter; the second sheet of the windows has two. The sheets
 *      of the units and of the explosions are loaded again with other blend modes. The shade
 *      behind the list and the red line have no picture. At the end the sheets are put in their
 *      list and marked as unused.
 * Entry: the graphics record and the options for loading.
 * Exit: 1, or 0 when a picture is missing; the parts for the double size are not checked. */
/* @implements 0x005F339C ff7 LoadFortPictures */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int LoadFortPictures(GraphicsState *graphics, GraphicsLoadOptions *loadOptions)
{
    int thisPictureName;
    u16 index;
    int theBlendMode;
    int nameText[16];
    int pictureFolder[32];

    strcpy((char *)pictureFolder, (const char *)condorPath);
    strcat((char *)pictureFolder, (const char *)condorDataFolder);
    loadOptions->path = pictureFolder;
    loadOptions->flags |= 0x10;
    if (condorUsesArchive) {
        loadOptions->fromArchive = 1;
        loadOptions->archiveNumber = 6;
        loadOptions->nameRoutine = 0;
    }
    loadOptions->imageFlags |= 0x400;
    if (condorScreenMode == 2) {
        loadOptions->imageFlags |= 0x40;
    } else {
        loadOptions->imageFlags |= 0x20;
    }
    for (index = 0; index < 8; index++) {
        sprintf((int)nameText, (int)"map%d.tim", index);
        fortMapPictures[index].graphic = (int)CreateSprite(1, 12, loadOptions, (char *)nameText, (SoftwareRenderer *)graphics->spriteKit);
        fortMapPictures[index].isUsed = 0;
    }
    if (condorScreenMode == 2) {
        loadOptions->imageFlags &= ~0x40;
    } else {
        loadOptions->imageFlags &= ~0x20;
    }
    loadOptions->imageFlags &= ~0x400;
    thisPictureName = (int)"eft00.tim";
    fortBlastSprite = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
    if (!fortBlastSprite) {
        return 0;
    }
    if (condorScreenMode != 2) {
        thisPictureName = (int)"emes00.tim";
        fortMessageSprite = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        if (!fortMessageSprite) {
            return 0;
        }
        thisPictureName = (int)"emes01.tim";
        fortNameSprite = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        if (!fortNameSprite) {
            return 0;
        }
        thisPictureName = (int)"eunit00.tim";
        fortUnitSprite = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        if (!fortUnitSprite) {
            return 0;
        }
        thisPictureName = (int)"eunit01.tim";
        fortCursorSprite = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        if (!fortCursorSprite) {
            return 0;
        }
    } else {
        thisPictureName = (int)"eunit00a.tim";
        fortLargeSheets[0].topLeft = CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        thisPictureName = (int)"eunit00b.tim";
        fortLargeSheets[0].topRight = CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        thisPictureName = (int)"eunit00c.tim";
        fortLargeSheets[0].bottomLeft = CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        thisPictureName = (int)"eunit00d.tim";
        fortLargeSheets[0].bottomRight = CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        thisPictureName = (int)"eunit01a.tim";
        fortCursorTopLeft = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        thisPictureName = (int)"eunit01b.tim";
        fortCursorTopRight = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        thisPictureName = (int)"eunit01c.tim";
        fortCursorBottomLeft = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        thisPictureName = (int)"eunit01d.tim";
        fortCursorBottomRight = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        thisPictureName = (int)"emes00a.tim";
        fortMessageTopLeft = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        thisPictureName = (int)"emes00b.tim";
        fortMessageTopRight = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        thisPictureName = (int)"emes00c.tim";
        fortMessageBottomLeft = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        thisPictureName = (int)"emes00d.tim";
        fortMessageBottomRight = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        thisPictureName = (int)"emes01a.tim";
        fortNameTopLeft = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        thisPictureName = (int)"emes01b.tim";
        fortNameTopRight = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        fortNameBottomLeft = 0;
        fortNameBottomRight = 0;
        fortLargeSheets[0].isLoaded = 1;
        fortCursorLargeLoaded = 1;
        fortMessageLargeLoaded = 1;
        fortNameLargeLoaded = 1;
    }
    thisPictureName = (int)"mes02.tim";
    fortExtraMessageSprite = (int)CreateSprite(0, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
    if (!fortExtraMessageSprite) {
        return 0;
    }
    thisPictureName = (int)"emes08.tim";
    fortPortraitSprite = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
    if (!fortPortraitSprite) {
        return 0;
    }
    theBlendMode = 0;
    InitBlendLoadOptions(theBlendMode, loadOptions);
    loadOptions->path = pictureFolder;
    loadOptions->flags |= 0x10;
    if (condorScreenMode != 2) {
        thisPictureName = (int)"eunit00.tim";
        fortBlendUnitSprite = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        if (!fortBlendUnitSprite) {
            return 0;
        }
    } else {
        thisPictureName = (int)"eunit00a.tim";
        fortBlendUnitTopLeft = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        thisPictureName = (int)"eunit00b.tim";
        fortBlendUnitTopRight = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        thisPictureName = (int)"eunit00c.tim";
        fortBlendUnitBottomLeft = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        thisPictureName = (int)"eunit00d.tim";
        fortBlendUnitBottomRight = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        fortBlendUnitLargeLoaded = 1;
    }
    theBlendMode = 0;
    InitBlendLoadOptions(theBlendMode, loadOptions);
    loadOptions->path = pictureFolder;
    loadOptions->flags |= 0x10;
    if (condorScreenMode != 2) {
        thisPictureName = (int)"eunit01.tim";
        fortBlendCursorSprite = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        if (!fortBlendCursorSprite) {
            return 0;
        }
    } else {
        thisPictureName = (int)"eunit01a.tim";
        fortBlendCursorTopLeft = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        thisPictureName = (int)"eunit01b.tim";
        fortBlendCursorTopRight = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        thisPictureName = (int)"eunit01c.tim";
        fortBlendCursorBottomLeft = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        thisPictureName = (int)"eunit01d.tim";
        fortBlendCursorBottomRight = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
        fortBlendCursorLargeLoaded = 1;
    }
    theBlendMode = 0;
    InitBlendLoadOptions(theBlendMode, loadOptions);
    loadOptions->path = pictureFolder;
    loadOptions->flags |= 0x10;
    thisPictureName = (int)"eft00.tim";
    fortBlendBlastSprite = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
    if (!fortBlendBlastSprite) {
        return 0;
    }
    theBlendMode = 3;
    InitBlendLoadOptions(theBlendMode, loadOptions);
    loadOptions->path = pictureFolder;
    loadOptions->flags |= 0x10;
    thisPictureName = (int)"eft00.tim";
    fortFaintBlastSprite = (int)CreateSprite(1, 12, loadOptions, (char *)thisPictureName, (SoftwareRenderer *)graphics->spriteKit);
    if (!fortFaintBlastSprite) {
        return 0;
    }
    theBlendMode = 0;
    InitBlendLoadOptions(theBlendMode, loadOptions);
    fortListShadeSprite = (int)CreateSprite(1, 8, loadOptions, 0, (SoftwareRenderer *)graphics->spriteKit);
    if (!fortListShadeSprite) {
        return 0;
    }
    theBlendMode = 1;
    InitBlendLoadOptions(theBlendMode, loadOptions);
    fortLimitLineSprite = (int)CreateSprite(1, 8, loadOptions, 0, (SoftwareRenderer *)graphics->spriteKit);
    if (!fortLimitLineSprite) {
        return 0;
    }
    AssignFortSheets();
    ResetFortSheets(graphics);
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Frees the pictures and the files of the fort battle.
 * HOW: Frees each thing that is there and forgets it. The sheets of the double size are freed
 *      part by part.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F3E24 ff7 FreeFortPictures */
void FreeFortPictures(void)
{
    u16 part;
    u16 sheet;

    for (sheet = 0; sheet < 8; sheet++) {
        FreeSprite((DrawingList *)fortMapPictures[sheet].graphic);
        fortMapPictures[sheet].graphic = 0;
    }
    if (fortData) {
        FreeMemory((int)fortData, "C:\\FF7\\condor\\cd_init.cpp", 0x450);
        fortData = 0;
    }
    if (fortHelpFile) {
        FreeMemory((int)fortHelpFile, "C:\\FF7\\condor\\cd_init.cpp", 0x455);
        fortHelpFile = 0;
    }
    if (fortSpareFile) {
        FreeMemory((int)fortSpareFile, "C:\\FF7\\condor\\cd_init.cpp", 0x45a);
        fortSpareFile = 0;
    }
    if (fortGroundFile) {
        FreeMemory((int)fortGroundFile, "C:\\FF7\\condor\\cd_init.cpp", 0x45f);
        fortGroundFile = 0;
    }
    if (fortCameraFile) {
        FreeMemory((int)fortCameraFile, "C:\\FF7\\condor\\cd_init.cpp", 0x464);
        fortCameraFile = 0;
    }
    if (fortBlastSprite) {
        FreeSprite((DrawingList *)fortBlastSprite);
        fortBlastSprite = 0;
    }
    if (fortUnitSprite) {
        FreeSprite((DrawingList *)fortUnitSprite);
        fortUnitSprite = 0;
    }
    if (fortCursorSprite) {
        FreeSprite((DrawingList *)fortCursorSprite);
        fortCursorSprite = 0;
    }
    if (fortBlendUnitSprite) {
        FreeSprite((DrawingList *)fortBlendUnitSprite);
        fortBlendUnitSprite = 0;
    }
    if (fortBlendCursorSprite) {
        FreeSprite((DrawingList *)fortBlendCursorSprite);
        fortBlendCursorSprite = 0;
    }
    if (fortMessageSprite) {
        FreeSprite((DrawingList *)fortMessageSprite);
        fortMessageSprite = 0;
    }
    if (fortNameSprite) {
        FreeSprite((DrawingList *)fortNameSprite);
        fortNameSprite = 0;
    }
    if (fortExtraMessageSprite) {
        FreeSprite((DrawingList *)fortExtraMessageSprite);
        fortExtraMessageSprite = 0;
    }
    if (fortPortraitSprite) {
        FreeSprite((DrawingList *)fortPortraitSprite);
        fortPortraitSprite = 0;
    }
    if (fortBlendBlastSprite) {
        FreeSprite((DrawingList *)fortBlendBlastSprite);
        fortBlendBlastSprite = 0;
    }
    if (fortListShadeSprite) {
        FreeSprite((DrawingList *)fortListShadeSprite);
        fortListShadeSprite = 0;
    }
    if (fortLimitLineSprite) {
        FreeSprite((DrawingList *)fortLimitLineSprite);
        fortLimitLineSprite = 0;
    }
    if (fortFaintBlastSprite) {
        FreeSprite((DrawingList *)fortFaintBlastSprite);
        fortFaintBlastSprite = 0;
    }
    for (sheet = 0; sheet < 7; sheet++) {
        if (fortLargeSheets[sheet].isLoaded) {
            for (part = 0; part < 4; part++) {
                if (*(int *)((char *)fortLargeSheets + sheet * 56 + part * 12)) {
                    FreeSprite((DrawingList *)*(int *)((char *)fortLargeSheets + sheet * 56 + part * 12));
                    *(int *)((char *)fortLargeSheets + sheet * 56 + part * 12) = 0;
                }
            }
        }
    }
}

/* WHAT IT DOES: Loads all files of the fort battle but the models.
 * HOW: Reads the data, the camera, the ground and the help picture, which has a file of its own
 *      for the double size, and then the pictures.
 * Entry: the graphics record, the options for loading and the middle of the screen.
 * Exit: 1, or 0 when a file is missing. */
/* @implements 0x005F41E3 ff7 LoadFortFiles */
int LoadFortFiles(GraphicsState *graphics, GraphicsLoadOptions *loadOptions, int centreX, int centreY)
{
    int fileName;

    fortButtonsHeld = 0;
    PsxSetGeomOffset(centreX, centreY);
    fileName = (int)"data\\data.bin";
    if (!LoadFortData(fileName)) {
        return 0;
    }
    fileName = (int)"data\\camera.bin";
    if (!LoadFortCamera(fileName)) {
        return 0;
    }
    fileName = (int)"data\\id.bin";
    if (!LoadFortGround(fileName)) {
        return 0;
    }
    PsxSetColumnOrder(1);
    if (condorScreenMode == 2) {
        fileName = (int)"data\\ehelp1.tim";
    } else {
        fileName = (int)"data\\ehelp.tim";
    }
    if (!LoadFortHelp(fileName)) {
        return 0;
    }
    MakeFortHelpPicture((int *)fortHelpFile);
    if (!LoadFortPictures(graphics, loadOptions)) {
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Loads the pieces of ground of the map.
 * HOW: Copies the pieces one by one, 76 bytes each: 64 bytes in blocks of eight, then the
 *      edges, the tilt and the lean. Frees the file after that. A missing file is not caught.
 * Entry: the path of the file and the list for the pieces.
 * Exit: always 1; the list is filled. */
/* @implements 0x005F42BB ff7 LoadFortGroundPieces */
int LoadFortGroundPieces(char *filePath, FortGroundPiece *groundPieces)
{
    u16 piece;
    MemoryBlock *pieceFile;

    fortPieceFile = LoadCondorFile((int)filePath);
    if (fortPieceFile) {
        pieceFile = fortPieceFile;
    }
    for (piece = 0; piece < fortGroundCount; piece++) {
        *(Block8 *)((char *)groundPieces + piece * 76) = *(Block8 *)((char *)pieceFile + piece * 76);
        *(Block8 *)((char *)groundPieces + piece * 76 + 8) = *(Block8 *)((char *)pieceFile + piece * 76 + 8);
        *(Block8 *)((char *)groundPieces + piece * 76 + 16) = *(Block8 *)((char *)pieceFile + piece * 76 + 16);
        *(Block8 *)((char *)groundPieces + piece * 76 + 24) = *(Block8 *)((char *)pieceFile + piece * 76 + 24);
        *(Block8 *)((char *)groundPieces + piece * 76 + 32) = *(Block8 *)((char *)pieceFile + piece * 76 + 32);
        *(Block8 *)((char *)groundPieces + piece * 76 + 40) = *(Block8 *)((char *)pieceFile + piece * 76 + 40);
        *(Block8 *)((char *)groundPieces + piece * 76 + 48) = *(Block8 *)((char *)pieceFile + piece * 76 + 48);
        *(Block8 *)((char *)groundPieces + piece * 76 + 56) = *(Block8 *)((char *)pieceFile + piece * 76 + 56);
        groundPieces[piece].left = *(s16 *)((char *)pieceFile + piece * 76 + 64);
        groundPieces[piece].right = *(s16 *)((char *)pieceFile + piece * 76 + 66);
        groundPieces[piece].top = *(s16 *)((char *)pieceFile + piece * 76 + 68);
        groundPieces[piece].bottom = *(s16 *)((char *)pieceFile + piece * 76 + 70);
        groundPieces[piece].pitch = *(s16 *)((char *)pieceFile + piece * 76 + 72);
        groundPieces[piece].roll = *(s16 *)((char *)pieceFile + piece * 76 + 74);
    }
    FreeMemory((int)fortPieceFile, "C:\\FF7\\condor\\cd_init.cpp", 0x565);
    fortPieceFile = 0;
    return 1;
}
