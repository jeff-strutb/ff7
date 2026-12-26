#include "game.h"

/* WHAT IT DOES: Makes the light that falls on the models.
 * HOW: The directions are turned back by the matrix that turns the axes of a model into those
 *      of the map. Above water there are three lights of different grey and a grey even light.
 *      Under water there is one white light along the y axis and a dark, slightly blue even
 *      light.
 * Entry: the kind of map; 2 is under water.
 * Exit: the light set. */
/* @implements 0x00754950 ff7 CreateWorldModelLight */
SceneLights *CreateWorldModelLight(int mapKind)
{
    int second_x_here;
    int secondYHere;
    int secondZNow;
    int thirdXNow;
    int myThirdY;
    int curThirdZ;
    SceneLights *lightsHeld;
    int firstX;
    int theFirstY;
    int firstZ;
    int directionX;
    int directionY;
    int dirZUsed;
    int firstColour;
    u8 evenColour[4];
    int curAxisMatrix[16];
    int myThirdColour;
    int curSecondColour;

    SetWorldAxisMatrix((Matrix4 *)curAxisMatrix);
    if (mapKind != 2) {
        firstX = 0x3e24c000;
        theFirstY = -0x42328000;
        firstZ = -0x4083e000;
        second_x_here = -0x41400000;
        secondYHere = 0x3f515000;
        secondZNow = 0x3ee5e000;
        thirdXNow = 0x3f368000;
        myThirdY = 0x3eb84000;
        curThirdZ = 0x3f1b4000;
        directionX = firstX;
        directionY = theFirstY;
        dirZUsed = firstZ;
        RotateVectorBack((int)curAxisMatrix, (int)&directionX, (int)&firstX);
        directionX = second_x_here;
        directionY = secondYHere;
        dirZUsed = secondZNow;
        RotateVectorBack((int)curAxisMatrix, (int)&directionX, (int)&second_x_here);
        directionX = thirdXNow;
        directionY = myThirdY;
        dirZUsed = curThirdZ;
        RotateVectorBack((int)curAxisMatrix, (int)&directionX, (int)&thirdXNow);
        firstColour = -0x919192;
        curSecondColour = -0x555556;
        myThirdColour = -0xc3c3c4;
        evenColour[2] = 64;
        evenColour[1] = 64;
        evenColour[0] = 64;
        evenColour[3] = 255;
    } else {
        firstX = 0;
        theFirstY = 0x3f800000;
        firstZ = 0;
        second_x_here = 0;
        secondYHere = 0;
        secondZNow = 0;
        thirdXNow = 0;
        myThirdY = 0;
        curThirdZ = 0;
        directionX = firstX;
        directionY = theFirstY;
        dirZUsed = firstZ;
        RotateVectorBack((int)curAxisMatrix, (int)&directionX, (int)&firstX);
        directionX = second_x_here;
        directionY = secondYHere;
        dirZUsed = secondZNow;
        RotateVectorBack((int)curAxisMatrix, (int)&directionX, (int)&second_x_here);
        directionX = thirdXNow;
        directionY = myThirdY;
        dirZUsed = curThirdZ;
        RotateVectorBack((int)curAxisMatrix, (int)&directionX, (int)&thirdXNow);
        firstColour = -1;
        curSecondColour = -0x1000000;
        myThirdColour = -0x1000000;
        evenColour[2] = 32;
        evenColour[1] = 32;
        evenColour[0] = 48;
        evenColour[3] = 255;
    }
    lightsHeld = CreateLightSet((int)&firstX, (int)&second_x_here, (int)&thirdXNow, firstColour, curSecondColour, myThirdColour, *(int *)evenColour);
    return lightsHeld;
}

/* WHAT IT DOES: Makes the light that falls on the ground.
 * HOW: One grey light and a grey even light; the second and third lights are black. On the
 *      overworld and in the snow the light comes from a corner, under water from straight
 *      above, and the even light is darker there. For kind 1, which is not used, nothing is
 *      set.
 * Entry: the kind of map: 0, 2 or 3.
 * Exit: the light set. */
/* @implements 0x00754B63 ff7 CreateWorldGroundLight */
SceneLights *CreateWorldGroundLight(int mapKind)
{
    int second_x_here;
    int secondYHere;
    int secondZNow;
    int thirdXNow;
    int myThirdY;
    int curThirdZ;
    SceneLights *lightsHeld;
    int firstX;
    int theFirstY;
    int firstZ;
    int firstColour;
    u8 evenColour[4];
    int myThirdColour;
    int curSecondColour;

    switch (mapKind) {
    case 0:
    case 3:
        firstX = 0x3f800000;
        theFirstY = 0x3f800000;
        firstZ = 0x3f800000;
        second_x_here = 0;
        secondYHere = 0;
        secondZNow = 0;
        thirdXNow = 0;
        myThirdY = 0;
        curThirdZ = 0;
        firstColour = -0x919192;
        curSecondColour = -0x1000000;
        myThirdColour = -0x1000000;
        evenColour[2] = 64;
        evenColour[1] = 64;
        evenColour[0] = 64;
        evenColour[3] = 255;
        break;
    case 2:
        firstX = 0;
        theFirstY = 0x3f800000;
        firstZ = 0;
        second_x_here = 0;
        secondYHere = 0;
        secondZNow = 0;
        thirdXNow = 0;
        myThirdY = 0;
        curThirdZ = 0;
        firstColour = -0x919192;
        curSecondColour = -0x1000000;
        myThirdColour = -0x1000000;
        evenColour[2] = 32;
        evenColour[1] = 32;
        evenColour[0] = 32;
        evenColour[3] = 255;
    }
    lightsHeld = CreateLightSet((int)&firstX, (int)&second_x_here, (int)&thirdXNow, firstColour, curSecondColour, myThirdColour, *(int *)evenColour);
    return lightsHeld;
}

