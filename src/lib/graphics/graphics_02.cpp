#include "game.h"

/* WHAT IT DOES: Does nothing. Nothing calls it.
 * HOW: The routine is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0068B6D0 ff7 EmptyEffectRoutine */
void EmptyEffectRoutine(void)
{
}

/* WHAT IT DOES: Sets the start values of an effect on the vertices.
 * HOW: Clears the switches and the colour, the texture and the table of palette numbers for the
 *      parts, and sets the way of lighting. The other values stay.
 * Entry: the way of lighting and the effect.
 * Exit: nothing. */
/* @implements 0x0068B6D5 ff7 InitVertexEffect */
void InitVertexEffect(int lightWay, ModelDrawState *effect)
{
    ClearedWords *fourWords;

    fourWords = (ClearedWords *)effect;
    fourWords->firstWord = 0;
    fourWords->secondWord = 0;
    effect->lightMode = lightWay;
    effect->texture = 0;
    fourWords = (ClearedWords *)((int)effect + 52);
    fourWords->firstWord = 0;
    fourWords->secondWord = 0;
    fourWords->thirdWord = 0;
    fourWords->fourthWord = 0;
}

/* WHAT IT DOES: Gives the vertices of a part the texture places of its file again.
 * HOW: Locks the vertices and copies both values.
 * Entry: the number of the part and its polygon set.
 * Exit: nothing is changed when the part has no texture places. */
/* @implements 0x0068B738 ff7 RestoreTexturePlaces */
void RestoreTexturePlaces(int partNumber, DrawnPolygonSet *polygonSet)
{
    int index;
    ScreenVertex *theVertex;
    TexturePlace *sourcePlace;
    LockedVertices *partVertices;
    GraphicsState *state;

    state = GetGraphicsState();
    partVertices = LockVertexBuffer(partNumber, polygonSet, state);
    if (partVertices) {
        if (partVertices->texturePlaces) {
            sourcePlace = partVertices->texturePlaces;
            theVertex = partVertices->vertices;
            for (index = 0; index < partVertices->numVertices; index++) {
                *(float *)&theVertex->u = sourcePlace->textureU;
                *(float *)&theVertex->v = sourcePlace->textureV;
                theVertex++;
                sourcePlace++;
            }
        }
        UnlockVertexBuffer(partNumber, polygonSet, state);
    }
}

/* WHAT IT DOES: Moves the texture on a part.
 * HOW: Adds the two distances to the texture places of the file; a value from 1 on is taken
 *      back by 1.
 * Entry: the distance across and down as parts of the texture, the number of the part and its
 *        polygon set.
 * Exit: nothing is changed when the part has no texture places. */
/* @implements 0x0068B7DE ff7 ScrollTexturePlaces */
void ScrollTexturePlaces(float scrollAcross, float scrollDown, int partNumber, DrawnPolygonSet *polygonSet)
{
    int index;
    ScreenVertex *theVertex;
    TexturePlace *sourcePlace;
    LockedVertices *partVertices;
    GraphicsState *state;

    state = GetGraphicsState();
    partVertices = LockVertexBuffer(partNumber, polygonSet, state);
    if (partVertices) {
        if (partVertices->texturePlaces) {
            sourcePlace = partVertices->texturePlaces;
            theVertex = partVertices->vertices;
            for (index = 0; index < partVertices->numVertices; index++) {
                *(float *)&theVertex->u = sourcePlace->textureU + scrollAcross;
                if (*(float *)&theVertex->u >= 1.0f) {
                    *(float *)&theVertex->u -= 1.0f;
                }
                *(float *)&theVertex->v = sourcePlace->textureV + scrollDown;
                if (*(float *)&theVertex->v >= 1.0f) {
                    *(float *)&theVertex->v -= 1.0f;
                }
                theVertex++;
                sourcePlace++;
            }
        }
        UnlockVertexBuffer(partNumber, polygonSet, state);
    }
}

/* WHAT IT DOES: Gives the vertices of a part the heights in the texture of its file again.
 * HOW: Locks the vertices and copies only the second value.
 * Entry: the number of the part and its polygon set.
 * Exit: nothing is changed when the part has no texture places. */
/* @implements 0x0068B8DF ff7 RestoreTextureHeights */
void RestoreTextureHeights(int partNumber, DrawnPolygonSet *polygonSet)
{
    int index;
    ScreenVertex *theVertex;
    TexturePlace *sourcePlace;
    LockedVertices *partVertices;
    GraphicsState *state;

    state = GetGraphicsState();
    partVertices = LockVertexBuffer(partNumber, polygonSet, state);
    if (partVertices) {
        if (partVertices->texturePlaces) {
            sourcePlace = partVertices->texturePlaces;
            theVertex = partVertices->vertices;
            for (index = 0; index < partVertices->numVertices; index++) {
                *(float *)&theVertex->v = sourcePlace->textureV;
                theVertex++;
                sourcePlace++;
            }
        }
        UnlockVertexBuffer(partNumber, polygonSet, state);
    }
}

/* WHAT IT DOES: Turns the texture on a part upside down.
 * HOW: Each height in the texture is taken away from the given one.
 * Entry: the height that is mirrored from, the number of the part and its polygon set.
 * Exit: nothing is changed when the part has no texture places. */
/* @implements 0x0068B97A ff7 MirrorTextureHeights */
void MirrorTextureHeights(float mirrorHeight, int partNumber, DrawnPolygonSet *polygonSet)
{
    int index;
    ScreenVertex *theVertex;
    TexturePlace *sourcePlace;
    LockedVertices *partVertices;
    GraphicsState *state;

    state = GetGraphicsState();
    partVertices = LockVertexBuffer(partNumber, polygonSet, state);
    if (partVertices) {
        if (partVertices->texturePlaces) {
            sourcePlace = partVertices->texturePlaces;
            theVertex = partVertices->vertices;
            for (index = 0; index < partVertices->numVertices; index++) {
                *(float *)&theVertex->v = mirrorHeight - sourcePlace->textureV;
                theVertex++;
                sourcePlace++;
            }
        }
        UnlockVertexBuffer(partNumber, polygonSet, state);
    }
}

