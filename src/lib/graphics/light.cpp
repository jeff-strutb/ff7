#include "game.h"

/* WHAT IT DOES: Turns a colour of four bytes into four floats from 0 to 255.
 * HOW: Each byte becomes a float.
 * Entry: the colour and the place for the floats.
 * Exit: nothing. */
/* @implements 0x0069A610 ff7 ColourToFloats */
void ColourToFloats(int colour, FloatColour *floats)
{
    floats->red = (float)(*(int *)((char *)&colour + 2) & 0xff);
    floats->green = (float)(*(int *)((char *)&colour + 1) & 0xff);
    floats->blue = (float)(colour & 0xff);
    floats->opacity = (float)(*(int *)((char *)&colour + 3) & 0xff);
}

/* WHAT IT DOES: Turns four floats from 0 to 255 into a colour of four bytes. Nothing calls it.
 * HOW: The fractions are cut off.
 * Entry: the place for the bytes and the floats.
 * Exit: nothing. */
/* @implements 0x0069A66B ff7 FloatsToColour */
void FloatsToColour(CutColour *colour, CutColourSource *floats)
{
    colour->red = (int)floats->red;
    colour->green = (int)floats->green;
    colour->blue = (int)floats->blue;
    colour->opacity = (int)floats->opacity;
}

/* WHAT IT DOES: Turns four floats from 0 to 1 into a colour of four bytes.
 * HOW: Multiplies by 255 and cuts off the fractions.
 * Entry: the place for the bytes and the floats.
 * Exit: nothing. */
/* @implements 0x0069A6B2 ff7 UnitFloatsToColour */
void UnitFloatsToColour(ByteColour *colour, UnitColour *floats)
{
    colour->red = (int)(floats->red * 255.0f);
    colour->green = (int)(floats->green * 255.0f);
    colour->blue = (int)(floats->blue * 255.0f);
    colour->opacity = (int)(floats->opacity * 255.0f);
}

/* WHAT IT DOES: Turns a colour of bytes into floats from 0 to 255 and makes it opaque. Nothing
 *      calls it.
 * HOW: The fourth float is always 255.
 * Entry: the colour and the place for the floats.
 * Exit: nothing. */
/* @implements 0x0069A711 ff7 ColourToOpaqueFloats */
void ColourToOpaqueFloats(u8 colour, OpaqueFloatColour *floats)
{
    floats->red = (float)(*(int *)((char *)&colour + 2) & 0xff);
    floats->green = (float)(*(int *)((char *)&colour + 1) & 0xff);
    floats->blue = (float)colour;
    floats->opacity = 0x437f0000;
}

/* WHAT IT DOES: Turns three floats from 0 to 255 into an opaque colour of four bytes. Nothing
 *      calls it.
 * HOW: The fractions are cut off and the fourth byte is 255.
 * Entry: the place for the bytes and the floats.
 * Exit: nothing. */
/* @implements 0x0069A762 ff7 FloatsToOpaqueColour */
void FloatsToOpaqueColour(OpaqueByteColour *colour, FloatVector *floats)
{
    colour->red = (int)floats->z;
    colour->green = (int)floats->y;
    colour->blue = (int)floats->x;
    colour->opacity = 255;
}

/* WHAT IT DOES: Changes a colour from the range 0 to 255 to the range 0 to 1.
 * HOW: Multiplies the four floats by 1 / 255.
 * Entry: the colour.
 * Exit: nothing. */
/* @implements 0x0069A79F ff7 ScaleColourToUnit */
void ScaleColourToUnit(FloatColour *floats)
{
    floats->red *= 0.003921569f;
    floats->green *= 0.003921569f;
    floats->blue *= 0.003921569f;
    floats->opacity *= 0.003921569f;
}

/* WHAT IT DOES: Copies a colour and changes it to the range 0 to 1.
 * HOW: Multiplies the four floats by 1 / 255.
 * Entry: the colour and the place for the copy.
 * Exit: nothing. */
/* @implements 0x0069A7EA ff7 CopyColourToUnit */
void CopyColourToUnit(FloatColour *floats, FourFloatColour *unitFloats)
{
    unitFloats->red = floats->red * 0.003921569f;
    unitFloats->green = floats->green * 0.003921569f;
    unitFloats->blue = floats->blue * 0.003921569f;
    unitFloats->opacity = floats->opacity * 0.003921569f;
}

