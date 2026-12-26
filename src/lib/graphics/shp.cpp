#include "game.h"

/* WHAT IT DOES: Frees a table of shapes read from a file.
 * HOW: Frees the list of the shapes, the file and the table.
 * Entry: shapeTable the table or 0.
 * Exit: nothing. */
/* @implements 0x0069E3F0 ff7 FreeShapeTable */
void FreeShapeTable(ShapeTable *shapeTable)
{
    if (shapeTable) {
        FreeMemory(shapeTable->shapes, "C:\\lib\\src\\graphics\\shp.cpp", 15);
        FreeMemory(shapeTable->file, "C:\\lib\\src\\graphics\\shp.cpp", 16);
        FreeMemory((int)shapeTable, "C:\\lib\\src\\graphics\\shp.cpp", 17);
    }
}

/* WHAT IT DOES: Frees the table of shapes a pointer names and clears the pointer.
 * HOW: Calls FreeShapeTable. Nothing calls it.
 * Entry: tableAddress the address of the pointer.
 * Exit: nothing. */
/* @implements 0x0069E43A ff7 FreeShapeTableAt */
void FreeShapeTableAt(int *tableAddress)
{
    if (tableAddress) {
        FreeShapeTable((ShapeTable *)*tableAddress);
        *tableAddress = 0;
    }
}

/* WHAT IT DOES: Reads a file of shapes and makes the list of where each shape begins.
 * HOW: The folder of the options is entered while the file is read. The file has to begin with
 *      the byte 35 and the version 16 or 32; behind its 8 bytes each shape has 4 bytes, the
 *      last two of which count its pieces, and then 20 bytes for each piece. Any other file is
 *      reported in the log. Nothing calls it.
 * Entry: name the name of the file; options the options with the folder, or 0.
 * Exit: the table, or 0 when nothing could be read. */
/* @implements 0x0069E45C ff7 LoadShapeTable */
ShapeTable *LoadShapeTable(void *name, ShapeFileOptions *options)
{
    int oneLogText[50];
    int shape;
    int oldFolder[50];
    ShapeTable *shapeTableHeld;
    int failedVar;
    int fileSize;
    MemoryBlock *place;

    failedVar = 1;
    shapeTableHeld = (ShapeTable *)AllocateClearedMemory(1, 12, "C:\\lib\\src\\graphics\\shp.cpp", 38);
    if (shapeTableHeld) {
        if (options && options->folder) {
            ChangeFileDirectory((GraphicsLoadOptions *)((int)options + 64), options->folder, (u8 *)oldFolder);
        }
        shapeTableHeld->file = (int)LoadWholeFile(&fileSize, (char *)name);
        if (shapeTableHeld->file) {
            place = (MemoryBlock *)shapeTableHeld->file;
            shapeTableHeld->header = place;
            *(int *)&place += 8;
            if (shapeTableHeld->header->shapeFileMark == 35 && (shapeTableHeld->header->shapeFileVersion == 16 || shapeTableHeld->header->shapeFileVersion == 32)) {
                shapeTableHeld->shapes = (int)AllocateClearedMemory(shapeTableHeld->header->shapeCount, 8, "C:\\lib\\src\\graphics\\shp.cpp", 58);
                if (shapeTableHeld->shapes) {
                    for (shape = 0; shape < shapeTableHeld->header->shapeCount; shape++) {
                        ((ShapePlace *)shapeTableHeld->shapes)[shape].head = (int)place;
                        *(int *)&place += 4;
                        ((ShapePlace *)shapeTableHeld->shapes)[shape].pieces = (int)place;
                        *(int *)&place += *(u16 *)((char *)((ShapePlace *)shapeTableHeld->shapes)[shape].head + 2) * 20;
                        failedVar = 0;
                    }
                }
            } else {
                sprintf((int)oneLogText, (int)"SHP ERROR: INCORRECT FILE TYPE OR VERSION %s \n", (int)name);
                LogText((char *)oneLogText);
            }
        }
        if (options && options->folder) {
            ChangeFileDirectory((GraphicsLoadOptions *)((int)options + 64), (s8 *)oldFolder, 0);
        }
    }
    if (failedVar) {
        FreeShapeTable(shapeTableHeld);
        shapeTableHeld = 0;
    }
    return shapeTableHeld;
}

/* WHAT IT DOES: Turns the text form of a cut table into the file the game reads.
 * HOW: LoadHexTable reads the bytes written in the text, with its commas blanked, and they are
 *      written to a file of the same name with the extension of cut tables.
 * Entry: name the name of the text file.
 * Exit: 1 when the file was written, else 0. */
/* @implements 0x0069E64E ff7 ConvertCutTableText */
int ConvertCutTableText(int name)
{
    WrittenGameFile *file;
    int baseName[50];
    int thisTargetName[50];
    int byteCount;
    int done;
    u8 *tableBytes;

    done = 0;
    tableBytes = LoadHexTable((int)BlankCommas, &byteCount, (void *)name);
    if (tableBytes) {
        RemoveFileExtension((void *)name, (s8 *)baseName);
        sprintf((int)thisTargetName, (int)cutTableWriteFormat, (int)baseName, (int)cutTableExtension);
        file = (WrittenGameFile *)OpenGameFile(3, thisTargetName);
        if (file) {
            if (WriteGameFile(byteCount, (int)tableBytes, file)) {
                done = 1;
            }
            CloseGameFile(file);
        }
        FreeMemory((int)tableBytes, "C:\\lib\\src\\graphics\\shp.cpp", 144);
    }
    return done;
}

