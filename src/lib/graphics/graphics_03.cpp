#include "game.h"

/* The part of the light record that holds the fog. */
struct FogState {
    char _00[380];
    int kind;
    int farColor;           /* from farDepth on */
    float depth;
    int color;              /* what belongs to depth */
    float nearDepth;        /* up to here there is no fog */
    float farDepth;
    char _194[8];
    int matrix;
    float scale;            /* from a depth to an entry of colors */
    int colors[1];
};

/* WHAT IT DOES: Goes through the vertices of a part and changes nothing.
 * HOW: Locks the vertices, steps through both lists and unlocks them.
 * Entry: the number of the part and its polygon set.
 * Exit: nothing. */
/* @implements 0x0068BE50 ff7 WalkPartVertices */
void WalkPartVertices(int partNumber, DrawnPolygonSet *polygonSet)
{
    int index;
    ScreenVertex *vertex;
    LitVertex *theLitVertex;
    LockedVertices *partVertices;
    GraphicsState *state;

    state = GetGraphicsState();
    partVertices = LockVertexBuffer(partNumber, polygonSet, state);
    if (partVertices) {
        theLitVertex = partVertices->litVertices;
        if (theLitVertex) {
            vertex = partVertices->vertices;
            for (index = 0; index < partVertices->numVertices; index++) {
                theLitVertex++;
                vertex++;
            }
        }
        UnlockVertexBuffer(partNumber, polygonSet, state);
    }
}

/* WHAT IT DOES: Goes through the vertices of all parts of a polygon set and changes nothing.
 *      Nothing calls it.
 * HOW: Calls WalkPartVertices for each part.
 * Entry: the polygon set; it may be 0.
 * Exit: nothing. */
/* @implements 0x0068BEDC ff7 WalkSetVertices */
void WalkSetVertices(int polygonSet)
{
    int partNumber;

    if (polygonSet) {
        for (partNumber = 0; partNumber < *(int *)((char *)polygonSet + 16); partNumber++) {
            WalkPartVertices(partNumber, (DrawnPolygonSet *)polygonSet);
        }
    }
}

/* The nearest whole number to a product, the even one of two that are as near, and 0x80000000 for what does not
   fit: what the processor's own rounding gives, which the original's assembly uses in the functions below. */
static int RoundProduct(double product)
{
    int whole;

    if (!(product >= -2147483648.5) || !(product < 2147483647.5)) {
        return 0x80000000;
    }
    whole = (int)product;
    product -= whole;
    if (product > 0.5 || (product == 0.5 && (whole & 1))) {
        whole++;
    } else if (product < -0.5 || (product == -0.5 && (whole & 1))) {
        whole--;
    }
    return whole;
}

/* WHAT IT DOES: Adds two colours and stores the sum as bytes.
 * HOW: The rounding is hand-written assembly in the original. Every sum is kept between 0 and
 *      1, then multiplied by 255 and rounded.
 * Entry: two colours of three floats, the place for three bytes.
 * Exit: nothing; three bytes are written. */
/* @behaves 0x0068BF19 ff7 AddColoursToBytes */
void AddColoursToBytes(int first, int second, int result)
{
    float sum;
    int i;

    for (i = 2; i >= 0; i--) {
        sum = ((float *)second)[i] + ((float *)first)[i];
        if (sum < 0.0f) {
            sum = 0.0f;
        }
        if (sum > 1.0f) {
            sum = 1.0f;
        }
        sum *= 255.0f;
        ((u8 *)result)[i] = (u8)RoundFloatToInt(sum);
    }
}

/* WHAT IT DOES: Multiplies two colours with each other and stores the product as bytes.
 * HOW: The rounding is hand-written assembly in the original. Every product is multiplied by
 *      255 and rounded.
 * Entry: two colours of three floats, the place for three bytes.
 * Exit: nothing; three bytes are written. */
/* @behaves 0x0068C02E ff7 MultiplyColoursToBytes */
void MultiplyColoursToBytes(int first, int second, int result)
{
    float product;
    int i;

    for (i = 2; i >= 0; i--) {
        product = ((float *)second)[i] * ((float *)first)[i] * 255.0f;
        ((u8 *)result)[i] = (u8)RoundFloatToInt(product);
    }
}

/* WHAT IT DOES: Multiplies two colours with each other and stores the product as bytes.
 * HOW: The rounding is hand-written assembly in the original. Both colours go from 0 to 255, so
 *      every product is multiplied by 1 / 255 and rounded.
 * Entry: two colours of three floats, the place for three bytes.
 * Exit: nothing; three bytes are written. */
/* @behaves 0x0068C0A7 ff7 MultiplyByteRangeColours */
void MultiplyByteRangeColours(int first, int second, int result)
{
    float product;
    int i;

    for (i = 2; i >= 0; i--) {
        product = ((float *)second)[i] * ((float *)first)[i] * 0.003921568859368563f;
        ((u8 *)result)[i] = (u8)RoundFloatToInt(product);
    }
}

/* WHAT IT DOES: Lights a vertex and stores its colour as bytes. Nothing is known to reach it.
 * HOW: The lights count red, green, blue and the bytes blue, green, red, so the two run against
 *      each other. The rounding is hand-written assembly in the original. The products of the
 *      normal with the rows of the light matrix give the strength of the three channels: below
 *      0 the byte is 0, from 1 on it is the byte of the colour itself, in between it is the
 *      rounded product with the scale.
 * Entry: light matrix, normal, scale of the three channels, the full colour as bytes, the place
 *        for three bytes.
 * Exit: nothing; three bytes are written. */
/* @behaves 0x0068C120 ff7 LightVertexFullColour */
void LightVertexFullColour(int lights, int normal, float *scale, u8 *full, u8 *result)
{
    float light[3];
    float value;
    float lit;
    int i;

    MultiplyByRows(lights, normal, (int)light);
    for (i = 2; i >= 0; i--) {
        lit = light[2 - i];
        if (lit < 0.0f) {
            result[i] = 0;
        } else if (!(lit < 1.0f)) {
            result[i] = full[i];
        } else {
            value = scale[i] * lit;
            result[i] = (u8)RoundFloatToInt(value);
        }
    }
}

/* WHAT IT DOES: Lights a vertex and stores its colour as bytes.
 * HOW: The lights count red, green, blue and the bytes blue, green, red, so the two run against
 *      each other. The rounding is hand-written assembly in the original. The products of the
 *      normal with the rows of the light matrix give the strength of the three channels: below
 *      0 the byte is 0, otherwise it is the product with the scale, rounded and at most 255.
 * Entry: light matrix, normal, scale of the three channels, a value that is not used, the place
 *        for three bytes.
 * Exit: nothing; three bytes are written. */
