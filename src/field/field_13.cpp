#include "game.h"

#pragma pack(push, 1)
/* the stored colour lists of one model */
typedef struct LitModel {
    int _00;                      /* 0x0000 */
    void *colours[25][300]; /* 0x0004 */
} LitModel;
#pragma pack(pop)

/* WHAT IT DOES: Gives all parts of a field model the colours of the light that circles it.
 * HOW: Goes through the bones and the polygon sets of each bone. The count of vertices starts
 *      again with each model.
 * Entry: the model, the light, a value that is not used, number of the model, place on the way
 *        of the light, nonzero to take the colours from the store.
 * Exit: always 1. */
/* @implements 0x0064F5F0 ff7 ShineOnModel */
int ShineOnModel(ModelScene *model, FieldPointLight *light, int unusedValues, int modelNumber, int pathPlace, int fromStore)
{
    int ownPolygonSet;
    int setIndex;
    int boneModel;
    int i;
    int bonePlace;
    int bones;

    bones = (int)model->skeleton;
    shineCountRestart = 1;
    if (bones) {
        bonePlace = *(int *)((char *)bones + 20);
        for (i = 0; i < *(int *)((char *)bones + 16); i++) {
            if (*(int *)((char *)bonePlace + 16) > 0 && (boneModel = *(int *)((char *)bonePlace + 24)) != 0) {
                for (setIndex = 0; setIndex < *(int *)((char *)bonePlace + 16); setIndex++) {
                    if (*(int *)((char *)boneModel + 4)) {
                        ownPolygonSet = *(int *)((char *)*(int *)((char *)boneModel + 4) + 4);
                        ShineOnPolygonSet((DrawnPolygonSet *)ownPolygonSet, light, modelNumber, pathPlace, fromStore);
                    }
                    *(&boneModel) += 8;
                }
            }
            *(&bonePlace) += 28;
        }
    }
    return 1;
}

/* WHAT IT DOES: Gives every vertex of a polygon set of a field model its colour under the
 *      circling light, new or from the store.
 * HOW: Goes through the parts of the set and counts the vertices in shineVertexCount. With the
 *      store in use the colour is taken from it, else ShineOnVertex works it out and it is put
 *      into the store. There is room for 300 vertices at each place of the light; the count is
 *      not checked.
 * Entry: the polygon set, the light, two numbers that choose the store's row, nonzero to use
 *        the store.
 * Exit: nothing; the drawn colours, the store shineColourStores and shineVertexCount are
 *        changed. */
/* @implements 0x0064F6C4 ff7 ShineOnPolygonSet */
void ShineOnPolygonSet(DrawnPolygonSet *polygonSet, FieldPointLight *light, int modelNumber, int pathPlace, int fromStore)
{
    int vertexIndex;
    ScreenVertex *drawn;
    LitVertex *theLitVertex;
    int partIndex;
    LockedVertices *lockedPartKept;
    GraphicsState *graphics;

    if (shineCountRestart) {
        shineVertexCount = 0;
        shineCountRestart = 0;
    }
    if (polygonSet) {
        graphics = GetGraphicsState();
        for (partIndex = 0; partIndex < *(int *)((char *)polygonSet + 16); partIndex++) {
            lockedPartKept = LockVertexBuffer(partIndex, polygonSet, graphics);
            if (lockedPartKept) {
                drawn = lockedPartKept->vertices;
                theLitVertex = lockedPartKept->litVertices;
                if (drawn && theLitVertex) {
                    for (vertexIndex = 0; vertexIndex < lockedPartKept->numVertices; vertexIndex++) {
                        if (fromStore) {
                            drawn->colour = (int)((LitModel *)shineColourStores)[modelNumber].colours[pathPlace][shineVertexCount];
                        } else {
                            ShineOnVertex(drawn, theLitVertex, *(int *)((char *)polygonSet->matrixSet + 20), light, (int)drawn + 16);
                            ((LitModel *)shineColourStores)[modelNumber].colours[pathPlace][shineVertexCount] = (void *)drawn->colour;
                        }
                        drawn++;
                        theLitVertex++;
                        shineVertexCount++;
                    }
                }
                UnlockVertexBuffer(partIndex, polygonSet, graphics);
            }
        }
    }
}