/* WHAT IT DOES: Frees a light.
 * HOW: Hands the memory back.
 * Entry: the light; it may be 0.
 * Exit: nothing. */
/* @implements 0x0069A835 ff7 FreeLight */
void FreeLight(LightSource *oneLight)
{
    if (oneLight) {
        FreeMemory((int)oneLight, "C:\\lib\\src\\graphics\\light.cpp", 73);
    }
}

/* WHAT IT DOES: Takes the memory for a light.
 * HOW: Takes 36 cleared bytes.
 * Entry: nothing.
 * Exit: the light, or 0 when there is no memory. */
/* @implements 0x0069A853 ff7 NewLight */
LightSource *NewLight(void)
{
    void *made;

    made = AllocateClearedMemory(1, 36, "C:\\lib\\src\\graphics\\light.cpp", 81);
    return (LightSource *)made;
}

/* WHAT IT DOES: Makes a light with a colour and a direction.
 * HOW: Keeps the colour as bytes and as floats from 0 to 1.
 * Entry: the colour and the direction of three floats.
 * Exit: the light, or 0 when there is no memory. */
/* @implements 0x0069A874 ff7 CreateLight */
LightSource *CreateLight(int packedColour, int direction)
{
    LightSource *light;

    light = NewLight();
    if (light) {
        light->clearedValue = 0;
        light->colour = packedColour;
        *(Block12 *)((char *)light + 8) = *(Block12 *)direction;
        ColourToFloats(packedColour, (FloatColour *)((int)light + 20));
        ScaleColourToUnit((FloatColour *)((int)light + 20));
    }
    return light;
}

/* WHAT IT DOES: Writes the directions of three lights into a matrix.
 * HOW: Each direction is a row. A light that is missing leaves the row of the identity.
 * Entry: the three lights, any of them may be 0, and the place for the matrix.
 * Exit: nothing. */
/* @implements 0x0069A8DA ff7 MakeLightDirections */
void MakeLightDirections(LightSource *firstLight, LightSource *secondLight, LightSource *thirdLight, Matrix4 *matrix)
{
    MakeIdentityMatrix(matrix);
    if (firstLight) {
        *(int *)matrix = firstLight->directionX;
        *(int *)((char *)matrix + 4) = firstLight->directionY;
        *(int *)((char *)matrix + 8) = firstLight->directionZ;
    }
    if (secondLight) {
        *(int *)((char *)matrix + 16) = secondLight->directionX;
        *(int *)((char *)matrix + 20) = secondLight->directionY;
        *(int *)((char *)matrix + 24) = secondLight->directionZ;
    }
    if (thirdLight) {
        *(int *)((char *)matrix + 32) = thirdLight->directionX;
        *(int *)((char *)matrix + 36) = thirdLight->directionY;
        *(int *)((char *)matrix + 40) = thirdLight->directionZ;
    }
}

/* WHAT IT DOES: Writes the colours of three lights into a matrix.
 * HOW: Each light is a column: red in the first row, green in the second, blue in the third. A
 *      light that is missing leaves the column of the identity.
 * Entry: the three lights, any of them may be 0, and the place for the matrix.
 * Exit: nothing. */
/* @implements 0x0069A968 ff7 MakeLightColours */
void MakeLightColours(LightSource *firstLight, LightSource *secondLight, LightSource *thirdLight, Matrix4 *matrix)
{
    MakeIdentityMatrix(matrix);
    if (firstLight) {
        *(int *)matrix = firstLight->red;
        *(int *)((char *)matrix + 16) = firstLight->green;
        *(int *)((char *)matrix + 32) = firstLight->blue;
    }
    if (secondLight) {
        *(int *)((char *)matrix + 4) = secondLight->red;
        *(int *)((char *)matrix + 20) = secondLight->green;
        *(int *)((char *)matrix + 36) = secondLight->blue;
    }
    if (thirdLight) {
        *(int *)((char *)matrix + 8) = thirdLight->red;
        *(int *)((char *)matrix + 24) = thirdLight->green;
        *(int *)((char *)matrix + 40) = thirdLight->blue;
    }
}

/* WHAT IT DOES: Multiplies the matrix of the light colours by the one of the directions.
 * HOW: Calls MultiplyRotation.
 * Entry: the matrix of the colours, the one of the directions and the place for the product.
 * Exit: nothing. */
/* @implements 0x0069A9F6 ff7 JoinLightMatrices */
void JoinLightMatrices(int colours, int directions, int result)
{
    MultiplyRotation(colours, directions, result);
}

