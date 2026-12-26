#include "game.h"

/* WHAT IT DOES: Makes the five lists that the shapes of the course are drawn from.
 * HOW: Backdrop, solid triangles and solid shapes with four corners get blend kind 4 and the
 *      first pass; triangles and shapes that shine through get blend kind 1 and the second
 *      pass.
 * Entry: the graphics record and options for loading.
 * Exit: nothing. */
/* @implements 0x00766110 ff7 CreateCourseLists */
void CreateCourseLists(GraphicsState *graphics, GraphicsLoadOptions *options)
{
    InitBlendLoadOptions(4, options);
    options->stateFlags |= 2;
    backdropSprite = (int)CreateSprite(1, 2, options, 0, (SoftwareRenderer *)graphics->spriteKit);
    backdropLoaded = 1;
    backdropUsed = 0;
    backdropLate = 0;
    solidTriangleSprite = (int)CreateSprite(1, 2, options, 0, (SoftwareRenderer *)graphics->spriteKit);
    solidTriangleLoaded = 1;
    solidTriangleUsed = 0;
    solidTriangleLate = 0;
    solidQuadSprite = (int)CreateSprite(1, 10, options, 0, (SoftwareRenderer *)graphics->spriteKit);
    solidQuadLoaded = 1;
    solidQuadUsed = 0;
    solidQuadLate = 0;
    InitBlendLoadOptions(1, options);
    options->stateFlags |= 2;
    blendedTriangleSprite = (int)CreateSprite(1, 2, options, 0, (SoftwareRenderer *)graphics->spriteKit);
    blendedTriangleLoaded = 1;
    blendedTriangleUsed = 0;
    blendedTriangleLate = 1;
    blendedQuadSprite = (int)CreateSprite(1, 10, options, 0, (SoftwareRenderer *)graphics->spriteKit);
    blendedQuadLoaded = 1;
    blendedQuadUsed = 0;
    blendedQuadLate = 1;
}

/* WHAT IT DOES: Frees the five lists of the shapes of the course.
 * HOW: Frees each and forgets it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00766289 ff7 FreeCourseLists */
void FreeCourseLists(void)
{
    FreeSprite((DrawingList *)backdropSprite);
    backdropSprite = 0;
    FreeSprite((DrawingList *)solidTriangleSprite);
    solidTriangleSprite = 0;
    FreeSprite((DrawingList *)solidQuadSprite);
    solidQuadSprite = 0;
    FreeSprite((DrawingList *)blendedTriangleSprite);
    blendedTriangleSprite = 0;
    FreeSprite((DrawingList *)blendedQuadSprite);
    blendedQuadSprite = 0;
}

/* WHAT IT DOES: Empties the five lists of the shapes of the course for the next frame.
 * HOW: Only those that were used are emptied.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00766309 ff7 ClearCourseLists */
void ClearCourseLists(void)
{
    if (backdropUsed) {
        ResetSprite((DrawingList *)backdropSprite);
        backdropUsed = 0;
    }
    if (solidTriangleUsed) {
        ResetSprite((DrawingList *)solidTriangleSprite);
        solidTriangleUsed = 0;
    }
    if (solidQuadUsed) {
        ResetSprite((DrawingList *)solidQuadSprite);
        solidQuadUsed = 0;
    }
    if (blendedTriangleUsed) {
        ResetSprite((DrawingList *)blendedTriangleSprite);
        blendedTriangleUsed = 0;
    }
    if (blendedQuadUsed) {
        ResetSprite((DrawingList *)blendedQuadSprite);
        blendedQuadUsed = 0;
    }
}

/* WHAT IT DOES: Puts the triangles of the backdrop into their list.
 * HOW: Takes all of them, whatever the camera sees.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007663B6 ff7 DrawBackdrop */
void DrawBackdrop(void)
{
    CourseTriangle *triangle;
    int triangleData;
    int number;

    drawingBackdrop = 1;
    for (number = 0; number < raceCourse->backdropCount; number++) {
        triangleData = raceCourse->backdrop + number * 36;
        triangle = (CourseTriangle *)(raceCourse->backdropShapes + number * 48);
        DrawReadyCourseTriangle((int)courseToScreen, (DrawingList *)backdropSprite, triangle);
    }
    backdropUsed = 1;
    drawingBackdrop = 0;
}

/* WHAT IT DOES: Draws the part of the course that the camera sees.
 * HOW: Takes the first and the last segment that are drawn. When the view goes over the end of
 *      the course, it draws two pieces.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00766441 ff7 DrawCourseInView */
