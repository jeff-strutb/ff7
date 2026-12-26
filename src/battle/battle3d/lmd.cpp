#include "game.h"

/* WHAT IT DOES: Makes the name of the converted file of one texture of a model.
 * HOW: Gives the name of the model file an extension of the letter T and two digits.
 * Entry: the number of the texture, the name of the model file, the place for the result.
 * Exit: the name is written. */
/* @implements 0x005E4280 ff7 MakeModelTextureFileName */
void MakeModelTextureFileName(int texture, int modelName, int result)
{
    MakeNumberedFileName(84, texture, (void *)modelName, result);
}

/* WHAT IT DOES: Gives the column in video memory of the palette that a PlayStation palette
 *      number stands for.
 * HOW: Takes the low six bits; each step is 16 colours wide.
 * Entry: the palette number of a polygon.
 * Exit: the x of the palette. */
/* @implements 0x005E429B ff7 GetModelPaletteColumn */
int GetModelPaletteColumn(int paletteId)
{
    return (paletteId & 0x3f) * 16;
}

/* WHAT IT DOES: Gives the row in video memory of the palette that a PlayStation palette number
 *      stands for.
 * HOW: Takes the bits above the lowest six.
 * Entry: the palette number of a polygon.
 * Exit: the y of the palette. */
/* @implements 0x005E42A9 ff7 GetModelPaletteRow */
int GetModelPaletteRow(int paletteId)
{
    return paletteId >> 6;
}

/* WHAT IT DOES: Gives the column in video memory where a PlayStation texture page starts.
 * HOW: Takes the low four bits; each step is 64 places wide.
 * Entry: the number of the texture page.
 * Exit: the x of the page. */
/* @implements 0x005E42B4 ff7 GetModelPageColumn */
int GetModelPageColumn(int texturePage)
{
    return (texturePage & 0xf) * 64;
}

/* WHAT IT DOES: Gives the row in video memory where a PlayStation texture page starts.
 * HOW: Takes bits 4 and 5 times 16. Bit 4 gives row 256; bit 5, which on the PlayStation
 *      belongs to the way of mixing, would add 512.
 * Entry: the number of the texture page.
 * Exit: the y of the page. */
/* @implements 0x005E42C2 ff7 GetModelPageRow */
int GetModelPageRow(int texturePage)
{
    return (texturePage & 0x30) * 16;
}

/* WHAT IT DOES: Gives the depth of the pixels on a PlayStation texture page.
 * HOW: Takes bits 7 and 8.
 * Entry: the number of the texture page.
 * Exit: 0 for 4 bits a pixel, 1 for 8 bits, 2 for 16 bits. */
/* @implements 0x005E42D0 ff7 GetModelPageDepth */
int GetModelPageDepth(int texturePage)
{
    return (texturePage & 0x180) >> 7;
}

/* WHAT IT DOES: Gives the number of pixels that lie in 16 bits of video memory.
 * HOW: 4, 2 or 1 for the depths 0, 1 and 2, and 0 for any other.
 * Entry: the depth of the pixels.
 * Exit: the number of pixels. */
/* @implements 0x005E42E0 ff7 GetModelPixelsPerWord */
int GetModelPixelsPerWord(int depth)
{
    int pixels;

    pixels = 0;
    switch (depth) {
    case 0:
        pixels = 4;
        break;
    case 1:
        pixels = 2;
        break;
    case 2:
        pixels = 1;
    }
    return pixels;
}

/* WHAT IT DOES: Turns the byte in a textured polygon into the number of its texture page.
 * HOW: Gives the byte back as it is.
 * Entry: the byte of the polygon.
 * Exit: the texture page. */
/* @implements 0x005E4327 ff7 GetPolygonPage */
int GetPolygonPage(u8 pageByte)
{
    int page;

    page = pageByte;
    return page;
}

/* WHAT IT DOES: Brings the polygons of a battle model into their final form.
 * HOW: Turns the lists into tables and frees the lists, joins the equal vertices and works out
 *      the average colour of each triangle.
 * Entry: the polygon set, or 0.
 * Exit: the polygon set is ready to be saved or drawn. */
/* @implements 0x005E433D ff7 FinishModelPolygons */
void FinishModelPolygons(PolygonData *polygons)
{
    if (polygons) {
        PackPolygonLists(polygons);
        FreePolygonLists(polygons);
        JoinEqualVertices(polygons);
        MakeTriangleColours((int)polygons);
    }
}

/* WHAT IT DOES: Frees the list of the textures that a model uses.
 * HOW: Frees the linked list of palettes and pages and the record.
 * Entry: the list, or 0.
 * Exit: nothing. */
/* @implements 0x005E4378 ff7 FreeModelTextureList */
void FreeModelTextureList(ModelTextureList *textures)
{
    if (textures) {
        FreeLinkedList((TextureImage *)*(int *)((char *)textures + 8));
        FreeMemory((int)textures, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 250);
    }
}

/* WHAT IT DOES: Makes an empty list for the textures that a model uses.
 * HOW: Takes 0x1618 bytes, room for 100 textures, and makes the linked list of palettes and
 *      pages.
 * Entry: the step the list starts in; a value that is not read.
 * Exit: the list, or 0 when there is no memory. */
/* @implements 0x005E43A8 ff7 CreateModelTextureList */
ModelTextureList *CreateModelTextureList(int buildStep, int unusedPicture)
{
    void *textures;

    textures = AllocateClearedMemory(1, 0x1618, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 258);
    if (textures) {
        *(int *)textures = buildStep;
        *(int *)((char *)textures + 8) = (int)MakeLinkedList(0);
    }
    return (ModelTextureList *)textures;
}

/* WHAT IT DOES: Finds the texture of a model that was made for a palette and a texture page.
 * HOW: Looks for the pair in the linked list; its place there is the number of the texture.
 *      Only done in step 1, when all textures are known.
 * Entry: the texture page, the palette number, the list of textures or 0.
 * Exit: the texture, or 0. */
/* @implements 0x005E43ED ff7 FindModelTexture */
KnownModelTexture *FindModelTexture(int texturePage, int paletteId, ModelTextureList *textures)
{
    int number;
    int pair[1];
    KnownModelTexture *result;

    result = 0;
    if (textures && (int)*(int *)&textures->buildStep == 1) {
        *(s16 *)pair = paletteId;
        *(s16 *)((char *)pair + 2) = texturePage;
        if (FindListItemIndex(&number, (int)AreListItemsSame, (PolygonSet *)pair[0], (TextureImage *)textures->pairs)) {
            result = (KnownModelTexture *)((int)textures + number * 56 + 12);
        }
    }
    return result;
}

/* WHAT IT DOES: Reads the polygons of one part of a battle model, either to find out which
 *      textures they use or to build the part.
 * HOW: The data starts with the size of the corner points in bytes, eight for each, and goes on
 *      with four lists: triangles with texture, squares with texture, triangles with a colour
 *      at each corner and squares of the same kind. A corner is given by the offset of its
 *      point, so it is divided by eight. The places in the texture are moved by the start of
 *      the texture that was cut out and divided by its size; in the short form they are kept
 *      half a pixel away from its edges. A brightness that is not 0 is doubled and made one
 *      less. In the long form the test for mixing looks at bit 25 of a number of 16 bits, so it
 *      is never true. In step 0 the polygons are gone through to collect every pair of palette
 *      and texture page with the part of the page it uses, and the smallest and largest places
 *      in video memory of all of them; a square counts twice. No polygon set is given back
 *      then. A pair beyond the hundredth is reported to the debugger, and with the option for
 *      whole pictures the size of the picture is then written to the texture of the polygon
 *      before it. In steps 1 and 2 the polygon groups are built.
 * Entry: the options for the model, the polygon data, the list of textures with the step, the
 *        picture.
 * Exit: the polygon set, or 0 in step 0, without polygons or without memory; in step 0 the list
 *        of textures is longer. */