/* @behaves 0x0068C235 ff7 LightVertex */
void LightVertex(int lights, int normal, int scale, int unused, int result)
{
    float light[3];
    float value;
    float lit;
    int i;

    MultiplyByRows(lights, normal, (int)light);
    for (i = 2; i >= 0; i--) {
        lit = light[2 - i];
        if (lit < 0.0f) {
            ((u8 *)result)[i] = 0;
        } else {
            value = ((float *)scale)[i] * lit;
            if (!(value < 255.0f)) {
                ((u8 *)result)[i] = 255;
            } else {
                ((u8 *)result)[i] = (u8)RoundFloatToInt(value);
            }
        }
    }
}

/* WHAT IT DOES: Lights a vertex that has a colour of its own and stores the result as bytes.
 * HOW: The lights count red, green, blue and the bytes blue, green, red, so the two run against
 *      each other. The rounding is hand-written assembly in the original. The products of the
 *      normal with the rows of the light matrix give the strength of the three channels: below
 *      0 the byte is 0. The product with the scale is compared with 255: from there on the byte
 *      is the one of the colour itself, below it is rounded after the factor of the channel.
 * Entry: the colour as bytes in a word, its factors, light matrix, normal, scale of the three
 *        channels, a value that is not used, the place for three bytes.
 * Exit: nothing; three bytes are written. */
/* @behaves 0x0068C33C ff7 LightColouredVertex */
void LightColouredVertex(int color, int factors, int lights, int normal, int scale, int unused, int result)
{
    float light[3];
    float value;
    float lit;
    int i;

    MultiplyByRows(lights, normal, (int)light);
    for (i = 2; i >= 0; i--) {
        lit = light[2 - i];
        if (lit < 0.0f) {
            ((u8 *)result)[i] = 0;
        } else {
            value = ((float *)scale)[i] * lit;
            if (!(value < 255.0f)) {
                ((u8 *)result)[i] = ((u8 *)&color)[i];
            } else {
                ((u8 *)result)[i] = (u8)RoundProduct(value * ((float *)factors)[i]);
            }
        }
    }
}

/* WHAT IT DOES: Lights a vertex, not below the ambient light, and stores its colour as bytes.
 * HOW: The lights count red, green, blue and the bytes blue, green, red, so the two run against
 *      each other. The rounding is hand-written assembly in the original. The products of the
 *      normal with the rows of the light matrix give the strength of the three channels. Below
 *      the fourth number of the row that number stands in its place. The product with the scale
 *      is rounded and at most 255; the check is left out for the fourth number.
 * Entry: light matrix, normal, scale of the three channels, a value that is not used, the place
 *        for three bytes.
 * Exit: nothing; three bytes are written. */
/* @behaves 0x0068C45A ff7 LightVertexAboveAmbient */
void LightVertexAboveAmbient(int lights, int normal, int scale, int unused, int result)
{
    float light[3];
    float value;
    float lit;
    float ambient;
    int i;

    MultiplyByRows(lights, normal, (int)light);
    for (i = 2; i >= 0; i--) {
        lit = light[2 - i];
        ambient = ((float (*)[4])lights)[2 - i][3];
        if (lit < ambient) {
            value = ((float *)scale)[i] * ambient;
            ((u8 *)result)[i] = (u8)RoundFloatToInt(value);
        } else {
            value = ((float *)scale)[i] * lit;
            if (!(value < 255.0f)) {
                ((u8 *)result)[i] = 255;
            } else {
                ((u8 *)result)[i] = (u8)RoundFloatToInt(value);
            }
        }
    }
}

/* WHAT IT DOES: Lights a vertex that has a colour of its own, not below the ambient light, and
 *      stores the result as bytes.
 * HOW: The lights count red, green, blue and the bytes blue, green, red, so the two run against
 *      each other. The rounding is hand-written assembly in the original. The products of the
 *      normal with the rows of the light matrix give the strength of the three channels. Below
 *      the fourth number of the row that number stands in its place. The product with the scale
 *      is rounded after the factor of the channel; from 255 on the byte is the one of the
 *      colour itself. The check is left out for the fourth number.
 * Entry: the colour as bytes in a word, its factors, light matrix, normal, scale of the three
 *        channels, a value that is not used, the place for three bytes.
 * Exit: nothing; three bytes are written. */
/* @behaves 0x0068C5A5 ff7 LightColouredVertexAboveAmbient */
void LightColouredVertexAboveAmbient(int color, int factors, int lights, int normal, int scale, int unused, int result)
{
    float light[3];
    float value;
    float lit;
    float ambient;
    int i;

    MultiplyByRows(lights, normal, (int)light);
    for (i = 2; i >= 0; i--) {
        lit = light[2 - i];
        ambient = ((float (*)[4])lights)[2 - i][3];
        if (lit < ambient) {
            value = ((float *)scale)[i] * ambient;
            ((u8 *)result)[i] = (u8)RoundProduct(value * ((float *)factors)[i]);
        } else {
            value = ((float *)scale)[i] * lit;
            if (!(value < 255.0f)) {
                ((u8 *)result)[i] = ((u8 *)&color)[i];
            } else {
                ((u8 *)result)[i] = (u8)RoundProduct(value * ((float *)factors)[i]);
            }
        }
    }
}

/* WHAT IT DOES: Gives all vertices of a part one colour.
 * HOW: Locks the vertices and writes the colour into each.
 * Entry: the colour, the number of the part and its polygon set.
 * Exit: nothing. */
/* @implements 0x0068C718 ff7 SetPartColour */
void SetPartColour(int newColour, int partNumber, DrawnPolygonSet *polygonSet)
{
    int index;
    ScreenVertex *vertex;
    LockedVertices *partVertices;
    GraphicsState *state;

    state = GetGraphicsState();
    partVertices = LockVertexBuffer(partNumber, polygonSet, state);
    if (partVertices) {
        vertex = partVertices->vertices;
        for (index = 0; index < partVertices->numVertices; index++) {
            vertex->colour = newColour;
            vertex++;
        }
        UnlockVertexBuffer(partNumber, polygonSet, state);
    }
}

/* WHAT IT DOES: Sets the opacity of all vertices of a part.
 * HOW: Changes only the highest byte of each colour.
 * Entry: the opacity from 0 to 255, the number of the part and its polygon set.
 * Exit: nothing. */
