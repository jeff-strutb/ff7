#include "game.h"

/* A colour, blue first in memory. */
struct Colour {
    u8 blue;
    u8 green;
    u8 red;
    u8 alpha;
};

/* WHAT IT DOES: Frees the nine lists a polygon set is collected in.
 * HOW: Frees each list with its items, then the record that holds them, and clears the pointer
 *      to it.
 * Entry: the polygon set or 0.
 * Exit: nothing. */
/* @implements 0x00697B70 ff7 FreePolygonLists */
void FreePolygonLists(PolygonData *polygonData)
{
    if (polygonData && polygonData->lists) {
        FreeLinkedListAt(polygonData->lists);
        FreeLinkedListAt((GraphicsState *)((int)polygonData->lists + 4));
        FreeLinkedListAt((GraphicsState *)((int)polygonData->lists + 8));
        FreeLinkedListAt((GraphicsState *)((int)polygonData->lists + 12));
        FreeLinkedListAt((GraphicsState *)((int)polygonData->lists + 16));
        FreeLinkedListAt((GraphicsState *)((int)polygonData->lists + 20));
        FreeLinkedListAt((GraphicsState *)((int)polygonData->lists + 24));
        FreeLinkedListAt((GraphicsState *)((int)polygonData->lists + 28));
        FreeLinkedListAt((GraphicsState *)((int)polygonData->lists + 32));
        FreeMemory((int)polygonData->lists, "C:\\lib\\src\\polygon\\polygon.cpp", 31);
        polygonData->lists = 0;
    }
}

/* WHAT IT DOES: Frees the tables of a polygon set, and the set itself if asked.
 * HOW: Frees each table that is there and clears its pointer. The table with three bytes an
 *      entry goes to the plain free routine, not to the one that checks the memory.
 * Entry: 1 to free the lists and the set too; the polygon set or 0.
 * Exit: nothing. */
/* @implements 0x00697C4B ff7 FreePolygonTables */
void FreePolygonTables(int freesSet, PolygonData *polygonData)
{
    if (polygonData) {
        if (polygonData->vertices) {
            FreeMemory(polygonData->vertices, "C:\\lib\\src\\polygon\\polygon.cpp", 43);
            polygonData->vertices = 0;
        }
        if (polygonData->normals) {
            FreeMemory(polygonData->normals, "C:\\lib\\src\\polygon\\polygon.cpp", 48);
            polygonData->normals = 0;
        }
        if (polygonData->triangleVectors) {
            FreeMemory(polygonData->triangleVectors, "C:\\lib\\src\\polygon\\polygon.cpp", 53);
            polygonData->triangleVectors = 0;
        }
        if (polygonData->textureUvs) {
            FreeMemory(polygonData->textureUvs, "C:\\lib\\src\\polygon\\polygon.cpp", 58);
            polygonData->textureUvs = 0;
        }
        if (polygonData->vertexColours) {
            FreeMemory(polygonData->vertexColours, "C:\\lib\\src\\polygon\\polygon.cpp", 63);
            polygonData->vertexColours = 0;
        }
        if (polygonData->triangleColours) {
            FreeMemory(polygonData->triangleColours, "C:\\lib\\src\\polygon\\polygon.cpp", 68);
            polygonData->triangleColours = 0;
        }
        if (polygonData->longEntries) {
            FreeMemory(polygonData->longEntries, "C:\\lib\\src\\polygon\\polygon.cpp", 74);
            polygonData->longEntries = 0;
        }
        if (polygonData->triangles) {
            FreeMemory(polygonData->triangles, "C:\\lib\\src\\polygon\\polygon.cpp", 80);
            polygonData->triangles = 0;
        }
        if (polygonData->renderStates) {
            FreeMemory(polygonData->renderStates, "C:\\lib\\src\\polygon\\polygon.cpp", 85);
            polygonData->renderStates = 0;
        }
        if (polygonData->groups) {
            FreeMemory(polygonData->groups, "C:\\lib\\src\\polygon\\polygon.cpp", 90);
            polygonData->groups = 0;
        }
        if (polygonData->secondFaces) {
            FreeMemory(polygonData->secondFaces, "C:\\lib\\src\\polygon\\polygon.cpp", 96);
            polygonData->secondFaces = 0;
        }
        if (polygonData->tripleBytes) {
            free(polygonData->tripleBytes);
            polygonData->tripleBytes = 0;
        }
        if (polygonData->boxes) {
            FreeMemory(polygonData->boxes, "C:\\lib\\src\\polygon\\polygon.cpp", 106);
            polygonData->boxes = 0;
        }
        if (polygonData->vertexNumbers) {
            FreeMemory(polygonData->vertexNumbers, "C:\\lib\\src\\polygon\\polygon.cpp", 112);
            polygonData->vertexNumbers = 0;
        }
        if (freesSet) {
            FreePolygonLists(polygonData);
            FreeMemory((int)polygonData, "C:\\lib\\src\\polygon\\polygon.cpp", 120);
        }
    }
}

