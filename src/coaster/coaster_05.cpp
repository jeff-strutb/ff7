/* @flags /Od /Ob1 */
#include "game.h"

/* WHAT IT DOES: Finds the models of the coaster in the data and starts their counts.
 * HOW: Block 10 holds the triangles, block 16 the shapes with four corners and block 1 the list
 *      of the models.
 * Entry: nothing.
 * Exit: nothing; the addresses are set and the counts cleared. */
/* @implements 0x005EE760 ff7 SetUpCoasterModels */
void SetUpCoasterModels(void)
{
    int listBlock;
    int quads;
    int quadsBlock;
    int theTriangles;
    int trianglesBlock;

    modelTrianglesUsed = 0;
    modelQuadsUsed = 0;
    modelHeadersUsed = 0;
    trianglesBlock = CoasterBlockOffset(10);
    if (trianglesBlock >= coasterDataSize) {
        theTriangles = 0;
    } else {
        theTriangles = coasterBlocks + trianglesBlock;
    }
    coasterTriangles = theTriangles;
    quadsBlock = CoasterBlockOffset(16);
    if (quadsBlock >= coasterDataSize) {
        quads = 0;
    } else {
        quads = coasterBlocks + quadsBlock;
    }
    coasterQuads = quads;
    listBlock = CoasterBlockOffset(1);
    coasterModelList = listBlock >= coasterDataSize ? 0 : (CoasterModelEntry *)(coasterBlocks + listBlock);
}

/* WHAT IT DOES: Makes the header of the next model of the coaster.
 * HOW: Copies the counts and the two ends of its box along x and z from the list, and takes the
 *      next triangles and shapes with four corners. The models must be made in the order of the
 *      list.
 * Entry: the number of the model.
 * Exit: the header. */
/* @implements 0x005EE83F ff7 CreateCoasterModel */
CoasterModelHeader *CreateCoasterModel(int modelNumber)
{
    CoasterModelHeader *header;
    int quadCount;
    int triangleCount;

    header = TakeCoasterModelHeader();
    triangleCount = coasterModelList[modelNumber].triangleCount;
    quadCount = coasterModelList[modelNumber].quadCount;
    header->firstX = coasterModelList[modelNumber].firstX;
    header->secondX = coasterModelList[modelNumber].secondX;
    header->firstZ = coasterModelList[modelNumber].firstZ;
    header->secondZ = coasterModelList[modelNumber].secondZ;
    header->spareCount = 0;
    header->triangleCount = triangleCount;
    header->quadCount = quadCount;
    header->spareValue = 0;
    header->faceCount = triangleCount + quadCount;
    header->triangles = TakeCoasterTriangles(triangleCount);
    header->quads = TakeCoasterQuads(quadCount);
    return header;
}

/* WHAT IT DOES: Gives the next free header for a model.
 * HOW: Counts the headers; each has 32 bytes.
 * Entry: nothing.
 * Exit: the header. */
/* @implements 0x005EE932 ff7 TakeCoasterModelHeader */
CoasterModelHeader *TakeCoasterModelHeader(void)
{
    CoasterModelHeader *header;

    header = (CoasterModelHeader *)(modelHeadersUsed * 32 + (int)coasterModelHeaders);
    modelHeadersUsed++;
    return header;
}

/* WHAT IT DOES: Gives the next triangles of the data to a model.
 * HOW: Counts on by the number asked for; each has 36 bytes.
 * Entry: the number of triangles.
 * Exit: the address of the first one. */
/* @implements 0x005EE95C ff7 TakeCoasterTriangles */
int TakeCoasterTriangles(int count)
{
    int triangles;

    triangles = coasterTriangles + modelTrianglesUsed * 36;
    modelTrianglesUsed += count;
    return triangles;
}

/* WHAT IT DOES: Gives the next shapes with four corners of the data to a model.
 * HOW: Counts on by the number asked for; each has 40 bytes.
 * Entry: the number of shapes.
 * Exit: the address of the first one. */
/* @implements 0x005EE989 ff7 TakeCoasterQuads */
int TakeCoasterQuads(int count)
{
    int quads;

    quads = coasterQuads + modelQuadsUsed * 40;
    modelQuadsUsed += count;
    return quads;
}