/* @implements 0x005E444F ff7 ReadModelPolygons */
PolygonData *ReadModelPolygons(ModelLoadOptions *options, int *polygonData, ModelTextureList *textures, TimImage *picture)
{
    int logTextHere[50];
    int textureNumberKept;
    int ownPair[1];
    CollectedModelTexture *gathered;
    int thePolygon;
    int anyTexturedValue;
    LmdColourSquare *colourSquare;
    LmdColourTriangle *colourTriangle;
    LmdLongSquare *longSquare;
    LmdTexturedSquare *squareKept;
    LmdLongTriangle *myBigTriangle;
    LmdTexturedTriangle *triangleHere;
    int inListHeld;
    int indexNow;
    int *thisCursor;
    int theMaterialRoom;
    int counted;
    LmdPoint *file_point;
    u32 bytes;
    int *scanCursor;
    int headBlend;
    int failedUsed;
    MemoryBlock *points;
    int *oneData;
    PolygonMaterial *material;
    int i;
    MemoryBlock *noNormals;
    FloatVector *place;
    int total;
    u8 brightness;
    float oneTextureWidth;
    int headPageHeld;
    PolygonCorners *cornerSetNow;
    float v;
    float u;
    float moveU;
    int myPointCount;
    int materialCount;
    int materials;
    PolygonData *polygonSetUsed;
    int theUnusedZero;
    float ownMoveV;
    float textureHeight;
    int cornerTableKept;
    KnownModelTexture *curKnownTexture;

    oneData = polygonData;
    failedUsed = 1;
    points = 0;
    noNormals = 0;
    cornerTableKept = 0;
    materials = 0;
    moveU = 0.0f;
    ownMoveV = 0.0f;
    oneTextureWidth = 1.0f;
    textureHeight = 1.0f;
    polygonSetUsed = CreatePolygonData(1, 1);
    if (polygonSetUsed) {
        theUnusedZero = 0;
        bytes = *oneData;
        myPointCount = bytes >> 3;
        oneData++;
        points = AllocateMemory(myPointCount * 12, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 357);
        place = (FloatVector *)points;
        if (points) {
            file_point = (LmdPoint *)oneData;
            for (i = 0; i < myPointCount; i++) {
                place->x = (float)file_point->x;
                place->y = (float)file_point->y;
                place->z = (float)file_point->z;
                file_point++;
                place++;
            }
            *(int *)&oneData += bytes;
        } else {
            failedUsed = 1;
        }
        total = 0;
        scanCursor = oneData;
        for (i = 0; i < 4; i++) {
            switch ((u32)i) {
            case 0:
                counted = *(u16 *)scanCursor;
                *(int *)&scanCursor += 2;
                headPageHeld = *(u16 *)scanCursor;
                headBlend = (headPageHeld & 0x60) >> 5;
                *(int *)&scanCursor += 2;
                switch (options->longTexturedForm) {
                case 0:
                    *(int *)&scanCursor += counted * 16;
                    break;
                case 1:
                    *(int *)&scanCursor += counted * 20;
                }
                break;
            case 1:
                counted = *scanCursor;
                scanCursor++;
                switch (options->longTexturedForm) {
                case 0:
                    *(int *)&scanCursor += counted * 20;
                    break;
                case 1:
                    *(int *)&scanCursor += counted * 24;
                }
                break;
            case 2:
                counted = *scanCursor;
                scanCursor++;
                *(int *)&scanCursor += counted * 20;
                break;
            case 3:
                counted = *scanCursor;
                scanCursor++;
                *(int *)&scanCursor += counted * 24;
            }
            *(&total) += counted;
        }
        materialCount = total;
        if (total > 0 && materialCount > 0) {
            cornerTableKept = (int)AllocateClearedMemory(total, 56, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 451);
            cornerSetNow = (PolygonCorners *)cornerTableKept;
            if (total > materialCount) {
                theMaterialRoom = total;
            } else {
                theMaterialRoom = materialCount;
            }
            materials = (int)AllocateClearedMemory(theMaterialRoom, 88, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 463);
            material = (PolygonMaterial *)materials;
            if (cornerTableKept && materials) {
                thisCursor = oneData;
                for (i = 0; i < 4; i++) {
                    switch ((u32)i) {
                    case 0:
                        inListHeld = *(u16 *)thisCursor;
                        *(int *)&thisCursor += 2;
                        *(int *)&thisCursor += 2;
                        switch (options->longTexturedForm) {
                        case 0:
                            triangleHere = (LmdTexturedTriangle *)thisCursor;
                            for (indexNow = 0; indexNow < inListHeld; indexNow++) {
                                cornerSetNow->isQuad = 0.0f;
                                cornerSetNow->isPolygon = 1;
                                *(int *)((char *)cornerSetNow + 24) = (u32)triangleHere->corner1 >> 3;
                                *(int *)((char *)cornerSetNow + 28) = (u32)triangleHere->corner2 >> 3;
                                cornerSetNow->thirdCorner = (u32)triangleHere->corner3 >> 3;
                                material->kind = 3;
                                if (headBlend) {
                                    material->blendMode = headBlend;
                                    material->flags |= 4;
                                    material->flags |= material->blendMode * 256;
                                } else {
                                    material->blendMode = 4;
                                }
                                material->flat = 1;
                                material->smooth = 0;
                                material->textured = 1;
                                material->takesPage = 1;
                                if (options->pagePerPolygon) {
                                    material->texturePage = GetPolygonPage(triangleHere->pageByte);
                                } else {
                                    material->texturePage = headPageHeld;
                                    if (triangleHere->pageByte) {
                                        material->flags |= 4;
                                        material->flags |= 0x100;
                                    } else {
                                        material->blendMode = 4;
                                    }
                                }
                                material->paletteId = triangleHere->paletteId;
                                curKnownTexture = FindModelTexture(material->texturePage, material->paletteId, textures);
                                if (curKnownTexture) {
                                    moveU = -curKnownTexture->startU;
                                    ownMoveV = -curKnownTexture->startV;
                                    *(int *)&oneTextureWidth = curKnownTexture->textureWidth;
                                    *(int *)&textureHeight = curKnownTexture->textureHeight;
                                    material->textureNumber = curKnownTexture->textureNumber;
                                }
                                u = (float)triangleHere->u1 + moveU;
                                v = (float)triangleHere->v1 + ownMoveV;
                                if (curKnownTexture && (curKnownTexture->usedWidth > 0.0f && u == 0.0f)) {
                                    u = 0.5f;
                                }
                                if (curKnownTexture && (curKnownTexture->usedWidth > 0.0f && u == curKnownTexture->usedWidth)) {
                                    u = curKnownTexture->usedWidth - 0.5f;
                                }
                                if (curKnownTexture && (curKnownTexture->usedHeight > 0.0f && v == 0.0f)) {
                                    v = 0.5f;
                                }
                                if (curKnownTexture && (curKnownTexture->usedHeight > 0.0f && v == curKnownTexture->usedHeight)) {
                                    v = curKnownTexture->usedHeight - 0.5f;
                                }
                                material->u1 = u / oneTextureWidth;
                                material->v1 = v / textureHeight;
                                u = (float)triangleHere->u2 + moveU;
                                v = (float)triangleHere->v2 + ownMoveV;
                                if (curKnownTexture && (curKnownTexture->usedWidth > 0.0f && u == 0.0f)) {
                                    u = 0.5f;
                                }
                                if (curKnownTexture && (curKnownTexture->usedWidth > 0.0f && u == curKnownTexture->usedWidth)) {
                                    u = curKnownTexture->usedWidth - 0.5f;
                                }
                                if (curKnownTexture && (curKnownTexture->usedHeight > 0.0f && v == 0.0f)) {
                                    v = 0.5f;
                                }
                                if (curKnownTexture && (curKnownTexture->usedHeight > 0.0f && v == curKnownTexture->usedHeight)) {
                                    v = curKnownTexture->usedHeight - 0.5f;
                                }
                                material->u2 = u / oneTextureWidth;
                                material->v2 = v / textureHeight;
                                u = (float)triangleHere->u3 + moveU;
                                v = (float)triangleHere->v3 + ownMoveV;
                                if (curKnownTexture && (curKnownTexture->usedWidth > 0.0f && u == 0.0f)) {
                                    u = 0.5f;
                                }
                                if (curKnownTexture && (curKnownTexture->usedWidth > 0.0f && u == curKnownTexture->usedWidth)) {
                                    u = curKnownTexture->usedWidth - 0.5f;
                                }
                                if (curKnownTexture && (curKnownTexture->usedHeight > 0.0f && v == 0.0f)) {
                                    v = 0.5f;
                                }
                                if (curKnownTexture && (curKnownTexture->usedHeight > 0.0f && v == curKnownTexture->usedHeight)) {
                                    v = curKnownTexture->usedHeight - 0.5f;
                                }
                                material->u3 = u / oneTextureWidth;
                                material->v3 = v / textureHeight;
                                *(int *)&brightness = triangleHere->brightness;
                                if (*(int *)&brightness) {
                                    *(int *)&brightness = *(int *)&brightness * 2 + (-1);
                                }
                                material->cornerColour1 = -1;
                                *(u8 *)((char *)material + 22) = brightness;
                                *(u8 *)((char *)material + 21) = brightness;
                                *(u8 *)((char *)material + 20) = brightness;
                                material->cornerColour2 = -1;
                                *(u8 *)((char *)material + 26) = brightness;
                                *(u8 *)((char *)material + 25) = brightness;
                                *(u8 *)((char *)material + 24) = brightness;
                                material->cornerColour3 = -1;
                                *(u8 *)((char *)material + 30) = brightness;
                                *(u8 *)((char *)material + 29) = brightness;
                                *(u8 *)((char *)material + 28) = brightness;
                                material++;
                                *(int *)&cornerSetNow += 56;
                                triangleHere++;
                            }
                            *(int *)&thisCursor += inListHeld * 16;
                            break;
                        case 1:
                            myBigTriangle = (LmdLongTriangle *)thisCursor;
                            for (indexNow = 0; indexNow < inListHeld; indexNow++) {
                                cornerSetNow->isQuad = 0.0f;
                                cornerSetNow->isPolygon = 1;
                                *(int *)((char *)cornerSetNow + 24) = (u32)myBigTriangle->corner1 >> 3;
                                *(int *)((char *)cornerSetNow + 28) = (u32)myBigTriangle->corner2 >> 3;
                                cornerSetNow->thirdCorner = (u32)myBigTriangle->corner3 >> 3;
                                material->kind = 3;
                                if (myBigTriangle->texturePage & 0x2000000) {
                                    material->blendMode = (myBigTriangle->texturePage & 0x60) >> 5;
                                    material->flags |= 4;
                                    material->flags |= material->blendMode * 256;
                                } else {
                                    material->blendMode = 4;
                                }
                                material->flat = 1;
                                material->smooth = 0;
                                material->textured = 1;
                                material->takesPage = 1;
                                material->texturePage = myBigTriangle->texturePage & ~0x60;
                                material->paletteId = myBigTriangle->paletteId;
                                curKnownTexture = FindModelTexture(material->texturePage, material->paletteId, textures);
                                if (curKnownTexture) {
                                    moveU = -curKnownTexture->startU;
                                    ownMoveV = -curKnownTexture->startV;
                                    *(int *)&oneTextureWidth = curKnownTexture->textureWidth;
                                    *(int *)&textureHeight = curKnownTexture->textureHeight;
                                    material->textureNumber = curKnownTexture->textureNumber;
                                }
                                material->u1 = ((float)myBigTriangle->u1 + moveU) / oneTextureWidth;
                                material->v1 = ((float)myBigTriangle->v1 + ownMoveV) / textureHeight;
                                material->u2 = ((float)myBigTriangle->u2 + moveU) / oneTextureWidth;
                                material->v2 = ((float)myBigTriangle->v2 + ownMoveV) / textureHeight;
                                material->u3 = ((float)myBigTriangle->u3 + moveU) / oneTextureWidth;
                                material->v3 = ((float)myBigTriangle->v3 + ownMoveV) / textureHeight;
                                material->cornerColour1 = myBigTriangle->colour;
                                *(u8 *)((char *)material + 23) = 255;
                                material->cornerColour2 = myBigTriangle->colour;
                                *(u8 *)((char *)material + 27) = 255;
                                material->cornerColour3 = myBigTriangle->colour;
                                *(u8 *)((char *)material + 31) = 255;
                                material++;
                                *(int *)&cornerSetNow += 56;
                                myBigTriangle++;
                            }
                            *(int *)&thisCursor += inListHeld * 20;
                        }
                        break;
                    case 1:
                        switch (options->longTexturedForm) {
                        case 0:
                            inListHeld = *thisCursor;
                            thisCursor++;
                            squareKept = (LmdTexturedSquare *)thisCursor;
                            for (indexNow = 0; indexNow < inListHeld; indexNow++) {
                                cornerSetNow->isQuad = 1;
                                cornerSetNow->isPolygon = 1;
                                *(int *)((char *)cornerSetNow + 24) = (u32)squareKept->corner1 >> 3;
                                *(int *)((char *)cornerSetNow + 28) = (u32)squareKept->corner2 >> 3;
                                cornerSetNow->thirdCorner = (u32)squareKept->corner3 >> 3;
                                *(int *)((char *)cornerSetNow + 36) = (u32)squareKept->corner4 >> 3;
                                material->kind = 3;
                                if (headBlend) {
                                    material->blendMode = headBlend;
                                    material->flags |= 4;
                                    material->flags |= material->blendMode * 256;
                                } else {
                                    material->blendMode = 4;
                                }
                                material->flat = 1;
                                material->smooth = 0;
                                material->textured = 1;
                                material->takesPage = 1;
                                material->texturePage = squareKept->pageByte;
                                if (options->pagePerPolygon) {
                                    material->texturePage = GetPolygonPage(squareKept->pageByte);
                                } else {
                                    material->texturePage = headPageHeld;
                                    if (squareKept->pageByte) {
                                        material->flags |= 4;
                                        material->flags |= 0x100;
                                    } else {
                                        material->blendMode = 4;
                                    }
                                }
                                material->paletteId = squareKept->paletteId;
                                curKnownTexture = FindModelTexture(material->texturePage, material->paletteId, textures);
                                if (curKnownTexture) {
                                    moveU = -curKnownTexture->startU;
                                    ownMoveV = -curKnownTexture->startV;
                                    *(int *)&oneTextureWidth = curKnownTexture->textureWidth;
                                    *(int *)&textureHeight = curKnownTexture->textureHeight;
                                    material->textureNumber = curKnownTexture->textureNumber;
                                }
                                u = (float)squareKept->u1 + moveU;
                                v = (float)squareKept->v1 + ownMoveV;
                                if (curKnownTexture && (curKnownTexture->usedWidth > 0.0f && u == 0.0f)) {
                                    u = 0.5f;
                                }
                                if (curKnownTexture && (curKnownTexture->usedWidth > 0.0f && u == curKnownTexture->usedWidth)) {
                                    u = curKnownTexture->usedWidth - 0.5f;
                                }
                                if (curKnownTexture && (curKnownTexture->usedHeight > 0.0f && v == 0.0f)) {
                                    v = 0.5f;
                                }
                                if (curKnownTexture && (curKnownTexture->usedHeight > 0.0f && v == curKnownTexture->usedHeight)) {
                                    v = curKnownTexture->usedHeight - 0.5f;
                                }
                                material->u1 = u / oneTextureWidth;
                                material->v1 = v / textureHeight;
                                u = (float)squareKept->u2 + moveU;
                                v = (float)squareKept->v2 + ownMoveV;
                                if (curKnownTexture && (curKnownTexture->usedWidth > 0.0f && u == 0.0f)) {
                                    u = 0.5f;
                                }
                                if (curKnownTexture && (curKnownTexture->usedWidth > 0.0f && u == curKnownTexture->usedWidth)) {
                                    u = curKnownTexture->usedWidth - 0.5f;
                                }
                                if (curKnownTexture && (curKnownTexture->usedHeight > 0.0f && v == 0.0f)) {
                                    v = 0.5f;
                                }
                                if (curKnownTexture && (curKnownTexture->usedHeight > 0.0f && v == curKnownTexture->usedHeight)) {
                                    v = curKnownTexture->usedHeight - 0.5f;
                                }
                                material->u2 = u / oneTextureWidth;
                                material->v2 = v / textureHeight;
                                u = (float)squareKept->u3 + moveU;
                                v = (float)squareKept->v3 + ownMoveV;
                                if (curKnownTexture && (curKnownTexture->usedWidth > 0.0f && u == 0.0f)) {
                                    u = 0.5f;
                                }
                                if (curKnownTexture && (curKnownTexture->usedWidth > 0.0f && u == curKnownTexture->usedWidth)) {
                                    u = curKnownTexture->usedWidth - 0.5f;
                                }
                                if (curKnownTexture && (curKnownTexture->usedHeight > 0.0f && v == 0.0f)) {
                                    v = 0.5f;
                                }
                                if (curKnownTexture && (curKnownTexture->usedHeight > 0.0f && v == curKnownTexture->usedHeight)) {
                                    v = curKnownTexture->usedHeight - 0.5f;
                                }
                                material->u3 = u / oneTextureWidth;
                                material->v3 = v / textureHeight;
                                u = (float)squareKept->u4 + moveU;
                                v = (float)squareKept->v4 + ownMoveV;
                                if (curKnownTexture && (curKnownTexture->usedWidth > 0.0f && u == 0.0f)) {
                                    u = 0.5f;
                                }
                                if (curKnownTexture && (curKnownTexture->usedWidth > 0.0f && u == curKnownTexture->usedWidth)) {
                                    u = curKnownTexture->usedWidth - 0.5f;
                                }
                                if (curKnownTexture && (curKnownTexture->usedHeight > 0.0f && v == 0.0f)) {
                                    v = 0.5f;
                                }
                                if (curKnownTexture && (curKnownTexture->usedHeight > 0.0f && v == curKnownTexture->usedHeight)) {
                                    v = curKnownTexture->usedHeight - 0.5f;
                                }
                                material->u4 = u / oneTextureWidth;
                                material->v4 = v / textureHeight;
                                *(int *)&brightness = squareKept->brightness;
                                if (*(int *)&brightness) {
                                    *(int *)&brightness = *(int *)&brightness * 2 + (-1);
                                }
                                material->cornerColour1 = -1;
                                *(u8 *)((char *)material + 22) = brightness;
                                *(u8 *)((char *)material + 21) = brightness;
                                *(u8 *)((char *)material + 20) = brightness;
                                material->cornerColour2 = -1;
                                *(u8 *)((char *)material + 26) = brightness;
                                *(u8 *)((char *)material + 25) = brightness;
                                *(u8 *)((char *)material + 24) = brightness;
                                material->cornerColour3 = -1;
                                *(u8 *)((char *)material + 30) = brightness;
                                *(u8 *)((char *)material + 29) = brightness;
                                *(u8 *)((char *)material + 28) = brightness;
                                material->cornerColour4 = -1;
                                *(u8 *)((char *)material + 34) = brightness;
                                *(u8 *)((char *)material + 33) = brightness;
                                *(u8 *)((char *)material + 32) = brightness;
                                material++;
                                *(int *)&cornerSetNow += 56;
                                squareKept++;
                            }
                            *(int *)&thisCursor += inListHeld * 20;
                            break;
                        case 1:
                            inListHeld = *thisCursor;
                            thisCursor++;
                            longSquare = (LmdLongSquare *)thisCursor;
                            for (indexNow = 0; indexNow < inListHeld; indexNow++) {
                                cornerSetNow->isQuad = 1;
                                cornerSetNow->isPolygon = 1;
                                *(int *)((char *)cornerSetNow + 24) = (u32)longSquare->corner1 >> 3;
                                *(int *)((char *)cornerSetNow + 28) = (u32)longSquare->corner2 >> 3;
                                cornerSetNow->thirdCorner = (u32)longSquare->corner3 >> 3;
                                *(int *)((char *)cornerSetNow + 36) = (u32)longSquare->corner4 >> 3;
                                material->kind = 3;
                                if (longSquare->texturePage & 0x2000000) {
                                    material->blendMode = (longSquare->texturePage & 0x60) >> 5;
                                    material->flags |= 4;
                                    material->flags |= material->blendMode * 256;
                                } else {
                                    material->blendMode = 4;
                                }
                                material->flat = 1;
                                material->smooth = 0;
                                material->textured = 1;
                                material->takesPage = 1;
                                material->texturePage = longSquare->texturePage;
                                material->paletteId = longSquare->paletteId;
                                curKnownTexture = FindModelTexture(material->texturePage, material->paletteId, textures);
                                if (curKnownTexture) {
                                    moveU = -curKnownTexture->startU;
                                    ownMoveV = -curKnownTexture->startV;
                                    *(int *)&oneTextureWidth = curKnownTexture->textureWidth;
                                    *(int *)&textureHeight = curKnownTexture->textureHeight;
                                    material->textureNumber = curKnownTexture->textureNumber;
                                }
                                material->u1 = ((float)longSquare->u1 + moveU) / oneTextureWidth;
                                material->v1 = ((float)longSquare->v1 + ownMoveV) / textureHeight;
                                material->u2 = ((float)longSquare->u2 + moveU) / oneTextureWidth;
                                material->v2 = ((float)longSquare->v2 + ownMoveV) / textureHeight;
                                material->u3 = ((float)longSquare->u3 + moveU) / oneTextureWidth;
                                material->v3 = ((float)longSquare->v3 + ownMoveV) / textureHeight;
                                material->u4 = ((float)longSquare->u4 + moveU) / oneTextureWidth;
                                material->v4 = ((float)longSquare->v4 + ownMoveV) / textureHeight;
                                material->cornerColour1 = longSquare->colour;
                                *(u8 *)((char *)material + 23) = 255;
                                material->cornerColour2 = longSquare->colour;
                                *(u8 *)((char *)material + 27) = 255;
                                material->cornerColour3 = longSquare->colour;
                                *(u8 *)((char *)material + 31) = 255;
                                material->cornerColour4 = longSquare->colour;
                                *(u8 *)((char *)material + 35) = 255;
                                material++;
                                *(int *)&cornerSetNow += 56;
                                longSquare++;
                            }
                            *(int *)&thisCursor += inListHeld * 24;
                        }
                        break;
                    case 2:
                        inListHeld = *thisCursor;
                        thisCursor++;
                        colourTriangle = (LmdColourTriangle *)thisCursor;
                        for (indexNow = 0; indexNow < inListHeld; indexNow++) {
                            cornerSetNow->isQuad = 0.0f;
                            cornerSetNow->isPolygon = 1;
                            *(int *)((char *)cornerSetNow + 24) = (u32)colourTriangle->corner1 >> 3;
                            *(int *)((char *)cornerSetNow + 28) = (u32)colourTriangle->corner2 >> 3;
                            cornerSetNow->thirdCorner = (u32)colourTriangle->corner3 >> 3;
                            if (options->singleColour) {
                                material->kind = 0;
                            } else {
                                material->kind = 1;
                            }
                            if (colourTriangle->firstColour & 0x2000000) {
                                material->flags |= 4;
                                material->flags |= headBlend * 256;
                                material->blendMode = headBlend;
                            } else {
                                material->blendMode = 4;
                            }
                            material->flat = 0;
                            if (options->singleColour) {
                                material->smooth = 0;
                            } else {
                                material->smooth = 1;
                            }
                            material->textured = 0;
                            *(u8 *)((char *)material + 22) = colourTriangle->firstColour;
                            *(u8 *)((char *)material + 21) = *(u8 *)((char *)colourTriangle + 9);
                            *(u8 *)((char *)material + 20) = *(u8 *)((char *)colourTriangle + 10);
                            *(u8 *)((char *)material + 23) = 255;
                            *(u8 *)((char *)material + 26) = colourTriangle->red2;
                            *(u8 *)((char *)material + 25) = colourTriangle->green2;
                            *(u8 *)((char *)material + 24) = colourTriangle->blue2;
                            *(u8 *)((char *)material + 27) = 255;
                            *(u8 *)((char *)material + 30) = colourTriangle->red3;
                            *(u8 *)((char *)material + 29) = colourTriangle->green3;
                            *(u8 *)((char *)material + 28) = colourTriangle->blue3;
                            *(u8 *)((char *)material + 31) = 255;
                            material++;
                            *(int *)&cornerSetNow += 56;
                            colourTriangle++;
                        }
                        *(int *)&thisCursor += inListHeld * 20;
                        break;
                    case 3:
                        inListHeld = *thisCursor;
                        thisCursor++;
                        colourSquare = (LmdColourSquare *)thisCursor;
                        for (indexNow = 0; indexNow < inListHeld; indexNow++) {
                            cornerSetNow->isQuad = 1;
                            cornerSetNow->isPolygon = 1;
                            *(int *)((char *)cornerSetNow + 24) = (u32)colourSquare->corner1 >> 3;
                            *(int *)((char *)cornerSetNow + 28) = (u32)colourSquare->corner2 >> 3;
                            cornerSetNow->thirdCorner = (u32)colourSquare->corner3 >> 3;
                            *(int *)((char *)cornerSetNow + 36) = (u32)colourSquare->corner4 >> 3;
                            if (options->singleColour) {
                                material->kind = 0;
                            } else {
                                material->kind = 1;
                            }
                            if (colourSquare->firstColour & 0x2000000) {
                                material->flags |= 4;
                                material->flags |= headBlend * 256;
                                material->blendMode = headBlend;
                            } else {
                                material->blendMode = 4;
                            }
                            material->flat = 0;
                            if (options->singleColour) {
                                material->smooth = 0;
                            } else {
                                material->smooth = 1;
                            }
                            material->textured = 0;
                            *(u8 *)((char *)material + 22) = colourSquare->firstColour;
                            *(u8 *)((char *)material + 21) = *(u8 *)((char *)colourSquare + 9);
                            *(u8 *)((char *)material + 20) = *(u8 *)((char *)colourSquare + 10);
                            *(u8 *)((char *)material + 23) = 255;
                            *(u8 *)((char *)material + 26) = colourSquare->red2;
                            *(u8 *)((char *)material + 25) = colourSquare->green2;
                            *(u8 *)((char *)material + 24) = colourSquare->blue2;
                            *(u8 *)((char *)material + 27) = 255;
                            *(u8 *)((char *)material + 30) = colourSquare->red3;
                            *(u8 *)((char *)material + 29) = colourSquare->green3;
                            *(u8 *)((char *)material + 28) = colourSquare->blue3;
                            *(u8 *)((char *)material + 31) = 255;
                            *(u8 *)((char *)material + 34) = colourSquare->red4;
                            *(u8 *)((char *)material + 33) = colourSquare->green4;
                            *(u8 *)((char *)material + 32) = colourSquare->blue4;
                            *(u8 *)((char *)material + 35) = 255;
                            material++;
                            *(int *)&cornerSetNow += 56;
                            colourSquare++;
                        }
                        *(int *)&thisCursor += inListHeld * 24;
                    }
                }
                failedUsed = 0;
            } else {
                failedUsed = 1;
            }
        } else {
            failedUsed = 1;
        }
        switch (*(int *)&textures->buildStep) {
        case 0:
            if (total > 0) {
                anyTexturedValue = 0;
                material = (PolygonMaterial *)materials;
                for (thePolygon = 0; thePolygon < total; thePolygon++) {
                    if (material->textured) {
                        anyTexturedValue = 1;
                        break;
                    }
                    material++;
                }
                if (anyTexturedValue) {
                    cornerSetNow = (PolygonCorners *)cornerTableKept;
                    material = (PolygonMaterial *)materials;
                    for (thePolygon = 0; thePolygon < total; thePolygon++) {
                        if (material->textured) {
                            if (0) {
                                sprintf((int)logTextHere, (int)modelTexturePairFormat, material->paletteId, material->texturePage);
                                OutputDebugStringA((int)logTextHere);
                            }
                            *(s16 *)ownPair = material->paletteId;
                            *(s16 *)((char *)ownPair + 2) = material->texturePage;
                            if (FindListItemIndex(&textureNumberKept, (int)AreListItemsSame, (PolygonSet *)ownPair[0], (TextureImage *)textures->pairs)) {
                            } else {
                                AddListItemLast(ownPair[0], (int)textures->pairs);
                                FindListItemIndex(&textureNumberKept, (int)AreListItemsSame, (PolygonSet *)ownPair[0], (TextureImage *)textures->pairs);
                            }
                            if (textureNumberKept >= 0 && textureNumberKept < 100) {
                                gathered = (CollectedModelTexture *)((int)textures + textureNumberKept * 56 + 12);
                                if (!gathered->triangleCount) {
                                    gathered->minU = material->u1;
                                    gathered->maxU = material->u1;
                                    gathered->minV = material->v1;
                                    gathered->maxV = material->v1;
                                    gathered->paletteId = material->paletteId;
                                    gathered->texturePage = material->texturePage;
                                    gathered->textureNumber = textureNumberKept;
                                    if (textures->boundsSet) {
                                        if (GetModelPaletteColumn(gathered->paletteId) < textures->minPaletteX) {
                                            textures->minPaletteX = GetModelPaletteColumn(gathered->paletteId);
                                        }
                                        if (GetModelPaletteRow(gathered->paletteId) < textures->minPaletteY) {
                                            textures->minPaletteY = GetModelPaletteRow(gathered->paletteId);
                                        }
                                        if (GetModelPaletteColumn(gathered->paletteId) > textures->maxPaletteX) {
                                            textures->maxPaletteX = GetModelPaletteColumn(gathered->paletteId);
                                        }
                                        if (GetModelPaletteRow(gathered->paletteId) > textures->maxPaletteY) {
                                            textures->maxPaletteY = GetModelPaletteRow(gathered->paletteId);
                                        }
                                        if (GetModelPageColumn(gathered->texturePage) < textures->minPageX) {
                                            textures->minPageX = GetModelPageColumn(gathered->texturePage);
                                        }
                                        if (GetModelPageRow(gathered->texturePage) < textures->minPageY) {
                                            textures->minPageY = GetModelPageRow(gathered->texturePage);
                                        }
                                        if (GetModelPageColumn(gathered->texturePage) > textures->maxPageX) {
                                            textures->maxPageX = GetModelPageColumn(gathered->texturePage);
                                        }
                                        if (GetModelPageRow(gathered->texturePage) > textures->maxPageY) {
                                            textures->maxPageY = GetModelPageRow(gathered->texturePage);
                                        }
                                    } else {
                                        textures->minPaletteX = GetModelPaletteColumn(gathered->paletteId);
                                        textures->minPaletteY = GetModelPaletteRow(gathered->paletteId);
                                        textures->maxPaletteX = GetModelPaletteColumn(gathered->paletteId);
                                        textures->maxPaletteY = GetModelPaletteRow(gathered->paletteId);
                                        textures->minPageX = GetModelPageColumn(gathered->texturePage);
                                        textures->minPageY = GetModelPageRow(gathered->texturePage);
                                        textures->maxPageX = GetModelPageColumn(gathered->texturePage);
                                        textures->maxPageY = GetModelPageRow(gathered->texturePage);
                                        textures->boundsSet = 1;
                                    }
                                } else {
                                    if (material->u1 < gathered->minU) {
                                        gathered->minU = material->u1;
                                    }
                                    if (material->u1 > gathered->maxU) {
                                        gathered->maxU = material->u1;
                                    }
                                    if (material->v1 < gathered->minV) {
                                        gathered->minV = material->v1;
                                    }
                                    if (material->v1 > gathered->maxV) {
                                        gathered->maxV = material->v1;
                                    }
                                }
                                if (material->u2 < gathered->minU) {
                                    gathered->minU = material->u2;
                                }
                                if (material->u2 > gathered->maxU) {
                                    gathered->maxU = material->u2;
                                }
                                if (material->v2 < gathered->minV) {
                                    gathered->minV = material->v2;
                                }
                                if (material->v2 > gathered->maxV) {
                                    gathered->maxV = material->v2;
                                }
                                if (material->u3 < gathered->minU) {
                                    gathered->minU = material->u3;
                                }
                                if (material->u3 > gathered->maxU) {
                                    gathered->maxU = material->u3;
                                }
                                if (material->v3 < gathered->minV) {
                                    gathered->minV = material->v3;
                                }
                                if (material->v3 > gathered->maxV) {
                                    gathered->maxV = material->v3;
                                }
                                if (*(int *)cornerSetNow) {
                                    if (material->u4 < gathered->minU) {
                                        gathered->minU = material->u4;
                                    }
                                    if (material->u4 > gathered->maxU) {
                                        gathered->maxU = material->u4;
                                    }
                                    if (material->v4 < gathered->minV) {
                                        gathered->minV = material->v4;
                                    }
                                    if (material->v4 > gathered->maxV) {
                                        gathered->maxV = material->v4;
                                    }
                                    gathered->triangleCount += 2;
                                } else {
                                    gathered->triangleCount++;
                                }
                            } else {
                                OutputDebugStringA((int)"ERROR: LMD TEXTURE PALETTE INDEX \n");
                            }
                            if (options->wholePicture) {
                                gathered->minU = 0.0f;
                                gathered->minV = 0.0f;
                                gathered->maxU = (float)picture->imageWidth;
                                gathered->maxV = (float)picture->imageHeight;
                            }
                            anyTexturedValue = 1;
                        }
                        material++;
                        *(int *)&cornerSetNow += 56;
                    }
                }
            }
        }
        if (!failedUsed) {
            switch (*(int *)&textures->buildStep) {
            case 0:
                FreePolygonData(polygonSetUsed);
                polygonSetUsed = 0;
                break;
            case 1:
            case 2:
                BuildPolygonGroups(0, points, noNormals, total, cornerTableKept, materialCount, (int *)materials, polygonSetUsed);
            }
        }
    }
    FreeMemory(materials, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 0x5af);
    FreeMemory(cornerTableKept, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 0x5b0);
    FreeMemory((int)noNormals, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 0x5b1);
    FreeMemory((int)points, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 0x5b2);
    if (failedUsed) {
        FreePolygonData(polygonSetUsed);
        polygonSetUsed = 0;
    } else {
        FinishModelPolygons(polygonSetUsed);
    }
    return polygonSetUsed;
}