/* WHAT IT DOES: Frees a polygon set and all that belongs to it.
 * HOW: Frees its tables, its lists and the record.
 * Entry: the polygon set or 0.
 * Exit: nothing. */
/* @implements 0x00697EB6 ff7 FreePolygonData */
void FreePolygonData(PolygonData *polygonData)
{
    FreePolygonTables(1, polygonData);
}

/* WHAT IT DOES: Makes an empty polygon set, with lists to collect it in if asked.
 * HOW: Allocates the record, sets version 1 and the switch that keeps the vertex numbers.
 * Entry: 1 to make the lists; the kind of vertices.
 * Exit: returns the polygon set, or 0. */
/* @implements 0x00697EC9 ff7 CreatePolygonData */
PolygonData *CreatePolygonData(int withLists, int vertexKind)
{
    PolygonData *polygonData;

    polygonData = (PolygonData *)AllocateClearedMemory(1, 128, "C:\\lib\\src\\polygon\\polygon.cpp", 154);
    if (polygonData) {
        polygonData->version = 1;
        polygonData->unknownFlag = 1;
        polygonData->vertexKind = vertexKind;
        polygonData->hasVertexNumbers = 1;
        polygonData->spareValue = 0;
        if (withLists) {
            CreatePolygonLists(polygonData);
        }
    }
    return polygonData;
}

/* WHAT IT DOES: Makes the nine lists a polygon set is collected in.
 * HOW: The lists of colours and of vertex numbers hold plain numbers; the items of the other
 *      seven are blocks of memory that are freed with the list.
 * Entry: the polygon set or 0.
 * Exit: the lists are in the set. */
/* @implements 0x00697F38 ff7 CreatePolygonLists */
void CreatePolygonLists(PolygonData *polygonData)
{
    if (polygonData) {
        polygonData->lists = (GraphicsState *)AllocateClearedMemory(1, 36, "C:\\lib\\src\\polygon\\polygon.cpp", 134);
        if (polygonData->lists) {
            polygonData->lists->endRequested = (int)MakeLinkedList((int)FreeListItemMemory);
            polygonData->lists->desktopWidth = (int)MakeLinkedList((int)FreeListItemMemory);
            polygonData->lists->desktopHeight = (int)MakeLinkedList((int)FreeListItemMemory);
            polygonData->lists->desktopBits = (int)MakeLinkedList((int)FreeListItemMemory);
            polygonData->lists->windowX = (int)MakeLinkedList(0);
            polygonData->lists->windowY = (int)MakeLinkedList((int)FreeListItemMemory);
            polygonData->lists->windowWidth = (int)MakeLinkedList((int)FreeListItemMemory);
            polygonData->lists->windowHeight = (int)MakeLinkedList((int)FreeListItemMemory);
            polygonData->lists->windowMinimized = (int)MakeLinkedList(0);
        }
    }
}

/* WHAT IT DOES: Copies an item for one of the lists of a polygon set into memory of its own.
 * HOW: Takes memory of the size and copies the bytes.
 * Entry: size in bytes, the item, name and line of the caller's source for messages.
 * Exit: returns the copy, or 0. */