/* WHAT IT DOES: Makes the matrix that lights normals.
 * HOW: Multiplies the light matrix by the matrix of the model and puts the ambient light into
 *      the fourth column: red in the first row, green in the second, blue in the third.
 * Entry: the joined light matrix, the matrix of the model, the ambient light and the place for
 *        the result.
 * Exit: nothing. */
/* @implements 0x0069AA0F ff7 MakeLightMatrix */
void MakeLightMatrix(int lightMatrix, int modelMatrix, AmbientColour *ambient, Matrix4 *result)
{
    MultiplyRotation(lightMatrix, modelMatrix, (int)result);
    ClearMatrixMove(result);
    result->m03 = ambient->red;
    result->m13 = ambient->green;
    result->m23 = ambient->blue;
}

/* WHAT IT DOES: Makes the matrix that lights normals, with the lights turned back into the
 *      space of the model.
 * HOW: Multiplies the light matrix by the transposed matrix of the model, so that the normals
 *      need not be turned one by one. The ambient light goes into the fourth column: red in the
 *      first row, green in the second, blue in the third.
 * Entry: the joined light matrix, the matrix of the model, the ambient light and the place for
 *        the result. The third argument is the ambient light alone, not a whole light record.
 * Exit: nothing. */
/* @implements 0x0069AA57 ff7 MakeBackLightMatrix */
void MakeBackLightMatrix(RowRotation *lightMatrix, Matrix4 *modelMatrix, SceneLights *ambient, Matrix4 *result)
{
    MultiplyByTransposedRotation(lightMatrix, modelMatrix, result);
    ClearMatrixMove(result);
    result->m03 = (int)ambient->firstLight;
    result->m13 = ambient->lightCount;
    result->m23 = ambient->flags;
}

/* WHAT IT DOES: Makes the list of normals and colours that the lighting of a part works from.
 * HOW: Goes through the triangles of the part. Each corner gives its vertex the normal and the
 *      colour of the point; the first normal that a vertex gets is kept. A message about
 *      vertices with two different normals is switched off.
 * Entry: the group, or 0 for the whole file, and the polygon data.
 * Exit: one record of 24 bytes for each vertex, or 0. */
/* @implements 0x0069AA9F ff7 MakeLitVertices */
int MakeLitVertices(PreparedGroup *group, PreparedPolygonData *polygonFile)
{
    int normal;
    int normalIndex;
    int triangle;
    int *colour;
    CollectedVertex *litVertexNow;
    int vertexNumber;
    u16 *polygon;
    int cornerIndex;
    int vertexCount;
    int myFirstVertex;
    int curPolygonCount;
    int curFirstPolygon;
    int theLitVertices;

    theLitVertices = 0;
    if (polygonFile) {
        if (group) {
            myFirstVertex = *(int *)((char *)group + 12);
            curFirstPolygon = *(int *)((char *)group + 4);
            vertexCount = *(int *)((char *)group + 16);
            curPolygonCount = *(int *)((char *)group + 8);
        } else {
            myFirstVertex = 0;
            curFirstPolygon = 0;
            vertexCount = *(int *)((char *)polygonFile + 12);
            curPolygonCount = *(int *)((char *)polygonFile + 36);
        }
        theLitVertices = (int)AllocateClearedMemory(vertexCount, 24, "C:\\lib\\src\\graphics\\light.cpp", 241);
        if (theLitVertices) {
            for (triangle = 0; triangle < curPolygonCount; triangle++) {
                polygon = (u16 *)((int)polygonFile->polygons + (curFirstPolygon + triangle) * 24);
                for (cornerIndex = 0; cornerIndex < 3; cornerIndex++) {
                    vertexNumber = polygon[cornerIndex + 1];
                    litVertexNow = (CollectedVertex *)(theLitVertices + vertexNumber * 24);
                    if (polygonFile->normals) {
                        normalIndex = polygon[cornerIndex + 4];
                        normal = (int)polygonFile->normals + normalIndex * 12;
                        if (!litVertexNow->normal) {
                            litVertexNow->normal = normal;
                            colour = (int *)polygonFile->pointColours[(myFirstVertex + vertexNumber)];
                            litVertexNow->colour = colour;
                            ColourToFloats((int)litVertexNow->colour, (FloatColour *)((int)litVertexNow + 4));
                        } else if (normal != litVertexNow->normal && 0) {
                            LogText("VERTEX NORMAL CONFLICT \n");
                        }
                    } else {
                        litVertexNow->normal = 0;
                        colour = (int *)polygonFile->pointColours[(myFirstVertex + vertexNumber)];
                        litVertexNow->colour = colour;
                        ColourToFloats((int)litVertexNow->colour, (FloatColour *)((int)litVertexNow + 4));
                    }
                }
            }
        }
    }
    return theLitVertices;
}

