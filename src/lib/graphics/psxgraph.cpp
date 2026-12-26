#include "game.h"

/* WHAT IT DOES: Chooses whether the next PSX primitive is taken as already projected.
 * HOW: Stores the switch. Nothing calls it.
 * Entry: onScreen 1 for the places in the packet, 0 for the transformed corners.
 * Exit: nothing. */
/* @implements 0x006669D0 ff7 SetPrimitiveOnScreen */
void SetPrimitiveOnScreen(int onScreen)
{
    primitiveOnScreen = onScreen;
}

/* WHAT IT DOES: Sets the depth of the next PSX primitive.
 * HOW: Stores the number. Nothing calls it.
 * Entry: depth the depth as the bits of a float.
 * Exit: nothing. */
/* @implements 0x006669DD ff7 SetPrimitiveFirstDepth */
void SetPrimitiveFirstDepth(int depth)
{
    primitiveDepth0 = depth;
}

/* WHAT IT DOES: Sets the division by the distance of the next PSX primitive.
 * HOW: Stores the number. Nothing calls it.
 * Entry: rhw one divided by the distance, as the bits of a float.
 * Exit: nothing. */
/* @implements 0x006669EA ff7 SetPrimitiveFirstRhw */
void SetPrimitiveFirstRhw(int rhw)
{
    primitiveRhw0 = rhw;
}

/* WHAT IT DOES: Gives the next PSX primitive a depth and says that its places are already on
 *      the screen.
 * HOW: Stores both numbers and sets the switch, which DrawPsxPrimitive clears again.
 * Entry: depth the depth; rhw one divided by the distance.
 * Exit: nothing. */
/* @implements 0x006669F7 ff7 SetPrimitiveDepth */
void SetPrimitiveDepth(float depth, float rhw)
{
    primitiveOnScreen = 1;
    primitiveDepth0 = *(int *)&depth;
    primitiveRhw0 = *(int *)&rhw;
}

/* WHAT IT DOES: Gives each corner of the next PSX primitive a depth of its own.
 * HOW: Stores the eight numbers and sets two switches. Only a shaded quad without a texture
 *      looks at more than the first pair.
 * Entry: for each corner the depth and one divided by the distance, as the bits of floats.
 * Exit: nothing. */
/* @implements 0x00666A17 ff7 SetPrimitiveCornerDepths */
void SetPrimitiveCornerDepths(int depth0, int rhw0, int depth1, int rhw1, int depth2, int rhw2, int depth3, int rhw3)
{
    primitiveOnScreen = 1;
    primitiveOwnDepths = 1;
    primitiveDepth0 = depth0;
    primitiveRhw0 = rhw0;
    primitiveDepth1 = depth1;
    primitiveRhw1 = rhw1;
    primitiveDepth2 = depth2;
    primitiveRhw2 = rhw2;
    primitiveDepth3 = depth3;
    primitiveRhw3 = rhw3;
}

/* WHAT IT DOES: Gives the screen place of one of the four projected corners.
 * HOW: Chooses by the number; for any other number the answer is not set.
 * Entry: corner 0 to 3.
 * Exit: the address of the place. */
/* @implements 0x00666A75 ff7 GetScreenCorner */
ScreenPoint *GetScreenCorner(int corner)
{
    ScreenPoint *screenPoint;

    switch (corner) {
    case 0:
        screenPoint = (ScreenPoint *)&gteScreenX0;
        break;
    case 1:
        screenPoint = (ScreenPoint *)&gteScreenX1;
        break;
    case 2:
        screenPoint = (ScreenPoint *)&gteScreenX2;
        break;
    case 3:
        screenPoint = (ScreenPoint *)&gteScreenX3;
    }
    return screenPoint;
}

/* WHAT IT DOES: Copies one of the four transformed corners as it is before the division.
 * HOW: Copies 16 bytes; a number that is not known gives corner 0.
 * Entry: corner 0 to 3; target takes the four floats.
 * Exit: nothing. */
/* @implements 0x00666ACA ff7 ReadClipCorner */
void ReadClipCorner(int corner, int target)
{
    switch (corner) {
    case 0:
        *(Block16 *)target = *(Block16 *)&gteClipX0;
        break;
    case 1:
        *(Block16 *)target = *(Block16 *)gteClip1;
        break;
    case 2:
        *(Block16 *)target = *(Block16 *)gteClip2;
        break;
    case 3:
        *(Block16 *)target = *(Block16 *)gteClip3;
        break;
    default:
        *(Block16 *)target = *(Block16 *)&gteClipX0;
    }
}

/* WHAT IT DOES: Replaces one of the four transformed corners.
 * HOW: Copies 16 bytes; a number that is not known writes to corner 0.
 * Entry: corner 0 to 3; source the four floats before the division.
 * Exit: nothing. */
/* @implements 0x00666BBB ff7 StoreClipCorner */
void StoreClipCorner(int corner, int source)
{
    switch (corner) {
    case 0:
        *(Block16 *)&gteClipX0 = *(Block16 *)source;
        break;
    case 1:
        *(Block16 *)gteClip1 = *(Block16 *)source;
        break;
    case 2:
        *(Block16 *)gteClip2 = *(Block16 *)source;
        break;
    case 3:
        *(Block16 *)gteClip3 = *(Block16 *)source;
        break;
    default:
        *(Block16 *)&gteClipX0 = *(Block16 *)source;
    }
}

/* WHAT IT DOES: Sets how opaque the half blended PSX primitives are.
 * HOW: Stores the number for the first corner, which counts for the whole primitive in all
 *      kinds but the shaded quad.
 * Entry: alpha 0 to 255.
 * Exit: nothing. */
/* @implements 0x00666CAC ff7 SetPrimitiveAlpha */
void SetPrimitiveAlpha(int alpha)
{
    primitiveAlpha0 = alpha;
}

/* WHAT IT DOES: Sets how opaque each corner of a shaded quad is.
 * HOW: Stores the four numbers; the first one also counts for the other kinds.
 * Entry: the four numbers, 0 to 255.
 * Exit: nothing. */
/* @implements 0x00666CB9 ff7 SetPrimitiveCornerAlphas */
void SetPrimitiveCornerAlphas(int alpha0, int alpha1, int alpha2, int alpha3)
{
    primitiveAlpha0 = alpha0;
    primitiveAlpha1 = alpha1;
    primitiveAlpha2 = alpha2;
    primitiveAlpha3 = alpha3;
}

/* WHAT IT DOES: Chooses how the next PSX primitive is blended when its code asks for it.
 * HOW: Stores the mode; DrawPsxPrimitive sets it back to 1.
 * Entry: blendMode 0 half of each with the alpha that was set, 1 added, 3 a quarter added.
 * Exit: nothing. */
/* @implements 0x00666CE0 ff7 SetPrimitiveBlendMode */
void SetPrimitiveBlendMode(int blendMode)
{
    primitiveBlendMode = blendMode;
}

/* WHAT IT DOES: Sends the next PSX primitive to the extra set of sprites for half blending.
 * HOW: Stores the switch, which DrawPsxPrimitive clears again.
 * Entry: useExtra 1 or 0.
 * Exit: nothing. */
/* @implements 0x00666CED ff7 UseExtraPrimitiveSprites */
void UseExtraPrimitiveSprites(int useExtra)
{
    primitiveUsesExtra = useExtra;
}

/* WHAT IT DOES: Sends the next solid PSX primitive to the set of sprites that is drawn without
 *      looking at the depth.
 * HOW: Stores the switch, which DrawPsxPrimitive clears again. Nothing calls it.
 * Entry: useNoDepth 1 or 0.
 * Exit: nothing. */
/* @implements 0x00666CFA ff7 UseNoDepthPrimitiveSprites */
void UseNoDepthPrimitiveSprites(int useNoDepth)
{
    primitiveUsesNoDepth = useNoDepth;
}

/* WHAT IT DOES: Gives the memory where primitives are built before they are drawn.
 * HOW: It is always the same memory.
 * Entry: nothing.
 * Exit: its address. */
/* @implements 0x00666D07 ff7 GetPrimitiveBuffer */
PsxShadedQuad *GetPrimitiveBuffer(void)
{
    return (PsxShadedQuad *)psxPacketBuffer;
}

/* WHAT IT DOES: Copies the present matrix into the one that turns points into the view.
 * HOW: Transposes it and makes it floats. Nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00666D11 ff7 UpdateGteViewMatrix */
void UpdateGteViewMatrix(void)
{
    PsxMatrixToTransposedFloat(PsxGetMatrix(), (Matrix4 *)gteViewMatrix);
}

/* WHAT IT DOES: Makes the matrix that leads from a point to the screen.
 * HOW: Joins the matrix of UpdateGteViewMatrix with the projection. Nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00666D29 ff7 UpdateGteScreenMatrix */
void UpdateGteScreenMatrix(void)
{
    MakePointToScreenMatrix((int)gteViewMatrix, (int)gteScreenMatrix);
}

/* WHAT IT DOES: Makes both matrices that points are transformed with from the present matrix.
 * HOW: Does what UpdateGteViewMatrix and UpdateGteScreenMatrix do. It has to be called after
 *      the present matrix has changed.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00666D40 ff7 UpdateGteMatrices */
void UpdateGteMatrices(void)
{
    PsxMatrixToTransposedFloat(PsxGetMatrix(), (Matrix4 *)gteViewMatrix);
    MakePointToScreenMatrix((int)gteViewMatrix, (int)gteScreenMatrix);
}

/* WHAT IT DOES: Chooses the sprite with the texture for textured PSX primitives.
 * HOW: Each set of sprites has a place for each kind of primitive; the rectangles share the
 *      place of the plain quad. When the extra sprites are switched on their set takes it,
 *      whatever the blend mode is.
 * Entry: kind the code of the packet divided by 4: 9 triangle, 11 quad, 13 shaded triangle, 15
 *        shaded quad, 25, 29 and 31 rectangles; blendMode the set, 0 to 4; sprite the sprite.
 * Exit: nothing. */
/* @implements 0x00666D6A ff7 SetPrimitiveSprite */
void SetPrimitiveSprite(int kind, int blendMode, int sprite)
{
    PrimitiveTextureSet *spriteSet;

    if (primitiveSpriteSets) {
        if (primitiveUsesExtra) {
            spriteSet = (PrimitiveTextureSet *)*(int *)((char *)primitiveSpriteSets + 20);
        } else {
            spriteSet = (PrimitiveTextureSet *)*(int *)((char *)primitiveSpriteSets + blendMode * 4);
        }
        if (spriteSet) {
            switch (kind) {
            case 9:
                *(int *)((char *)spriteSet + 40) = sprite;
                break;
            case 11:
                *(int *)((char *)spriteSet + 44) = sprite;
                break;
            case 13:
                spriteSet->shadedTriangles = sprite;
                break;
            case 15:
                spriteSet->shadedQuads = sprite;
                break;
            case 25:
                *(int *)((char *)spriteSet + 44) = sprite;
                break;
            case 29:
                *(int *)((char *)spriteSet + 44) = sprite;
                break;
            case 31:
                *(int *)((char *)spriteSet + 44) = sprite;
            }
        }
    }
}

/* WHAT IT DOES: Turns a PSX colour, where 128 is full, into a colour with blue first.
 * HOW: Each part is doubled; 128 and more give 255.
 * Entry: red, green and blue the colour; alpha is taken over; target takes the colour.
 * Exit: nothing. */
/* @implements 0x00666E54 ff7 PsxColourToBgra */
void PsxColourToBgra(u8 red, u8 green, u8 blue, int alpha, BgraColour *target)
{
    int blueByteHeld;
    int greenByte;
    int redByte;

    redByte = red;
    if (redByte >= 128) {
        redByte = 255;
    } else {
        redByte *= 2;
    }
    greenByte = green;
    if (greenByte >= 128) {
        greenByte = 255;
    } else {
        greenByte *= 2;
    }
    blueByteHeld = blue;
    if (blueByteHeld >= 128) {
        blueByteHeld = 255;
    } else {
        blueByteHeld *= 2;
    }
    target->red = redByte;
    target->green = greenByte;
    target->blue = blueByteHeld;
    target->alpha = alpha;
}

/* WHAT IT DOES: Works out where a texture page and a palette stand for a drawing list.
 * HOW: The bits of a pixel in the image of the texture, 4 or 8, say which bits of the page word
 *      are the mode; the rest is the page. The palette word is split into column (times 16) and
 *      row. The row less the first palette row of the image is the palette number, not below 0.
 *      When the list has no texture the palette number is written without having been set. Each
 *      empty if (0) is a test the compiler left out: no code of it is left, only a gap in the
 *      order the registers are used.
 * Entry: pageWord the page word; paletteWord the palette word; list the list or 0; words the
 *        record to fill.
 * Exit: the place of the palette, the page, the mode and the palette number, 0 without a list. */
/* @implements 0x00666EF2 ff7 SplitTexturePageWords */
void SplitTexturePageWords(int pageWord, int paletteWord, int list, TexturePageWords *words)
{
    int paletteNumber;
    PagedImage *pageImage;
    int row;
    int paletteColumn;

    if (list) {
        pageImage = (PagedImage *)*(int *)((char *)*(int *)((char *)*(int *)((char *)list + 12) + 20) + 132);
        if (pageImage) {
            switch (pageImage->bitsPerPixel) {
            case 4:
                words->mode = (pageWord & 0x60) >> 5;
                words->page = pageWord & ~0x60;
                break;
            case 8:
                words->mode = (pageWord & 0x180) >> 7;
                words->page = pageWord & ~0x180;
            }
            paletteColumn = (paletteWord & 0x3f) * 16;
            row = paletteWord >> 6;
            if (0) {
                /* left out by the compiler */
            }
            if (0) {
                /* left out by the compiler */
            }
            paletteNumber = row - (int)pageImage->firstPaletteRow;
            if (paletteNumber < 0) {
                paletteNumber = 0;
            }
            words->paletteX = paletteColumn;
            words->paletteY = row;
        }
        words->paletteNumber = paletteNumber;
    } else {
        words->paletteNumber = 0;
    }
}

/* WHAT IT DOES: Transforms a point and keeps it as the first corner.
 * HOW: The point becomes floats and is transformed twice: to the screen, still before the
 *      division, and into the view for its depth.
 * Entry: point the point.
 * Exit: its depth, as a whole number. */
/* @implements 0x00666FCD ff7 TransformGteCorner0 */
int TransformGteCorner0(ScratchCorners *point)
{
    gtePointX0 = (float)point->corner0X;
    gtePointY0 = (float)point->corner0Y;
    gtePointZ0 = (float)point->corner0Z;
    TransformPointToClip((int)gteScreenMatrix, (int)&gtePointX0, (int)&gteClipX0);
    TransformPointDepth((int)gteViewMatrix, (int)&gtePointX0, (int)gteView0);
    gteDepth = (int)gteViewDepth0;
    return gteDepth;
}

/* WHAT IT DOES: Transforms a point and keeps it as the second corner.
 * HOW: The point becomes floats and is transformed twice: to the screen, still before the
 *      division, and into the view for its depth.
 * Entry: point the point.
 * Exit: its depth, as a whole number. */
/* @implements 0x00667052 ff7 TransformGteCorner1 */
int TransformGteCorner1(EffectScratchVector *point)
{
    gtePointX1 = (float)point->x;
    gtePointY1 = (float)point->y;
    gtePointZ1 = (float)point->z;
    TransformPointToClip((int)gteScreenMatrix, (int)&gtePointX1, (int)gteClip1);
    TransformPointDepth((int)gteViewMatrix, (int)&gtePointX1, (int)gteView1);
    gteDepth = (int)gteViewDepth1;
    return gteDepth;
}

/* WHAT IT DOES: Transforms a point and keeps it as the fourth corner.
 * HOW: The point becomes floats and is transformed twice: to the screen, still before the
 *      division, and into the view for its depth. The depth goes to a place of its own, not to
 *      the one that the storing calls read.
 * Entry: point the point.
 * Exit: its depth, as a whole number. */
/* @implements 0x006670D7 ff7 TransformGteCorner3 */
int TransformGteCorner3(ScratchCorners *point)
{
    gtePointX3 = (float)point->corner0X;
    gtePointY3 = (float)point->corner0Y;
    gtePointZ3 = (float)point->corner0Z;
    TransformPointToClip((int)gteScreenMatrix, (int)&gtePointX3, (int)gteClip3);
    TransformPointDepth((int)gteViewMatrix, (int)&gtePointX3, (int)gteView3);
    gteCorner3Depth = (int)gteViewDepth3;
    return gteCorner3Depth;
}

/* WHAT IT DOES: Transforms the three points of a triangle and keeps them as the first three
 *      corners.
 * HOW: Each point is transformed as by TransformGteCorner0.
 * Entry: point0, point1 and point2 the points.
 * Exit: their average depth, as a whole number. */