/* @implements 0x0068C795 ff7 SetPartOpacity */
void SetPartOpacity(u8 opacity, int partNumber, DrawnPolygonSet *polygonSet)
{
    int index;
    ScreenVertex *vertex;
    int theColour[1];
    LockedVertices *partVertices;
    GraphicsState *state;

    state = GetGraphicsState();
    partVertices = LockVertexBuffer(partNumber, polygonSet, state);
    if (partVertices) {
        vertex = partVertices->vertices;
        for (index = 0; index < partVertices->numVertices; index++) {
            theColour[0] = vertex->colour;
            *(u8 *)((char *)theColour + 3) = opacity;
            vertex->colour = theColour[0];
            vertex++;
        }
        UnlockVertexBuffer(partNumber, polygonSet, state);
    }
}

/* WHAT IT DOES: Makes the colours of a part darker.
 * HOW: Multiplies the three bytes of each colour before lighting by the strength and divides by
 *      255. The opacity becomes 255.
 * Entry: the strength from 0 to 255, the number of the part and its polygon set.
 * Exit: nothing is changed when the part has no vertices for lighting. */
/* @implements 0x0068C821 ff7 ScalePartColours */
void ScalePartColours(int strength, int partNumber, DrawnPolygonSet *polygonSet)
{
    int index;
    ScreenVertex *vertex;
    u8 colourThenPlaceStore[8];
    LockedVertices *partVertices;
    GraphicsState *state;

    state = GetGraphicsState();
    partVertices = LockVertexBuffer(partNumber, polygonSet, state);
    if (partVertices) {
        *(int *)((char *)colourThenPlaceStore + 4) = (int)partVertices->litVertices;
        if (*(int *)((char *)colourThenPlaceStore + 4)) {
            vertex = partVertices->vertices;
            for (index = 0; index < partVertices->numVertices; index++) {
                *(int *)colourThenPlaceStore = *(int *)((char *)*(int *)((char *)colourThenPlaceStore + 4) + 20);
                colourThenPlaceStore[3] = 255;
                colourThenPlaceStore[2] = colourThenPlaceStore[2] * strength / 255;
                colourThenPlaceStore[1] = colourThenPlaceStore[1] * strength / 255;
                colourThenPlaceStore[0] = colourThenPlaceStore[0] * strength / 255;
                vertex->colour = *(int *)colourThenPlaceStore;
                *(int *)((char *)colourThenPlaceStore + 4) += 24;
                vertex++;
            }
        }
        UnlockVertexBuffer(partNumber, polygonSet, state);
    }
}

/* WHAT IT DOES: Lets a hook routine change the colour of every vertex of a part.
 * HOW: Locks the vertices and calls the routine for each with the place of the colour and the
 *      effect.
 * Entry: the routine, the effect, the number of the part and its polygon set.
 * Exit: nothing. */
/* @implements 0x0068C913 ff7 CallPartColourHook */
void CallPartColourHook(int hook, ModelDrawState *effect, int partNumber, DrawnPolygonSet *polygonSet)
{
    int index;
    ScreenVertex *vertex;
    LockedVertices *partVertices;
    GraphicsState *state;

    state = GetGraphicsState();
    partVertices = LockVertexBuffer(partNumber, polygonSet, state);
    if (partVertices) {
        vertex = partVertices->vertices;
        for (index = 0; index < partVertices->numVertices; index++) {
            ((int (*)(int, int))hook)((int)vertex + 16, (int)effect);
            vertex++;
        }
        UnlockVertexBuffer(partNumber, polygonSet, state);
    }
}

/* WHAT IT DOES: Lets a hook routine change the colour of every vertex of a part by its place.
 * HOW: Locks the vertices and calls the routine for each with the vertex and the place of its
 *      colour.
 * Entry: the routine, the number of the part and its polygon set.
 * Exit: nothing. */
/* @implements 0x0068C998 ff7 CallPartVertexHook */
void CallPartVertexHook(int hook, int partNumber, DrawnPolygonSet *polygonSet)
{
    int index;
    ScreenVertex *vertex;
    LockedVertices *partVertices;
    GraphicsState *state;

    state = GetGraphicsState();
    partVertices = LockVertexBuffer(partNumber, polygonSet, state);
    if (partVertices) {
        vertex = partVertices->vertices;
        for (index = 0; index < partVertices->numVertices; index++) {
            ((int (*)(int, int))hook)((int)vertex, (int)vertex + 16);
            vertex++;
        }
        UnlockVertexBuffer(partNumber, polygonSet, state);
    }
}

/* WHAT IT DOES: Lets a hook routine work out the colour of every vertex of a part from the
 *      colour before lighting.
 * HOW: Locks the vertices and calls the routine for each with the place of the colour before
 *      lighting, the vertex and the place of its colour.
 * Entry: the routine, the number of the part and its polygon set.
 * Exit: nothing is changed when the part has no vertices for lighting. */
/* @implements 0x0068CA1D ff7 CallPartLitVertexHook */
void CallPartLitVertexHook(int hook, int partNumber, DrawnPolygonSet *polygonSet)
{
    int index;
    ScreenVertex *vertex;
    LitVertex *theLitVertex;
    LockedVertices *partVertices;
    GraphicsState *state;

    state = GetGraphicsState();
    partVertices = LockVertexBuffer(partNumber, polygonSet, state);
    if (partVertices) {
        theLitVertex = partVertices->litVertices;
        if (theLitVertex) {
            vertex = partVertices->vertices;
            for (index = 0; index < partVertices->numVertices; index++) {
                ((int (*)(int, int, int))hook)((int)theLitVertex + 20, (int)vertex, (int)vertex + 16);
                theLitVertex++;
                vertex++;
            }
        }
        UnlockVertexBuffer(partNumber, polygonSet, state);
    }
}

/* WHAT IT DOES: Gives the vertices of a part their colours before lighting again.
 * HOW: Locks the vertices and copies the colours.
 * Entry: the number of the part and its polygon set.
 * Exit: nothing is changed when the part has no vertices for lighting. */
/* @implements 0x0068CAC1 ff7 RestorePartColours */
void RestorePartColours(int partNumber, DrawnPolygonSet *polygonSet)
{
    int index;
    ScreenVertex *vertex;
    LitVertex *theLitVertex;
    LockedVertices *partVertices;
    GraphicsState *state;

    state = GetGraphicsState();
    partVertices = LockVertexBuffer(partNumber, polygonSet, state);
    if (partVertices) {
        theLitVertex = partVertices->litVertices;
        if (theLitVertex) {
            vertex = partVertices->vertices;
            for (index = 0; index < partVertices->numVertices; index++) {
                vertex->colour = theLitVertex->colour;
                vertex++;
                theLitVertex++;
            }
        }
        UnlockVertexBuffer(partNumber, polygonSet, state);
    }
}

