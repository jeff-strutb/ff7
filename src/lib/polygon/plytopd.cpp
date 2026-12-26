#include "game.h"

/* A colour, blue first in memory. */
struct Colour {
    u8 blue;
    u8 green;
    u8 red;
    u8 alpha;
};

/* One polygon part of a bone. */
struct BonePiece {
    int spareNumber;
    void *model;
};

/* One bone of a skeleton. */
struct SkeletonBone {
    s8 *name;
    s8 *parent_name;
    int parent;
    float length;
    int piece_count;
    s8 **piece_names;
    BonePiece *pieces;
};

/* A skeleton read from a text file. */
struct PlySkeleton {
    char _00[8];
    int trace;
    int loadFlags;
    int bone_count;
    SkeletonBone *bones;
    int root_count;
    void *commands;
    int graphics;
};

/* One command for the matrix stack: 1 = push for a bone, 2 = pop. */
struct MatrixCommand {
    s16 kind;
    s16 bone;
};

extern char *modelKeywords[16];
extern char rootBoneName[];
extern char resourceFileEnding[];
extern char skeletonTraceText[];

/* WHAT IT DOES: Says whether a number has exactly one bit set.
 * HOW: Counts the bits.
 * Entry: the number.
 * Exit: returns 1 or 0. */
/* @implements 0x0068E940 ff7 IsPowerOfTwo */
int IsPowerOfTwo(int number)
{
    int bitCount;
    int result;

    result = 0;
    bitCount = CountSetBits(number);
    if (bitCount == 1) {
        result = 1;
    }
    return result;
}

/* WHAT IT DOES: Gives the first power of two above a number.
 * HOW: Looks for the highest bit from the top and doubles it. A power of two gives the next
 *      one, so callers test for that first.
 * Entry: the number.
 * Exit: returns the power of two; 1 if the number is not above 0. */
/* @implements 0x0068E970 ff7 NextPowerOfTwo */
int NextPowerOfTwo(int number)
{
    u32 bit;
    int i;
    int result;

    result = 1;
    if (number > 0) {
        bit = -0x80000000;
        for (i = 0; i < 32; i++) {
            if (number & bit) {
                result = bit * 2;
                break;
            }
            bit >>= 1;
        }
    }
    return result;
}

/* WHAT IT DOES: Blanks the comments of a text file that is read for models.
 * HOW: From a # to the end of the line every letter that is not a space becomes 0. The test for
 *      the line end asks for 10 twice.
 * Entry: length of the text, the text.
 * Exit: the text is changed. */
/* @implements 0x0068E9C7 ff7 BlankTextComments */
void BlankTextComments(int textLength, s8 *text)
{
    int i;
    s8 commentMark;

    commentMark = 35;
    i = 0;
    while (i < textLength) {
        if (text[i] == commentMark) {
            while (i < textLength) {
                if (isspace(text[i])) {
                    if (text[i] == 13 || (text[i] == 10 || text[i] == 10)) {
                        break;
                    }
                    i++;
                } else {
                    text[i] = 0;
                    i++;
                }
            }
        } else {
            i++;
        }
    }
}

/* WHAT IT DOES: Reads a colour from three words of a material file.
 * HOW: Red, green and blue follow each other in the file; alpha is set to 255.
 * Entry: where to put the colour, number of the first word, the words.
 * Exit: returns the number of the word after the colour. */
/* @implements 0x0068EA72 ff7 ReadMaterialColour */
int ReadMaterialColour(MaterialFileColour *colour, int wordIndex, int *words)
{
    s8 *word;

    word = (s8 *)words[wordIndex];
    colour->red = (int)ParseWholeNumber(word);
    wordIndex++;
    word = (s8 *)words[wordIndex];
    colour->green = (int)ParseWholeNumber(word);
    wordIndex++;
    word = (s8 *)words[wordIndex];
    colour->blue = (int)ParseWholeNumber(word);
    wordIndex++;
    word = (s8 *)words[wordIndex];
    colour->alpha = 255;
    return wordIndex;
}

/* WHAT IT DOES: Reads a texture place from two words of a material file when the texture's size
 *      is not known.
 * HOW: Divides both numbers by 256, the size of a texture page.
 * Entry: where to put the place, number of the first word, the words.
 * Exit: returns the number of the word after the place. */
/* @implements 0x0068EB04 ff7 ReadMaterialUv */
int ReadMaterialUv(MaterialUv *texturePlace, int wordIndex, int *words)
{
    s8 *word;

    word = (s8 *)words[wordIndex];
    texturePlace->u = atof((int)word) / 256.0;
    wordIndex++;
    word = (s8 *)words[wordIndex];
    texturePlace->v = atof((int)word) / 256.0;
    wordIndex++;
    return wordIndex;
}

/* WHAT IT DOES: Reads a texture place from two words of a material file for a texture of known
 *      size.
 * HOW: Both numbers are pixels; 0 becomes 1 and 255 becomes 254, so that the place stays off
 *      the edge. They are divided by width and height of the texture. The message about a place
 *      left of the image in its page is switched off by a local that is always 0.
 * Entry: one value that is not used, where to put the place, number of the first word, the
 *        words, smallest place across and down, width and height of the texture.
 * Exit: returns the number of the word after the place. */
/* @implements 0x0068EB68 ff7 ReadMaterialUvForImage */
int ReadMaterialUvForImage(int unusedSwitch, MaterialImageUv *texturePlace, int wordIndex, int *words, int leastU, int leastV, int textureWidth, int textureHeight)
{
    int thisReports;
    s8 *word;
    float place_v_used;
    float placeU;
    int wholeV;
    int message[50];
    int pixelU;

    thisReports = 0;
    word = (s8 *)words[wordIndex];
    pixelU = atoi((int)word);
    if (pixelU >= 0) {
        if (!pixelU) {
            pixelU = 1;
        }
        if (pixelU == 255) {
            pixelU = 254;
        }
    }
    placeU = (float)pixelU;
    if ((float)leastU > placeU && thisReports) {
        sprintf((int)message, (int)lowTextureUText, leastU, placeU);
        LogText((char *)message);
    }
    texturePlace->u = placeU / (float)textureWidth;
    wordIndex++;
    word = (s8 *)words[wordIndex];
    wholeV = atoi((int)word);
    if (wholeV >= 0) {
        if (!wholeV) {
            wholeV = 1;
        }
        if (wholeV == 255) {
            wholeV = 254;
        }
    }
    place_v_used = (float)wholeV;
    if ((float)leastV > place_v_used && thisReports) {
        sprintf((int)message, (int)lowTextureVText, leastV, place_v_used);
        LogText((char *)message);
    }
    texturePlace->v = place_v_used / (float)textureHeight;
    wordIndex++;
    return wordIndex;
}

/* WHAT IT DOES: Adds one triangle of a face from a text file to the model being built.
 * HOW: A table gives the three corners of the triangle. The kind of material says whether the
 *      triangle has one colour or one for each corner, and whether it has texture places. Each
 *      corner's position, colour and texture place are added as a vertex, then the triangle
 *      itself with the three normals of the face.
 * Entry: number of the triangle in its group, 0 or 1 for the half of the face, the positions,
 *        the normals, which are not used, the material, the corners of the face, the model.
 * Exit: three vertices and one triangle are added to the model. */
/* @implements 0x0068ECF8 ff7 AddFaceTriangle */
void AddFaceTriangle(int triangleIndex, int half, MemoryBlock *positions, int normals, int *material, TriangleFace *corners, PolygonData *polygonData)
{
    int normal;
    int myCornerIndex;
    int colourValue;
    int vertexIndex;
    RenderStateForm *cornerPositionNow;
    int vertexStart;
    int theUvSpace[2];
    int *cornerColour;
    SpriteShapeTriangle *triangle;
    RenderStateForm *texturePlaceAt;
    int positionSpace[3];
    int triangleSpace[6];

    cornerPositionNow = (RenderStateForm *)positionSpace;
    normal = 0;
    for (myCornerIndex = 0; myCornerIndex < 3; myCornerIndex++) {
        texturePlaceAt = 0;
        cornerColour = 0;
        switch ((u32)*material) {
        case 0:
            cornerColour = &colourValue;
            *(Colour *)cornerColour = *(Colour *)&material[faceTriangleCorners[half].first + 5];
            break;
        case 1:
            cornerColour = &colourValue;
            *(Colour *)cornerColour = *(Colour *)&material[*(int *)((char *)faceTriangleCorners + half * 12 + myCornerIndex * 4) + 5];
            break;
        case 2:
            cornerColour = &colourValue;
            *cornerColour = -1;
            texturePlaceAt = (RenderStateForm *)theUvSpace;
            *(Block8 *)texturePlaceAt = *(Block8 *)((char *)material + *(int *)((char *)faceTriangleCorners + half * 12 + myCornerIndex * 4) * 8 + 44);
            break;
        case 3:
            cornerColour = &colourValue;
            *(Colour *)cornerColour = *(Colour *)&material[faceTriangleCorners[half].first + 5];
            texturePlaceAt = (RenderStateForm *)theUvSpace;
            *(Block8 *)texturePlaceAt = *(Block8 *)((char *)material + *(int *)((char *)faceTriangleCorners + half * 12 + myCornerIndex * 4) * 8 + 44);
            break;
        case 4:
            cornerColour = &colourValue;
            *(Colour *)cornerColour = *(Colour *)&material[*(int *)((char *)faceTriangleCorners + half * 12 + myCornerIndex * 4) + 5];
            texturePlaceAt = (RenderStateForm *)theUvSpace;
            *(Block8 *)texturePlaceAt = *(Block8 *)((char *)material + *(int *)((char *)faceTriangleCorners + half * 12 + myCornerIndex * 4) * 8 + 44);
        }
        vertexIndex = *(int *)((char *)corners + *(int *)((char *)faceTriangleCorners + half * 12 + myCornerIndex * 4) * 4 + 24);
        *(Block12 *)cornerPositionNow = *(Block12 *)((char *)positions + vertexIndex * 12);
        AddPolygonVertex(vertexIndex, cornerColour, texturePlaceAt, normal, cornerPositionNow, polygonData);
    }
    vertexStart = triangleIndex * 3;
    triangle = (SpriteShapeTriangle *)triangleSpace;
    triangle->headValue = 0;
    triangle->firstCorner = vertexStart;
    triangle->secondCorner = vertexStart + 1;
    triangle->thirdCorner = vertexStart + 2;
    triangle->firstNormal = *(s16 *)((char *)corners + faceTriangleCorners[half].first * 4 + 40);
    triangle->secondNormal = *(s16 *)((char *)corners + faceTriangleCorners[half].second * 4 + 40);
    triangle->thirdNormal = *(s16 *)((char *)corners + faceTriangleCorners[half].third * 4 + 40);
    AddPolygonTriangle((int)triangle, polygonData);
}

/* WHAT IT DOES: Builds the polygon set of a model from the words of its PLY file, which holds
 *      the shape, and its MAT file, which holds the look of each face.
 * HOW: Reads the counts of vertices, normals and faces and then the lists. A face starts with
 *      its kind: 0 triangle, 1 square, 2 line, 3 sprite. The vertices are scaled. A line of the
 *      material file starts with the faces it is for: one number, a range with a minus or a
 *      list with commas. A letter says the kind of material: C one colour, G a colour for each
 *      corner, T texture, D texture with one colour, H texture with a colour for each corner.
 *      The material is copied to the faces of the line, but the copying stops one short of the
 *      last, so the last face of a list or range keeps an empty material. Texture places are
 *      measured by the size of the TIM image if the sizes are to be used. Then the groups are
 *      built and the normals added.
 * Entry: one value that is set to 1 at once, 1 to use the size of the textures, the scale, the
 *        resource with the images, the model, the words of the PLY file, the words of the MAT
 *        file.
 * Exit: the lists of the model are filled. */