/* @implements 0x0066715C ff7 TransformGteTriangle */
int TransformGteTriangle(ScratchCorners *point0, TracedPoint *point1, TracedPoint *point2)
{
    gtePointX0 = (float)point0->corner0X;
    gtePointY0 = (float)point0->corner0Y;
    gtePointZ0 = (float)point0->corner0Z;
    TransformPointToClip((int)gteScreenMatrix, (int)&gtePointX0, (int)&gteClipX0);
    gtePointX1 = (float)point1->x;
    gtePointY1 = (float)point1->y;
    gtePointZ1 = (float)point1->z;
    TransformPointToClip((int)gteScreenMatrix, (int)&gtePointX1, (int)gteClip1);
    gtePointX2 = (float)point2->x;
    gtePointY2 = (float)point2->y;
    gtePointZ2 = (float)point2->z;
    TransformPointToClip((int)gteScreenMatrix, (int)&gtePointX2, (int)gteClip2);
    TransformPointDepth((int)gteViewMatrix, (int)&gtePointX0, (int)gteView0);
    TransformPointDepth((int)gteViewMatrix, (int)&gtePointX1, (int)gteView1);
    TransformPointDepth((int)gteViewMatrix, (int)&gtePointX2, (int)gteView2);
    gteDepth = (int)((gteViewDepth0 + gteViewDepth1 + gteViewDepth2) * 0.33333334f);
    return gteDepth;
}

/* WHAT IT DOES: Transforms the four points of a quad and keeps them as the four corners.
 * HOW: Each point is transformed as by TransformGteCorner0.
 * Entry: point0 to point3 the points.
 * Exit: their average depth, as a whole number. */
/* @implements 0x006672BF ff7 TransformGteQuad */
int TransformGteQuad(QuadCorners *point0, SmokeEffectTask *point1, TrailEdge *point2, SmokeEffectTask *point3)
{
    gtePointX0 = (float)point0->corner0X;
    gtePointY0 = (float)point0->corner0Y;
    gtePointZ0 = (float)point0->corner0Z;
    TransformPointToClip((int)gteScreenMatrix, (int)&gtePointX0, (int)&gteClipX0);
    gtePointX1 = (float)point1->state;
    gtePointY1 = (float)point1->frame;
    gtePointZ1 = (float)point1->x;
    TransformPointToClip((int)gteScreenMatrix, (int)&gtePointX1, (int)gteClip1);
    gtePointX2 = (float)point2->point0X;
    gtePointY2 = (float)point2->point0Y;
    gtePointZ2 = (float)point2->point0Z;
    TransformPointToClip((int)gteScreenMatrix, (int)&gtePointX2, (int)gteClip2);
    gtePointX3 = (float)point3->state;
    gtePointY3 = (float)point3->frame;
    gtePointZ3 = (float)point3->x;
    TransformPointToClip((int)gteScreenMatrix, (int)&gtePointX3, (int)gteClip3);
    TransformPointDepth((int)gteViewMatrix, (int)&gtePointX0, (int)gteView0);
    TransformPointDepth((int)gteViewMatrix, (int)&gtePointX1, (int)gteView1);
    TransformPointDepth((int)gteViewMatrix, (int)&gtePointX2, (int)gteView2);
    TransformPointDepth((int)gteViewMatrix, (int)&gtePointX3, (int)gteView3);
    gteDepth = (int)((gteViewDepth0 + gteViewDepth1 + gteViewDepth2 + gteViewDepth3) * 0.25);
    return gteDepth;
}

/* WHAT IT DOES: Notes the point for the next transformation.
 * HOW: Keeps its address, not its numbers.
 * Entry: point the point.
 * Exit: nothing. */
/* @implements 0x0066748E ff7 GteLoadVertex0 */
void GteLoadVertex0(ScratchCorners *point)
{
    gteVertex0 = point;
}

/* WHAT IT DOES: Notes the three points for the next transformation.
 * HOW: Keeps their addresses, not their numbers.
 * Entry: the points.
 * Exit: nothing. */
/* @implements 0x0066749B ff7 GteLoadVertices */
void GteLoadVertices(ScratchCorners *point0, TracedPoint *point1, TracedPoint *point2)
{
    gteVertex0 = point0;
    gteVertex1 = point1;
    gteVertex2 = point2;
}

/* WHAT IT DOES: Transforms the noted point.
 * HOW: Calls TransformGteCorner0; its answer stays for GteStoreVertexDepth.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006674BA ff7 GteTransformVertex */
void GteTransformVertex(void)
{
    TransformGteCorner0(gteVertex0);
}

/* WHAT IT DOES: Transforms the three noted points.
 * HOW: Calls TransformGteTriangle; its answer stays for GteStoreAverageDepth.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006674CD ff7 GteTransformTriangle */
void GteTransformTriangle(void)
{
    TransformGteTriangle(gteVertex0, gteVertex1, gteVertex2);
}

/* WHAT IT DOES: Notes the fourth point of a quad.
 * HOW: Keeps its address, not its numbers.
 * Entry: point the point.
 * Exit: nothing. */
/* @implements 0x006674EE ff7 GteLoadVertex3 */
void GteLoadVertex3(ScratchCorners *point)
{
    gteVertex3 = point;
}

/* WHAT IT DOES: Transforms the noted fourth point.
 * HOW: Calls TransformGteCorner3.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006674FB ff7 GteTransformVertex3 */
void GteTransformVertex3(void)
{
    TransformGteCorner3(gteVertex3);
}

/* WHAT IT DOES: Gives the flag of the geometry unit, which is always 0 here.
 * HOW: Writes 0: no error is ever reported.
 * Entry: flag takes the number.
 * Exit: nothing. */
/* @implements 0x0066750E ff7 GteStoreFlag */
void GteStoreFlag(int *flag)
{
    *flag = 0;
}

/* WHAT IT DOES: Gives a quarter of the depth of the last transformed point.
 * HOW: Reads the depth and divides it by 4.
 * Entry: depth takes the number.
 * Exit: nothing. */
/* @implements 0x0066751C ff7 GteStoreVertexDepth */
void GteStoreVertexDepth(int *depth)
{
    *depth = gteDepth >> 2;
}

/* WHAT IT DOES: Gives a quarter of the average depth of the last transformed triangle.
 * HOW: The same code as GteStoreVertexDepth.
 * Entry: depth takes the number.
 * Exit: nothing. */
/* @implements 0x0066752E ff7 GteStoreAverageDepth */
void GteStoreAverageDepth(int *depth)
{
    *depth = gteDepth >> 2;
}

/* WHAT IT DOES: Says on which side a triangle is seen; the answer is always 1, the front.
 * HOW: Writes 1: back faces are not sorted out here.
 * Entry: facing takes the number.
 * Exit: nothing. */
/* @implements 0x00667540 ff7 GteStoreFacing */
void GteStoreFacing(int *facing)
{
    *facing = 1;
}

/* WHAT IT DOES: Notes how far the next colour is faded.
 * HOW: Stores the number for GteFadeColour.
 * Entry: share the share of the far colour, 4096 for all of it.
 * Exit: nothing. */
/* @implements 0x0066754E ff7 GteLoadDepthFactor */
void GteLoadDepthFactor(int share)
{
    gteFadeShare = share;
}

/* WHAT IT DOES: Notes the colour that is faded next.
 * HOW: Copies its three bytes.
 * Entry: colour the colour.
 * Exit: nothing. */
/* @implements 0x0066755B ff7 GteLoadColour */
void GteLoadColour(PsxColourInput *colour)
{
    gteRed = colour->red;
    gteGreen = colour->green;
    gteBlue = colour->blue;
}

/* WHAT IT DOES: Gives the colour that was noted or faded last.
 * HOW: Copies its three bytes.
 * Entry: colour takes the bytes.
 * Exit: nothing. */
/* @implements 0x00667582 ff7 GteStoreColour */
void GteStoreColour(PsxColourOutput *colour)
{
    colour->red = gteRed;
    colour->green = gteGreen;
    colour->blue = gteBlue;
}

/* WHAT IT DOES: Fades the noted colour towards the far colour.
 * HOW: PsxDpqColour mixes them by the noted share.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006675A9 ff7 GteFadeColour */
void GteFadeColour(void)
{
    PsxDpqColour((ColourBytes *)&gteRed, gteFadeShare, (ColourBytes *)&gteRed);
}

/* WHAT IT DOES: Turns the noted point by the present matrix.
 * HOW: PsxApplyRotMatrix does the work; the result stays for GteStoreVector.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006675C6 ff7 GteRotateVertex */
void GteRotateVertex(void)
{
    PsxApplyRotMatrix((EffectScratchVector *)gteVertex0, (EffectScratchWork *)&gteVectorX);
}

/* WHAT IT DOES: Gives the last turned vector.
 * HOW: Copies its three whole numbers.
 * Entry: vector takes the numbers.
 * Exit: nothing. */
/* @implements 0x006675DE ff7 GteStoreVector */
void GteStoreVector(PsxVectorOutput *vector)
{
    vector->x = gteVectorX;
    vector->y = gteVectorY;
    vector->z = gteVectorZ;
}

/* WHAT IT DOES: Transforms a vertex to the first corner and gives a quarter of its depth.
 * HOW: TransformGteCorner0 does the work.
 * Entry: point the point; depthFactor is not used; flag always becomes 0.
 * Exit: a quarter of the depth. */
/* @implements 0x00667605 ff7 PsxTransformCorner0 */
int PsxTransformCorner0(ScratchCorners *point, int depthFactor, int *flag)
{
    int quarterDepth;

    quarterDepth = TransformGteCorner0(point) >> 2;
    *flag = 0;
    return quarterDepth;
}

/* WHAT IT DOES: Transforms a vertex to the second corner and gives a quarter of its depth.
 * HOW: TransformGteCorner1 does the work.
 * Entry: point the point; depthFactor is not used; flag always becomes 0.
 * Exit: a quarter of the depth. */
/* @implements 0x0066762B ff7 PsxTransformCorner1 */
int PsxTransformCorner1(EffectScratchVector *point, int depthFactor, int *flag)
{
    int quarterDepth;

    quarterDepth = TransformGteCorner1(point) >> 2;
    *flag = 0;
    return quarterDepth;
}

/* WHAT IT DOES: Transforms the corners of a triangle and gives a quarter of their average
 *      depth.
 * HOW: TransformGteTriangle does the work. The places stay for the primitive that is drawn
 *      next.
 * Entry: point0 to point2 the points; depthFactor is not used; flag always becomes 0.
 * Exit: a quarter of the average depth. */
/* @implements 0x00667651 ff7 PsxRotAverage3 */
int PsxRotAverage3(ScratchCorners *point0, TracedPoint *point1, TracedPoint *point2, int depthFactor, int *flag)
{
    int quarterDepth;

    quarterDepth = TransformGteTriangle(point0, point1, point2) >> 2;
    *flag = 0;
    return quarterDepth;
}

/* WHAT IT DOES: Transforms the corners of a quad and gives a quarter of their average depth.
 * HOW: TransformGteQuad does the work. The places stay for the primitive that is drawn next.
 * Entry: point0 to point3 the points; depthFactor is not used; flag always becomes 0.
 * Exit: a quarter of the average depth. */
/* @implements 0x0066767F ff7 PsxRotAverage4 */
DrawingList *PsxRotAverage4(QuadCorners *point0, SmokeEffectTask *point1, TrailEdge *point2, SmokeEffectTask *point3, int depthFactor, int *flag)
{
    DrawingList *quarterDepth;

    quarterDepth = (DrawingList *)(TransformGteQuad(point0, point1, point2, point3) >> 2);
    *flag = 0;
    return quarterDepth;
}

/* WHAT IT DOES: Packs a place on the screen into one word.
 * HOW: The column goes in the low half and the row in the high half. A point behind the camera
 *      gives 0.
 * Entry: x and y the place; rhw one divided by the distance; target takes the word.
 * Exit: nothing. */
/* @implements 0x006676B1 ff7 PackScreenPoint */
void PackScreenPoint(float x, float y, float rhw, int *target)
{
    if (rhw > 0.0f) {
        *target = (int)x & 0xffff | (int)y << 16;
    } else {
        *target = 0;
    }
}

/* WHAT IT DOES: Transforms the corners of a triangle and gives a quarter of their average
 *      depth, with their places on the screen.
 * HOW: TransformGteTriangle does the work; then each corner is divided and PackScreenPoint
 *      stores its place.
 * Entry: point0 to point2 the points; screen0 to screen2 take the places, two shorts each;
 *        depthFactor is not used; flag always becomes 0.
 * Exit: a quarter of the average depth. */
/* @implements 0x006676F5 ff7 PsxRotAverage3ToScreen */
int PsxRotAverage3ToScreen(ScratchCorners *point0, TracedPoint *point1, TracedPoint *point2, int *screen0, int *screen1, int *screen2, int depthFactor, int *flag)
{
    int quarterDepth;

    quarterDepth = TransformGteTriangle(point0, point1, point2) >> 2;
    ProjectPoint((ClipPoint *)&gteClipX0, (ScreenPoint *)&gteScreenX0);
    ((int (*)(int, int, int, int))PackScreenPoint)(gteScreenX0, gteScreenY0, gteScreenRhw0, (int)screen0);
    ProjectPoint((ClipPoint *)gteClip1, (ScreenPoint *)&gteScreenX1);
    ((int (*)(int, int, int, int))PackScreenPoint)(gteScreenX1, gteScreenY1, gteScreenRhw1, (int)screen1);
    ProjectPoint((ClipPoint *)gteClip2, (ScreenPoint *)&gteScreenX2);
    ((int (*)(int, int, int, int))PackScreenPoint)(gteScreenX2, gteScreenY2, gteScreenRhw2, (int)screen2);
    *flag = 0;
    return quarterDepth;
}

/* WHAT IT DOES: Transforms the corners of a quad and gives a quarter of their average depth,
 *      with their places on the screen.
 * HOW: TransformGteQuad does the work; then each corner is divided and PackScreenPoint stores
 *      its place.
 * Entry: point0 to point3 the points; screen0 to screen3 take the places, two shorts each;
 *        depthFactor is not used; flag always becomes 0.
 * Exit: a quarter of the average depth. */
/* @implements 0x006677B9 ff7 PsxRotAverage4ToScreen */
int PsxRotAverage4ToScreen(QuadCorners *point0, SmokeEffectTask *point1, TrailEdge *point2, SmokeEffectTask *point3, int *screen0, int *screen1, int *screen2, int *screen3, int depthFactor, int *flag)
{
    int quarterDepth;

    quarterDepth = TransformGteQuad(point0, point1, point2, point3) >> 2;
    ProjectPoint((ClipPoint *)&gteClipX0, (ScreenPoint *)&gteScreenX0);
    ((int (*)(int, int, int, int))PackScreenPoint)(gteScreenX0, gteScreenY0, gteScreenRhw0, (int)screen0);
    ProjectPoint((ClipPoint *)gteClip1, (ScreenPoint *)&gteScreenX1);
    ((int (*)(int, int, int, int))PackScreenPoint)(gteScreenX1, gteScreenY1, gteScreenRhw1, (int)screen1);
    ProjectPoint((ClipPoint *)gteClip2, (ScreenPoint *)&gteScreenX2);
    ((int (*)(int, int, int, int))PackScreenPoint)(gteScreenX2, gteScreenY2, gteScreenRhw2, (int)screen2);
    ProjectPoint((ClipPoint *)gteClip3, (ScreenPoint *)&gteScreenX3);
    ((int (*)(int, int, int, int))PackScreenPoint)(gteScreenX3, gteScreenY3, gteScreenRhw3, (int)screen3);
    *flag = 0;
    return quarterDepth;
}

/* WHAT IT DOES: Transforms the corners of a triangle and gives a quarter of their average
 *      depth.
 * HOW: The same code as PsxRotAverage3.
 * Entry: point0 to point2 the points; depthFactor is not used; flag always becomes 0.
 * Exit: a quarter of the average depth. */
/* @implements 0x006678B3 ff7 PsxRotAverage3Again */
DrawingList *PsxRotAverage3Again(ScratchCorners *point0, TracedPoint *point1, TracedPoint *point2, int depthFactor, int *flag)
{
    DrawingList *quarterDepth;

    quarterDepth = (DrawingList *)(TransformGteTriangle(point0, point1, point2) >> 2);
    *flag = 0;
    return quarterDepth;
}

/* WHAT IT DOES: Transforms the corners of a triangle and gives a quarter of their average
 *      depth, with their places on the screen.
 * HOW: The same code as PsxRotAverage3ToScreen.
 * Entry: point0 to point2 the points; screen0 to screen2 take the places, two shorts each;
 *        depthFactor is not used; flag always becomes 0.
 * Exit: a quarter of the average depth. */
/* @implements 0x006678E1 ff7 PsxRotAverage3ToScreenAgain */
int PsxRotAverage3ToScreenAgain(ScratchCorners *point0, TracedPoint *point1, TracedPoint *point2, int *screen0, int *screen1, int *screen2, int depthFactor, int *flag)
{
    int quarterDepth;

    quarterDepth = TransformGteTriangle(point0, point1, point2) >> 2;
    ProjectPoint((ClipPoint *)&gteClipX0, (ScreenPoint *)&gteScreenX0);
    ((int (*)(int, int, int, int))PackScreenPoint)(gteScreenX0, gteScreenY0, gteScreenRhw0, (int)screen0);
    ProjectPoint((ClipPoint *)gteClip1, (ScreenPoint *)&gteScreenX1);
    ((int (*)(int, int, int, int))PackScreenPoint)(gteScreenX1, gteScreenY1, gteScreenRhw1, (int)screen1);
    ProjectPoint((ClipPoint *)gteClip2, (ScreenPoint *)&gteScreenX2);
    ((int (*)(int, int, int, int))PackScreenPoint)(gteScreenX2, gteScreenY2, gteScreenRhw2, (int)screen2);
    *flag = 0;
    return quarterDepth;
}

