#include "game.h"

/* WHAT IT DOES: Lights a field model with an even light and one point light, as the shine and
 *      the point light effect need it.
 * HOW: Puts place, reach and the two colours together from the bytes of the effect. When the
 *      store of this model is empty the colours for the whole way of the light are worked out
 *      first. Then the stored colours of the present place are given to the model, once for
 *      each part that is shown.
 * Entry: the model, the list of its parts, the bytes of the effect, number of the model, place
 *        on the way of the light, the way or 0.
 * Exit: always 1; the colours of the model are changed. */
/* @implements 0x0064E410 ff7 LightModelFromPoint */
int LightModelFromPoint(ModelScene *model, SceneLights *partList, ModelEffectBytes *values, int modelNumber, int pathPlace, ShinePath *path)
{
    int thisPlaceStart[1];
    int laterNumbers[1];
    int part;
    int ownPointLight;
    int lightRestKept;
    u8 evenColour[4];
    u8 lightColour[4];

    evenColour[2] = values->value15 * 256 & 0xff00 | values->value14 & 0xff;
    evenColour[1] = values->value17 * 256 & 0xff00 | values->value16 & 0xff;
    evenColour[0] = values->value19 * 256 & 0xff00 | values->value18 & 0xff;
    lightColour[2] = values->value9 * 256 & 0xff00 | values->value8 & 0xff;
    lightColour[1] = values->value11 * 256 & 0xff00 | values->value10 & 0xff;
    lightColour[0] = values->value13 * 256 & 0xff00 | values->value12 & 0xff;
    *(s16 *)thisPlaceStart = values->value1 * 256 & 0xff00 | values->value0 & 0xff;
    *(s16 *)((char *)thisPlaceStart + 2) = values->value3 * 256 & 0xff00 | values->value2 & 0xff;
    *(s16 *)laterNumbers = values->value5 * 256 & 0xff00 | values->value4 & 0xff;
    *(s16 *)((char *)laterNumbers + 2) = values->value7 * 256 & 0xff00 | values->value6 & 0xff;
    ownPointLight = thisPlaceStart[0];
    lightRestKept = laterNumbers[0];
    if (shineStoreWanted[modelNumber] && path) {
        FillShineColourStore(model, (FieldPointLight *)&ownPointLight, values, modelNumber, path);
        shineStoreWanted[modelNumber] = 0;
    }
    for (part = 0; part < partList->flags; part++) {
        if (*(int *)((char *)partList + part * 12 + 8)) {
            ShineOnModel(model, (FieldPointLight *)&ownPointLight, (int)values, modelNumber, pathPlace, 1);
        }
    }
    return 1;
}