/* @implements 0x0068EF7E ff7 BuildPolygonDataFromText */
void BuildPolygonDataFromText(int unusedSwitch, int usesTextureSize, float scale, ModelResource *resource, PolygonData *polygonData, TokenFile *plyFile, TokenFile *matFile)
{
    MemoryBlock *addedNormalNow;
    int normalIndex;
    int ownLeastV3;
    int theLeastU3;
    int width3Held;
    TimImage *theImage3;
    int height3Word;
    int leastV2;
    int flatLeftKept;
    int flatWidth;
    TimImage *ownFlatImage;
    int height2;
    int ownLeastV;
    int leastU;
    int curWidth;
    TimImage *curImage;
    int onePlainHeight;
    int blendModeHere;
    int materialFlags;
    int textStart;
    int commaPlace;
    int dash;
    int rangeEnd;
    int listKind;
    int listedCount;
    int separators;
    int rangeStart;
    int *oneFaceNumbers;
    int ownLine;
    int materialRoom;
    int face_kind_var;
    int tokenIndex;
    MemoryBlock *positionsLocal;
    FloatVector *normalNow;
    PolygonMaterial *materialRef;
    int i_kept;
    MemoryBlock *normal_table;
    FloatVector *position;
    s8 *token;
    int thisFaceCount;
    PolygonCorners *faceNow;
    int vertexCount;
    int materials;
    int materialTable;
    int normalCountUsed;
    int faceTable;

    unusedSwitch = 1;
    tokenIndex = 1;
    token = (s8 *)plyFile->tokens[tokenIndex];
    vertexCount = atoi((int)token);
    tokenIndex = 2;
    token = (s8 *)plyFile->tokens[tokenIndex];
    normalCountUsed = atoi((int)token);
    tokenIndex = 3;
    token = (s8 *)plyFile->tokens[tokenIndex];
    thisFaceCount = atoi((int)token);
    tokenIndex = 4;
    positionsLocal = 0;
    if (vertexCount > 0 && (positionsLocal = AllocateMemory(vertexCount * 12, "C:\\lib\\src\\polygon\\plytopd.cpp", 452), position = (FloatVector *)positionsLocal, positionsLocal)) {
        for (i_kept = 0; i_kept < vertexCount; i_kept++) {
            token = (s8 *)plyFile->tokens[tokenIndex];
            position->x = ParseFloatNumber(token) * scale;
            tokenIndex++;
            token = (s8 *)plyFile->tokens[tokenIndex];
            position->y = ParseFloatNumber(token) * scale;
            tokenIndex++;
            token = (s8 *)plyFile->tokens[tokenIndex];
            position->z = ParseFloatNumber(token) * scale;
            tokenIndex++;
            position++;
        }
    }
    normal_table = 0;
    if (normalCountUsed > 0 && (normal_table = AllocateMemory(normalCountUsed * 12, "C:\\lib\\src\\polygon\\plytopd.cpp", 480), normalNow = (FloatVector *)normal_table, normal_table)) {
        for (i_kept = 0; i_kept < normalCountUsed; i_kept++) {
            token = (s8 *)plyFile->tokens[tokenIndex];
            normalNow->x = ParseFloatNumber(token);
            tokenIndex++;
            token = (s8 *)plyFile->tokens[tokenIndex];
            normalNow->y = ParseFloatNumber(token);
            tokenIndex++;
            token = (s8 *)plyFile->tokens[tokenIndex];
            normalNow->z = ParseFloatNumber(token);
            tokenIndex++;
            normalNow++;
        }
    }
    faceTable = 0;
    if (thisFaceCount > 0 && (faceTable = (int)AllocateClearedMemory(thisFaceCount, 56, "C:\\lib\\src\\polygon\\plytopd.cpp", 508), faceNow = (PolygonCorners *)faceTable, (int)faceTable)) {
        for (i_kept = 0; i_kept < thisFaceCount; i_kept++) {
            token = (s8 *)plyFile->tokens[tokenIndex];
            face_kind_var = atoi((int)token);
            tokenIndex++;
            *(int *)&faceNow->isQuad = 0;
            switch (face_kind_var) {
            case 1:
                *(int *)&faceNow->isQuad = 1;
            case 0:
                *(int *)&faceNow->isPolygon = 1;
                token = (s8 *)plyFile->tokens[tokenIndex];
                faceNow->firstCorner = atoi((int)token);
                tokenIndex++;
                token = (s8 *)plyFile->tokens[tokenIndex];
                faceNow->secondCorner = atoi((int)token);
                tokenIndex++;
                token = (s8 *)plyFile->tokens[tokenIndex];
                faceNow->thirdCorner = atoi((int)token);
                tokenIndex++;
                token = (s8 *)plyFile->tokens[tokenIndex];
                faceNow->fourthCorner = atoi((int)token);
                tokenIndex++;
                token = (s8 *)plyFile->tokens[tokenIndex];
                faceNow->firstNormal = atoi((int)token);
                tokenIndex++;
                token = (s8 *)plyFile->tokens[tokenIndex];
                faceNow->secondNormal = atoi((int)token);
                tokenIndex++;
                token = (s8 *)plyFile->tokens[tokenIndex];
                faceNow->thirdNormal = atoi((int)token);
                tokenIndex++;
                token = (s8 *)plyFile->tokens[tokenIndex];
                faceNow->fourthNormal = atoi((int)token);
                tokenIndex++;
                break;
            case 2:
                faceNow->isLine = 1;
                token = (s8 *)plyFile->tokens[tokenIndex];
                faceNow->firstCorner = atoi((int)token);
                tokenIndex++;
                token = (s8 *)plyFile->tokens[tokenIndex];
                faceNow->secondCorner = atoi((int)token);
                tokenIndex++;
                token = (s8 *)plyFile->tokens[tokenIndex];
                tokenIndex++;
                token = (s8 *)plyFile->tokens[tokenIndex];
                tokenIndex++;
                token = (s8 *)plyFile->tokens[tokenIndex];
                tokenIndex++;
                token = (s8 *)plyFile->tokens[tokenIndex];
                tokenIndex++;
                token = (s8 *)plyFile->tokens[tokenIndex];
                tokenIndex++;
                token = (s8 *)plyFile->tokens[tokenIndex];
                tokenIndex++;
                break;
            case 3:
                faceNow->isSprite = 1;
                token = (s8 *)plyFile->tokens[tokenIndex];
                faceNow->firstCorner = atoi((int)token);
                tokenIndex++;
                token = (s8 *)plyFile->tokens[tokenIndex];
                faceNow->spriteWidth = atoi((int)token);
                tokenIndex++;
                token = (s8 *)plyFile->tokens[tokenIndex];
                faceNow->spriteHeight = atoi((int)token);
                tokenIndex++;
                token = (s8 *)plyFile->tokens[tokenIndex];
                tokenIndex++;
                token = (s8 *)plyFile->tokens[tokenIndex];
                tokenIndex++;
                token = (s8 *)plyFile->tokens[tokenIndex];
                tokenIndex++;
                token = (s8 *)plyFile->tokens[tokenIndex];
                tokenIndex++;
                token = (s8 *)plyFile->tokens[tokenIndex];
                tokenIndex++;
            }
            faceNow++;
        }
    }
    tokenIndex = 1;
    token = (s8 *)matFile->tokens[tokenIndex];
    materials = atoi((int)token);
    tokenIndex = 2;
    materialTable = 0;
    if (materials > 0) {
        if (thisFaceCount > materials) {
            materialRoom = thisFaceCount;
        } else {
            materialRoom = materials;
        }
        materialTable = (int)AllocateClearedMemory(materialRoom, 88, "C:\\lib\\src\\polygon\\plytopd.cpp", 663);
        materialRef = (PolygonMaterial *)materialTable;
        if (materialTable) {
            for (ownLine = 0; ownLine < materials; ownLine++) {
                token = (s8 *)matFile->tokens[tokenIndex];
                tokenIndex++;
                separators = CountLetterInText(44, token);
                if (separators > 0) {
                    listKind = 0;
                    listedCount = separators + 1;
                } else {
                    separators = CountLetterInText(45, token);
                    if (separators > 0) {
                        listKind = 1;
                        listedCount = 0;
                        dash = FindLetterInText(45, token);
                        if (dash >= 0) {
                            token[dash] = 0;
                            rangeStart = atoi((int)token);
                            rangeEnd = atoi((int)token + dash + 1);
                            listedCount = rangeEnd - rangeStart + 1;
                        }
                    } else {
                        listKind = 2;
                        listedCount = 1;
                    }
                }
                oneFaceNumbers = (int *)AllocateClearedMemory(listedCount, 4, "C:\\lib\\src\\polygon\\plytopd.cpp", 715);
                if (oneFaceNumbers) {
                    switch (listKind) {
                    case 0:
                        textStart = 0;
                        for (i_kept = 0; i_kept < listedCount - 1; i_kept++) {
                            commaPlace = FindLetterInText(44, (s8 *)((int)token + textStart));
                            token[commaPlace] = 0;
                            oneFaceNumbers[i_kept] = atoi((int)token + textStart);
                            textStart = commaPlace + 1;
                        }
                        oneFaceNumbers[i_kept] = atoi((int)token + textStart);
                        break;
                    case 1:
                        for (i_kept = 0; i_kept < listedCount; i_kept++) {
                            oneFaceNumbers[i_kept] = rangeStart + i_kept;
                        }
                        break;
                    case 2:
                        *oneFaceNumbers = atoi((int)token);
                    }
                    materialRef = (PolygonMaterial *)(materialTable + *oneFaceNumbers * 88);
                    token = (s8 *)matFile->tokens[tokenIndex];
                    materialFlags = ParseHexNumber(0, token);
                    materialRef->flags = materialFlags;
                    tokenIndex++;
                    token = (s8 *)matFile->tokens[tokenIndex];
                    tokenIndex++;
                    token = (s8 *)matFile->tokens[tokenIndex];
                    tokenIndex++;
                    blendModeHere = 4;
                    if (materialRef->flags & 4) {
                        blendModeHere = (materialRef->flags & 0x38) >> 3;
                    }
                    materialRef->blendMode = blendModeHere;
                    switch (*token) {
                    case 67:
                    case 99:
                        materialRef->kind = 0;
                        materialRef->flat = 1;
                        materialRef->smooth = 0;
                        materialRef->textured = 0;
                        ReadMaterialColour((MaterialFileColour *)((int)materialRef + 20), tokenIndex, matFile->tokens);
                        ReadMaterialColour((MaterialFileColour *)((int)materialRef + 24), tokenIndex, matFile->tokens);
                        ReadMaterialColour((MaterialFileColour *)((int)materialRef + 28), tokenIndex, matFile->tokens);
                        tokenIndex = ReadMaterialColour((MaterialFileColour *)((int)materialRef + 32), tokenIndex, matFile->tokens);
                        break;
                    case 71:
                    case 103:
                        materialRef->kind = 1;
                        materialRef->flat = 0;
                        materialRef->smooth = 1;
                        materialRef->textured = 0;
                        tokenIndex = ReadMaterialColour((MaterialFileColour *)((int)materialRef + 20), tokenIndex, matFile->tokens);
                        tokenIndex = ReadMaterialColour((MaterialFileColour *)((int)materialRef + 24), tokenIndex, matFile->tokens);
                        tokenIndex = ReadMaterialColour((MaterialFileColour *)((int)materialRef + 28), tokenIndex, matFile->tokens);
                        tokenIndex = ReadMaterialColour((MaterialFileColour *)((int)materialRef + 32), tokenIndex, matFile->tokens);
                        break;
                    case 84:
                    case 116:
                        materialRef->kind = 2;
                        materialRef->flat = 0;
                        materialRef->smooth = 0;
                        materialRef->textured = 1;
                        token = (s8 *)matFile->tokens[tokenIndex];
                        materialRef->textureNumber = atoi((int)token);
                        tokenIndex++;
                        if (usesTextureSize && (resource && (materialRef->textured && (materialRef->textureNumber >= 0 && materialRef->textureNumber < resource->textureCount)))) {
                            curImage = (TimImage *)resource->timImages[materialRef->textureNumber];
                            leastU = curImage->leastU;
                            ownLeastV = curImage->leastV;
                            curWidth = curImage->textureWidth;
                            onePlainHeight = curImage->textureHeight;
                            if (!IsPowerOfTwo(curWidth)) {
                                curWidth = NextPowerOfTwo(curWidth);
                            }
                            if (!IsPowerOfTwo(onePlainHeight)) {
                                onePlainHeight = NextPowerOfTwo(onePlainHeight);
                            }
                            tokenIndex = ReadMaterialUvForImage(unusedSwitch, (MaterialImageUv *)((int)materialRef + 44), tokenIndex, matFile->tokens, leastU, ownLeastV, curWidth, onePlainHeight);
                            tokenIndex = ReadMaterialUvForImage(unusedSwitch, (MaterialImageUv *)((int)materialRef + 52), tokenIndex, matFile->tokens, leastU, ownLeastV, curWidth, onePlainHeight);
                            tokenIndex = ReadMaterialUvForImage(unusedSwitch, (MaterialImageUv *)((int)materialRef + 60), tokenIndex, matFile->tokens, leastU, ownLeastV, curWidth, onePlainHeight);
                            tokenIndex = ReadMaterialUvForImage(unusedSwitch, (MaterialImageUv *)((int)materialRef + 68), tokenIndex, matFile->tokens, leastU, ownLeastV, curWidth, onePlainHeight);
                        } else {
                            tokenIndex = ReadMaterialUv((MaterialUv *)((int)materialRef + 44), tokenIndex, matFile->tokens);
                            tokenIndex = ReadMaterialUv((MaterialUv *)((int)materialRef + 52), tokenIndex, matFile->tokens);
                            tokenIndex = ReadMaterialUv((MaterialUv *)((int)materialRef + 60), tokenIndex, matFile->tokens);
                            tokenIndex = ReadMaterialUv((MaterialUv *)((int)materialRef + 68), tokenIndex, matFile->tokens);
                        }
                        break;
                    case 68:
                    case 100:
                        materialRef->kind = 3;
                        materialRef->flat = 1;
                        materialRef->smooth = 0;
                        materialRef->textured = 1;
                        token = (s8 *)matFile->tokens[tokenIndex];
                        materialRef->textureNumber = atoi((int)token);
                        tokenIndex++;
                        if (usesTextureSize && (resource && (materialRef->textured && (materialRef->textureNumber >= 0 && materialRef->textureNumber < resource->textureCount)))) {
                            ownFlatImage = (TimImage *)resource->timImages[materialRef->textureNumber];
                            flatLeftKept = ownFlatImage->leastU;
                            leastV2 = ownFlatImage->leastV;
                            flatWidth = ownFlatImage->textureWidth;
                            height2 = ownFlatImage->textureHeight;
                            if (!IsPowerOfTwo(flatWidth)) {
                                flatWidth = NextPowerOfTwo(flatWidth);
                            }
                            if (!IsPowerOfTwo(height2)) {
                                height2 = NextPowerOfTwo(height2);
                            }
                            tokenIndex = ReadMaterialUvForImage(unusedSwitch, (MaterialImageUv *)((int)materialRef + 44), tokenIndex, matFile->tokens, flatLeftKept, leastV2, flatWidth, height2);
                            tokenIndex = ReadMaterialUvForImage(unusedSwitch, (MaterialImageUv *)((int)materialRef + 52), tokenIndex, matFile->tokens, flatLeftKept, leastV2, flatWidth, height2);
                            tokenIndex = ReadMaterialUvForImage(unusedSwitch, (MaterialImageUv *)((int)materialRef + 60), tokenIndex, matFile->tokens, flatLeftKept, leastV2, flatWidth, height2);
                            tokenIndex = ReadMaterialUvForImage(unusedSwitch, (MaterialImageUv *)((int)materialRef + 68), tokenIndex, matFile->tokens, flatLeftKept, leastV2, flatWidth, height2);
                        } else {
                            tokenIndex = ReadMaterialUv((MaterialUv *)((int)materialRef + 44), tokenIndex, matFile->tokens);
                            tokenIndex = ReadMaterialUv((MaterialUv *)((int)materialRef + 52), tokenIndex, matFile->tokens);
                            tokenIndex = ReadMaterialUv((MaterialUv *)((int)materialRef + 60), tokenIndex, matFile->tokens);
                            tokenIndex = ReadMaterialUv((MaterialUv *)((int)materialRef + 68), tokenIndex, matFile->tokens);
                        }
                        ReadMaterialColour((MaterialFileColour *)((int)materialRef + 20), tokenIndex, matFile->tokens);
                        ReadMaterialColour((MaterialFileColour *)((int)materialRef + 24), tokenIndex, matFile->tokens);
                        ReadMaterialColour((MaterialFileColour *)((int)materialRef + 28), tokenIndex, matFile->tokens);
                        tokenIndex = ReadMaterialColour((MaterialFileColour *)((int)materialRef + 32), tokenIndex, matFile->tokens);
                        break;
                    case 72:
                    case 104:
                        materialRef->kind = 4;
                        materialRef->flat = 0;
                        materialRef->smooth = 1;
                        materialRef->textured = 1;
                        token = (s8 *)matFile->tokens[tokenIndex];
                        materialRef->textureNumber = atoi((int)token);
                        tokenIndex++;
                        if (usesTextureSize && (resource && (materialRef->textured && (materialRef->textureNumber >= 0 && materialRef->textureNumber < resource->textureCount)))) {
                            theImage3 = (TimImage *)resource->timImages[materialRef->textureNumber];
                            theLeastU3 = theImage3->leastU;
                            ownLeastV3 = theImage3->leastV;
                            width3Held = theImage3->textureWidth;
                            height3Word = theImage3->textureHeight;
                            if (!IsPowerOfTwo(width3Held)) {
                                width3Held = NextPowerOfTwo(width3Held);
                            }
                            if (!IsPowerOfTwo(height3Word)) {
                                height3Word = NextPowerOfTwo(height3Word);
                            }
                            tokenIndex = ReadMaterialUvForImage(unusedSwitch, (MaterialImageUv *)((int)materialRef + 44), tokenIndex, matFile->tokens, theLeastU3, ownLeastV3, width3Held, height3Word);
                            tokenIndex = ReadMaterialUvForImage(unusedSwitch, (MaterialImageUv *)((int)materialRef + 52), tokenIndex, matFile->tokens, theLeastU3, ownLeastV3, width3Held, height3Word);
                            tokenIndex = ReadMaterialUvForImage(unusedSwitch, (MaterialImageUv *)((int)materialRef + 60), tokenIndex, matFile->tokens, theLeastU3, ownLeastV3, width3Held, height3Word);
                            tokenIndex = ReadMaterialUvForImage(unusedSwitch, (MaterialImageUv *)((int)materialRef + 68), tokenIndex, matFile->tokens, theLeastU3, ownLeastV3, width3Held, height3Word);
                        } else {
                            tokenIndex = ReadMaterialUv((MaterialUv *)((int)materialRef + 44), tokenIndex, matFile->tokens);
                            tokenIndex = ReadMaterialUv((MaterialUv *)((int)materialRef + 52), tokenIndex, matFile->tokens);
                            tokenIndex = ReadMaterialUv((MaterialUv *)((int)materialRef + 60), tokenIndex, matFile->tokens);
                            tokenIndex = ReadMaterialUv((MaterialUv *)((int)materialRef + 68), tokenIndex, matFile->tokens);
                        }
                        tokenIndex = ReadMaterialColour((MaterialFileColour *)((int)materialRef + 20), tokenIndex, matFile->tokens);
                        tokenIndex = ReadMaterialColour((MaterialFileColour *)((int)materialRef + 24), tokenIndex, matFile->tokens);
                        tokenIndex = ReadMaterialColour((MaterialFileColour *)((int)materialRef + 28), tokenIndex, matFile->tokens);
                        tokenIndex = ReadMaterialColour((MaterialFileColour *)((int)materialRef + 32), tokenIndex, matFile->tokens);
                    }
                    for (i_kept = 1; i_kept < listedCount - 1; i_kept++) {
                        *(Block88 *)((char *)materialTable + oneFaceNumbers[i_kept] * 88) = *(Block88 *)materialRef;
                    }
                    FreeMemory((int)oneFaceNumbers, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x410);
                }
            }
        }
    }
    BuildPolygonGroups(1, positionsLocal, normal_table, thisFaceCount, faceTable, materials, (int *)materialTable, polygonData);
    if (polygonData) {
        addedNormalNow = normal_table;
        for (normalIndex = 0; normalIndex < normalCountUsed; normalIndex++) {
            AddPolygonNormal(addedNormalNow, polygonData);
            *(int *)&addedNormalNow += 12;
        }
    }
    FreeMemory(materialTable, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x42a);
    FreeMemory(faceTable, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x42b);
    FreeMemory((int)normal_table, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x42c);
    FreeMemory((int)positionsLocal, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x42d);
}

/* WHAT IT DOES: Makes a polygon set from the PLY and MAT files of a model and saves it as a
 *      polygon file.
 * HOW: Reads both files as words, builds the set, turns its lists into tables, writes the file
 *      and frees the lists.
 * Entry: a value that is handed on, the scale, the resource with the images, the kind of
 *        vertices, the names of the MAT file, the PLY file and the new file.
 * Exit: returns the polygon set, or 0. */
/* @implements 0x00690499 ff7 ConvertPlyModel */
void *ConvertPlyModel(int passedSwitch, int scale, ModelResource *resource, int vertexKind, void *matName, void *plyName, void *savedName)
{
    TokenFile *materialFile;
    PolygonData *polygonData;
    TokenFile *plyFile;

    polygonData = 0;
    plyFile = LoadTokenFile((int)BlankTextComments, plyName);
    if (plyFile) {
        materialFile = LoadTokenFile((int)BlankTextComments, matName);
        if (materialFile) {
            polygonData = CreatePolygonData(1, vertexKind);
            if (polygonData) {
                ((int (*)(int, int, int, int, int, int, int))BuildPolygonDataFromText)(passedSwitch, 1, scale, (int)resource, (int)polygonData, (int)plyFile, (int)materialFile);
                PackPolygonLists(polygonData);
                SavePolygonFile(savedName, polygonData);
                FreePolygonLists(polygonData);
            }
            FreeTokenFile(materialFile);
        }
        FreeTokenFile(plyFile);
    }
    return polygonData;
}