/* WHAT IT DOES: Transforms the corners of a quad and gives a quarter of their average depth.
 * HOW: The same code as PsxRotAverage4.
 * Entry: point0 to point3 the points; depthFactor is not used; flag always becomes 0.
 * Exit: a quarter of the average depth. */
/* @implements 0x006679A5 ff7 PsxRotAverage4Again */
int PsxRotAverage4Again(QuadCorners *point0, SmokeEffectTask *point1, TrailEdge *point2, SmokeEffectTask *point3, int depthFactor, int *flag)
{
    int quarterDepth;

    quarterDepth = TransformGteQuad(point0, point1, point2, point3) >> 2;
    *flag = 0;
    return quarterDepth;
}

/* WHAT IT DOES: Transforms the corners of a quad and gives a quarter of their average depth,
 *      with their places on the screen.
 * HOW: The same code as PsxRotAverage4ToScreen.
 * Entry: point0 to point3 the points; screen0 to screen3 take the places, two shorts each;
 *        depthFactor is not used; flag always becomes 0.
 * Exit: a quarter of the average depth. */
/* @implements 0x006679D7 ff7 PsxRotAverage4ToScreenAgain */
int PsxRotAverage4ToScreenAgain(QuadCorners *point0, SmokeEffectTask *point1, TrailEdge *point2, SmokeEffectTask *point3, int *screen0, int *screen1, int *screen2, int *screen3, int depthFactor, int *flag)
{
    int quarterDepth;

    quarterDepth = TransformGteQuad(point0, point1, point2, point3) >> 2;
    ProjectPoint((ClipPoint *)&gteClipX0, (ScreenPoint *)&gteScreenX0);
    ((int (*)(int, int, int, int))PackScreenPoint)(gteScreenX0, gteScreenY0, gteScreenRhw0, (int)screen0);
    ProjectPoint((ClipPoint *)gteClip1, (ScreenPoint *)&gteScreenX1);
    ((int (*)(int, int, int, int))PackScreenPoint)(gteScreenX1, gteScreenY1, gteScreenRhw1, (int)screen1);
    ProjectPoint((ClipPoint *)gteClip2, (ScreenPoint *)&gteScreenX2);
    ((int (*)(int, int, int, int))PackScreenPoint)(gteScreenX2, gteScreenY2, gteScreenRhw2, (int)screen2);
    ProjectPoint((ClipPoint *)gteClip3, (ScreenPoint *)&gteScreenX3);
    ((int (*)(int, int, int, int))PackScreenPoint)(gteScreenX3, gteScreenY3, gteScreenRhw3, (int)screen3);
    *flag = 0;
    return quarterDepth;
}

/* WHAT IT DOES: Adds a line with one colour to a sprite from corners that are not yet divided.
 * HOW: Each corner is divided by its fourth number, which also gives the depth and one divided
 *      by the distance. Nothing is added when a corner lies behind the camera or there is no
 *      more room.
 * Entry: colour the colour, blue first with alpha; clip0 to clip1 the transformed corners; list
 *        the sprite.
 * Exit: nothing. */
/* @implements 0x00667AD1 ff7 AddProjectedFlatLine */
void AddProjectedFlatLine(int colourArg, ClipPoint *clip0, ClipPoint *clip1, DrawingList *list)
{
    ScreenVertex *vertex1;
    float myRhw1;
    ScreenVertex *vertex0;
    float theRhw0;

    if (clip0->w > 0.0 && (clip1->w > 0.0 && ReserveSpriteLines(1, list))) {
        theRhw0 = 1.0f / clip0->w;
        vertex0 = list->currentVertices;
        vertex0->x = clip0->x * theRhw0;
        vertex0->y = clip0->y * theRhw0;
        *(float *)&vertex0->z = clip0->z * theRhw0;
        vertex0->rhw = *(int *)&theRhw0;
        vertex0->colour = colourArg;
        myRhw1 = 1.0f / clip1->w;
        vertex1 = list->currentVertices + 1;
        vertex1->x = clip1->x * myRhw1;
        vertex1->y = clip1->y * myRhw1;
        *(float *)&vertex1->z = clip1->z * myRhw1;
        vertex1->rhw = *(int *)&myRhw1;
        vertex1->colour = colourArg;
    }
}

/* WHAT IT DOES: Adds a line with one colour to a sprite from places on the screen.
 * HOW: The places are taken as they are and all corners share the depth.
 * Entry: colour the colour, blue first with alpha; the places of the corners; depth and rhw,
 *        one divided by the distance, as the bits of floats; list the sprite.
 * Exit: nothing. */
/* @implements 0x00667BCC ff7 AddFlatScreenLine */
void AddFlatScreenLine(int colourArg, float x0, float y0, float x1, float y1, int depth, int rhwArg, DrawingList *list)
{
    ScreenVertex *vertex1;
    ScreenVertex *vertex0;

    if (ReserveSpriteLines(1, list)) {
        vertex0 = list->currentVertices;
        *(int *)&vertex0->x = *(int *)&x0;
        *(int *)&vertex0->y = *(int *)&y0;
        vertex0->z = depth;
        vertex0->rhw = rhwArg;
        vertex0->colour = colourArg;
        vertex1 = list->currentVertices + 1;
        *(int *)&vertex1->x = *(int *)&x1;
        *(int *)&vertex1->y = *(int *)&y1;
        vertex1->z = depth;
        vertex1->rhw = rhwArg;
        vertex1->colour = colourArg;
    }
}

/* WHAT IT DOES: Adds a line with a colour for each end to a sprite from corners that are not
 *      yet divided.
 * HOW: Each corner is divided by its fourth number, which also gives the depth and one divided
 *      by the distance. Nothing is added when a corner lies behind the camera or there is no
 *      more room.
 * Entry: colour0 to colour1 the colours, blue first with alpha; clip0 to clip1 the transformed
 *        corners; list the sprite.
 * Exit: nothing. */
/* @implements 0x00667C55 ff7 AddProjectedShadedLine */
void AddProjectedShadedLine(int colour0, int colour1, ClipPoint *clip0, ClipPoint *clip1, DrawingList *list)
{
    ScreenVertex *vertex1;
    float myRhw1;
    ScreenVertex *vertex0;
    float theRhw0;

    if (clip0->w > 0.0 && (clip1->w > 0.0 && ReserveSpriteLines(1, list))) {
        theRhw0 = 1.0f / clip0->w;
        vertex0 = list->currentVertices;
        vertex0->x = clip0->x * theRhw0;
        vertex0->y = clip0->y * theRhw0;
        *(float *)&vertex0->z = clip0->z * theRhw0;
        vertex0->rhw = *(int *)&theRhw0;
        vertex0->colour = colour0;
        myRhw1 = 1.0f / clip1->w;
        vertex1 = list->currentVertices + 1;
        vertex1->x = clip1->x * myRhw1;
        vertex1->y = clip1->y * myRhw1;
        *(float *)&vertex1->z = clip1->z * myRhw1;
        vertex1->rhw = *(int *)&myRhw1;
        vertex1->colour = colour1;
    }
}

/* WHAT IT DOES: Adds a line with a colour for each end to a sprite from places on the screen.
 * HOW: The places are taken as they are and all corners share the depth.
 * Entry: colour0 to colour1 the colours, blue first with alpha; the places of the corners;
 *        depth and rhw, one divided by the distance, as the bits of floats; list the sprite.
 * Exit: nothing. */
/* @implements 0x00667D50 ff7 AddShadedScreenLine */
void AddShadedScreenLine(int colour0, int colour1, float x0, float y0, float x1, float y1, int depth, int rhwArg, DrawingList *list)
{
    ScreenVertex *vertex1;
    ScreenVertex *vertex0;

    if (ReserveSpriteLines(1, list)) {
        vertex0 = list->currentVertices;
        *(int *)&vertex0->x = *(int *)&x0;
        *(int *)&vertex0->y = *(int *)&y0;
        vertex0->z = depth;
        vertex0->rhw = rhwArg;
        vertex0->colour = colour0;
        vertex1 = list->currentVertices + 1;
        *(int *)&vertex1->x = *(int *)&x1;
        *(int *)&vertex1->y = *(int *)&y1;
        vertex1->z = depth;
        vertex1->rhw = rhwArg;
        vertex1->colour = colour1;
    }
}

/* WHAT IT DOES: Adds two joined lines with a colour for each point to a sprite from corners
 *      that are not yet divided.
 * HOW: Each corner is divided by its fourth number, which also gives the depth and one divided
 *      by the distance. Nothing is added when a corner lies behind the camera or there is no
 *      more room. The point in the middle is written twice, so that four vertices make the two
 *      lines.
 * Entry: colour0 to colour2 the colours, blue first with alpha; clip0 to clip2 the transformed
 *        corners; list the sprite.
 * Exit: nothing. */
/* @implements 0x00667DD9 ff7 AddProjectedShadedLinePair */
void AddProjectedShadedLinePair(int colour0, int colour1, int colour2, ClipPoint *clip0, ClipPoint *clip1, ClipPoint *clip2, DrawingList *list)
{
    ScreenVertex *vertex3;
    float myRhw3;
    ScreenVertex *vertex2;
    float myRhw2;
    ScreenVertex *vertex1;
    float myRhw1;
    ScreenVertex *vertex0;
    float theRhw0;

    if (clip0->w > 0.0 && (clip1->w > 0.0 && (clip2->w > 0.0 && ReserveSpriteLines(2, list)))) {
        theRhw0 = 1.0f / clip0->w;
        vertex0 = list->currentVertices;
        vertex0->x = clip0->x * theRhw0;
        vertex0->y = clip0->y * theRhw0;
        *(float *)&vertex0->z = clip0->z * theRhw0;
        vertex0->rhw = *(int *)&theRhw0;
        vertex0->colour = colour0;
        myRhw1 = 1.0f / clip1->w;
        vertex1 = list->currentVertices + 1;
        vertex1->x = clip1->x * myRhw1;
        vertex1->y = clip1->y * myRhw1;
        *(float *)&vertex1->z = clip1->z * myRhw1;
        vertex1->rhw = *(int *)&myRhw1;
        vertex1->colour = colour1;
        myRhw2 = 1.0f / clip1->w;
        vertex2 = list->currentVertices + 2;
        vertex2->x = clip1->x * myRhw2;
        vertex2->y = clip1->y * myRhw2;
        *(float *)&vertex2->z = clip1->z * myRhw2;
        vertex2->rhw = *(int *)&myRhw2;
        vertex2->colour = colour1;
        myRhw3 = 1.0f / clip2->w;
        vertex3 = list->currentVertices + 3;
        vertex3->x = clip2->x * myRhw3;
        vertex3->y = clip2->y * myRhw3;
        *(float *)&vertex3->z = clip2->z * myRhw3;
        vertex3->rhw = *(int *)&myRhw3;
        vertex3->colour = colour2;
    }
}

/* WHAT IT DOES: Adds two joined lines with a colour for each point to a sprite from places on
 *      the screen.
 * HOW: The places are taken as they are and all corners share the depth. The point in the
 *      middle is written twice, so that four vertices make the two lines.
 * Entry: colour0 to colour2 the colours, blue first with alpha; the places of the corners;
 *        depth and rhw, one divided by the distance, as the bits of floats; list the sprite.
 * Exit: nothing. */
/* @implements 0x00667F9B ff7 AddShadedScreenLinePair */
void AddShadedScreenLinePair(int colour0, int colour1, int colour2, float x0, float y0, float x1, float y1, float x2, float y2, int depth, int rhwArg, DrawingList *list)
{
    ScreenVertex *vertex3;
    ScreenVertex *vertex2;
    ScreenVertex *vertex1;
    ScreenVertex *vertex0;

    if (ReserveSpriteLines(2, list)) {
        vertex0 = list->currentVertices;
        *(int *)&vertex0->x = *(int *)&x0;
        *(int *)&vertex0->y = *(int *)&y0;
        vertex0->z = depth;
        vertex0->rhw = rhwArg;
        vertex0->colour = colour0;
        vertex1 = list->currentVertices + 1;
        *(int *)&vertex1->x = *(int *)&x1;
        *(int *)&vertex1->y = *(int *)&y1;
        vertex1->z = depth;
        vertex1->rhw = rhwArg;
        vertex1->colour = colour1;
        vertex2 = list->currentVertices + 2;
        *(int *)&vertex2->x = *(int *)&x1;
        *(int *)&vertex2->y = *(int *)&y1;
        vertex2->z = depth;
        vertex2->rhw = rhwArg;
        vertex2->colour = colour1;
        vertex3 = list->currentVertices + 3;
        *(int *)&vertex3->x = *(int *)&x2;
        *(int *)&vertex3->y = *(int *)&y2;
        vertex3->z = depth;
        vertex3->rhw = rhwArg;
        vertex3->colour = colour2;
    }
}

/* WHAT IT DOES: Adds a triangle with one colour to a sprite from corners that are not yet
 *      divided.
 * HOW: Each corner is divided by its fourth number, which also gives the depth and one divided
 *      by the distance. Nothing is added when a corner lies behind the camera or there is no
 *      more room.
 * Entry: colour the colour, blue first with alpha; clip0 to clip2 the transformed corners; list
 *        the sprite.
 * Exit: nothing. */
/* @implements 0x00668098 ff7 AddProjectedFlatTriangle */
void AddProjectedFlatTriangle(int colourArg, ClipPoint *clip0, ClipPoint *clip1, ClipPoint *clip2, DrawingList *list)
{
    ScreenVertex *vertex2;
    float myRhw2;
    ScreenVertex *vertex1;
    float myRhw1;
    ScreenVertex *vertex0;
    float theRhw0;

    if (clip0->w > 0.0 && (clip1->w > 0.0 && (clip2->w > 0.0 && ReserveSpritePrimitives(1, list)))) {
        theRhw0 = 1.0f / clip0->w;
        vertex0 = list->currentVertices;
        vertex0->x = clip0->x * theRhw0;
        vertex0->y = clip0->y * theRhw0;
        *(float *)&vertex0->z = clip0->z * theRhw0;
        vertex0->rhw = *(int *)&theRhw0;
        vertex0->colour = colourArg;
        myRhw1 = 1.0f / clip1->w;
        vertex1 = list->currentVertices + 1;
        vertex1->x = clip1->x * myRhw1;
        vertex1->y = clip1->y * myRhw1;
        *(float *)&vertex1->z = clip1->z * myRhw1;
        vertex1->rhw = *(int *)&myRhw1;
        vertex1->colour = colourArg;
        myRhw2 = 1.0f / clip2->w;
        vertex2 = list->currentVertices + 2;
        vertex2->x = clip2->x * myRhw2;
        vertex2->y = clip2->y * myRhw2;
        *(float *)&vertex2->z = clip2->z * myRhw2;
        vertex2->rhw = *(int *)&myRhw2;
        vertex2->colour = colourArg;
    }
}

/* WHAT IT DOES: Adds a quad with one colour to a sprite from corners that are not yet divided.
 * HOW: Each corner is divided by its fourth number, which also gives the depth and one divided
 *      by the distance. Nothing is added when a corner lies behind the camera or there is no
 *      more room.
 * Entry: colour the colour, blue first with alpha; clip0 to clip3 the transformed corners; list
 *        the sprite.
 * Exit: nothing. */
/* @implements 0x00668202 ff7 AddProjectedFlatQuad */
void AddProjectedFlatQuad(int colourArg, ClipPoint *clip0, ClipPoint *clip1, ClipPoint *clip2, ClipPoint *clip3, DrawingList *list)
{
    ScreenVertex *vertex3;
    float myRhw3;
    ScreenVertex *vertex2;
    float myRhw2;
    ScreenVertex *vertex1;
    float myRhw1;
    ScreenVertex *vertex0;
    float theRhw0;

    if (clip0->w > 0.0 && (clip1->w > 0.0 && (clip2->w > 0.0 && (clip3->w > 0.0 && ReserveSpritePrimitives(1, list))))) {
        theRhw0 = 1.0f / clip0->w;
        vertex0 = list->currentVertices;
        vertex0->x = clip0->x * theRhw0;
        vertex0->y = clip0->y * theRhw0;
        *(float *)&vertex0->z = clip0->z * theRhw0;
        vertex0->rhw = *(int *)&theRhw0;
        vertex0->colour = colourArg;
        myRhw1 = 1.0f / clip1->w;
        vertex1 = list->currentVertices + 1;
        vertex1->x = clip1->x * myRhw1;
        vertex1->y = clip1->y * myRhw1;
        *(float *)&vertex1->z = clip1->z * myRhw1;
        vertex1->rhw = *(int *)&myRhw1;
        vertex1->colour = colourArg;
        myRhw2 = 1.0f / clip2->w;
        vertex2 = list->currentVertices + 2;
        vertex2->x = clip2->x * myRhw2;
        vertex2->y = clip2->y * myRhw2;
        *(float *)&vertex2->z = clip2->z * myRhw2;
        vertex2->rhw = *(int *)&myRhw2;
        vertex2->colour = colourArg;
        myRhw3 = 1.0f / clip3->w;
        vertex3 = list->currentVertices + 3;
        vertex3->x = clip3->x * myRhw3;
        vertex3->y = clip3->y * myRhw3;
        *(float *)&vertex3->z = clip3->z * myRhw3;
        vertex3->rhw = *(int *)&myRhw3;
        vertex3->colour = colourArg;
    }
}