/* WHAT IT DOES: Works an effect into the vertices and the texture of one part.
 * HOW: The way of lighting decides about the colours: 1 the opacity only, 5 one colour, 8 the
 *      colours times the opacity byte, 9 a mix with a colour, 10 the colours times a factor, 15
 *      the colours of the file again. 11, 12 and 13 mix, scale and multiply like that, but in
 *      the palette when the texture has one; the effect holds palette numbers for 16 parts, and
 *      later parts are left alone. 16, 17 and 18 call the hook routine of the effect for every
 *      vertex. After that come the switches for another texture, for moving it, for turning it
 *      upside down and for another palette.
 * Entry: the number of the part, its polygon set and the effect.
 * Exit: nothing. */
/* @implements 0x0068BA18 ff7 ApplyVertexEffect */
void ApplyVertexEffect(int partNumber, DrawnPolygonSet *polygonSet, ModelDrawState *effect)
{
    int curMultiplier[4];
    float blue;
    float green;
    float red;
    int opacity;
    float factor;

    switch (effect->lightMode) {
    case 0:
        break;
    case 1:
        SetPartOpacity(*(u8 *)((char *)effect + 11), partNumber, polygonSet);
        break;
    case 5:
        SetPartColour(effect->colour, partNumber, polygonSet);
        break;
    case 8:
        ScalePartColours(*(u8 *)((char *)effect + 11), partNumber, polygonSet);
        break;
    case 9:
        factor = (float)*(u8 *)((char *)effect + 11) * 0.003921569f;
        blue = (float)*(u8 *)((char *)effect + 8);
        green = (float)*(u8 *)((char *)effect + 9);
        red = (float)*(u8 *)((char *)effect + 10);
        opacity = 0x437f0000;
        MixPartColours(*(int *)&factor, 1.0f - factor, (int)&blue, partNumber, polygonSet);
        break;
    case 10:
        factor = (float)*(u8 *)((char *)effect + 11) * 0.003921569f;
        ScalePartFloatColours(*(int *)&factor, partNumber, polygonSet);
        break;
    case 11:
        factor = (float)*(u8 *)((char *)effect + 11) * 0.003921569f;
        blue = (float)*(u8 *)((char *)effect + 8);
        green = (float)*(u8 *)((char *)effect + 9);
        red = (float)*(u8 *)((char *)effect + 10);
        opacity = 0x437f0000;
        if (partNumber < 16) {
            MixPartOrPalette(*(int *)&factor, 1.0f - factor, (int)&blue, *(u8 *)((char *)effect + partNumber + 52), partNumber, polygonSet);
        }
        break;
    case 12:
        factor = (float)*(u8 *)((char *)effect + 11) * 0.003921569f;
        if (partNumber < 16) {
            ScalePartOrPalette(*(int *)&factor, *(u8 *)((char *)effect + partNumber + 52), partNumber, polygonSet);
        }
        break;
    case 13:
        if (partNumber < 16) {
            ColourToFloats(effect->colour, (FloatColour *)curMultiplier);
            MultiplyPartOrPalette((int)curMultiplier, *(u8 *)((char *)effect + partNumber + 52), partNumber, polygonSet);
        }
        break;
    case 15:
        RestorePartColours(partNumber, polygonSet);
        break;
    case 16:
        CallPartColourHook(effect->vertexHook, effect, partNumber, polygonSet);
        break;
    case 17:
        CallPartVertexHook(effect->vertexHook, partNumber, polygonSet);
        break;
    case 18:
        CallPartLitVertexHook(effect->vertexHook, partNumber, polygonSet);
    }
    switch (effect->textureOn) {
    case 0:
        break;
    case 1:
        UseTexturedRenderState(effect->texture, GetGraphicsState());
    }
    switch (effect->scrollMode) {
    case 0:
        break;
    case 1:
        RestoreTexturePlaces(partNumber, polygonSet);
        break;
    case 2:
        ((int (*)(int, int, int, int))ScrollTexturePlaces)(*(int *)&effect->scrollU, *(int *)&effect->scrollV, partNumber, (int)polygonSet);
    }
    switch (effect->mirrorMode) {
    case 0:
        break;
    case 1:
        RestoreTextureHeights(partNumber, polygonSet);
        break;
    case 2:
        ((int (*)(int, int, int))MirrorTextureHeights)(*(int *)&effect->scrollV, partNumber, (int)polygonSet);
    }
    switch (effect->paletteOn) {
    case 0:
        break;
    case 1:
        SelectTexturePalette(effect->palette, (RenderStateForm *)effect->texture);
    }
}

/* WHAT IT DOES: Works an effect into all parts of a polygon set.
 * HOW: Marks the set as drawn with an effect and calls ApplyVertexEffect for each part.
 * Entry: the effect and the polygon set, which may be 0.
 * Exit: nothing. */
/* @implements 0x0068BDEF ff7 ApplyPolygonSetEffect */
void ApplyPolygonSetEffect(ModelDrawState *effect, DrawnPolygonSet *polygonSet)
{
    int partNumber;

    if (polygonSet) {
        polygonSet->effectOn = 1;
        polygonSet->effect = effect;
        for (partNumber = 0; partNumber < *(int *)((char *)polygonSet + 16); partNumber++) {
            ApplyVertexEffect(partNumber, polygonSet, effect);
        }
    }
}
