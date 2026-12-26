/* @flags /Od /Ob1 */
#include "game.h"

/* WHAT IT DOES: Makes the object that draws the coaster: its two matrices and all its sprites.
 * HOW: Loads the digits, the board for the points, the frame of the power bar, the pause sign,
 *      the sight, three pictures of the beam and the track. Triangles, and pieces of track,
 *      each get two sprites: one for corners that are ready for the screen, and one for faces
 *      that the driver still has to cut off at the edge of the view.
 * Entry: nothing.
 * Exit: the object itself. */
/* @implements 0x005EF440 ff7 Object::CreateCoasterDrawing */
Matrix4 *Object::CreateCoasterDrawing(void)
{
    ((Matrix4 *)this)->digits = this->CreateCoasterSprite(12, 4, coasterDigitsName, 128);
    ((Matrix4 *)this)->pointsBoard = this->CreateCoasterSprite(12, 4, "co1.tim", 128);
    ((Matrix4 *)this)->powerBar = this->CreateCoasterSprite(10, 4, 0, 0);
    ((Matrix4 *)this)->powerFrame = this->CreateCoasterSprite(12, 4, "waku2.tim", 128);
    ((Matrix4 *)this)->pauseSign = this->CreateCoasterSprite(12, 4, "pause.tim", 128);
    ((Matrix4 *)this)->solidTriangles = this->CreateCoasterSprite(2, 4, 0, 0);
    ((Matrix4 *)this)->solidCutTriangles = this->CreateCoasterSprite(3, 4, 0, 0);
    ((Matrix4 *)this)->solidFace = (int)AllocSnowboardMemory(8);
    ((Matrix4 *)this)->clearTriangles = this->CreateCoasterSprite(2, 1, 0, 0);
    ((Matrix4 *)this)->clearCutTriangles = this->CreateCoasterSprite(3, 1, 0, 0);
    ((Matrix4 *)this)->clearFace = (int)AllocSnowboardMemory(8);
    ((Matrix4 *)this)->track = this->CreateCoasterSprite(12, 4, "rail.tim", 0);
    ((Matrix4 *)this)->cutTrack = this->CreateCoasterSprite(13, 4, "rail.tim", 0);
    ((Matrix4 *)this)->trackFace = (int)AllocSnowboardMemory(8);
    ((Matrix4 *)this)->sight = this->CreateCoasterSprite(12, 4, "sight.tim", 128);
    ((Matrix4 *)this)->firstBeam = this->CreateCoasterSprite(12, 1, "beam1.tim", 0);
    ((Matrix4 *)this)->secondBeam = this->CreateCoasterSprite(12, 1, "beam2.tim", 0);
    ((Matrix4 *)this)->thirdBeam = this->CreateCoasterSprite(12, 1, "beam3.tim", 0);
    ((Matrix4 *)this)->currentBeam = ((Matrix4 *)this)->firstBeam;
    ((Matrix4 *)this)->fade = this->CreateCoasterSprite(8, 0, 0, 0x4000);
    ((Matrix4 *)this)->toView = (Matrix4 *)this;
    ((Matrix4 *)this)->toScreen = (Matrix4 *)((int)this + 64);
    MakeIdentityMatrix(((Matrix4 *)this)->toView);
    MakeIdentityMatrix(((Matrix4 *)this)->toScreen);
    return (Matrix4 *)this;
}

/* WHAT IT DOES: Frees what the object that draws the coaster holds.
 * HOW: Frees all sprites and the three small records for faces that are cut off.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005EF698 ff7 Object::FreeCoasterDrawing */
void Object::FreeCoasterDrawing(void)
{
    int trackFace;
    int clearQuad;
    int solidQuad;

    FreeSprite(((CoasterDrawingFreed *)this)->solidTriangles);
    FreeSprite(((CoasterDrawingFreed *)this)->solidCutTriangles);
    FreeSprite(((CoasterDrawingFreed *)this)->clearTriangles);
    FreeSprite(((CoasterDrawingFreed *)this)->clearCutTriangles);
    FreeSprite(((CoasterDrawingFreed *)this)->track);
    FreeSprite(((CoasterDrawingFreed *)this)->cutTrack);
    FreeSprite(((CoasterDrawingFreed *)this)->sight);
    FreeSprite(((CoasterDrawingFreed *)this)->firstBeam);
    FreeSprite(((CoasterDrawingFreed *)this)->secondBeam);
    FreeSprite(((CoasterDrawingFreed *)this)->thirdBeam);
    FreeSprite(((CoasterDrawingFreed *)this)->digits);
    FreeSprite(((CoasterDrawingFreed *)this)->pointsBoard);
    FreeSprite(((CoasterDrawingFreed *)this)->powerBar);
    FreeSprite(((CoasterDrawingFreed *)this)->powerFrame);
    FreeSprite(((CoasterDrawingFreed *)this)->pauseSign);
    FreeSprite(((CoasterDrawingFreed *)this)->fade);
    solidQuad = ((CoasterDrawingFreed *)this)->solidFace;
    FreeSnowboardMemory(solidQuad);
    clearQuad = ((CoasterDrawingFreed *)this)->clearFace;
    FreeSnowboardMemory(clearQuad);
    trackFace = ((CoasterDrawingFreed *)this)->trackFace;
    FreeSnowboardMemory(trackFace);
}

/* WHAT IT DOES: Makes one sprite of the coaster.
 * HOW: Fills the options with the blend kind, the folder, archive 9 and the flags of the
 *      picture. The flags are joined to those that are there already.
 * Entry: the kind of shape, the blend kind (4 is none), the name of the picture or 0, and flags
 *        for the picture.
 * Exit: the sprite, or 0. */