/* WHAT IT DOES: Adds a triangle with one colour to a sprite from places on the screen.
 * HOW: The places are taken as they are and all corners share the depth.
 * Entry: colour the colour, blue first with alpha; the places of the corners; depth and rhw,
 *        one divided by the distance, as the bits of floats; list the sprite.
 * Exit: nothing. */
/* @implements 0x006683DB ff7 AddFlatScreenTriangle */
void AddFlatScreenTriangle(int colourArg, float x0, float y0, float x1, float y1, float x2, float y2, int depth, int rhwArg, DrawingList *list)
{
    ScreenVertex *vertex2;
    ScreenVertex *vertex1;
    ScreenVertex *vertex0;

    if (ReserveSpritePrimitives(1, list)) {
        vertex0 = list->currentVertices;
        *(int *)&vertex0->x = *(int *)&x0;
        *(int *)&vertex0->y = *(int *)&y0;
        vertex0->z = depth;
        vertex0->rhw = rhwArg;
        vertex0->colour = colourArg;
        vertex1 = list->currentVertices + 1;
        *(int *)&vertex1->x = *(int *)&x1;
        *(int *)&vertex1->y = *(int *)&y1;
        vertex1->z = depth;
        vertex1->rhw = rhwArg;
        vertex1->colour = colourArg;
        vertex2 = list->currentVertices + 2;
        *(int *)&vertex2->x = *(int *)&x2;
        *(int *)&vertex2->y = *(int *)&y2;
        vertex2->z = depth;
        vertex2->rhw = rhwArg;
        vertex2->colour = colourArg;
    }
}

/* WHAT IT DOES: Adds a quad with one colour to a sprite from places on the screen.
 * HOW: The places are taken as they are and all corners share the depth.
 * Entry: colour the colour, blue first with alpha; the places of the corners; depth and rhw,
 *        one divided by the distance, as the bits of floats; list the sprite.
 * Exit: nothing. */
/* @implements 0x006684A0 ff7 AddFlatScreenQuad */
void AddFlatScreenQuad(int colourArg, float x0, float y0, float x1, float y1, float x2, float y2, float x3, float y3, int depth, int rhwArg, DrawingList *list)
{
    ScreenVertex *vertex3;
    ScreenVertex *vertex2;
    ScreenVertex *vertex1;
    ScreenVertex *vertex0;

    if (ReserveSpritePrimitives(1, list)) {
        vertex0 = list->currentVertices;
        *(int *)&vertex0->x = *(int *)&x0;
        *(int *)&vertex0->y = *(int *)&y0;
        vertex0->z = depth;
        vertex0->rhw = rhwArg;
        vertex0->colour = colourArg;
        vertex1 = list->currentVertices + 1;
        *(int *)&vertex1->x = *(int *)&x1;
        *(int *)&vertex1->y = *(int *)&y1;
        vertex1->z = depth;
        vertex1->rhw = rhwArg;
        vertex1->colour = colourArg;
        vertex2 = list->currentVertices + 2;
        *(int *)&vertex2->x = *(int *)&x2;
        *(int *)&vertex2->y = *(int *)&y2;
        vertex2->z = depth;
        vertex2->rhw = rhwArg;
        vertex2->colour = colourArg;
        vertex3 = list->currentVertices + 3;
        *(int *)&vertex3->x = *(int *)&x3;
        *(int *)&vertex3->y = *(int *)&y3;
        vertex3->z = depth;
        vertex3->rhw = rhwArg;
        vertex3->colour = colourArg;
    }
}

/* WHAT IT DOES: Adds a triangle with a colour for each corner to a sprite from corners that are
 *      not yet divided.
 * HOW: Each corner is divided by its fourth number, which also gives the depth and one divided
 *      by the distance. Nothing is added when a corner lies behind the camera or there is no
 *      more room.
 * Entry: colour0 to colour2 the colours, blue first with alpha; clip0 to clip2 the transformed
 *        corners; list the sprite.
 * Exit: nothing. */
/* @implements 0x0066859D ff7 AddProjectedShadedTriangle */
void AddProjectedShadedTriangle(int colour0, int colour1, int colour2, ClipPoint *clip0, ClipPoint *clip1, ClipPoint *clip2, DrawingList *list)
{
    ScreenVertex *vertex2;
    float myRhw2;
    ScreenVertex *vertex1;
    float myRhw1;
    ScreenVertex *vertex0;
    float theRhw0;

    if (clip0->w > 0.0 && (clip1->w > 0.0 && (clip2->w > 0.0 && ReserveSpritePrimitives(1, list)))) {
        theRhw0 = 1.0f / clip0->w;
        vertex0 = list->currentVertices;
        vertex0->x = clip0->x * theRhw0;
        vertex0->y = clip0->y * theRhw0;
        *(float *)&vertex0->z = clip0->z * theRhw0;
        vertex0->rhw = *(int *)&theRhw0;
        vertex0->colour = colour0;
        myRhw1 = 1.0f / clip1->w;
        vertex1 = list->currentVertices + 1;
        vertex1->x = clip1->x * myRhw1;
        vertex1->y = clip1->y * myRhw1;
        *(float *)&vertex1->z = clip1->z * myRhw1;
        vertex1->rhw = *(int *)&myRhw1;
        vertex1->colour = colour1;
        myRhw2 = 1.0f / clip2->w;
        vertex2 = list->currentVertices + 2;
        vertex2->x = clip2->x * myRhw2;
        vertex2->y = clip2->y * myRhw2;
        *(float *)&vertex2->z = clip2->z * myRhw2;
        vertex2->rhw = *(int *)&myRhw2;
        vertex2->colour = colour2;
    }
}

/* WHAT IT DOES: Adds a quad with a colour for each corner to a sprite from corners that are not
 *      yet divided.
 * HOW: Each corner is divided by its fourth number, which also gives the depth and one divided
 *      by the distance. Nothing is added when a corner lies behind the camera or there is no
 *      more room.
 * Entry: colour0 to colour3 the colours, blue first with alpha; clip0 to clip3 the transformed
 *        corners; list the sprite.
 * Exit: nothing. */
/* @implements 0x00668707 ff7 AddProjectedShadedQuad */
void AddProjectedShadedQuad(int colour0, int colour1, int colour2, int colour3, ClipPoint *clip0, ClipPoint *clip1, ClipPoint *clip2, ClipPoint *clip3, DrawingList *list)
{
    ScreenVertex *vertex3;
    float myRhw3;
    ScreenVertex *vertex2;
    float myRhw2;
    ScreenVertex *vertex1;
    float myRhw1;
    ScreenVertex *vertex0;
    float theRhw0;

    if (clip0->w > 0.0 && (clip1->w > 0.0 && (clip2->w > 0.0 && (clip3->w > 0.0 && ReserveSpritePrimitives(1, list))))) {
        theRhw0 = 1.0f / clip0->w;
        vertex0 = list->currentVertices;
        vertex0->x = clip0->x * theRhw0;
        vertex0->y = clip0->y * theRhw0;
        *(float *)&vertex0->z = clip0->z * theRhw0;
        vertex0->rhw = *(int *)&theRhw0;
        vertex0->colour = colour0;
        myRhw1 = 1.0f / clip1->w;
        vertex1 = list->currentVertices + 1;
        vertex1->x = clip1->x * myRhw1;
        vertex1->y = clip1->y * myRhw1;
        *(float *)&vertex1->z = clip1->z * myRhw1;
        vertex1->rhw = *(int *)&myRhw1;
        vertex1->colour = colour1;
        myRhw2 = 1.0f / clip2->w;
        vertex2 = list->currentVertices + 2;
        vertex2->x = clip2->x * myRhw2;
        vertex2->y = clip2->y * myRhw2;
        *(float *)&vertex2->z = clip2->z * myRhw2;
        vertex2->rhw = *(int *)&myRhw2;
        vertex2->colour = colour2;
        myRhw3 = 1.0f / clip3->w;
        vertex3 = list->currentVertices + 3;
        vertex3->x = clip3->x * myRhw3;
        vertex3->y = clip3->y * myRhw3;
        *(float *)&vertex3->z = clip3->z * myRhw3;
        vertex3->rhw = *(int *)&myRhw3;
        vertex3->colour = colour3;
    }
}

/* WHAT IT DOES: Adds a triangle with a colour for each corner to a sprite from places on the
 *      screen.
 * HOW: The places are taken as they are and all corners share the depth.
 * Entry: colour0 to colour2 the colours, blue first with alpha; the places of the corners;
 *        depth and rhw, one divided by the distance, as the bits of floats; list the sprite.
 * Exit: nothing. */
/* @implements 0x006688E0 ff7 AddShadedScreenTriangle */
void AddShadedScreenTriangle(int colour0, int colour1, int colour2, float x0, float y0, float x1, float y1, float x2, float y2, int depth, int rhwArg, DrawingList *list)
{
    ScreenVertex *vertex2;
    ScreenVertex *vertex1;
    ScreenVertex *vertex0;

    if (ReserveSpritePrimitives(1, list)) {
        vertex0 = list->currentVertices;
        *(int *)&vertex0->x = *(int *)&x0;
        *(int *)&vertex0->y = *(int *)&y0;
        vertex0->z = depth;
        vertex0->rhw = rhwArg;
        vertex0->colour = colour0;
        vertex1 = list->currentVertices + 1;
        *(int *)&vertex1->x = *(int *)&x1;
        *(int *)&vertex1->y = *(int *)&y1;
        vertex1->z = depth;
        vertex1->rhw = rhwArg;
        vertex1->colour = colour1;
        vertex2 = list->currentVertices + 2;
        *(int *)&vertex2->x = *(int *)&x2;
        *(int *)&vertex2->y = *(int *)&y2;
        vertex2->z = depth;
        vertex2->rhw = rhwArg;
        vertex2->colour = colour2;
    }
}

/* WHAT IT DOES: Adds a quad with a colour for each corner to a sprite from places on the
 *      screen.
 * HOW: The places are taken as they are and all corners share the depth.
 * Entry: colour0 to colour3 the colours, blue first with alpha; the places of the corners;
 *        depth and rhw, one divided by the distance, as the bits of floats; list the sprite.
 * Exit: nothing. */
/* @implements 0x006689A5 ff7 AddShadedScreenQuad */
void AddShadedScreenQuad(int colour0, int colour1, int colour2, int colour3, float x0, float y0, float x1, float y1, float x2, float y2, float x3, float y3, int depth, int rhwArg, DrawingList *list)
{
    ScreenVertex *vertex3;
    ScreenVertex *vertex2;
    ScreenVertex *vertex1;
    ScreenVertex *vertex0;

    if (ReserveSpritePrimitives(1, list)) {
        vertex0 = list->currentVertices;
        *(int *)&vertex0->x = *(int *)&x0;
        *(int *)&vertex0->y = *(int *)&y0;
        vertex0->z = depth;
        vertex0->rhw = rhwArg;
        vertex0->colour = colour0;
        vertex1 = list->currentVertices + 1;
        *(int *)&vertex1->x = *(int *)&x1;
        *(int *)&vertex1->y = *(int *)&y1;
        vertex1->z = depth;
        vertex1->rhw = rhwArg;
        vertex1->colour = colour1;
        vertex2 = list->currentVertices + 2;
        *(int *)&vertex2->x = *(int *)&x2;
        *(int *)&vertex2->y = *(int *)&y2;
        vertex2->z = depth;
        vertex2->rhw = rhwArg;
        vertex2->colour = colour2;
        vertex3 = list->currentVertices + 3;
        *(int *)&vertex3->x = *(int *)&x3;
        *(int *)&vertex3->y = *(int *)&y3;
        vertex3->z = depth;
        vertex3->rhw = rhwArg;
        vertex3->colour = colour3;
    }
}

/* WHAT IT DOES: Adds a quad with a colour and a depth for each corner to a sprite from places
 *      on the screen.
 * HOW: The places are taken as they are and each corner has its own depth.
 * Entry: colour0 to colour3 the colours, blue first with alpha; the places of the corners; for
 *        each corner depth and rhw, one divided by the distance, as the bits of floats; list
 *        the sprite.
 * Exit: nothing. */
/* @implements 0x00668AA2 ff7 AddShadedDepthScreenQuad */
void AddShadedDepthScreenQuad(int colour0, int colour1, int colour2, int colour3, float x0, float y0, float x1, float y1, float x2, float y2, float x3, float y3, int depth0, int rhw0, int depth1, int rhw1, int depth2, int rhw2, int depth3, int rhw3, DrawingList *list)
{
    ScreenVertex *vertex3;
    ScreenVertex *vertex2;
    ScreenVertex *vertex1;
    ScreenVertex *vertex0;

    if (ReserveSpritePrimitives(1, list)) {
        vertex0 = list->currentVertices;
        *(int *)&vertex0->x = *(int *)&x0;
        *(int *)&vertex0->y = *(int *)&y0;
        vertex0->z = depth0;
        vertex0->rhw = rhw0;
        vertex0->colour = colour0;
        vertex1 = list->currentVertices + 1;
        *(int *)&vertex1->x = *(int *)&x1;
        *(int *)&vertex1->y = *(int *)&y1;
        vertex1->z = depth1;
        vertex1->rhw = rhw1;
        vertex1->colour = colour1;
        vertex2 = list->currentVertices + 2;
        *(int *)&vertex2->x = *(int *)&x2;
        *(int *)&vertex2->y = *(int *)&y2;
        vertex2->z = depth2;
        vertex2->rhw = rhw2;
        vertex2->colour = colour2;
        vertex3 = list->currentVertices + 3;
        *(int *)&vertex3->x = *(int *)&x3;
        *(int *)&vertex3->y = *(int *)&y3;
        vertex3->z = depth3;
        vertex3->rhw = rhw3;
        vertex3->colour = colour3;
    }
}

/* WHAT IT DOES: Adds a dot to a sprite at the first transformed corner.
 * HOW: The corner is divided by its fourth number, and a triangle of one pixel in width and
 *      height is made there. Nothing is added when it lies behind the camera or there is no
 *      more room.
 * Entry: colour the colour, blue first with alpha; list the sprite.
 * Exit: nothing. */
/* @implements 0x00668B9F ff7 AddProjectedDot */
void AddProjectedDot(int colourArg, DrawingList *list)
{
    ScreenVertex *vertex2;
    ScreenVertex *vertex1;
    ScreenVertex *vertex0;
    float depth;
    float theY;
    float xCur;
    float rhwHeld;

    if (gteClipW0 > 0.0) {
        rhwHeld = 1.0f / gteClipW0;
        if (ReserveSpritePrimitives(1, list)) {
            xCur = gteClipX0 * rhwHeld;
            theY = gteClipY0 * rhwHeld;
            depth = gteClipZ0 * rhwHeld;
            vertex0 = list->currentVertices;
            *(int *)&vertex0->x = *(int *)&xCur;
            *(int *)&vertex0->y = *(int *)&theY;
            vertex0->z = *(int *)&depth;
            vertex0->rhw = *(int *)&rhwHeld;
            vertex0->colour = colourArg;
            vertex1 = list->currentVertices + 1;
            vertex1->x = xCur + 1.0f;
            *(int *)&vertex1->y = *(int *)&theY;
            vertex1->z = *(int *)&depth;
            vertex1->rhw = *(int *)&rhwHeld;
            vertex1->colour = colourArg;
            vertex2 = list->currentVertices + 2;
            *(int *)&vertex2->x = *(int *)&xCur;
            vertex2->y = theY + 1.0f;
            vertex2->z = *(int *)&depth;
            vertex2->rhw = *(int *)&rhwHeld;
            vertex2->colour = colourArg;
        }
    }
}

/* WHAT IT DOES: Adds a dot to a sprite at a place on the screen.
 * HOW: It is a triangle of one pixel in width and height.
 * Entry: x and y the place; depth and rhw, one divided by the distance, as the bits of floats;
 *        colour the colour, blue first with alpha; list the sprite.
 * Exit: nothing. */
/* @implements 0x00668CBA ff7 AddScreenDot */
void AddScreenDot(int xArg, int yArg, int depth, int rhwArg, int colourArg, DrawingList *list)
{
    ScreenVertex *vertex2;
    ScreenVertex *vertex1;
    ScreenVertex *vertex0;
    float thisFloatY;
    float floatX;

    if (ReserveSpritePrimitives(1, list)) {
        floatX = (float)xArg;
        thisFloatY = (float)yArg;
        vertex0 = list->currentVertices;
        *(int *)&vertex0->x = *(int *)&floatX;
        *(int *)&vertex0->y = *(int *)&thisFloatY;
        vertex0->z = depth;
        vertex0->rhw = rhwArg;
        vertex0->colour = colourArg;
        vertex1 = list->currentVertices + 1;
        vertex1->x = floatX + 1.0f;
        *(int *)&vertex1->y = *(int *)&thisFloatY;
        vertex1->z = depth;
        vertex1->rhw = rhwArg;
        vertex1->colour = colourArg;
        vertex2 = list->currentVertices + 2;
        *(int *)&vertex2->x = *(int *)&floatX;
        vertex2->y = thisFloatY + 1.0f;
        vertex2->z = depth;
        vertex2->rhw = rhwArg;
        vertex2->colour = colourArg;
    }
}

