#include "game.h"

/* @draft 0x00630530 ff7 func_00630530 */
void func_00630530(u8 *arg0, u8 *arg1)
{
    u32 local_20k;
    u8 *local_1Cl;
    int local_18g;
    u32 local_14e;
    int local_10c;
    int local_Ch;
    int local_8g;
    u8 *local_4i;

    local_Ch = 0;
    local_14e = (int)arg0 + *(int *)arg0 + 3;
    arg0 += 4;
    local_1Cl = arg1;
    while (1) {
        if (!local_Ch) {
            local_Ch = 8;
            if ((int)arg0 >= local_14e) {
                break;
            }
            local_8g = *arg0;
            arg0++;
        }
        if (local_8g & 1) {
            if ((int)arg0 >= local_14e) {
                break;
            }
            *arg1 = *arg0;
            arg1++;
            arg0++;
        } else {
            if ((int)arg0 >= local_14e) {
                break;
            }
            local_18g = *arg0;
            arg0++;
            local_10c = *arg0;
            arg0++;
            local_18g |= (local_10c & 0xf0) * 16;
            local_20k = (int)arg1 + (local_10c & 0xf) + 3;
            local_4i = (u8 *)((int)arg1 - ((int)arg1 - (int)local_1Cl - (local_18g - 0xfee) & 0xfff));
            while ((u32)(int)local_4i < (int)local_1Cl) {
                *arg1 = 0;
                arg1++;
                local_4i++;
            }
            while ((int)arg1 < local_20k) {
                *arg1 = *local_4i;
                arg1++;
                local_4i++;
            }
        }
        local_8g >>= 1;
        local_Ch--;
    }
}

/* @draft 0x006306A4 ff7 func_006306A4 */
int func_006306A4(int arg0)
{
    int local_320m;
    int local_31Cm[64];
    int local_21Cl[64];
    int local_11C;
    int unused_118p;
    S_00428FFC_mC *local_114f;
    S_005F42BB_m4 *local_110d;
    int local_10Ch;
    int *local_108c;
    int local_104p;
    int local_100a[64];

    if (D_00CF0918) {
        return 1;
    }
    _splitpath(arg0, (int)&local_320m, (int)local_31Cm, (int)local_100a, (int)local_21Cl);
    local_114f = func_006750F2((char *)(int)local_100a, 1);
    if (local_114f) {
        local_104p = func_00675A0A(local_114f, 1);
        local_110d = func_0065F871(local_104p, "C:\\FF7\\field\\src\\ad_cdr.cpp", 104);
        D_00CF0C44 = func_0065F871(D_00CF0C48, "C:\\FF7\\field\\src\\ad_cdr.cpp", 107);
        if (!D_00CF0C44) {
            return 0;
        }
        func_00675A5E(local_114f, 1, (int)local_110d, local_104p);
        func_00630530((u8 *)local_110d, (u8 *)D_00CF0C44);
        if (local_110d) {
            func_0065F610((int)local_110d, "C:\\FF7\\field\\src\\ad_cdr.cpp", 117);
            local_110d = 0;
        }
    } else {
        return 0;
    }
    local_108c = (int *)((int)D_00CF0C44 + 2);
    local_10Ch = *local_108c;
    for (local_11C = 0; local_11C < local_10Ch; local_11C++) {
        D_00CF0C20[local_11C] = local_108c[local_11C + 1];
    }
    return 1;
}

/* @draft 0x0063083A ff7 func_0063083A */
P_00CB0C98 *func_0063083A(int arg0)
{
    if (!D_00CF0C44) {
        return 0;
    }
    return (P_00CB0C98 *)((int)D_00CF0C44 + D_00CF0C20[arg0] + 4);
}

/* @draft 0x00630860 ff7 func_00630860 */
void func_00630860(void)
{
    if (D_00CF0C44) {
        func_0065F610((int)D_00CF0C44, "C:\\FF7\\field\\src\\ad_cdr.cpp", 149);
        D_00CF0C44 = 0;
    }
}

/* @draft 0x00630890 ff7 func_00630890 */
void func_00630890(void)
{
}

/* @draft 0x00630895 ff7 func_00630895 */
void func_00630895(void)
{
}

/* @draft 0x0063089A ff7 func_0063089A */
void func_0063089A(int arg0, int arg1)
{
}

/* @draft 0x0063089F ff7 func_0063089F */
void func_0063089F(void)
{
}
