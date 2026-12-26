#include "game.h"

/* WHAT IT DOES: Tints the parts of a model below the water line, with the values of an effect.
 * HOW: Puts five numbers of 16 bits together from ten bytes and hands them on.
 * Entry: the model, the bytes of the effect: red, green, blue, scale of the water line, flags.
 * Exit: always 1. */
/* @implements 0x0064DB90 ff7 TintModelByHeight */
int TintModelByHeight(ModelScene *model, ModelEffectBytes *values)
{
    s16 blue;
    s16 green;
    s16 red;
    int flags;
    s16 heightScale;

    red = values->value1 * 256 & 0xff00 | values->value0 & 0xff;
    green = values->value3 * 256 & 0xff00 | values->value2 & 0xff;
    blue = values->value5 * 256 & 0xff00 | values->value4 & 0xff;
    heightScale = values->value7 * 256 & 0xff00 | values->value6 & 0xff;
    flags = (s16)(values->value9 * 256 & 0xff00 | values->value8 & 0xff);
    TintModelBelowWater(model, red, green, blue, heightScale, flags);
    return 1;
}
