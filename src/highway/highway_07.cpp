#include "game.h"

/* WHAT IT DOES: Sets an object on the road to empty.
 * HOW: Gives it the identity as its matrix, the root as its parent, its number in the list, and
 *      no model and no neighbours.
 * Entry: its number in the list.
 * Exit: nothing. */
/* @implements 0x00659240 ff7 Object::InitHighwayNode */
void Object::InitHighwayNode(s16 nodeNumber)
{
    PsxSetIdentityMatrix((PsxTurnMatrix *)this);
    ((PsxTurnMatrix *)this)->parentNode = (int)highwayNodes;
    ((PsxTurnMatrix *)this)->nodeNumber = nodeNumber;
    ((PsxTurnMatrix *)this)->modelNumber = 0;
    ((PsxTurnMatrix *)this)->previousNode = 0;
    ((PsxTurnMatrix *)this)->nextNode = 0;
}

/* WHAT IT DOES: Puts an object on the road at a place, with a turn.
 * HOW: Makes its matrix from the angles, in the order y, x, z, and writes the place into it.
 * Entry: the place; the angles.
 * Exit: nothing. */
/* @implements 0x0065928D ff7 Object::SetHighwayNodePlace */
void Object::SetHighwayNodePlace(HighwayEffect *place, EffectScratchVector *angles)
{
    PsxRotMatrixYXZ(angles, (PsxMatrix *)this);
    ((PsxMatrix *)this)->transX = place->placeX;
    ((PsxMatrix *)this)->transY = place->placeY;
    ((PsxMatrix *)this)->transZ = place->placeZ;
}

/* WHAT IT DOES: Hangs an object on another one.
 * HOW: Its level is one below that of the parent; it goes to the end of the list of its level.
 * Entry: the parent.
 * Exit: nothing. */
/* @implements 0x006592CD ff7 Object::HangHighwayNode */
void Object::HangHighwayNode(PsxTurnMatrix *parent)
{
    s16 level;

    ((HighwayLinkedNode *)this)->parentNode = parent;
    level = parent->nodeLevel + 1;
    ((HighwayLinkedNode *)this)->nodeLevel = level;
    ((Object *)highwayNodes)->LinkHighwayNode((HighwayLinkedNode *)this, level);
}

/* WHAT IT DOES: Takes an object out of the list of its level.
 * HOW: Joins its two neighbours.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00659312 ff7 Object::UnlinkHighwayNode */
void Object::UnlinkHighwayNode(void)
{
    ((HighwayUnlinkedNode *)this)->previousNode->nextNode = (int)((HighwayUnlinkedNode *)this)->nextNode;
    ((HighwayUnlinkedNode *)this)->nextNode->previousNode = (int)((HighwayUnlinkedNode *)this)->previousNode;
}

/* WHAT IT DOES: Takes an object off the road.
 * HOW: Takes it out of the list of its level and gives its place back.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0065933B ff7 Object::FreeHighwayNode */
void Object::FreeHighwayNode(void)
{
    this->UnlinkHighwayNode();
    ((Object *)highwayNodes)->GiveBackHighwayNodePlace(((HighwayFreedNode *)this)->nodeNumber);
}

/* WHAT IT DOES: Gives an object its model and its number in the list.
 * HOW: Fetches the model from the list of the loaded ones and notes both numbers.
 * Entry: the number of the model; the number in the list.
 * Exit: nothing. */
/* @implements 0x00659361 ff7 Object::SetHighwayNodeModel */
void Object::SetHighwayNodeModel(s16 modelNumber, s16 nodeNumber)
{
    ((HighwayModelNode *)this)->model = ((Object *)highwayModels)->GetHighwayModel(modelNumber);
    ((HighwayModelNode *)this)->nodeNumber = nodeNumber;
    ((HighwayModelNode *)this)->modelNumber = modelNumber;
}