/* WHAT IT DOES: Takes the present colours of a part as its colours before lighting.
 * HOW: Copies the colour of each vertex and makes the floats for the lighting from it.
 * Entry: the number of the part and its polygon set.
 * Exit: nothing is changed when the part has no vertices for lighting. */
/* @implements 0x0068CB59 ff7 KeepPartColours */
void KeepPartColours(int partNumber, DrawnPolygonSet *polygonSet)
{
    int index;
    ScreenVertex *vertex;
    LitVertex *theLitVertex;
    LockedVertices *partVertices;
    GraphicsState *state;

    state = GetGraphicsState();
    partVertices = LockVertexBuffer(partNumber, polygonSet, state);
    if (partVertices) {
        theLitVertex = partVertices->litVertices;
        if (theLitVertex) {
            vertex = partVertices->vertices;
            for (index = 0; index < partVertices->numVertices; index++) {
                theLitVertex->colour = vertex->colour;
                ColourToFloats(theLitVertex->colour, (FloatColour *)((int)theLitVertex + 4));
                vertex++;
                theLitVertex++;
            }
        }
        UnlockVertexBuffer(partNumber, polygonSet, state);
    }
}

/* WHAT IT DOES: Gives all vertices of a polygon set one colour.
 * HOW: Calls SetPartColour for each part.
 * Entry: the colour and the polygon set, which may be 0.
 * Exit: nothing. */
/* @implements 0x0068CC07 ff7 SetPolygonSetColour */
void SetPolygonSetColour(int colour, int polygonSet)
{
    int partNumber;

    if (polygonSet) {
        for (partNumber = 0; partNumber < *(int *)((char *)polygonSet + 16); partNumber++) {
            SetPartColour(colour, partNumber, (DrawnPolygonSet *)polygonSet);
        }
    }
}

/* WHAT IT DOES: Sets the opacity of all vertices of a polygon set. Nothing calls it.
 * HOW: Calls SetPartOpacity for each part.
 * Entry: the opacity from 0 to 255 and the polygon set, which may be 0.
 * Exit: nothing. */
/* @implements 0x0068CC48 ff7 SetPolygonSetOpacity */
void SetPolygonSetOpacity(u8 opacity, int polygonSet)
{
    int partNumber;

    if (polygonSet) {
        for (partNumber = 0; partNumber < *(int *)((char *)polygonSet + 16); partNumber++) {
            SetPartOpacity(opacity, partNumber, (DrawnPolygonSet *)polygonSet);
        }
    }
}

/* WHAT IT DOES: Multiplies the present colours of a polygon set by a colour.
 * HOW: Both colours are turned into floats from 0 to 1 and the product is stored as bytes. The
 *      opacity stays.
 * Entry: the colour and the polygon set, which may be 0.
 * Exit: nothing. */
/* @implements 0x0068CC89 ff7 MultiplyPolygonSetColour */
void MultiplyPolygonSetColour(int factorColour, DrawnPolygonSet *polygonSet)
{
    int ownVertexFloats[4];
    int index;
    ScreenVertex *vertex;
    int part;
    LockedVertices *myLockedPart;
    GraphicsState *state;
    int thisFactors[4];

    ColourToFloats(factorColour, (FloatColour *)thisFactors);
    ScaleColourToUnit((FloatColour *)thisFactors);
    if (polygonSet) {
        state = GetGraphicsState();
        for (part = 0; part < *(int *)((char *)polygonSet + 16); part++) {
            myLockedPart = LockVertexBuffer(part, polygonSet, state);
            if (myLockedPart) {
                vertex = myLockedPart->vertices;
                for (index = 0; index < myLockedPart->numVertices; index++) {
                    ColourToFloats(vertex->colour, (FloatColour *)ownVertexFloats);
                    ScaleColourToUnit((FloatColour *)ownVertexFloats);
                    MultiplyColoursToBytes((int)thisFactors, (int)ownVertexFloats, (int)vertex + 16);
                    vertex++;
                }
                UnlockVertexBuffer(part, polygonSet, state);
            }
        }
    }
}

/* WHAT IT DOES: Adds a colour to the present colours of a polygon set.
 * HOW: The colour of each vertex is turned into floats from 0 to 1 and the sum is stored as
 *      bytes. The opacity stays.
 * Entry: the colour as three floats from 0 to 1 and the polygon set, which may be 0.
 * Exit: nothing. */
/* @implements 0x0068CD7F ff7 AddPolygonSetColour */
void AddPolygonSetColour(int addedColour, DrawnPolygonSet *polygonSet)
{
    int ownVertexFloats[4];
    int index;
    ScreenVertex *vertex;
    int part;
    LockedVertices *myLockedPart;
    GraphicsState *state;

    if (polygonSet) {
        state = GetGraphicsState();
        for (part = 0; part < *(int *)((char *)polygonSet + 16); part++) {
            myLockedPart = LockVertexBuffer(part, polygonSet, state);
            if (myLockedPart) {
                vertex = myLockedPart->vertices;
                for (index = 0; index < myLockedPart->numVertices; index++) {
                    ColourToFloats(vertex->colour, (FloatColour *)ownVertexFloats);
                    ScaleColourToUnit((FloatColour *)ownVertexFloats);
                    AddColoursToBytes(addedColour, (int)ownVertexFloats, (int)vertex + 16);
                    vertex++;
                }
                UnlockVertexBuffer(part, polygonSet, state);
            }
        }
    }
}

/* WHAT IT DOES: Gives the vertices of a polygon set their colours before lighting again.
 * HOW: Calls RestorePartColours for each part.
 * Entry: the polygon set; it may be 0.
 * Exit: nothing. */
/* @implements 0x0068CE59 ff7 RestorePolygonSetColours */
void RestorePolygonSetColours(int polygonSet)
{
    int partNumber;

    if (polygonSet) {
        for (partNumber = 0; partNumber < *(int *)((char *)polygonSet + 16); partNumber++) {
            RestorePartColours(partNumber, (DrawnPolygonSet *)polygonSet);
        }
    }
}

/* WHAT IT DOES: Takes the present colours of a polygon set as its colours before lighting.
 * HOW: Calls KeepPartColours for each part.
 * Entry: the polygon set; it may be 0.
 * Exit: nothing. */
/* @implements 0x0068CE96 ff7 KeepPolygonSetColours */
void KeepPolygonSetColours(int polygonSet)
{
    int partNumber;

    if (polygonSet) {
        for (partNumber = 0; partNumber < *(int *)((char *)polygonSet + 16); partNumber++) {
            KeepPartColours(partNumber, (DrawnPolygonSet *)polygonSet);
        }
    }
}

