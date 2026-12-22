#include "game.h"

/* @draft 0x0041D000 ff7 func_0041D000 */
int func_0041D000(S_006EBCC3_10 *arg0, S_006EBCC3_10 *arg1, u16 *arg2)
{
    u8 local_18;
    u8 local_14g;
    u8 local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    local_8g = 0;
    local_Cg = 0;
    local_4i = 0;
    while (1) {
        local_10e = *(u8 *)((char *)arg1 + local_8g);
        local_8g++;
        *(u8 *)((char *)arg0 + local_Cg) = local_10e;
        local_Cg++;
        if (local_10e == 255) {
            break;
        }
        if (local_10e == 249) {
            *(u8 *)((char *)arg0 + local_Cg) = *(u8 *)((char *)arg1 + local_8g);
            local_Cg++;
            local_8g++;
        } else if (local_10e >= 234 && local_10e < 242) {
            local_14g = *(u8 *)((char *)arg1 + local_8g);
            local_8g++;
            local_18 = *(u8 *)((char *)arg1 + local_8g);
            local_8g++;
            if (local_14g == 255 && local_18 == 255) {
                local_14g = arg2[local_4i] >> 8 & 0xff;
                local_18 = arg2[local_4i] & 0xff;
                local_4i++;
            }
            *(u8 *)((char *)arg0 + local_Cg) = local_14g;
            local_Cg++;
            *(u8 *)((char *)arg0 + local_Cg) = local_18;
            local_Cg++;
        }
    }
    return local_Cg;
}

/* @draft 0x0041D17A ff7 func_0041D17A */
int func_0041D17A(S_006EBCC3_10 *arg0, u16 *arg1)
{
    int local_10Cp;
    int local_108i;
    u8 local_104e[256];
    int local_4i;

    local_4i = func_0041D000((S_006EBCC3_10 *)(int)local_104e, arg0, arg1);
    if (D_0099F110 + local_4i > 0x800) {
        D_0099F110 = 0;
    }
    local_108i = D_0099F114;
    D_0099F114++;
    D_0099F090[local_108i] = D_0099F110;
    D_0099F114 &= 0x3f;
    for (local_10Cp = 0; local_10Cp < local_4i; local_10Cp++) {
        *(u8 *)((char *)D_0099E890 + D_0099F110 + local_10Cp) = local_104e[local_10Cp];
    }
    D_0099F110 += local_4i;
    return local_108i;
}