/* WHAT IT DOES: Gives the size of the numbers of all frames of an animation.
 * HOW: 24 bytes for the root and 12 for each bone, times the number of frames.
 * Entry: the animation or 0.
 * Exit: returns the size in bytes, or 0. */
/* @implements 0x0069055E ff7 GetAnimationDataSize */
int GetAnimationDataSize(SkeletonAnimation *animation)
{
    int size;

    size = 0;
    if (animation) {
        size = animation->frameCount * (animation->boneCount * 12 + 24);
    }
    return size;
}

/* WHAT IT DOES: Frees an animation.
 * HOW: Frees the matrices that were worked out ahead if it has them, the table of frames, the
 *      numbers and the record.
 * Entry: the animation or 0.
 * Exit: nothing. */
/* @implements 0x0069058E ff7 FreeAnimation */
void FreeAnimation(int animation)
{
    if (animation) {
        if (*(int *)((char *)animation + 24)) {
            FreeMemory(*(int *)((char *)animation + 28), "C:\\lib\\src\\polygon\\plytopd.cpp", 0x46f);
        }
        FreeMemory(*(int *)((char *)animation + 20), "C:\\lib\\src\\polygon\\plytopd.cpp", 0x472);
        FreeMemory(*(int *)((char *)animation + 16), "C:\\lib\\src\\polygon\\plytopd.cpp", 0x473);
        FreeMemory(animation, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x474);
    }
}

/* WHAT IT DOES: Makes the record of an animation with room for all its frames.
 * HOW: Allocates the record and one block for all the frame data, then a table with two
 *      pointers for each frame: to its 24 byte head and to the angles behind it, 12 bytes for
 *      each bone.
 * Entry: count of frames, count of bones, the order of the axes in three bytes.
 * Exit: returns the record, or 0. If a block could not be had, the record is returned without
 *        it. */
/* @implements 0x00690603 ff7 CreateAnimation */
SkeletonAnimation *CreateAnimation(int frameCount, int boneCount, int axisOrder)
{
    int i;
    AnimationFrame *frame;
    int data;
    int size;
    SkeletonAnimation *animationHeld;

    animationHeld = (SkeletonAnimation *)AllocateClearedMemory(1, 36, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x47c);
    if (animationHeld) {
        animationHeld->version = 1;
        animationHeld->frameCount = frameCount;
        animationHeld->boneCount = boneCount;
        animationHeld->axisOrder = axisOrder;
        size = GetAnimationDataSize(animationHeld);
        animationHeld->frameData = (int)AllocateClearedMemory(1, size, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x488);
        if (animationHeld->frameData) {
            animationHeld->frames = (AnimationFrame *)AllocateClearedMemory(animationHeld->frameCount, 8, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x48c);
            if (animationHeld->frames) {
                data = animationHeld->frameData;
                frame = animationHeld->frames;
                for (i = 0; i < animationHeld->frameCount; i++) {
                    frame->root = data;
                    *(&data) += 24;
                    frame->boneAngles = data;
                    *(&data) += animationHeld->boneCount * 12;
                    frame++;
                }
            }
        }
    }
    return animationHeld;
}

/* WHAT IT DOES: Sets one value, or all, of the root's position and angles in a frame of an
 *      animation.
 * HOW: 0 to 2 are the position along x, y, z, 3 to 5 the angles about x, y, z, 6 is everything.
 * Entry: which value, number of the frame, the values, the animation or 0.
 * Exit: nothing. */
/* @implements 0x00690720 ff7 SetAnimationRoot */
void SetAnimationRoot(int part, int frameIndex, AnimationRoot *root, int animation)
{
    if (animation) {
        switch (part) {
        case 0:
            *(int *)((char *)*(int *)((char *)*(int *)((char *)animation + 20) + frameIndex * 8) + 12) = root->x;
            break;
        case 1:
            *(int *)((char *)*(int *)((char *)*(int *)((char *)animation + 20) + frameIndex * 8) + 16) = root->y;
            break;
        case 2:
            *(int *)((char *)*(int *)((char *)*(int *)((char *)animation + 20) + frameIndex * 8) + 20) = root->z;
            break;
        case 3:
            *(int *)*(int *)((char *)*(int *)((char *)animation + 20) + frameIndex * 8) = root->angleX;
            break;
        case 4:
            *(int *)((char *)*(int *)((char *)*(int *)((char *)animation + 20) + frameIndex * 8) + 4) = root->angleY;
            break;
        case 5:
            *(int *)((char *)*(int *)((char *)*(int *)((char *)animation + 20) + frameIndex * 8) + 8) = root->angleZ;
            break;
        case 6:
            *(Block24 *)*(int *)((char *)*(int *)((char *)animation + 20) + frameIndex * 8) = *(Block24 *)root;
        }
    }
}

/* WHAT IT DOES: Sets one angle, or all three, of a bone in a frame of an animation.
 * HOW: 0 to 2 are the angles about x, y, z, 3 is all of them.
 * Entry: which value, number of the frame, number of the bone, the angles, the animation or 0.
 * Exit: nothing. */
/* @implements 0x0069080D ff7 SetAnimationBone */
void SetAnimationBone(int part, int frameIndex, int boneIndex, AnimationVector *angles, int animation)
{
    if (animation) {
        switch (part) {
        case 0:
            *(int *)((char *)*(int *)((char *)*(int *)((char *)animation + 20) + frameIndex * 8 + 4) + boneIndex * 12) = angles->x;
            break;
        case 1:
            *(int *)((char *)*(int *)((char *)*(int *)((char *)animation + 20) + frameIndex * 8 + 4) + boneIndex * 12 + 4) = angles->y;
            break;
        case 2:
            *(int *)((char *)*(int *)((char *)*(int *)((char *)animation + 20) + frameIndex * 8 + 4) + boneIndex * 12 + 8) = angles->z;
            break;
        case 3:
            *(Block12 *)((char *)*(int *)((char *)*(int *)((char *)animation + 20) + frameIndex * 8 + 4) + boneIndex * 12) = *(Block12 *)angles;
        }
    }
}

/* WHAT IT DOES: Loads an animation from a binary file.
 * HOW: Reads the head of 36 bytes, which must have version 1, and the numbers of all frames,
 *      and makes the table of the frames. The pointers that were saved with the head are
 *      replaced.
 * Entry: the file settings, the path.
 * Exit: returns the animation, or 0. */
/* @implements 0x006908CE ff7 LoadAnimation */
SkeletonAnimation *LoadAnimation(GraphicsLoadOptions *settings, void *path)
{
    int i;
    AnimationFrame *frame;
    MemoryBlock *theData;
    void *openFile;
    int oneIsLoaded;
    SkeletonAnimation *animation;
    int size;

    oneIsLoaded = 0;
    animation = 0;
    openFile = OpenGameFileWithSettings(settings, path);
    if (openFile) {
        animation = (SkeletonAnimation *)ReadGameFileToNewMemory(36, 1, (GameFile *)openFile);
        if (animation && animation->version == 1) {
            animation->hasMatrices = 0;
            animation->matrices = 0;
            animation->frameMatrices = 0;
            size = GetAnimationDataSize(animation);
            if (size > 0) {
                animation->frameData = (int)ReadGameFileToNewMemory(size, 1, (GameFile *)openFile);
                if (animation->frameData) {
                    animation->frames = (AnimationFrame *)AllocateClearedMemory(animation->frameCount, 8, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x4fb);
                    if (animation->frames) {
                        theData = (MemoryBlock *)animation->frameData;
                        frame = animation->frames;
                        for (i = 0; i < animation->frameCount; i++) {
                            frame->root = (int)theData;
                            *(int *)&theData += 24;
                            frame->boneAngles = (int)theData;
                            *(int *)&theData += animation->boneCount * 12;
                            frame++;
                        }
                        oneIsLoaded = 1;
                    }
                }
            }
        }
        CloseGameFile(openFile);
    }
    if (!oneIsLoaded) {
        FreeAnimation((int)animation);
        animation = 0;
    }
    return animation;
}

/* WHAT IT DOES: Loads an animation file from the default place.
 * HOW: Reads it with cleared file settings.
 * Entry: the path.
 * Exit: returns the animation, or 0. */
/* @implements 0x00690A46 ff7 LoadAnimationByName */
SkeletonAnimation *LoadAnimationByName(void *path)
{
    int settings[4];

    InitFileSettings(0, settings);
    return LoadAnimation((GraphicsLoadOptions *)settings, path);
}

/* WHAT IT DOES: Writes an animation to a binary file, if the conversion of source files is on.
 * HOW: Writes the head and the numbers of all frames.
 * Entry: the animation, the path.
 * Exit: returns 1 if it was written or the conversion is off, else 0. */
/* @implements 0x00690A6E ff7 SaveAnimation */
int SaveAnimation(SkeletonAnimation *animation, char *path)
{
    WrittenGameFile *file;
    int isDone;

    if (GetSourceConversion()) {
        isDone = 0;
        if (animation && GetAnimationDataSize(animation) > 0) {
            file = (WrittenGameFile *)OpenGameFile(3, path);
            if (file) {
                if (WriteGameFile(36, (int)animation, file) && WriteGameFile(GetAnimationDataSize(animation), *(int *)((char *)animation + 16), file)) {
                    isDone = 1;
                }
                CloseGameFile(file);
            }
        }
    } else {
        isDone = 1;
    }
    return isDone;
}

/* WHAT IT DOES: Scales the root positions of all frames of an animation.
 * HOW: Multiplies the three numbers by the factor.
 * Entry: the factor, the animation or 0.
 * Exit: nothing. */
/* @implements 0x00690B12 ff7 ScaleAnimation */
void ScaleAnimation(float factor, int animation)
{
    int i;

    if (animation) {
        for (i = 0; i < *(int *)((char *)animation + 4); i++) {
            *(float *)((char *)*(int *)((char *)*(int *)((char *)animation + 20) + i * 8) + 12) *= factor;
            *(float *)((char *)*(int *)((char *)*(int *)((char *)animation + 20) + i * 8) + 16) *= factor;
            *(float *)((char *)*(int *)((char *)*(int *)((char *)animation + 20) + i * 8) + 20) *= factor;
        }
    }
}

/* WHAT IT DOES: Finds which keyword stands on a line of a skeleton or animation text file.
 * HOW: Compares the line with the 15 keywords of a table, in order.
 * Entry: number of the line, the file's lines.
 * Exit: returns the keyword's number, 1 to 15, or 0 if the line is none of them. */
