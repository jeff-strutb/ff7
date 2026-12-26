#include "game.h"

/* WHAT IT DOES: Tells whether an answer of the sound font manager means success.
 * HOW: Everything below 100 counts as success. Nothing in the program calls it.
 * Entry: the answer.
 * Exit: returns 1 for success, 0 for an error. */
/* @implements 0x00741A80 ff7 IsSoundFontSuccess */
int IsSoundFontSuccess(int errorCode)
{
    return !(errorCode / 100);
}

/* WHAT IT DOES: Joins an error text and the number of the error.
 * HOW: Puts the number in brackets behind the text. The text stays only until the next call.
 * Entry: the text, the number.
 * Exit: returns the joined text. */
/* @implements 0x00741A95 ff7 MakeSoundFontErrorText */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int MakeSoundFontErrorText(char *errorName, int errorCode)
{
    u8 numberText[12];

    numberText[0] = 0;
    soundFontErrorText = 0;
    strcat((char *)&soundFontErrorText, errorName);
    sprintf((int)numberText, (int)soundFontErrorNumberFormat, errorCode);
    strcat((char *)&soundFontErrorText, (const char *)numberText);
    return (int)&soundFontErrorText;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Returns the text for a sound font manager's error.
 * HOW: The hundreds of the number are the kind of the error: 100 something invalid, 200 a
 *      conflict, 400 not known, 900 other. The texts of a kind lie 60 bytes apart. A number
 *      without a text gets the first text of its kind with the number behind it.
 * Entry: the number of the error.
 * Exit: returns the text. */
/* @implements 0x00741B2C ff7 GetSoundFontErrorText */
int GetSoundFontErrorText(int errorCode)
{
    int errorKind;
    int errorIndex;

    errorKind = errorCode / 100 * 100;
    errorIndex = errorCode % 100;
    switch ((u32)errorKind) {
    case 0:
        return (int)"Success";
        break;
    case 100:
        if (errorCode < 117) {
            return errorIndex * 60 + (int)("Unknown Invalid Error");
            break;
        }
        return MakeSoundFontErrorText("Unknown Invalid Error", errorCode);
        break;
    case 200:
        if (errorCode < 206) {
            return errorIndex * 60 + (int)("Unknown Contention Error");
            break;
        }
        return MakeSoundFontErrorText("Unknown Contention Error", errorCode);
        break;
    case 400:
        if (errorCode < 405) {
            return errorIndex * 60 + (int)("Unknown");
            break;
        }
        return MakeSoundFontErrorText("Unknown", errorCode);
        break;
    case 900:
        return MakeSoundFontErrorText("Unknown Misc Error", errorCode);
        break;
    default:
        return MakeSoundFontErrorText("Unknown Misc Error", errorCode);
    }
}