/* WHAT IT DOES: Frees a cut table.
 * HOW: Frees the file, the list of the shapes and the table.
 * Entry: cutTable the table or 0.
 * Exit: nothing. */
/* @implements 0x0069E721 ff7 FreeCutTable */
void FreeCutTable(int *cutTable)
{
    if (cutTable) {
        FreeMemory(cutTable[2], "C:\\lib\\src\\graphics\\shp.cpp", 155);
        FreeMemory(cutTable[1], "C:\\lib\\src\\graphics\\shp.cpp", 156);
        FreeMemory((int)cutTable, "C:\\lib\\src\\graphics\\shp.cpp", 157);
    }
}

/* WHAT IT DOES: Frees the cut table a pointer names and clears the pointer.
 * HOW: Calls FreeCutTable.
 * Entry: tableAddress the address of the pointer.
 * Exit: nothing. */
/* @implements 0x0069E774 ff7 FreeCutTableAt */
void FreeCutTableAt(int *tableAddress)
{
    if (tableAddress) {
        FreeCutTable((int *)*tableAddress);
        *tableAddress = 0;
    }
}

/* WHAT IT DOES: Reads a cut table, which says how the shapes of a sprite are put together from
 *      pieces of its texture.
 * HOW: The file has the form described at LoadShapeTable. While the list of the shapes is made,
 *      the texture pages of all pieces are gathered: each new page is noted, up to four; one
 *      more is reported in the log. The options may ask to make the file from its text form
 *      first. The extension of the name is replaced by that of cut tables.
 * Entry: name the name of the file; options the load options with the folder.
 * Exit: the table of 48 bytes: the start of the file, the shapes, the file, the number of the
 *        pages and the pages; or 0 when nothing could be read. */
/* @implements 0x0069E796 ff7 LoadCutTable */
void *LoadCutTable(int name, GraphicsLoadOptions *options)
{
    int isKnown;
    int page_here;
    int pieceNumber;
    int shape;
    int pieceCountKept;
    CutTablePiece *piecePointer;
    int onePageCount;
    int oldFolder[50];
    int failedVar;
    int baseNameNow[50];
    int fileSize;
    int *cutTable;
    void *place;
    int logText[50];
    int fileName[50];

    failedVar = 1;
    cutTable = (int *)AllocateClearedMemory(1, 48, "C:\\lib\\src\\graphics\\shp.cpp", 182);
    if (cutTable) {
        if (options && options->path) {
            ChangeFileDirectory((GraphicsLoadOptions *)((int)options + 64), (s8 *)options->path, (u8 *)oldFolder);
        }
        if (options->convertsSource) {
            ConvertCutTableText(name);
        }
        RemoveFileExtension((void *)name, (s8 *)baseNameNow);
        sprintf((int)fileName, (int)cutTableReadFormat, (int)baseNameNow, (int)cutTableExtension);
        cutTable[2] = (int)LoadWholeFileWithSettings((GraphicsLoadOptions *)((int)options + 64), &fileSize, fileName);
        if (cutTable[2]) {
            onePageCount = 0;
            place = (void *)cutTable[2];
            *cutTable = (int)place;
            *(int *)&place += 8;
            if (*(u8 *)*cutTable == 35 && (*(u8 *)((char *)*cutTable + 1) == 16 || *(u8 *)((char *)*cutTable + 1) == 32)) {
                cutTable[1] = (int)AllocateClearedMemory(*(int *)((char *)*cutTable + 4), 8, "C:\\lib\\src\\graphics\\shp.cpp", 217);
                if (cutTable[1]) {
                    for (shape = 0; shape < *(int *)((char *)*cutTable + 4); shape++) {
                        *(int *)((char *)cutTable[1] + shape * 8) = (int)place;
                        *(int *)&place += 4;
                        pieceCountKept = *(u16 *)((char *)*(int *)((char *)cutTable[1] + shape * 8) + 2);
                        *(int *)((char *)cutTable[1] + shape * 8 + 4) = (int)place;
                        piecePointer = (CutTablePiece *)*(int *)((char *)cutTable[1] + shape * 8 + 4);
                        for (pieceNumber = 0; pieceNumber < pieceCountKept; pieceNumber++) {
                            if (!onePageCount) {
                                cutTable[onePageCount + 4] = piecePointer->texturePage;
                                onePageCount++;
                            } else {
                                isKnown = 0;
                                for (page_here = 0; page_here < onePageCount; page_here++) {
                                    if (cutTable[page_here + 4] == piecePointer->texturePage) {
                                        isKnown = 1;
                                        break;
                                    }
                                }
                                if (isKnown) {
                                } else if (onePageCount >= 4) {
                                    sprintf((int)logText, (int)"SPT ERROR: FILE %s, MAXIMUM TEXTURE PAGES EXCEEDED \n", name);
                                    LogText((char *)logText);
                                } else {
                                    cutTable[onePageCount + 4] = piecePointer->texturePage;
                                    onePageCount++;
                                }
                            }
                            *(int *)&piecePointer += 20;
                        }
                        *(int *)&place += pieceCountKept * 20;
                        failedVar = 0;
                    }
                }
            } else {
                sprintf((int)logText, (int)"SPT ERROR: FILE %s, INCORRECT FILE TYPE OR VERSION \n", name);
                LogText((char *)logText);
            }
            cutTable[3] = onePageCount;
        }
        if (options && options->path) {
            ChangeFileDirectory((GraphicsLoadOptions *)((int)options + 64), (s8 *)oldFolder, 0);
        }
    }
    if (failedVar) {
        FreeCutTable(cutTable);
        cutTable = 0;
    }
    return cutTable;
}