/* WHAT IT DOES: Gives an object another model.
 * HOW: Fetches the model from the list of the loaded ones and notes its number.
 * Entry: the number of the model.
 * Exit: nothing. */
/* @implements 0x0065939A ff7 Object::ChangeHighwayNodeModel */
void Object::ChangeHighwayNodeModel(s16 modelNumber)
{
    ((HighwayRemodelledNode *)this)->model = ((Object *)highwayModels)->GetHighwayModel(modelNumber);
    ((HighwayRemodelledNode *)this)->modelNumber = modelNumber;
}

/* WHAT IT DOES: Gives the matrix of an object as seen from the camera.
 * HOW: Copies the matrix, joins it with that of the parent unless that is the root, and takes
 *      away the point everything is drawn around.
 * Entry: the place for the matrix.
 * Exit: returns this; the matrix is written. */
/* @implements 0x006593C8 ff7 Object::GetHighwayNodeMatrix */
HighwayNodeMatrix *Object::GetHighwayNodeMatrix(PsxMatrix *result)
{
    HighwayNodeMatrix *node;

    node = (HighwayNodeMatrix *)this;
    result->m00 = node->m00;
    result->m01 = node->m01;
    result->m02 = node->m02;
    result->m10 = node->m10;
    result->m11 = node->m11;
    result->m12 = node->m12;
    result->m20 = node->m20;
    result->m21 = node->m21;
    result->m22 = node->m22;
    result->transX = node->transX;
    result->transY = node->transY;
    result->transZ = node->transZ;
    if (((HighwayNodeMatrix *)this)->parentNode != (int)highwayNodes) {
        PsxCompMatrix((PsxMatrix *)((HighwayNodeMatrix *)this)->parentNode, (char *)result, (PsxMatrixNode *)result);
    }
    result->transX -= highwayCamera->originX;
    result->transY -= highwayCamera->originY;
    result->transZ -= highwayCamera->originZ;
    return (HighwayNodeMatrix *)this;
}

/* WHAT IT DOES: Draws an object on the road.
 * HOW: Does nothing without a model. Turns its matrix into floats, multiplies it with that of
 *      the parent unless that is the root, takes away the point everything is drawn around and
 *      multiplies with the camera. An effect that darkens every corner with its depth is tied
 *      to the model before it is drawn.
 * Entry: a value that is not used.
 * Exit: nothing. */
/* @implements 0x006594E3 ff7 Object::DrawHighwayNode */
void Object::DrawHighwayNode(int unusedValue)
{
    u8 effect[12];
    int matrixRoutine;
    int colourRoutine;
    int unused[12];
    int oneParentMatrix[16];
    GraphicsState *oneGraphics;

    oneGraphics = GetGraphicsState();
    if (!((PsxTurnMatrix *)this)->nodeModel) {
    } else {
        HighwayNodeToFloat((PsxTurnMatrix *)this, (Matrix4 *)((int)this + 32));
        if (((PsxTurnMatrix *)this)->parentNode != (int)highwayNodes) {
            HighwayNodeToFloat((PsxTurnMatrix *)((PsxTurnMatrix *)this)->parentNode, (Matrix4 *)oneParentMatrix);
            MultiplyMatrixInPlace((Matrix4 *)oneParentMatrix, (Matrix4 *)((int)this + 32));
        }
        ((PsxTurnMatrix *)this)->floatMoveX -= (float)highwayCamera->originX * 1.0f;
        ((PsxTurnMatrix *)this)->floatMoveY -= (float)highwayCamera->originY * 1.0f;
        ((PsxTurnMatrix *)this)->floatMoveZ -= (float)highwayCamera->originZ * 1.0f;
        MultiplyMatrixInPlace(highwayMatrices->cameraMatrix, (Matrix4 *)((int)this + 32));
        SetModelMatrix((int)this + 32, (int *)((PsxTurnMatrix *)this)->nodeModel, oneGraphics);
        InitVertexEffect(18, (ModelDrawState *)effect);
        colourRoutine = (int)FogHighwayColour;
        effect[1] = 1;
        matrixRoutine = (int)SetHighwayFogMatrix;
        highwayMatrices->fogMatrix = (Matrix4 *)((int)this + 32);
        ApplyPolygonSetEffect((ModelDrawState *)effect, (DrawnPolygonSet *)*(int *)((char *)((PsxTurnMatrix *)this)->nodeModel + 4));
        DrawModelPolygonSet(((PsxTurnMatrix *)this)->nodeModel, oneGraphics);
    }
}

