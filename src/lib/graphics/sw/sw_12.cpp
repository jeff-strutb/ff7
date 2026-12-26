#include "game.h"

/* WHAT IT DOES: Works out the corner differences and the two factors for the steps of a
 *      triangle from three plain points. Nothing is known to use it.
 * HOW: The same work as SetupTriangleGradient. The result has the type of a vertex here, but
 *      its fields are the differences in x and in y and the two factors: x and y have the
 *      differences in x, z and rhw those in y, and the two colours have the factors.
 * Entry: the three points and the record for the result.
 * Exit: the record is filled. */
/* @implements 0x006B2340 ff7 SetupPlainTriangleGradient */
void SetupPlainTriangleGradient(PlainGradientFirstPoint *firstPoint, PlainGradientSecondPoint *secondPoint, PlainGradientThirdPoint *thirdPoint, ScreenVertex *gradient)
{
    float backProduct;
    float theForwardProduct;

    gradient->x = secondPoint->pointX - firstPoint->pointX;
    gradient->y = thirdPoint->pointX - firstPoint->pointX;
    *(float *)&gradient->z = secondPoint->pointY - firstPoint->pointY;
    *(float *)&gradient->rhw = thirdPoint->pointY - firstPoint->pointY;
    theForwardProduct = gradient->x * *(float *)&gradient->rhw;
    backProduct = gradient->y * *(float *)&gradient->z;
    *(float *)&gradient->colour = 1.0f / (theForwardProduct - backProduct);
    *(float *)&gradient->specular = 1.0f / (backProduct - theForwardProduct);
}

/* WHAT IT DOES: Works out the corner differences and the two factors for the steps of a
 *      triangle.
 * HOW: Takes x and y of the first corner from those of the two others. The two products across
 *      give twice the area of the triangle; 1 divided by it is the factor per pixel, and the
 *      same with the other sign the factor per row.
 * Entry: the three corners and the gradient.
 * Exit: the gradient has the differences and the factors. */
/* @implements 0x006B23CE ff7 SetupTriangleGradient */
void SetupTriangleGradient(SoftScreenVertex *firstCorner, GradientSecondCorner *secondCorner, GradientThirdCorner *thirdCorner, TriangleGradient *gradient)
{
    float backProduct;
    float theForwardProduct;

    gradient->secondDeltaX = secondCorner->screenX - firstCorner->screenX;
    gradient->thirdDeltaX = thirdCorner->screenX - firstCorner->screenX;
    gradient->secondDeltaY = secondCorner->screenY - firstCorner->screenY;
    gradient->thirdDeltaY = thirdCorner->screenY - firstCorner->screenY;
    theForwardProduct = gradient->secondDeltaX * gradient->thirdDeltaY;
    backProduct = gradient->thirdDeltaX * gradient->secondDeltaY;
    gradient->factorPerX = 1.0f / (theForwardProduct - backProduct);
    gradient->factorPerY = 1.0f / (backProduct - theForwardProduct);
}

/* WHAT IT DOES: Gives the change of a value from one pixel to the next in a triangle.
 * HOW: The two differences go crosswise with the differences in y, and the result is multiplied
 *      by the factor per pixel.
 * Entry: the value at the second corner less that at the first, the same for the third corner,
 *        and the gradient.
 * Exit: returns the change. */
/* @implements 0x006B245C ff7 CalcGradientPerX */
float CalcGradientPerX(float secondDelta, float thirdDelta, TriangleGradient *gradient)
{
    return (secondDelta * gradient->thirdDeltaY - thirdDelta * gradient->secondDeltaY) * gradient->factorPerX;
}

/* WHAT IT DOES: Gives the change of a value from one row to the next in a triangle.
 * HOW: The two differences go crosswise with the differences in x, and the result is multiplied
 *      by the factor per row.
 * Entry: the value at the second corner less that at the first, the same for the third corner,
 *        and the gradient.
 * Exit: returns the change. */
/* @implements 0x006B247B ff7 CalcGradientPerY */
float CalcGradientPerY(float secondDelta, float thirdDelta, TriangleGradient *gradient)
{
    return (secondDelta * gradient->thirdDeltaX - thirdDelta * gradient->secondDeltaX) * gradient->factorPerY;
}