/* WHAT IT DOES: Works out the matrices of a set of lights again.
 * HOW: Makes the matrix of the directions and the one of the colours from the three lights and
 *      multiplies them.
 * Entry: the set of lights; it may be 0.
 * Exit: nothing. */
/* @implements 0x0069AC6E ff7 UpdateLightMatrices */
void UpdateLightMatrices(SceneLights *lights)
{
    LightSource *third;
    LightSource *lightOne;
    LightSource *second;

    if (lights) {
        lightOne = lights->firstLight;
        second = lights->secondLight;
        third = lights->thirdLight;
        MakeLightDirections(lightOne, second, third, (Matrix4 *)((int)lights + 56));
        MakeLightColours(lightOne, second, third, (Matrix4 *)((int)lights + 120));
        JoinLightMatrices((int)lights + 120, (int)lights + 56, (int)lights + 184);
    }
}

/* WHAT IT DOES: Makes the matrix that lights the normals of a model, without turning the lights
 *      back. Nothing calls it.
 * HOW: Calls MakeLightMatrix with the matrices of the set.
 * Entry: the matrix of the model and the set of lights, which may be 0.
 * Exit: nothing. */
/* @implements 0x0069ACEF ff7 PrepareLightMatrixForward */
void PrepareLightMatrixForward(int modelMatrix, int lights)
{
    if (lights) {
        MakeLightMatrix(lights + 184, modelMatrix, (AmbientColour *)(lights + 36), (Matrix4 *)(lights + 248));
    }
}

/* WHAT IT DOES: Makes the matrix that lights the normals of a model.
 * HOW: Calls MakeBackLightMatrix with the matrices of the set.
 * Entry: the matrix of the model and the set of lights, which may be 0.
 * Exit: nothing. */
/* @implements 0x0069AD1F ff7 PrepareLightMatrix */
void PrepareLightMatrix(Matrix4 *modelMatrix, int lights)
{
    if (lights) {
        MakeBackLightMatrix((RowRotation *)(lights + 184), modelMatrix, (SceneLights *)(lights + 36), (Matrix4 *)(lights + 248));
    }
}

/* WHAT IT DOES: Frees a set of lights.
 * HOW: Frees the lights themselves too when that is asked for.
 * Entry: not 0 to free the lights, and the set, which may be 0.
 * Exit: nothing. */
/* @implements 0x0069AD4F ff7 FreeLightSet */
void FreeLightSet(int freeLights, SceneLights *lights)
{
    int index;

    if (lights) {
        if (freeLights) {
            for (index = 0; index < lights->lightCount; index++) {
                FreeLight((LightSource *)*(int *)((char *)lights + index * 4 + 8));
            }
        }
        FreeMemory((int)lights, "C:\\lib\\src\\graphics\\light.cpp", 356);
    }
}

/* WHAT IT DOES: Makes a set of three lights with an ambient light.
 * HOW: Takes 0x5AC bytes. The flags are 9: light, and no channel below the ambient light. The
 *      matrices are worked out at once.
 * Entry: the three lights and the colour of the ambient light.
 * Exit: the set, or 0 when there is no memory. */
/* @implements 0x0069ADAB ff7 MakeLightSet */
SceneLights *MakeLightSet(LightSource *first, LightSource *second, LightSource *third, int ambientColour)
{
    SceneLights *lights;

    lights = (SceneLights *)AllocateClearedMemory(1, 0x5ac, "C:\\lib\\src\\graphics\\light.cpp", 364);
    if (lights) {
        lights->flags = 9;
        lights->lightCount = 3;
        lights->firstLight = first;
        lights->secondLight = second;
        lights->thirdLight = third;
        lights->ambientColour = ambientColour;
        ColourToFloats(ambientColour, (FloatColour *)((int)lights + 20));
        CopyColourToUnit((FloatColour *)((int)lights + 20), (FourFloatColour *)((int)lights + 36));
        UpdateLightMatrices(lights);
        lights->hasOwnMatrix = 0;
        MakeIdentityMatrix((Matrix4 *)((int)lights + 316));
        lights->fogColour = -0x1000000;
    }
    return lights;
}