/* WHAT IT DOES: Adds an upright rectangle with one colour to a sprite.
 * HOW: The corners go in the order top left, top right, bottom left, bottom right.
 * Entry: x, y, width and height the rectangle; depth and rhw, one divided by the distance, as
 *        the bits of floats; colour the colour, blue first with alpha; list the sprite.
 * Exit: nothing. */
/* @implements 0x00668D97 ff7 AddFlatScreenRect */
void AddFlatScreenRect(int xArg, int yArg, int width, int height, int depth, int rhwArg, int colourArg, DrawingList *list)
{
    ScreenVertex *vertex3;
    ScreenVertex *vertex2;
    ScreenVertex *vertex1;
    ScreenVertex *vertex0;
    float theLeft;
    float right;
    float theTop;
    float thisBottom;

    theLeft = (float)xArg;
    theTop = (float)yArg;
    right = (float)(xArg + width);
    thisBottom = (float)(yArg + height);
    if (ReserveSpritePrimitives(1, list)) {
        vertex0 = list->currentVertices;
        *(int *)&vertex0->x = *(int *)&theLeft;
        *(int *)&vertex0->y = *(int *)&theTop;
        vertex0->z = depth;
        vertex0->rhw = rhwArg;
        vertex0->colour = colourArg;
        vertex1 = list->currentVertices + 1;
        *(int *)&vertex1->x = *(int *)&right;
        *(int *)&vertex1->y = *(int *)&theTop;
        vertex1->z = depth;
        vertex1->rhw = rhwArg;
        vertex1->colour = colourArg;
        vertex2 = list->currentVertices + 2;
        *(int *)&vertex2->x = *(int *)&theLeft;
        *(int *)&vertex2->y = *(int *)&thisBottom;
        vertex2->z = depth;
        vertex2->rhw = rhwArg;
        vertex2->colour = colourArg;
        vertex3 = list->currentVertices + 3;
        *(int *)&vertex3->x = *(int *)&right;
        *(int *)&vertex3->y = *(int *)&thisBottom;
        vertex3->z = depth;
        vertex3->rhw = rhwArg;
        vertex3->colour = colourArg;
    }
}

/* WHAT IT DOES: Adds a triangle with a texture and one colour to a sprite from corners that are
 *      not yet divided.
 * HOW: Each corner is divided by its fourth number, which also gives the depth and one divided
 *      by the distance. Nothing is added when a corner lies behind the camera or there is no
 *      more room. The places in the texture are given in pixels and turned into parts of the
 *      whole. The number of the palette is noted for the primitive and for the block.
 * Entry: colour the colour, blue first with alpha; clip0 to clip2 the transformed corners;
 *        their places in the texture; paletteNumber; list the sprite.
 * Exit: nothing. */
/* @implements 0x00668EBE ff7 AddProjectedTexturedTriangle */
void AddProjectedTexturedTriangle(int colourArg, ClipPoint *clip0, ClipPoint *clip1, ClipPoint *clip2, int u0, int v0, int u1, int v1, int u2, int v2, int paletteNumber, DrawingList *list)
{
    ScreenVertex *vertex2;
    float myRhw2;
    ScreenVertex *vertex1;
    float myRhw1;
    ScreenVertex *vertex0;
    float theRhw0;

    if (clip0->w > 0.0 && (clip1->w > 0.0 && (clip2->w > 0.0 && ReserveSpritePrimitives(1, list)))) {
        theRhw0 = 1.0f / clip0->w;
        vertex0 = list->currentVertices;
        vertex0->x = clip0->x * theRhw0;
        vertex0->y = clip0->y * theRhw0;
        *(float *)&vertex0->z = clip0->z * theRhw0;
        vertex0->rhw = *(int *)&theRhw0;
        vertex0->colour = colourArg;
        *(float *)&vertex0->u = (float)u0 * list->texelWidth;
        *(float *)&vertex0->v = (float)v0 * list->texelHeight;
        myRhw1 = 1.0f / clip1->w;
        vertex1 = list->currentVertices + 1;
        vertex1->x = clip1->x * myRhw1;
        vertex1->y = clip1->y * myRhw1;
        *(float *)&vertex1->z = clip1->z * myRhw1;
        vertex1->rhw = *(int *)&myRhw1;
        vertex1->colour = colourArg;
        *(float *)&vertex1->u = (float)u1 * list->texelWidth;
        *(float *)&vertex1->v = (float)v1 * list->texelHeight;
        myRhw2 = 1.0f / clip2->w;
        vertex2 = list->currentVertices + 2;
        vertex2->x = clip2->x * myRhw2;
        vertex2->y = clip2->y * myRhw2;
        *(float *)&vertex2->z = clip2->z * myRhw2;
        vertex2->rhw = *(int *)&myRhw2;
        vertex2->colour = colourArg;
        *(float *)&vertex2->u = (float)u2 * list->texelWidth;
        *(float *)&vertex2->v = (float)v2 * list->texelHeight;
        *list->currentPalette = paletteNumber;
        list->lastPalette = paletteNumber;
    }
}

/* WHAT IT DOES: Writes one corner of a primitive with a texture into a sprite.
 * HOW: The corner is divided by its fourth number; its place in the texture is taken as it is.
 *      Whether it lies behind the camera is not looked at. Nothing calls it.
 * Entry: clipPoint the transformed corner; colour the colour; u and v the place in the texture
 *        as the bits of floats; corner the number of the corner; list the sprite with the
 *        primitive that was just added.
 * Exit: nothing. */
/* @implements 0x00669096 ff7 WriteProjectedTexturedCorner */
void WriteProjectedTexturedCorner(UndividedCorner *clipPoint, int colour, int u, int v, int corner, OpenPrimitiveList *list)
{
    WrittenCorner *vertex;
    float rhw;

    rhw = 1.0f / clipPoint->w;
    vertex = (WrittenCorner *)(list->currentVertices + corner * 32);
    vertex->x = clipPoint->x * rhw;
    vertex->y = clipPoint->y * rhw;
    vertex->z = clipPoint->z * rhw;
    vertex->rhw = *(int *)&rhw;
    vertex->colour = colour;
    vertex->u = u;
    vertex->v = v;
}

/* WHAT IT DOES: Adds a quad with a texture and one colour to a sprite from corners that are not
 *      yet divided.
 * HOW: Each corner is divided by its fourth number, which also gives the depth and one divided
 *      by the distance. Nothing is added when a corner lies behind the camera or there is no
 *      more room. The places in the texture are given in pixels and turned into parts of the
 *      whole. The number of the palette is noted for the primitive and for the block.
 * Entry: colour the colour, blue first with alpha; clip0 to clip3 the transformed corners;
 *        their places in the texture; paletteNumber; list the sprite.
 * Exit: nothing. */
/* @implements 0x0066910F ff7 AddProjectedTexturedQuad */
void AddProjectedTexturedQuad(int colourArg, ClipPoint *clip0, ClipPoint *clip1, ClipPoint *clip2, ClipPoint *clip3, int u0, int v0, int u1, int v1, int u2, int v2, int u3, int v3, int paletteNumber, DrawingList *list)
{
    ScreenVertex *vertex3;
    float myRhw3;
    ScreenVertex *vertex2;
    float myRhw2;
    ScreenVertex *vertex1;
    float myRhw1;
    ScreenVertex *vertex0;
    float theRhw0;

    if (clip0->w > 0.0 && (clip1->w > 0.0 && (clip2->w > 0.0 && (clip3->w > 0.0 && ReserveSpritePrimitives(1, list))))) {
        theRhw0 = 1.0f / clip0->w;
        vertex0 = list->currentVertices;
        vertex0->x = clip0->x * theRhw0;
        vertex0->y = clip0->y * theRhw0;
        *(float *)&vertex0->z = clip0->z * theRhw0;
        vertex0->rhw = *(int *)&theRhw0;
        vertex0->colour = colourArg;
        *(float *)&vertex0->u = (float)u0 * list->texelWidth;
        *(float *)&vertex0->v = (float)v0 * list->texelHeight;
        myRhw1 = 1.0f / clip1->w;
        vertex1 = list->currentVertices + 1;
        vertex1->x = clip1->x * myRhw1;
        vertex1->y = clip1->y * myRhw1;
        *(float *)&vertex1->z = clip1->z * myRhw1;
        vertex1->rhw = *(int *)&myRhw1;
        vertex1->colour = colourArg;
        *(float *)&vertex1->u = (float)u1 * list->texelWidth;
        *(float *)&vertex1->v = (float)v1 * list->texelHeight;
        myRhw2 = 1.0f / clip2->w;
        vertex2 = list->currentVertices + 2;
        vertex2->x = clip2->x * myRhw2;
        vertex2->y = clip2->y * myRhw2;
        *(float *)&vertex2->z = clip2->z * myRhw2;
        vertex2->rhw = *(int *)&myRhw2;
        vertex2->colour = colourArg;
        *(float *)&vertex2->u = (float)u2 * list->texelWidth;
        *(float *)&vertex2->v = (float)v2 * list->texelHeight;
        myRhw3 = 1.0f / clip3->w;
        vertex3 = list->currentVertices + 3;
        vertex3->x = clip3->x * myRhw3;
        vertex3->y = clip3->y * myRhw3;
        *(float *)&vertex3->z = clip3->z * myRhw3;
        vertex3->rhw = *(int *)&myRhw3;
        vertex3->colour = colourArg;
        *(float *)&vertex3->u = (float)u3 * list->texelWidth;
        *(float *)&vertex3->v = (float)v3 * list->texelHeight;
        *list->currentPalette = paletteNumber;
        list->lastPalette = paletteNumber;
    }
}

/* WHAT IT DOES: Adds a triangle with a texture and one colour to a sprite from places on the
 *      screen.
 * HOW: The places are taken as they are and all corners share the depth. The places in the
 *      texture are given in pixels and turned into parts of the whole. The number of the
 *      palette is noted for the primitive and for the block.
 * Entry: colour the colour, blue first with alpha; the places of the corners; their places in
 *        the texture; paletteNumber; depth and rhw, one divided by the distance, as the bits of
 *        floats; list the sprite.
 * Exit: nothing. */
/* @implements 0x00669374 ff7 AddTexturedScreenTriangle */
void AddTexturedScreenTriangle(int colourArg, float x0, float y0, float x1, float y1, float x2, float y2, int u0, int v0, int u1, int v1, int u2, int v2, int paletteNumber, int depth, int rhwArg, DrawingList *list)
{
    ScreenVertex *vertex2;
    ScreenVertex *vertex1;
    ScreenVertex *vertex0;

    if (ReserveSpritePrimitives(1, list)) {
        vertex0 = list->currentVertices;
        *(int *)&vertex0->x = *(int *)&x0;
        *(int *)&vertex0->y = *(int *)&y0;
        vertex0->z = depth;
        vertex0->rhw = rhwArg;
        vertex0->colour = colourArg;
        *(float *)&vertex0->u = (float)u0 * list->texelWidth;
        *(float *)&vertex0->v = (float)v0 * list->texelHeight;
        vertex1 = list->currentVertices + 1;
        *(int *)&vertex1->x = *(int *)&x1;
        *(int *)&vertex1->y = *(int *)&y1;
        vertex1->z = depth;
        vertex1->rhw = rhwArg;
        vertex1->colour = colourArg;
        *(float *)&vertex1->u = (float)u1 * list->texelWidth;
        *(float *)&vertex1->v = (float)v1 * list->texelHeight;
        vertex2 = list->currentVertices + 2;
        *(int *)&vertex2->x = *(int *)&x2;
        *(int *)&vertex2->y = *(int *)&y2;
        vertex2->z = depth;
        vertex2->rhw = rhwArg;
        vertex2->colour = colourArg;
        *(float *)&vertex2->u = (float)u2 * list->texelWidth;
        *(float *)&vertex2->v = (float)v2 * list->texelHeight;
        *list->currentPalette = paletteNumber;
        list->lastPalette = paletteNumber;
    }
}

/* WHAT IT DOES: Adds a quad with a texture and one colour to a sprite from places on the
 *      screen.
 * HOW: The places are taken as they are and all corners share the depth. The places in the
 *      texture are given in pixels and turned into parts of the whole. The number of the
 *      palette is noted for the primitive and for the block.
 * Entry: colour the colour, blue first with alpha; the places of the corners; their places in
 *        the texture; paletteNumber; depth and rhw, one divided by the distance, as the bits of
 *        floats; list the sprite.
 * Exit: nothing. */
/* @implements 0x006694A7 ff7 AddFlatTexturedQuad */
void AddFlatTexturedQuad(int colourArg, float x0, float y0, float x1, float y1, float x2, float y2, float x3, float y3, int u0, int v0, int u1, int v1, int u2, int v2, int u3, int v3, int paletteNumber, int depth, int rhwArg, DrawingList *list)
{
    ScreenVertex *vertex3;
    ScreenVertex *vertex2;
    ScreenVertex *vertex1;
    ScreenVertex *vertex0;

    if (ReserveSpritePrimitives(1, list)) {
        vertex0 = list->currentVertices;
        *(int *)&vertex0->x = *(int *)&x0;
        *(int *)&vertex0->y = *(int *)&y0;
        vertex0->z = depth;
        vertex0->rhw = rhwArg;
        vertex0->colour = colourArg;
        *(float *)&vertex0->u = (float)u0 * list->texelWidth;
        *(float *)&vertex0->v = (float)v0 * list->texelHeight;
        vertex1 = list->currentVertices + 1;
        *(int *)&vertex1->x = *(int *)&x1;
        *(int *)&vertex1->y = *(int *)&y1;
        vertex1->z = depth;
        vertex1->rhw = rhwArg;
        vertex1->colour = colourArg;
        *(float *)&vertex1->u = (float)u1 * list->texelWidth;
        *(float *)&vertex1->v = (float)v1 * list->texelHeight;
        vertex2 = list->currentVertices + 2;
        *(int *)&vertex2->x = *(int *)&x2;
        *(int *)&vertex2->y = *(int *)&y2;
        vertex2->z = depth;
        vertex2->rhw = rhwArg;
        vertex2->colour = colourArg;
        *(float *)&vertex2->u = (float)u2 * list->texelWidth;
        *(float *)&vertex2->v = (float)v2 * list->texelHeight;
        vertex3 = list->currentVertices + 3;
        *(int *)&vertex3->x = *(int *)&x3;
        *(int *)&vertex3->y = *(int *)&y3;
        vertex3->z = depth;
        vertex3->rhw = rhwArg;
        vertex3->colour = colourArg;
        *(float *)&vertex3->u = (float)u3 * list->texelWidth;
        *(float *)&vertex3->v = (float)v3 * list->texelHeight;
        *list->currentPalette = paletteNumber;
        list->lastPalette = paletteNumber;
    }
}

/* WHAT IT DOES: Adds a triangle with a texture and a colour for each corner to a sprite from
 *      corners that are not yet divided.
 * HOW: Each corner is divided by its fourth number, which also gives the depth and one divided
 *      by the distance. Nothing is added when a corner lies behind the camera or there is no
 *      more room. The places in the texture are given in pixels and turned into parts of the
 *      whole. The number of the palette is noted for the primitive and for the block.
 * Entry: colour0 to colour2 the colours, blue first with alpha; clip0 to clip2 the transformed
 *        corners; their places in the texture; paletteNumber; list the sprite.
 * Exit: nothing. */
/* @implements 0x00669630 ff7 AddProjectedShadedTexturedTriangle */
void AddProjectedShadedTexturedTriangle(int colour0, int colour1, int colour2, ClipPoint *clip0, ClipPoint *clip1, ClipPoint *clip2, int u0, int v0, int u1, int v1, int u2, int v2, int paletteNumber, DrawingList *list)
{
    ScreenVertex *vertex2;
    float myRhw2;
    ScreenVertex *vertex1;
    float myRhw1;
    ScreenVertex *vertex0;
    float theRhw0;

    if (clip0->w > 0.0 && (clip1->w > 0.0 && (clip2->w > 0.0 && ReserveSpritePrimitives(1, list)))) {
        theRhw0 = 1.0f / clip0->w;
        vertex0 = list->currentVertices;
        vertex0->x = clip0->x * theRhw0;
        vertex0->y = clip0->y * theRhw0;
        *(float *)&vertex0->z = clip0->z * theRhw0;
        vertex0->rhw = *(int *)&theRhw0;
        vertex0->colour = colour0;
        *(float *)&vertex0->u = (float)u0 * list->texelWidth;
        *(float *)&vertex0->v = (float)v0 * list->texelHeight;
        myRhw1 = 1.0f / clip1->w;
        vertex1 = list->currentVertices + 1;
        vertex1->x = clip1->x * myRhw1;
        vertex1->y = clip1->y * myRhw1;
        *(float *)&vertex1->z = clip1->z * myRhw1;
        vertex1->rhw = *(int *)&myRhw1;
        vertex1->colour = colour1;
        *(float *)&vertex1->u = (float)u1 * list->texelWidth;
        *(float *)&vertex1->v = (float)v1 * list->texelHeight;
        myRhw2 = 1.0f / clip2->w;
        vertex2 = list->currentVertices + 2;
        vertex2->x = clip2->x * myRhw2;
        vertex2->y = clip2->y * myRhw2;
        *(float *)&vertex2->z = clip2->z * myRhw2;
        vertex2->rhw = *(int *)&myRhw2;
        vertex2->colour = colour2;
        *(float *)&vertex2->u = (float)u2 * list->texelWidth;
        *(float *)&vertex2->v = (float)v2 * list->texelHeight;
        *list->currentPalette = paletteNumber;
        list->lastPalette = paletteNumber;
    }
}