/* WHAT IT DOES: Turns the matrix of an object into floats.
 * HOW: Hands on to the routine that also swaps rows and columns. A test that is never true
 *      stands around a scaling of the move by 1.
 * Entry: the matrix; the place for the result.
 * Exit: nothing. */
/* @implements 0x0065966F ff7 HighwayNodeToFloat */
void HighwayNodeToFloat(PsxTurnMatrix *matrix, Matrix4 *result)
{
    PsxMatrixToTransposedFloat(matrix, result);
    if (0) {
        result->m30 *= 1.0f;
        result->m31 *= 1.0f;
        result->m32 *= 1.0f;
    }
}

/* WHAT IT DOES: Draws a part of the backdrop.
 * HOW: Takes the camera without its move, sets it 1200 lower, and draws the model without the
 *      darkening. The mark of the roll chooses between two matrices that are the same.
 * Entry: a height and a second value, neither of them used; the mark that the road rolls.
 * Exit: nothing. */
/* @implements 0x006596C0 ff7 Object::DrawHighwayBackdropNode */
void Object::DrawHighwayBackdropNode(int unusedHeight, int unusedValue, u8 roadRolls)
{
    Matrix4 *cameraMatrix;
    int viewMatrix[13];
    float viewY;
    int unused[2];
    GraphicsState *oneGraphics;

    oneGraphics = GetGraphicsState();
    HighwayNodeToFloat((PsxTurnMatrix *)this, (Matrix4 *)((int)this + 32));
    cameraMatrix = roadRolls ? highwayMatrices->cameraMatrix : highwayMatrices->cameraMatrix;
    *(Block64 *)viewMatrix = *(Block64 *)cameraMatrix;
    KeepMatrixRotation((Matrix4 *)viewMatrix);
    viewY -= 1200.0f;
    MultiplyMatrixInPlace((Matrix4 *)viewMatrix, (Matrix4 *)((int)this + 32));
    SetModelMatrix((int)this + 32, (int *)((PsxTurnMatrix *)this)->nodeModel, oneGraphics);
    DrawModelPolygonSet(((PsxTurnMatrix *)this)->nodeModel, oneGraphics);
}

/* WHAT IT DOES: Sets up the list of all objects on the road.
 * HOW: The list begins with the root object. Then come two ends for each of ten levels, joined
 *      to each other, and 400 places for objects, strung together with each pointing to the
 *      next free one.
 * Entry: nothing.
 * Exit: returns this. */
/* @implements 0x0065977D ff7 Object::MakeHighwayNodeList */
HighwayNodeListWork *Object::MakeHighwayNodeList(void)
{
    int i;
    int level;

    this->InitHighwayNode(0);
    ((HighwayNodeListWork *)this)->rootLevel = 0;
    ((HighwayNodeListWork *)this)->firstFreeNode = 0;
    for (i = 0; i < 400; i++) {
        *(s16 *)((char *)this + i * 2 + 0xc55a) = i + 1;
    }
    for (level = 0; level < 10; level++) {
        *(int *)((char *)this + level * 120 + 232) = 0;
        *(int *)((char *)this + level * 120 + 236) = (int)this + level * 120 + 0x528;
        *(int *)((char *)this + level * 120 + 0x598) = (int)this + level * 120 + 120;
        *(int *)((char *)this + level * 120 + 0x59c) = 0;
    }
    return (HighwayNodeListWork *)this;
}