/* WHAT IT DOES: Works out the colour of one vertex under a point light.
 * HOW: Brings the vertex to the camera, takes the direction to the light at length 4096 and
 *      makes it shorter with the distance, down to nothing at the light's range. The light
 *      becomes the first of three lights in a set of its own; the other two are black. The
 *      vertex is then lit with its own colour, not below the even light. The sizes 2 and 1 are
 *      added to the distance and the range so that nothing is divided by 0.
 * Entry: the vertex, its normal and colour before lighting, matrix of the bone that is not
 *        used, the light, address of the drawn colour that is not used.
 * Exit: nothing; the drawn colour of the vertex is set. */
/* @implements 0x0064F840 ff7 ShineOnVertex */
void ShineOnVertex(ScreenVertex *vertex, LitVertex *litVertex, int unusedMatrix, FieldPointLight *light, int unusedColour)
{
    int vertexFloatsHere[4];
    int vertexColourUsed;
    s16 vertexPlace[2];
    s16 curVertexZ;
    int cameraMatrix[16];
    int turnedMatrix[16];
    int theCameraX;
    int theCameraY;
    int placeZ;
    int spare;
    int share;
    float theTowardX;
    float lightY;
    float towardZHeld;
    s16 rangeHeld;
    int noColour;
    int distance;

    rangeHeld = light->range;
    vertexPlace[0] = (int)vertex->x;
    vertexPlace[1] = (int)vertex->y;
    curVertexZ = *(float *)&vertex->z;
    rangeHeld++;
    if (!rangeHeld) {
        rangeHeld = 1;
    }
    PsxApplyMatrix((PsxMatrix *)&fieldCamera[0].x, (EffectScratchVector *)vertexPlace, (PsxVectorResult *)&theCameraX);
    theCameraX += fieldCameraOffset[0];
    theCameraY += fieldCameraOffsetY;
    placeZ += fieldCameraOffsetZ;
    theTowardX = (float)(light->x - theCameraX);
    lightY = (float)(light->y - theCameraY);
    towardZHeld = (float)(light->z - placeZ);
    distance = PsxSquareRoot0((int)(theTowardX * theTowardX + lightY * lightY + towardZHeld * towardZHeld)) + 2;
    theTowardX = (float)((int)theTowardX << 12) / (float)distance;
    lightY = (float)((int)lightY << 12) / (float)distance;
    towardZHeld = (float)((int)towardZHeld << 12) / (float)distance;
    share = ((rangeHeld - distance < 0 ? 0 : rangeHeld - distance) << 12) / rangeHeld;
    theTowardX = (float)((int)((float)share * theTowardX) >> 12);
    lightY = (float)((int)((float)share * lightY) >> 12);
    towardZHeld = (float)((int)((float)share * towardZHeld) >> 12);
    shinePointLight = 0;
    shinePointColour = light->lightColour;
    shinePointX = *(int *)&theTowardX;
    shinePointY = *(int *)&lightY;
    shinePointZ = *(int *)&towardZHeld;
    ColourToFloats(light->lightColour, (FloatColour *)shinePointFloats);
    ScaleColourToUnit((FloatColour *)shinePointFloats);
    theTowardX = 0.0f;
    lightY = 0.0f;
    towardZHeld = 0.0f;
    noColour = 0;
    shineBlackLight = 0;
    shineBlackColour = noColour;
    shineBlackX = *(int *)&theTowardX;
    shineBlackY = *(int *)&lightY;
    shineBlackZ = *(int *)&towardZHeld;
    ColourToFloats(noColour, (FloatColour *)shineBlackFloats);
    ScaleColourToUnit((FloatColour *)shineBlackFloats);
    shineLastLight = 0;
    shineLastColour = noColour;
    shineLastX = *(int *)&theTowardX;
    shineLastY = *(int *)&lightY;
    shineLastZ = *(int *)&towardZHeld;
    ColourToFloats(noColour, (FloatColour *)shineLastFloats);
    ScaleColourToUnit((FloatColour *)shineLastFloats);
    shineLights = 9;
    shineLightCount = 3;
    shineFirstLight = (int)&shinePointLight;
    shineSecondLight = (int)&shineBlackLight;
    shineThirdLight = (int)&shineLastLight;
    shineEvenColour = light->evenColour;
    ColourToFloats(light->evenColour, (FloatColour *)shineEvenFloats);
    CopyColourToUnit((FloatColour *)shineEvenFloats, (FourFloatColour *)shineEvenUnit);
    UpdateLightMatrices((SceneLights *)&shineLights);
    shineHasOwnMatrix = 0;
    MakeIdentityMatrix((Matrix4 *)shineOwnMatrix);
    shineFogColour = -0x1000000;
    PsxMatrixToTransposedFloat((PsxTurnMatrix *)&fieldCamera[0].x, (Matrix4 *)cameraMatrix);
    TransposeMatrix((Matrix4 *)cameraMatrix, (Matrix4 *)turnedMatrix);
    PrepareLightMatrix((Matrix4 *)turnedMatrix, (int)&shineLights);
    vertexColourUsed = litVertex->colour;
    ColourToFloats(vertexColourUsed, (FloatColour *)vertexFloatsHere);
    ScaleColourToUnit((FloatColour *)vertexFloatsHere);
    LightColouredVertexAboveAmbient(vertexColourUsed, (int)vertexFloatsHere, (int)shineReadyLights, litVertex->normal, (int)litVertex + 4, (int)litVertex + 20, (int)vertex + 16);
}