/* @implements 0x00690BA6 ff7 FindModelKeyword */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int FindModelKeyword(int line, int textFile)
{
    int i;
    int result;

    result = 0;
    for (i = 1; i < 16; i++) {
        if (!strcmp(modelKeywords[i], ((char **)((TokenFile *)textFile)->tokens)[line])) {
            result = i;
            break;
        }
    }
    return result;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Reads an animation text file and saves it as a binary one.
 * HOW: The header block says how many entries follow: frames, bones, order of the axes and the
 *      steps of a full turn, 256 if not given. The block of the root has a line of numbers for
 *      each of position x, y, z and angle x, y, z, one number a frame; each bone has its name
 *      and up to three lines of angles. Angles are turned into degrees by the steps of a turn.
 *      The number of bones is not set before the header is read, so a file without it uses what
 *      is on the stack.
 * Entry: path of the text file, path of the binary file.
 * Exit: returns 1 if it was saved, or if the conversion of source files is off, else 0. */
/* @implements 0x00690C4C ff7 ConvertAnimationText */
int ConvertAnimationText(PathBuffer *textPath, void *savedPath)
{
    int failMessageUsed[50];
    float oneAngleValue;
    int myTraceText[50];
    int inBoneValue;
    int inRoot;
    int onePart;
    int axisCur;
    int tracesNow;
    int lineIndexNow;
    u8 axisOrder;
    TokenFile *textFile;
    float boneTurnX;
    float boneTurnY;
    float boneTurnZ;
    int oneBoneIndex;
    int thisHeaderEntry;
    int keyword;
    int ownFrameIndex;
    float stepsPerTurn;
    s8 *orderTextAt;
    int boneTotal;
    int isSaved;
    int animation;
    float oneRootAngleX;
    float curRootAngleY;
    float ownRootAngleZ;
    float rootPlaceX;
    float rootYHere;
    float rootPlaceZ;
    int entryCountHeld;
    int frameCountWord;

    tracesNow = 0;
    if (GetSourceConversion()) {
        isSaved = 0;
        frameCountWord = 0;
        stepsPerTurn = 256.0f;
        textFile = LoadTokenFile(0, textPath);
        if (textFile) {
            lineIndexNow = 0;
            entryCountHeld = 0;
            while (lineIndexNow < textFile->tokenCount) {
                keyword = FindModelKeyword(lineIndexNow, (int)textFile);
                lineIndexNow++;
                if (keyword == 1) {
                    entryCountHeld = (int)GetTokenWholeNumber(lineIndexNow, textFile);
                    lineIndexNow++;
                    break;
                }
            }
            if (entryCountHeld > 0) {
                for (thisHeaderEntry = 0; thisHeaderEntry < entryCountHeld; thisHeaderEntry++) {
                    keyword = FindModelKeyword(lineIndexNow, (int)textFile);
                    lineIndexNow++;
                    switch (keyword) {
                    case 1:
                        entryCountHeld = (int)GetTokenWholeNumber(lineIndexNow, textFile);
                        break;
                    case 4:
                        frameCountWord = (int)GetTokenWholeNumber(lineIndexNow, textFile);
                        break;
                    case 5:
                        boneTotal = (int)GetTokenWholeNumber(lineIndexNow, textFile);
                        break;
                    case 6:
                        orderTextAt = (s8 *)textFile->tokens[lineIndexNow];
                        *(int *)&axisOrder = 0;
                        for (axisCur = 0; axisCur < 3; axisCur++) {
                            switch (orderTextAt[axisCur]) {
                            case 88:
                            case 120:
                                *(u8 *)((char *)&axisOrder + axisCur) = 0;
                                break;
                            case 89:
                            case 121:
                                *(u8 *)((char *)&axisOrder + axisCur) = 1;
                                break;
                            case 90:
                            case 122:
                                *(u8 *)((char *)&axisOrder + axisCur) = 2;
                            }
                        }
                        break;
                    case 7:
                        stepsPerTurn = GetTokenFloat(lineIndexNow, textFile);
                    }
                    lineIndexNow++;
                }
                if (frameCountWord > 0 && (boneTotal >= 0 && stepsPerTurn > 0.0f)) {
                    animation = (int)CreateAnimation(frameCountWord, boneTotal, *(int *)&axisOrder);
                    if (animation) {
                        inRoot = 1;
                        keyword = FindModelKeyword(lineIndexNow, (int)textFile);
                        if (keyword == 9) {
                            lineIndexNow++;
                        } else {
                            inRoot = 0;
                        }
                        while (inRoot && lineIndexNow < textFile->tokenCount) {
                            keyword = FindModelKeyword(lineIndexNow, (int)textFile);
                            lineIndexNow++;
                            switch (keyword) {
                            case 10:
                                onePart = 0;
                                break;
                            case 11:
                                onePart = 1;
                                break;
                            case 12:
                                onePart = 2;
                                break;
                            case 13:
                                onePart = 3;
                                break;
                            case 14:
                                onePart = 4;
                                break;
                            case 15:
                                onePart = 5;
                                break;
                            default:
                                inRoot = 0;
                                lineIndexNow--;
                            }
                            if (inRoot) {
                                for (ownFrameIndex = 0; ownFrameIndex < frameCountWord; ownFrameIndex++) {
                                    switch (onePart) {
                                    case 0:
                                        rootPlaceX = GetTokenFloat(lineIndexNow, textFile);
                                        break;
                                    case 1:
                                        rootYHere = GetTokenFloat(lineIndexNow, textFile);
                                        break;
                                    case 2:
                                        rootPlaceZ = GetTokenFloat(lineIndexNow, textFile);
                                        break;
                                    case 3:
                                        oneRootAngleX = GetTokenFloat(lineIndexNow, textFile);
                                        oneRootAngleX = oneRootAngleX / stepsPerTurn * 360.0f;
                                        break;
                                    case 4:
                                        curRootAngleY = GetTokenFloat(lineIndexNow, textFile);
                                        curRootAngleY = curRootAngleY / stepsPerTurn * 360.0f;
                                        break;
                                    case 5:
                                        ownRootAngleZ = GetTokenFloat(lineIndexNow, textFile);
                                        ownRootAngleZ = ownRootAngleZ / stepsPerTurn * 360.0f;
                                    }
                                    SetAnimationRoot(onePart, ownFrameIndex, (AnimationRoot *)&oneRootAngleX, animation);
                                    lineIndexNow++;
                                }
                            }
                        }
                        for (oneBoneIndex = 0; oneBoneIndex < boneTotal; oneBoneIndex++) {
                            if (tracesNow) {
                                sprintf((int)myTraceText, (int)boneTraceText, oneBoneIndex, textFile->tokens[lineIndexNow]);
                                OutputDebugStringA((int)myTraceText);
                            }
                            lineIndexNow++;
                            inBoneValue = 1;
                            while (inBoneValue && lineIndexNow < textFile->tokenCount) {
                                keyword = FindModelKeyword(lineIndexNow, (int)textFile);
                                lineIndexNow++;
                                switch (keyword) {
                                case 13:
                                    onePart = 0;
                                    break;
                                case 14:
                                    onePart = 1;
                                    break;
                                case 15:
                                    onePart = 2;
                                    break;
                                default:
                                    inBoneValue = 0;
                                    lineIndexNow--;
                                }
                                if (inBoneValue) {
                                    for (ownFrameIndex = 0; ownFrameIndex < frameCountWord; ownFrameIndex++) {
                                        switch (onePart) {
                                        case 0:
                                            oneAngleValue = GetTokenFloat(lineIndexNow, textFile);
                                            boneTurnX = oneAngleValue / stepsPerTurn * 360.0f;
                                            break;
                                        case 1:
                                            oneAngleValue = GetTokenFloat(lineIndexNow, textFile);
                                            boneTurnY = oneAngleValue / stepsPerTurn * 360.0f;
                                            break;
                                        case 2:
                                            oneAngleValue = GetTokenFloat(lineIndexNow, textFile);
                                            boneTurnZ = oneAngleValue / stepsPerTurn * 360.0f;
                                        }
                                        SetAnimationBone(onePart, ownFrameIndex, oneBoneIndex, (AnimationVector *)&boneTurnX, animation);
                                        lineIndexNow++;
                                    }
                                }
                            }
                        }
                        if (SaveAnimation((SkeletonAnimation *)animation, (char *)savedPath)) {
                            isSaved = 1;
                        }
                        FreeAnimation(animation);
                    }
                } else if (stepsPerTurn <= 0.0f) {
                    LogText("INVALID ANIMATION DEGREE RESOLUTION \n");
                }
            }
            FreeTokenFile(textFile);
        } else {
            sprintf((int)failMessageUsed, (int)"ERROR: COULD NOT LOAD ANIMATION FILE %s\n", (int)textPath);
            LogText((char *)failMessageUsed);
        }
    } else {
        isSaved = 1;
    }
    return isSaved;
}

/* WHAT IT DOES: Frees a table of texts and the texts in it.
 * HOW: Frees each text and clears its place, then frees the table.
 * Entry: number of texts, the table or 0.
 * Exit: nothing. */
/* @implements 0x00691385 ff7 FreeTextTable */
void FreeTextTable(int textCount, int *texts)
{
    int i;

    if (texts) {
        for (i = 0; i < textCount; i++) {
            FreeMemory(texts[i], "C:\\lib\\src\\polygon\\plytopd.cpp", 0x6ed);
            texts[i] = 0;
        }
        FreeMemory((int)texts, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x6f1);
    }
}

/* WHAT IT DOES: Frees a skeleton with its bones and models.
 * HOW: Frees the command list, then for each bone the models of its parts, the names of the
 *      parts and the two names of the bone. The models are freed only if the skeleton was
 *      prepared with a graphics record.
 * Entry: the skeleton or 0.
 * Exit: nothing. */
/* @implements 0x006913EE ff7 FreeSkeleton */
void FreeSkeleton(Skeleton *skeleton)
{
    FreedBonePart *part;
    int thePartIndex;
    int boneIndex;
    FreedBone *bone;

    if (skeleton) {
        FreeLinkedListAt((GraphicsState *)((int)skeleton + 28));
        bone = (FreedBone *)*(int *)((char *)skeleton + 20);
        if (*(int *)((char *)skeleton + 20)) {
            for (boneIndex = 0; boneIndex < *(int *)((char *)skeleton + 16); boneIndex++) {
                if (bone->parts) {
                    part = bone->parts;
                    for (thePartIndex = 0; thePartIndex < bone->partCount; thePartIndex++) {
                        if (skeleton->graphics) {
                            FreeModel(part->model, (GraphicsState *)skeleton->graphics);
                            part->model = 0;
                        }
                        part++;
                    }
                    FreeMemory((int)bone->parts, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x717);
                }
                FreeTextTable(bone->partCount, bone->partNames);
                FreeMemory(bone->parentName, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x71b);
                FreeMemory(bone->name, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x71c);
                bone++;
            }
            FreeMemory(*(int *)((char *)skeleton + 20), "C:\\lib\\src\\polygon\\plytopd.cpp", 0x721);
        }
        FreeMemory((int)skeleton, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x724);
    }
}

/* WHAT IT DOES: Makes a skeleton with room for a number of bones.
 * HOW: Allocates the record of 168 bytes and a cleared table with 28 bytes for each bone.
 * Entry: number of bones.
 * Exit: returns the skeleton, or 0. */
/* @implements 0x00691548 ff7 CreateSkeleton */
Skeleton *CreateSkeleton(int boneCount)
{
    int hasFailed;
    Skeleton *skeleton;

    hasFailed = 1;
    skeleton = (Skeleton *)AllocateClearedMemory(1, 168, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x72e);
    if (skeleton) {
        skeleton->version = 1;
        *(int *)&skeleton->isActive = 1;
        skeleton->boneCount = boneCount;
        skeleton->bones = (SkeletonPartsBone *)AllocateClearedMemory(boneCount, 28, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x737);
        if (skeleton->bones) {
            hasFailed = 0;
        }
    }
    if (hasFailed) {
        FreeSkeleton(skeleton);
        skeleton = 0;
    }
    return skeleton;
}

/* WHAT IT DOES: Reads a skeleton from its text file.
 * HOW: Goes to the folder if one is given and reads the lines. The header block says how many
 *      entries follow, and one of them gives the count of bones; 0 counts as 1. Each bone then
 *      has a name, a parent name, a length, whose sign is turned round, and a count of parts
 *      with one name each. In the end each parent name is looked up and its number is kept, -1
 *      for the root. The count of bones is not set before the search for it, so a file without
 *      one uses what is on the stack.
 * Entry: the file settings, folder or 0, name of the file.
 * Exit: returns the skeleton, or 0 if it could not be read. The old folder is set again. */
/* @implements 0x006915E1 ff7 LoadSkeletonText */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int LoadSkeletonText(int settings, int folder, int fileName)
{
    SkeletonBone *candidate;
    int k;
    int j;
    SkeletonBone *limb;
    int current_row;
    int aborted;
    u8 old_directory[200];
    TokenFile *parser;
    int i;
    int key;
    PlySkeleton *skel;
    int changed;
    int joint_count;
    int entries;

    skel = 0;
    changed = 0;
    if (folder) {
        changed = ChangeFileDirectory((GraphicsLoadOptions *)settings, (s8 *)folder, old_directory);
    }
    aborted = 1;
    parser = LoadTokenFileWithSettings((int)BlankTextComments, (GraphicsLoadOptions *)settings, (void *)fileName);
    if (parser) {
        current_row = 0;
        entries = 0;
        while (current_row < parser->tokenCount) {
            key = FindModelKeyword(current_row, (int)parser);
            current_row++;
            if (key == 1) {
                entries = (int)GetTokenWholeNumber(current_row, parser);
                current_row++;
                break;
            }
        }
        if (entries > 0) {
            for (i = 0; i < entries; i++) {
                key = FindModelKeyword(current_row, (int)parser);
                current_row++;
                switch (key) {
                case 1:
                    entries = (int)GetTokenWholeNumber(current_row, parser);
                    break;
                case 5:
                    joint_count = (int)GetTokenWholeNumber(current_row, parser);
                    if (!joint_count) {
                        joint_count = 1;
                    }
                    break;
                case 8:
                    joint_count = (int)GetTokenWholeNumber(current_row, parser);
                    if (!joint_count) {
                        joint_count = 1;
                    }
                }
                current_row++;
            }
            if (joint_count > 0) {
                skel = (PlySkeleton *)CreateSkeleton(joint_count);
                if (skel) {
                    aborted = 0;
                    limb = skel->bones;
                    for (i = 0; i < joint_count; i++) {
                        limb->name = (s8 *)DuplicateString(GetTokenText(current_row, parser));
                        current_row++;
                        limb->parent_name = (s8 *)DuplicateString(GetTokenText(current_row, parser));
                        current_row++;
                        limb->length = GetTokenFloat(current_row, parser);
                        limb->length = -limb->length;
                        current_row++;
                        limb->piece_count = (int)GetTokenWholeNumber(current_row, parser);
                        current_row++;
                        if (limb->piece_count > 0) {
                            limb->pieces = (BonePiece *)AllocateClearedMemory(limb->piece_count, 8, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x7bc);
                            limb->piece_names = (s8 **)AllocateClearedMemory(limb->piece_count, 4, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x7bd);
                            if (limb->pieces && limb->piece_names) {
                                for (j = 0; j < limb->piece_count; j++) {
                                    limb->piece_names[j] = (s8 *)DuplicateString(GetTokenText(current_row, parser));
                                    current_row++;
                                }
                            } else {
                                aborted = 1;
                                break;
                            }
                        }
                        limb++;
                    }
                    limb = skel->bones;
                    for (i = 0; i < joint_count; i++) {
                        if (!strcmp((const char *)limb->parent_name, (const char *)rootBoneName)) {
                            limb->parent = -1;
                        } else {
                            candidate = skel->bones;
                            for (k = 0; k < joint_count; k++) {
                                if (!strcmp((const char *)limb->parent_name, (const char *)candidate->name)) {
                                    limb->parent = k;
                                    break;
                                }
                                candidate++;
                            }
                        }
                        limb++;
                    }
                }
            }
        }
        FreeTokenFile(parser);
    }
    if (aborted) {
        FreeSkeleton((Skeleton *)skel);
        skel = 0;
    }
    if (folder && changed) {
        ChangeFileDirectory((GraphicsLoadOptions *)settings, (s8 *)old_directory, 0);
    }
    return (int)skel;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Reads a skeleton text file from the default place.
 * HOW: Reads it with cleared file settings.
 * Entry: folder or 0, name of the file.
 * Exit: returns the skeleton, or 0. */
/* @implements 0x00691BF5 ff7 LoadSkeletonByName */
int LoadSkeletonByName(int folder, int fileName)
{
    int settings[4];

    InitFileSettings(0, settings);
    return LoadSkeletonText((int)settings, folder, fileName);
}

/* WHAT IT DOES: Writes the matrix stack commands for all bones below one bone.
 * HOW: Looks for the bones whose parent is the one given, by name if both names are known, else
 *      by number. For each it adds a push command, calls itself for the bones below, and adds a
 *      pop command. A trace is printed if the skeleton asks for it.
 * Entry: number of the bone, the skeleton.
 * Exit: returns 1 if the bone has any bones below it, else 0. */
/* @implements 0x00691C21 ff7 AddChildBoneCommands */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int AddChildBoneCommands(int parentIndex, int skeleton)
{
    int is_match;
    SkeletonBone *parent;
    MatrixCommand command;
    int bone_index;
    SkeletonBone *bone;
    int value;
    int result;

    result = 0;
    if (skeleton) {
        bone = ((PlySkeleton *)skeleton)->bones;
        parent = &((PlySkeleton *)skeleton)->bones[parentIndex];
        for (bone_index = 0; bone_index < ((PlySkeleton *)skeleton)->bone_count; bone_index++) {
            is_match = 0;
            if (bone->parent_name && parent->name) {
                if (!strcmp((const char *)bone->parent_name, (const char *)parent->name)) {
                    is_match = 1;
                }
            } else if (bone->parent == parentIndex) {
                is_match = 1;
            }
            if (is_match) {
                if (((PlySkeleton *)skeleton)->trace) {
                    OutputDebugStringA((int)"PUSH \n");
                    if (bone->name) {
                        sprintf((int)skeletonTraceText, (int)"CHILD: %d %s \n", bone_index, (int)bone->name);
                        OutputDebugStringA((int)skeletonTraceText);
                    } else {
                        sprintf((int)skeletonTraceText, (int)"CHILD: %d \n", bone_index);
                        OutputDebugStringA((int)skeletonTraceText);
                    }
                }
                command.kind = 1;
                command.bone = bone_index;
                value = *(int *)&command;
                AddListItemLast(value, (int)((PlySkeleton *)skeleton)->commands);
                if (!AddChildBoneCommands(bone_index, skeleton)) {
                    if (((PlySkeleton *)skeleton)->trace) {
                        OutputDebugStringA((int)"END \n");
                    }
                }
                if (((PlySkeleton *)skeleton)->trace) {
                    OutputDebugStringA((int)"POP \n");
                }
                command.kind = 2;
                command.bone = bone_index;
                value = *(int *)&command;
                AddListItemLast(value, (int)((PlySkeleton *)skeleton)->commands);
                result = 1;
            }
            bone++;
        }
    }
    return result;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Scales the lengths of all bones of a skeleton.
 * HOW: Multiplies each length by the factor.
 * Entry: the factor, the skeleton or 0.
 * Exit: nothing. */
/* @implements 0x00691E1E ff7 ScaleSkeletonBones */
void ScaleSkeletonBones(float factor, Skeleton *skeleton)
{
    int i;

    if (skeleton) {
        for (i = 0; i < skeleton->boneCount; i++) {
            skeleton->bones[i].boneLength *= factor;
        }
    }
}

/* WHAT IT DOES: Gives back the textures of all drawing states of a polygon set.
 * HOW: Releases the texture of each state and clears its place.
 * Entry: the polygon set or 0.
 * Exit: nothing. */
/* @implements 0x00691E6E ff7 ReleasePolygonTextures */
void ReleasePolygonTextures(PolygonData *polygonData)
{
    ReleasedRenderState *renderState;
    int stateIndex;

    if (polygonData) {
        for (stateIndex = 0; stateIndex < polygonData->renderStateCount; stateIndex++) {
            renderState = (ReleasedRenderState *)(polygonData->renderStates + stateIndex * 100);
            if (renderState) {
                ReleaseTexture((TextureOrDeviceCaps *)renderState->texture);
                renderState->texture = 0;
            }
        }
    }
}

/* WHAT IT DOES: Sets one blend mode for all drawing states of a polygon set.
 * HOW: Takes the mode from the load options; 6 keeps the mode each state has.
 * Entry: the load options from their driver bits on, the polygon set, one value that is not
 *        used.
 * Exit: nothing. */
/* @implements 0x00691ECD ff7 SetPolygonBlendMode */
void SetPolygonBlendMode(PolygonBlendOptions *blendOptions, BlendedPolygonData *polygonData, int unusedValue)
{
    RenderStateForm *renderState;
    int stateIndex;

    if (blendOptions && polygonData) {
        for (stateIndex = 0; stateIndex < (int)polygonData->renderStateCount; stateIndex++) {
            renderState = (RenderStateForm *)((int)polygonData->renderStates + stateIndex * 100);
            if (renderState) {
                SetStateBlendMode(1, (int)blendOptions->blendMode, renderState);
            }
        }
    }
}

/* WHAT IT DOES: Gives the image of a texture the alpha and the blend mode of a drawing state.
 * HOW: Copies the two values.
 * Entry: the image, the state; nothing is done if one is 0.
 * Exit: nothing. */
/* @implements 0x00691F2E ff7 SetTextureBlend */
void SetTextureBlend(TextureImage *image, RenderStateForm *renderState)
{
    if (image && renderState) {
        image->blendAlpha = renderState->blendAlpha;
        image->blendMode = renderState->blendMode;
    }
}

/* WHAT IT DOES: Makes the textures for the drawing states of a polygon set.
 * HOW: Each state that has a texture with a number in range gets one of its own, made from the
 *      image with that number after the image has taken over the blend mode of the state.
 * Entry: the load options, number of images, the images, the polygon set, the graphics record.
 * Exit: the states hold their textures. */
/* @implements 0x00691F5D ff7 MakePolygonTextures */
void MakePolygonTextures(GraphicsLoadOptions *options, int imageCount, int *images, TexturedPolygonData *polygonData, GraphicsState *graphics)
{
    TextureImage *image;
    RenderStateForm *renderState;
    int stateIndex;

    if (polygonData && images) {
        for (stateIndex = 0; stateIndex < (int)polygonData->renderStateCount; stateIndex++) {
            renderState = (RenderStateForm *)((int)polygonData->renderStates + stateIndex * 100);
            if (renderState && (*(int *)((char *)renderState + 8) & 2 && *(int *)((char *)renderState + 16) < imageCount)) {
                image = (TextureImage *)images[*(int *)((char *)renderState + 16)];
                SetTextureBlend(image, renderState);
                *(int *)((char *)renderState + 20) = CreateTextureFromImage(options, image, graphics);
            }
        }
    }
}

/* WHAT IT DOES: Makes a skeleton ready to draw.
 * HOW: Uses default options if none are given. Counts the bones without a parent and scales the
 *      skeleton. Then it lists the matrix stack commands, a push and a pop for each root with
 *      the bones below in between, and loads the model of each part of each bone if the options
 *      ask for it.
 * Entry: folder or 0, the skeleton, the options or 0, the graphics record.
 * Exit: the skeleton holds its command list and models. The old folder is set again. */
/* @implements 0x00692002 ff7 PrepareSkeleton */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void PrepareSkeleton(int folder, int skeleton, int options, int graphics)
{
    int new_model;
    BonePiece *piece_entry;
    int m;
    char name[200];
    MatrixCommand matrix_command;
    int command_bits;
    char buffer[200];
    int no_parent;
    u8 old_directory[200];
    int i;
    SkeletonBone *each_bone;
    int directory_set;
    int num_roots;
    GraphicsLoadOptions defaults;

    if (!options) {
        InitLoadOptions(&defaults);
        options = (int)&defaults;
    }
    if (skeleton) {
        directory_set = 0;
        if (folder) {
            directory_set = ChangeFileDirectory((GraphicsLoadOptions *)(options + 64), (s8 *)folder, old_directory);
        }
        ((PlySkeleton *)skeleton)->graphics = graphics;
        ((PlySkeleton *)skeleton)->loadFlags = ((GraphicsLoadOptions *)options)->flags;
        num_roots = 0;
        each_bone = ((PlySkeleton *)skeleton)->bones;
        for (i = 0; i < ((PlySkeleton *)skeleton)->bone_count; i++) {
            if (each_bone->parent_name) {
                if (!strcmp((const char *)each_bone->parent_name, (const char *)rootBoneName)) {
                    num_roots++;
                }
            } else if (each_bone->parent == -1) {
                num_roots++;
            }
            each_bone++;
        }
        ((PlySkeleton *)skeleton)->root_count = num_roots;
        ScaleSkeletonBones(((GraphicsLoadOptions *)options)->scale, (Skeleton *)skeleton);
        if (((PlySkeleton *)skeleton)->root_count > 0) {
            ((PlySkeleton *)skeleton)->commands = MakeLinkedList(0);
            if (((PlySkeleton *)skeleton)->commands) {
                num_roots = 0;
                each_bone = ((PlySkeleton *)skeleton)->bones;
                for (i = 0; i < ((PlySkeleton *)skeleton)->bone_count; i++) {
                    no_parent = 0;
                    if (each_bone->parent_name) {
                        if (!strcmp((const char *)each_bone->parent_name, (const char *)rootBoneName)) {
                            no_parent = 1;
                        }
                    } else if (each_bone->parent == -1) {
                        no_parent = 1;
                    }
                    if (no_parent) {
                        if (((PlySkeleton *)skeleton)->trace) {
                            if (each_bone->name) {
                                sprintf((int)buffer, (int)"ROOT CHILD: %d %s \n", i, (int)each_bone->name);
                                OutputDebugStringA((int)buffer);
                            } else {
                                sprintf((int)buffer, (int)"ROOT CHILD: %d \n", i);
                                OutputDebugStringA((int)buffer);
                            }
                        }
                        matrix_command.kind = 1;
                        matrix_command.bone = i;
                        command_bits = *(int *)&matrix_command;
                        AddListItemLast(command_bits, (int)((PlySkeleton *)skeleton)->commands);
                        AddChildBoneCommands(i, skeleton);
                        matrix_command.kind = 2;
                        matrix_command.bone = i;
                        command_bits = *(int *)&matrix_command;
                        AddListItemLast(command_bits, (int)((PlySkeleton *)skeleton)->commands);
                        num_roots++;
                    }
                    each_bone++;
                }
                each_bone = ((PlySkeleton *)skeleton)->bones;
                for (i = 0; i < ((PlySkeleton *)skeleton)->bone_count; i++) {
                    for (m = 0; m < each_bone->piece_count; m++) {
                        if (each_bone->pieces) {
                            piece_entry = &each_bone->pieces[m];
                            if (each_bone->piece_names) {
                                sprintf((int)name, (int)"%s.%s", (int)each_bone->piece_names[m], (int)resourceFileEnding);
                                new_model = 0;
                                if (((GraphicsLoadOptions *)options)->loadsParts) {
                                    new_model = LoadModel((GraphicsLoadOptions *)options, (int)name, (GraphicsState *)graphics);
                                }
                                if (new_model) {
                                    piece_entry->model = (void *)new_model;
                                }
                            }
                        }
                    }
                    each_bone++;
                }
            }
        }
        if (folder && directory_set) {
            ChangeFileDirectory((GraphicsLoadOptions *)(options + 64), (s8 *)old_directory, 0);
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Switches the polygon sets of all parts of a skeleton on or off.
 * HOW: Writes the switch at the start of each polygon set.
 * Entry: 1 to show, 0 to hide; the skeleton or 0.
 * Exit: nothing. */
/* @implements 0x0069250D ff7 ShowSkeleton */
void ShowSkeleton(int isShown, int skeleton)
{
    int partIndex;
    int part;
    int boneIndex;
    int bone;

    if (skeleton) {
        bone = *(int *)((char *)skeleton + 20);
        for (boneIndex = 0; boneIndex < *(int *)((char *)skeleton + 16); boneIndex++) {
            if (*(int *)((char *)bone + 16) > 0 && *(int *)((char *)bone + 24)) {
                part = *(int *)((char *)bone + 24);
                for (partIndex = 0; partIndex < *(int *)((char *)bone + 16); partIndex++) {
                    if (*(int *)((char *)part + 4) && *(int *)((char *)*(int *)((char *)part + 4) + 4)) {
                        *(int *)*(int *)((char *)*(int *)((char *)part + 4) + 4) = isShown;
                    }
                    *(&part) += 8;
                }
            }
            *(&bone) += 28;
        }
    }
}

/* WHAT IT DOES: Gives the world matrix and the polygon set of the model on a bone.
 * HOW: Takes the first part of the bone.
 * Entry: number of the bone, the skeleton, where to put the two pointers.
 * Exit: returns 1 if the bone has a model, else 0 with nothing stored. A bone number below 0 is
 *        not tested for. */
/* @implements 0x006925BB ff7 GetBoneModel */
int GetBoneModel(int boneIndex, AskedSkeleton *skeleton, BoneModelResult *result)
{
    AskedBonePart *onePart;
    AskedBone *askedBone;
    int isFound;

    isFound = 0;
    if (skeleton && boneIndex < skeleton->boneCount) {
        askedBone = (AskedBone *)(skeleton->bones + boneIndex * 28);
        if (askedBone->partCount > 0) {
            onePart = askedBone->parts;
            if (onePart && onePart->model) {
                result->worldMatrix = (int)GetMatrixOfKind(0, onePart->model->polygonSet->matrixSet);
                result->polygonData = onePart->model->polygonSet->polygonData;
                isFound = 1;
            }
        }
    }
    return isFound;
}

/* WHAT IT DOES: Frees the TIM images of a model's resource.
 * HOW: Frees each image and the table and clears the pointer.
 * Entry: the resource or 0.
 * Exit: nothing. */
/* @implements 0x00692647 ff7 FreeResourceImages */
void FreeResourceImages(ModelResource *resource)
{
    int i;

    if (resource) {
        if (resource->timImages) {
            for (i = 0; i < resource->textureCount; i++) {
                FreeTimImage((TimImage *)resource->timImages[i]);
            }
            FreeMemory((int)resource->timImages, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x9cf);
        }
        resource->timImages = 0;
    }
}

/* WHAT IT DOES: Frees the resource of a model.
 * HOW: Frees the polygon sets with their textures, the images, the file names and the record.
 * Entry: the resource or 0.
 * Exit: nothing. */
/* @implements 0x006926B5 ff7 FreeModelResource */
void FreeModelResource(ModelResource *resource)
{
    int setIndex;
    int i;

    if (resource) {
        if (resource->polygonSets) {
            for (setIndex = 0; setIndex < resource->polygonSetCount; setIndex++) {
                ReleasePolygonTextures((PolygonData *)resource->polygonSets[setIndex]);
                FreePolygonData((PolygonData *)resource->polygonSets[setIndex]);
            }
            FreeMemory((int)resource->polygonSets, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x9e5);
        }
        if (resource->textureImages) {
            for (i = 0; i < resource->textureCount; i++) {
                ReleaseTextureImage(resource->textureImages[i]);
            }
            FreeMemory((int)resource->textureImages, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x9ef);
        }
        FreeResourceImages(resource);
        if (resource->timFiles) {
            for (i = 0; i < resource->textureCount; i++) {
                FreeMemory(resource->timFiles[i], "C:\\lib\\src\\polygon\\plytopd.cpp", 0x9f8);
            }
            FreeMemory((int)resource->timFiles, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x9fb);
        }
        FreeMemory(resource->groupFile, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x9fe);
        FreeMemory((int)resource->matFile, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x9ff);
        FreeMemory((int)resource->plyFile, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xa00);
        FreeMemory((int)resource, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xa02);
    }
}

/* WHAT IT DOES: Reads a resource file, which names the parts of one model.
 * HOW: Reads the lines. After the first, three lines each give one file name behind an equals
 *      sign, for the shape, the materials and the groups, and the next gives the count of
 *      textures. One line for each texture follows, with its number in brackets. An empty line
 *      or a number out of range there is reported and spoils the file; only the record itself
 *      is freed then, not the texts it holds.
 * Entry: the file settings, name of the file.
 * Exit: returns the record, or 0 if the file could not be read. */
/* @implements 0x00692856 ff7 ReadModelResource */
ModelResource *ReadModelResource(GraphicsLoadOptions *settings, int fileName)
{
    s8 *myTextureName;
    int textureNumber;
    int lineIndex;
    TokenFile *curFileLines;
    int letterPlace;
    int i;
    s8 *text;
    int thisFailed;
    ModelResource *resource;
    int theMessage[50];

    thisFailed = 1;
    resource = (ModelResource *)AllocateClearedMemory(1, 36, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xa0d);
    if (resource) {
        thisFailed = 0;
        lineIndex = 0;
        curFileLines = LoadTokenFileWithSettings((int)BlankTextComments, settings, (void *)fileName);
        if (curFileLines) {
            lineIndex++;
            text = GetTokenText(lineIndex, curFileLines);
            if (*text) {
                letterPlace = FindLetterInText(61, text);
                if (letterPlace >= 0) {
                    resource->plyFile = DuplicateString((s8 *)((int)text + letterPlace + 1));
                }
            }
            lineIndex++;
            text = GetTokenText(lineIndex, curFileLines);
            if (*text) {
                letterPlace = FindLetterInText(61, text);
                if (letterPlace >= 0) {
                    resource->matFile = DuplicateString((s8 *)((int)text + letterPlace + 1));
                }
            }
            lineIndex++;
            text = GetTokenText(lineIndex, curFileLines);
            if (*text) {
                letterPlace = FindLetterInText(61, text);
                if (letterPlace >= 0) {
                    resource->groupFile = (int)DuplicateString((s8 *)((int)text + letterPlace + 1));
                }
            }
            lineIndex++;
            text = GetTokenText(lineIndex, curFileLines);
            if (*text) {
                letterPlace = FindLetterInText(61, text);
                if (letterPlace >= 0) {
                    resource->textureCount = atoi((int)text + letterPlace + 1);
                }
            }
            lineIndex++;
            if (resource->textureCount > 0) {
                resource->timFiles = (int *)AllocateClearedMemory(resource->textureCount, 4, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xa53);
                resource->timImages = (int *)AllocateClearedMemory(resource->textureCount, 4, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xa54);
                resource->textureImages = (int *)AllocateClearedMemory(resource->textureCount, 4, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xa55);
                if (resource->timFiles && (resource->timImages && resource->textureImages)) {
                    for (i = 0; i < resource->textureCount; i++) {
                        text = GetTokenText(lineIndex, curFileLines);
                        if (*text) {
                            letterPlace = FindLetterInText(61, text);
                            if (letterPlace >= 0) {
                                myTextureName = (s8 *)((int)text + letterPlace + 1);
                                letterPlace = FindLetterInText(93, text);
                                if (letterPlace >= 0) {
                                    text[letterPlace] = 0;
                                }
                                textureNumber = 0;
                                letterPlace = FindLetterInText(91, text);
                                if (letterPlace >= 0) {
                                    textureNumber = atoi((int)text + letterPlace + 1);
                                }
                                if (textureNumber >= 0 && textureNumber < resource->textureCount) {
                                    resource->timFiles[textureNumber] = (int)DuplicateString(myTextureName);
                                } else {
                                    sprintf((int)theMessage, (int)"ERROR: ILLEGAL TEXTURE NUMBER %d IN FILE %s \n", textureNumber, fileName);
                                    LogText((char *)theMessage);
                                    thisFailed = 1;
                                    break;
                                }
                            }
                        } else {
                            sprintf((int)theMessage, (int)"ERROR: MISSING TIM FILE NAME IN FILE %s \n", fileName);
                            LogText((char *)theMessage);
                            thisFailed = 1;
                            break;
                        }
                        lineIndex++;
                    }
                }
            }
            resource->polygonSetCount = 1;
            resource->polygonSets = (int *)AllocateClearedMemory(resource->polygonSetCount, 4, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xa95);
            FreeTokenFile(curFileLines);
        } else {
            thisFailed = 1;
        }
    }
    if (thisFailed) {
        FreeMemory((int)resource, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xaa1);
        resource = 0;
    }
    return resource;
}

/* WHAT IT DOES: Frees the TIM image and the texture image that loading a texture gave.
 * HOW: Frees both and clears the record.
 * Entry: the record or 0.
 * Exit: nothing. */
/* @implements 0x00692DCD ff7 FreeModelTexture */
void FreeModelTexture(TextureLoadResult *loaded)
{
    if (loaded) {
        FreeTimImage(loaded->timImage);
        ReleaseTextureImage(loaded->textureImage);
        ClearMemory(12, (int)loaded);
    }
}

/* WHAT IT DOES: Loads the texture file of a model.
 * HOW: The name gets the texture ending unless the options say that it has one. If the options
 *      ask for it, the texture is made from a TIM file and saved under that name first. Then
 *      the texture file is loaded. A failure is reported.
 * Entry: address of the result, the options, name of the file.
 * Exit: returns the address of the result: an error flag, the TIM image or 0, and the texture. */
/* @implements 0x00692E04 ff7 LoadModelTexture */
int LoadModelTexture(int result, GraphicsLoadOptions *options, MemoryBlock *fileName)
{
    int message[50];
    TimImage *ownTim;
    int failedKept;
    int resultFailed;
    TimImage *resultTimHeld;
    TextureImage *loadedImage;
    TextureImage *textureImage;
    int ownBaseName[50];
    int nameWithEnding[50];
    MemoryBlock *texturePathUsed;

    if (options->flags & 0x200) {
        texturePathUsed = fileName;
    } else {
        texturePathUsed = (MemoryBlock *)nameWithEnding;
        RemoveFileExtension(fileName, (s8 *)ownBaseName);
        sprintf((int)nameWithEnding, (int)texturePathForm, (int)ownBaseName, (int)"TEX");
    }
    ClearMemory(12, (int)&resultFailed);
    failedKept = 0;
    if (options->convertsSource) {
        textureImage = 0;
        ownTim = LoadTimImage(fileName);
        if (ownTim) {
            ownTim->movesClearColour = 1;
            if (options->flags & 0x10) {
                ownTim->movesClearColour = 0;
            }
            ownTim->makeFlags = options->textureMakeFlags;
            *(Colour *)&ownTim->darkLimits = *(Colour *)&options->colour;
            textureImage = MakeWholeTimTexture((TimPicture *)ownTim, (int)fileName);
            if (options->flags & 0x20) {
                textureImage->keepsBlack = 1;
            }
            if (!SaveTextureImage(texturePathUsed, textureImage)) {
                failedKept = 1;
            }
            ReleaseTextureImage((int)textureImage);
            textureImage = 0;
            textureImage = LoadTextureImage((GraphicsLoadOptions *)((int)options + 64), (int)texturePathUsed);
            resultTimHeld = ownTim;
            loadedImage = textureImage;
        } else {
            failedKept = 1;
        }
        resultFailed = failedKept;
    } else {
        resultTimHeld = 0;
        loadedImage = LoadTextureImage((GraphicsLoadOptions *)((int)options + 64), (int)texturePathUsed);
        if (loadedImage) {
            resultFailed = 0;
        } else {
            resultFailed = 1;
        }
    }
    if (resultFailed) {
        sprintf((int)message, (int)"ERROR: COULD NOT LOAD TEXTURE DATA FILE %s\n", (int)fileName);
        LogText((char *)message);
    }
    *(Block12 *)result = *(Block12 *)&resultFailed;
    return result;
}

/* WHAT IT DOES: Loads the textures and the polygon set that a model's resource names.
 * HOW: Loads each texture in turn. Then the polygon set is made from the text files or read
 *      from the polygon file, which has the name of the shape file with the ending P. The TIM
 *      images are freed and the vertices scaled.
 * Entry: the options, the scale, the resource.
 * Exit: returns 1 if all was loaded, else 0. */
/* @implements 0x00693045 ff7 LoadResourceParts */
int LoadResourceParts(GraphicsLoadOptions *options, int scale, ModelResource *resource)
{
    int theResultSpace[3];
    int myLoadedFailed;
    TimImage *copiedTim;
    void *copiedImage;
    int passedSwitchHere;
    void *polygonDataHere;
    int curTextureFailed;
    TimImage *theTim;
    void *image;
    int hasFailed;
    int i;
    int thisBaseName[50];
    int nameSpace[50];
    void *polygonPath;

    hasFailed = 1;
    if (resource) {
        hasFailed = 0;
        polygonPath = nameSpace;
        if (!hasFailed) {
            for (i = 0; i < resource->textureCount; i++) {
                *(Block12 *)&myLoadedFailed = *(Block12 *)LoadModelTexture((int)theResultSpace, options, (MemoryBlock *)resource->timFiles[i]);
                curTextureFailed = myLoadedFailed;
                theTim = copiedTim;
                image = copiedImage;
                if (curTextureFailed) {
                    hasFailed = 1;
                    break;
                }
                resource->timImages[i] = (int)theTim;
                resource->textureImages[i] = (int)image;
            }
        }
        if (!hasFailed) {
            RemoveFileExtension(resource->plyFile, (s8 *)thisBaseName);
            sprintf((int)nameSpace, (int)polygonPathForm, (int)thisBaseName, (int)polygonFileEnding);
            passedSwitchHere = 0;
            if (options->flags & 0x20000) {
                passedSwitchHere = 1;
            }
            if (options->convertsSource) {
                polygonDataHere = ConvertPlyModel(passedSwitchHere, 0x3f800000, resource, 1, resource->matFile, resource->plyFile, polygonPath);
            } else {
                polygonDataHere = LoadPolygonFile((GraphicsLoadOptions *)((int)options + 64), 0, polygonPath);
            }
            FreeResourceImages(resource);
            ((int (*)(int, int))ScalePolygonVertices)(scale, (int)polygonDataHere);
            if (polygonDataHere) {
                *resource->polygonSets = (int)polygonDataHere;
            } else {
                hasFailed = 1;
            }
        }
    }
    return !hasFailed;
}

/* WHAT IT DOES: Draws a texture image straight on a surface with 16 bits a pixel.
 * HOW: Looks up the colour of each pixel in the palette and packs it for the screen; pixels
 *      with alpha 0 are left out. Only images with one byte a pixel are drawn, and nothing is
 *      cut off at the edges.
 * Entry: column and row on the surface, the image, the surface.
 * Exit: nothing. */
/* @implements 0x00693261 ff7 DrawImageOnSurface */
void DrawImageOnSurface(int x, int y, TextureImage *image, ImageTargetSurface *surface)
{
    int thisUnpacked;
    u8 *oneImagePixel;
    int packed;
    int rowLength;
    int rowIndex;
    int colourNumber;
    int column;
    s16 *targetHere;
    s16 *curTargetRow;
    int colourAndGraphics[2];

    if (image && (image->imagePixelBytes == 1 && surface)) {
        colourAndGraphics[1] = (int)GetGraphicsState();
        rowLength = surface->rowBytes / 2;
        oneImagePixel = image->pixels;
        curTargetRow = surface->pixels;
        *(int *)&curTargetRow += (y * rowLength + x) * 2;
        for (rowIndex = 0; rowIndex < image->imageHeight; rowIndex++) {
            targetHere = curTargetRow;
            for (column = 0; column < image->imageWidth; column++) {
                colourNumber = *oneImagePixel;
                oneImagePixel++;
                thisUnpacked = UnpackColour(colourNumber, (TextureImage *)((int)image + 60));
                colourAndGraphics[0] = thisUnpacked;
                if (*(int *)((char *)colourAndGraphics + 3) & 0xff) {
                    packed = PackScreenColour(colourAndGraphics[0], (GraphicsState *)colourAndGraphics[1]);
                    *targetHere = packed;
                }
                targetHere++;
            }
            *(int *)&curTargetRow += rowLength * 2;
        }
    }
}

/* WHAT IT DOES: Sets the blend mode of a drawing state, with its alpha and its two factors.
 * HOW: Mode 6 keeps the mode the state has. Modes 0 to 3 switch blending on, all others switch
 *      it off. The alpha is 128 for mode 0 and 1, 255 for 2 and 64 for 3. If asked, the values
 *      are then replaced by those of the driver; a mode it does not have is reported.
 * Entry: 1 to ask the driver, the blend mode, the state or 0.
 * Exit: nothing. */
/* @implements 0x00693383 ff7 SetStateBlendMode */
void SetStateBlendMode(int asksDriver, int blendMode, RenderStateForm *renderState)
{
    BlendModeSetting *driverSetting;

    if (renderState) {
        if (blendMode != 6) {
            renderState->blendMode = blendMode;
        } else {
            blendMode = renderState->blendMode;
        }
        *(int *)((char *)renderState + 12) |= 0x400;
        *(int *)((char *)renderState + 8) |= 0x400;
        switch (blendMode) {
        case 0:
            renderState->blendAlpha = 128;
            renderState->sourceBlend = 5;
            renderState->targetBlend = 5;
            renderState->targetBlend = 6;
            break;
        case 1:
            renderState->blendAlpha = 128;
            renderState->sourceBlend = 5;
            renderState->targetBlend = 2;
            break;
        case 2:
            renderState->blendAlpha = 255;
            renderState->sourceBlend = 4;
            renderState->targetBlend = 2;
            break;
        case 3:
            renderState->blendAlpha = 64;
            renderState->sourceBlend = 5;
            renderState->targetBlend = 2;
            break;
        default:
            *(int *)((char *)renderState + 12) &= ~0x400;
            *(int *)((char *)renderState + 8) &= ~0x400;
            renderState->blendAlpha = 255;
            renderState->sourceBlend = 2;
            renderState->targetBlend = 1;
        }
        if (asksDriver && blendMode != 4) {
            driverSetting = GetDriverBlendMode((void *)blendMode, GetGraphicsState());
            if (driverSetting) {
                CopyBlendModeToState(driverSetting, renderState);
            } else {
                LogText("BLEND MODE NOT FOUND \n");
            }
        }
    }
}

/* WHAT IT DOES: Makes the drawing state that goes with a material.
 * HOW: Sets the blend mode from the material's flags, the shading by the kind of material, and
 *      for one with texture its number and three more values. Each empty if (0) is a test the
 *      compiler left out: no code of it is left, only a gap in the order the registers are
 *      used.
 * Entry: the material.
 * Exit: returns the state, or 0 if there is none. */
/* @implements 0x00693508 ff7 MakeMaterialRenderState */
RenderStateForm *MakeMaterialRenderState(int *material)
{
    int blendMode;
    int changeBits;
    RenderStateForm *theRenderState;

    theRenderState = 0;
    if (material) {
        theRenderState = NewRenderState();
        if (theRenderState) {
            changeBits = 0x20002;
            *(int *)((char *)theRenderState + 12) = changeBits;
            theRenderState->flags = 0.0f;
            blendMode = 4;
            if (material[2] & 4) {
                blendMode = (material[2] & 0x38) >> 3;
            }
            SetStateBlendMode(0, blendMode, theRenderState);
            switch ((u32)*material) {
            case 0:
                *(int *)((char *)theRenderState + 8) |= 0x20000;
                theRenderState->shadeMode = 1;
                break;
            case 1:
                *(int *)((char *)theRenderState + 8) |= 0x20000;
                theRenderState->shadeMode = 2;
                break;
            case 2:
                *(int *)((char *)theRenderState + 8) |= 0x20000;
                theRenderState->shadeMode = 1;
                break;
            case 3:
                *(int *)((char *)theRenderState + 8) |= 0x20000;
                theRenderState->shadeMode = 1;
                break;
            case 4:
                *(int *)((char *)theRenderState + 8) |= 0x20000;
                theRenderState->shadeMode = 2;
            }
            switch (*material) {
            case 0:
                break;
            case 2:
            case 3:
            case 4:
                *(int *)((char *)theRenderState + 8) |= 2;
                *(int *)((char *)theRenderState + 16) = material[10];
                theRenderState->texture = 0.0f;
                *(int *)((char *)theRenderState + 24) = material[19];
                *(int *)((char *)theRenderState + 28) = material[20];
                theRenderState->lastMaterialValue = (void *)material[21];
                if (0) {
                    /* left out by the compiler */
                }
                if (0) {
                    /* left out by the compiler */
                }
                *(int *)((char *)theRenderState + 8) |= 4;
                *(int *)((char *)theRenderState + 8) |= 8;
            }
            *(float *)&theRenderState->formValue11 = 0.0f;
            theRenderState->formValue12 = 0;
            if (0) {
                /* left out by the compiler */
            }
            if (0) {
                /* left out by the compiler */
            }
            *(int *)((char *)theRenderState + 8) |= 0x200;
            *(int *)((char *)theRenderState + 8) |= 0x8000;
            *(int *)((char *)theRenderState + 8) |= 0x10000;
            if (material[2] & 2) {
                *(int *)((char *)theRenderState + 8) |= 0x4000;
            }
            *(int *)((char *)theRenderState + 40) = -1;
        }
    }
    return theRenderState;
}

/* WHAT IT DOES: Says whether two numbers are the same.
 * HOW: Compares them. No place in the program calls it.
 * Entry: the two numbers.
 * Exit: returns 1 or 0. */
/* @implements 0x00693738 ff7 AreNumbersEqual */
int AreNumbersEqual(int first, int second)
{
    return first == second;
}

/* WHAT IT DOES: Sorts the faces of a model by material and texture and adds a group for each
 *      kind.
 * HOW: Puts the numbers of the faces in 25 lists by kind of material and blend mode. A list
 *      whose material has a texture is split again by the number of the texture. For each part
 *      a group is added with its counts and starts, then the drawing state of its first
 *      material and the triangles; a square gives two, lines and sprites none. The start
 *      numbers come from the lengths of the lists so far.
 * Entry: one value that is not used, the positions, the normals, number of faces, the faces,
 *        number of materials, which is not used, the materials, the model with its lists.
 * Exit: the lists of the model hold vertices, triangles, states and groups. */
/* @implements 0x0069374A ff7 BuildPolygonGroups */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void BuildPolygonGroups(int unusedSwitch, MemoryBlock *positions, MemoryBlock *normals, int faceCount, int faceTable, int materialCount, int *materialTable, PolygonData *polygonData)
{
    TriangleFace *theFace;
    int faceAt;
    int triangleIndexNow;
    CountedFace *countedFace;
    RenderStateForm *myGroup;
    int triangles;
    int countAt;
    int oneGroupSpace[14];
    int myGroupFaces;
    int thisRenderState;
    int textureCount;
    int i;
    int *countPerTexturePointer;
    int *groupNumbers;
    int *oneNumberTables;
    int *curListedFaces;
    int theFaceTotal;
    int faceValue;
    int theKind;
    int *materialHere;
    int neverUsed;
    int faceNumberNow;
    int ownLists[25];
    int spareBlock;
    int blendMode;
    int listNow;
    TextureImage *curSpareList;

    neverUsed = 0;
    curSpareList = (TextureImage *)MakeLinkedList(0);
    spareBlock = 0;
    for (theKind = 0; theKind < 5; theKind++) {
        for (blendMode = 0; blendMode < 5; blendMode++) {
            listNow = (int)MakeLinkedList(0);
            *(int *)((char *)ownLists + theKind * 20 + blendMode * 4) = listNow;
        }
    }
    materialHere = materialTable;
    for (faceNumberNow = 0; faceNumberNow < faceCount; faceNumberNow++) {
        faceValue = faceNumberNow;
        theKind = *materialHere;
        blendMode = materialHere[1];
        listNow = *(int *)((char *)ownLists + theKind * 20 + blendMode * 4);
        AddListItemLast(faceValue, listNow);
        materialHere += 22;
    }
    for (theKind = 0; theKind < 5; theKind++) {
        for (blendMode = 0; blendMode < 5; blendMode++) {
            listNow = *(int *)((char *)ownLists + theKind * 20 + blendMode * 4);
            if (listNow) {
                theFaceTotal = CountListItems(listNow);
                if (theFaceTotal > 0) {
                    curListedFaces = (int *)MakeArrayFromList(0, 4, (void *)listNow);
                    if (curListedFaces) {
                        i = 0;
                        faceNumberNow = curListedFaces[i];
                        materialHere = (int *)((int)materialTable + faceNumberNow * 88);
                        if (materialHere[9]) {
                            textureCount = 0;
                            for (i = 0; i < theFaceTotal; i++) {
                                materialHere = (int *)((int)materialTable + curListedFaces[i] * 88);
                                if (materialHere[10] > textureCount) {
                                    textureCount = materialHere[10];
                                }
                            }
                            textureCount++;
                            countPerTexturePointer = (int *)AllocateClearedMemory(textureCount, 4, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xd3b);
                            oneNumberTables = (int *)AllocateClearedMemory(textureCount, 4, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xd3c);
                            if (countPerTexturePointer && oneNumberTables) {
                                for (i = 0; i < theFaceTotal; i++) {
                                    faceNumberNow = curListedFaces[i];
                                    materialHere = (int *)((int)materialTable + faceNumberNow * 88);
                                    countPerTexturePointer[materialHere[10]]++;
                                }
                                for (i = 0; i < textureCount; i++) {
                                    oneNumberTables[i] = (int)AllocateClearedMemory(countPerTexturePointer[i], 4, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xd4c);
                                    countPerTexturePointer[i] = 0;
                                }
                                for (i = 0; i < theFaceTotal; i++) {
                                    faceNumberNow = curListedFaces[i];
                                    materialHere = (int *)((int)materialTable + faceNumberNow * 88);
                                    *(int *)((char *)oneNumberTables[materialHere[10]] + countPerTexturePointer[materialHere[10]] * 4) = faceNumberNow;
                                    countPerTexturePointer[materialHere[10]]++;
                                }
                            }
                            FreeMemory((int)curListedFaces, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xd5c);
                        } else {
                            textureCount = 1;
                            countPerTexturePointer = (int *)AllocateClearedMemory(textureCount, 4, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xd62);
                            oneNumberTables = (int *)AllocateClearedMemory(textureCount, 4, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xd63);
                            if (countPerTexturePointer && oneNumberTables) {
                                *countPerTexturePointer = theFaceTotal;
                                *oneNumberTables = (int)curListedFaces;
                            }
                        }
                        if (countPerTexturePointer && oneNumberTables) {
                            for (i = 0; i < textureCount; i++) {
                                myGroupFaces = countPerTexturePointer[i];
                                groupNumbers = (int *)oneNumberTables[i];
                                if (myGroupFaces > 0 && groupNumbers) {
                                    faceNumberNow = *groupNumbers;
                                    materialHere = (int *)((int)materialTable + faceNumberNow * 88);
                                    triangles = 0;
                                    for (countAt = 0; countAt < myGroupFaces; countAt++) {
                                        faceNumberNow = groupNumbers[countAt];
                                        countedFace = (CountedFace *)(faceTable + faceNumberNow * 56);
                                        if (countedFace->isPolygon) {
                                            if (countedFace->isQuad) {
                                                triangles += 2;
                                            } else {
                                                triangles++;
                                            }
                                        }
                                    }
                                    myGroup = (RenderStateForm *)oneGroupSpace;
                                    memset(myGroup, 0, 56);
                                    if (polygonData->lists) {
                                        myGroup->formValue0 = theKind;
                                        myGroup->formValue1 = *(int *)((char *)polygonData->lists->windowY + 8);
                                        *(int *)&myGroup->flags = triangles;
                                        myGroup->changedMask = *(int *)((char *)polygonData->lists->endRequested + 8);
                                        myGroup->formValue4 = *(int *)&myGroup->flags * 3;
                                        myGroup->formValue11 = *(int *)((char *)polygonData->lists->desktopBits + 8);
                                        myGroup->formValue12 = materialHere[9];
                                        myGroup->sourceBlend = materialHere[10];
                                        AddPolygonGroup((int)myGroup, polygonData);
                                    }
                                    thisRenderState = (int)MakeMaterialRenderState(materialHere);
                                    if (thisRenderState) {
                                        AddPolygonRenderState(thisRenderState, polygonData);
                                        triangleIndexNow = 0;
                                        for (faceAt = 0; faceAt < myGroupFaces; faceAt++) {
                                            faceNumberNow = groupNumbers[faceAt];
                                            materialHere = (int *)((int)materialTable + faceNumberNow * 88);
                                            theFace = (TriangleFace *)(faceTable + faceNumberNow * 56);
                                            if (theFace->isPolygon) {
                                                AddFaceTriangle(triangleIndexNow, 0, positions, (int)normals, materialHere, theFace, polygonData);
                                                triangleIndexNow++;
                                                if (theFace->isQuad) {
                                                    AddFaceTriangle(triangleIndexNow, 1, positions, (int)normals, materialHere, theFace, polygonData);
                                                    triangleIndexNow++;
                                                }
                                            }
                                        }
                                        FreeRenderState(thisRenderState);
                                    }
                                }
                            }
                        }
                        if (oneNumberTables) {
                            for (i = 0; i < textureCount; i++) {
                                FreeMemory(oneNumberTables[i], "C:\\lib\\src\\polygon\\plytopd.cpp", 0xde1);
                            }
                        }
                        FreeMemory((int)countPerTexturePointer, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xde5);
                        FreeMemory((int)oneNumberTables, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xde6);
                    }
                }
            }
        }
    }
    for (theKind = 0; theKind < 5; theKind++) {
        for (blendMode = 0; blendMode < 5; blendMode++) {
            listNow = *(int *)((char *)ownLists + theKind * 20 + blendMode * 4);
            FreeLinkedList((TextureImage *)listNow);
        }
    }
    FreeLinkedList(curSpareList);
    FreeMemory(spareBlock, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xdf8);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Sets a model's position and angles to 0, its scale to 1 and its matrix to
 *      unity.
 * HOW: Clears the record of 116 bytes first.
 * Entry: the placement.
 * Exit: nothing. */
/* @implements 0x00694048 ff7 InitModelPlacement */
void InitModelPlacement(ModelPlacement *placement)
{
    ClearMemory(116, (int)placement);
    placement->flags = 0;
    placement->x = 0;
    placement->y = 0;
    placement->z = 0;
    placement->angleX = 0;
    placement->angleY = 0;
    placement->angleZ = 0;
    placement->scaleX = 0x3f800000;
    placement->scaleY = 0x3f800000;
    placement->scaleZ = 0x3f800000;
    placement->scale = 0x3f800000;
    MakeIdentityMatrix((Matrix4 *)((int)placement + 44));
}

/* WHAT IT DOES: Frees an animated model with its animation and skeleton.
 * HOW: Frees both if they are there, then the record.
 * Entry: the model or 0.
 * Exit: nothing. */
/* @implements 0x006940D7 ff7 FreeAnimatedModel */
void FreeAnimatedModel(AnimatedModel *model)
{
    if (model) {
        if (model->animation) {
            FreeAnimation(model->animation);
        }
        if (model->skeleton) {
            FreeSkeleton((Skeleton *)model->skeleton);
        }
        FreeMemory((int)model, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xe21);
    }
}

/* WHAT IT DOES: Makes the record that plays animations on a skeleton at a frame rate.
 * HOW: Sets one step a frame, endless repeats and scale 1, works out the time of a frame from
 *      the speed of the clock, and sets the time of the first frame. A rate of 0 or less
 *      becomes 1.
 * Entry: frames a second, the list entry with the model's animations or 0, the skeleton, the
 *        graphics record.
 * Exit: returns the model, or 0. */
/* @implements 0x0069412E ff7 CreateAnimatedModel */
AnimatedModel *CreateAnimatedModel(int frameRate, ModelAnimationList *animationList, int modelSkeleton, GraphicsState *graphics)
{
    AnimatedModel *model;

    model = (AnimatedModel *)AllocateClearedMemory(1, 228, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xe29);
    if (model) {
        model->isPlaying = 1;
        model->firstFrame = 0;
        model->frameCount = 0;
        model->frameStep = 1;
        model->catchesUpFrames = 1;
        model->repeatsAlways = 1;
        model->repeatsLeft = 1;
        model->repeatCount = 1;
        if (frameRate <= 0) {
            frameRate = 1;
        }
        model->frameRate = frameRate;
        model->animationScale = 0x3f800000;
        model->animation = 0;
        InitModelPlacement((ModelPlacement *)((int)model + 56));
        model->animationList = animationList;
        model->skeleton = modelSkeleton;
        model->graphics = graphics;
        ((int (*)(double, int))DoubleToClockTime)(graphics->clockFrequency / (float)model->frameRate, (int)model + 188);
        ReadClockCounter((int)model + 196);
        AddClockTime((int)model + 188, (int)model + 196);
        InitFileSettings(0, (int *)((int)model + 212));
    }
    return model;
}

/* WHAT IT DOES: Starts the animation of a model again from its first frame.
 * HOW: Sets the first frame as the next and fills the count of repeats again.
 * Entry: the model or 0.
 * Exit: nothing. */
/* @implements 0x00694270 ff7 RestartModelAnimation */
void RestartModelAnimation(AnimatedModel *model)
{
    if (model) {
        model->nextFrame = model->firstFrame;
        model->repeatsLeft = model->repeatCount;
    }
}

/* WHAT IT DOES: Moves a running animation on to the frame that is due and draws it.
 * HOW: Compares the clock with the time of the next frame. A frame that is due is counted. With
 *      catching up on, all frames that are due are counted, but if the clock is too far ahead
 *      the time is set to now. At the end the animation holds its last frame, starts again,
 *      counts a repeat down or calls its own routine; if none of these is set its model is
 *      switched off. When the clock is read here because no time is given, setting the time to
 *      now reads from address 0.
 * Entry: the time now or 0 to read the clock, the animated model.
 * Exit: the frame number is changed and the frame is drawn, unless the animation has ended. */
/* @implements 0x00694293 ff7 PlayAnimatedModel */
void PlayAnimatedModel(ClockTime *givenTime, AnimatedModel *model)
{
    int timeLate[2];
    int theCatchesUp;
    int readClock[2];
    ClockTime *timeNow;
    int drawsFrame;

    drawsFrame = 0;
    if (model && model->isPlaying) {
        if (givenTime) {
            timeNow = givenTime;
        } else {
            timeNow = (ClockTime *)readClock;
            ReadClockCounter((int)timeNow);
        }
        if (CompareClockTimes(timeNow, (ClockTimeSecond *)((int)model + 196)) >= 0) {
            AddClockTime((int)model + 188, (int)model + 196);
            if (model->catchesUpFrames) {
                theCatchesUp = 1;
                if (!model->isPaused) {
                    model->nextFrame += model->frameStep;
                }
                SubtractClockTime((int)timeNow, (int)model + 196, (int)timeLate);
                if ((float)(u32)timeLate[0] > GetGraphicsState()->clockFrequency) {
                    theCatchesUp = 0;
                    *(Block8 *)((char *)model + 196) = *(Block8 *)givenTime;
                    AddClockTime((int)model + 188, (int)model + 196);
                }
                if (theCatchesUp) {
                    while (CompareClockTimes(timeNow, (ClockTimeSecond *)((int)model + 196)) >= 0) {
                        AddClockTime((int)model + 188, (int)model + 196);
                        if (!model->isPaused) {
                            model->nextFrame += model->frameStep;
                        } else {
                            break;
                        }
                    }
                }
            } else {
                if (CompareClockTimes(timeNow, (ClockTimeSecond *)((int)model + 196)) >= 0) {
                    *(Block8 *)((char *)model + 196) = *(Block8 *)givenTime;
                    AddClockTime((int)model + 188, (int)model + 196);
                }
                if (!model->isPaused) {
                    model->nextFrame += model->frameStep;
                }
            }
            if (model->nextFrame >= model->frameCount) {
                if (model->holdsLastFrame) {
                    model->nextFrame = model->frameCount - 1;
                    drawsFrame = 1;
                } else {
                    model->nextFrame = model->firstFrame;
                    if (model->repeatsAlways) {
                        drawsFrame = 1;
                    } else if (model->repeatsLeft > 0) {
                        model->repeatsLeft--;
                        drawsFrame = 1;
                    } else if (model->endRoutine) {
                        drawsFrame = ((int (*)(int))model->endRoutine)((int)model);
                    } else {
                        ShowSkeleton(0, model->skeleton);
                    }
                }
            } else {
                drawsFrame = 1;
            }
        } else {
            drawsFrame = 1;
        }
        if (drawsFrame) {
            DrawSkeletonFrame(model->nextFrame, (SkeletonAnimation *)model->animation, (ModelStance *)((int)model + 56), (Skeleton *)model->skeleton, model->graphics);
        }
    }
}

/* WHAT IT DOES: Gives an animated model an animation that is already loaded.
 * HOW: Sets the first frame, the number of frames and endless repeats. The next frame is not
 *      changed, and the old animation is not freed.
 * Entry: one value that is not used, the animation, the model.
 * Exit: nothing. */
/* @implements 0x0069456D ff7 SetModelAnimation */
void SetModelAnimation(int unusedValue, SkeletonAnimation *newAnimation, AnimatedModel *model)
{
    if (newAnimation && model) {
        model->animation = (int)newAnimation;
        model->firstFrame = 0;
        model->frameCount = newAnimation->frameCount;
        model->repeatsAlways = 1;
        model->repeatsLeft = 1;
        model->repeatCount = 1;
    }
}

/* WHAT IT DOES: Loads an animation of a model's list, by number or by a step from the present
 *      one.
 * HOW: A step wraps round at both ends of the list; a number out of range becomes 0. The old
 *      animation is freed. The text file is turned into a binary file in the animation folder
 *      first, then that is loaded, scaled and started, and its matrices are worked out ahead if
 *      asked.
 * Entry: the number, the step or 0 to use the number, 1 to work out the matrices ahead, the
 *        model.
 * Exit: nothing. */
/* @implements 0x006945BB ff7 SelectModelAnimation */
void SelectModelAnimation(int animationNumber, int step, int storesMatrices, AnimatedModel *model)
{
    int oldFolder[50];
    int folderChanged;
    int savedPath[50];
    SkeletonAnimation *newAnimation;
    int baseNameHere[50];
    int curTextPath;
    ModelAnimationList *animationList;

    if (model) {
        animationList = model->animationList;
        if (animationList) {
            if (step) {
                model->animationNumber += step;
                if (model->animationNumber < 0) {
                    model->animationNumber += animationList->animationCount;
                }
                if (model->animationNumber >= animationList->animationCount) {
                    model->animationNumber -= animationList->animationCount;
                }
            } else {
                model->animationNumber = animationNumber;
                if (model->animationNumber < 0) {
                    model->animationNumber = 0;
                }
                if (model->animationNumber >= animationList->animationCount) {
                    model->animationNumber = 0;
                }
            }
            if (model->animationList->animationNames) {
                curTextPath = animationList->animationNames[model->animationNumber];
                if (curTextPath) {
                    if (model->animation) {
                        FreeAnimation(model->animation);
                        model->animation = 0;
                    }
                    folderChanged = 0;
                    if (animationList->animationFolder) {
                        folderChanged = ChangeDiskDirectory(animationList->animationFolder, (u8 *)oldFolder);
                    }
                    RemoveFileExtension((void *)curTextPath, (s8 *)baseNameHere);
                    sprintf((int)savedPath, (int)animationPathForm, (int)baseNameHere, (int)animationFileEnding);
                    if (ConvertAnimationText((PathBuffer *)curTextPath, savedPath)) {
                        newAnimation = LoadAnimation((GraphicsLoadOptions *)((int)model + 212), savedPath);
                        if (newAnimation) {
                            model->animation = (int)newAnimation;
                            model->frameCount = newAnimation->frameCount;
                            RestartModelAnimation(model);
                            ((int (*)(int, int))ScaleAnimation)(model->animationScale, (int)newAnimation);
                            if (storesMatrices) {
                                StoreAnimationMatrices((SkeletonAnimation *)model->animation, model->skeleton);
                            }
                        }
                    }
                    if (animationList->animationFolder && folderChanged) {
                        ChangeDiskDirectory((s8 *)oldFolder, 0);
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Moves an animated model by a vector.
 * HOW: Adds the vector to its position.
 * Entry: the vector, the model or 0.
 * Exit: nothing. */
/* @implements 0x0069480D ff7 MoveAnimatedModel */
void MoveAnimatedModel(FloatVector *move, AnimatedModel *model)
{
    if (model) {
        model->x += move->x;
        model->y += move->y;
        model->z += move->z;
    }
}

/* WHAT IT DOES: Gives the turn of an animated model about x.
 * HOW: Reads the angle.
 * Entry: the model or 0.
 * Exit: returns the angle in degrees, or 0. */
/* @implements 0x0069484D ff7 GetModelAngleX */
float GetModelAngleX(AnimatedModel *model)
{
    float angle;

    angle = 0.0f;
    if (model) {
        *(int *)&angle = model->angleX;
    }
    return angle;
}

/* WHAT IT DOES: Gives the turn of an animated model about y.
 * HOW: Reads the angle.
 * Entry: the model or 0.
 * Exit: returns the angle in degrees, or 0. */
/* @implements 0x0069486E ff7 GetModelAngleY */
float GetModelAngleY(AnimatedModel *model)
{
    float angle;

    angle = 0.0f;
    if (model) {
        *(int *)&angle = model->angleY;
    }
    return angle;
}

/* WHAT IT DOES: Gives the turn of an animated model about z.
 * HOW: Reads the angle.
 * Entry: the model or 0.
 * Exit: returns the angle in degrees, or 0. */
/* @implements 0x0069488F ff7 GetModelAngleZ */
float GetModelAngleZ(AnimatedModel *model)
{
    float angle;

    angle = 0.0f;
    if (model) {
        *(int *)&angle = model->angleZ;
    }
    return angle;
}

/* WHAT IT DOES: Gives the turn of an animated model about one axis.
 * HOW: 0, 1 and 2 stand for x, y and z.
 * Entry: the axis, the model or 0.
 * Exit: returns the angle in degrees, or 0. */
/* @implements 0x006948B0 ff7 GetModelAngle */
float GetModelAngle(int axis, AnimatedModel *model)
{
    float angle;

    angle = 0.0f;
    if (model) {
        switch (axis) {
        case 0:
            *(int *)&angle = model->angleX;
            break;
        case 1:
            *(int *)&angle = model->angleY;
            break;
        case 2:
            *(int *)&angle = model->angleZ;
        }
    }
    return angle;
}

/* WHAT IT DOES: Sets the turn of an animated model about x.
 * HOW: Stores the angle.
 * Entry: the angle in degrees, the model or 0.
 * Exit: nothing. */
/* @implements 0x00694903 ff7 SetModelAngleX */
void SetModelAngleX(int angle, AnimatedModel *model)
{
    if (model) {
        model->angleX = angle;
    }
}

/* WHAT IT DOES: Sets the turn of an animated model about y.
 * HOW: Stores the angle.
 * Entry: the angle in degrees, the model or 0.
 * Exit: nothing. */
/* @implements 0x00694917 ff7 SetModelAngleY */
void SetModelAngleY(int angle, AnimatedModel *model)
{
    if (model) {
        model->angleY = angle;
    }
}

/* WHAT IT DOES: Sets the turn of an animated model about z.
 * HOW: Stores the angle.
 * Entry: the angle in degrees, the model or 0.
 * Exit: nothing. */
/* @implements 0x0069492B ff7 SetModelAngleZ */
void SetModelAngleZ(int angle, AnimatedModel *model)
{
    if (model) {
        model->angleZ = angle;
    }
}

/* WHAT IT DOES: Sets the turn of an animated model about one axis.
 * HOW: 0, 1 and 2 stand for x, y and z.
 * Entry: the axis, the angle in degrees, the model or 0.
 * Exit: nothing. */
/* @implements 0x0069493F ff7 SetModelAngle */
void SetModelAngle(int axis, int angle, AnimatedModel *model)
{
    if (model) {
        switch (axis) {
        case 0:
            model->angleX = angle;
            break;
        case 1:
            model->angleY = angle;
            break;
        case 2:
            model->angleZ = angle;
        }
    }
}

/* WHAT IT DOES: Gives the scale of an animated model.
 * HOW: Reads the scale.
 * Entry: the model or 0.
 * Exit: returns the scale, or 1. */
/* @implements 0x00694986 ff7 GetModelScale */
float GetModelScale(AnimatedModel *model)
{
    float scale;

    scale = 1.0f;
    if (model) {
        *(int *)&scale = model->scale;
    }
    return scale;
}

/* WHAT IT DOES: Sets the scale of an animated model.
 * HOW: Stores the scale and sets the flag 0x40 of the placement if it is not 1.
 * Entry: the scale, the model or 0.
 * Exit: nothing. */
/* @implements 0x006949A7 ff7 SetModelScale */
void SetModelScale(int scale, AnimatedModel *model)
{
    if (model) {
        model->scale = scale;
        if (scale == 0x3f800000) {
            model->placementFlags &= ~0x40;
        } else {
            model->placementFlags |= 0x40;
        }
    }
}

/* WHAT IT DOES: Loads the skeleton of an entry of the animation list with the models of its
 *      parts.
 * HOW: Reads the skeleton file, prepares it with the models from the entry's folder and
 *      switches it on.
 * Entry: the entry, the load options, the graphics record.
 * Exit: returns the skeleton, or 0. */
/* @implements 0x006949E2 ff7 LoadListedSkeleton */
int LoadListedSkeleton(ModelAnimationList *animationList, GraphicsLoadOptions *options, GraphicsState *graphics)
{
    int skeletonFolder;
    Skeleton *skeleton;

    skeletonFolder = 0;
    skeleton = (Skeleton *)LoadSkeletonText((int)options + 64, skeletonFolder, animationList->skeletonFile);
    if (skeleton) {
        PrepareSkeleton(animationList->modelFolder, (int)skeleton, (int)options, (int)graphics);
        ShowSkeleton(1, (int)skeleton);
    }
    return (int)skeleton;
}

/* WHAT IT DOES: Frees one entry of the list of models with their animations.
 * HOW: Frees the animated model, the four texts, the table of file names, the list of files and
 *      the record.
 * Entry: the entry or 0.
 * Exit: nothing. */
/* @implements 0x00694A41 ff7 FreeAnimationListEntry */
void FreeAnimationListEntry(FreedAnimationListEntry *entry)
{
    if (entry) {
        FreeAnimatedModel(entry->animatedModel);
        FreeMemory(entry->skeletonFile, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x1001);
        FreeMemory(entry->modelFolder, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x1002);
        FreeMemory(entry->animationFolder, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x1003);
        FreeMemory(entry->animationEnding, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x1004);
        FreeMemory(entry->animationNames, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x1005);
        FreeDirectoryList(entry->animationFiles);
        FreeMemory((int)entry, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x1008);
    }
}

/* WHAT IT DOES: Makes an empty entry for the list of models with their animations.
 * HOW: Allocates 36 cleared bytes.
 * Entry: nothing.
 * Exit: returns the entry, or 0. */
/* @implements 0x00694B00 ff7 NewAnimationListEntry */
AnimationListEntry *NewAnimationListEntry(void)
{
    void *entry;

    entry = AllocateClearedMemory(1, 36, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x1010);
    return (AnimationListEntry *)entry;
}

/* WHAT IT DOES: Frees the list of models with their animations.
 * HOW: Frees each entry, the table and the list.
 * Entry: the list or 0.
 * Exit: nothing. */
/* @implements 0x00694B24 ff7 FreeAnimationList */
void FreeAnimationList(FreedAnimationList *list)
{
    int i;

    if (list) {
        if (list->entries) {
            for (i = 0; i < list->modelCount; i++) {
                FreeAnimationListEntry((FreedAnimationListEntry *)list->entries[i]);
            }
            FreeMemory((int)list->entries, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x1028);
        }
        FreeMemory((int)list, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x102b);
    }
}

/* WHAT IT DOES: Reads the text file that lists models with their animations.
 * HOW: Each entry has five lines: the skeleton file, the folder of the models, the folder of
 *      the animations, the ending of the animation files, and the frame rate. The folder and
 *      the ending make a search path, and the files found with it are put in the entry in order
 *      of name.
 * Entry: name of the file.
 * Exit: returns the list, or 0 if the file could not be read. */
/* @implements 0x00694B9E ff7 ReadAnimationList */
int ReadAnimationList(void *fileName)
{
    DirectoryList *thisFoundFiles;
    int searchPath[50];
    AnimationListEntry *entry;
    int i;
    int curLine;
    TokenFile *thisTextFile;
    int list;

    list = 0;
    thisTextFile = LoadTokenFile(0, fileName);
    if (thisTextFile) {
        curLine = 0;
        list = (int)AllocateClearedMemory(1, 12, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x103c);
        if (list) {
            *(int *)((char *)list + 4) = thisTextFile->tokenCount / 5;
            if (*(int *)((char *)list + 4) > 0) {
                *(int *)((char *)list + 8) = (int)AllocateClearedMemory(*(int *)((char *)list + 4), 4, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x1042);
                if (*(int *)((char *)list + 8)) {
                    for (i = 0; i < *(int *)((char *)list + 4); i++) {
                        entry = NewAnimationListEntry();
                        if (entry) {
                            *(int *)((char *)*(int *)((char *)list + 8) + i * 4) = (int)entry;
                            entry->skeletonFile = DuplicateString(GetTokenText(curLine, thisTextFile));
                            curLine++;
                            entry->modelFolder = DuplicateString(GetTokenText(curLine, thisTextFile));
                            curLine++;
                            entry->animationFolder = DuplicateString(GetTokenText(curLine, thisTextFile));
                            curLine++;
                            entry->animationEnding = DuplicateString(GetTokenText(curLine, thisTextFile));
                            curLine++;
                            entry->frameRate = atoi((int)GetTokenText(curLine, thisTextFile));
                            curLine++;
                            sprintf((int)searchPath, (int)animationSearchForm, (int)entry->animationFolder, (int)entry->animationEnding);
                            thisFoundFiles = (DirectoryList *)ListDirectory(0, (char *)searchPath);
                            if (thisFoundFiles) {
                                if (thisFoundFiles->entryCount > 0) {
                                    entry->animationCount = thisFoundFiles->entryCount;
                                    entry->animationNames = AllocateClearedMemory(thisFoundFiles->entryCount, 4, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x1066);
                                    entry->animationFiles = thisFoundFiles;
                                    SortDirectoryList(thisFoundFiles);
                                    FillDirectoryNameTable((int *)entry->animationNames, thisFoundFiles);
                                } else {
                                    FreeDirectoryList(thisFoundFiles);
                                }
                            }
                        }
                    }
                }
            }
        }
        FreeTokenFile(thisTextFile);
    }
    return list;
}

/* WHAT IT DOES: Moves the choice in the list of models on by a step.
 * HOW: Adds the step and wraps round once at either end.
 * Entry: the step, the list or 0.
 * Exit: nothing. */
/* @implements 0x00694E22 ff7 StepChosenModel */
void StepChosenModel(int step, SteppedAnimationList *list)
{
    if (list) {
        list->chosen += step;
        if (list->chosen < 0) {
            list->chosen += list->modelCount;
        }
        if (list->chosen >= list->modelCount) {
            list->chosen -= list->modelCount;
        }
    }
}

/* WHAT IT DOES: Hands a routine a line of text about the chosen model, for looking at
 *      animations while the game was made.
 * HOW: The line has C or O, the next frame, the number of frames, the frame rate, the number of
 *      the model, its skeleton file and its animation file.
 * Entry: 1 for the letter C, 0 for O; the place across and down; one value that is handed on;
 *        the routine or 0; the list or 0.
 * Exit: nothing. */
/* @implements 0x00694E6F ff7 ShowChosenModelText */
void ShowChosenModelText(int isFirstMode, int x, int y, int passedValue, int drawRoutine, DescribedAnimationList *list)
{
    int frameNow;
    int frameRate;
    s8 theModeLetter;
    int animationFile;
    int lineText[50];
    int frameCount;
    DescribedListEntry *entry;
    DescribedModel *model;
    int chosen;

    if (list) {
        chosen = list->chosen;
        if (chosen >= 0 && chosen < list->modelCount) {
            entry = (DescribedListEntry *)list->entries[chosen];
            if (entry) {
                model = entry->animatedModel;
                if (drawRoutine) {
                    frameCount = 0;
                    frameNow = 0;
                    frameRate = 0;
                    animationFile = (int)noAnimationName;
                    if (model) {
                        frameCount = model->frameCount;
                        frameNow = model->nextFrame;
                        frameRate = model->frameRate;
                        animationFile = entry->animationNames[model->animationNumber];
                    }
                    if (isFirstMode) {
                        theModeLetter = 67;
                    } else {
                        theModeLetter = 79;
                    }
                    sprintf((int)lineText, (int)"%c %03d %03d %02d %d %s  ANM: %s", theModeLetter, frameNow, frameCount, frameRate, chosen, entry->skeletonFile, animationFile);
                    ((int (*)(int, int, int, int))drawRoutine)(x, y, (int)lineText, passedValue);
                }
            }
        }
    }
}

/* WHAT IT DOES: Gives the chosen entry of the list of models.
 * HOW: Looks it up in the table. Without a list the result is what is on the stack.
 * Entry: the list or 0.
 * Exit: returns the entry. */
/* @implements 0x00694FA5 ff7 GetChosenListEntry */
ChosenListEntry *GetChosenListEntry(ChosenModelList *list)
{
    ChosenListEntry *entry;

    if (list) {
        entry = (ChosenListEntry *)list->entries[list->chosen];
    }
    return entry;
}

/* WHAT IT DOES: Loads a skeleton with its models and makes an animated model of it.
 * HOW: Loads the skeleton of the entry, makes the model, takes the scale of the options for its
 *      animations and loads the first animation.
 * Entry: frames a second, number of the animation, the entry with the file names, the load
 *        options, the graphics record.
 * Exit: returns the model, or 0. */
/* @implements 0x00694FC7 ff7 LoadAnimatedModel */
AnimatedModel *LoadAnimatedModel(int frameRate, int animationNumber, ModelAnimationList *animationList, GraphicsLoadOptions *options, GraphicsState *graphics)
{
    int skeleton;
    AnimatedModel *model;

    model = 0;
    skeleton = LoadListedSkeleton(animationList, options, graphics);
    if (skeleton) {
        model = CreateAnimatedModel(frameRate, animationList, skeleton, graphics);
        if (model) {
            model->animationScale = *(int *)((char *)options + 56);
            SelectModelAnimation(animationNumber, 0, 0, model);
        }
    }
    return model;
}

/* WHAT IT DOES: Moves all running models of the list on and draws them.
 * HOW: Reads the clock once and uses that time for all.
 * Entry: the list or 0.
 * Exit: nothing. */
/* @implements 0x00695039 ff7 PlayListedModels */
void PlayListedModels(PlayedAnimationList *list)
{
    PlayedListEntry *entry;
    AnimatedModel *model;
    int clockTime[2];
    int indexKept;

    if (list) {
        ReadClockCounter((int)clockTime);
        for (indexKept = 0; indexKept < list->modelCount; indexKept++) {
            entry = (PlayedListEntry *)list->entries[indexKept];
            if (entry) {
                model = entry->animatedModel;
                if (model && model->isPlaying) {
                    PlayAnimatedModel((ClockTime *)clockTime, model);
                }
            }
        }
    }
}

/* WHAT IT DOES: Stops the chosen model of the list on its frame, or lets it run again.
 * HOW: Turns the pause switch over.
 * Entry: the list.
 * Exit: nothing. */
/* @implements 0x006950B0 ff7 PauseChosenModel */
void PauseChosenModel(ChosenModelList *list)
{
    ChosenListEntry *entry;
    AnimatedModel *model;

    entry = GetChosenListEntry(list);
    if (entry) {
        model = entry->animatedModel;
        if (model) {
            model->isPaused ^= 1;
        }
    }
}

/* WHAT IT DOES: Moves the chosen model of the list by a vector.
 * HOW: Looks the model up and adds the vector to its position.
 * Entry: the vector, the list.
 * Exit: nothing. */
/* @implements 0x006950ED ff7 MoveChosenModel */
void MoveChosenModel(FloatVector *move, ChosenModelList *list)
{
    ChosenListEntry *entry;

    entry = GetChosenListEntry(list);
    if (entry) {
        MoveAnimatedModel(move, entry->animatedModel);
    }
}

/* WHAT IT DOES: Gives the turn of the chosen model about x.
 * HOW: Looks the model up and reads the angle.
 * Entry: the list.
 * Exit: returns the angle in degrees, or 0. */
/* @implements 0x0069511D ff7 GetChosenModelAngleX */
float GetChosenModelAngleX(ChosenModelList *list)
{
    float angle;
    ChosenListEntry *listEntry;

    angle = 0.0f;
    listEntry = GetChosenListEntry(list);
    if (listEntry) {
        angle = GetModelAngleX(listEntry->animatedModel);
    }
    return angle;
}

/* WHAT IT DOES: Gives the turn of the chosen model about y.
 * HOW: Looks the model up and reads the angle.
 * Entry: the list.
 * Exit: returns the angle in degrees, or 0. */
/* @implements 0x00695158 ff7 GetChosenModelAngleY */
float GetChosenModelAngleY(ChosenModelList *list)
{
    float angle;
    ChosenListEntry *listEntry;

    angle = 0.0f;
    listEntry = GetChosenListEntry(list);
    if (listEntry) {
        angle = GetModelAngleY(listEntry->animatedModel);
    }
    return angle;
}

/* WHAT IT DOES: Gives the turn of the chosen model about z.
 * HOW: Looks the model up and reads the angle.
 * Entry: the list.
 * Exit: returns the angle in degrees, or 0. */
/* @implements 0x00695193 ff7 GetChosenModelAngleZ */
float GetChosenModelAngleZ(ChosenModelList *list)
{
    float angle;
    ChosenListEntry *listEntry;

    angle = 0.0f;
    listEntry = GetChosenListEntry(list);
    if (listEntry) {
        angle = GetModelAngleZ(listEntry->animatedModel);
    }
    return angle;
}

/* WHAT IT DOES: Gives the turn of the chosen model about one axis.
 * HOW: 0, 1 and 2 stand for x, y and z.
 * Entry: the axis, the list.
 * Exit: returns the angle in degrees, or 0. */
/* @implements 0x006951CE ff7 GetChosenModelAngle */
float GetChosenModelAngle(int axis, ChosenModelList *list)
{
    float angle;
    ChosenListEntry *listEntry;

    angle = 0.0f;
    listEntry = GetChosenListEntry(list);
    if (listEntry) {
        angle = GetModelAngle(axis, listEntry->animatedModel);
    }
    return angle;
}

/* WHAT IT DOES: Sets the turn of the chosen model about x.
 * HOW: Looks the model up and stores the angle.
 * Entry: the angle in degrees, the list.
 * Exit: nothing. */
/* @implements 0x0069520D ff7 SetChosenModelAngleX */
void SetChosenModelAngleX(int angle, ChosenModelList *list)
{
    ChosenListEntry *entry;

    entry = GetChosenListEntry(list);
    if (entry) {
        SetModelAngleX(angle, entry->animatedModel);
    }
}

/* WHAT IT DOES: Sets the turn of the chosen model about y.
 * HOW: Looks the model up and stores the angle.
 * Entry: the angle in degrees, the list.
 * Exit: nothing. */
/* @implements 0x0069523D ff7 SetChosenModelAngleY */
void SetChosenModelAngleY(int angle, ChosenModelList *list)
{
    ChosenListEntry *entry;

    entry = GetChosenListEntry(list);
    if (entry) {
        SetModelAngleY(angle, entry->animatedModel);
    }
}

/* WHAT IT DOES: Sets the turn of the chosen model about z.
 * HOW: Looks the model up and stores the angle.
 * Entry: the angle in degrees, the list.
 * Exit: nothing. */
/* @implements 0x0069526D ff7 SetChosenModelAngleZ */
void SetChosenModelAngleZ(int angle, ChosenModelList *list)
{
    ChosenListEntry *entry;

    entry = GetChosenListEntry(list);
    if (entry) {
        SetModelAngleZ(angle, entry->animatedModel);
    }
}

/* WHAT IT DOES: Sets the turn of the chosen model about one axis.
 * HOW: 0, 1 and 2 stand for x, y and z.
 * Entry: the axis, the angle in degrees, the list.
 * Exit: nothing. */
/* @implements 0x0069529D ff7 SetChosenModelAngle */
void SetChosenModelAngle(int axis, int angle, ChosenModelList *list)
{
    ChosenListEntry *entry;

    entry = GetChosenListEntry(list);
    if (entry) {
        SetModelAngle(axis, angle, entry->animatedModel);
    }
}

/* WHAT IT DOES: Gives the scale of the chosen model.
 * HOW: Looks the model up and reads the scale.
 * Entry: the list.
 * Exit: returns the scale, or 1. */
/* @implements 0x006952D1 ff7 GetChosenModelScale */
float GetChosenModelScale(ChosenModelList *list)
{
    float theScale;
    ChosenListEntry *entry;

    theScale = 1.0f;
    entry = GetChosenListEntry(list);
    if (entry) {
        theScale = GetModelScale(entry->animatedModel);
    }
    return theScale;
}

/* WHAT IT DOES: Sets the scale of the chosen model.
 * HOW: Looks the model up and stores the scale.
 * Entry: the scale, the list.
 * Exit: nothing. */
/* @implements 0x0069530C ff7 SetChosenModelScale */
void SetChosenModelScale(int scale, ChosenModelList *list)
{
    ChosenListEntry *entry;

    entry = GetChosenListEntry(list);
    if (entry) {
        SetModelScale(scale, entry->animatedModel);
    }
}

/* WHAT IT DOES: Sets all models of the list back to frame 0.
 * HOW: Goes through the list and leaves out empty entries.
 * Entry: the list or 0.
 * Exit: nothing. */
/* @implements 0x0069533C ff7 RewindListedModels */
void RewindListedModels(RewoundAnimationList *list)
{
    RewoundListEntry *entry;
    RewoundModel *model;
    int theI;

    if (list) {
        for (theI = 0; theI < list->modelCount; theI++) {
            entry = (RewoundListEntry *)list->entries[theI];
            if (entry) {
                model = entry->animatedModel;
                if (model) {
                    model->nextFrame = 0;
                }
            }
        }
    }
}

/* WHAT IT DOES: Sets the blend mode of each drawing state of a polygon set again.
 * HOW: Uses the mode the state has, so that its alpha and factors are taken from the driver.
 * Entry: the polygon set or 0.
 * Exit: nothing. */
/* @implements 0x00695399 ff7 RenewPolygonBlendModes */
void RenewPolygonBlendModes(RenewedPolygonData *polygonData)
{
    int i;
    RenderStateForm *renderState;

    if (polygonData) {
        renderState = polygonData->renderStates;
        if (renderState) {
            for (i = 0; i < (int)polygonData->renderStateCount; i++) {
                SetStateBlendMode(1, renderState->blendMode, renderState);
                *(int *)&renderState += 100;
            }
        }
    }
}