/* WHAT IT DOES: Lights a model.
 * HOW: Calls LightPolygonSet with its polygon set.
 * Entry: the model and the lights; either may be 0.
 * Exit: nothing. */
/* @implements 0x0069AE74 ff7 LightModel */
void LightModel(LitModelRecord *model, SceneLights *lights)
{
    if (model && lights) {
        LightPolygonSet((PolygonSet *)model->polygonSet, lights);
    }
}

/* WHAT IT DOES: Lights all models of a list. Nothing calls it.
 * HOW: Calls LightModel for each.
 * Entry: the list and the lights; either may be 0.
 * Exit: nothing. */
/* @implements 0x0069AE98 ff7 LightModelList */
void LightModelList(LitModelList *modelList, SceneLights *lights)
{
    int index;

    if (modelList && lights) {
        for (index = 0; index < modelList->modelCount; index++) {
            LightModel((LitModelRecord *)modelList->models[index], lights);
        }
    }
}

/* WHAT IT DOES: Sets the matrix that gives the depth for the fog. Nothing calls it.
 * HOW: Keeps the address of the matrix.
 * Entry: the matrix and the set of lights, which may be 0.
 * Exit: nothing. */
/* @implements 0x0069AEE3 ff7 SetFogMatrix */
void SetFogMatrix(int matrix, FogMatrixOwner *lights)
{
    if (lights) {
        lights->fogMatrix = matrix;
    }
}

/* WHAT IT DOES: Switches the fog of a set of lights off.
 * HOW: Sets the kind of fog to 0 and the fog value to the one without fog.
 * Entry: the set of lights; it may be 0.
 * Exit: nothing. */
/* @implements 0x0069AEFA ff7 ClearFog */
void ClearFog(SceneLights *lights)
{
    if (lights) {
        lights->fogKind = 0;
        lights->fogColour = -0x1000000;
    }
}

/* WHAT IT DOES: Gives all vertices the same fog. Nothing calls it.
 * HOW: Sets the kind of fog to 1.
 * Entry: the fog value and the set of lights, which may be 0.
 * Exit: nothing. */
/* @implements 0x0069AF1F ff7 SetFixedFog */
void SetFixedFog(int colour, FixedFogSetting *lights)
{
    if (lights) {
        lights->fogKind = 1;
        lights->fogColour = colour;
    }
}

/* WHAT IT DOES: Sets the depth that the fog of a whole model is taken from. Nothing calls it.
 * HOW: It counts for the second kind of fog.
 * Entry: the depth as a float and the set of lights, which may be 0.
 * Exit: nothing. */
/* @implements 0x0069AF43 ff7 SetFogDepth */
void SetFogDepth(int depth, FogDepthSetting *lights)
{
    if (lights) {
        lights->heldDepth = depth;
    }
}

/* WHAT IT DOES: Gives a whole model the fog that belongs to one depth. Nothing calls it.
 * HOW: Makes the table with SetDepthFog and then sets the kind of fog to 2.
 * Entry: the depth, the near and the far depth, the matrix that gives the depth, the fog colour
 *        and the set of lights, which may be 0.
 * Exit: nothing. */
/* @implements 0x0069AF5A ff7 SetHeldDepthFog */
void SetHeldDepthFog(int depth, int nearValue, int farValue, Matrix4 *matrix, int colour, SceneLights *lights)
{
    if (lights) {
        SetDepthFog(nearValue, farValue, matrix, colour, lights);
        lights->fogKind = 2;
        lights->heldDepth = depth;
    }
}

/* WHAT IT DOES: Gives each vertex the fog that belongs to its own depth.
 * HOW: Sets the kind of fog to 3 and makes a table of 256 steps from black to the fog colour. A
 *      depth is turned into a step by the difference of the far and the near depth; the near
 *      depth is not taken off first.
 * Entry: the near and the far depth as floats, the matrix that gives the depth, the fog colour
 *        and the set of lights, which may be 0.
 * Exit: nothing. */