/* WHAT IT DOES: Cuts one texture of a battle model out of its picture and saves it as a file.
 * HOW: Works out from the palette number which palette of the picture is meant, and from the
 *      texture page which part of it. The place in the picture is counted from the smallest
 *      page the model uses, 256 pixels for each page. The part starts at a whole word of video
 *      memory, four pixels at 4 bits and two at 8 bits, and gets longer for it. Start and size
 *      are kept for the texture places of the polygons, the size as the next power of two. A
 *      start outside the picture becomes 0. While the texture is made, the block of pixels in
 *      the picture stands at the texture page; afterwards it is put back. The picture is used
 *      before it is tested for 0. The texts for the debugger are never written.
 * Entry: the number of the texture, the texture, the picture, the list of textures, the name of
 *        the model file.
 * Exit: the texture knows its start and size; the file is written. */
/* @implements 0x005E68FE ff7 CutModelTexture */
void CutModelTexture(int number, CutOutModelTexture *texture, TimPicture *picture, ModelTextureList *textures, int modelName)
{
    int oneRemainder;
    float usedWidthNow;
    float oneSpanV;
    int curSavedRow;
    int savedColumn;
    int name[50];
    int curCutHeight;
    int pixelsPerWord;
    int paletteShiftHeld;
    int pageWidth;
    int thisPaletteNumber;
    TextureImage *image;
    int partTop;
    int theCutLeft;
    int pageColumn;
    int columnsFromFirst;
    int pageRow;
    int curRowShift;
    int paletteY;
    int partWidth;
    int paletteX;
    int pagesAcross;
    int thisPagesDown;

    theCutLeft = 0;
    partTop = 0;
    partWidth = 0;
    curCutHeight = 0;
    thisPaletteNumber = 0;
    picture->movesClearColour = 1;
    MakeModelTextureFileName(number, modelName, (int)name);
    if (picture && textures->loadOptions) {
        picture->makeFlags = textures->loadOptions->textureMakeFlags;
        savedColumn = picture->pixelBlock->frameX;
        curSavedRow = picture->pixelBlock->frameY;
    }
    paletteX = GetModelPaletteColumn(texture->paletteId);
    paletteY = GetModelPaletteRow(texture->paletteId);
    if (texture->paletteId) {
        paletteShiftHeld = paletteX - picture->paletteBlock->x;
        if (!paletteShiftHeld) {
        } else if (0) {
            OutputDebugStringA((int)"LMD: CLUT DELTA X IS NOT ZERO \n");
        }
        if (picture->paletteBlock->y == textures->minPaletteY) {
            thisPaletteNumber = paletteY - picture->paletteBlock->y;
        } else {
            thisPaletteNumber = paletteY - textures->minPaletteY;
            thisPaletteNumber = paletteY - picture->paletteBlock->y;
            if (0) {
                OutputDebugStringA((int)"LMD: LMD MINIMUM CLUT Y != TIM CLUT Y \n");
            }
        }
        if (thisPaletteNumber < 0) {
            if (0) {
                OutputDebugStringA((int)"LMD: LMD PALETTE INDEX < 0 \n");
            }
            thisPaletteNumber = 0;
        }
    } else {
        if (0) {
            OutputDebugStringA((int)"LMD: CLUT ID IS ZERO \n");
        }
        thisPaletteNumber = 0;
    }
    pageColumn = GetModelPageColumn(texture->texturePage);
    pageRow = GetModelPageRow(texture->texturePage);
    columnsFromFirst = pageColumn - picture->pixelBlock->frameX;
    if (!columnsFromFirst) {
    } else {
        picture->pixelBlock->frameX = pageColumn;
        columnsFromFirst = 0;
    }
    curRowShift = pageRow - picture->pixelBlock->frameY;
    if (!curRowShift) {
    } else {
        picture->pixelBlock->frameY = pageRow;
        curRowShift = 0;
    }
    pixelsPerWord = GetModelPixelsPerWord(GetModelPageDepth(texture->texturePage));
    texture->textureNumber = number;
    texture->startU = texture->minU;
    texture->startV = texture->minV;
    usedWidthNow = texture->maxU - texture->minU;
    oneSpanV = texture->maxV - texture->minV;
    texture->usedWidth = *(int *)&usedWidthNow;
    texture->usedHeight = *(int *)&oneSpanV;
    if (IsPowerOfTwo((int)usedWidthNow)) {
        texture->textureWidth = usedWidthNow;
    } else {
        texture->textureWidth = (float)NextPowerOfTwo((int)usedWidthNow);
    }
    if (IsPowerOfTwo((int)oneSpanV)) {
        texture->textureHeight = oneSpanV;
    } else {
        texture->textureHeight = (float)NextPowerOfTwo((int)oneSpanV);
    }
    pagesAcross = 0;
    thisPagesDown = 0;
    pageWidth = 0;
    switch (GetModelPageDepth(texture->texturePage)) {
    case 0:
        pageWidth = 64;
        break;
    case 1:
        pageWidth = 128;
        break;
    case 2:
        pageWidth = 256;
    }
    if (textures->minPageX == picture->pixelBlock->frameX) {
    } else {
        columnsFromFirst = pageColumn - textures->minPageX;
        if (0) {
            OutputDebugStringA((int)"LMD: TEXTURE PAGE MINIMUM X != TIM TEXTURE PAGE MINIMUM X \n");
        }
    }
    if (textures->minPageY == picture->pixelBlock->frameY) {
    } else {
        curRowShift = pageRow - textures->minPageY;
        if (0) {
            OutputDebugStringA((int)"LMD: TEXTURE PAGE MINIMUM Y != TIM TEXTURE PAGE MINIMUM Y \n");
        }
    }
    pagesAcross = columnsFromFirst / pageWidth;
    thisPagesDown = curRowShift / 256;
    theCutLeft = (int)((float)pagesAcross * 256.0f + texture->startU);
    partTop = (int)((float)thisPagesDown * 256.0f + texture->startV);
    partWidth = (int)usedWidthNow;
    curCutHeight = (int)oneSpanV;
    if (theCutLeft > picture->imageWidth) {
        theCutLeft = 0;
    }
    if (partTop > picture->imageHeight) {
        partTop = 0;
    }
    switch (GetModelPageDepth(texture->texturePage)) {
    case 0:
        oneRemainder = theCutLeft & 3;
        if (oneRemainder) {
            theCutLeft -= oneRemainder;
            partWidth += oneRemainder;
        }
        oneRemainder = partWidth & 3;
        if (oneRemainder) {
            partWidth += 4 - oneRemainder;
        }
        break;
    case 1:
        oneRemainder = theCutLeft & 1;
        if (oneRemainder) {
            theCutLeft -= oneRemainder;
            partWidth += oneRemainder;
        }
        oneRemainder = partWidth & 1;
        if (oneRemainder) {
            partWidth += 2 - oneRemainder;
        }
    }
    texture->startU = (float)theCutLeft;
    texture->startV = (float)partTop;
    if (IsPowerOfTwo(partWidth)) {
        texture->textureWidth = (float)partWidth;
    } else {
        texture->textureWidth = (float)NextPowerOfTwo(partWidth);
    }
    if (IsPowerOfTwo(curCutHeight)) {
        texture->textureHeight = (float)curCutHeight;
    } else {
        texture->textureHeight = (float)NextPowerOfTwo(curCutHeight);
    }
    picture->onePaletteOnly = 1;
    picture->paletteNumber = thisPaletteNumber;
    image = MakeTextureFromTim(theCutLeft, partTop, partWidth, curCutHeight, picture, (MemoryBlock *)name);
    if (image) {
        image->keepsBlack = 1;
        SaveTextureImage((MemoryBlock *)name, image);
        FreeTextureImage(image);
    }
    if (picture) {
        picture->pixelBlock->frameX = savedColumn;
        picture->pixelBlock->frameY = curSavedRow;
    }
}