void DrawCourseInView(void)
{
    int firstSegment;
    int lastSegment;
    int segmentCount;

    raceDrawCount = 0;
    segmentCount = raceCourse->segmentCount;
    firstSegment = (courseViewStart + segmentCount) % segmentCount;
    lastSegment = (courseViewEnd + segmentCount) % segmentCount;
    if (firstSegment > lastSegment) {
        DrawCourseSegments(0, lastSegment);
        DrawCourseSegments(firstSegment, segmentCount);
    } else {
        DrawCourseSegments(firstSegment, lastSegment);
    }
}

/* WHAT IT DOES: Draws the shapes and the scenery of a range of segments.
 * HOW: Begins at the place of the draw list that belongs to the first segment. An entry holds
 *      the number of a shape and its kind: 0 triangle, 1 four corners, 33 scenery picture. The
 *      top bit marks a new segment, -1 ends the list. The ground mark 0x80 of the segment is
 *      read for the shapes, but as it never counts as below 0, it hides nothing.
 * Entry: the first segment and the one behind the last.
 * Exit: nothing. */
/* @implements 0x007664B5 ff7 DrawCourseSegments */
void DrawCourseSegments(int firstSegment, int endSegment)
{
    int drawEntry[1];
    int drawnCount;
    int segmentNow;
    int *place;
    int segmentsLeft;
    s16 theFirstEntry;
    int hidden;

    segmentNow = firstSegment;
    segmentsLeft = endSegment - firstSegment;
    drawnCount = raceDrawCount;
    theFirstEntry = *(s16 *)((char *)raceCourse->drawStarts + firstSegment * 2);
    place = (int *)(raceCourse->drawList + theFirstEntry * 4);
    for (;;) {
        drawEntry[0] = *place;
        if (drawEntry[0] == -1) {
            break;
        }
        if (drawEntry[0] < 0) {
            segmentsLeft--;
            if (segmentsLeft < 0) {
                break;
            }
            segmentNow++;
            hidden = courseSegments[segmentNow].terrain & 0x80;
        }
        switch (*(u8 *)((char *)drawEntry + 2)) {
        case 0:
            drawnCount += DrawCourseTriangleByNumber((int)courseToScreen, *(s16 *)drawEntry, drawnCount, hidden);
            break;
        case 1:
            drawnCount += DrawCourseQuadByNumber((int)courseToScreen, *(s16 *)drawEntry, drawnCount, hidden);
            break;
        case 33:
            drawnCount += DrawCourseScenery((int)courseToScreen, drawEntry[0], drawnCount);
        }
        place++;
    }
    raceDrawCount = drawnCount;
}

/* WHAT IT DOES: Draws a picture that stands in the course.
 * HOW: Brings its foot to the screen and leaves it out when it is too far, behind the camera or
 *      off the screen. The width is divided by the distance; the other edge comes from a second
 *      point that lies four times the height below. Some pictures are turned over from top to
 *      bottom. A picture at distance 0 would use a width that was never set.
 * Entry: the matrix to the screen, the number of the scenery place and the count of drawings,
 *        which is not used.
 * Exit: 1 when it was drawn, else 0. */
/* @implements 0x007665E4 ff7 DrawCourseScenery */
int DrawCourseScenery(int matrix, s16 sceneryNumber, int drawCount)
{
    s16 scenery[4];
    s16 sizes[2];
    s16 thePictureHeight;
    int spare[2];
    s16 screenPlace[24];
    ScenerySprite *spriteHere;
    int depthKept;
    int flag;
    int screenWidth;
    int unused;
    s16 theRight;
    s16 corner[2];
    int ownFogFactor;

    *(Block22 *)scenery = *(Block22 *)((char *)raceCourse->scenery + sceneryNumber * 22);
    spriteHere = &scenerySprites[sceneryPictures[sceneryNumber]];
    depthKept = PsxRotTransPers((EffectScratchVector *)scenery, (EffectScratchVector *)screenPlace, &ownFogFactor, &flag);
    if (depthKept > 0xfa0 || depthKept < 0) {
        return 0;
    }
    corner[0] = screenPlace[0];
    corner[1] = screenPlace[1];
    if (corner[0] < -40 || corner[1] < -40) {
        return 0;
    }
    if (corner[0] > 350 || corner[1] > 270) {
        return 0;
    }
    if (depthKept) {
        screenWidth = sizes[1] * 270 / depthKept;
    }
    corner[0] -= screenWidth / 2;
    theRight = corner[0] + screenWidth;
    spriteHere->x0 = corner[0];
    spriteHere->y0 = corner[1];
    spriteHere->x1 = theRight;
    spriteHere->y1 = corner[1];
    spriteHere->x2 = corner[0];
    spriteHere->x3 = theRight;
    scenery[1] -= thePictureHeight * 4;
    PsxRotTransPers((EffectScratchVector *)scenery, (EffectScratchVector *)screenPlace, &ownFogFactor, &flag);
    spriteHere->y3 = screenPlace[1];
    spriteHere->y2 = screenPlace[1];
    spriteHere->depth = GetCoursePointDepth((EffectScratchVector *)scenery, matrix);
    if (IsSceneryTurned(sceneryNumber + 1)) {
        spriteHere->u2 = 0x3cf5c28f;
        spriteHere->v2 = 0x3cf5c28f;
        spriteHere->u3 = 0x3f70a3d7;
        spriteHere->v3 = 0x3cf5c28f;
        spriteHere->u0 = 0x3cf5c28f;
        spriteHere->v0 = 0x3f70a3d7;
        spriteHere->u1 = 0x3f70a3d7;
        spriteHere->v1 = 0x3f70a3d7;
    } else {
        spriteHere->u0 = 0x3cf5c28f;
        spriteHere->v0 = 0x3cf5c28f;
        spriteHere->u1 = 0x3f70a3d7;
        spriteHere->v1 = 0x3cf5c28f;
        spriteHere->u2 = 0x3cf5c28f;
        spriteHere->v2 = 0x3f70a3d7;
        spriteHere->u3 = 0x3f70a3d7;
        spriteHere->v3 = 0x3f70a3d7;
    }
    DrawSceneryPicture(spriteHere);
    return 1;
}