/* WHAT IT DOES: Gives a vertex the value without fog.
 * HOW: Sets the fog value to 0xFF000000. It is reached only through the table of fog routines.
 * Entry: the vertex.
 * Exit: nothing. */
/* @implements 0x0068CED3 ff7 ClearVertexFog */
void ClearVertexFog(UnfoggedVertex *vertex)
{
    vertex->fogValue = -0x1000000;
}

/* WHAT IT DOES: Gives a vertex the fog value that is the same for all.
 * HOW: Copies it from the light record. It is reached only through the table of fog routines.
 * Entry: the vertex and the light record.
 * Exit: nothing. */
/* @implements 0x0068CEE2 ff7 SetVertexFixedFog */
void SetVertexFixedFog(FixedFogVertex *vertex, FixedFogLights *lights)
{
    vertex->fogValue = lights->fogColour;
}

/* WHAT IT DOES: Gives a vertex the fog value for the depth that the light record holds.
 * HOW: Copies the value that UpdateFogColour worked out. It is reached only through the table
 *      of fog routines.
 * Entry: the vertex and the light record.
 * Exit: nothing. */
/* @implements 0x0068CEF6 ff7 SetVertexHeldFog */
void SetVertexHeldFog(HeldFogVertex *vertex, HeldFogLights *lights)
{
    vertex->fogValue = lights->heldFogColour;
}

/* WHAT IT DOES: Gives a vertex the fog that belongs to its depth.
 * HOW: The rounding is hand-written assembly in the original. Transforms only the depth. Up to
 *      the near depth the vertex takes the value without fog, from the far depth on the last
 *      one, and in between an entry of a table.
 * Entry: the vertex and the light record with the fog. Reached only through a table.
 * Exit: nothing; the fog value of the vertex is changed. */
/* @behaves 0x0068CF0A ff7 SetVertexDepthFog */
void SetVertexDepthFog(int *vertex, FogState *fog)
{
    float view[3];
    float position;

    TransformPointDepth(fog->matrix, (int)vertex, (int)view);
    if (view[2] <= fog->nearDepth) {
        vertex[5] = 0xff000000;
    } else if (!(view[2] < fog->farDepth)) {
        vertex[5] = fog->farColor;
    } else {
        position = view[2] * fog->scale;
        vertex[5] = fog->colors[RoundFloatToInt(position)];
    }
}

/* WHAT IT DOES: Does nothing.
 * HOW: The routine is empty. It stands after the four routines in the table of fog routines,
 *      but no kind of fog that is set chooses it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0068CF9F ff7 EmptyFogRoutine */
void EmptyFogRoutine(void)
{
}

/* WHAT IT DOES: Works out the fog value for the depth that the light record holds.
 * HOW: The rounding is hand-written assembly in the original. Works only for the second kind of
 *      fog. Up to the near depth it takes the value without fog, from the far depth on the last
 *      one, and in between an entry of a table.
 * Entry: the light record with the fog.
 * Exit: nothing; the fog value in the record is changed. */
/* @behaves 0x0068CFA4 ff7 UpdateFogColour */
void UpdateFogColour(int light)
{
    FogState *fog;
    float position;

    fog = (FogState *)light;
    switch (fog->kind) {
    case 2:
        if (fog->depth <= fog->nearDepth) {
            fog->color = 0xff000000;
        } else if (!(fog->depth < fog->farDepth)) {
            fog->color = fog->farColor;
        } else {
            position = fog->depth * fog->scale;
            fog->color = fog->colors[RoundFloatToInt(position)];
        }
    }
}

/* WHAT IT DOES: Works out the light and the fog for all vertices of a polygon set.
 * HOW: Bit 0 of the flags is the light, bit 1 the fog. For the light, bit 3 chooses that no
 *      channel falls below the ambient light and bit 2 multiplies by the tint colour; each of
 *      the four pairs has a loop of its own. The fog value is written by the routine that the
 *      table gives for the kind of fog.
 * Entry: the polygon set and the light record; either may be 0.
 * Exit: the colours and fog values of the vertices are written; parts without vertices for
 *        lighting stay as they are. */