/* WHAT IT DOES: Cuts all textures that a battle model uses out of its picture.
 * HOW: Goes through the list of textures. The first texture of a stage takes the whole page,
 *      from 0 to 255 both ways, when more than 128 pixels of it are used both ways. The texts
 *      for the debugger are never written.
 * Entry: the list of textures, the picture.
 * Exit: every texture knows its start and size; the files are written. */
/* @implements 0x005E6F5B ff7 CutModelTextures */
void CutModelTextures(ModelTextureList *textures, TimPicture *picture)
{
    int index;
    int textureCount;
    int logText[50];
    CutOutModelTexture *used;

    textureCount = CountListItems(*(int *)((char *)textures + 8));
    if (0) {
        sprintf((int)logText, (int)"LMD: FILE %s \n", *(int *)((char *)textures + 4));
        OutputDebugStringA((int)logText);
        sprintf((int)logText, (int)modelTextureBoundsFormat, textures->minPaletteX, textures->maxPaletteX, textures->minPaletteY, textures->maxPaletteY, textures->minPageX, textures->maxPageX, textures->minPageY, textures->maxPageY);
        OutputDebugStringA((int)logText);
    }
    for (index = 0; index < textureCount; index++) {
        used = (CutOutModelTexture *)((int)textures + index * 56 + 12);
        if (textures->isStage && (!index && (used->maxU - used->minU > 128.0f && used->maxV - used->minV > 128.0f))) {
            used->minU = 0.0f;
            used->maxU = 255.0f;
            used->minV = 0.0f;
            used->maxV = 255.0f;
        }
        if (0) {
            sprintf((int)logText, (int)modelTextureLineFormat, index, used->triangleCount, used->minU, used->maxU, used->minV, used->maxV, GetModelPaletteColumn(used->paletteId), GetModelPaletteRow(used->paletteId), used->texturePage, used->texturePage, GetModelPageColumn(used->texturePage), GetModelPageRow(used->texturePage), GetModelPageDepth(used->texturePage));
            OutputDebugStringA((int)logText);
        }
        CutModelTexture(index, used, picture, textures, *(int *)((char *)textures + 4));
    }
}

