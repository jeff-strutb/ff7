#include "game.h"

/* WHAT IT DOES: Runs the effect that a field script has set on a model for one frame.
 * HOW: Makes a list of the model's parts first. A shine that is running goes on even when
 *      another effect is asked for: the number becomes 13 and the shine is marked as over. The
 *      effects: -1 shows all parts and ends; 1 lights the model again after it was made
 *      see-through; 2 adds a colour once; 3 lights it once with three lights; 5 lights it once
 *      from a point; 6 lets an added colour move; 7 keeps three lights; 8 and 9 draw the model
 *      and the splashes of water at its feet; 10 shows or hides parts; 13 is the shine, where
 *      the value 2 ends it. 0 and 4 do nothing. Effects 6 to 9 are called with 0 to set them up
 *      and with 1 to run; the mode is kept for each model so that they go on without a new
 *      order. While an effect lights the model by itself bit 1 of the model's light flags is
 *      taken away and, for one pass, given back. An effect that is done for good is set to -1.
 * Entry: number of the effect, the model, the bytes of the effect, two values that are only
 *        handed on, number of the model, address for the number of the effect.
 * Exit: 1 when the effect is done, 0 or the effect's own answer while it goes on; the number of
 *        the effect is stored. */
/* @implements 0x00649B40 ff7 RunModelEffect */
int RunModelEffect(int effect, ModelScene *model, ModelEffectBytes *values, int handedX, int handedZ, int modelNumber, int *effectLeft)
{
    int noList;
    int oneZero;
    void *theShineModes;
    ModelEffectBytes *shineValues;
    int index;
    ModelEffectBytes *thisLightValues;
    ScratchCorners *oneCorners;
    PsxShortVector *turnedPoint;
    int thisColourLightMatrix[16];
    int ownPlainMatrix[16];
    void *splashModes;
    int thisSplashResult;
    SceneLights *partLights;
    void *lightModes;
    void *colourModes;
    int fadeDoneKept;
    int fadeMatrixSpace[16];
    int shownPart;
    int noLightsNow;
    Skeleton *bones;
    int partCount[2];
    int partEntries[300];
    SceneLights *lights;

    partCount[0] = 0;
    lights = (SceneLights *)partCount;
    bones = model->skeleton;
    ForEachSkeletonPart((int)lights, (int)ListModelPart, bones);
    if (modelEffectNew[modelNumber] && effect == 13) {
        shineColourStores[modelNumber].isEmpty = 1;
        shineStoreWanted[modelNumber] = 1;
        FillBytes(0, 0x7530, modelNumber * 0x7534 + (int)&shineColourStores[0].colours);
    }
    if ((modelShineStates[modelNumber] == 2 || modelShineStates[modelNumber] == 1) && effect != 13) {
        effect = 13;
        modelShineStates[modelNumber] = 255;
    }
    if (effect == -1) {
        for (shownPart = 0; shownPart < partCount[0]; shownPart++) {
            *(int *)((char *)partEntries + shownPart * 12) = 1;
        }
        ForEachSkeletonPart(noLightsNow, (int)ShowModelPart, bones);
        *effectLeft = effect;
        return 1;
    }
    switch ((u32)effect) {
    case 0:
        effect = -1;
        *effectLeft = effect;
        return 1;
    case 6:
        colourModes = modelEffectModes;
        MultiplyMatrix((int)fieldViewMatrix, (int)axisSwapMatrix, (int)fadeMatrixSpace);
        PrepareLightMatrix((Matrix4 *)fadeMatrixSpace, modelLights[modelNumber]);
        if (!values->value0) {
            *(u8 *)((char *)colourModes + modelNumber * 2 + 2) = 0;
            *(u8 *)((char *)colourModes + modelNumber * 2 + 3) = modelNumber;
            values->value1 = modelNumber;
            fadeDoneKept = RunModelColourFade(bones, values);
            *(int *)modelLights[modelNumber] |= 1;
            lights = (SceneLights *)modelLights[modelNumber];
            ForEachSkeletonPart((int)lights, (int)LightTintedModelPart, bones);
            *(int *)modelLights[modelNumber] &= ~0x1;
            *effectLeft = effect;
            return fadeDoneKept;
        }
        if (*(u8 *)((char *)colourModes + modelNumber * 2 + 2) == 1) {
            fadeDoneKept = RunModelColourFade(bones, (ModelEffectBytes *)(modelNumber * 2 + (int)colourModes + 2));
            *(int *)modelLights[modelNumber] |= 1;
            lights = (SceneLights *)modelLights[modelNumber];
            ForEachSkeletonPart((int)lights, (int)LightTintedModelPart, bones);
            *(int *)modelLights[modelNumber] &= ~0x1;
            *effectLeft = effect;
            return fadeDoneKept;
        }
        if (values->value0 == 1) {
            *(u8 *)((char *)colourModes + modelNumber * 2 + 2) = 1;
            *(u8 *)((char *)colourModes + modelNumber * 2 + 3) = modelNumber;
            fadeDoneKept = RunModelColourFade(bones, (ModelEffectBytes *)(modelNumber * 2 + (int)colourModes + 2));
            *(int *)modelLights[modelNumber] |= 1;
            lights = (SceneLights *)modelLights[modelNumber];
            ForEachSkeletonPart((int)lights, (int)LightTintedModelPart, bones);
            *(int *)modelLights[modelNumber] &= ~0x1;
            *effectLeft = effect;
            return fadeDoneKept;
        }
        break;
    case 7:
        lightModes = modelEffectModes;
        if (!values->value0) {
            *(u8 *)((char *)lightModes + modelNumber * 2 + 2) = 0;
            *(u8 *)((char *)lightModes + modelNumber * 2 + 3) = modelNumber;
            values->value1 = modelNumber;
            *effectLeft = effect;
            return RunModelThreeLights(bones, values);
        }
        if (*(u8 *)((char *)lightModes + modelNumber * 2 + 2) == 1) {
            *effectLeft = effect;
            return RunModelThreeLights(bones, (ModelEffectBytes *)(modelNumber * 2 + (int)lightModes + 2));
        }
        if (values->value0 == 1) {
            *(u8 *)((char *)lightModes + modelNumber * 2 + 2) = 1;
            *(u8 *)((char *)lightModes + modelNumber * 2 + 3) = modelNumber;
            *effectLeft = effect;
            return RunModelThreeLights(bones, (ModelEffectBytes *)(modelNumber * 2 + (int)lightModes + 2));
        }
        break;
    case 8:
    case 9:
        *(int *)modelLights[modelNumber] &= ~0x1;
        bones->isActive = 0.0f;
        *(int *)((char *)bones + 12) |= 0x400;
        DrawSkeletonFrame(model->frame, model->animation, (ModelStance *)((int)model + 56), model->skeleton, model->graphics);
        bones->isActive = 1;
        splashModes = modelEffectModes;
        if (!values->value0) {
            *(u8 *)((char *)splashModes + modelNumber * 2 + 2) = 0;
            *(u8 *)((char *)splashModes + modelNumber * 2 + 3) = modelNumber;
            values->value1 = modelNumber;
            thisSplashResult = RunModelSplash(model, values);
            *(int *)modelLights[modelNumber] |= 1;
            partLights = (SceneLights *)modelLights[modelNumber];
            if (splashFieldKind == 1) {
                ForEachSkeletonPart((int)partLights, (int)LightUntintedModelPart, bones);
            } else {
                ForEachSkeletonPart((int)partLights, (int)LightTintedModelPart, bones);
            }
            *(int *)modelLights[modelNumber] &= ~0x1;
            *effectLeft = effect;
            return thisSplashResult;
        }
        if (*(u8 *)((char *)splashModes + modelNumber * 2 + 2) == 1) {
            thisSplashResult = RunModelSplash(model, (ModelEffectBytes *)(modelNumber * 2 + (int)splashModes + 2));
            *(int *)modelLights[modelNumber] |= 1;
            partLights = (SceneLights *)modelLights[modelNumber];
            if (splashFieldKind == 1) {
                ForEachSkeletonPart((int)partLights, (int)LightUntintedModelPart, bones);
            } else {
                ForEachSkeletonPart((int)partLights, (int)LightTintedModelPart, bones);
            }
            *(int *)modelLights[modelNumber] &= ~0x1;
            *effectLeft = effect;
            return thisSplashResult;
        }
        if (values->value0 == 1) {
            *(u8 *)((char *)splashModes + modelNumber * 2 + 2) = 1;
            *(u8 *)((char *)splashModes + modelNumber * 2 + 3) = modelNumber;
            thisSplashResult = RunModelSplash(model, (ModelEffectBytes *)(modelNumber * 2 + (int)splashModes + 2));
            *(int *)modelLights[modelNumber] |= 1;
            partLights = (SceneLights *)modelLights[modelNumber];
            if (splashFieldKind == 1) {
                ForEachSkeletonPart((int)partLights, (int)LightUntintedModelPart, bones);
            } else {
                ForEachSkeletonPart((int)partLights, (int)LightTintedModelPart, bones);
            }
            *(int *)modelLights[modelNumber] &= ~0x1;
            *effectLeft = effect;
            return thisSplashResult;
        }
        break;
    case 1:
        MultiplyMatrix((int)fieldViewMatrix, (int)axisSwapMatrix, (int)ownPlainMatrix);
        PrepareLightMatrix((Matrix4 *)ownPlainMatrix, modelLights[modelNumber]);
        *(int *)modelLights[modelNumber] |= 1;
        lights = (SceneLights *)modelLights[modelNumber];
        ForEachSkeletonPart((int)lights, (int)LightTintedModelPart, bones);
        *(int *)modelLights[modelNumber] &= ~0x1;
        effect = -1;
        *effectLeft = effect;
        return 1;
    case 2:
        MultiplyMatrix((int)fieldViewMatrix, (int)axisSwapMatrix, (int)thisColourLightMatrix);
        PrepareLightMatrix((Matrix4 *)thisColourLightMatrix, modelLights[modelNumber]);
        AddColourToModel(bones, values);
        *(int *)modelLights[modelNumber] |= 1;
        lights = (SceneLights *)modelLights[modelNumber];
        ForEachSkeletonPart((int)lights, (int)LightTintedModelPart, bones);
        *(int *)modelLights[modelNumber] &= ~0x1;
        effect = -1;
        *effectLeft = effect;
        return 1;
    case 3:
        LightModelFromThreeLights(bones, values);
        effect = -1;
        *effectLeft = effect;
        return 1;
    case 4:
        effect = -1;
        *effectLeft = effect;
        return 1;
    case 10:
        ShowModelParts(model, (ModelPartList *)partCount, values);
        effect = -1;
        *effectLeft = effect;
        return 1;
    case 5:
        thisLightValues = (ModelEffectBytes *)modelEffectBytes;
        *(int *)modelLights[modelNumber] &= ~0x1;
        oneCorners = GetScratchpad(0);
        turnedPoint = (PsxShortVector *)((int)oneCorners + 8);
        oneCorners->corner0X = values->value1 * 256 & 0xff00 | values->value0 & 0xff;
        oneCorners->corner0Y = values->value3 * 256 & 0xff00 | values->value2 & 0xff;
        oneCorners->corner0Z = values->value5 * 256 & 0xff00 | values->value4 & 0xff;
        thisLightValues->value0 = turnedPoint->x & 0xff;
        thisLightValues->value1 = turnedPoint->x >> 8 & 0xff;
        thisLightValues->value2 = turnedPoint->y & 0xff;
        thisLightValues->value3 = turnedPoint->y >> 8 & 0xff;
        thisLightValues->value4 = turnedPoint->z & 0xff;
        thisLightValues->value5 = turnedPoint->z >> 8 & 0xff;
        thisLightValues->value6 = (s16)(values->value7 * 256 & 0xff00 | values->value6 & 0xff) & 0xff;
        thisLightValues->value7 = (s16)(values->value7 * 256 & 0xff00 | values->value6 & 0xff) >> 8 & 0xff;
        thisLightValues->value8 = (s16)(values->value9 * 256 & 0xff00 | values->value8 & 0xff) & 0xff;
        thisLightValues->value9 = (s16)(values->value9 * 256 & 0xff00 | values->value8 & 0xff) >> 8 & 0xff;
        thisLightValues->value10 = (s16)(values->value11 * 256 & 0xff00 | values->value10 & 0xff) & 0xff;
        thisLightValues->value11 = (s16)(values->value11 * 256 & 0xff00 | values->value10 & 0xff) >> 8 & 0xff;
        thisLightValues->value12 = (s16)(values->value13 * 256 & 0xff00 | values->value12 & 0xff) & 0xff;
        thisLightValues->value13 = (s16)(values->value13 * 256 & 0xff00 | values->value12 & 0xff) >> 8 & 0xff;
        thisLightValues->value14 = (s16)(values->value15 * 256 & 0xff00 | values->value14 & 0xff) & 0xff;
        thisLightValues->value15 = (s16)(values->value15 * 256 & 0xff00 | values->value14 & 0xff) >> 8 & 0xff;
        thisLightValues->value16 = (s16)(values->value17 * 256 & 0xff00 | values->value16 & 0xff) & 0xff;
        thisLightValues->value17 = (s16)(values->value17 * 256 & 0xff00 | values->value16 & 0xff) >> 8 & 0xff;
        thisLightValues->value18 = (s16)(values->value19 * 256 & 0xff00 | values->value18 & 0xff) & 0xff;
        thisLightValues->value19 = (s16)(values->value19 * 256 & 0xff00 | values->value18 & 0xff) >> 8 & 0xff;
        LightModelFromPoint(model, (SceneLights *)partCount, thisLightValues, -1, -1, 0);
        effect = -1;
        *effectLeft = effect;
        return 1;
    case 13:
        shineValues = (ModelEffectBytes *)modelEffectBytes;
        theShineModes = modelEffectModes;
        oneZero = 0;
        *(int *)modelLights[modelNumber] &= ~0x1;
        if (values->value0 == 2) {
            modelShineStates[modelNumber] = 255;
            effect = -1;
            *(u8 *)((char *)theShineModes + modelNumber * 2 + 2) = 0;
            for (index = 0; index < partCount[0]; index++) {
                *(int *)((char *)partEntries + index * 12) = 1;
                ForEachSkeletonPart(noList, (int)ShowModelPart, bones);
            }
            *(int *)modelLights[modelNumber] |= 1;
            *effectLeft = effect;
            return 0;
        }
        if (*(u8 *)((char *)theShineModes + modelNumber * 2 + 2) == 1) {
            modelShineStates[modelNumber] = 2;
            shineValues->value0 = 1;
        } else if (modelShineStates[modelNumber] == -1) {
            modelShineStates[modelNumber] = 1;
            shineValues->value0 = 0;
        } else if (modelShineStates[modelNumber] == 1) {
            modelShineStates[modelNumber] = 2;
            *(u8 *)((char *)theShineModes + modelNumber * 2 + 2) = 1;
            *(u8 *)((char *)theShineModes + modelNumber * 2 + 3) = modelNumber;
            shineValues->value0 = 1;
        }
        shineValues->value1 = modelNumber;
        RunModelShine(model, (SceneLights *)partCount, handedX, handedZ, shineValues);
        *effectLeft = effect;
        return 0;
    }
    *effectLeft = effect;
    return 1;
}
