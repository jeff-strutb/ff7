#include "game.h"

/* WHAT IT DOES: Sets up or runs the light that circles around a field model, such as the shine
 *      of a piece of materia.
 * HOW: Mode 0 sets the effect's times and sizes, with special values for certain models, known
 *      by the number of their parts and by the sizes of these. Mode 1 lights the model with
 *      LightModelFromPoint and goes through four phases: a long wait, a run up to 288, a wait
 *      of 10, a second run. Three of the values it hands to the drawing are never set. A model
 *      that is scaled up by more than 512 gets a light that reaches as much farther. The list
 *      of the model's parts comes in a record that is also used for lights, so its fields have
 *      the names of these: flags is the number of parts, and secondLight, thirdLight and the
 *      ones after are the sizes of parts.
 * Entry: the model, the list of its parts, two values that are not used, the mode with the
 *        model's number.
 * Exit: 1 after mode 0, else 0; the model's record in modelEffectStates is changed. */
/* @implements 0x0064DC80 ff7 RunModelShine */
int RunModelShine(ModelScene *model, SceneLights *partSizes, int unusedX, int unusedZ, ModelEffectBytes *effectValues)
{
    ModelEffectBytes *valuesUsed;
    s16 sizeFactorHere;
    int theRange;
    int noList;
    SceneLights *partList;
    EffectScratchWork *gteArea;
    int curLightX;
    int thisLightY;
    int lightZ;
    int notUsed;
    int part;
    int oneMode;
    int oneModelNumber;
    ModelShineState *state;
    s16 path[2];
    s16 pathShiftsNow[2];
    s16 pathHeights[2];
    s16 pathStepNow;

    oneMode = effectValues->value0;
    oneModelNumber = effectValues->value1;
    state = (ModelShineState *)(oneModelNumber * 60 + (int)modelEffectStates);
    if (modelEffectNew[oneModelNumber]) {
        oneMode = 0;
    }
    switch (oneMode) {
    case 0:
        for (part = 0; part < partSizes->flags; part++) {
            *(int *)((char *)partSizes + part * 12 + 8) = 0;
        }
        state->progress = 0;
        state->waitedFrames = 0;
        state->phase = 0;
        state->runLevelA = 0;
        state->runLevelB = 0;
        state->runLevelC = 0;
        state->speed = 16;
        state->waitFrames = 100;
        state->lightRange = 0x800;
        state->shiftX = 4;
        state->shiftY = 4;
        state->shiftZ = 5;
        state->heightAngleShift = 0;
        state->height = 0;
        if (partSizes->flags == 1) {
            if ((int)partSizes->secondLight == 54) {
                state->speed = 32;
                state->waitFrames = 16;
                state->lightRange = 0x400;
                state->shiftZ = 9;
            } else if ((int)partSizes->secondLight == 35) {
                state->lightRange = 512;
                state->shiftX = 7;
                state->shiftY = 7;
                state->shiftZ = 6;
                state->height = 16;
            } else if (((int)partSizes->secondLight == 112 && (int)partSizes->thirdLight == 64) || (((int)partSizes->secondLight == 109 && (int)partSizes->thirdLight == 64) || (((int)partSizes->secondLight == 94 && (int)partSizes->thirdLight == 64) || ((int)partSizes->secondLight == 95 && (int)partSizes->thirdLight == 62)))) {
                state->lightRange = 224;
                state->shiftX = 6;
                state->shiftY = 6;
                state->shiftZ = 7;
            } else if ((int)partSizes->secondLight == 72 && (int)partSizes->thirdLight == 140) {
                state->speed = 32;
            } else if ((int)partSizes->secondLight == 80 && (int)partSizes->thirdLight == 76) {
                state->speed = 12;
                state->lightRange = 0x400;
                state->shiftX = 7;
                state->shiftY = 7;
                state->shiftZ = 7;
            }
        } else if (partSizes->flags == 4) {
            if ((int)partSizes->secondLight == 35 && partSizes->secondPartSize == 36) {
                state->speed = 24;
                state->lightRange = 0x400;
                state->shiftX = 5;
                state->shiftY = 5;
                state->shiftZ = 6;
                state->height = 40;
            } else if ((int)partSizes->secondLight == 16 && partSizes->secondPartSize == 42) {
                state->speed = 16;
                state->lightRange = 0x400;
                state->shiftX = 6;
                state->shiftY = 6;
                state->shiftZ = 5;
                state->height = 16;
            } else if ((int)partSizes->secondLight == 36 && partSizes->secondPartSize == 36) {
                modelEffectNew[oneModelNumber] = 0;
                return 0;
            }
        } else if (partSizes->flags == 2 || partSizes->flags == 3) {
            state->speed = 24;
            state->lightRange = 0x400;
            state->shiftX = 5;
            state->shiftY = 5;
            state->shiftZ = 5;
            state->height = 16;
        }
        modelEffectNew[oneModelNumber] = 0;
        return 1;
    case 1:
        valuesUsed = (ModelEffectBytes *)modelEffectBytes;
        gteArea = (EffectScratchWork *)GetScratchpad(0);
        sizeFactorHere = fieldModels[oneModelNumber].modelScale > 512 ? fieldModels[oneModelNumber].modelScale / 512 : 1;
        theRange = state->lightRange * sizeFactorHere;
        valuesUsed->value0 = curLightX & 0xff;
        valuesUsed->value1 = curLightX >> 8 & 0xff;
        valuesUsed->value2 = thisLightY & 0xff;
        valuesUsed->value3 = thisLightY >> 8 & 0xff;
        valuesUsed->value4 = lightZ & 0xff;
        valuesUsed->value5 = lightZ >> 8 & 0xff;
        valuesUsed->value6 = theRange & 0xff;
        valuesUsed->value7 = theRange >> 8 & 0xff;
        valuesUsed->value14 = 192;
        valuesUsed->value15 = 0;
        valuesUsed->value16 = 192;
        valuesUsed->value17 = 0;
        valuesUsed->value18 = 192;
        valuesUsed->value19 = 0;
        valuesUsed->value8 = 255;
        valuesUsed->value9 = 0;
        valuesUsed->value10 = 255;
        valuesUsed->value11 = 0;
        valuesUsed->value12 = 255;
        valuesUsed->value13 = 0;
        partSizes->lightCount = 1;
        partList = partSizes;
        ForEachSkeletonPart((int)partList, (int)ShowListedModelPart, model->skeleton);
        if (partSizes->flags == 4) {
            if ((int)partSizes->secondLight == 35 && partSizes->secondPartSize == 36) {
                partSizes->fourthPartShown = 0;
                partSizes->firstLight = 0;
            } else if ((int)partSizes->secondLight == 16 && partSizes->secondPartSize == 42) {
                partSizes->thirdPartShown = 0;
                partSizes->firstLight = 0;
            } else if ((int)partSizes->secondLight == 36 && partSizes->secondPartSize == 36) {
                partSizes->secondPartShown = 0;
                partSizes->firstLight = 0;
            }
        }
        if (state->speed <= 0) {
            state->speed = 16;
        }
        path[0] = sizeFactorHere;
        path[1] = state->shiftX;
        pathShiftsNow[0] = state->shiftY;
        pathShiftsNow[1] = state->shiftZ;
        pathHeights[0] = state->heightAngleShift;
        pathHeights[1] = state->height;
        pathStepNow = state->speed;
        LightModelFromPoint(model, partSizes, valuesUsed, oneModelNumber, state->progress / state->speed, (ShinePath *)path);
        ForEachSkeletonPart(noList, (int)ShowModelPart, model->skeleton);
        switch ((u32)state->phase) {
        case 0:
            state->waitedFrames++;
            if (state->waitedFrames >= state->waitFrames) {
                state->progress = 0;
                state->runLevelA = 256;
                state->runLevelB = 256;
                state->runLevelC = 256;
                state->phase = 1;
            }
            break;
        case 1:
            state->progress += state->speed;
            if (state->progress >= 288) {
                state->waitedFrames = 0;
                state->runLevelA = 0;
                state->runLevelB = 0;
                state->runLevelC = 0;
                state->phase = 2;
            }
            break;
        case 2:
            state->waitedFrames++;
            if (state->waitedFrames >= 10) {
                state->progress = 0;
                state->runLevelA = 256;
                state->runLevelB = 256;
                state->runLevelC = 256;
                state->phase = 3;
            }
            break;
        case 3:
            state->progress += state->speed;
            if (state->progress >= 288) {
                state->waitedFrames = 0;
                state->runLevelA = 0;
                state->runLevelB = 0;
                state->runLevelC = 0;
                state->phase = 0;
            }
        }
    }
    return 0;
}