/* WHAT IT DOES: Adds a quad with a texture and a colour for each corner to a sprite from
 *      corners that are not yet divided.
 * HOW: Each corner is divided by its fourth number, which also gives the depth and one divided
 *      by the distance. Nothing is added when a corner lies behind the camera or there is no
 *      more room. The places in the texture are given in pixels and turned into parts of the
 *      whole. The number of the palette is noted for the primitive and for the block.
 * Entry: colour0 to colour3 the colours, blue first with alpha; clip0 to clip3 the transformed
 *        corners; their places in the texture; paletteNumber; list the sprite.
 * Exit: nothing. */
/* @implements 0x00669808 ff7 AddProjectedShadedTexturedQuad */
void AddProjectedShadedTexturedQuad(int colour0, int colour1, int colour2, int colour3, ClipPoint *clip0, ClipPoint *clip1, ClipPoint *clip2, ClipPoint *clip3, int u0, int v0, int u1, int v1, int u2, int v2, int u3, int v3, int paletteNumber, DrawingList *list)
{
    ScreenVertex *vertex3;
    float myRhw3;
    ScreenVertex *vertex2;
    float myRhw2;
    ScreenVertex *vertex1;
    float myRhw1;
    ScreenVertex *vertex0;
    float theRhw0;

    if (clip0->w > 0.0 && (clip1->w > 0.0 && (clip2->w > 0.0 && (clip3->w > 0.0 && ReserveSpritePrimitives(1, list))))) {
        theRhw0 = 1.0f / clip0->w;
        vertex0 = list->currentVertices;
        vertex0->x = clip0->x * theRhw0;
        vertex0->y = clip0->y * theRhw0;
        *(float *)&vertex0->z = clip0->z * theRhw0;
        vertex0->rhw = *(int *)&theRhw0;
        vertex0->colour = colour0;
        *(float *)&vertex0->u = (float)u0 * list->texelWidth;
        *(float *)&vertex0->v = (float)v0 * list->texelHeight;
        myRhw1 = 1.0f / clip1->w;
        vertex1 = list->currentVertices + 1;
        vertex1->x = clip1->x * myRhw1;
        vertex1->y = clip1->y * myRhw1;
        *(float *)&vertex1->z = clip1->z * myRhw1;
        vertex1->rhw = *(int *)&myRhw1;
        vertex1->colour = colour1;
        *(float *)&vertex1->u = (float)u1 * list->texelWidth;
        *(float *)&vertex1->v = (float)v1 * list->texelHeight;
        myRhw2 = 1.0f / clip2->w;
        vertex2 = list->currentVertices + 2;
        vertex2->x = clip2->x * myRhw2;
        vertex2->y = clip2->y * myRhw2;
        *(float *)&vertex2->z = clip2->z * myRhw2;
        vertex2->rhw = *(int *)&myRhw2;
        vertex2->colour = colour2;
        *(float *)&vertex2->u = (float)u2 * list->texelWidth;
        *(float *)&vertex2->v = (float)v2 * list->texelHeight;
        myRhw3 = 1.0f / clip3->w;
        vertex3 = list->currentVertices + 3;
        vertex3->x = clip3->x * myRhw3;
        vertex3->y = clip3->y * myRhw3;
        *(float *)&vertex3->z = clip3->z * myRhw3;
        vertex3->rhw = *(int *)&myRhw3;
        vertex3->colour = colour3;
        *(float *)&vertex3->u = (float)u3 * list->texelWidth;
        *(float *)&vertex3->v = (float)v3 * list->texelHeight;
        *list->currentPalette = paletteNumber;
        list->lastPalette = paletteNumber;
    }
}

/* WHAT IT DOES: Adds a triangle with a texture and a colour for each corner to a sprite from
 *      places on the screen.
 * HOW: The places are taken as they are and all corners share the depth. The places in the
 *      texture are given in pixels and turned into parts of the whole. The number of the
 *      palette is noted for the primitive and for the block.
 * Entry: colour0 to colour2 the colours, blue first with alpha; the places of the corners;
 *        their places in the texture; paletteNumber; depth and rhw, one divided by the
 *        distance, as the bits of floats; list the sprite.
 * Exit: nothing. */
/* @implements 0x00669A6D ff7 AddShadedTexturedScreenTriangle */
void AddShadedTexturedScreenTriangle(int colour0, int colour1, int colour2, float x0, float y0, float x1, float y1, float x2, float y2, int u0, int v0, int u1, int v1, int u2, int v2, int paletteNumber, int depth, int rhwArg, DrawingList *list)
{
    ScreenVertex *vertex2;
    ScreenVertex *vertex1;
    ScreenVertex *vertex0;

    if (ReserveSpritePrimitives(1, list)) {
        vertex0 = list->currentVertices;
        *(int *)&vertex0->x = *(int *)&x0;
        *(int *)&vertex0->y = *(int *)&y0;
        vertex0->z = depth;
        vertex0->rhw = rhwArg;
        vertex0->colour = colour0;
        *(float *)&vertex0->u = (float)u0 * list->texelWidth;
        *(float *)&vertex0->v = (float)v0 * list->texelHeight;
        vertex1 = list->currentVertices + 1;
        *(int *)&vertex1->x = *(int *)&x1;
        *(int *)&vertex1->y = *(int *)&y1;
        vertex1->z = depth;
        vertex1->rhw = rhwArg;
        vertex1->colour = colour1;
        *(float *)&vertex1->u = (float)u1 * list->texelWidth;
        *(float *)&vertex1->v = (float)v1 * list->texelHeight;
        vertex2 = list->currentVertices + 2;
        *(int *)&vertex2->x = *(int *)&x2;
        *(int *)&vertex2->y = *(int *)&y2;
        vertex2->z = depth;
        vertex2->rhw = rhwArg;
        vertex2->colour = colour2;
        *(float *)&vertex2->u = (float)u2 * list->texelWidth;
        *(float *)&vertex2->v = (float)v2 * list->texelHeight;
        *list->currentPalette = paletteNumber;
        list->lastPalette = paletteNumber;
    }
}

/* WHAT IT DOES: Adds a quad with a texture and a colour for each corner to a sprite from places
 *      on the screen.
 * HOW: The places are taken as they are and all corners share the depth. The places in the
 *      texture are given in pixels and turned into parts of the whole. The number of the
 *      palette is noted for the primitive and for the block.
 * Entry: colour0 to colour3 the colours, blue first with alpha; the places of the corners;
 *        their places in the texture; paletteNumber; depth and rhw, one divided by the
 *        distance, as the bits of floats; list the sprite.
 * Exit: nothing. */
/* @implements 0x00669BA0 ff7 AddShadedTexturedScreenQuad */
void AddShadedTexturedScreenQuad(int colour0, int colour1, int colour2, int colour3, float x0, float y0, float x1, float y1, float x2, float y2, float x3, float y3, int u0, int v0, int u1, int v1, int u2, int v2, int u3, int v3, int paletteNumber, int depth, int rhwArg, DrawingList *list)
{
    ScreenVertex *vertex3;
    ScreenVertex *vertex2;
    ScreenVertex *vertex1;
    ScreenVertex *vertex0;

    if (ReserveSpritePrimitives(1, list)) {
        vertex0 = list->currentVertices;
        *(int *)&vertex0->x = *(int *)&x0;
        *(int *)&vertex0->y = *(int *)&y0;
        vertex0->z = depth;
        vertex0->rhw = rhwArg;
        vertex0->colour = colour0;
        *(float *)&vertex0->u = (float)u0 * list->texelWidth;
        *(float *)&vertex0->v = (float)v0 * list->texelHeight;
        vertex1 = list->currentVertices + 1;
        *(int *)&vertex1->x = *(int *)&x1;
        *(int *)&vertex1->y = *(int *)&y1;
        vertex1->z = depth;
        vertex1->rhw = rhwArg;
        vertex1->colour = colour1;
        *(float *)&vertex1->u = (float)u1 * list->texelWidth;
        *(float *)&vertex1->v = (float)v1 * list->texelHeight;
        vertex2 = list->currentVertices + 2;
        *(int *)&vertex2->x = *(int *)&x2;
        *(int *)&vertex2->y = *(int *)&y2;
        vertex2->z = depth;
        vertex2->rhw = rhwArg;
        vertex2->colour = colour2;
        *(float *)&vertex2->u = (float)u2 * list->texelWidth;
        *(float *)&vertex2->v = (float)v2 * list->texelHeight;
        vertex3 = list->currentVertices + 3;
        *(int *)&vertex3->x = *(int *)&x3;
        *(int *)&vertex3->y = *(int *)&y3;
        vertex3->z = depth;
        vertex3->rhw = rhwArg;
        vertex3->colour = colour3;
        *(float *)&vertex3->u = (float)u3 * list->texelWidth;
        *(float *)&vertex3->v = (float)v3 * list->texelHeight;
        *list->currentPalette = paletteNumber;
        list->lastPalette = paletteNumber;
    }
}

/* WHAT IT DOES: Adds an upright rectangle with a texture and one colour to a sprite.
 * HOW: It is as large on the screen as in the texture. The corners go in the order top left,
 *      top right, bottom left, bottom right. The number of the palette is noted for the
 *      primitive and for the block.
 * Entry: x, y, width and height the rectangle; sourceX and sourceY the place in the texture in
 *        pixels; depth and rhw, one divided by the distance, as the bits of floats; colour the
 *        colour, blue first with alpha; paletteNumber; list the sprite.
 * Exit: nothing. */
/* @implements 0x00669D29 ff7 AddFlatTexturedRect */
void AddFlatTexturedRect(int xArg, int yArg, int width, int height, int sourceX, int sourceY, int depth, int rhwArg, int colourArg, int paletteNumber, DrawingList *list)
{
    ScreenVertex *vertex3;
    ScreenVertex *vertex2;
    ScreenVertex *vertex1;
    ScreenVertex *vertex0;
    float curTopV;
    float rightU;
    float thisLeftU;
    float thisLeft;
    float oneRight;
    float curTop;
    float myBottom;
    float theBottomV;

    thisLeftU = (float)sourceX * list->texelWidth;
    rightU = (float)(sourceX + width) * list->texelWidth;
    curTopV = (float)sourceY * list->texelHeight;
    theBottomV = (float)(sourceY + height) * list->texelHeight;
    thisLeft = (float)xArg;
    curTop = (float)yArg;
    oneRight = (float)(xArg + width);
    myBottom = (float)(yArg + height);
    if (ReserveSpritePrimitives(1, list)) {
        vertex0 = list->currentVertices;
        *(int *)&vertex0->x = *(int *)&thisLeft;
        *(int *)&vertex0->y = *(int *)&curTop;
        vertex0->z = depth;
        vertex0->rhw = rhwArg;
        vertex0->colour = colourArg;
        vertex0->u = *(int *)&thisLeftU;
        vertex0->v = *(int *)&curTopV;
        vertex1 = list->currentVertices + 1;
        *(int *)&vertex1->x = *(int *)&oneRight;
        *(int *)&vertex1->y = *(int *)&curTop;
        vertex1->z = depth;
        vertex1->rhw = rhwArg;
        vertex1->colour = colourArg;
        vertex1->u = *(int *)&rightU;
        vertex1->v = *(int *)&curTopV;
        vertex2 = list->currentVertices + 2;
        *(int *)&vertex2->x = *(int *)&thisLeft;
        *(int *)&vertex2->y = *(int *)&myBottom;
        vertex2->z = depth;
        vertex2->rhw = rhwArg;
        vertex2->colour = colourArg;
        vertex2->u = *(int *)&thisLeftU;
        vertex2->v = *(int *)&theBottomV;
        vertex3 = list->currentVertices + 3;
        *(int *)&vertex3->x = *(int *)&oneRight;
        *(int *)&vertex3->y = *(int *)&myBottom;
        vertex3->z = depth;
        vertex3->rhw = rhwArg;
        vertex3->colour = colourArg;
        vertex3->u = *(int *)&rightU;
        vertex3->v = *(int *)&theBottomV;
        *list->currentPalette = paletteNumber;
        list->lastPalette = paletteNumber;
    }
}

/* WHAT IT DOES: Adds a PSX primitive to the sprite for its kind and blend mode.
 * HOW: The code of the packet divided by 4 is the kind: 8 to 15 triangles and quads (1 more
 *      with a texture, 2 more with four corners, 4 more with a colour for each corner), 16, 20
 *      and 22 lines, 24 a rectangle, 26 a dot, 28 and 30 squares of 8 and 16, 25, 29 and 31 the
 *      same rectangles with a texture. When the code asks for blending the mode chooses the set
 *      of sprites and the alpha: 0 the first set with the alpha that was set, or the extra set;
 *      1 the second set with 255; 3 the second set with 64; mode 2 draws nothing. Solid
 *      primitives use the fifth set, or the one without depth. The corners are the transformed
 *      ones, or the places in the packet when a depth was set; rectangles need a depth. A
 *      shaded quad without a texture takes an alpha for each corner, even when it is solid.
 *      Colours of textured primitives are doubled, since 128 is full on the PSX. The texture
 *      page of the rectangles is always 0.
 * Entry: packet the primitive. Nothing is drawn while the drawing of primitives is off.
 * Exit: the depth, the blend mode and the two switches for other sets are back at their first
 *        values. */