/* WHAT IT DOES: Works out the colours of a field model for every place of the light that
 *      circles it.
 * HOW: Goes round in steps up to 288, a circle and an eighth. The light's place across is the
 *      cosine, along the negative sine, and up another sine with its own speed; each is made
 *      smaller by its shift and multiplied by the size. The place is brought to the camera and
 *      the model is lit there; the colours go to the store of the model.
 * Entry: the model, the light, the bytes of the effect, number of the model, the way of the
 *        light.
 * Exit: always 1; the light's place and the store are changed. */
/* @implements 0x0064FC6E ff7 FillShineColourStore */
int FillShineColourStore(ModelScene *model, FieldPointLight *light, ModelEffectBytes *values, int modelNumber, ShinePath *path)
{
    s16 thisAngle;
    int curPathPlace;
    s16 height;
    s16 sizeKept;
    s16 heightAngleShift;
    s16 offset[2];
    s16 circleHeight;
    int myTurnedX;
    int cameraY;
    int ownTurnedZ;
    int unusedUsed;
    s16 shiftX;
    s16 shiftZ;
    s16 stepValue;
    s16 shiftY;

    curPathPlace = 0;
    sizeKept = path->scale;
    shiftX = path->shiftX;
    shiftY = path->shiftY;
    shiftZ = path->shiftZ;
    heightAngleShift = path->heightAngleShift;
    height = path->height;
    stepValue = path->step;
    while ((thisAngle = curPathPlace * stepValue) <= 288) {
        offset[0] = (fieldSineTable[thisAngle & 0xff].cosine >> shiftX) * sizeKept;
        offset[1] = (-fieldSineTable[thisAngle & 0xff].sine >> shiftY) * sizeKept;
        circleHeight = ((fieldSineTable[(u8)(thisAngle >> heightAngleShift)].sine >> shiftZ) + height) * sizeKept;
        PsxApplyMatrix((PsxMatrix *)&fieldCamera[0].x, (EffectScratchVector *)offset, (PsxVectorResult *)&myTurnedX);
        light->x = myTurnedX + fieldCameraOffset[0];
        light->y = cameraY + fieldCameraOffsetY;
        light->z = ownTurnedZ + fieldCameraOffsetZ;
        ShineOnModel(model, light, (int)values, modelNumber, curPathPlace, 0);
        curPathPlace++;
    }
    return 1;
}