/* @implements 0x0068D051 ff7 LightVertexColours */
void LightVertexColours(DrawnPolygonSet *polygonSet, ModelLights *lights)
{
    int plainTintInFogStore[4];
    int tintBothAmbientHere[4];
    int bothLeftNow;
    ScreenVertex *bothVertexKept;
    LitVertex *both_source;
    int theCountInFog;
    ScreenVertex *ownFogVertex;
    LitVertex *sourceInFog;
    int tintPlain[4];
    int thisTintAmbient[4];
    int lightLeft;
    ScreenVertex *myLightVertex;
    LitVertex *thisLightSource;
    int whatToDo;
    int partNumber;
    ScreenVertex *foggedVertexNow;
    int fogRoutine;
    LockedVertices *partVertices;
    GraphicsState *state;

    if (polygonSet && lights) {
        state = GetGraphicsState();
        whatToDo = lights->flags & 3;
        switch (whatToDo) {
        case 0:
            break;
        case 1:
            for (partNumber = 0; partNumber < *(int *)((char *)polygonSet + 16); partNumber++) {
                partVertices = LockVertexBuffer(partNumber, polygonSet, state);
                if (partVertices) {
                    thisLightSource = partVertices->litVertices;
                    if (thisLightSource) {
                        myLightVertex = partVertices->vertices;
                        if (lights->flags & 8) {
                            if (lights->flags & 4) {
                                ColourToFloats(lights->tintColour, (FloatColour *)thisTintAmbient);
                                ScaleColourToUnit((FloatColour *)thisTintAmbient);
                                for (lightLeft = partVertices->numVertices; lightLeft > 0; lightLeft--) {
                                    LightColouredVertexAboveAmbient(lights->tintColour, (int)thisTintAmbient, (int)lights + 248, thisLightSource->normal, (int)thisLightSource + 4, (int)thisLightSource + 20, (int)myLightVertex + 16);
                                    myLightVertex++;
                                    thisLightSource++;
                                }
                            } else {
                                for (lightLeft = partVertices->numVertices; lightLeft > 0; lightLeft--) {
                                    LightVertexAboveAmbient((int)lights + 248, thisLightSource->normal, (int)thisLightSource + 4, (int)thisLightSource + 20, (int)myLightVertex + 16);
                                    myLightVertex++;
                                    thisLightSource++;
                                }
                            }
                        } else if (lights->flags & 4) {
                            ColourToFloats(lights->tintColour, (FloatColour *)tintPlain);
                            ScaleColourToUnit((FloatColour *)tintPlain);
                            for (lightLeft = partVertices->numVertices; lightLeft > 0; lightLeft--) {
                                LightColouredVertex(lights->tintColour, (int)tintPlain, (int)lights + 248, thisLightSource->normal, (int)thisLightSource + 4, (int)thisLightSource + 20, (int)myLightVertex + 16);
                                myLightVertex++;
                                thisLightSource++;
                            }
                        } else {
                            for (lightLeft = partVertices->numVertices; lightLeft > 0; lightLeft--) {
                                LightVertex((int)lights + 248, thisLightSource->normal, (int)thisLightSource + 4, (int)thisLightSource + 20, (int)myLightVertex + 16);
                                myLightVertex++;
                                thisLightSource++;
                            }
                        }
                    }
                    UnlockVertexBuffer(partNumber, polygonSet, state);
                }
            }
            break;
        case 2:
            UpdateFogColour((int)lights);
            fogRoutine = fogRoutines[lights->fogKind];
            for (partNumber = 0; partNumber < *(int *)((char *)polygonSet + 16); partNumber++) {
                partVertices = LockVertexBuffer(partNumber, polygonSet, state);
                if (partVertices) {
                    sourceInFog = partVertices->litVertices;
                    if (sourceInFog) {
                        ownFogVertex = partVertices->vertices;
                        for (theCountInFog = partVertices->numVertices; theCountInFog > 0; theCountInFog--) {
                            foggedVertexNow = ownFogVertex;
                            ((int (*)(int, int))fogRoutine)((int)foggedVertexNow, (int)lights);
                            ownFogVertex++;
                            sourceInFog++;
                        }
                    }
                    UnlockVertexBuffer(partNumber, polygonSet, state);
                }
            }
            break;
        case 3:
            UpdateFogColour((int)lights);
            fogRoutine = fogRoutines[lights->fogKind];
            for (partNumber = 0; partNumber < *(int *)((char *)polygonSet + 16); partNumber++) {
                partVertices = LockVertexBuffer(partNumber, polygonSet, state);
                if (partVertices) {
                    both_source = partVertices->litVertices;
                    if (both_source) {
                        bothVertexKept = partVertices->vertices;
                        if (lights->flags & 8) {
                            if (lights->flags & 4) {
                                ColourToFloats(lights->tintColour, (FloatColour *)tintBothAmbientHere);
                                ScaleColourToUnit((FloatColour *)tintBothAmbientHere);
                                for (bothLeftNow = partVertices->numVertices; bothLeftNow > 0; bothLeftNow--) {
                                    LightColouredVertexAboveAmbient(lights->tintColour, (int)tintBothAmbientHere, (int)lights + 248, both_source->normal, (int)both_source + 4, (int)both_source + 20, (int)bothVertexKept + 16);
                                    foggedVertexNow = bothVertexKept;
                                    ((int (*)(int, int))fogRoutine)((int)foggedVertexNow, (int)lights);
                                    bothVertexKept++;
                                    both_source++;
                                }
                            } else {
                                for (bothLeftNow = partVertices->numVertices; bothLeftNow > 0; bothLeftNow--) {
                                    LightVertexAboveAmbient((int)lights + 248, both_source->normal, (int)both_source + 4, (int)both_source + 20, (int)bothVertexKept + 16);
                                    foggedVertexNow = bothVertexKept;
                                    ((int (*)(int, int))fogRoutine)((int)foggedVertexNow, (int)lights);
                                    bothVertexKept++;
                                    both_source++;
                                }
                            }
                        } else if (lights->flags & 4) {
                            ColourToFloats(lights->tintColour, (FloatColour *)plainTintInFogStore);
                            ScaleColourToUnit((FloatColour *)plainTintInFogStore);
                            for (bothLeftNow = partVertices->numVertices; bothLeftNow > 0; bothLeftNow--) {
                                LightColouredVertex(lights->tintColour, (int)plainTintInFogStore, (int)lights + 248, both_source->normal, (int)both_source + 4, (int)both_source + 20, (int)bothVertexKept + 16);
                                foggedVertexNow = bothVertexKept;
                                ((int (*)(int, int))fogRoutine)((int)foggedVertexNow, (int)lights);
                                bothVertexKept++;
                                both_source++;
                            }
                        } else {
                            for (bothLeftNow = partVertices->numVertices; bothLeftNow > 0; bothLeftNow--) {
                                LightVertex((int)lights + 248, both_source->normal, (int)both_source + 4, (int)both_source + 20, (int)bothVertexKept + 16);
                                foggedVertexNow = bothVertexKept;
                                ((int (*)(int, int))fogRoutine)((int)foggedVertexNow, (int)lights);
                                bothVertexKept++;
                                both_source++;
                            }
                        }
                    }
                    UnlockVertexBuffer(partNumber, polygonSet, state);
                }
            }
        }
    }
}

/* WHAT IT DOES: Multiplies a colour by a number and stores it as bytes.
 * HOW: Hand-written assembly in the original. Every product is rounded.
 * Entry: the number as a float, a colour of three floats, the place for three bytes.
 * Exit: nothing; three bytes are written. */
/* @behaves 0x0068D6F2 ff7 ScaleColourToBytes */
void ScaleColourToBytes(int factorBits, int color, int result)
{
    float factor;
    int blue;
    int green;
    int red;

    factor = *(float *)&factorBits;
    blue = RoundProduct(factor * ((float *)color)[0]);
    green = RoundProduct(factor * ((float *)color)[1]);
    red = RoundProduct(factor * ((float *)color)[2]);
    ((u8 *)result)[0] = (u8)blue;
    ((u8 *)result)[1] = (u8)green;
    ((u8 *)result)[2] = (u8)red;
}

/* WHAT IT DOES: Mixes two colours in the third channel only and stores the result as bytes.
 *      Nothing is known to reach it.
 * HOW: The rounding is hand-written assembly in the original. The first two channels take only
 *      the second colour with its factor.
 * Entry: the factor of the second and of the first colour, the two colours of three floats, the
 *        place for three bytes.
 * Exit: nothing; three bytes are written. */
/* @behaves 0x0068D733 ff7 MixThirdChannel */
void MixThirdChannel(float secondFactor, float firstFactor, float *first, float *second, u8 *result)
{
    float value;

    value = second[2] * secondFactor + first[2] * firstFactor;
    result[2] = (u8)RoundFloatToInt(value);
    value = second[1] * secondFactor;
    result[1] = (u8)RoundFloatToInt(value);
    value = second[0] * secondFactor;
    result[0] = (u8)RoundFloatToInt(value);
}