/* WHAT IT DOES: Test routine that reads the polygons in SWORD.LMD and frees them again. Nothing
 *      calls it.
 * HOW: Uses the default options, no picture and a list of textures in step 2, which builds the
 *      polygons without cutting textures. The polygon set is finished twice, once by the reader
 *      and once here.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005E71BC ff7 TestPolygonLoading */
void TestPolygonLoading(void)
{
    PolygonData *onePolygons;
    void *name;
    int ownOptionBlock[17];
    int fileSize;
    MemoryBlock *wholeFile;
    TimImage *picture;
    ModelTextureList *textures;
    ModelLoadOptions *options;

    options = (ModelLoadOptions *)ownOptionBlock;
    InitModelOptions(options);
    picture = 0;
    name = (void *)"SWORD.LMD";
    wholeFile = LoadWholeFile(&fileSize, (char *)name);
    if (wholeFile) {
        textures = CreateModelTextureList(2, (int)picture);
        if (textures) {
            onePolygons = ReadModelPolygons(options, (int *)wholeFile, textures, picture);
            if (onePolygons) {
                FinishModelPolygons(onePolygons);
                FreePolygonData(onePolygons);
            }
            FreeModelTextureList(textures);
        }
        FreeMemory((int)wholeFile, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 0x784);
    }
}

