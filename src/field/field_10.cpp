#include "game.h"

/* WHAT IT DOES: Makes a field model lighter or darker by adding a colour to it.
 * HOW: Puts three numbers of 16 bits together from six bytes. When one of them is not between
 *      -255 and 255 nothing is done.
 * Entry: skeleton of the model, the bytes of the effect: red, green, blue.
 * Exit: 1, or 0 when a number is out of range. */
/* @implements 0x0064E9B0 ff7 AddColourToModel */
int AddColourToModel(Skeleton *skeleton, ModelEffectBytes *values)
{
    s16 blue;
    s16 green;
    s16 red;

    red = values->value1 * 256 & 0xff00 | values->value0 & 0xff;
    green = values->value3 * 256 & 0xff00 | values->value2 & 0xff;
    blue = values->value5 * 256 & 0xff00 | values->value4 & 0xff;
    if (red > 255 || (green > 255 || (blue > 255 || (red < -255 || (green < -255 || blue < -255))))) {
        return 0;
    }
    AddColourToSkeleton((int)skeleton, red, green, blue);
    return 1;
}

/* WHAT IT DOES: Keeps three lights for a field model and lights it with them in every frame.
 * HOW: Mode 0 stores twelve colour bytes and nine directions in the model's record. Mode 1
 *      writes them back as bytes and lights the model with LightModelFromThreeLights.
 * Entry: skeleton of the model, the bytes of the effect: mode, number of the model, then the
 *        values.
 * Exit: 1 after mode 0, else 0. */
/* @implements 0x0064EA90 ff7 RunModelThreeLights */
int RunModelThreeLights(Skeleton *skeleton, ModelEffectBytes *values)
{
    ModelEffectBytes *curKeptValues;
    int mode;
    int modelNumber;
    ModelLightsState *lights;

    mode = values->value0;
    modelNumber = values->value1;
    lights = (ModelLightsState *)(modelNumber * 60 + (int)modelEffectStates);
    switch (mode) {
    case 0:
        lights->evenRed = values->value2;
        lights->evenGreen = values->value3;
        lights->evenBlue = values->value4;
        lights->firstRed = values->value5;
        lights->firstGreen = values->value6;
        lights->firstBlue = values->value7;
        lights->secondRed = values->value8;
        lights->secondGreen = values->value9;
        lights->secondBlue = values->value10;
        lights->thirdRed = values->value11;
        lights->thirdGreen = values->value12;
        lights->thirdBlue = values->value13;
        lights->firstX = values->value15 * 256 & 0xff00 | values->value14 & 0xff;
        lights->firstY = values->value17 * 256 & 0xff00 | values->value16 & 0xff;
        lights->firstZ = values->value19 * 256 & 0xff00 | values->value18 & 0xff;
        lights->secondX = values->value21 * 256 & 0xff00 | values->value20 & 0xff;
        lights->secondY = values->value23 * 256 & 0xff00 | values->value22 & 0xff;
        lights->secondZ = values->value25 * 256 & 0xff00 | values->value24 & 0xff;
        lights->thirdX = values->value27 * 256 & 0xff00 | values->value26 & 0xff;
        lights->thirdY = values->value29 * 256 & 0xff00 | values->value28 & 0xff;
        lights->thirdZ = values->value31 * 256 & 0xff00 | values->value30 & 0xff;
        return 1;
        break;
    case 1:
        curKeptValues = (ModelEffectBytes *)modelEffectBytes;
        curKeptValues->value0 = lights->evenRed;
        curKeptValues->value1 = lights->evenGreen;
        curKeptValues->value2 = lights->evenBlue;
        curKeptValues->value3 = lights->firstRed;
        curKeptValues->value4 = lights->firstGreen;
        curKeptValues->value5 = lights->firstBlue;
        curKeptValues->value6 = lights->secondRed;
        curKeptValues->value7 = lights->secondGreen;
        curKeptValues->value8 = lights->secondBlue;
        curKeptValues->value9 = lights->thirdRed;
        curKeptValues->value10 = lights->thirdGreen;
        curKeptValues->value11 = lights->thirdBlue;
        curKeptValues->value12 = lights->firstX & 0xff;
        curKeptValues->value13 = lights->firstX >> 8 & 0xff;
        curKeptValues->value14 = lights->firstY & 0xff;
        curKeptValues->value15 = lights->firstY >> 8 & 0xff;
        curKeptValues->value16 = lights->firstZ & 0xff;
        curKeptValues->value17 = lights->firstZ >> 8 & 0xff;
        curKeptValues->value18 = lights->secondX & 0xff;
        curKeptValues->value19 = lights->secondX >> 8 & 0xff;
        curKeptValues->value20 = lights->secondY & 0xff;
        curKeptValues->value21 = lights->secondY >> 8 & 0xff;
        curKeptValues->value22 = lights->secondZ & 0xff;
        curKeptValues->value23 = lights->secondZ >> 8 & 0xff;
        curKeptValues->value24 = lights->thirdX & 0xff;
        curKeptValues->value25 = lights->thirdX >> 8 & 0xff;
        curKeptValues->value26 = lights->thirdY & 0xff;
        curKeptValues->value27 = lights->thirdY >> 8 & 0xff;
        curKeptValues->value28 = lights->thirdZ & 0xff;
        curKeptValues->value29 = lights->thirdZ >> 8 & 0xff;
        LightModelFromThreeLights(skeleton, curKeptValues);
    default:
        return 0;
    }
}