/* WHAT IT DOES: Mixes two colours and stores the result as bytes.
 * HOW: The rounding is hand-written assembly in the original. Each colour is multiplied by its
 *      factor.
 * Entry: the factor of the second and of the first colour, the two colours of three floats, the
 *        place for three bytes.
 * Exit: nothing; three bytes are written. */
/* @behaves 0x0068D79D ff7 MixColours */
void MixColours(float secondFactor, float firstFactor, int first, int second, int result)
{
    float value;
    int i;

    for (i = 2; i >= 0; i--) {
        value = ((float *)second)[i] * secondFactor + ((float *)first)[i] * firstFactor;
        ((u8 *)result)[i] = (u8)RoundFloatToInt(value);
    }
}

/* WHAT IT DOES: Multiplies the colours of a part by a number.
 * HOW: Takes the colours before lighting as floats and stores the products as bytes. The
 *      opacity stays.
 * Entry: the number as a float, the number of the part and its polygon set.
 * Exit: nothing is changed when the part has no vertices for lighting. */
/* @implements 0x0068D81C ff7 ScalePartFloatColours */
void ScalePartFloatColours(int factor, int partNumber, DrawnPolygonSet *polygonSet)
{
    int index;
    ScreenVertex *vertex;
    LitVertex *theLitVertex;
    LockedVertices *partVertices;
    GraphicsState *state;

    state = GetGraphicsState();
    partVertices = LockVertexBuffer(partNumber, polygonSet, state);
    if (partVertices) {
        theLitVertex = partVertices->litVertices;
        if (theLitVertex) {
            vertex = partVertices->vertices;
            for (index = 0; index < partVertices->numVertices; index++) {
                ScaleColourToBytes(factor, (int)theLitVertex + 4, (int)vertex + 16);
                theLitVertex++;
                vertex++;
            }
        }
        UnlockVertexBuffer(partNumber, polygonSet, state);
    }
}

/* WHAT IT DOES: Mixes the colours of a part with one colour.
 * HOW: Takes the colours before lighting as floats and calls MixColours for each. The opacity
 *      stays.
 * Entry: the factor of the vertex colours and the one of the mixed colour, that colour as
 *        floats, the number of the part and its polygon set.
 * Exit: nothing is changed when the part has no vertices for lighting. */
/* @implements 0x0068D8C2 ff7 MixPartColours */
void MixPartColours(int ownFactor, float mixFactor, int mixColour, int partNumber, DrawnPolygonSet *polygonSet)
{
    int index;
    ScreenVertex *vertex;
    LitVertex *theLitVertex;
    LockedVertices *partVertices;
    GraphicsState *state;

    state = GetGraphicsState();
    partVertices = LockVertexBuffer(partNumber, polygonSet, state);
    if (partVertices) {
        theLitVertex = partVertices->litVertices;
        if (theLitVertex) {
            vertex = partVertices->vertices;
            for (index = 0; index < partVertices->numVertices; index++) {
                ((int (*)(int, int, int, int, int))MixColours)(ownFactor, *(int *)&mixFactor, mixColour, (int)theLitVertex + 4, (int)vertex + 16);
                theLitVertex++;
                vertex++;
            }
        }
        UnlockVertexBuffer(partNumber, polygonSet, state);
    }
}

/* WHAT IT DOES: Multiplies the colours of a polygon set by a number. Nothing calls it.
 * HOW: Calls ScalePartFloatColours for each part.
 * Entry: the number as a float and the polygon set, which may be 0.
 * Exit: nothing. */
/* @implements 0x0068D970 ff7 ScaleSetFloatColours */
void ScaleSetFloatColours(int factor, int polygonSet)
{
    int partNumber;

    if (polygonSet) {
        for (partNumber = 0; partNumber < *(int *)((char *)polygonSet + 16); partNumber++) {
            ScalePartFloatColours(factor, partNumber, (DrawnPolygonSet *)polygonSet);
        }
    }
}

/* WHAT IT DOES: Mixes the colours of a polygon set with one colour. Nothing calls it.
 * HOW: Calls MixPartColours for each part.
 * Entry: the factor of the vertex colours and the one of the mixed colour, that colour as
 *        floats, and the polygon set, which may be 0.
 * Exit: nothing. */
/* @implements 0x0068D9B1 ff7 MixSetColours */
void MixSetColours(int ownFactor, int mixFactor, int mixColour, void *polygonSet)
{
    int partNumber;

    if (polygonSet) {
        for (partNumber = 0; partNumber < *(int *)((char *)polygonSet + 16); partNumber++) {
            ((int (*)(int, int, int, int, int))MixPartColours)(ownFactor, mixFactor, mixColour, partNumber, (int)polygonSet);
        }
    }
}

/* WHAT IT DOES: Multiplies the colours of a part by a number, in its palette when the texture
 *      has one.
 * HOW: ScalePaletteColours or ScaleColourToBytes does the work. With a palette the texture is
 *      worked on: the colours of one palette are changed, written to the texture and shown.
 *      Without one the colours of the vertices are worked out from those before lighting.
 * Entry: the number as a float, the number of the palette, the number of the part and its
 *        polygon set.
 * Exit: nothing. */
/* @implements 0x0068D9FA ff7 ScalePartOrPalette */
void ScalePartOrPalette(int factor, int paletteNumber, int partNumber, DrawnPolygonSet *polygonSet)
{
    int index;
    ScreenVertex *vertex;
    LitVertex *theLitVertex;
    int paletteNow;
    int firstColour;
    LockedVertices *partVertices;
    GraphicsState *state;

    state = GetGraphicsState();
    partVertices = LockVertexBuffer(partNumber, polygonSet, state);
    if (partVertices) {
        if (partVertices->texture && partVertices->texture->palette) {
            paletteNow = partVertices->texture->palette;
            firstColour = paletteNumber * *(int *)((char *)paletteNow + 16);
            ScalePaletteColours(factor, paletteNumber, partVertices->texture->palette);
            WritePalette(firstColour, *(int *)((char *)paletteNow + 16), *(int *)((char *)paletteNow + 24), firstColour, paletteNow);
            ShowChangedPalette(paletteNumber, partVertices->texture);
        } else {
            theLitVertex = partVertices->litVertices;
            if (theLitVertex) {
                vertex = partVertices->vertices;
                for (index = 0; index < partVertices->numVertices; index++) {
                    ScaleColourToBytes(factor, (int)theLitVertex + 4, (int)vertex + 16);
                    theLitVertex++;
                    vertex++;
                }
            }
        }
        UnlockVertexBuffer(partNumber, polygonSet, state);
    }
}

