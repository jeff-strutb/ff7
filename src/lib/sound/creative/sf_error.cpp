#include "game.h"

/* @draft 0x00741A80 ff7 func_00741A80 */
int func_00741A80(int arg0)
{
    return !(arg0 / 100);
}

/* @draft 0x00741A95 ff7 func_00741A95 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00741A95(char *arg0, int arg1)
{
    u8 local_Cl[12];

    local_Cl[0] = 0;
    D_00DD7D80 = 0;
    strcat((char *)&D_00DD7D80, arg0);
    sprintf((int)local_Cl, (int)D_0095AFF8, arg1);
    strcat((char *)&D_00DD7D80, (char *)(int)local_Cl);
    return (int)&D_00DD7D80;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00741B2C ff7 func_00741B2C */
int func_00741B2C(int arg0)
{
    int local_8a;
    int local_4i;

    local_8a = arg0 / 100 * 100;
    local_4i = arg0 % 100;
    switch ((u32)local_8a) {
    case 0:
        return (int)"Success";
        break;
    case 100:
        if (arg0 < 117) {
            return local_4i * 60 + (int)"Unknown Invalid Error";
            break;
        }
        return func_00741A95("Unknown Invalid Error", arg0);
        break;
    case 200:
        if (arg0 < 206) {
            return local_4i * 60 + (int)"Unknown Contention Error";
            break;
        }
        return func_00741A95("Unknown Contention Error", arg0);
        break;
    case 400:
        if (arg0 < 405) {
            return local_4i * 60 + (int)"Unknown";
            break;
        }
        return func_00741A95("Unknown", arg0);
        break;
    case 900:
        return func_00741A95("Unknown Misc Error", arg0);
        break;
    default:
        return func_00741A95("Unknown Misc Error", arg0);
    }
}
