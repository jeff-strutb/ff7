#include "game.h"

/* WHAT IT DOES: Lights a field model with three lights and an even light that a script gives.
 * HOW: Three bytes are the even light. Nine bytes, times 16, are the colours of the three
 *      lights and fill a matrix with one column for each light; nine numbers of 16 bits are
 *      their directions and fill a matrix with one row for each light. The shifts of both
 *      matrices are 0. Both are turned into floats, and every part of the model is lit with
 *      them. The two are not joined to the one matrix that other sets of lights get before they
 *      are used.
 * Entry: skeleton of the model, 30 bytes of the effect.
 * Exit: always 1; the colours of the model are changed. */
/* @implements 0x0064E730 ff7 LightModelFromThreeLights */
int LightModelFromThreeLights(Skeleton *skeleton, ModelEffectBytes *values)
{
    int lightsAddress;
    int theLights[13];
    u8 evenColour[4];
    int directions[16];
    int lightColours[333];
    s16 turnXY[2];
    s16 one_direction_second[2];
    s16 directionThird[2];
    s16 turnFourth[2];
    s16 turnEnd[4];
    int thisDirectionShift[2];
    s16 colourFirst[2];
    s16 colourSecond[2];
    s16 colourThirdHere[2];
    s16 oneColourFar[2];
    s16 ownColourLast[4];
    int colourMove[2];

    evenColour[2] = values->value0;
    evenColour[1] = values->value1;
    evenColour[0] = values->value2;
    colourFirst[0] = values->value3 * 16;
    colourSecond[1] = values->value4 * 16;
    oneColourFar[0] = values->value5 * 16;
    colourFirst[1] = values->value6 * 16;
    colourThirdHere[0] = values->value7 * 16;
    oneColourFar[1] = values->value8 * 16;
    colourSecond[0] = values->value9 * 16;
    colourThirdHere[1] = values->value10 * 16;
    ownColourLast[0] = values->value11 * 16;
    *(int *)((char *)colourMove + 2) = 0;
    *(int *)((char *)ownColourLast + 6) = *(int *)((char *)colourMove + 2);
    *(int *)((char *)ownColourLast + 2) = *(int *)((char *)ownColourLast + 6);
    PsxMatrixToTransposedFloat((PsxTurnMatrix *)colourFirst, (Matrix4 *)lightColours);
    turnXY[0] = values->value13 * 256 & 0xff00 | values->value12 & 0xff;
    turnXY[1] = values->value15 * 256 & 0xff00 | values->value14 & 0xff;
    one_direction_second[0] = values->value17 * 256 & 0xff00 | values->value16 & 0xff;
    one_direction_second[1] = values->value19 * 256 & 0xff00 | values->value18 & 0xff;
    directionThird[0] = values->value21 * 256 & 0xff00 | values->value20 & 0xff;
    directionThird[1] = values->value23 * 256 & 0xff00 | values->value22 & 0xff;
    turnFourth[0] = values->value25 * 256 & 0xff00 | values->value24 & 0xff;
    turnFourth[1] = values->value27 * 256 & 0xff00 | values->value26 & 0xff;
    turnEnd[0] = values->value29 * 256 & 0xff00 | values->value28 & 0xff;
    *(int *)((char *)thisDirectionShift + 2) = 0;
    *(int *)((char *)turnEnd + 6) = *(int *)((char *)thisDirectionShift + 2);
    *(int *)((char *)turnEnd + 2) = *(int *)((char *)turnEnd + 6);
    PsxMatrixToTransposedFloat((PsxTurnMatrix *)turnXY, (Matrix4 *)directions);
    theLights[0] = 1;
    lightsAddress = (int)theLights;
    ForEachSkeletonPart(lightsAddress, (int)LightModelPart, skeleton);
    return 1;
}