/* @implements 0x00669EEE ff7 DrawPsxPrimitive */
void DrawPsxPrimitive(PsxPacket *packet)
{
    PsxTexturedQuadBytes *square16Kept;
    PsxTexturedQuadBytes *square8;
    PsxTexturedQuadBytes *texturedRect;
    PsxShadedTexturedQuad *shadedTexturedQuadKept;
    PsxShadedTexturedQuad *oneShadedTexturedTriangle;
    PsxTexturedQuadBytes *texturedQuad;
    PsxTexturedQuadBytes *theTexturedTriangle;
    PsxPacket *square16;
    PsxPacket *plainSquare8Ptr;
    PsxPacket *thisDot;
    PsxPacket *plainRectNow;
    PsxShadedQuadBytes *shadedQuad;
    PsxShadedQuadBytes *shadedTriangleNow;
    PsxPacket *thisFlatQuad;
    PsxPacket *flatTriangleHeld;
    PsxShadedQuadBytes *myLinePair;
    PsxShadedQuadBytes *oneShadedLine;
    PsxPacket *flat_line_held;
    int packetCode;
    int colour2[1];
    int colour3[1];
    int notUsed;
    int paletteNumber;
    int thisColour0[1];
    int theKind;
    int depthHeld;
    int colour1[1];
    int curRhw;
    TexturePageWords *pageWords;
    int ownColour[1];
    int pageWordStore[5];
    PsxPacket *thisPacketNow;
    PrimitiveSpriteSet *spriteSetAt;
    int alpha;

    pageWords = (TexturePageWords *)pageWordStore;
    notUsed = 0;
    spriteSetAt = 0;
    thisPacketNow = packet;
    packetCode = thisPacketNow->code;
    theKind = packetCode >> 2;
    if (primitiveSpriteSets && primitiveDrawingOn) {
        if (packetCode & 2) {
            switch (primitiveBlendMode) {
            case 0:
                if (primitiveUsesExtra) {
                    spriteSetAt = (PrimitiveSpriteSet *)*(int *)((char *)primitiveSpriteSets + 20);
                } else {
                    spriteSetAt = (PrimitiveSpriteSet *)*(int *)primitiveSpriteSets;
                }
                alpha = primitiveAlpha0;
                break;
            case 1:
                spriteSetAt = (PrimitiveSpriteSet *)*(int *)((char *)primitiveSpriteSets + 4);
                alpha = 255;
                break;
            case 3:
                spriteSetAt = (PrimitiveSpriteSet *)*(int *)((char *)primitiveSpriteSets + 4);
                alpha = 64;
            }
        } else {
            if (primitiveUsesNoDepth) {
                spriteSetAt = (PrimitiveSpriteSet *)*(int *)((char *)primitiveSpriteSets + 24);
            } else {
                spriteSetAt = (PrimitiveSpriteSet *)*(int *)((char *)primitiveSpriteSets + 16);
            }
            alpha = 255;
        }
    }
    if (spriteSetAt) {
        depthHeld = primitiveDepth0;
        curRhw = primitiveRhw0;
        switch (theKind) {
        case 16:
            flat_line_held = packet;
            *(u8 *)((char *)ownColour + 2) = flat_line_held->red;
            *(u8 *)((char *)ownColour + 1) = flat_line_held->green;
            *(u8 *)ownColour = flat_line_held->blue;
            *(u8 *)((char *)ownColour + 3) = alpha;
            if (!primitiveOnScreen) {
                AddProjectedFlatLine(ownColour[0], (ClipPoint *)&gteClipX0, (ClipPoint *)gteClip1, (DrawingList *)*(int *)spriteSetAt);
            } else {
                AddFlatScreenLine(ownColour[0], (float)flat_line_held->x0, (float)flat_line_held->y0, (float)flat_line_held->x1, (float)flat_line_held->y1, depthHeld, curRhw, (DrawingList *)*(int *)spriteSetAt);
            }
            break;
        case 20:
            oneShadedLine = (PsxShadedQuadBytes *)packet;
            *(u8 *)((char *)thisColour0 + 2) = oneShadedLine->red0;
            *(u8 *)((char *)thisColour0 + 1) = oneShadedLine->green0;
            *(u8 *)thisColour0 = oneShadedLine->blue0;
            *(u8 *)((char *)thisColour0 + 3) = alpha;
            *(u8 *)((char *)colour1 + 2) = oneShadedLine->red1;
            *(u8 *)((char *)colour1 + 1) = oneShadedLine->green1;
            *(u8 *)colour1 = oneShadedLine->blue1;
            *(u8 *)((char *)colour1 + 3) = alpha;
            if (!primitiveOnScreen) {
                AddProjectedShadedLine(thisColour0[0], colour1[0], (ClipPoint *)&gteClipX0, (ClipPoint *)gteClip1, (DrawingList *)*(int *)((char *)spriteSetAt + 12));
            } else {
                AddShadedScreenLine(thisColour0[0], colour1[0], (float)oneShadedLine->x0, (float)oneShadedLine->y0, (float)oneShadedLine->x1, (float)oneShadedLine->y1, depthHeld, curRhw, (DrawingList *)*(int *)((char *)spriteSetAt + 12));
            }
            break;
        case 22:
            myLinePair = (PsxShadedQuadBytes *)packet;
            *(u8 *)((char *)thisColour0 + 2) = myLinePair->red0;
            *(u8 *)((char *)thisColour0 + 1) = myLinePair->green0;
            *(u8 *)thisColour0 = myLinePair->blue0;
            *(u8 *)((char *)thisColour0 + 3) = alpha;
            *(u8 *)((char *)colour1 + 2) = myLinePair->red1;
            *(u8 *)((char *)colour1 + 1) = myLinePair->green1;
            *(u8 *)colour1 = myLinePair->blue1;
            *(u8 *)((char *)colour1 + 3) = alpha;
            *(u8 *)((char *)colour2 + 2) = myLinePair->red2;
            *(u8 *)((char *)colour2 + 1) = myLinePair->green2;
            *(u8 *)colour2 = myLinePair->blue2;
            *(u8 *)((char *)colour2 + 3) = alpha;
            if (!primitiveOnScreen) {
                AddProjectedShadedLinePair(thisColour0[0], colour1[0], colour2[0], (ClipPoint *)&gteClipX0, (ClipPoint *)gteClip1, (ClipPoint *)gteClip2, (DrawingList *)*(int *)((char *)spriteSetAt + 12));
            } else {
                AddShadedScreenLinePair(thisColour0[0], colour1[0], colour2[0], (float)myLinePair->x0, (float)myLinePair->y0, (float)myLinePair->x1, (float)myLinePair->y1, (float)myLinePair->x2, (float)myLinePair->y2, depthHeld, curRhw, (DrawingList *)*(int *)((char *)spriteSetAt + 12));
            }
            break;
        case 8:
            flatTriangleHeld = packet;
            *(u8 *)((char *)ownColour + 2) = flatTriangleHeld->red;
            *(u8 *)((char *)ownColour + 1) = flatTriangleHeld->green;
            *(u8 *)ownColour = flatTriangleHeld->blue;
            *(u8 *)((char *)ownColour + 3) = alpha;
            if (!primitiveOnScreen) {
                AddProjectedFlatTriangle(ownColour[0], (ClipPoint *)&gteClipX0, (ClipPoint *)gteClip1, (ClipPoint *)gteClip2, (DrawingList *)*(int *)((char *)spriteSetAt + 24));
            } else {
                AddFlatScreenTriangle(ownColour[0], (float)flatTriangleHeld->x0, (float)flatTriangleHeld->y0, (float)flatTriangleHeld->x1, (float)flatTriangleHeld->y1, (float)flatTriangleHeld->x2, (float)flatTriangleHeld->y2, depthHeld, curRhw, (DrawingList *)*(int *)((char *)spriteSetAt + 24));
            }
            break;
        case 10:
            thisFlatQuad = packet;
            *(u8 *)((char *)ownColour + 2) = thisFlatQuad->red;
            *(u8 *)((char *)ownColour + 1) = thisFlatQuad->green;
            *(u8 *)ownColour = thisFlatQuad->blue;
            *(u8 *)((char *)ownColour + 3) = alpha;
            if (!primitiveOnScreen) {
                AddProjectedFlatQuad(ownColour[0], (ClipPoint *)&gteClipX0, (ClipPoint *)gteClip1, (ClipPoint *)gteClip2, (ClipPoint *)gteClip3, (DrawingList *)*(int *)((char *)spriteSetAt + 28));
            } else {
                AddFlatScreenQuad(ownColour[0], (float)thisFlatQuad->x0, (float)thisFlatQuad->y0, (float)thisFlatQuad->x1, (float)thisFlatQuad->y1, (float)thisFlatQuad->x2, (float)thisFlatQuad->y2, (float)thisFlatQuad->x3, (float)thisFlatQuad->y3, depthHeld, curRhw, (DrawingList *)*(int *)((char *)spriteSetAt + 28));
            }
            break;
        case 12:
            shadedTriangleNow = (PsxShadedQuadBytes *)packet;
            *(u8 *)((char *)thisColour0 + 2) = shadedTriangleNow->red0;
            *(u8 *)((char *)thisColour0 + 1) = shadedTriangleNow->green0;
            *(u8 *)thisColour0 = shadedTriangleNow->blue0;
            *(u8 *)((char *)thisColour0 + 3) = alpha;
            *(u8 *)((char *)colour1 + 2) = shadedTriangleNow->red1;
            *(u8 *)((char *)colour1 + 1) = shadedTriangleNow->green1;
            *(u8 *)colour1 = shadedTriangleNow->blue1;
            *(u8 *)((char *)colour1 + 3) = alpha;
            *(u8 *)((char *)colour2 + 2) = shadedTriangleNow->red2;
            *(u8 *)((char *)colour2 + 1) = shadedTriangleNow->green2;
            *(u8 *)colour2 = shadedTriangleNow->blue2;
            *(u8 *)((char *)colour2 + 3) = alpha;
            if (!primitiveOnScreen) {
                AddProjectedShadedTriangle(thisColour0[0], colour1[0], colour2[0], (ClipPoint *)&gteClipX0, (ClipPoint *)gteClip1, (ClipPoint *)gteClip2, spriteSetAt->shadedTriangles);
            } else {
                AddShadedScreenTriangle(thisColour0[0], colour1[0], colour2[0], (float)shadedTriangleNow->x0, (float)shadedTriangleNow->y0, (float)shadedTriangleNow->x1, (float)shadedTriangleNow->y1, (float)shadedTriangleNow->x2, (float)shadedTriangleNow->y2, depthHeld, curRhw, spriteSetAt->shadedTriangles);
            }
            break;
        case 14:
            shadedQuad = (PsxShadedQuadBytes *)packet;
            *(u8 *)((char *)thisColour0 + 2) = shadedQuad->red0;
            *(u8 *)((char *)thisColour0 + 1) = shadedQuad->green0;
            *(u8 *)thisColour0 = shadedQuad->blue0;
            *(u8 *)((char *)thisColour0 + 3) = primitiveAlpha0;
            *(u8 *)((char *)colour1 + 2) = shadedQuad->red1;
            *(u8 *)((char *)colour1 + 1) = shadedQuad->green1;
            *(u8 *)colour1 = shadedQuad->blue1;
            *(u8 *)((char *)colour1 + 3) = primitiveAlpha1;
            *(u8 *)((char *)colour2 + 2) = shadedQuad->red2;
            *(u8 *)((char *)colour2 + 1) = shadedQuad->green2;
            *(u8 *)colour2 = shadedQuad->blue2;
            *(u8 *)((char *)colour2 + 3) = primitiveAlpha2;
            *(u8 *)((char *)colour3 + 2) = shadedQuad->red3;
            *(u8 *)((char *)colour3 + 1) = shadedQuad->green3;
            *(u8 *)colour3 = shadedQuad->blue3;
            *(u8 *)((char *)colour3 + 3) = primitiveAlpha3;
            if (!primitiveOnScreen) {
                AddProjectedShadedQuad(thisColour0[0], colour1[0], colour2[0], colour3[0], (ClipPoint *)&gteClipX0, (ClipPoint *)gteClip1, (ClipPoint *)gteClip2, (ClipPoint *)gteClip3, (DrawingList *)*(int *)((char *)spriteSetAt + 36));
            } else if (primitiveOwnDepths) {
                AddShadedDepthScreenQuad(thisColour0[0], colour1[0], colour2[0], colour3[0], (float)shadedQuad->x0, (float)shadedQuad->y0, (float)shadedQuad->x1, (float)shadedQuad->y1, (float)shadedQuad->x2, (float)shadedQuad->y2, (float)shadedQuad->x3, (float)shadedQuad->y3, depthHeld, curRhw, primitiveDepth1, primitiveRhw1, primitiveDepth2, primitiveRhw2, primitiveDepth3, primitiveRhw3, (DrawingList *)*(int *)((char *)spriteSetAt + 36));
                primitiveOwnDepths = 0;
            } else {
                AddShadedScreenQuad(thisColour0[0], colour1[0], colour2[0], colour3[0], (float)shadedQuad->x0, (float)shadedQuad->y0, (float)shadedQuad->x1, (float)shadedQuad->y1, (float)shadedQuad->x2, (float)shadedQuad->y2, (float)shadedQuad->x3, (float)shadedQuad->y3, depthHeld, curRhw, (DrawingList *)*(int *)((char *)spriteSetAt + 36));
            }
            break;
        case 24:
            plainRectNow = packet;
            *(u8 *)((char *)ownColour + 2) = plainRectNow->red;
            *(u8 *)((char *)ownColour + 1) = plainRectNow->green;
            *(u8 *)ownColour = plainRectNow->blue;
            *(u8 *)((char *)ownColour + 3) = alpha;
            if (!primitiveOnScreen) {
            } else {
                AddFlatScreenRect(plainRectNow->x0, plainRectNow->y0, plainRectNow->x1, plainRectNow->y1, depthHeld, curRhw, ownColour[0], (DrawingList *)*(int *)((char *)spriteSetAt + 28));
            }
            break;
        case 26:
            thisDot = packet;
            *(u8 *)((char *)ownColour + 2) = thisDot->red;
            *(u8 *)((char *)ownColour + 1) = thisDot->green;
            *(u8 *)ownColour = thisDot->blue;
            *(u8 *)((char *)ownColour + 3) = alpha;
            if (!primitiveOnScreen) {
                AddProjectedDot(ownColour[0], (DrawingList *)*(int *)((char *)spriteSetAt + 24));
            } else {
                AddScreenDot(thisDot->x0, thisDot->y0, depthHeld, curRhw, ownColour[0], (DrawingList *)*(int *)((char *)spriteSetAt + 24));
            }
            break;
        case 28:
            plainSquare8Ptr = packet;
            *(u8 *)((char *)ownColour + 2) = plainSquare8Ptr->red;
            *(u8 *)((char *)ownColour + 1) = plainSquare8Ptr->green;
            *(u8 *)ownColour = plainSquare8Ptr->blue;
            *(u8 *)((char *)ownColour + 3) = alpha;
            if (!primitiveOnScreen) {
            } else {
                AddFlatScreenRect(plainSquare8Ptr->x0, plainSquare8Ptr->y0, 8, 8, depthHeld, curRhw, ownColour[0], (DrawingList *)*(int *)((char *)spriteSetAt + 28));
            }
            break;
        case 30:
            square16 = packet;
            *(u8 *)((char *)ownColour + 2) = square16->red;
            *(u8 *)((char *)ownColour + 1) = square16->green;
            *(u8 *)ownColour = square16->blue;
            *(u8 *)((char *)ownColour + 3) = alpha;
            if (!primitiveOnScreen) {
            } else {
                AddFlatScreenRect(square16->x0, square16->y0, 16, 16, depthHeld, curRhw, ownColour[0], (DrawingList *)*(int *)((char *)spriteSetAt + 28));
            }
            break;
        case 9:
            theTexturedTriangle = (PsxTexturedQuadBytes *)packet;
            SplitTexturePageWords(*(u16 *)&theTexturedTriangle->texturePage, theTexturedTriangle->palette, *(int *)((char *)spriteSetAt + 40), pageWords);
            paletteNumber = pageWords->paletteNumber;
            PsxColourToBgra(theTexturedTriangle->red, theTexturedTriangle->green, theTexturedTriangle->blue, alpha, (BgraColour *)ownColour);
            if (!primitiveOnScreen) {
                AddProjectedTexturedTriangle(ownColour[0], (ClipPoint *)&gteClipX0, (ClipPoint *)gteClip1, (ClipPoint *)gteClip2, theTexturedTriangle->u0, theTexturedTriangle->v0, theTexturedTriangle->u1, theTexturedTriangle->v1, theTexturedTriangle->u2, theTexturedTriangle->v2, paletteNumber, (DrawingList *)*(int *)((char *)spriteSetAt + 40));
            } else {
                AddTexturedScreenTriangle(ownColour[0], (float)theTexturedTriangle->x0, (float)theTexturedTriangle->y0, (float)theTexturedTriangle->x1, (float)theTexturedTriangle->y1, (float)theTexturedTriangle->x2, (float)theTexturedTriangle->y2, theTexturedTriangle->u0, theTexturedTriangle->v0, theTexturedTriangle->u1, theTexturedTriangle->v1, theTexturedTriangle->u2, theTexturedTriangle->v2, paletteNumber, depthHeld, curRhw, (DrawingList *)*(int *)((char *)spriteSetAt + 40));
            }
            break;
        case 11:
            texturedQuad = (PsxTexturedQuadBytes *)packet;
            SplitTexturePageWords(*(u16 *)&texturedQuad->texturePage, texturedQuad->palette, *(int *)((char *)spriteSetAt + 44), pageWords);
            paletteNumber = pageWords->paletteNumber;
            PsxColourToBgra(texturedQuad->red, texturedQuad->green, texturedQuad->blue, alpha, (BgraColour *)ownColour);
            if (!primitiveOnScreen) {
                AddProjectedTexturedQuad(ownColour[0], (ClipPoint *)&gteClipX0, (ClipPoint *)gteClip1, (ClipPoint *)gteClip2, (ClipPoint *)gteClip3, texturedQuad->u0, texturedQuad->v0, texturedQuad->u1, texturedQuad->v1, texturedQuad->u2, texturedQuad->v2, texturedQuad->u3, texturedQuad->v3, paletteNumber, (DrawingList *)*(int *)((char *)spriteSetAt + 44));
            } else {
                AddFlatTexturedQuad(ownColour[0], (float)texturedQuad->x0, (float)texturedQuad->y0, (float)texturedQuad->x1, (float)texturedQuad->y1, (float)texturedQuad->x2, (float)texturedQuad->y2, (float)texturedQuad->x3, (float)texturedQuad->y3, texturedQuad->u0, texturedQuad->v0, texturedQuad->u1, texturedQuad->v1, texturedQuad->u2, texturedQuad->v2, texturedQuad->u3, texturedQuad->v3, paletteNumber, depthHeld, curRhw, (DrawingList *)*(int *)((char *)spriteSetAt + 44));
            }
            break;
        case 13:
            oneShadedTexturedTriangle = (PsxShadedTexturedQuad *)packet;
            SplitTexturePageWords(oneShadedTexturedTriangle->texturePage, oneShadedTexturedTriangle->palette, (int)spriteSetAt->shadedTexturedTriangles, pageWords);
            paletteNumber = pageWords->paletteNumber;
            PsxColourToBgra(oneShadedTexturedTriangle->red0, oneShadedTexturedTriangle->green0, oneShadedTexturedTriangle->blue0, alpha, (BgraColour *)thisColour0);
            PsxColourToBgra(oneShadedTexturedTriangle->red1, oneShadedTexturedTriangle->green1, oneShadedTexturedTriangle->blue1, alpha, (BgraColour *)colour1);
            PsxColourToBgra(oneShadedTexturedTriangle->red2, oneShadedTexturedTriangle->green2, oneShadedTexturedTriangle->blue2, alpha, (BgraColour *)colour2);
            if (!primitiveOnScreen) {
                AddProjectedShadedTexturedTriangle(thisColour0[0], colour1[0], colour2[0], (ClipPoint *)&gteClipX0, (ClipPoint *)gteClip1, (ClipPoint *)gteClip2, oneShadedTexturedTriangle->u0, oneShadedTexturedTriangle->v0, oneShadedTexturedTriangle->u1, oneShadedTexturedTriangle->v1, oneShadedTexturedTriangle->u2, oneShadedTexturedTriangle->v2, paletteNumber, spriteSetAt->shadedTexturedTriangles);
            } else {
                AddShadedTexturedScreenTriangle(thisColour0[0], colour1[0], colour2[0], (float)oneShadedTexturedTriangle->x0, (float)oneShadedTexturedTriangle->y0, (float)oneShadedTexturedTriangle->x1, (float)oneShadedTexturedTriangle->y1, (float)oneShadedTexturedTriangle->x2, (float)oneShadedTexturedTriangle->y2, oneShadedTexturedTriangle->u0, oneShadedTexturedTriangle->v0, oneShadedTexturedTriangle->u1, oneShadedTexturedTriangle->v1, oneShadedTexturedTriangle->u2, oneShadedTexturedTriangle->v2, paletteNumber, depthHeld, curRhw, spriteSetAt->shadedTexturedTriangles);
            }
            break;
        case 15:
            shadedTexturedQuadKept = (PsxShadedTexturedQuad *)packet;
            SplitTexturePageWords(shadedTexturedQuadKept->texturePage, shadedTexturedQuadKept->palette, (int)spriteSetAt->shadedTexturedQuads, pageWords);
            paletteNumber = pageWords->paletteNumber;
            PsxColourToBgra(shadedTexturedQuadKept->red0, shadedTexturedQuadKept->green0, shadedTexturedQuadKept->blue0, alpha, (BgraColour *)thisColour0);
            PsxColourToBgra(shadedTexturedQuadKept->red1, shadedTexturedQuadKept->green1, shadedTexturedQuadKept->blue1, alpha, (BgraColour *)colour1);
            PsxColourToBgra(shadedTexturedQuadKept->red2, shadedTexturedQuadKept->green2, shadedTexturedQuadKept->blue2, alpha, (BgraColour *)colour2);
            PsxColourToBgra(shadedTexturedQuadKept->red3, shadedTexturedQuadKept->green3, shadedTexturedQuadKept->blue3, alpha, (BgraColour *)colour3);
            if (!primitiveOnScreen) {
                AddProjectedShadedTexturedQuad(thisColour0[0], colour1[0], colour2[0], colour3[0], (ClipPoint *)&gteClipX0, (ClipPoint *)gteClip1, (ClipPoint *)gteClip2, (ClipPoint *)gteClip3, shadedTexturedQuadKept->u0, shadedTexturedQuadKept->v0, shadedTexturedQuadKept->u1, shadedTexturedQuadKept->v1, shadedTexturedQuadKept->u2, shadedTexturedQuadKept->v2, shadedTexturedQuadKept->u3, shadedTexturedQuadKept->v3, paletteNumber, spriteSetAt->shadedTexturedQuads);
            } else {
                AddShadedTexturedScreenQuad(thisColour0[0], colour1[0], colour2[0], colour3[0], (float)shadedTexturedQuadKept->x0, (float)shadedTexturedQuadKept->y0, (float)shadedTexturedQuadKept->x1, (float)shadedTexturedQuadKept->y1, (float)shadedTexturedQuadKept->x2, (float)shadedTexturedQuadKept->y2, (float)shadedTexturedQuadKept->x3, (float)shadedTexturedQuadKept->y3, shadedTexturedQuadKept->u0, shadedTexturedQuadKept->v0, shadedTexturedQuadKept->u1, shadedTexturedQuadKept->v1, shadedTexturedQuadKept->u2, shadedTexturedQuadKept->v2, shadedTexturedQuadKept->u3, shadedTexturedQuadKept->v3, paletteNumber, depthHeld, curRhw, spriteSetAt->shadedTexturedQuads);
            }
            break;
        case 25:
            texturedRect = (PsxTexturedQuadBytes *)packet;
            SplitTexturePageWords(primitivePageWord, texturedRect->palette, *(int *)((char *)spriteSetAt + 44), pageWords);
            paletteNumber = pageWords->paletteNumber;
            PsxColourToBgra(texturedRect->red, texturedRect->green, texturedRect->blue, alpha, (BgraColour *)ownColour);
            if (!primitiveOnScreen) {
            } else {
                AddFlatTexturedRect(texturedRect->x0, texturedRect->y0, texturedRect->x1, texturedRect->y1, texturedRect->u0, texturedRect->v0, depthHeld, curRhw, ownColour[0], paletteNumber, (DrawingList *)*(int *)((char *)spriteSetAt + 44));
            }
            break;
        case 29:
            square8 = (PsxTexturedQuadBytes *)packet;
            SplitTexturePageWords(primitivePageWord, square8->palette, *(int *)((char *)spriteSetAt + 44), pageWords);
            paletteNumber = pageWords->paletteNumber;
            PsxColourToBgra(square8->red, square8->green, square8->blue, alpha, (BgraColour *)ownColour);
            if (!primitiveOnScreen) {
            } else {
                AddFlatTexturedRect(square8->x0, square8->y0, 8, 8, square8->u0, square8->v0, depthHeld, curRhw, ownColour[0], paletteNumber, (DrawingList *)*(int *)((char *)spriteSetAt + 44));
            }
            break;
        case 31:
            square16Kept = (PsxTexturedQuadBytes *)packet;
            SplitTexturePageWords(primitivePageWord, square16Kept->palette, *(int *)((char *)spriteSetAt + 44), pageWords);
            paletteNumber = pageWords->paletteNumber;
            PsxColourToBgra(square16Kept->red, square16Kept->green, square16Kept->blue, alpha, (BgraColour *)ownColour);
            if (!primitiveOnScreen) {
            } else {
                AddFlatTexturedRect(square16Kept->x0, square16Kept->y0, 16, 16, square16Kept->u0, square16Kept->v0, depthHeld, curRhw, ownColour[0], paletteNumber, (DrawingList *)*(int *)((char *)spriteSetAt + 44));
            }
        }
    }
    primitiveOnScreen = 0;
    primitiveBlendMode = 1;
    primitiveUsesExtra = 0;
    primitiveUsesNoDepth = 0;
}