/* WHAT IT DOES: Mixes the colours of a part with one colour, in its palette when the texture
 *      has one.
 * HOW: MixPaletteColours or MixColours does the work. With a palette the texture is worked on:
 *      the colours of one palette are changed, written to the texture and shown. Without one
 *      the colours of the vertices are worked out from those before lighting.
 * Entry: the factor of the vertex colours and the one of the mixed colour, that colour as
 *        floats, the number of the palette, the number of the part and its polygon set.
 * Exit: nothing. */
/* @implements 0x0068DB2C ff7 MixPartOrPalette */
void MixPartOrPalette(int ownFactor, float mixFactor, int mixColour, int paletteNumber, int partNumber, DrawnPolygonSet *polygonSet)
{
    int index;
    ScreenVertex *vertex;
    LitVertex *theLitVertex;
    int paletteNow;
    int firstColour;
    LockedVertices *partVertices;
    GraphicsState *state;

    state = GetGraphicsState();
    partVertices = LockVertexBuffer(partNumber, polygonSet, state);
    if (partVertices) {
        if (partVertices->texture && partVertices->texture->palette) {
            paletteNow = partVertices->texture->palette;
            firstColour = paletteNumber * *(int *)((char *)paletteNow + 16);
            MixPaletteColours(ownFactor, *(int *)&mixFactor, mixColour, paletteNumber, paletteNow);
            WritePalette(firstColour, *(int *)((char *)paletteNow + 16), *(int *)((char *)paletteNow + 24), firstColour, paletteNow);
            ShowChangedPalette(paletteNumber, partVertices->texture);
        } else {
            theLitVertex = partVertices->litVertices;
            if (theLitVertex) {
                vertex = partVertices->vertices;
                for (index = 0; index < partVertices->numVertices; index++) {
                    ((int (*)(int, int, int, int, int))MixColours)(ownFactor, *(int *)&mixFactor, mixColour, (int)theLitVertex + 4, (int)vertex + 16);
                    theLitVertex++;
                    vertex++;
                }
            }
        }
        UnlockVertexBuffer(partNumber, polygonSet, state);
    }
}

/* WHAT IT DOES: Multiplies the colours of a part by a colour, in its palette when the texture
 *      has one.
 * HOW: MultiplyPaletteColours or MultiplyColoursToBytes does the work. The second one takes
 *      colours from 0 to 1, but both get the same colour from 0 to 255, so the bytes run over
 *      for a part without a palette. With a palette the texture is worked on: the colours of
 *      one palette are changed, written to the texture and shown. Without one the colours of
 *      the vertices are worked out from those before lighting.
 * Entry: the colour as floats from 0 to 255, the number of the palette, the number of the part
 *        and its polygon set.
 * Exit: nothing. */
/* @implements 0x0068DC65 ff7 MultiplyPartOrPalette */
void MultiplyPartOrPalette(int colour, int paletteNumber, int partNumber, DrawnPolygonSet *polygonSet)
{
    int index;
    ScreenVertex *vertex;
    LitVertex *theLitVertex;
    int paletteNow;
    int firstColour;
    LockedVertices *partVertices;
    GraphicsState *state;

    state = GetGraphicsState();
    partVertices = LockVertexBuffer(partNumber, polygonSet, state);
    if (partVertices) {
        if (partVertices->texture && partVertices->texture->palette) {
            paletteNow = partVertices->texture->palette;
            firstColour = paletteNumber * *(int *)((char *)paletteNow + 16);
            MultiplyPaletteColours(colour, paletteNumber, paletteNow);
            WritePalette(firstColour, *(int *)((char *)paletteNow + 16), *(int *)((char *)paletteNow + 24), firstColour, paletteNow);
            ShowChangedPalette(paletteNumber, partVertices->texture);
        } else {
            theLitVertex = partVertices->litVertices;
            if (theLitVertex) {
                vertex = partVertices->vertices;
                for (index = 0; index < partVertices->numVertices; index++) {
                    MultiplyColoursToBytes(colour, (int)theLitVertex + 4, (int)vertex + 16);
                    theLitVertex++;
                    vertex++;
                }
            }
        }
        UnlockVertexBuffer(partNumber, polygonSet, state);
    }
}

/* WHAT IT DOES: Makes the green and the red of a part from some bits of its blue.
 * HOW: Changes the colours before lighting: blue is masked with the value shifted right by 8,
 *      and the result becomes green and red, as bytes and as floats. Blue itself stays.
 * Entry: the value the mask is taken from, the number of the part and its polygon set.
 * Exit: nothing is changed when the part has no vertices for lighting. */
/* @implements 0x0068DD8E ff7 MakePartGreyNoise */
void MakePartGreyNoise(int maskValue, int partNumber, DrawnPolygonSet *polygonSet)
{
    int index;
    float myGreyLevel;
    int mask;
    ScreenVertex *vertex;
    int levelBits;
    NoiseVertex *litVertexKept;
    LockedVertices *lockedPartNow;
    GraphicsState *state;

    state = GetGraphicsState();
    lockedPartNow = LockVertexBuffer(partNumber, polygonSet, state);
    if (lockedPartNow) {
        mask = maskValue >> 8;
        litVertexKept = (NoiseVertex *)lockedPartNow->litVertices;
        if (litVertexKept) {
            vertex = lockedPartNow->vertices;
            for (index = 0; index < lockedPartNow->numVertices; index++) {
                levelBits = litVertexKept->blueByte & mask;
                myGreyLevel = (float)levelBits;
                litVertexKept->greenByte = levelBits;
                litVertexKept->redByte = levelBits;
                litVertexKept->redLevel = *(int *)&myGreyLevel;
                litVertexKept->greenLevel = *(int *)&myGreyLevel;
                litVertexKept++;
                vertex++;
            }
        }
        UnlockVertexBuffer(partNumber, polygonSet, state);
    }
}

/* WHAT IT DOES: Makes the green and the red of a polygon set from some bits of its blue.
 * HOW: Calls MakePartGreyNoise, but only for the first part.
 * Entry: the value the mask is taken from and the polygon set, which may be 0.
 * Exit: nothing. */
/* @implements 0x0068DE5F ff7 SetPolygonSetGreyNoise */
void SetPolygonSetGreyNoise(int maskValue, int polygonSet)
{
    int partNumber;

    if (polygonSet) {
        for (partNumber = 0; partNumber < 1; partNumber++) {
            MakePartGreyNoise(maskValue, partNumber, (DrawnPolygonSet *)polygonSet);
        }
    }
}
