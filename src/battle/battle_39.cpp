#include "game.h"

/* WHAT IT DOES: Draws an effect mesh of flat, shaded and textured triangles and quads.
 * HOW: The mesh holds four lists: textured triangles, textured quads, shaded triangles and
 *      shaded quads. Each face gives its corners as offsets into the mesh, and the corners of
 *      the next face are read ahead. A face whose points cannot be shown is left out, and so is
 *      one that faces away unless both sides are wanted. Only the textured quads are moved,
 *      each by an offset of its own, which lets a mesh burst into pieces. The fade brings the
 *      colours nearer to the far colour. A textured triangle without a shade of its own takes a
 *      shade that is not set yet.
 * Entry: the request, two values and a packet pointer that are not used for drawing, and the
 *        sprites for textured and shaded faces, each without and with blending.
 * Exit: the buffer of the last list, or the packet pointer when there is no mesh. */
/* @implements 0x005D3840 ff7 DrawEffectMesh */
PsxShadedQuad *DrawEffectMesh(ShatterDrawRequest *request, int depthTable, int depthShift, PsxTexturedPacket *packet, int texturedSprite, int texturedBlendSprite, int shadedSprite, int shadedBlendSprite)
{
    int theDepth;
    PsxTexturedPacket *texturedQuad;
    PsxTexturedPacket *theTexturedTriangle;
    int index;
    EffectMeshFace *facesUsed;
    s16 theCornerC[2];
    s16 theMovedThirdZ;
    PsxShadedQuad *shadedQuad;
    s16 movedSecondRoom[2];
    s16 cornerBz;
    int thisFlags;
    int facing;
    PsxShadedQuad *oneShadedTriangle;
    int myShade;
    ShatterFaceOffset *offset;
    s16 cornerD[2];
    s16 cornerDz;
    PsxShortVector *fourth;
    int faceCount;
    TracedPoint *thirdRef;
    int vertexBase;
    s16 curPage;
    TracedPoint *secondCornerHeld;
    s16 movedFirstBuffer[2];
    s16 ownMovedFirstZ;
    ScratchCorners *curFirst;

    if (request->mesh) {
        offset = request->offsets;
        UpdateGteMatrices();
        SetPrimitiveSprite(9, 4, texturedSprite);
        SetPrimitiveSprite(9, 1, texturedBlendSprite);
        SetPrimitiveSprite(11, 4, shadedSprite);
        SetPrimitiveSprite(11, 1, shadedBlendSprite);
        vertexBase = (int)request->mesh + 4;
        facesUsed = (EffectMeshFace *)(vertexBase + *request->mesh);
        theTexturedTriangle = (PsxTexturedPacket *)GetPrimitiveBuffer();
        faceCount = facesUsed->vertex0;
        *(int *)&facesUsed += 2;
        curPage = facesUsed->vertex0 & 0x19f | request->texturePageBits;
        *(int *)&facesUsed += 2;
        curFirst = (ScratchCorners *)(vertexBase + facesUsed->vertex0);
        secondCornerHeld = (TracedPoint *)(vertexBase + facesUsed->vertex1);
        thirdRef = (TracedPoint *)(vertexBase + facesUsed->vertex2);
        for (index = 0; index < faceCount; index++) {
            GteLoadVertices(curFirst, secondCornerHeld, thirdRef);
            GteTransformTriangle();
            curFirst = (ScratchCorners *)(vertexBase + *(s16 *)((char *)facesUsed + 16));
            secondCornerHeld = (TracedPoint *)(vertexBase + *(s16 *)((char *)facesUsed + 18));
            thirdRef = (TracedPoint *)(vertexBase + facesUsed->laterValueA);
            GteStoreFlag(&thisFlags);
            if (!(thisFlags & 0x60000)) {
                if (request->flags & 0x20) {
                    facing = 1;
                } else {
                    GteStoreFacing(&facing);
                }
                if (facing > 0) {
                    theTexturedTriangle->tag = 0x7000000;
                    GteStoreAverageDepth(&theDepth);
                    theTexturedTriangle->uv0 = facesUsed->cornerValue0;
                    theTexturedTriangle->uv1 = facesUsed->cornerValue1;
                    theTexturedTriangle->uv2 = *(s16 *)((char *)facesUsed + 14);
                    theTexturedTriangle->texturePage = curPage;
                    if (request->flags & 0x80) {
                        myShade = facesUsed->vertex3 & 0xff;
                        myShade = myShade << 16 | 0x24000000 | myShade * 256 | myShade;
                        if (request->fade) {
                            PsxDpqColour((ColourBytes *)&myShade, request->fade, (ColourBytes *)((int)theTexturedTriangle + 4));
                            *(u8 *)((char *)theTexturedTriangle + 7) = 36;
                        } else {
                            theTexturedTriangle->colour = myShade;
                        }
                    } else {
                        theTexturedTriangle->colour = myShade << 16 | 0x24000000 | myShade * 256 | myShade;
                    }
                    if (request->flags & 8) {
                        *(u8 *)((char *)theTexturedTriangle + 7) |= 2;
                    }
                    DrawPsxPrimitive((PsxPacket *)theTexturedTriangle);
                }
            }
            *(int *)&facesUsed += 16;
        }
        faceCount = facesUsed->vertex0;
        *(int *)&facesUsed += 4;
        texturedQuad = (PsxTexturedPacket *)GetPrimitiveBuffer();
        curFirst = (ScratchCorners *)(vertexBase + facesUsed->vertex0);
        secondCornerHeld = (TracedPoint *)(vertexBase + facesUsed->vertex1);
        thirdRef = (TracedPoint *)(vertexBase + facesUsed->vertex2);
        for (index = 0; index < faceCount; index++) {
            movedFirstBuffer[0] = curFirst->corner0X + offset->x;
            movedFirstBuffer[1] = curFirst->corner0Y + offset->y;
            ownMovedFirstZ = curFirst->corner0Z + offset->z;
            movedSecondRoom[0] = secondCornerHeld->x + offset->x;
            movedSecondRoom[1] = secondCornerHeld->y + offset->y;
            cornerBz = secondCornerHeld->z + offset->z;
            theCornerC[0] = thirdRef->x + offset->x;
            theCornerC[1] = thirdRef->y + offset->y;
            theMovedThirdZ = thirdRef->z + offset->z;
            GteLoadVertices((ScratchCorners *)movedFirstBuffer, (TracedPoint *)movedSecondRoom, (TracedPoint *)theCornerC);
            GteTransformTriangle();
            curFirst = (ScratchCorners *)(vertexBase + facesUsed->laterValueA);
            secondCornerHeld = (TracedPoint *)(vertexBase + facesUsed->laterValueB);
            thirdRef = (TracedPoint *)(vertexBase + facesUsed->laterValueC);
            GteStoreFlag(&thisFlags);
            if (!(thisFlags & 0x60000)) {
                if (request->flags & 0x20) {
                    facing = 1;
                } else {
                    GteStoreFacing(&facing);
                }
                if (facing >= 0) {
                    fourth = (PsxShortVector *)(vertexBase + facesUsed->vertex3);
                    cornerD[0] = fourth->x + offset->x;
                    cornerD[1] = fourth->y + offset->y;
                    cornerDz = fourth->z + offset->z;
                    GteLoadVertex3((ScratchCorners *)cornerD);
                    GteTransformVertex3();
                    GteStoreAverageDepth(&theDepth);
                    texturedQuad->tag = 0x9000000;
                    texturedQuad->uv0 = facesUsed->cornerValue0;
                    texturedQuad->uv1 = facesUsed->cornerValue1;
                    texturedQuad->uv2 = *(s16 *)((char *)facesUsed + 14);
                    texturedQuad->uv3 = facesUsed->cornerValue2;
                    texturedQuad->texturePage = curPage;
                    if (request->flags & 0x80) {
                        myShade = *(s16 *)((char *)facesUsed + 18) & 0xff;
                        myShade = myShade << 16 | 0x2c000000 | myShade * 256 | myShade;
                        if (request->fade) {
                            PsxDpqColour((ColourBytes *)&myShade, request->fade, (ColourBytes *)((int)texturedQuad + 4));
                            *(u8 *)((char *)texturedQuad + 7) = 44;
                        } else {
                            texturedQuad->colour = myShade;
                        }
                    } else {
                        myShade = request->fade & 0xff;
                        texturedQuad->colour = myShade << 16 | 0x2c000000 | myShade * 256 | myShade;
                    }
                    if (request->flags & 8) {
                        *(u8 *)((char *)texturedQuad + 7) |= 2;
                    }
                    DrawPsxPrimitive((PsxPacket *)texturedQuad);
                }
            }
            *(int *)&facesUsed += 20;
            offset++;
        }
        faceCount = facesUsed->vertex0;
        *(int *)&facesUsed += 4;
        oneShadedTriangle = GetPrimitiveBuffer();
        curFirst = (ScratchCorners *)(vertexBase + facesUsed->vertex0);
        secondCornerHeld = (TracedPoint *)(vertexBase + facesUsed->vertex1);
        thirdRef = (TracedPoint *)(vertexBase + facesUsed->vertex2);
        for (index = 0; index < faceCount; index++) {
            GteLoadVertices(curFirst, secondCornerHeld, thirdRef);
            GteTransformTriangle();
            curFirst = (ScratchCorners *)(vertexBase + facesUsed->laterValueA);
            secondCornerHeld = (TracedPoint *)(vertexBase + facesUsed->laterValueB);
            thirdRef = (TracedPoint *)(vertexBase + facesUsed->laterValueC);
            GteStoreFlag(&thisFlags);
            if (!(thisFlags & 0x60000)) {
                if (request->flags & 0x20) {
                    facing = 1;
                } else {
                    GteStoreFacing(&facing);
                }
                if (facing >= 0) {
                    oneShadedTriangle->tag = 0x6000000;
                    GteStoreAverageDepth(&theDepth);
                    if (request->fade) {
                        PsxDpqColour3((ColourBytes *)((int)facesUsed + 8), (ColourBytes *)((int)facesUsed + 12), (ColourBytes *)((int)facesUsed + 16), request->fade, (ColourBytes *)((int)oneShadedTriangle + 4), (ColourBytes *)((int)oneShadedTriangle + 12), (ColourBytes *)((int)oneShadedTriangle + 20));
                    } else {
                        oneShadedTriangle->colour0 = facesUsed->cornerValue0;
                        oneShadedTriangle->colour1 = facesUsed->cornerValue1;
                        oneShadedTriangle->colour2 = facesUsed->cornerValue2;
                    }
                    if (request->flags & 8) {
                        *(u8 *)((char *)oneShadedTriangle + 7) |= 2;
                    }
                    DrawPsxPrimitive((PsxPacket *)oneShadedTriangle);
                }
            }
            *(int *)&facesUsed += 20;
        }
        faceCount = facesUsed->vertex0;
        *(int *)&facesUsed += 4;
        shadedQuad = GetPrimitiveBuffer();
        curFirst = (ScratchCorners *)(vertexBase + facesUsed->vertex0);
        secondCornerHeld = (TracedPoint *)(vertexBase + facesUsed->vertex1);
        thirdRef = (TracedPoint *)(vertexBase + facesUsed->vertex2);
        for (index = 0; index < faceCount; index++) {
            GteLoadVertices(curFirst, secondCornerHeld, thirdRef);
            GteTransformTriangle();
            curFirst = (ScratchCorners *)(vertexBase + facesUsed->laterValueC);
            secondCornerHeld = (TracedPoint *)(vertexBase + facesUsed->laterValueD);
            thirdRef = (TracedPoint *)(vertexBase + facesUsed->laterValueE);
            GteStoreFlag(&thisFlags);
            if (!(thisFlags & 0x60000)) {
                if (request->flags & 0x20) {
                    facing = 1;
                } else {
                    GteStoreFacing(&facing);
                }
                if (facing >= 0) {
                    GteLoadVertex3((ScratchCorners *)(vertexBase + facesUsed->vertex3));
                    GteTransformVertex3();
                    GteStoreAverageDepth(&theDepth);
                    shadedQuad->tag = 0x8000000;
                    if (request->fade) {
                        PsxDpqColour3((ColourBytes *)((int)facesUsed + 8), (ColourBytes *)((int)facesUsed + 12), (ColourBytes *)((int)facesUsed + 16), request->fade, (ColourBytes *)((int)shadedQuad + 4), (ColourBytes *)((int)shadedQuad + 12), (ColourBytes *)((int)shadedQuad + 20));
                        PsxDpqColour((ColourBytes *)((int)facesUsed + 20), request->fade, (ColourBytes *)((int)shadedQuad + 28));
                    } else {
                        shadedQuad->colour0 = facesUsed->cornerValue0;
                        shadedQuad->colour1 = facesUsed->cornerValue1;
                        shadedQuad->colour2 = facesUsed->cornerValue2;
                        shadedQuad->colour3 = *(int *)((char *)facesUsed + 20);
                    }
                    if (request->flags & 8) {
                        *(u8 *)((char *)shadedQuad + 7) |= 2;
                    }
                    DrawPsxPrimitive((PsxPacket *)shadedQuad);
                }
            }
            *(int *)&facesUsed += 24;
        }
        return shadedQuad;
    }
    return (PsxShadedQuad *)packet;
}