/* WHAT IT DOES: Makes the name of the converted file with the polygons of one part of a model.
 * HOW: Gives the name of the model file an extension of the letter P and two digits.
 * Entry: the number of the part, the name of the model file, the place for the result.
 * Exit: the name is written. */
/* @implements 0x005E7271 ff7 MakeModelPolygonFileName */
void MakeModelPolygonFileName(int part, int modelName, int result)
{
    MakeNumberedFileName(80, part, (void *)modelName, result);
}

/* WHAT IT DOES: Makes the name of the converted file with the polygons of a weapon.
 * HOW: Gives the name of the model file an extension of the letter W and two digits.
 * Entry: the number of the weapon, the name of the model file, the place for the result.
 * Exit: the name is written. */
/* @implements 0x005E728C ff7 MakeWeaponPolygonFileName */
void MakeWeaponPolygonFileName(int weapon, int modelName, int result)
{
    MakeNumberedFileName(87, weapon, (void *)modelName, result);
}

/* WHAT IT DOES: Puts the polygon set of a battle model and its textures together as the
 *      resource a model is made of.
 * HOW: Makes the tables for the textures and loads each one from its file, with the conversion
 *      of source files switched off for that time. The resource has one polygon set.
 * Entry: the options for the model, the number of textures, the name of the model file, the
 *        options for the driver, the polygon set, a value that is not read.
 * Exit: the resource, or 0 when there is no memory. */