/* WHAT IT DOES: Takes a free place for an object.
 * HOW: The first free place is taken and the next one in the chain moves up. It does not look
 *      whether any is left.
 * Entry: nothing.
 * Exit: returns the number of the place. */
/* @implements 0x0065985C ff7 Object::TakeHighwayNodePlace */
s16 Object::TakeHighwayNodePlace(void)
{
    s16 place;

    place = ((s16 *)this)[25260];
    ((s16 *)this)[25260] = ((s16 *)this)[((s16 *)this)[25260] + 25261];
    return place;
}

/* WHAT IT DOES: Gives the place of an object back.
 * HOW: Puts it in front of the chain of free places.
 * Entry: the number of the place.
 * Exit: nothing. */
/* @implements 0x0065989A ff7 Object::GiveBackHighwayNodePlace */
void Object::GiveBackHighwayNodePlace(s16 place)
{
    ((s16 *)this)[place + 25261] = ((s16 *)this)[25260];
    ((s16 *)this)[25260] = place;
}

/* WHAT IT DOES: Puts a new object on the road at a place and with the angles given.
 * HOW: Takes a free slot of 120 bytes, hangs it on its parent, sets its model, then its place
 *      and angles.
 * Entry: this = the list of objects; modelNumber = the number of the model; parent = the
 *        parent; placeX to placeZ = x, y, z; angleX to angleZ = the angles
 * Exit: returns the slot */
/* @implements 0x006598CE ff7 Object::AddHighwayNode */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
PsxTurnMatrix *Object::AddHighwayNode(s16 modelNumber, PsxTurnMatrix *parent, int placeX, int placeY, int placeZ, s16 angleX, s16 angleY, s16 angleZ)
{
    s16 turns[4] = {angleX, angleY, angleZ};
    PsxTurnMatrix *theNode;
    int place[4] = {placeX, placeY, placeZ};
    s16 slot;

    slot = this->TakeHighwayNodePlace();
    theNode = (PsxTurnMatrix *)((int)this + slot * 120 + 0x9d8);
    ((Object *)theNode)->HangHighwayNode(parent);
    ((Object *)theNode)->SetHighwayNodeModel(modelNumber, slot);
    ((Object *)theNode)->SetHighwayNodePlace((HighwayEffect *)place, (EffectScratchVector *)turns);
    return theNode;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Puts a new object on the road, with place and angles handed over as records.
 * HOW: Takes a free slot of 120 bytes, hangs it on its parent, sets its model, then its place
 *      and angles.
 * Entry: the number of the model; the parent; the place; the angles.
 * Exit: returns the slot. */
/* @implements 0x00659963 ff7 Object::AddHighwayNodeAt */
int Object::AddHighwayNodeAt(s16 modelNumber, PsxTurnMatrix *parent, HighwayEffect *place, EffectScratchVector *angles)
{
    int object;
    s16 slot;

    slot = this->TakeHighwayNodePlace();
    object = (int)this + slot * 120 + 0x9d8;
    ((Object *)object)->HangHighwayNode(parent);
    ((Object *)object)->SetHighwayNodeModel(modelNumber, slot);
    ((Object *)object)->SetHighwayNodePlace(place, angles);
    return object;
}

/* WHAT IT DOES: Puts an object at the end of the list of its level.
 * HOW: It goes between the last object and the end mark of the level.
 * Entry: the object; the level.
 * Exit: nothing. */
/* @implements 0x006599C3 ff7 Object::LinkHighwayNode */
void Object::LinkHighwayNode(HighwayLinkedNode *node, int level)
{
    node->previousNode = (HighwayLinkedNode *)*(int *)((char *)this + level * 120 + 0x598);
    node->nextNode = node->previousNode->nextNode;
    *(int *)((char *)*(int *)((char *)this + level * 120 + 0x598) + 116) = (int)node;
    *(int *)((char *)this + level * 120 + 0x598) = (int)node;
}