/* @implements 0x0069802F ff7 CopyPolygonItem */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
MemoryBlock *CopyPolygonItem(int size, int item, char *sourceName, int sourceLine)
{
    MemoryBlock *copy;

    copy = AllocateMemory(size, sourceName, sourceLine);
    if (copy) {
        memcpy(copy, (const void *)item, size);
    }
    return copy;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Adds a vertex to the lists of a polygon set.
 * HOW: Position, normal and texture place are copied, the colour and the number go in as they
 *      are. A part that is not given is left out.
 * Entry: number of the vertex in the text file; the colour, the texture place, the normal and
 *        the position, each or 0; the polygon set.
 * Exit: nothing. */
/* @implements 0x00698072 ff7 AddPolygonVertex */
void AddPolygonVertex(int vertexNumber, int *colour, RenderStateForm *texturePlace, int normal, RenderStateForm *position, PolygonData *polygonData)
{
    MemoryBlock *textureCopy;
    MemoryBlock *normalCopy;
    MemoryBlock *positionItem;
    GraphicsState *curSetLists;
    int value;

    if (polygonData && polygonData->lists) {
        curSetLists = polygonData->lists;
        if (position) {
            positionItem = CopyPolygonItem(12, (int)position, "C:\\lib\\src\\polygon\\polygon.cpp", 202);
            AddListItemLast((int)positionItem, curSetLists->endRequested);
        }
        if (normal) {
            normalCopy = CopyPolygonItem(12, normal, "C:\\lib\\src\\polygon\\polygon.cpp", 206);
            AddListItemLast((int)normalCopy, curSetLists->desktopWidth);
        }
        if (texturePlace) {
            textureCopy = CopyPolygonItem(8, (int)texturePlace, "C:\\lib\\src\\polygon\\polygon.cpp", 210);
            AddListItemLast((int)textureCopy, curSetLists->desktopBits);
        }
        if (colour) {
            value = *colour;
            AddListItemLast(value, curSetLists->windowX);
        }
        if (polygonData->hasVertexNumbers) {
            value = vertexNumber;
            AddListItemLast(value, curSetLists->windowMinimized);
        }
    }
}

/* WHAT IT DOES: Adds a triangle to the lists of a polygon set.
 * HOW: Copies its 24 bytes.
 * Entry: the triangle, the polygon set.
 * Exit: nothing. */
/* @implements 0x0069817A ff7 AddPolygonTriangle */
void AddPolygonTriangle(int triangle, PolygonData *polygonData)
{
    MemoryBlock *ownCopy;
    GraphicsState *lists;

    if (polygonData) {
        lists = polygonData->lists;
        if (lists && triangle) {
            ownCopy = CopyPolygonItem(24, triangle, "C:\\lib\\src\\polygon\\polygon.cpp", 235);
            AddListItemLast((int)ownCopy, lists->windowY);
        }
    }
}

/* WHAT IT DOES: Adds a triangle and a vector that goes with it to the lists of a polygon set.
 * HOW: Copies the vector, if there is one, to the list of vectors and the triangle to the list
 *      of triangles. No place in the program calls it.
 * Entry: the vector or 0, the triangle, the polygon set.
 * Exit: nothing. */
/* @implements 0x006981CD ff7 AddPolygonTriangleWithVector */
void AddPolygonTriangleWithVector(int vector, int triangle, VectorPolygonData *polygonData)
{
    MemoryBlock *thisTriangleCopy;
    MemoryBlock *vectorCopy;
    VectorPolygonLists *lists;

    if (polygonData) {
        lists = polygonData->lists;
        if (lists && triangle) {
            if (vector) {
                vectorCopy = CopyPolygonItem(12, vector, "C:\\lib\\src\\polygon\\polygon.cpp", 251);
                AddListItemLast((int)vectorCopy, (int)lists->triangleVectors);
            }
            thisTriangleCopy = CopyPolygonItem(24, triangle, "C:\\lib\\src\\polygon\\polygon.cpp", 254);
            AddListItemLast((int)thisTriangleCopy, (int)lists->triangles);
        }
    }
}

/* WHAT IT DOES: Adds a normal to the lists of a polygon set.
 * HOW: Copies its 12 bytes.
 * Entry: the normal, the polygon set.
 * Exit: nothing. */
/* @implements 0x00698254 ff7 AddPolygonNormal */
void AddPolygonNormal(MemoryBlock *normal, PolygonData *polygonData)
{
    MemoryBlock *ownCopy;
    GraphicsState *lists;

    if (polygonData && polygonData->lists) {
        lists = polygonData->lists;
        if (normal) {
            ownCopy = CopyPolygonItem(12, (int)normal, "C:\\lib\\src\\polygon\\polygon.cpp", 268);
            AddListItemLast((int)ownCopy, lists->desktopWidth);
        }
    }
}

/* WHAT IT DOES: Adds the drawing state of a group to the lists of a polygon set.
 * HOW: Copies its 100 bytes.
 * Entry: the state, the polygon set.
 * Exit: nothing. */
/* @implements 0x006982AA ff7 AddPolygonRenderState */
void AddPolygonRenderState(int renderState, PolygonData *polygonData)
{
    MemoryBlock *ownCopy;
    GraphicsState *lists;

    if (polygonData && (polygonData->lists && renderState)) {
        lists = polygonData->lists;
        ownCopy = CopyPolygonItem(100, renderState, "C:\\lib\\src\\polygon\\polygon.cpp", 281);
        AddListItemLast((int)ownCopy, lists->windowWidth);
    }
}

/* WHAT IT DOES: Adds a group to the lists of a polygon set.
 * HOW: Copies its 56 bytes.
 * Entry: the group, the polygon set.
 * Exit: nothing. */
/* @implements 0x00698300 ff7 AddPolygonGroup */
void AddPolygonGroup(int group, PolygonData *polygonData)
{
    MemoryBlock *groupCopy;
    GraphicsState *lists;

    if (polygonData && (polygonData->lists && group)) {
        lists = polygonData->lists;
        groupCopy = CopyPolygonItem(56, group, "C:\\lib\\src\\polygon\\polygon.cpp", 293);
        AddListItemLast((int)groupCopy, lists->windowHeight);
    }
}

/* WHAT IT DOES: Turns the lists of a polygon set into tables.
 * HOW: Frees the old tables, counts the items of each list and copies them into arrays. The two
 *      tables that are never filled and the boxes get a count of 0.
 * Entry: the polygon set with its lists.
 * Exit: the counts and tables are set; the lists stay. */
/* @implements 0x00698356 ff7 PackPolygonLists */
void PackPolygonLists(PolygonData *polygonData)
{
    GraphicsState *lists;

    if (polygonData && polygonData->lists) {
        FreePolygonTables(0, polygonData);
        lists = polygonData->lists;
        polygonData->vertexCount = CountListItems(lists->endRequested);
        polygonData->normalCount = CountListItems(lists->desktopWidth);
        polygonData->triangleVectorCount = CountListItems(lists->desktopHeight);
        polygonData->textureUvCount = CountListItems(lists->desktopBits);
        polygonData->vertexColourCount = CountListItems(lists->windowX);
        polygonData->triangleCount = CountListItems(lists->windowY);
        polygonData->secondFaceCount = 0;
        polygonData->tripleByteCount = 0;
        polygonData->renderStateCount = CountListItems(lists->windowWidth);
        polygonData->groupCount = CountListItems(lists->windowHeight);
        polygonData->boxCount = 0;
        polygonData->vertices = (int)MakeArrayFromList(1, 12, (void *)lists->endRequested);
        polygonData->normals = (int)MakeArrayFromList(1, 12, (void *)lists->desktopWidth);
        polygonData->triangleVectors = (int)MakeArrayFromList(1, 12, (void *)lists->desktopHeight);
        polygonData->textureUvs = (int)MakeArrayFromList(1, 8, (void *)lists->desktopBits);
        polygonData->vertexColours = (int)MakeArrayFromList(0, 4, (void *)lists->windowX);
        polygonData->triangles = (int)MakeArrayFromList(1, 24, (void *)lists->windowY);
        polygonData->renderStates = (int)MakeArrayFromList(1, 100, (void *)lists->windowWidth);
        polygonData->groups = (int)MakeArrayFromList(1, 56, (void *)lists->windowHeight);
        if (polygonData->hasVertexNumbers) {
            polygonData->vertexNumbers = (int)MakeArrayFromList(0, 4, (void *)lists->windowMinimized);
        }
    }
}

/* WHAT IT DOES: Does nothing. It is called after a polygon file was read with lists asked for.
 * HOW: Empty function; the tables are not turned back into lists.
 * Entry: the polygon set.
 * Exit: nothing. */
/* @implements 0x0069853A ff7 UnpackPolygonTables */
void UnpackPolygonTables(int polygonData)
{
}

/* WHAT IT DOES: Gives each triangle of a model the average colour of its three corners.
 * HOW: Hand-written assembly in the original where the sums are turned into bytes (fistp). For
 *      each triangle the red, green, blue and alpha of its corners are added, multiplied by a
 *      third and rounded. The sums can never lie halfway between two numbers, so adding a half
 *      and cutting off gives the same.
 * Entry: the model.
 * Exit: the model has a new table with one colour for each triangle. Nothing is done if there
 *        is no memory. */
/* @behaves 0x0069853F ff7 MakeTriangleColours */
void MakeTriangleColours(int polygonData)
{
    PolygonData *poly;
    MemoryBlock *group;
    u16 *triangle;
    Colour source;
    Colour average;
    float blue;
    float green;
    float red;
    float alpha;
    int group_index;
    int corner;
    int vertex;
    int i;

    poly = (PolygonData *)polygonData;
    if (!poly) {
        return;
    }
    poly->triangleColours = (int)AllocateClearedMemory(poly->triangleCount, 4, "C:\\lib\\src\\polygon\\polygon.cpp", 0x162);
    if (!poly->triangleColours) {
        return;
    }
    group = (MemoryBlock *)poly->groups;
    for (group_index = 0; group_index < poly->groupCount; group_index++) {
        triangle = (u16 *)(poly->triangles + *(int *)((char *)group + 4) * 24);
        for (i = 0; i < group->polygonCount; i++) {
            red = 0.0f;
            green = 0.0f;
            blue = 0.0f;
            alpha = 0.0f;
            for (corner = 0; corner < 3; corner++) {
                vertex = triangle[corner + 1];
                source = ((Colour *)poly->vertexColours)[group->firstVertex + vertex];
                red += source.red;
                green += source.green;
                blue += source.blue;
                alpha += source.alpha;
            }
            red *= 0.33333334f;
            green *= 0.33333334f;
            blue *= 0.33333334f;
            alpha *= 0.33333334f;
            average.red = (u8)(int)(red + 0.5f);
            average.green = (u8)(int)(green + 0.5f);
            average.blue = (u8)(int)(blue + 0.5f);
            average.alpha = (u8)(int)(alpha + 0.5f);
            ((Colour *)poly->triangleColours)[*(int *)((char *)group + 4) + i] = average;
            triangle += 12;
        }
        *(int *)&group += 56;
    }
}

/* WHAT IT DOES: Loads a polygon file.
 * HOW: Reads the head of 128 bytes, clears the pointers in it that were saved with it, and
 *      reads the thirteen tables by their counts, and the vertex numbers if the file has them.
 *      A version other than 1 is reported.
 * Entry: the file settings, 1 to make the lists too, the path.
 * Exit: returns the polygon set, or 0. */
/* @implements 0x00698728 ff7 LoadPolygonFile */
PolygonData *LoadPolygonFile(GraphicsLoadOptions *settings, int withLists, void *path)
{
    GameFile *file;
    int hasFailed;
    PolygonData *polygonData;
    int theMessage[50];

    hasFailed = 1;
    polygonData = CreatePolygonData(0, 0);
    if (polygonData) {
        file = (GameFile *)OpenGameFileWithSettings(settings, path);
        if (file) {
            if (ReadGameFile(128, (int)polygonData, file)) {
                polygonData->vertices = 0;
                polygonData->normals = 0;
                polygonData->triangleVectors = 0;
                polygonData->textureUvs = 0;
                polygonData->vertexColours = 0;
                polygonData->triangleColours = 0;
                polygonData->longEntries = 0;
                polygonData->triangles = 0;
                polygonData->secondFaces = 0;
                polygonData->tripleBytes = 0;
                polygonData->renderStates = 0;
                polygonData->groups = 0;
                polygonData->lists = 0;
                polygonData->boxes = 0;
                polygonData->vertexNumbers = 0;
                if (polygonData->version == 1) {
                    polygonData->vertices = (int)ReadGameFileToNewMemory(12, polygonData->vertexCount, file);
                    polygonData->normals = (int)ReadGameFileToNewMemory(12, polygonData->normalCount, file);
                    polygonData->triangleVectors = (int)ReadGameFileToNewMemory(12, polygonData->triangleVectorCount, file);
                    polygonData->textureUvs = (int)ReadGameFileToNewMemory(8, polygonData->textureUvCount, file);
                    polygonData->vertexColours = (int)ReadGameFileToNewMemory(4, polygonData->vertexColourCount, file);
                    polygonData->triangleColours = (int)ReadGameFileToNewMemory(4, polygonData->triangleCount, file);
                    polygonData->longEntries = (int)ReadGameFileToNewMemory(4, polygonData->longEntryCount, file);
                    polygonData->triangles = (int)ReadGameFileToNewMemory(24, polygonData->triangleCount, file);
                    polygonData->secondFaces = (int)ReadGameFileToNewMemory(24, polygonData->secondFaceCount, file);
                    polygonData->tripleBytes = (int)ReadGameFileToNewMemory(3, polygonData->tripleByteCount, file);
                    polygonData->renderStates = (int)ReadGameFileToNewMemory(100, polygonData->renderStateCount, file);
                    polygonData->groups = (int)ReadGameFileToNewMemory(56, polygonData->groupCount, file);
                    polygonData->boxes = (int)ReadGameFileToNewMemory(28, polygonData->boxCount, file);
                    if (polygonData->hasVertexNumbers) {
                        polygonData->vertexNumbers = (int)ReadGameFileToNewMemory(4, polygonData->vertexCount, file);
                    }
                    if (withLists) {
                        CreatePolygonLists(polygonData);
                        UnpackPolygonTables((int)polygonData);
                    }
                    hasFailed = 0;
                } else {
                    sprintf((int)theMessage, (int)"ERROR: INVALID VERSION IN POLYGON FILE %s \n", (int)path);
                    LogText((char *)theMessage);
                }
            }
            CloseGameFile(file);
        }
    }
    if (hasFailed) {
        FreePolygonData(polygonData);
        polygonData = 0;
    }
    return polygonData;
}

/* WHAT IT DOES: Writes a polygon set to a file, after joining its equal vertices if asked.
 * HOW: Writes the head and the tables one after another in the order they are read. Only the
 *      head is checked for errors.
 * Entry: 1 to keep equal vertices apart; the path; the polygon set.
 * Exit: nothing. */
/* @implements 0x00698B08 ff7 WritePolygonFile */
void WritePolygonFile(int keepsEqual, void *path, PolygonData *polygonData)
{
    WrittenGameFile *file;

    if (polygonData) {
        if (keepsEqual) {
        } else {
            JoinEqualVertices(polygonData);
        }
        file = (WrittenGameFile *)OpenGameFile(3, path);
        if (file) {
            if (WriteGameFile(128, (int)polygonData, file)) {
                WriteGameFile(polygonData->vertexCount * 12, polygonData->vertices, file);
                WriteGameFile(polygonData->normalCount * 12, polygonData->normals, file);
                WriteGameFile(polygonData->triangleVectorCount * 12, polygonData->triangleVectors, file);
                WriteGameFile(polygonData->textureUvCount * 8, polygonData->textureUvs, file);
                WriteGameFile(polygonData->vertexColourCount * 4, polygonData->vertexColours, file);
                WriteGameFile(polygonData->triangleCount * 4, polygonData->triangleColours, file);
                WriteGameFile(polygonData->longEntryCount * 4, polygonData->longEntries, file);
                WriteGameFile(polygonData->triangleCount * 24, polygonData->triangles, file);
                WriteGameFile(polygonData->secondFaceCount * 24, polygonData->secondFaces, file);
                WriteGameFile(polygonData->tripleByteCount * 3, polygonData->tripleBytes, file);
                WriteGameFile(polygonData->renderStateCount * 100, polygonData->renderStates, file);
                WriteGameFile(polygonData->groupCount * 56, polygonData->groups, file);
                WriteGameFile(polygonData->boxCount * 28, polygonData->boxes, file);
                if (polygonData->hasVertexNumbers) {
                    WriteGameFile(polygonData->vertexCount * 4, polygonData->vertexNumbers, file);
                }
            }
            CloseGameFile(file);
        }
    }
}

/* WHAT IT DOES: Joins the equal vertices of a polygon set and writes it to a file.
 * HOW: Calls the writer with the joining on.
 * Entry: the path, the polygon set.
 * Exit: nothing. */
/* @implements 0x00698D11 ff7 SavePolygonFile */
void SavePolygonFile(void *path, PolygonData *polygonData)
{
    WritePolygonFile(0, path, polygonData);
}

/* WHAT IT DOES: Says whether two texture places are the same.
 * HOW: Compares both numbers exactly.
 * Entry: two texture places.
 * Exit: returns 1 if they are equal, else 0. */
/* @implements 0x00698D28 ff7 AreTexturePlacesEqual */
int AreTexturePlacesEqual(FirstTexturePlace *first, SecondTexturePlace *second)
{
    int areEqual;

    areEqual = 0;
    if (first && (second && (first->u == second->u && first->v == second->v))) {
        areEqual = 1;
    }
    return areEqual;
}

/* WHAT IT DOES: Says whether two vertices have the same position and colour.
 * HOW: Compares the three numbers and the colour exactly.
 * Entry: two positions, two colours.
 * Exit: returns 1 if they are equal, else 0. */
/* @implements 0x00698D71 ff7 AreVerticesEqual */
int AreVerticesEqual(FloatVector *firstPosition, FloatVector *secondPosition, int *firstColour, int *secondColour)
{
    int areEqual;

    areEqual = 0;
    if (firstPosition->x == secondPosition->x && (firstPosition->y == secondPosition->y && (firstPosition->z == secondPosition->z && *firstColour == *secondColour))) {
        areEqual = 1;
    }
    return areEqual;
}

/* WHAT IT DOES: Joins the equal vertices of a model.
 * HOW: Allocates six tables. In each group every vertex is compared with the ones before it, by
 *      position, colour and, if the group has them, texture places. The triangles are pointed
 *      at the first of the equal ones, the rest are closed up, and all counts and start numbers
 *      are corrected. The messages with the number of matches are switched off.
 * Entry: the model.
 * Exit: the model holds each vertex of a group once. The tables are freed. */
/* @implements 0x00698DCD ff7 JoinEqualVertices */
void JoinEqualVertices(PolygonData *polygonData)
{
    int theLastVertex;
    int triangleIndexNow;
    u16 *movedTriangle;
    int ownCornerVertex;
    int textureMessageRoom[50];
    int matchMessage[50];
    SecondTexturePlace *earlierUv;
    FirstTexturePlace *thisPlace;
    FloatVector *ownVertexPosition;
    int *earlierColourKept;
    FloatVector *otherPosition;
    int *vertexColourRef;
    MemoryBlock *theGroup;
    int corner_index_local;
    int groupTextureGone;
    int otherVertex;
    int *groupTextureShiftUsed;
    int myTriangleStart;
    int myTextureGone;
    int curGroupNow;
    int goneVertices;
    int firstTextureKept;
    int sameTextures;
    int vertexIndex;
    int *textureShift;
    int triangle;
    int matches;
    int *firstEqual;
    int groupGone;
    u16 *corners;
    int *groupShiftHeld;
    int *myTextureSameAs;
    int theFirstVertex;
    int *shiftOfVertex;

    if (polygonData) {
        firstEqual = (int *)AllocateClearedMemory(polygonData->vertexCount, 4, "C:\\lib\\src\\polygon\\polygon.cpp", 670);
        shiftOfVertex = (int *)AllocateClearedMemory(polygonData->vertexCount, 4, "C:\\lib\\src\\polygon\\polygon.cpp", 671);
        groupShiftHeld = (int *)AllocateClearedMemory(polygonData->vertexCount, 4, "C:\\lib\\src\\polygon\\polygon.cpp", 672);
        myTextureSameAs = (int *)AllocateClearedMemory(polygonData->vertexCount, 4, "C:\\lib\\src\\polygon\\polygon.cpp", 673);
        textureShift = (int *)AllocateClearedMemory(polygonData->vertexCount, 4, "C:\\lib\\src\\polygon\\polygon.cpp", 674);
        groupTextureShiftUsed = (int *)AllocateClearedMemory(polygonData->vertexCount, 4, "C:\\lib\\src\\polygon\\polygon.cpp", 675);
        if (firstEqual && (shiftOfVertex && (groupShiftHeld && myTextureSameAs))) {
            theGroup = (MemoryBlock *)polygonData->groups;
            for (curGroupNow = 0; curGroupNow < polygonData->groupCount; curGroupNow++) {
                matches = 0;
                sameTextures = 0;
                for (vertexIndex = 0; vertexIndex < theGroup->vertexCount; vertexIndex++) {
                    firstEqual[(theGroup->firstVertex + vertexIndex)] = vertexIndex;
                    if (theGroup->hasTexture) {
                        myTextureSameAs[(theGroup->firstTexCoord + vertexIndex)] = vertexIndex;
                    }
                    ownVertexPosition = (FloatVector *)(polygonData->vertices + (theGroup->firstVertex + vertexIndex) * 12);
                    vertexColourRef = (int *)((theGroup->firstVertex + vertexIndex) * 4 + polygonData->vertexColours);
                    for (otherVertex = 0; otherVertex < vertexIndex; otherVertex++) {
                        if (vertexIndex != otherVertex) {
                            otherPosition = (FloatVector *)(polygonData->vertices + (theGroup->firstVertex + otherVertex) * 12);
                            earlierColourKept = (int *)((theGroup->firstVertex + otherVertex) * 4 + polygonData->vertexColours);
                            if (AreVerticesEqual(ownVertexPosition, otherPosition, vertexColourRef, earlierColourKept)) {
                                if (theGroup->hasTexture) {
                                    thisPlace = (FirstTexturePlace *)((theGroup->firstTexCoord + vertexIndex) * 8 + polygonData->textureUvs);
                                    earlierUv = (SecondTexturePlace *)((theGroup->firstTexCoord + otherVertex) * 8 + polygonData->textureUvs);
                                    if (AreTexturePlacesEqual(thisPlace, earlierUv)) {
                                        firstEqual[(theGroup->firstVertex + vertexIndex)] = otherVertex;
                                        myTextureSameAs[(theGroup->firstTexCoord + vertexIndex)] = otherVertex;
                                        sameTextures++;
                                        matches++;
                                        break;
                                    }
                                } else {
                                    firstEqual[(theGroup->firstVertex + vertexIndex)] = otherVertex;
                                    matches++;
                                    break;
                                }
                            }
                        }
                    }
                }
                if (0) {
                    sprintf((int)matchMessage, (int)"MATCHES: %d OUT OF %d \n", matches, theGroup->vertexCount);
                    LogText((char *)matchMessage);
                }
                if (0) {
                    if (theGroup->hasTexture) {
                        sprintf((int)textureMessageRoom, (int)"T MATCHES: %d OUT OF %d \n", sameTextures, theGroup->vertexCount);
                        LogText((char *)textureMessageRoom);
                    }
                }
                *(int *)&theGroup += 56;
            }
            theFirstVertex = 0;
            myTriangleStart = 0;
            theGroup = (MemoryBlock *)polygonData->groups;
            for (curGroupNow = 0; curGroupNow < polygonData->groupCount; curGroupNow++) {
                corners = (u16 *)(polygonData->triangles + myTriangleStart * 24);
                for (triangle = 0; triangle < theGroup->polygonCount; triangle++) {
                    for (corner_index_local = 0; corner_index_local < 3; corner_index_local++) {
                        ownCornerVertex = corners[corner_index_local + 1];
                        corners[corner_index_local + 1] = firstEqual[(theFirstVertex + ownCornerVertex)];
                    }
                    corners += 12;
                }
                theFirstVertex += theGroup->vertexCount;
                myTriangleStart += theGroup->polygonCount;
                *(int *)&theGroup += 56;
            }
            goneVertices = 0;
            theFirstVertex = 0;
            myTextureGone = 0;
            firstTextureKept = 0;
            theGroup = (MemoryBlock *)polygonData->groups;
            for (curGroupNow = 0; curGroupNow < polygonData->groupCount; curGroupNow++) {
                groupGone = 0;
                groupTextureGone = 0;
                for (vertexIndex = 0; vertexIndex < theGroup->vertexCount; vertexIndex++) {
                    if (vertexIndex != firstEqual[(theFirstVertex + vertexIndex)]) {
                        goneVertices++;
                        groupGone++;
                        if (theGroup->hasTexture) {
                            myTextureGone++;
                            groupTextureGone++;
                        }
                    } else {
                        *(Block12 *)((char *)polygonData->vertices + (theFirstVertex + vertexIndex - goneVertices) * 12) = *(Block12 *)((char *)polygonData->vertices + (theFirstVertex + vertexIndex) * 12);
                        *(Colour *)((char *)polygonData->vertexColours + (theFirstVertex + vertexIndex - goneVertices) * 4) = *(Colour *)((char *)polygonData->vertexColours + (theFirstVertex + vertexIndex) * 4);
                        if (polygonData->hasVertexNumbers) {
                            *(int *)((char *)polygonData->vertexNumbers + (theFirstVertex + vertexIndex - goneVertices) * 4) = *(int *)((char *)polygonData->vertexNumbers + (theFirstVertex + vertexIndex) * 4);
                        }
                        if (theGroup->hasTexture) {
                            *(Block8 *)((char *)polygonData->textureUvs + (firstTextureKept + vertexIndex - myTextureGone) * 8) = *(Block8 *)((char *)polygonData->textureUvs + (firstTextureKept + vertexIndex) * 8);
                        }
                    }
                    groupShiftHeld[(theFirstVertex + vertexIndex)] = groupGone;
                    shiftOfVertex[(theFirstVertex + vertexIndex)] = goneVertices;
                    if (theGroup->hasTexture) {
                        groupTextureShiftUsed[(firstTextureKept + vertexIndex)] = groupTextureGone;
                        textureShift[(firstTextureKept + vertexIndex)] = myTextureGone;
                    }
                }
                theFirstVertex += theGroup->vertexCount;
                if (theGroup->hasTexture) {
                    firstTextureKept += theGroup->vertexCount;
                }
                *(int *)&theGroup += 56;
            }
            theFirstVertex = 0;
            myTriangleStart = 0;
            theGroup = (MemoryBlock *)polygonData->groups;
            for (curGroupNow = 0; curGroupNow < polygonData->groupCount; curGroupNow++) {
                movedTriangle = (u16 *)(polygonData->triangles + myTriangleStart * 24);
                for (triangleIndexNow = 0; triangleIndexNow < theGroup->polygonCount; triangleIndexNow++) {
                    for (corner_index_local = 0; corner_index_local < 3; corner_index_local++) {
                        movedTriangle[corner_index_local + 1] = movedTriangle[corner_index_local + 1] - groupShiftHeld[(theFirstVertex + movedTriangle[corner_index_local + 1])];
                    }
                    movedTriangle += 12;
                }
                theFirstVertex += theGroup->vertexCount;
                myTriangleStart += theGroup->polygonCount;
                *(int *)&theGroup += 56;
            }
            theGroup = (MemoryBlock *)polygonData->groups;
            for (curGroupNow = 0; curGroupNow < polygonData->groupCount; curGroupNow++) {
                theLastVertex = theGroup->firstVertex + theGroup->vertexCount - 1 - shiftOfVertex[theGroup->firstVertex + theGroup->vertexCount - 1];
                theGroup->firstVertex -= shiftOfVertex[theGroup->firstVertex];
                theGroup->vertexCount = theLastVertex - theGroup->firstVertex + 1;
                if (theGroup->hasTexture) {
                    theGroup->firstTexCoord -= textureShift[theGroup->firstTexCoord];
                }
                *(int *)&theGroup += 56;
            }
            polygonData->vertexCount -= shiftOfVertex[polygonData->vertexCount - 1];
            polygonData->vertexColourCount = polygonData->vertexCount;
            if (polygonData->textureUvCount > 0) {
                polygonData->textureUvCount -= textureShift[polygonData->textureUvCount - 1];
            }
        }
        FreeMemory((int)firstEqual, "C:\\lib\\src\\polygon\\polygon.cpp", 930);
        FreeMemory((int)shiftOfVertex, "C:\\lib\\src\\polygon\\polygon.cpp", 931);
        FreeMemory((int)groupShiftHeld, "C:\\lib\\src\\polygon\\polygon.cpp", 932);
        FreeMemory((int)myTextureSameAs, "C:\\lib\\src\\polygon\\polygon.cpp", 933);
        FreeMemory((int)textureShift, "C:\\lib\\src\\polygon\\polygon.cpp", 934);
        FreeMemory((int)groupTextureShiftUsed, "C:\\lib\\src\\polygon\\polygon.cpp", 935);
    }
}

/* WHAT IT DOES: Scales all vertices of a polygon set.
 * HOW: Multiplies the three numbers of each position.
 * Entry: the factor, the polygon set or 0.
 * Exit: nothing. */
/* @implements 0x0069964F ff7 ScalePolygonVertices */
void ScalePolygonVertices(float factor, ScaledPolygonData *polygonData)
{
    int i;
    FloatVector *vertex;

    if (polygonData) {
        vertex = (FloatVector *)polygonData->vertices;
        for (i = 0; i < *(int *)((char *)polygonData + 12); i++) {
            vertex->x *= factor;
            vertex->y *= factor;
            vertex->z *= factor;
            vertex++;
        }
    }
}
