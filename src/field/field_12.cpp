#include "game.h"

/* WHAT IT DOES: Adds a colour to all parts of a field model.
 * HOW: Goes through the bones and the polygon sets of each bone.
 * Entry: skeleton of the model, red, green and blue to add.
 * Exit: always 1. */
/* @implements 0x0064F330 ff7 AddColourToSkeleton */
int AddColourToSkeleton(int skeleton, s16 red, s16 green, s16 blue)
{
    int ownPolygonSet;
    int setIndex;
    int boneModel;
    int boneIndex;
    int bone;

    if (skeleton) {
        bone = *(int *)((char *)skeleton + 20);
        for (boneIndex = 0; boneIndex < *(int *)((char *)skeleton + 16); boneIndex++) {
            if (*(int *)((char *)bone + 16) > 0 && (boneModel = *(int *)((char *)bone + 24)) != 0) {
                for (setIndex = 0; setIndex < *(int *)((char *)bone + 16); setIndex++) {
                    if (*(int *)((char *)boneModel + 4)) {
                        ownPolygonSet = *(int *)((char *)*(int *)((char *)boneModel + 4) + 4);
                        AddColourToPolygonSet(red, green, blue, (DrawnPolygonSet *)ownPolygonSet);
                    }
                    *(&boneModel) += 8;
                }
            }
            *(&bone) += 28;
        }
    }
    return 1;
}

/* WHAT IT DOES: Adds a colour to all vertices of a polygon set.
 * HOW: Red is moved to its place in the packed colour, two bytes up, and green one byte up. The
 *      sum is made from the colour before lighting and becomes the drawn colour, so that it
 *      does not grow from frame to frame.
 * Entry: red, green and blue to add, the polygon set.
 * Exit: nothing; the drawn colours are changed. */
/* @implements 0x0064F3ED ff7 AddColourToPolygonSet */
void AddColourToPolygonSet(s16 red, s16 green, s16 blue, DrawnPolygonSet *polygonSet)
{
    int vertexIndex;
    ScreenVertex *drawn;
    LitVertex *theLitVertex;
    int partIndex;
    int blueAddLocal;
    int redShare;
    LockedVertices *lockedPartKept;
    GraphicsState *graphics;
    int greenAdd;

    redShare = red << 16;
    greenAdd = green * 256;
    blueAddLocal = blue;
    if (polygonSet) {
        graphics = GetGraphicsState();
        for (partIndex = 0; partIndex < *(int *)((char *)polygonSet + 16); partIndex++) {
            lockedPartKept = LockVertexBuffer(partIndex, polygonSet, graphics);
            if (lockedPartKept) {
                drawn = lockedPartKept->vertices;
                theLitVertex = lockedPartKept->litVertices;
                if (drawn && theLitVertex) {
                    for (vertexIndex = 0; vertexIndex < lockedPartKept->numVertices; vertexIndex++) {
                        AddToPackedColour(redShare, greenAdd, blueAddLocal, (int *)((int)theLitVertex + 20), (int *)((int)drawn + 16));
                        drawn++;
                        theLitVertex++;
                    }
                }
                UnlockVertexBuffer(partIndex, polygonSet, graphics);
            }
        }
    }
}

/* WHAT IT DOES: Adds a colour to a packed one and holds each part between 0 and 255.
 * HOW: Red, green and blue are masked out one after the other; the opacity stays as it is.
 * Entry: red two bytes up, green one byte up, blue, address of the colour, address of the
 *        result.
 * Exit: nothing; the result is stored. */
/* @implements 0x0064F4F0 ff7 AddToPackedColour */
void AddToPackedColour(int red, int green, int blue, int *source, int *result)
{
    int partSum;
    int colour;

    colour = *source;
    partSum = (colour & 0xff0000) + red;
    if (partSum > 0xffffff) {
        colour |= 0xff0000;
    } else if (partSum < 0) {
        colour &= ~0xff0000;
    } else {
        colour = colour & ~0xff0000 | partSum & 0xff0000;
    }
    partSum = (colour & 0xff00) + green;
    if (partSum > 0xffff) {
        colour |= 0xff00;
    } else if (partSum < 0) {
        colour &= ~0xff00;
    } else {
        colour = colour & ~0xff00 | partSum & 0xff00;
    }
    partSum = (colour & 0xff) + blue;
    if (partSum > 255) {
        colour |= 0xff;
    } else if (partSum < 0) {
        colour &= ~0xff;
    } else {
        colour = colour & ~0xff | partSum & 0xff;
    }
    *result = colour;
}
