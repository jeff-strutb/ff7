#include "game.h"

/* WHAT IT DOES: Lets the colour that is added to a field model move from one value to another.
 * HOW: Mode 0 stores start, goal and step of red, green and blue; a step is made negative only
 *      when the goal is below 0 and the step above. Mode 1 adds the present colour to the model
 *      and then moves each part by its step until the goal is reached; when all three are there
 *      the state is marked as done, and from then on only the last colour is added.
 * Entry: skeleton of the model, the bytes of the effect: mode, number of the model, then the
 *        values.
 * Exit: 0 while the colour moves, else 1. */
/* @implements 0x0064EEF0 ff7 RunModelColourFade */
int RunModelColourFade(Skeleton *skeleton, ModelEffectBytes *values)
{
    ModelEffectBytes *colourValues;
    int curReached;
    int mode;
    int modelNumber;
    ModelColourFade *fade;

    mode = values->value0;
    modelNumber = values->value1;
    fade = (ModelColourFade *)(modelNumber * 60 + (int)modelEffectStates);
    switch (mode) {
    case 0:
        fade->red = values->value3 * 256 & 0xff00 | values->value2 & 0xff;
        fade->green = values->value5 * 256 & 0xff00 | values->value4 & 0xff;
        fade->blue = values->value7 * 256 & 0xff00 | values->value6 & 0xff;
        fade->goalRed = values->value9 * 256 & 0xff00 | values->value8 & 0xff;
        fade->goalGreen = values->value11 * 256 & 0xff00 | values->value10 & 0xff;
        fade->goalBlue = values->value13 * 256 & 0xff00 | values->value12 & 0xff;
        fade->stepRed = values->value15 * 256 & 0xff00 | values->value14 & 0xff;
        fade->stepGreen = values->value17 * 256 & 0xff00 | values->value16 & 0xff;
        fade->stepBlue = values->value19 * 256 & 0xff00 | values->value18 & 0xff;
        if (fade->goalRed < 0 && fade->stepRed > 0) {
            fade->stepRed *= -1;
        }
        if (fade->goalGreen < 0 && fade->stepGreen > 0) {
            fade->stepGreen *= -1;
        }
        if (fade->goalBlue < 0 && fade->stepBlue > 0) {
            fade->stepBlue *= -1;
        }
        fade->spareValue = values->value20;
        fade->isDone = 0;
        return 1;
        break;
    case 1:
        curReached = 0;
        colourValues = (ModelEffectBytes *)modelEffectBytes;
        colourValues->value0 = fade->red & 0xff;
        colourValues->value1 = fade->red >> 8 & 0xff;
        colourValues->value2 = fade->green & 0xff;
        colourValues->value3 = fade->green >> 8 & 0xff;
        colourValues->value4 = fade->blue & 0xff;
        colourValues->value5 = fade->blue >> 8 & 0xff;
        colourValues->value6 = fade->spareValue;
        AddColourToModel(skeleton, colourValues);
        if (!fade->isDone) {
            fade->red += fade->stepRed;
            if ((fade->stepRed >= 0 && fade->red >= fade->goalRed) || (fade->stepRed < 0 && fade->red <= fade->goalRed)) {
                fade->red = fade->goalRed;
                curReached |= 1;
            }
            fade->green += fade->stepGreen;
            if ((fade->stepGreen >= 0 && fade->green >= fade->goalGreen) || (fade->stepGreen < 0 && fade->green <= fade->goalGreen)) {
                fade->green = fade->goalGreen;
                curReached |= 2;
            }
            fade->blue += fade->stepBlue;
            if ((fade->stepBlue >= 0 && fade->blue >= fade->goalBlue) || (fade->stepBlue < 0 && fade->blue <= fade->goalBlue)) {
                fade->blue = fade->goalBlue;
                curReached |= 4;
            }
            if (curReached == 7) {
                fade->isDone++;
            }
            return 0;
            break;
        }
        return 1;
        break;
    default:
        return 1;
    }
}