/* WHAT IT DOES: Frees one set of sprites for PSX primitives.
 * HOW: Frees the six sprites without a texture and the set; those with a texture belong to
 *      others.
 * Entry: spriteSet the set or 0.
 * Exit: nothing. */
/* @implements 0x0066B7BB ff7 FreePrimitiveSpriteSet */
void FreePrimitiveSpriteSet(FreedPrimitiveSpriteSet *spriteSet)
{
    if (spriteSet) {
        FreeSprite(spriteSet->flatLines);
        FreeSprite(spriteSet->shadedLines);
        FreeSprite(spriteSet->flatTriangles);
        FreeSprite(spriteSet->flatSquares);
        FreeSprite(spriteSet->shadedTriangles);
        FreeSprite(spriteSet->shadedSquares);
        FreeMemory((int)spriteSet, "C:\\lib\\src\\graphics\\psxgraph.cpp", 0x775);
    }
}

/* WHAT IT DOES: Makes one set of sprites for PSX primitives.
 * HOW: Six sprites without a texture, all clipped and on the screen: lines with one colour and
 *      with a colour for each end (kinds 18 and 19), triangles and squares with one colour (0
 *      and 8) and with a colour for each corner (2 and 10). They hold lists of instances. The
 *      places for sprites with a texture stay empty.
 * Entry: blendMode the blend mode of all; frameCounter where the rounds are counted; kit the
 *        sprite kit.
 * Exit: the set, or 0 without memory. */
/* @implements 0x0066B835 ff7 CreatePrimitiveSpriteSet */
NewPrimitiveSpriteSet *CreatePrimitiveSpriteSet(int blendMode, int frameCounterArg, SoftwareRenderer *kit)
{
    GraphicsLoadOptions *loadOptions;
    int shapeKind;
    NewPrimitiveSpriteSet *theSpriteSet;
    int optionStore[29];

    loadOptions = (GraphicsLoadOptions *)optionStore;
    InitBlendLoadOptions(blendMode, loadOptions);
    loadOptions->textureKind = 1;
    loadOptions->frameCounter = frameCounterArg;
    loadOptions->stateFlags = 2;
    theSpriteSet = (NewPrimitiveSpriteSet *)AllocateClearedMemory(1, 56, "C:\\lib\\src\\graphics\\psxgraph.cpp", 0x788);
    if (theSpriteSet) {
        shapeKind = 18;
        *(int *)theSpriteSet = (int)CreateSprite(1, shapeKind, loadOptions, 0, kit);
        shapeKind = 19;
        *(int *)((char *)theSpriteSet + 12) = (int)CreateSprite(1, shapeKind, loadOptions, 0, kit);
        shapeKind = 0;
        *(int *)((char *)theSpriteSet + 24) = (int)CreateSprite(1, shapeKind, loadOptions, 0, kit);
        shapeKind = 8;
        *(int *)((char *)theSpriteSet + 28) = (int)CreateSprite(1, shapeKind, loadOptions, 0, kit);
        shapeKind = 2;
        theSpriteSet->shadedTriangles = (int)CreateSprite(1, shapeKind, loadOptions, 0, kit);
        shapeKind = 10;
        *(int *)((char *)theSpriteSet + 36) = (int)CreateSprite(1, shapeKind, loadOptions, 0, kit);
    }
    return theSpriteSet;
}

/* WHAT IT DOES: Frees the sprites that PSX primitives are added to.
 * HOW: Frees the five sets by blend mode, the extra set and the one without depth, then the
 *      list, whose address is cleared.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0066B978 ff7 FreePrimitiveSprites */
void FreePrimitiveSprites(void)
{
    int blendMode;

    if (primitiveSpriteSets) {
        for (blendMode = 0; blendMode < 5; blendMode++) {
            FreePrimitiveSpriteSet((FreedPrimitiveSpriteSet *)*(int *)((char *)primitiveSpriteSets + blendMode * 4));
        }
        FreePrimitiveSpriteSet((FreedPrimitiveSpriteSet *)*(int *)((char *)primitiveSpriteSets + 20));
        FreePrimitiveSpriteSet((FreedPrimitiveSpriteSet *)*(int *)((char *)primitiveSpriteSets + 24));
        FreeMemory(primitiveSpriteSets, "C:\\lib\\src\\graphics\\psxgraph.cpp", 0x7b1);
        primitiveSpriteSets = 0;
    }
}

/* WHAT IT DOES: Makes the sprites that PSX primitives are added to, one set for each blend
 *      mode.
 * HOW: Old ones are freed first. Sets are made for the modes 0, 1 and 4 only, 4 being the solid
 *      one. The extra set blends like 0, and its triangles and squares get the draw flag
 *      0x4000. The last set is solid and is drawn without looking at the depth.
 * Entry: frameCounter where the rounds are counted; kit the sprite kit.
 * Exit: 1, or 0 without memory. */
/* @implements 0x0066B9FE ff7 CreatePrimitiveSprites */
int CreatePrimitiveSprites(int frameCounter, int kit)
{
    int drawFlag;
    int extraSet;
    int i;
    int done;

    done = 0;
    if (primitiveSpriteSets) {
        FreePrimitiveSprites();
    }
    primitiveSpriteSets = (int)AllocateClearedMemory(1, 28, "C:\\lib\\src\\graphics\\psxgraph.cpp", 0x7c2);
    if (primitiveSpriteSets) {
        for (i = 0; i < 5; i++) {
            switch (i) {
            case 0:
                *(int *)((char *)primitiveSpriteSets + i * 4) = (int)CreatePrimitiveSpriteSet(i, frameCounter, (SoftwareRenderer *)kit);
                break;
            case 1:
                *(int *)((char *)primitiveSpriteSets + i * 4) = (int)CreatePrimitiveSpriteSet(i, frameCounter, (SoftwareRenderer *)kit);
                break;
            case 4:
                *(int *)((char *)primitiveSpriteSets + i * 4) = (int)CreatePrimitiveSpriteSet(i, frameCounter, (SoftwareRenderer *)kit);
            }
        }
        *(int *)((char *)primitiveSpriteSets + 20) = (int)CreatePrimitiveSpriteSet(0, frameCounter, (SoftwareRenderer *)kit);
        extraSet = *(int *)((char *)primitiveSpriteSets + 20);
        if (extraSet) {
            drawFlag = 0x4000;
            SetSpriteDrawFlags(drawFlag, *(int *)((char *)extraSet + 24));
            SetSpriteDrawFlags(drawFlag, *(int *)((char *)extraSet + 28));
        }
        *(int *)((char *)primitiveSpriteSets + 24) = (int)CreatePrimitiveSpriteSet(4, frameCounter, (SoftwareRenderer *)kit);
        done = 1;
    }
    return done;
}

/* WHAT IT DOES: Draws the six sprites without a texture of one set.
 * HOW: The leaving out of back faces is switched off while they are drawn.
 * Entry: spriteSet the set or 0.
 * Exit: nothing. */
/* @implements 0x0066BB63 ff7 DrawPrimitiveSpriteSet */
void DrawPrimitiveSpriteSet(DrawnPrimitiveSpriteSet *spriteSet)
{
    GraphicsState *graphics;

    if (spriteSet) {
        graphics = GetGraphicsState();
        SetRenderFeature(14, 1, graphics);
        DrawSpriteBlocks(spriteSet->flatLines, graphics);
        DrawSpriteBlocks(spriteSet->shadedLines, graphics);
        DrawSpriteBlocks(spriteSet->flatTriangles, graphics);
        DrawSpriteBlocks(spriteSet->flatSquares, graphics);
        DrawSpriteBlocks(spriteSet->shadedTriangles, graphics);
        DrawSpriteBlocks(spriteSet->shadedSquares, graphics);
        SetRenderFeature(14, 0, graphics);
    }
}

/* WHAT IT DOES: Draws the sprites of the PSX primitives that belong to a pass.
 * HOW: Pass 0 draws the solid set, 1 the half blended and the added one, 2 the extra set, and 3
 *      the last set with the test and the writing of the depth switched off.
 * Entry: pass 0 to 3.
 * Exit: nothing. */
/* @implements 0x0066BC0E ff7 DrawPrimitiveSprites */
void DrawPrimitiveSprites(int pass)
{
    GraphicsState *graphics;

    if (primitiveSpriteSets) {
        switch (pass) {
        case 0:
            DrawPrimitiveSpriteSet((DrawnPrimitiveSpriteSet *)*(int *)((char *)primitiveSpriteSets + 16));
            break;
        case 1:
            DrawPrimitiveSpriteSet((DrawnPrimitiveSpriteSet *)*(int *)primitiveSpriteSets);
            DrawPrimitiveSpriteSet((DrawnPrimitiveSpriteSet *)*(int *)((char *)primitiveSpriteSets + 4));
            break;
        case 2:
            DrawPrimitiveSpriteSet((DrawnPrimitiveSpriteSet *)*(int *)((char *)primitiveSpriteSets + 20));
            break;
        case 3:
            graphics = GetGraphicsState();
            SetRenderFeature(15, 0, graphics);
            SetRenderFeature(16, 0, graphics);
            DrawPrimitiveSpriteSet((DrawnPrimitiveSpriteSet *)*(int *)((char *)primitiveSpriteSets + 24));
            SetRenderFeature(15, 1, graphics);
            SetRenderFeature(16, 1, graphics);
        }
    }
}

/* WHAT IT DOES: Mixes a colour with the far colour.
 * HOW: Both colours are made floats, MixColours mixes them by the share and the three results
 *      are stored with the first and the third exchanged. The alpha of both is 255.
 * Entry: colour the colour; share the share of the far colour, 4096 for all of it; target the
 *        place for the result.
 * Exit: the three bytes of the target are the mixed colour. */
/* @implements 0x0066BCF7 ff7 PsxDpqColour */
void PsxDpqColour(ColourBytes *colour, int share, ColourBytes *target)
{
    int farColourKept;
    float farBlue;
    float farGreen;
    float farRedNow;
    int farAlphaWord;
    float myNearBlue;
    float nearGreen;
    float nearRed;
    int thisNearAlpha;
    float farShare;
    u8 thisMixed[4];
    u8 oneFarBytes[4];

    if (share >= 0x1000) {
        farShare = 1.0f;
    } else {
        farShare = (float)share / 4096.0f;
    }
    myNearBlue = (float)colour->blue;
    nearGreen = (float)colour->green;
    nearRed = (float)colour->red;
    thisNearAlpha = 0x437f0000;
    farColourKept = PsxGetFarColour();
    *(int *)oneFarBytes = farColourKept;
    farBlue = (float)oneFarBytes[0];
    farGreen = (float)oneFarBytes[1];
    farRedNow = (float)oneFarBytes[2];
    farAlphaWord = 0x437f0000;
    ((int (*)(float, int, int, int, int))MixColours)(1.0f - farShare, *(int *)&farShare, (int)&farBlue, (int)&myNearBlue, (int)thisMixed);
    target->red = thisMixed[2];
    target->green = thisMixed[1];
    target->blue = thisMixed[0];
}

/* WHAT IT DOES: Mixes three colours with the far colour.
 * HOW: Calls PsxDpqColour for each with the same share.
 * Entry: colour0 to colour2 the colours; share the share of the far colour, 4096 for all of it;
 *        target0 to target2 take the results.
 * Exit: nothing. */
/* @implements 0x0066BDE1 ff7 PsxDpqColour3 */
void PsxDpqColour3(ColourBytes *colour0, ColourBytes *colour1, ColourBytes *colour2, int share, ColourBytes *target0, ColourBytes *target1, ColourBytes *target2)
{
    PsxDpqColour(colour0, share, target0);
    PsxDpqColour(colour1, share, target1);
    PsxDpqColour(colour2, share, target2);
}

/* WHAT IT DOES: Switches the drawing of PSX primitives on or off.
 * HOW: Stores the switch that DrawPsxPrimitive looks at.
 * Entry: drawingOn 1 or 0.
 * Exit: nothing. */
/* @implements 0x0066BE22 ff7 SetPrimitiveDrawing */
void SetPrimitiveDrawing(int drawingOn)
{
    primitiveDrawingOn = drawingOn;
}

/* WHAT IT DOES: Says whether PSX primitives are drawn.
 * HOW: Reads the switch.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x0066BE2F ff7 IsPrimitiveDrawingOn */
int IsPrimitiveDrawingOn(void)
{
    return primitiveDrawingOn;
}