/* @implements 0x005EF80D ff7 Object::CreateCoasterSprite */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int Object::CreateCoasterSprite(int shapeKind, int blendMode, char *pictureName, int extraFlags)
{
    int loadOptions[2];
    int convertsSource;
    int thisUnused[6];
    void *pathNow;
    int unused[7];
    int ownFromArchive;
    int archiveHere;
    int nameRoutine;
    int unusedNow[8];
    int imageFlags;
    GraphicsState *this_graphics;
    int created;

    this_graphics = GetGraphicsState();
    created = 0;
    memset(loadOptions, 0, 116);
    InitBlendLoadOptions(blendMode, (GraphicsLoadOptions *)loadOptions);
    pathNow = GetCoasterPath();
    if (blendMode != 4) {
        SetLoadBlendMode(blendMode, (GraphicsLoadOptions *)loadOptions);
    }
    convertsSource = 0;
    ownFromArchive = 1;
    archiveHere = 9;
    nameRoutine = 0;
    imageFlags |= extraFlags;
    created = (int)CreateSprite(1, shapeKind, (GraphicsLoadOptions *)loadOptions, pictureName, (SoftwareRenderer *)this_graphics->spriteKit);
    if (created) {
        *(int *)((char *)created + 52) |= 2;
    }
    return created;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Brings the points of a target's box to the screen.
 * HOW: Projects eight points, though only six were filled, and packs each as y in the upper and
 *      x in the lower half.
 * Entry: the points, and the place for the results.
 * Exit: nothing. */
/* @implements 0x005EF8CA ff7 Object::ProjectCoasterBox */
void Object::ProjectCoasterBox(int points, int *results)
{
    float screenX;
    float y;
    int unused[2];
    int thePoint;

    for (thePoint = 0; thePoint < 8; thePoint++) {
        this->ProjectCoasterPoint((CoasterTriangle *)(points + thePoint * 8), ((CoasterBoxDrawing *)this)->toScreen, (ClipPoint *)&screenX);
        results[thePoint] = (int)y << 16 | (u16)(int)screenX;
    }
}

/* WHAT IT DOES: Brings the three corners of a triangle to the screen.
 * HOW: Packs each result as y in the upper and x in the lower half.
 * Entry: the triangle, and the place for the results.
 * Exit: nothing. */
/* @implements 0x005EF93A ff7 Object::ProjectCoasterTriangle */
void Object::ProjectCoasterTriangle(int triangle, int *results)
{
    float screenX;
    float y;
    int unused[2];
    int corner;

    for (corner = 0; corner < 3; corner++) {
        this->ProjectCoasterPoint((CoasterTriangle *)(triangle + corner * 8), ((CoasterCornerDrawing *)this)->toScreen, (ClipPoint *)&screenX);
        results[corner] = (int)y << 16 | (u16)(int)screenX;
    }
}

/* WHAT IT DOES: Draws all triangles of a model of a target or of the car.
 * HOW: Goes through them with the solid and the clear sprites; each has 36 bytes. The shapes
 *      with four corners of a model are not drawn.
 * Entry: the address of the triangles and the model.
 * Exit: nothing. */
/* @implements 0x005EF9AA ff7 Object::DrawCoasterModel */
void Object::DrawCoasterModel(CoasterDrawnModel *drawn)
{
    int left;
    s16 count;
    CoasterTriangle *current;

    current = (CoasterTriangle *)drawn->triangles;
    count = drawn->model->triangleCount;
    for (left = count; left > 0; left--) {
        this->DrawCoasterTriangle(current, (DrawingList *)((CoasterModelDrawing *)this)->solidTriangles, ((CoasterModelDrawing *)this)->solidCutTriangles, (DrawingList *)((CoasterModelDrawing *)this)->clearTriangles, ((CoasterModelDrawing *)this)->clearCutTriangles, (QuadHandle *)((CoasterModelDrawing *)this)->solidFace, (QuadHandle *)((CoasterModelDrawing *)this)->clearFace);
        *(int *)&current += 36;
    }
}

/* WHAT IT DOES: Draws all triangles of the small model beside the points of a hit.
 * HOW: The same work as for the other models.
 * Entry: the address of the triangles and the model.
 * Exit: nothing. */
/* @implements 0x005EFA3A ff7 Object::DrawCoasterStillModel */
void Object::DrawCoasterStillModel(CoasterDrawnStill *drawn)
{
    int left;
    s16 count;
    CoasterTriangle *current;

    current = (CoasterTriangle *)drawn->triangles;
    count = drawn->model->triangleCount;
    for (left = count; left > 0; left--) {
        this->DrawCoasterTriangle(current, (DrawingList *)((CoasterStillDrawing *)this)->solidTriangles, ((CoasterStillDrawing *)this)->solidCutTriangles, (DrawingList *)((CoasterStillDrawing *)this)->clearTriangles, ((CoasterStillDrawing *)this)->clearCutTriangles, (QuadHandle *)((CoasterStillDrawing *)this)->solidFace, (QuadHandle *)((CoasterStillDrawing *)this)->clearFace);
        *(int *)&current += 36;
    }
}

/* One of the two sets of texture coordinates for the corners of a quad. */
inline CoasterTexturePlace *QuadTexture(int backSide)
{
    return backSide ? (CoasterTexturePlace *)&trackBackTexture[0].u : (CoasterTexturePlace *)trackFrontTexture;
}

/* WHAT IT DOES: Draws a piece of the track, a textured shape with four corners, twice, each
 *      corner darkened by its depth.
 * HOW: Gets the depth of the four corners and from it a grey for each. If no corner is in front
 *      of the camera, nothing is drawn. If all are, the corners are projected here and written
 *      as two shapes of finished vertices. If only some are, two faces with view coordinates
 *      are queued for cutting. The second shape has its corners in the other order, so that the
 *      track is seen from both sides. A piece is eight points long; the second edge starts one
 *      point further on.
 * Entry: the place of the piece on the first edge of the track, and the address of its place on
 *        the second.
 * Exit: nothing. */
/* @implements 0x005EFACA ff7 Object::DrawCoasterTrackPiece */
void Object::DrawCoasterTrackPiece(CoasterTriangle *firstEdge, int secondEdge)
{
    int target;
    int oneVertices;
    ScreenVertex *backFourth;
    ScreenVertex *backCUsed;
    ScreenVertex *backSecond;
    ScreenVertex *backAHeld;
    ScreenVertex *frontDHere;
    ScreenVertex *frontC;
    ScreenVertex *frontB;
    ScreenVertex *frontFirstHere;
    int x3;
    int fourthY;
    int fourthZ;
    int w3;
    int thirdX;
    int thirdYNow;
    int oneThirdZ;
    int w2;
    int curSecondX;
    int secondY;
    int ownSecondZ;
    int w1;
    int firstXHeld;
    int firstYKept;
    int curFirstZ;
    int w0;
    float depthNow;
    int greyValue;
    float lightUsed;
    CoasterTexturePlaces *textureHere;
    int firstColourUsed;
    int curSecondColour;
    int thirdColourUsed;
    int oneFourthColour;
    int anyInFront;
    int corner;
    CoasterTriangle *pointANow;
    int mySecondPoint;
    int thirdPointNow;
    int fourthPoint;
    void *viewXNow;
    void *thisViewY;
    void *view_z_at;
    int viewB[3];
    int thirdViewBuffer[3];
    int fourthViewHere[3];
    int ownIsCut;
    int white;

    white = -1;
    textureHere = (CoasterTexturePlaces *)QuadTexture(0);
    ownIsCut = 0;
    anyInFront = 0;
    pointANow = firstEdge;
    mySecondPoint = secondEdge + 8;
    thirdPointNow = (int)firstEdge + 64;
    fourthPoint = secondEdge + 72;
    for (corner = 0; corner < 4; corner++) {
        depthNow = this->GetCoasterPointDepth((CoasterTriangle *)*(int *)((char *)&pointANow + corner * 4), ((CoasterTrackDrawing *)this)->toView);
        if (depthNow < 0.0f) {
            ownIsCut = 1;
        }
        if (depthNow > 0.0f) {
            anyInFront = 1;
        }
        lightUsed = this->GetCoasterLight(depthNow);
        greyValue = (int)(lightUsed * 255.0f);
        *(int *)((char *)&firstColourUsed + corner * 4) = greyValue << 16 | ~0xffffff | greyValue * 256 | greyValue;
    }
    if (anyInFront) {
        if (!ownIsCut) {
            ReserveSpritePrimitives(2, ((CoasterTrackDrawing *)this)->track);
            this->ProjectCoasterPoint(firstEdge, ((CoasterTrackDrawing *)this)->toScreen, (ClipPoint *)&firstXHeld);
            this->ProjectCoasterPoint((CoasterTriangle *)(secondEdge + 8), ((CoasterTrackDrawing *)this)->toScreen, (ClipPoint *)&curSecondX);
            this->ProjectCoasterPoint((CoasterTriangle *)((int)firstEdge + 64), ((CoasterTrackDrawing *)this)->toScreen, (ClipPoint *)&thirdX);
            this->ProjectCoasterPoint((CoasterTriangle *)(secondEdge + 72), ((CoasterTrackDrawing *)this)->toScreen, (ClipPoint *)&x3);
            frontFirstHere = ((CoasterTrackDrawing *)this)->track->currentVertices;
            *(int *)&frontFirstHere->x = firstXHeld;
            *(int *)&frontFirstHere->y = firstYKept;
            frontFirstHere->z = curFirstZ;
            frontFirstHere->rhw = w0;
            frontFirstHere->colour = firstColourUsed;
            frontFirstHere->specular = white;
            frontFirstHere->u = trackBackTexture[0].u;
            frontFirstHere->v = trackBackTexture[0].v;
            frontB = ((CoasterTrackDrawing *)this)->track->currentVertices + 2;
            *(int *)&frontB->x = curSecondX;
            *(int *)&frontB->y = secondY;
            frontB->z = ownSecondZ;
            frontB->rhw = w1;
            frontB->colour = curSecondColour;
            frontB->specular = white;
            frontB->u = trackSecondU;
            frontB->v = trackSecondV;
            frontC = ((CoasterTrackDrawing *)this)->track->currentVertices + 1;
            *(int *)&frontC->x = thirdX;
            *(int *)&frontC->y = thirdYNow;
            frontC->z = oneThirdZ;
            frontC->rhw = w2;
            frontC->colour = thirdColourUsed;
            frontC->specular = white;
            frontC->u = trackThirdU;
            frontC->v = trackThirdV;
            frontDHere = ((CoasterTrackDrawing *)this)->track->currentVertices + 3;
            *(int *)&frontDHere->x = x3;
            *(int *)&frontDHere->y = fourthY;
            frontDHere->z = fourthZ;
            frontDHere->rhw = w3;
            frontDHere->colour = oneFourthColour;
            frontDHere->specular = white;
            frontDHere->u = trackFourthU;
            frontDHere->v = trackFourthV;
            *(int *)((char *)((CoasterTrackDrawing *)this)->track + 112) += ((CoasterTrackDrawing *)this)->track->vertexBytes;
            backAHeld = ((CoasterTrackDrawing *)this)->track->currentVertices;
            *(int *)&backAHeld->x = firstXHeld;
            *(int *)&backAHeld->y = firstYKept;
            backAHeld->z = curFirstZ;
            backAHeld->rhw = w0;
            backAHeld->colour = firstColourUsed;
            backAHeld->specular = white;
            backAHeld->u = textureHere->firstU;
            backAHeld->v = textureHere->firstV;
            backSecond = ((CoasterTrackDrawing *)this)->track->currentVertices + 1;
            *(int *)&backSecond->x = curSecondX;
            *(int *)&backSecond->y = secondY;
            backSecond->z = ownSecondZ;
            backSecond->rhw = w1;
            backSecond->colour = curSecondColour;
            backSecond->specular = white;
            backSecond->u = textureHere->secondU;
            backSecond->v = textureHere->secondV;
            backCUsed = ((CoasterTrackDrawing *)this)->track->currentVertices + 2;
            *(int *)&backCUsed->x = thirdX;
            *(int *)&backCUsed->y = thirdYNow;
            backCUsed->z = oneThirdZ;
            backCUsed->rhw = w2;
            backCUsed->colour = thirdColourUsed;
            backCUsed->specular = white;
            backCUsed->u = textureHere->thirdU;
            backCUsed->v = textureHere->thirdV;
            backFourth = ((CoasterTrackDrawing *)this)->track->currentVertices + 3;
            *(int *)&backFourth->x = x3;
            *(int *)&backFourth->y = fourthY;
            backFourth->z = fourthZ;
            backFourth->rhw = w3;
            backFourth->colour = oneFourthColour;
            backFourth->specular = white;
            backFourth->u = textureHere->fourthU;
            backFourth->v = textureHere->fourthV;
        } else {
            oneVertices = 0;
            this->TransformCoasterPoint(firstEdge, ((CoasterTrackDrawing *)this)->toView, (CoasterSeenPoint *)&viewXNow);
            this->TransformCoasterPoint((CoasterTriangle *)(secondEdge + 8), ((CoasterTrackDrawing *)this)->toView, (CoasterSeenPoint *)viewB);
            this->TransformCoasterPoint((CoasterTriangle *)((int)firstEdge + 64), ((CoasterTrackDrawing *)this)->toView, (CoasterSeenPoint *)thirdViewBuffer);
            this->TransformCoasterPoint((CoasterTriangle *)(secondEdge + 72), ((CoasterTrackDrawing *)this)->toView, (CoasterSeenPoint *)fourthViewHere);
            AddRawSpriteInstance(((CoasterTrackDrawing *)this)->trackFace, (DrawingList *)((CoasterTrackDrawing *)this)->cutTrack);
            MakeIdentityMatrix(((CoasterTrackDrawing *)this)->trackFace->matrix);
            oneVertices = ((CoasterTrackDrawing *)this)->trackFace->vertices;
            for (corner = 0; corner < 4; corner++) {
                *(int *)((char *)oneVertices + corner * 12 + 12) = *(int *)((char *)&viewXNow + corner * 12);
                *(int *)((char *)oneVertices + corner * 12 + 16) = *(int *)((char *)&thisViewY + corner * 12);
                *(int *)((char *)oneVertices + corner * 12 + 20) = *(int *)((char *)&view_z_at + corner * 12);
                *(int *)((char *)oneVertices + corner * 4 + 92) = *(int *)((char *)&firstColourUsed + corner * 4);
                *(int *)((char *)oneVertices + corner * 4 + 108) = 0x3f000000;
                *(int *)((char *)oneVertices + corner * 8 + 60) = *(int *)((char *)textureHere + corner * 8);
                *(int *)((char *)oneVertices + corner * 8 + 64) = *(int *)((char *)textureHere + corner * 8 + 4);
            }
            AddRawSpriteInstance(((CoasterTrackDrawing *)this)->trackFace, (DrawingList *)((CoasterTrackDrawing *)this)->cutTrack);
            MakeIdentityMatrix(((CoasterTrackDrawing *)this)->trackFace->matrix);
            oneVertices = ((CoasterTrackDrawing *)this)->trackFace->vertices;
            for (corner = 0; corner < 4; corner++) {
                target = corner;
                if (corner == 1) {
                    target = 2;
                } else if (corner == 2) {
                    target = 1;
                }
                *(int *)((char *)oneVertices + target * 12 + 12) = *(int *)((char *)&viewXNow + corner * 12);
                *(int *)((char *)oneVertices + target * 12 + 16) = *(int *)((char *)&thisViewY + corner * 12);
                *(int *)((char *)oneVertices + target * 12 + 20) = *(int *)((char *)&view_z_at + corner * 12);
                *(int *)((char *)oneVertices + target * 4 + 92) = *(int *)((char *)&firstColourUsed + corner * 4);
                *(int *)((char *)oneVertices + target * 4 + 108) = 0x3f000000;
                *(int *)((char *)oneVertices + target * 8 + 60) = trackBackTexture[corner].u;
                *(int *)((char *)oneVertices + target * 8 + 64) = trackBackTexture[corner].v;
            }
        }
    }
}

/* WHAT IT DOES: Draws one triangle of the scenery.
 * HOW: Uses the solid and the clear sprites like the models do.
 * Entry: the triangle.
 * Exit: nothing. */
/* @implements 0x005F03F2 ff7 Object::DrawSceneryTriangle */
void Object::DrawSceneryTriangle(CoasterTriangle *triangle)
{
    this->DrawCoasterTriangle(triangle, (DrawingList *)((CoasterSceneryDrawing *)this)->solidTriangles, ((CoasterSceneryDrawing *)this)->solidCutTriangles, (DrawingList *)((CoasterSceneryDrawing *)this)->clearTriangles, ((CoasterSceneryDrawing *)this)->clearCutTriangles, (QuadHandle *)((CoasterSceneryDrawing *)this)->solidFace, (QuadHandle *)((CoasterSceneryDrawing *)this)->clearFace);
}

/* One of the two sets of texture coordinates for the corners of a triangle. */
inline CoasterTriangleTexture *TriangleTexture(int backSide)
{
    return backSide ? (CoasterTriangleTexture *)triangleBackTexture : (CoasterTriangleTexture *)triangleFrontTexture;
}

/* WHAT IT DOES: Draws a triangle with a colour for each corner, darkened by its depth.
 * HOW: Gets the depth of the three corners and from it a light value for each. If none is in
 *      front of the camera, nothing is drawn. Bit 1 of the high byte of the first colour
 *      chooses the clear sprites. If no corner lies more than 100 behind the camera, the
 *      corners are projected here and written as finished vertices. If one does, a face with
 *      view coordinates is queued for cutting.
 * Entry: the triangle, and for the solid and the clear way a sprite for finished corners and
 *        one for faces to cut, then the two small records for such faces.
 * Exit: nothing. */
/* @implements 0x005F0447 ff7 Object::DrawCoasterTriangle */
void Object::DrawCoasterTriangle(CoasterTriangle *triangle, DrawingList *solidSprite, int solidCutSprite, DrawingList *clearSprite, int clearCutSprite, QuadHandle *solidFace, QuadHandle *clearFace)
{
    ScreenVertex *thirdVertex;
    ScreenVertex *vertexB;
    ScreenVertex *firstVertexKept;
    int myThirdX;
    int y2;
    int thisThirdZ;
    int thirdRhwHeld;
    int oneSecondX;
    int y1;
    int secondZ;
    int secondRhw;
    int first_x_here;
    int thisFirstY;
    int z0Kept;
    int ownFirstRhw;
    float curDepth;
    CoasterTriangleTexture *texturePlacesUsed;
    int chosenCutSprite;
    int thisAnyInFront;
    int cornerNow;
    QuadHandle *cutFace;
    DrawingList *curSprite;
    CoasterTriangle *firstPoint;
    int pointB;
    int thirdPoint;
    void *viewXRef;
    void *theFirstViewY;
    void *viewZ;
    int thirdViewSpace[3];
    int ownSecondView[3];
    int firstColour;
    int secondColour;
    int theThirdColour;
    int myVertices;
    int isCut;
    float firstLight;
    int lightB;
    int myThirdLight;
    int white;

    white = -1;
    isCut = 0;
    thisAnyInFront = 0;
    texturePlacesUsed = TriangleTexture(0);
    myVertices = 0;
    firstPoint = triangle;
    pointB = (int)triangle + 8;
    thirdPoint = (int)triangle + 16;
    for (cornerNow = 0; cornerNow < 3; cornerNow++) {
        curDepth = this->GetCoasterPointDepth((CoasterTriangle *)*(int *)((char *)&firstPoint + cornerNow * 4), ((CoasterTriangleDrawing *)this)->toView);
        if (curDepth < -100.0f) {
            isCut = 1;
        }
        if (curDepth > 0.0f) {
            thisAnyInFront = 1;
        }
        *(float *)((char *)&firstLight + cornerNow * 4) = this->GetCoasterLight(curDepth);
    }
    if (thisAnyInFront) {
        if (triangle->flags & 2) {
            curSprite = clearSprite;
            chosenCutSprite = clearCutSprite;
            cutFace = clearFace;
        } else {
            curSprite = solidSprite;
            chosenCutSprite = solidCutSprite;
            cutFace = solidFace;
        }
        if (!isCut) {
            ReserveSpritePrimitives(1, curSprite);
            this->ProjectCoasterPoint(triangle, ((CoasterTriangleDrawing *)this)->toScreen, (ClipPoint *)&first_x_here);
            this->ProjectCoasterPoint((CoasterTriangle *)((int)triangle + 8), ((CoasterTriangleDrawing *)this)->toScreen, (ClipPoint *)&oneSecondX);
            this->ProjectCoasterPoint((CoasterTriangle *)((int)triangle + 16), ((CoasterTriangleDrawing *)this)->toScreen, (ClipPoint *)&myThirdX);
            firstColour = this->LightCoasterColour((int *)((int)triangle + 24), firstLight);
            secondColour = this->LightCoasterColour((int *)((int)triangle + 28), *(float *)&lightB);
            theThirdColour = this->LightCoasterColour((int *)((int)triangle + 32), *(float *)&myThirdLight);
            firstVertexKept = curSprite->currentVertices;
            *(int *)&firstVertexKept->x = first_x_here;
            *(int *)&firstVertexKept->y = thisFirstY;
            firstVertexKept->z = z0Kept;
            firstVertexKept->rhw = ownFirstRhw;
            firstVertexKept->colour = firstColour;
            firstVertexKept->specular = white;
            firstVertexKept->u = 0;
            firstVertexKept->v = 0;
            vertexB = curSprite->currentVertices + 2;
            *(int *)&vertexB->x = oneSecondX;
            *(int *)&vertexB->y = y1;
            vertexB->z = secondZ;
            vertexB->rhw = secondRhw;
            vertexB->colour = secondColour;
            vertexB->specular = white;
            vertexB->u = 0;
            vertexB->v = 0;
            thirdVertex = curSprite->currentVertices + 1;
            *(int *)&thirdVertex->x = myThirdX;
            *(int *)&thirdVertex->y = y2;
            thirdVertex->z = thisThirdZ;
            thirdVertex->rhw = thirdRhwHeld;
            thirdVertex->colour = theThirdColour;
            thirdVertex->specular = white;
            thirdVertex->u = 0;
            thirdVertex->v = 0;
        } else {
            this->TransformCoasterPoint(triangle, ((CoasterTriangleDrawing *)this)->toView, (CoasterSeenPoint *)&viewXRef);
            this->TransformCoasterPoint((CoasterTriangle *)((int)triangle + 8), ((CoasterTriangleDrawing *)this)->toView, (CoasterSeenPoint *)ownSecondView);
            this->TransformCoasterPoint((CoasterTriangle *)((int)triangle + 16), ((CoasterTriangleDrawing *)this)->toView, (CoasterSeenPoint *)thirdViewSpace);
            firstColour = this->LightCoasterColour((int *)((int)triangle + 24), firstLight);
            theThirdColour = this->LightCoasterColour((int *)((int)triangle + 28), *(float *)&lightB);
            secondColour = this->LightCoasterColour((int *)((int)triangle + 32), *(float *)&myThirdLight);
            AddRawSpriteInstance(cutFace, (DrawingList *)chosenCutSprite);
            MakeIdentityMatrix(cutFace->matrix);
            myVertices = cutFace->vertices;
            for (cornerNow = 0; cornerNow < 3; cornerNow++) {
                *(int *)((char *)myVertices + cornerNow * 12 + 12) = *(int *)((char *)&viewXRef + cornerNow * 12);
                *(int *)((char *)myVertices + cornerNow * 12 + 16) = *(int *)((char *)&theFirstViewY + cornerNow * 12);
                *(int *)((char *)myVertices + cornerNow * 12 + 20) = *(int *)((char *)&viewZ + cornerNow * 12);
                *(int *)((char *)myVertices + cornerNow * 4 + 92) = *(int *)((char *)&firstColour + cornerNow * 4);
                *(int *)((char *)myVertices + cornerNow * 4 + 108) = 0x3f000000;
                *(int *)((char *)myVertices + cornerNow * 8 + 60) = (int)texturePlacesUsed[cornerNow].u;
                *(int *)((char *)myVertices + cornerNow * 8 + 64) = texturePlacesUsed[cornerNow].v;
            }
        }
    }
}

/* WHAT IT DOES: Draws the sight.
 * HOW: A square of 32 points, times the scale of the screen, around the place the sight aims
 *      at, close to the camera.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F0934 ff7 Object::DrawCoasterSight */
void Object::DrawCoasterSight(void)
{
    ScreenVertex *lowerRight;
    ScreenVertex *curUpperRight;
    ScreenVertex *cornerB;
    ScreenVertex *upperLeft;
    int white;

    white = -1;
    if (ReserveSpritePrimitives(1, ((CoasterSightDrawing *)this)->sight)) {
        upperLeft = ((CoasterSightDrawing *)this)->sight->currentVertices;
        upperLeft->x = (float)(sightX * coasterScaleX - sightSize / 2) + (float)coasterViewLeft;
        upperLeft->y = (float)(sightY * coasterScaleY - sightSize / 2) + (float)coasterViewTop;
        upperLeft->z = 0x3f7ca1ad;
        upperLeft->rhw = 0x3f800000;
        upperLeft->colour = white;
        upperLeft->specular = -0x1000000;
        upperLeft->u = 0;
        upperLeft->v = 0;
        cornerB = ((CoasterSightDrawing *)this)->sight->currentVertices + 1;
        cornerB->x = (float)(sightX * coasterScaleX - sightSize / 2) + (float)coasterViewLeft;
        cornerB->y = (float)(sightY * coasterScaleY + sightSize / 2) + (float)coasterViewTop;
        cornerB->z = 0x3f7ca1ad;
        cornerB->rhw = 0x3f800000;
        cornerB->colour = white;
        cornerB->specular = -0x1000000;
        cornerB->u = 0;
        cornerB->v = 0x3f800000;
        curUpperRight = ((CoasterSightDrawing *)this)->sight->currentVertices + 2;
        curUpperRight->x = (float)(sightX * coasterScaleX + sightSize / 2) + (float)coasterViewLeft;
        curUpperRight->y = (float)(sightY * coasterScaleY - sightSize / 2) + (float)coasterViewTop;
        curUpperRight->z = 0x3f7ca1ad;
        curUpperRight->rhw = 0x3f800000;
        curUpperRight->colour = white;
        curUpperRight->specular = -0x1000000;
        curUpperRight->u = 0x3f800000;
        curUpperRight->v = 0;
        lowerRight = ((CoasterSightDrawing *)this)->sight->currentVertices + 3;
        lowerRight->x = (float)(sightX * coasterScaleX + sightSize / 2) + (float)coasterViewLeft;
        lowerRight->y = (float)(sightY * coasterScaleY + sightSize / 2) + (float)coasterViewTop;
        lowerRight->z = 0x3f7ca1ad;
        lowerRight->rhw = 0x3f800000;
        lowerRight->colour = white;
        lowerRight->specular = -0x1000000;
        lowerRight->u = 0x3f800000;
        lowerRight->v = 0x3f800000;
    }
}

/* WHAT IT DOES: Draws the two beams from the player's car to the sight.
 * HOW: Takes the next of the three pictures of the beam. Each beam is a wedge: as wide at the
 *      car as the power of the beam allows, and a point at the sight. Each is drawn twice with
 *      its corners in the other order, so that it is seen whichever way it lies.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F0BF1 ff7 Object::DrawCoasterBeams */
void Object::DrawCoasterBeams(void)
{
    ScreenVertex *secondBackTipB;
    ScreenVertex *corner15Cur;
    ScreenVertex *oneSecondBackTipA;
    ScreenVertex *secondBackStartANow;
    ScreenVertex *secondTipB;
    ScreenVertex *secondStartB;
    ScreenVertex *secondTipA;
    ScreenVertex *corner9;
    ScreenVertex *firstBackTipB;
    ScreenVertex *corner7;
    ScreenVertex *firstBackTipA;
    ScreenVertex *corner5;
    ScreenVertex *theFirstTipB;
    ScreenVertex *corner3;
    ScreenVertex *firstTipA;
    ScreenVertex *corner1;
    int halfWidthWord;
    int white;

    white = -1;
    ((int *)this)[44] = ((int *)this)[beamPicture + 45];
    halfWidthWord = beamPower >> 3;
    ForgetSpriteBlocks((DrawingList *)((int *)this)[44]);
    if (ReserveSpritePrimitives(4, (DrawingList *)((int *)this)[44])) {
        corner1 = (ScreenVertex *)*(int *)((char *)((int *)this)[44] + 112);
        corner1->x = (float)firstBeamX + (float)halfWidthWord;
        corner1->y = (float)firstBeamY;
        corner1->z = 0x3f7ca1ad;
        corner1->rhw = 0x3f800000;
        corner1->colour = white;
        corner1->specular = -0x1000000;
        corner1->u = 0;
        corner1->v = 0;
        firstTipA = (ScreenVertex *)(*(int *)((char *)((int *)this)[44] + 112) + 32);
        firstTipA->x = (float)(sightX * coasterScaleX) + (float)coasterViewLeft;
        firstTipA->y = (float)(sightY * coasterScaleY) + (float)coasterViewTop;
        firstTipA->z = 0x3f7ca1ad;
        firstTipA->rhw = 0x3f800000;
        firstTipA->colour = white;
        firstTipA->specular = -0x1000000;
        firstTipA->u = 0;
        firstTipA->v = 0x3f800000;
        corner3 = (ScreenVertex *)(*(int *)((char *)((int *)this)[44] + 112) + 64);
        corner3->x = (float)firstBeamX - (float)halfWidthWord;
        corner3->y = (float)firstBeamY;
        corner3->z = 0x3f7ca1ad;
        corner3->rhw = 0x3f800000;
        corner3->colour = white;
        corner3->specular = -0x1000000;
        corner3->u = 0x3f800000;
        corner3->v = 0;
        theFirstTipB = (ScreenVertex *)(*(int *)((char *)((int *)this)[44] + 112) + 96);
        theFirstTipB->x = (float)(sightX * coasterScaleX) + (float)coasterViewLeft;
        theFirstTipB->y = (float)(sightY * coasterScaleY) + (float)coasterViewTop;
        theFirstTipB->z = 0x3f7ca1ad;
        theFirstTipB->rhw = 0x3f800000;
        theFirstTipB->colour = white;
        theFirstTipB->specular = -0x1000000;
        theFirstTipB->u = 0x3f800000;
        theFirstTipB->v = 0x3f800000;
        *(int *)((char *)((int *)this)[44] + 112) += *(int *)((char *)((int *)this)[44] + 64);
        corner5 = (ScreenVertex *)*(int *)((char *)((int *)this)[44] + 112);
        corner5->x = (float)firstBeamX + (float)halfWidthWord;
        corner5->y = (float)firstBeamY;
        corner5->z = 0x3f7ca1ad;
        corner5->rhw = 0x3f800000;
        corner5->colour = white;
        corner5->specular = -0x1000000;
        corner5->u = 0;
        corner5->v = 0;
        firstBackTipA = (ScreenVertex *)(*(int *)((char *)((int *)this)[44] + 112) + 64);
        firstBackTipA->x = (float)(sightX * coasterScaleX) + (float)coasterViewLeft;
        firstBackTipA->y = (float)(sightY * coasterScaleY) + (float)coasterViewTop;
        firstBackTipA->z = 0x3f7ca1ad;
        firstBackTipA->rhw = 0x3f800000;
        firstBackTipA->colour = white;
        firstBackTipA->specular = -0x1000000;
        firstBackTipA->u = 0;
        firstBackTipA->v = 0x3f800000;
        corner7 = (ScreenVertex *)(*(int *)((char *)((int *)this)[44] + 112) + 32);
        corner7->x = (float)firstBeamX - (float)halfWidthWord;
        corner7->y = (float)firstBeamY;
        corner7->z = 0x3f7ca1ad;
        corner7->rhw = 0x3f800000;
        corner7->colour = white;
        corner7->specular = -0x1000000;
        corner7->u = 0x3f800000;
        corner7->v = 0;
        firstBackTipB = (ScreenVertex *)(*(int *)((char *)((int *)this)[44] + 112) + 96);
        firstBackTipB->x = (float)(sightX * coasterScaleX) + (float)coasterViewLeft;
        firstBackTipB->y = (float)(sightY * coasterScaleY) + (float)coasterViewTop;
        firstBackTipB->z = 0x3f7ca1ad;
        firstBackTipB->rhw = 0x3f800000;
        firstBackTipB->colour = white;
        firstBackTipB->specular = -0x1000000;
        firstBackTipB->u = 0x3f800000;
        firstBackTipB->v = 0x3f800000;
        *(int *)((char *)((int *)this)[44] + 112) += *(int *)((char *)((int *)this)[44] + 64);
        corner9 = (ScreenVertex *)*(int *)((char *)((int *)this)[44] + 112);
        corner9->x = (float)secondBeamX + (float)halfWidthWord;
        corner9->y = (float)secondBeamY;
        corner9->z = 0x3f7ca1ad;
        corner9->rhw = 0x3f800000;
        corner9->colour = white;
        corner9->specular = -0x1000000;
        corner9->u = 0;
        corner9->v = 0;
        secondTipA = (ScreenVertex *)(*(int *)((char *)((int *)this)[44] + 112) + 32);
        secondTipA->x = (float)(sightX * coasterScaleX) + (float)coasterViewLeft;
        secondTipA->y = (float)(sightY * coasterScaleY) + (float)coasterViewTop;
        secondTipA->z = 0x3f7ca1ad;
        secondTipA->rhw = 0x3f800000;
        secondTipA->colour = white;
        secondTipA->specular = -0x1000000;
        secondTipA->u = 0;
        secondTipA->v = 0x3f800000;
        secondStartB = (ScreenVertex *)(*(int *)((char *)((int *)this)[44] + 112) + 64);
        secondStartB->x = (float)secondBeamX - (float)halfWidthWord;
        secondStartB->y = (float)secondBeamY;
        secondStartB->z = 0x3f7ca1ad;
        secondStartB->rhw = 0x3f800000;
        secondStartB->colour = white;
        secondStartB->specular = -0x1000000;
        secondStartB->u = 0x3f800000;
        secondStartB->v = 0;
        secondTipB = (ScreenVertex *)(*(int *)((char *)((int *)this)[44] + 112) + 96);
        secondTipB->x = (float)(sightX * coasterScaleX) + (float)coasterViewLeft;
        secondTipB->y = (float)(sightY * coasterScaleY) + (float)coasterViewTop;
        secondTipB->z = 0x3f7ca1ad;
        secondTipB->rhw = 0x3f800000;
        secondTipB->colour = white;
        secondTipB->specular = -0x1000000;
        secondTipB->u = 0x3f800000;
        secondTipB->v = 0x3f800000;
        *(int *)((char *)((int *)this)[44] + 112) += *(int *)((char *)((int *)this)[44] + 64);
        secondBackStartANow = (ScreenVertex *)*(int *)((char *)((int *)this)[44] + 112);
        secondBackStartANow->x = (float)secondBeamX + (float)halfWidthWord;
        secondBackStartANow->y = (float)secondBeamY;
        secondBackStartANow->z = 0x3f7ca1ad;
        secondBackStartANow->rhw = 0x3f800000;
        secondBackStartANow->colour = white;
        secondBackStartANow->specular = -0x1000000;
        secondBackStartANow->u = 0;
        secondBackStartANow->v = 0;
        oneSecondBackTipA = (ScreenVertex *)(*(int *)((char *)((int *)this)[44] + 112) + 64);
        oneSecondBackTipA->x = (float)(sightX * coasterScaleX) + (float)coasterViewLeft;
        oneSecondBackTipA->y = (float)(sightY * coasterScaleY) + (float)coasterViewTop;
        oneSecondBackTipA->z = 0x3f7ca1ad;
        oneSecondBackTipA->rhw = 0x3f800000;
        oneSecondBackTipA->colour = white;
        oneSecondBackTipA->specular = -0x1000000;
        oneSecondBackTipA->u = 0;
        oneSecondBackTipA->v = 0x3f800000;
        corner15Cur = (ScreenVertex *)(*(int *)((char *)((int *)this)[44] + 112) + 32);
        corner15Cur->x = (float)secondBeamX - (float)halfWidthWord;
        corner15Cur->y = (float)secondBeamY;
        corner15Cur->z = 0x3f7ca1ad;
        corner15Cur->rhw = 0x3f800000;
        corner15Cur->colour = white;
        corner15Cur->specular = -0x1000000;
        corner15Cur->u = 0x3f800000;
        corner15Cur->v = 0;
        secondBackTipB = (ScreenVertex *)(*(int *)((char *)((int *)this)[44] + 112) + 96);
        secondBackTipB->x = (float)(sightX * coasterScaleX) + (float)coasterViewLeft;
        secondBackTipB->y = (float)(sightY * coasterScaleY) + (float)coasterViewTop;
        secondBackTipB->z = 0x3f7ca1ad;
        secondBackTipB->rhw = 0x3f800000;
        secondBackTipB->colour = white;
        secondBackTipB->specular = -0x1000000;
        secondBackTipB->u = 0x3f800000;
        secondBackTipB->v = 0x3f800000;
    }
}

/* WHAT IT DOES: Draws the bar that shows the power of the beam.
 * HOW: Its lower end is dark red; its upper end goes from dark red to green as the power grows,
 *      and so does its height.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F1537 ff7 Object::DrawCoasterPowerBar */
void Object::DrawCoasterPowerBar(void)
{
    ScreenVertex *lowerRight;
    ScreenVertex *curUpperRight;
    ScreenVertex *cornerB;
    ScreenVertex *upperLeft;
    int barTopUsed;
    int greenPart;

    greenPart = beamPower * 128 >> 7;
    barTopUsed = coasterScaleY * 220 - beamPower * coasterScaleY + coasterViewTop;
    if (ReserveSpritePrimitives(1, ((CoasterBarDrawing *)this)->powerBar)) {
        upperLeft = ((CoasterBarDrawing *)this)->powerBar->currentVertices;
        upperLeft->x = (float)(coasterScaleX * 20) + (float)coasterViewLeft;
        upperLeft->y = (float)barTopUsed;
        upperLeft->z = 0;
        upperLeft->rhw = 0x3f800000;
        upperLeft->colour = 128 - greenPart << 16 | ~0xffffff | greenPart * 256;
        upperLeft->specular = -0x1000000;
        upperLeft->u = 0;
        upperLeft->v = 0;
        cornerB = ((CoasterBarDrawing *)this)->powerBar->currentVertices + 1;
        cornerB->x = (float)(coasterScaleX * 20) + (float)coasterViewLeft;
        cornerB->y = (float)(coasterScaleY * 220) + (float)coasterViewTop;
        cornerB->z = 0;
        cornerB->rhw = 0x3f800000;
        cornerB->colour = -0x800000;
        cornerB->specular = -0x1000000;
        cornerB->u = 0;
        cornerB->v = 0;
        curUpperRight = ((CoasterBarDrawing *)this)->powerBar->currentVertices + 2;
        curUpperRight->x = (float)(coasterScaleX * 28) + (float)coasterViewLeft;
        curUpperRight->y = (float)barTopUsed;
        curUpperRight->z = 0;
        curUpperRight->rhw = 0x3f800000;
        curUpperRight->colour = 128 - greenPart << 16 | ~0xffffff | greenPart * 256;
        curUpperRight->specular = -0x1000000;
        curUpperRight->u = 0;
        curUpperRight->v = 0;
        lowerRight = ((CoasterBarDrawing *)this)->powerBar->currentVertices + 3;
        lowerRight->x = (float)(coasterScaleX * 28) + (float)coasterViewLeft;
        lowerRight->y = (float)(coasterScaleY * 220) + (float)coasterViewTop;
        lowerRight->z = 0;
        lowerRight->rhw = 0x3f800000;
        lowerRight->colour = -0x800000;
        lowerRight->specular = -0x1000000;
        lowerRight->u = 0;
        lowerRight->v = 0;
    }
}

/* WHAT IT DOES: Draws the frame around the bar of the beam's power.
 * HOW: One picture at a fixed place on the left.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F17A8 ff7 Object::DrawCoasterPowerFrame */
void Object::DrawCoasterPowerFrame(void)
{
    ScreenVertex *lowerRight;
    ScreenVertex *curUpperRight;
    ScreenVertex *cornerB;
    ScreenVertex *upperLeft;
    int white;

    white = -1;
    if (ReserveSpritePrimitives(1, ((CoasterFrameDrawing *)this)->powerFrame)) {
        upperLeft = ((CoasterFrameDrawing *)this)->powerFrame->currentVertices;
        upperLeft->x = (float)(coasterScaleX * 18) + (float)coasterViewLeft;
        upperLeft->y = (float)(coasterScaleY * 86) + (float)coasterViewTop;
        upperLeft->z = 0;
        upperLeft->rhw = 0x3f800000;
        upperLeft->colour = white;
        upperLeft->specular = -0x1000000;
        upperLeft->u = 0;
        upperLeft->v = 0;
        cornerB = ((CoasterFrameDrawing *)this)->powerFrame->currentVertices + 1;
        cornerB->x = (float)(coasterScaleX * 18) + (float)coasterViewLeft;
        cornerB->y = (float)(coasterScaleY * 226) + (float)coasterViewTop;
        cornerB->z = 0;
        cornerB->rhw = 0x3f800000;
        cornerB->colour = white;
        cornerB->specular = -0x1000000;
        cornerB->u = 0;
        cornerB->v = 0x3f800000;
        curUpperRight = ((CoasterFrameDrawing *)this)->powerFrame->currentVertices + 2;
        curUpperRight->x = (float)(coasterScaleX * 30) + (float)coasterViewLeft;
        curUpperRight->y = (float)(coasterScaleY * 86) + (float)coasterViewTop;
        curUpperRight->z = 0;
        curUpperRight->rhw = 0x3f800000;
        curUpperRight->colour = white;
        curUpperRight->specular = -0x1000000;
        curUpperRight->u = 0x3f800000;
        curUpperRight->v = 0;
        lowerRight = ((CoasterFrameDrawing *)this)->powerFrame->currentVertices + 3;
        lowerRight->x = (float)(coasterScaleX * 30) + (float)coasterViewLeft;
        lowerRight->y = (float)(coasterScaleY * 226) + (float)coasterViewTop;
        lowerRight->z = 0;
        lowerRight->rhw = 0x3f800000;
        lowerRight->colour = white;
        lowerRight->specular = -0x1000000;
        lowerRight->u = 0x3f800000;
        lowerRight->v = 0x3f800000;
    }
}

/* WHAT IT DOES: Draws the board behind the points.
 * HOW: It is made wider from 9999 points on. The right edge is worked out with the scale of the
 *      height, and the left edge of the viewport is added a second time then, which only shows
 *      where that is not 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F19E1 ff7 Object::DrawCoasterPointsBoard */
void Object::DrawCoasterPointsBoard(void)
{
    ScreenVertex *lowerRight;
    ScreenVertex *curUpperRight;
    ScreenVertex *cornerB;
    ScreenVertex *upperLeft;
    int ownBoardRight;
    int white;
    int boardLeft;

    boardLeft = coasterScaleX * 200 + coasterViewLeft;
    ownBoardRight = coasterScaleY * 311 + coasterViewLeft;
    if (coasterPoints >= 0x270f) {
        ownBoardRight += coasterScaleX * 15 + coasterViewLeft;
    }
    white = -1;
    if (ReserveSpritePrimitives(1, ((CoasterBoardDrawing *)this)->pointsBoard)) {
        upperLeft = ((CoasterBoardDrawing *)this)->pointsBoard->currentVertices;
        upperLeft->x = (float)boardLeft;
        upperLeft->y = (float)(coasterScaleY * 192) + (float)coasterViewTop;
        upperLeft->z = 0;
        upperLeft->rhw = 0x3f800000;
        upperLeft->colour = white;
        upperLeft->specular = -0x1000000;
        upperLeft->u = 0;
        upperLeft->v = 0;
        cornerB = ((CoasterBoardDrawing *)this)->pointsBoard->currentVertices + 1;
        cornerB->x = (float)boardLeft;
        cornerB->y = (float)(coasterScaleY * 223) + (float)coasterViewTop;
        cornerB->z = 0;
        cornerB->rhw = 0x3f800000;
        cornerB->colour = white;
        cornerB->specular = -0x1000000;
        cornerB->u = 0;
        cornerB->v = 0x3f800000;
        curUpperRight = ((CoasterBoardDrawing *)this)->pointsBoard->currentVertices + 2;
        curUpperRight->x = (float)ownBoardRight;
        curUpperRight->y = (float)(coasterScaleY * 192) + (float)coasterViewTop;
        curUpperRight->z = 0;
        curUpperRight->rhw = 0x3f800000;
        curUpperRight->colour = white;
        curUpperRight->specular = -0x1000000;
        curUpperRight->u = 0x3f800000;
        curUpperRight->v = 0;
        lowerRight = ((CoasterBoardDrawing *)this)->pointsBoard->currentVertices + 3;
        lowerRight->x = (float)ownBoardRight;
        lowerRight->y = (float)(coasterScaleY * 223) + (float)coasterViewTop;
        lowerRight->z = 0;
        lowerRight->rhw = 0x3f800000;
        lowerRight->colour = white;
        lowerRight->specular = -0x1000000;
        lowerRight->u = 0x3f800000;
        lowerRight->v = 0x3f800000;
    }
}

/* WHAT IT DOES: Draws the pause sign.
 * HOW: One picture over the board for the points.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F1C25 ff7 Object::DrawCoasterPauseSign */
void Object::DrawCoasterPauseSign(void)
{
    ScreenVertex *lowerRight;
    ScreenVertex *curUpperRight;
    ScreenVertex *cornerB;
    ScreenVertex *upperLeft;
    int white;

    white = -1;
    if (ReserveSpritePrimitives(1, ((CoasterPauseDrawing *)this)->pauseSign)) {
        upperLeft = ((CoasterPauseDrawing *)this)->pauseSign->currentVertices;
        upperLeft->x = (float)(coasterScaleX * 200) + (float)coasterViewLeft;
        upperLeft->y = (float)(coasterScaleY * 192) + (float)coasterViewTop;
        upperLeft->z = 0;
        upperLeft->rhw = 0x3f800000;
        upperLeft->colour = white;
        upperLeft->specular = -0x1000000;
        upperLeft->u = 0;
        upperLeft->v = 0;
        cornerB = ((CoasterPauseDrawing *)this)->pauseSign->currentVertices + 1;
        cornerB->x = (float)(coasterScaleX * 200) + (float)coasterViewLeft;
        cornerB->y = (float)(coasterScaleY * 224) + (float)coasterViewTop;
        cornerB->z = 0;
        cornerB->rhw = 0x3f800000;
        cornerB->colour = white;
        cornerB->specular = -0x1000000;
        cornerB->u = 0;
        cornerB->v = 0x3f800000;
        curUpperRight = ((CoasterPauseDrawing *)this)->pauseSign->currentVertices + 2;
        curUpperRight->x = (float)(coasterScaleX * 311) + (float)coasterViewLeft;
        curUpperRight->y = (float)(coasterScaleY * 192) + (float)coasterViewTop;
        curUpperRight->z = 0;
        curUpperRight->rhw = 0x3f800000;
        curUpperRight->colour = white;
        curUpperRight->specular = -0x1000000;
        curUpperRight->u = 0x3f800000;
        curUpperRight->v = 0;
        lowerRight = ((CoasterPauseDrawing *)this)->pauseSign->currentVertices + 3;
        lowerRight->x = (float)(coasterScaleX * 311) + (float)coasterViewLeft;
        lowerRight->y = (float)(coasterScaleY * 224) + (float)coasterViewTop;
        lowerRight->z = 0;
        lowerRight->rhw = 0x3f800000;
        lowerRight->colour = white;
        lowerRight->specular = -0x1000000;
        lowerRight->u = 0x3f800000;
        lowerRight->v = 0x3f800000;
    }
}

/* WHAT IT DOES: Draws the points of the player.
 * HOW: The first part of the picture of the digits stands before the number, then the number is
 *      drawn.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F1E70 ff7 Object::DrawCoasterPoints */
void Object::DrawCoasterPoints(void)
{
    ScreenVertex *lowerRight;
    ScreenVertex *curUpperRight;
    ScreenVertex *cornerB;
    ScreenVertex *upperLeft;
    int wordRight;
    int whiteValue;
    int wordBottom;
    int wordLeftNow;
    int wordTop;

    whiteValue = -1;
    wordLeftNow = coasterScaleX * 204 + coasterViewLeft;
    wordRight = coasterScaleX * 243 + coasterViewLeft;
    wordTop = coasterScaleY * 200 + coasterViewTop;
    wordBottom = coasterScaleY * 232 + coasterViewTop;
    ReserveSpritePrimitives(1, ((CoasterPointsDrawing *)this)->digits);
    upperLeft = ((CoasterPointsDrawing *)this)->digits->currentVertices;
    upperLeft->x = (float)wordLeftNow;
    upperLeft->y = (float)wordTop;
    upperLeft->z = 0;
    upperLeft->rhw = 0x3f800000;
    upperLeft->colour = whiteValue;
    upperLeft->specular = -0x1000000;
    upperLeft->u = 0;
    upperLeft->v = 0;
    cornerB = ((CoasterPointsDrawing *)this)->digits->currentVertices + 1;
    cornerB->x = (float)wordLeftNow;
    cornerB->y = (float)wordBottom;
    cornerB->z = 0;
    cornerB->rhw = 0x3f800000;
    cornerB->colour = whiteValue;
    cornerB->specular = -0x1000000;
    cornerB->u = 0;
    cornerB->v = 0x3f800000;
    curUpperRight = ((CoasterPointsDrawing *)this)->digits->currentVertices + 2;
    curUpperRight->x = (float)wordRight;
    curUpperRight->y = (float)wordTop;
    curUpperRight->z = 0;
    curUpperRight->rhw = 0x3f800000;
    curUpperRight->colour = whiteValue;
    curUpperRight->specular = -0x1000000;
    curUpperRight->u = 0x3e3cbcbd;
    curUpperRight->v = 0;
    lowerRight = ((CoasterPointsDrawing *)this)->digits->currentVertices + 3;
    lowerRight->x = (float)wordRight;
    lowerRight->y = (float)wordBottom;
    lowerRight->z = 0;
    lowerRight->rhw = 0x3f800000;
    lowerRight->colour = whiteValue;
    lowerRight->specular = -0x1000000;
    lowerRight->u = 0x3e3cbcbd;
    lowerRight->v = 0x3f800000;
    this->DrawCoasterNumber(coasterPoints, coasterScaleX * 236, coasterScaleY * 200, 0);
}

/* WHAT IT DOES: Draws a number with the digits of the coaster.
 * HOW: Four places, or five from 10000 on, found by taking the value of the place off again and
 *      again; the rest is kept one too high so that the test for greater is right. Each digit
 *      is 13 points further on and 16 points wide in the picture, which starts with 48 points
 *      of something else.
 * Entry: the number, its place on the screen, and 1 to show zeros in front.
 * Exit: nothing. */
/* @implements 0x005F2089 ff7 Object::DrawCoasterNumber */
void Object::DrawCoasterNumber(int number, s16 left, s16 top, s16 showsZeros)
{
    ScreenVertex *lowerRightKept;
    ScreenVertex *theUpperRight;
    ScreenVertex *lowerLeft;
    ScreenVertex *theUpperLeft;
    float textureRight;
    float textureLeft;
    float topEdge;
    float leftEdge;
    int digitValue;
    int theIsLeading;
    int rest;
    int colourWord;
    int digitIndexKept;
    int ownPlaceValue;
    int placeCount;

    placeCount = 4;
    ownPlaceValue = 1000;
    colourWord = -1;
    theIsLeading = 1;
    rest = number + 1;
    if (number > 0x270f) {
        placeCount = 5;
        ownPlaceValue = 0x2710;
    }
    for (digitIndexKept = 0; digitIndexKept < placeCount; digitIndexKept++) {
        digitValue = 0;
        while (rest > ownPlaceValue) {
            digitValue++;
            rest -= ownPlaceValue;
        }
        if (digitValue) {
            theIsLeading = 0;
        }
        if (!number && ownPlaceValue == 1) {
            theIsLeading = 0;
        }
        if (showsZeros == 1 || (digitValue || !theIsLeading)) {
            leftEdge = (float)(left + digitIndexKept * (coasterScaleX * 13)) + (float)coasterViewLeft;
            topEdge = (float)top + (float)coasterViewTop;
            textureLeft = (float)(digitValue * 16 + 48) / 255.0f;
            textureRight = (float)(digitValue * 16 + 64) / 255.0f;
            ReserveSpritePrimitives(1, ((CoasterNumberDrawing *)this)->digits);
            theUpperLeft = ((CoasterNumberDrawing *)this)->digits->currentVertices;
            *(int *)&theUpperLeft->x = *(int *)&leftEdge;
            *(int *)&theUpperLeft->y = *(int *)&topEdge;
            theUpperLeft->z = 0;
            theUpperLeft->rhw = 0x3f800000;
            theUpperLeft->colour = colourWord;
            theUpperLeft->specular = -0x1000000;
            theUpperLeft->u = *(int *)&textureLeft;
            theUpperLeft->v = 0;
            lowerLeft = ((CoasterNumberDrawing *)this)->digits->currentVertices + 1;
            *(int *)&lowerLeft->x = *(int *)&leftEdge;
            lowerLeft->y = (float)(coasterScaleY * 29) + topEdge;
            lowerLeft->z = 0;
            lowerLeft->rhw = 0x3f800000;
            lowerLeft->colour = colourWord;
            lowerLeft->specular = -0x1000000;
            lowerLeft->u = *(int *)&textureLeft;
            lowerLeft->v = 0x3f800000;
            theUpperRight = ((CoasterNumberDrawing *)this)->digits->currentVertices + 2;
            theUpperRight->x = (float)(coasterScaleX * 15) + leftEdge;
            *(int *)&theUpperRight->y = *(int *)&topEdge;
            theUpperRight->z = 0;
            theUpperRight->rhw = 0x3f800000;
            theUpperRight->colour = colourWord;
            theUpperRight->specular = -0x1000000;
            theUpperRight->u = *(int *)&textureRight;
            theUpperRight->v = 0;
            lowerRightKept = ((CoasterNumberDrawing *)this)->digits->currentVertices + 3;
            lowerRightKept->x = (float)(coasterScaleX * 15) + leftEdge;
            lowerRightKept->y = (float)(coasterScaleY * 29) + topEdge;
            lowerRightKept->z = 0;
            lowerRightKept->rhw = 0x3f800000;
            lowerRightKept->colour = colourWord;
            lowerRightKept->specular = -0x1000000;
            lowerRightKept->u = *(int *)&textureRight;
            lowerRightKept->v = 0x3f800000;
        }
        ownPlaceValue /= 10;
    }
}

/* WHAT IT DOES: Lays black over the picture to fade the ride in and out.
 * HOW: Uses the darkness as the transparency of a black rectangle over the whole screen.
 * Entry: the darkness, 255 for black.
 * Exit: nothing. */
/* @implements 0x005F2387 ff7 Object::DrawCoasterFade */
void Object::DrawCoasterFade(u8 darkness)
{
    ScreenVertex *lowerRight;
    ScreenVertex *curUpperRight;
    ScreenVertex *cornerB;
    ScreenVertex *upperLeft;
    int colourHere[1];

    *(u8 *)colourHere = 0;
    *(u8 *)((char *)colourHere + 1) = 0;
    *(u8 *)((char *)colourHere + 2) = 0;
    *(u8 *)((char *)colourHere + 3) = darkness;
    ReserveSpritePrimitives(1, ((CoasterFadeDrawing *)this)->fade);
    upperLeft = ((CoasterFadeDrawing *)this)->fade->currentVertices;
    upperLeft->x = (float)coasterViewLeft + 0.0f;
    upperLeft->y = (float)coasterViewTop + 0.0f;
    upperLeft->z = 0;
    upperLeft->rhw = 0x3f800000;
    upperLeft->colour = colourHere[0];
    upperLeft->specular = -0x1000000;
    upperLeft->u = 0;
    upperLeft->v = 0;
    cornerB = ((CoasterFadeDrawing *)this)->fade->currentVertices + 1;
    cornerB->x = (float)coasterViewLeft + 0.0f;
    cornerB->y = (float)(coasterScaleY * 240) + (float)coasterViewTop;
    cornerB->z = 0;
    cornerB->rhw = 0x3f800000;
    cornerB->colour = colourHere[0];
    cornerB->specular = -0x1000000;
    cornerB->u = 0;
    cornerB->v = 0x3f800000;
    curUpperRight = ((CoasterFadeDrawing *)this)->fade->currentVertices + 2;
    curUpperRight->x = (float)(coasterScaleX * 320) + (float)coasterViewLeft;
    curUpperRight->y = (float)coasterViewTop + 0.0f;
    curUpperRight->z = 0;
    curUpperRight->rhw = 0x3f800000;
    curUpperRight->colour = colourHere[0];
    curUpperRight->specular = -0x1000000;
    curUpperRight->u = 0x3f800000;
    curUpperRight->v = 0;
    lowerRight = ((CoasterFadeDrawing *)this)->fade->currentVertices + 3;
    lowerRight->x = (float)(coasterScaleX * 320) + (float)coasterViewLeft;
    lowerRight->y = (float)(coasterScaleY * 240) + (float)coasterViewTop;
    lowerRight->z = 0;
    lowerRight->rhw = 0x3f800000;
    lowerRight->colour = colourHere[0];
    lowerRight->specular = -0x1000000;
    lowerRight->u = 0x3f800000;
    lowerRight->v = 0x3f800000;
}

/* WHAT IT DOES: Brings a point to the screen.
 * HOW: Puts it through the matrix and divides by its distance; a distance of 0 is taken as 0.1.
 * Entry: the point, the matrix to the screen, and the place for the result.
 * Exit: the place on the screen, the depth and one divided by the distance. */
/* @implements 0x005F25A9 ff7 Object::ProjectCoasterPoint */
void Object::ProjectCoasterPoint(CoasterTriangle *point, int matrix, ClipPoint *result)
{
    float pointX;
    float thisPointY;
    float pointZ;
    float inverse;

    pointX = (float)point->x;
    thisPointY = (float)point->y;
    pointZ = (float)point->z;
    TransformPointToClip(matrix, (int)&pointX, (int)result);
    if (result->w == 0.0f) {
        result->w = 0.1f;
    }
    inverse = 1.0f / result->w;
    result->x *= inverse;
    result->y *= inverse;
    result->z *= inverse;
    result->w = inverse;
}

/* WHAT IT DOES: Brings a point into view space.
 * HOW: Puts it through the matrix.
 * Entry: the point, the matrix, and the place for the result.
 * Exit: 1 when it lies in front of the camera, else 0. */
/* @implements 0x005F265B ff7 Object::TransformCoasterPoint */
int Object::TransformCoasterPoint(CoasterTriangle *point, Matrix4 *matrix, CoasterSeenPoint *result)
{
    float pointX;
    float y;
    float pointZ;

    pointX = (float)point->x;
    y = (float)point->y;
    pointZ = (float)point->z;
    TransformPoint((int)matrix, (int)&pointX, (int)result);
    if (result->depth > 0.0f) {
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Gives the depth of a point in view space.
 * HOW: Works out only the third part of the product with the matrix.
 * Entry: the point and the matrix.
 * Exit: the depth; below 0 is behind the camera. */
/* @implements 0x005F26C9 ff7 Object::GetCoasterPointDepth */
float Object::GetCoasterPointDepth(CoasterTriangle *point, Matrix4 *matrix)
{
    float theDepth;
    float pointX;
    float y;
    float pointZ;

    pointX = (float)point->x;
    y = (float)point->y;
    pointZ = (float)point->z;
    theDepth = matrix->m02 * pointX + matrix->m12 * y + matrix->m22 * pointZ + matrix->m32;
    return theDepth;
}

/* WHAT IT DOES: Sets the matrices for the next model that is drawn.
 * HOW: Joins the matrix of the model with the camera, and that with the projection of the
 *      graphics record.
 * Entry: the matrix of the model.
 * Exit: nothing; both matrices of the drawing object are set. */
/* @implements 0x005F272F ff7 Object::SetCoasterModelMatrix */
void Object::SetCoasterModelMatrix(PsxMatrix *matrix)
{
    Matrix4 *myCamera;
    GraphicsState *graphics;
    int floatMatrix[16];
    int projection;

    graphics = GetGraphicsState();
    myCamera = graphics->cameraMatrix;
    projection = (int)graphics + 0x890;
    PsxMatrixToFloat(matrix, (Matrix4 *)floatMatrix);
    MultiplyMatrix((int)floatMatrix, (int)myCamera, ((CoasterMatrixDrawing *)this)->toView);
    MultiplyMatrix(((CoasterMatrixDrawing *)this)->toView, projection, ((CoasterMatrixDrawing *)this)->toScreen);
}

/* WHAT IT DOES: Gives the light of a point by its depth.
 * HOW: Full light up to the depth where the darkness begins, none behind the depth where it is
 *      full, and an even fall between.
 * Entry: the depth.
 * Exit: the light from 0 to 1. */
/* @implements 0x005F27A8 ff7 Object::GetCoasterLight */
float Object::GetCoasterLight(float depth)
{
    if ((float)darknessStart > depth) {
        return 1.0f;
    }
    if ((float)darknessEnd < depth) {
        return 0.0f;
    }
    return 1.0f - (depth - (float)darknessStart) / (float)(darknessEnd - darknessStart);
}

/* WHAT IT DOES: Scales a colour by a light value and changes its byte order.
 * HOW: Multiplies the first three bytes by the light value, puts the first in bits 16 to 23,
 *      the second in bits 8 to 15 and the third in bits 0 to 7, and sets the high byte to 255.
 * Entry: the colour, and the light value.
 * Exit: the new colour. */
/* @implements 0x005F2807 ff7 Object::LightCoasterColour */
int Object::LightCoasterColour(int *colour, float light)
{
    u8 parts[4];

    *(int *)parts = *colour;
    parts[0] = (int)((float)parts[0] * light);
    parts[1] = (int)((float)parts[1] * light);
    parts[2] = (int)((float)parts[2] * light);
    return parts[0] << 16 | ~0xffffff | parts[1] * 256 | parts[2];
}

/* WHAT IT DOES: Draws all sprites of the coaster and empties them.
 * HOW: Draws the solid triangles first, then in the pass for shapes that shine through the
 *      clear ones and the beam. Back in the first pass come the track, the sight, the power bar
 *      with its frame, the board, the points and the pause sign, and last the fade. Bar and
 *      frame are named twice; the second time they are already empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005F2894 ff7 Object::DrawCoasterLists */
void Object::DrawCoasterLists(void)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    DrawSpriteBlocks(((CoasterListDrawing *)this)->solidTriangles, graphics);
    ForgetSpriteBlocks(((CoasterListDrawing *)this)->solidTriangles);
    DrawSprite((int)((CoasterListDrawing *)this)->solidCutTriangles, graphics);
    ForgetSpriteBlocks(((CoasterListDrawing *)this)->solidCutTriangles);
    StartDrawPass(1, graphics);
    DrawSpriteBlocks(((CoasterListDrawing *)this)->clearTriangles, graphics);
    ForgetSpriteBlocks(((CoasterListDrawing *)this)->clearTriangles);
    DrawSprite((int)((CoasterListDrawing *)this)->clearCutTriangles, graphics);
    ForgetSpriteBlocks(((CoasterListDrawing *)this)->clearCutTriangles);
    DrawSpriteBlocks(((CoasterListDrawing *)this)->currentBeam, graphics);
    ForgetSpriteBlocks(((CoasterListDrawing *)this)->currentBeam);
    StartDrawPass(0, graphics);
    DrawSpriteBlocks(((CoasterListDrawing *)this)->track, graphics);
    ForgetSpriteBlocks(((CoasterListDrawing *)this)->track);
    DrawSprite((int)((CoasterListDrawing *)this)->cutTrack, graphics);
    ForgetSpriteBlocks(((CoasterListDrawing *)this)->cutTrack);
    DrawSpriteBlocks(((CoasterListDrawing *)this)->sight, graphics);
    ForgetSpriteBlocks(((CoasterListDrawing *)this)->sight);
    DrawSpriteBlocks(((CoasterListDrawing *)this)->powerBar, graphics);
    ForgetSpriteBlocks(((CoasterListDrawing *)this)->powerBar);
    DrawSpriteBlocks(((CoasterListDrawing *)this)->powerFrame, graphics);
    ForgetSpriteBlocks(((CoasterListDrawing *)this)->powerFrame);
    DrawSpriteBlocks(((CoasterListDrawing *)this)->powerBar, graphics);
    ForgetSpriteBlocks(((CoasterListDrawing *)this)->powerBar);
    DrawSpriteBlocks(((CoasterListDrawing *)this)->powerFrame, graphics);
    ForgetSpriteBlocks(((CoasterListDrawing *)this)->powerFrame);
    DrawSpriteBlocks(((CoasterListDrawing *)this)->pointsBoard, graphics);
    ForgetSpriteBlocks(((CoasterListDrawing *)this)->pointsBoard);
    DrawSpriteBlocks(((CoasterListDrawing *)this)->digits, graphics);
    ForgetSpriteBlocks(((CoasterListDrawing *)this)->digits);
    DrawSpriteBlocks(((CoasterListDrawing *)this)->pauseSign, graphics);
    ForgetSpriteBlocks(((CoasterListDrawing *)this)->pauseSign);
    StartDrawPass(1, graphics);
    DrawSpriteBlocks(((CoasterListDrawing *)this)->fade, graphics);
    ForgetSpriteBlocks(((CoasterListDrawing *)this)->fade);
}