/* @implements 0x005E72A7 ff7 CreateBattleModelResource */
ModelResource *CreateBattleModelResource(ModelLoadOptions *options, int textureCount, int modelName, GraphicsLoadOptions *loadOptions, void *polygons, int unusedPicture)
{
    int loadResult[3];
    int copiedError;
    int copiedPicture;
    void *thisCopiedImage;
    int pathUsed[50];
    int problem;
    int texturePicture;
    void *loaded;
    int savedConversion;
    int number;
    int failed;
    ModelResource *result;

    failed = 1;
    result = (ModelResource *)AllocateClearedMemory(1, 36, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 0x7a0);
    if (result) {
        options->textureCount = textureCount;
        *(int *)((char *)result + 12) = textureCount;
        if (*(int *)((char *)result + 12) > 0) {
            *(int *)((char *)result + 16) = (int)AllocateClearedMemory(*(int *)((char *)result + 12), 4, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 0x7ac);
            *(int *)((char *)result + 20) = (int)AllocateClearedMemory(*(int *)((char *)result + 12), 4, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 0x7ad);
            *(int *)((char *)result + 24) = (int)AllocateClearedMemory(*(int *)((char *)result + 12), 4, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 0x7ae);
            if (*(int *)((char *)result + 16) && (*(int *)((char *)result + 20) && *(int *)((char *)result + 24))) {
                savedConversion = loadOptions->convertsSource;
                loadOptions->convertsSource = 0;
                for (number = 0; number < *(int *)((char *)result + 12); number++) {
                    MakeModelTextureFileName(number, modelName, (int)pathUsed);
                    loadOptions->flags |= 0x200;
                    *(Block12 *)&copiedError = *(Block12 *)LoadModelTexture((int)loadResult, loadOptions, (MemoryBlock *)pathUsed);
                    problem = copiedError;
                    texturePicture = copiedPicture;
                    loaded = thisCopiedImage;
                    if (!problem) {
                        *(int *)((char *)*(int *)((char *)result + 24) + number * 4) = (int)loaded;
                    }
                }
                loadOptions->convertsSource = savedConversion;
            }
        }
        result->polygonSetCount = 1;
        result->polygonSets = (int *)AllocateClearedMemory(*(int *)((char *)result + 28), 4, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 0x7ce);
        if (result->polygonSets) {
            *result->polygonSets = (int)polygons;
            failed = 0;
        }
    }
    if (failed) {
        FreeMemory((int)result, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 0x7d8);
        result = 0;
    }
    return result;
}