/* WHAT IT DOES: Frees the light of the ground.
 * HOW: Does nothing when there is none.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00754C7E ff7 FreeWorldGroundLight */
void FreeWorldGroundLight(void)
{
    if (worldGroundLight) {
        FreeLightSet(1, worldGroundLight);
        worldGroundLight = 0;
    }
}

/* WHAT IT DOES: Frees the light of the models.
 * HOW: Does nothing when there is none.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00754CA6 ff7 FreeWorldModelLight */
void FreeWorldModelLight(void)
{
    if (worldModelLight) {
        FreeLightSet(1, worldModelLight);
        worldModelLight = 0;
    }
}

/* WHAT IT DOES: Frees both lights of the world map.
 * HOW: First the one of the models, then the one of the ground.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00754CCE ff7 FreeWorldLights */
void FreeWorldLights(void)
{
    FreeWorldModelLight();
    FreeWorldGroundLight();
}

/* WHAT IT DOES: Hands the light of the ground to the driver.
 * HOW: Way 0 gives the grey light from a corner, way 1 the grey light from above, way 2 keeps
 *      the direction and takes the colour set last, way 3 keeps the direction and takes the
 *      grey. The other two lights are black. Then the matrices are made again.
 * Entry: the way, 0 to 3.
 * Exit: nothing. */
/* @implements 0x00754CDD ff7 SetWorldGroundLight */
void SetWorldGroundLight(int way)
{
    if (worldGroundLight) {
        switch (way) {
        case 0:
            worldGroundLight->firstLight->directionX = 0x3f800000;
            worldGroundLight->firstLight->directionY = 0x3f800000;
            worldGroundLight->firstLight->directionZ = 0x3f800000;
            worldGroundLight->secondLight->directionX = 0;
            worldGroundLight->secondLight->directionY = 0;
            worldGroundLight->secondLight->directionZ = 0;
            worldGroundLight->thirdLight->directionX = 0;
            worldGroundLight->thirdLight->directionY = 0;
            worldGroundLight->thirdLight->directionZ = 0;
            worldGroundLight->firstLight->colour = -0x919192;
            worldGroundLight->secondLight->colour = -0x1000000;
            worldGroundLight->thirdLight->colour = -0x1000000;
            break;
        case 1:
            worldGroundLight->firstLight->directionX = 0;
            worldGroundLight->firstLight->directionY = 0x3f800000;
            worldGroundLight->firstLight->directionZ = 0;
            worldGroundLight->secondLight->directionX = 0;
            worldGroundLight->secondLight->directionY = 0;
            worldGroundLight->secondLight->directionZ = 0;
            worldGroundLight->thirdLight->directionX = 0;
            worldGroundLight->thirdLight->directionY = 0;
            worldGroundLight->thirdLight->directionZ = 0;
            worldGroundLight->firstLight->colour = -0x919192;
            worldGroundLight->secondLight->colour = -0x1000000;
            worldGroundLight->thirdLight->colour = -0x1000000;
            break;
        case 2:
            worldGroundLight->firstLight->colour = worldGroundLightColour;
            worldGroundLight->secondLight->colour = -0x1000000;
            worldGroundLight->thirdLight->colour = -0x1000000;
            break;
        case 3:
            worldGroundLight->firstLight->colour = -0x919192;
            worldGroundLight->secondLight->colour = -0x1000000;
            worldGroundLight->thirdLight->colour = -0x1000000;
        }
        ColourToFloats(worldGroundLight->firstLight->colour, (FloatColour *)((int)worldGroundLight->firstLight + 20));
        ScaleColourToUnit((FloatColour *)((int)worldGroundLight->firstLight + 20));
        worldGroundLight->secondLight->red = 0;
        worldGroundLight->secondLight->green = 0;
        worldGroundLight->secondLight->blue = 0;
        worldGroundLight->secondLight->alpha = 0x3f800000;
        worldGroundLight->thirdLight->red = 0;
        worldGroundLight->thirdLight->green = 0;
        worldGroundLight->thirdLight->blue = 0;
        worldGroundLight->thirdLight->alpha = 0x3f800000;
        UpdateLightMatrices(worldGroundLight);
    }
}

/* WHAT IT DOES: Sets the colour of the light on the ground.
 * HOW: The parts are numbers up to 4095 and are divided by 16. The colour counts from the next
 *      call of SetWorldGroundLight with way 2 on.
 * Entry: the colour as the diagonal of a matrix.
 * Exit: nothing. */
/* @implements 0x00754FC0 ff7 SetWorldGroundLightColour */
void SetWorldGroundLightColour(WorldLightColour *colour)
{
    worldGroundLightRed = colour->red >> 4;
    worldGroundLightGreen = colour->green >> 4;
    *(u8 *)&worldGroundLightColour = colour->blue >> 4;
    worldGroundLightAlpha = 255;
}