/* @implements 0x0069AF9A ff7 SetDepthFog */
void SetDepthFog(int nearValue, int farValue, Matrix4 *matrix, int colour, SceneLights *lights)
{
    int stepIndex;
    FogTableColour *fogStep;
    float share;

    if (lights) {
        lights->fogKind = 3;
        lights->fogColour = colour;
        *(int *)((char *)lights + 396) = nearValue;
        *(int *)((char *)lights + 400) = farValue;
        lights->depthRange = lights->farDepth - lights->nearDepth;
        lights->depthRangeInverse = 1.0f / lights->depthRange;
        lights->fogMatrix = (int)matrix;
        fogStep = (FogTableColour *)((int)lights + 420);
        for (stepIndex = 0; stepIndex < 256; stepIndex++) {
            share = (float)stepIndex / 255.0f;
            fogStep->red = (int)((float)(*(int *)((char *)&colour + 2) & 0xff) * share);
            fogStep->green = (int)((float)(*(int *)((char *)&colour + 1) & 0xff) * share);
            fogStep->blue = (int)((float)(colour & 0xff) * share);
            fogStep->opacity = 255;
            fogStep++;
        }
        lights->fogScale = 255.0f / lights->depthRange;
    }
}

/* WHAT IT DOES: Makes a set of three lights with an ambient light and no fog.
 * HOW: Makes the lights one by one and then the set.
 * Entry: the three directions, the three colours and the colour of the ambient light.
 * Exit: the set, or 0 when there is no memory. */
/* @implements 0x0069B0D3 ff7 CreateLightSet */
SceneLights *CreateLightSet(int firstDirection, int secondDirection, int thirdDirection, int firstColour, int secondColour, int thirdColour, int ambientColour)
{
    SceneLights *lightsHeld;
    LightSource *third;
    LightSource *lightOne;
    LightSource *second;

    lightOne = CreateLight(firstColour, firstDirection);
    second = CreateLight(secondColour, secondDirection);
    third = CreateLight(thirdColour, thirdDirection);
    lightsHeld = MakeLightSet(lightOne, second, third, ambientColour);
    if (lightsHeld) {
        ClearFog(lightsHeld);
    }
    return lightsHeld;
}

/* WHAT IT DOES: Makes a set of lights with fixed values. Nothing calls it.
 * HOW: The directions, the colours and the ambient light are written in the routine. The fog is
 *      grey and goes from the near to the far plane of the view.
 * Entry: nothing.
 * Exit: the set, or 0 when there is no memory. */
/* @implements 0x0069B146 ff7 CreateTestLightSet */
SceneLights *CreateTestLightSet(void)
{
    GraphicsState *state;
    int fogColour;
    int curSecondX;
    int secondY;
    int ownSecondZ;
    int thirdX;
    int thirdYNow;
    int oneThirdZ;
    SceneLights *thisLights;
    int firstXHere;
    int directionY1;
    int firstZHere;
    int curFirstColour[1];
    u8 ambientColour[4];
    int myThirdColour[1];
    int curSecondColour[1];

    firstXHere = 0x3e9b4000;
    directionY1 = 0x3ea90000;
    firstZHere = 0x3f657000;
    curSecondX = 0x3dc00000;
    secondY = 0x3e8ca000;
    ownSecondZ = -0x408ab000;
    thirdX = -0x40c76000;
    thirdYNow = -0x41492000;
    oneThirdZ = -0x40e67000;
    curFirstColour[0] = -1;
    curSecondColour[0] = -1;
    myThirdColour[0] = -1;
    *(u8 *)((char *)curFirstColour + 2) = 171;
    *(u8 *)((char *)curFirstColour + 1) = 112;
    *(u8 *)curFirstColour = 113;
    *(u8 *)((char *)curSecondColour + 2) = 110;
    *(u8 *)((char *)curSecondColour + 1) = 57;
    *(u8 *)curSecondColour = 59;
    *(u8 *)((char *)myThirdColour + 2) = 77;
    *(u8 *)((char *)myThirdColour + 1) = 77;
    *(u8 *)myThirdColour = 77;
    ambientColour[2] = 116;
    ambientColour[1] = 115;
    ambientColour[0] = 114;
    ambientColour[3] = 255;
    thisLights = CreateLightSet((int)&firstXHere, (int)&curSecondX, (int)&thirdX, curFirstColour[0], curSecondColour[0], myThirdColour[0], *(int *)ambientColour);
    if (thisLights) {
        state = GetGraphicsState();
        fogColour = -0x7f7f80;
        SetDepthFog(state->nearPlane, *(int *)((char *)state + 0x9a4), state->cameraMatrix, fogColour, thisLights);
    }
    return thisLights;
}