/* WHAT IT DOES: Tells whether the picture at a scenery place is turned over from top to bottom.
 * HOW: On the long course a list of 53 places says so, on the short one all places but 73 are.
 * Entry: the number of the place, counted from 1.
 * Exit: 2 when it is turned over, else 0. */
/* @implements 0x00766835 ff7 IsSceneryTurned */
int IsSceneryTurned(int sceneryNumber)
{
    int index;

    if (!raceOnShortCourse) {
        for (index = 0; index < 53; index++) {
            if (turnedSceneryPlaces[index] == sceneryNumber) {
                return 2;
            }
        }
    } else if (sceneryNumber != 73) {
        return 2;
    }
    return 0;
}

/* WHAT IT DOES: Draws a shape with four corners of the course.
 * HOW: PSX kind 56 goes to the list of solid shapes, all others to those that shine through.
 * Entry: the matrix to the screen, the number of the shape, the count of drawings, which is not
 *        used, and a value below 0 to leave the shape out.
 * Exit: 1 when it was drawn, else 0. */
/* @implements 0x00766887 ff7 DrawCourseQuadByNumber */
int DrawCourseQuadByNumber(int matrix, int quadNumber, int drawCount, int hidden)
{
    CourseQuad *built;
    CourseQuadKind *source;

    source = (CourseQuadKind *)(raceCourse->quads + quadNumber * 40);
    built = (CourseQuad *)(raceCourse->quadShapes + quadNumber * 64);
    if (hidden < 0) {
        return 0;
    }
    if (source->kind == 56) {
        DrawReadyCourseQuad(matrix, (DrawingList *)solidQuadSprite, built);
        solidQuadUsed = 1;
    } else {
        DrawReadyCourseQuad(matrix, (DrawingList *)blendedQuadSprite, built);
        blendedQuadUsed = 1;
    }
    return 1;
}

/* WHAT IT DOES: Draws a shape with three corners of the course.
 * HOW: PSX kind 48 goes to the list of solid shapes, all others to those that shine through.
 * Entry: the matrix to the screen, the number of the shape, the count of drawings, which is not
 *        used, and a value below 0 to leave the shape out.
 * Exit: 1 when it was drawn, else 0. */
/* @implements 0x00766917 ff7 DrawCourseTriangleByNumber */
int DrawCourseTriangleByNumber(int matrix, int triangleNumber, int drawCount, int hidden)
{
    CourseTriangle *triangle;
    CourseTriangleKind *source;

    source = (CourseTriangleKind *)(raceCourse->triangles + triangleNumber * 28);
    triangle = (CourseTriangle *)(raceCourse->triangleShapes + triangleNumber * 48);
    if (hidden < 0) {
        return 0;
    }
    if (source->kind == 48) {
        DrawReadyCourseTriangle(matrix, (DrawingList *)solidTriangleSprite, triangle);
        solidTriangleUsed = 1;
    } else {
        DrawReadyCourseTriangle(matrix, (DrawingList *)blendedTriangleSprite, triangle);
        blendedTriangleUsed = 1;
    }
    return 1;
}