/* WHAT IT DOES: Makes a model out of a polygon set and the texture files of a battle model.
 * HOW: Makes the resource and builds the model from it.
 * Entry: the options for the model, the number of textures, the name of the model file, the
 *        polygon set, the picture, the options for the driver, a value that is not read, the
 *        graphics record.
 * Exit: the model, or 0. */
/* @implements 0x005E74BD ff7 BuildModelFromPolygons */
int BuildModelFromPolygons(ModelLoadOptions *options, int textureCount, int modelName, void *polygons, TimImage *picture, GraphicsLoadOptions *loadOptions, int unusedTextures, GraphicsState *graphics)
{
    int built;
    int resource;

    built = 0;
    resource = (int)CreateBattleModelResource(options, textureCount, modelName, loadOptions, polygons, (int)picture);
    if (resource) {
        built = BuildModel(resource, loadOptions, modelName, graphics);
    }
    return built;
}

/* WHAT IT DOES: Makes a model out of the polygon data of one part of a battle file.
 * HOW: Reads the polygons, writes them to a converted file when the options say so (a weapon
 *      under the letter W, anything else under P) and builds the model with as many textures as
 *      the list has.
 * Entry: the options for the model, the polygon data, the picture, the options for the driver,
 *        the list of textures, the name of the model file.
 * Exit: the model, or 0. */
/* @implements 0x005E7515 ff7 BuildModelFromLmd */
int BuildModelFromLmd(ModelLoadOptions *options, int *polygonData, TimImage *picture, GraphicsLoadOptions *loadOptions, ModelTextureList *textures, MemoryBlock *modelName)
{
    int name[50];
    int built;
    PolygonData *polygons;

    built = 0;
    polygons = ReadModelPolygons(options, polygonData, textures, picture);
    if (polygons) {
        if (options->writeConverted) {
            if (options->readsWeapon) {
                MakeWeaponPolygonFileName(options->partNumber, (int)modelName, (int)name);
            } else {
                MakeModelPolygonFileName(options->partNumber, (int)modelName, (int)name);
            }
            SavePolygonFile(name, polygons);
        }
        built = BuildModelFromPolygons(options, CountListItems(*(int *)((char *)textures + 8)), (int)modelName, polygons, picture, loadOptions, (int)textures, GetGraphicsState());
    }
    return built;
}
