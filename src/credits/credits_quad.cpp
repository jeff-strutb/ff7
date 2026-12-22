#include "game.h"

/* @draft 0x0079E300 ff7 func_0079E300 */
int func_0079E300(s8 *arg0, int arg1)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = 0;
    while (*arg0 != 127) {
        if (*arg0 > 47) {
            switch (*arg0) {
            case 48:
                return D_00F40A08;
            }
        } else {
            local_8 = *arg0 % 8;
            local_Cb = *arg0 / 8;
            local_4i += D_0098DCB0[local_8 + local_Cb * 8] >> arg1;
        }
        arg0++;
    }
    return local_4i;
}

/* @draft 0x0079E392 ff7 func_0079E392 */
void func_0079E392(int arg0, int arg1, s8 *arg2, int arg3)
{
    S_0079E392_m34 *local_34k;
    S_0079E392_m30 *local_30;
    S_0079E392_m2C *local_2Cl;
    S_0079E392_m28 *local_28f;
    int local_24d;
    float local_20e;
    int local_1Ce;
    float local_18c;
    int local_14a;
    int local_10n;
    int local_Cj;
    float local_8h;
    float local_4i;

    local_10n = 0x3dcccccd;
    local_18c = 0.125f;
    local_20e = 0.15625f;
    while (*arg2 != 127) {
        if (*arg2 > 47) {
            switch (*arg2) {
            case 48:
                arg0 = D_00F40A08 >> 1;
            }
        } else {
            local_1Ce = *arg2 % 8;
            local_24d = *arg2 / 8;
            local_4i = (float)local_1Ce * 0.125f;
            local_8h = (float)local_24d * 0.15625f;
            if (func_0066DC3B(1, (S_00428FFC_mC *)D_00F409DC[0])) {
                local_Cj = arg0 + D_00F40A00;
                local_14a = arg1 + D_00F40A04;
                local_28f = (S_0079E392_m28 *)*(int *)((char *)D_00F409DC[0] + 112);
                local_28f->f00 = (float)local_Cj;
                local_28f->f04 = (float)local_14a;
                local_28f->f08 = local_10n;
                local_28f->f0C = 0x3f800000;
                local_28f->f10 = -0x7f000001;
                local_28f->f14 = -0x1000000;
                local_28f->f18 = *(int *)&local_4i;
                local_28f->f1C = *(int *)&local_8h;
                local_2Cl = (S_0079E392_m2C *)(*(int *)((char *)D_00F409DC[0] + 112) + 32);
                local_2Cl->f00 = (float)local_Cj;
                local_2Cl->f04 = (float)local_14a + 40.0f;
                local_2Cl->f08 = local_10n;
                local_2Cl->f0C = 0x3f800000;
                local_2Cl->f10 = -0x7f000001;
                local_2Cl->f14 = -0x1000000;
                local_2Cl->f18 = *(int *)&local_4i;
                local_2Cl->f1C = local_8h + local_20e;
                local_30 = (S_0079E392_m30 *)(*(int *)((char *)D_00F409DC[0] + 112) + 64);
                local_30->f00 = (float)local_Cj + 32.0f;
                local_30->f04 = (float)local_14a;
                local_30->f08 = local_10n;
                local_30->f0C = 0x3f800000;
                local_30->f10 = -0x7f000001;
                local_30->f14 = -0x1000000;
                local_30->f18 = local_4i + local_18c;
                local_30->f1C = *(int *)&local_8h;
                local_34k = (S_0079E392_m34 *)(*(int *)((char *)D_00F409DC[0] + 112) + 96);
                local_34k->f00 = (float)local_Cj + 32.0f;
                local_34k->f04 = (float)local_14a + 40.0f;
                local_34k->f08 = local_10n;
                local_34k->f0C = 0x3f800000;
                local_34k->f10 = -0x7f000001;
                local_34k->f14 = -0x1000000;
                local_34k->f18 = local_4i + local_18c;
                local_34k->f1C = local_8h + local_20e;
                *(u8 *)*(int *)((char *)D_00F409DC[0] + 120) = arg3;
                *(int *)((char *)D_00F409DC[0] + 124) = arg3;
            }
            arg0 += D_0098DCB0[local_1Ce + local_24d * 8];
        }
        arg2++;
    }
}

/* @draft 0x0079E619 ff7 func_0079E619 */
void func_0079E619(int arg0, int arg1, s8 *arg2, int arg3)
{
    S_0079E619_m34 *local_34k;
    S_0079E619_m30 *local_30;
    S_0079E619_m2C *local_2Cl;
    S_0079E619_m28 *local_28f;
    int local_24d;
    float local_20e;
    int local_1Ce;
    float local_18c;
    int local_14a;
    int local_10n;
    int local_Cj;
    float local_8h;
    float local_4i;

    local_10n = 0x3dcccccd;
    local_18c = 0.125f;
    local_20e = 0.15625f;
    while (*arg2 != 127) {
        if (*arg2 > 47) {
            switch (*arg2) {
            case 48:
                arg0 = D_00F40A08 >> 1;
            }
        } else {
            local_1Ce = *arg2 % 8;
            local_24d = *arg2 / 8;
            local_4i = (float)local_1Ce * 0.125f;
            local_8h = (float)local_24d * 0.15625f;
            if (func_0066DC3B(1, D_00F409E4)) {
                local_Cj = arg0 + D_00F40A00;
                local_14a = arg1 + D_00F40A04;
                local_28f = (S_0079E619_m28 *)D_00F409E4->f70;
                local_28f->f00 = (float)local_Cj;
                local_28f->f04 = (float)local_14a;
                local_28f->f08 = local_10n;
                local_28f->f0C = 0x3f800000;
                local_28f->f10 = -0x7f000001;
                local_28f->f14 = -0x1000000;
                local_28f->f18 = *(int *)&local_4i;
                local_28f->f1C = *(int *)&local_8h;
                local_2Cl = (S_0079E619_m2C *)((int)D_00F409E4->f70 + 32);
                local_2Cl->f00 = (float)local_Cj;
                local_2Cl->f04 = (float)local_14a + 40.0f;
                local_2Cl->f08 = local_10n;
                local_2Cl->f0C = 0x3f800000;
                local_2Cl->f10 = -0x7f000001;
                local_2Cl->f14 = -0x1000000;
                local_2Cl->f18 = *(int *)&local_4i;
                local_2Cl->f1C = local_8h + local_20e;
                local_30 = (S_0079E619_m30 *)((int)D_00F409E4->f70 + 64);
                local_30->f00 = (float)local_Cj + 32.0f;
                local_30->f04 = (float)local_14a;
                local_30->f08 = local_10n;
                local_30->f0C = 0x3f800000;
                local_30->f10 = -0x7f000001;
                local_30->f14 = -0x1000000;
                local_30->f18 = local_4i + local_18c;
                local_30->f1C = *(int *)&local_8h;
                local_34k = (S_0079E619_m34 *)((int)D_00F409E4->f70 + 96);
                local_34k->f00 = (float)local_Cj + 32.0f;
                local_34k->f04 = (float)local_14a + 40.0f;
                local_34k->f08 = local_10n;
                local_34k->f0C = 0x3f800000;
                local_34k->f10 = -0x7f000001;
                local_34k->f14 = -0x1000000;
                local_34k->f18 = local_4i + local_18c;
                local_34k->f1C = local_8h + local_20e;
                *D_00F409E4->f78 = arg3;
                D_00F409E4->f7C = (S_00428FFC_mC *)arg3;
            }
            arg0 += D_0098DCB0[local_1Ce + local_24d * 8];
        }
        arg2++;
    }
}

/* @draft 0x0079E8A0 ff7 func_0079E8A0 */
void func_0079E8A0(int arg0, int arg1, s8 *arg2, int arg3)
{
    S_0079E8A0_m34 *local_34k;
    S_0079E8A0_m30 *local_30;
    S_0079E8A0_m2C *local_2Cl;
    S_0079E8A0_m28 *local_28f;
    int local_24d;
    float local_20e;
    int local_1Ce;
    float local_18c;
    int local_14a;
    int local_10n;
    int local_Cj;
    float local_8h;
    float local_4i;

    local_10n = 0x3dcccccd;
    local_18c = 0.125f;
    local_20e = 0.15625f;
    while (*arg2 != 127) {
        if (*arg2 > 47) {
            switch (*arg2) {
            case 48:
                arg0 = D_00F40A08 >> 1;
            }
        } else {
            local_1Ce = *arg2 % 8;
            local_24d = *arg2 / 8;
            local_4i = (float)local_1Ce * 0.125f;
            local_8h = (float)local_24d * 0.15625f;
            if (func_0066DC3B(1, D_00F409E0)) {
                local_Cj = arg0 + D_00F40A00;
                local_14a = arg1 + D_00F40A04;
                local_28f = (S_0079E8A0_m28 *)D_00F409E0->f70;
                local_28f->f00 = (float)local_Cj;
                local_28f->f04 = (float)local_14a;
                local_28f->f08 = local_10n;
                local_28f->f0C = 0x3f800000;
                local_28f->f10 = -0x7f000001;
                local_28f->f14 = -0x1000000;
                local_28f->f18 = *(int *)&local_4i;
                local_28f->f1C = *(int *)&local_8h;
                local_2Cl = (S_0079E8A0_m2C *)((int)D_00F409E0->f70 + 32);
                local_2Cl->f00 = (float)local_Cj;
                local_2Cl->f04 = (float)local_14a + 40.0f;
                local_2Cl->f08 = local_10n;
                local_2Cl->f0C = 0x3f800000;
                local_2Cl->f10 = -0x7f000001;
                local_2Cl->f14 = -0x1000000;
                local_2Cl->f18 = *(int *)&local_4i;
                local_2Cl->f1C = local_8h + local_20e;
                local_30 = (S_0079E8A0_m30 *)((int)D_00F409E0->f70 + 64);
                local_30->f00 = (float)local_Cj + 32.0f;
                local_30->f04 = (float)local_14a;
                local_30->f08 = local_10n;
                local_30->f0C = 0x3f800000;
                local_30->f10 = -0x7f000001;
                local_30->f14 = -0x1000000;
                local_30->f18 = local_4i + local_18c;
                local_30->f1C = *(int *)&local_8h;
                local_34k = (S_0079E8A0_m34 *)((int)D_00F409E0->f70 + 96);
                local_34k->f00 = (float)local_Cj + 32.0f;
                local_34k->f04 = (float)local_14a + 40.0f;
                local_34k->f08 = local_10n;
                local_34k->f0C = 0x3f800000;
                local_34k->f10 = -0x7f000001;
                local_34k->f14 = -0x1000000;
                local_34k->f18 = local_4i + local_18c;
                local_34k->f1C = local_8h + local_20e;
                *D_00F409E0->f78 = arg3;
                D_00F409E0->f7C = (S_00428FFC_mC *)arg3;
            }
            arg0 += D_0098DCB0[local_1Ce + local_24d * 8];
        }
        arg2++;
    }
}

/* @draft 0x0079EB27 ff7 func_0079EB27 */
void func_0079EB27(int arg0, int arg1, s8 *arg2, int arg3)
{
    S_0079EB27_m34 *local_34k;
    S_0079EB27_m30 *local_30;
    S_0079EB27_m2C *local_2Cl;
    S_0079F804_m28 *local_28f;
    int local_24d;
    float local_20e;
    int local_1Ce;
    float local_18c;
    int local_14a;
    int local_10n;
    int local_Cj;
    float local_8h;
    float local_4i;

    local_10n = 0x3dcccccd;
    local_18c = 0.0625f;
    local_20e = 0.078125f;
    while (*arg2 != 127) {
        if (*arg2 > 47) {
            switch (*arg2) {
            case 48:
                arg0 = D_00F40A08 >> 1;
            }
        } else {
            local_1Ce = *arg2 % 8;
            local_24d = *arg2 / 8;
            local_4i = (float)local_1Ce * 0.0625f;
            local_8h = (float)local_24d * 0.078125f;
            if (func_0066DC3B(1, D_00F409E8)) {
                local_Cj = arg0 + D_00F40A00;
                local_14a = arg1 + D_00F40A04;
                local_28f = (S_0079F804_m28 *)D_00F409E8->f70;
                local_28f->f00 = (float)local_Cj;
                local_28f->f04 = (float)local_14a;
                local_28f->f08 = local_10n;
                local_28f->f0C = 0x3f800000;
                local_28f->f10 = -0x7f000001;
                local_28f->f14 = -0x1000000;
                local_28f->f18 = *(int *)&local_4i;
                local_28f->f1C = *(int *)&local_8h;
                local_2Cl = (S_0079EB27_m2C *)((int)D_00F409E8->f70 + 32);
                local_2Cl->f00 = (float)local_Cj;
                local_2Cl->f04 = (float)local_14a + 20.0f;
                local_2Cl->f08 = local_10n;
                local_2Cl->f0C = 0x3f800000;
                local_2Cl->f10 = -0x7f000001;
                local_2Cl->f14 = -0x1000000;
                local_2Cl->f18 = *(int *)&local_4i;
                local_2Cl->f1C = local_8h + local_20e;
                local_30 = (S_0079EB27_m30 *)((int)D_00F409E8->f70 + 64);
                local_30->f00 = (float)local_Cj + 16.0f;
                local_30->f04 = (float)local_14a;
                local_30->f08 = local_10n;
                local_30->f0C = 0x3f800000;
                local_30->f10 = -0x7f000001;
                local_30->f14 = -0x1000000;
                local_30->f18 = local_4i + local_18c;
                local_30->f1C = *(int *)&local_8h;
                local_34k = (S_0079EB27_m34 *)((int)D_00F409E8->f70 + 96);
                local_34k->f00 = (float)local_Cj + 16.0f;
                local_34k->f04 = (float)local_14a + 20.0f;
                local_34k->f08 = local_10n;
                local_34k->f0C = 0x3f800000;
                local_34k->f10 = -0x7f000001;
                local_34k->f14 = -0x1000000;
                local_34k->f18 = local_4i + local_18c;
                local_34k->f1C = local_8h + local_20e;
                *D_00F409E8->f78 = arg3;
                D_00F409E8->f7C = (S_00428FFC_mC *)arg3;
            }
            arg0 += D_0098DCB0[local_1Ce + local_24d * 8] >> 1;
        }
        arg2++;
    }
}

/* @draft 0x0079EDB2 ff7 func_0079EDB2 */
void func_0079EDB2(int arg0, int arg1, s8 *arg2, int arg3)
{
    S_0079EDB2_m34 *local_34k;
    S_0079EDB2_m30 *local_30;
    S_0079EDB2_m2C *local_2Cl;
    S_0079F804_m28 *local_28f;
    int local_24d;
    float local_20e;
    int local_1Ce;
    float local_18c;
    int local_14a;
    int local_10n;
    int local_Cj;
    float local_8h;
    float local_4i;

    local_10n = 0x3dcccccd;
    local_18c = 0.0625f;
    local_20e = 0.078125f;
    while (*arg2 != 127) {
        if (*arg2 > 47) {
            switch (*arg2) {
            case 48:
                arg0 = D_00F40A08 >> 1;
            }
        } else {
            local_1Ce = *arg2 % 8;
            local_24d = *arg2 / 8;
            local_4i = (float)local_1Ce * 0.0625f;
            local_8h = (float)local_24d * 0.078125f + 0.5f;
            if (func_0066DC3B(1, D_00F409E8)) {
                local_Cj = arg0 + D_00F40A00;
                local_14a = arg1 + D_00F40A04;
                local_28f = (S_0079F804_m28 *)D_00F409E8->f70;
                local_28f->f00 = (float)local_Cj;
                local_28f->f04 = (float)local_14a;
                local_28f->f08 = local_10n;
                local_28f->f0C = 0x3f800000;
                local_28f->f10 = -0x7f000001;
                local_28f->f14 = -0x1000000;
                local_28f->f18 = *(int *)&local_4i;
                local_28f->f1C = *(int *)&local_8h;
                local_2Cl = (S_0079EDB2_m2C *)((int)D_00F409E8->f70 + 32);
                local_2Cl->f00 = (float)local_Cj;
                local_2Cl->f04 = (float)local_14a + 20.0f;
                local_2Cl->f08 = local_10n;
                local_2Cl->f0C = 0x3f800000;
                local_2Cl->f10 = -0x7f000001;
                local_2Cl->f14 = -0x1000000;
                local_2Cl->f18 = *(int *)&local_4i;
                local_2Cl->f1C = local_8h + local_20e;
                local_30 = (S_0079EDB2_m30 *)((int)D_00F409E8->f70 + 64);
                local_30->f00 = (float)local_Cj + 16.0f;
                local_30->f04 = (float)local_14a;
                local_30->f08 = local_10n;
                local_30->f0C = 0x3f800000;
                local_30->f10 = -0x7f000001;
                local_30->f14 = -0x1000000;
                local_30->f18 = local_4i + local_18c;
                local_30->f1C = *(int *)&local_8h;
                local_34k = (S_0079EDB2_m34 *)((int)D_00F409E8->f70 + 96);
                local_34k->f00 = (float)local_Cj + 16.0f;
                local_34k->f04 = (float)local_14a + 20.0f;
                local_34k->f08 = local_10n;
                local_34k->f0C = 0x3f800000;
                local_34k->f10 = -0x7f000001;
                local_34k->f14 = -0x1000000;
                local_34k->f18 = local_4i + local_18c;
                local_34k->f1C = local_8h + local_20e;
                *D_00F409E8->f78 = arg3;
                D_00F409E8->f7C = (S_00428FFC_mC *)arg3;
            }
            arg0 += D_0098DCB0[local_1Ce + local_24d * 8] >> 1;
        }
        arg2++;
    }
}

/* @draft 0x0079F043 ff7 func_0079F043 */
void func_0079F043(int arg0, int arg1, s8 *arg2, int arg3)
{
    S_0079F043_m34 *local_34k;
    S_0079F043_m30 *local_30;
    S_0079F043_m2C *local_2Cl;
    S_0079F804_m28 *local_28f;
    int local_24d;
    float local_20e;
    int local_1Ce;
    float local_18c;
    int local_14a;
    int local_10n;
    int local_Cj;
    float local_8h;
    float local_4i;

    local_10n = 0x3dcccccd;
    local_18c = 0.0625f;
    local_20e = 0.078125f;
    while (*arg2 != 127) {
        if (*arg2 > 47) {
            switch (*arg2) {
            case 48:
                arg0 = D_00F40A08 >> 1;
            }
        } else {
            local_1Ce = *arg2 % 8;
            local_24d = *arg2 / 8;
            local_4i = (float)local_1Ce * 0.0625f + 0.5f;
            local_8h = (float)local_24d * 0.078125f;
            if (func_0066DC3B(1, D_00F409E8)) {
                local_Cj = arg0 + D_00F40A00;
                local_14a = arg1 + D_00F40A04;
                local_28f = (S_0079F804_m28 *)D_00F409E8->f70;
                local_28f->f00 = (float)local_Cj;
                local_28f->f04 = (float)local_14a;
                local_28f->f08 = local_10n;
                local_28f->f0C = 0x3f800000;
                local_28f->f10 = -0x7f000001;
                local_28f->f14 = -0x1000000;
                local_28f->f18 = *(int *)&local_4i;
                local_28f->f1C = *(int *)&local_8h;
                local_2Cl = (S_0079F043_m2C *)((int)D_00F409E8->f70 + 32);
                local_2Cl->f00 = (float)local_Cj;
                local_2Cl->f04 = (float)local_14a + 20.0f;
                local_2Cl->f08 = local_10n;
                local_2Cl->f0C = 0x3f800000;
                local_2Cl->f10 = -0x7f000001;
                local_2Cl->f14 = -0x1000000;
                local_2Cl->f18 = *(int *)&local_4i;
                local_2Cl->f1C = local_8h + local_20e;
                local_30 = (S_0079F043_m30 *)((int)D_00F409E8->f70 + 64);
                local_30->f00 = (float)local_Cj + 16.0f;
                local_30->f04 = (float)local_14a;
                local_30->f08 = local_10n;
                local_30->f0C = 0x3f800000;
                local_30->f10 = -0x7f000001;
                local_30->f14 = -0x1000000;
                local_30->f18 = local_4i + local_18c;
                local_30->f1C = *(int *)&local_8h;
                local_34k = (S_0079F043_m34 *)((int)D_00F409E8->f70 + 96);
                local_34k->f00 = (float)local_Cj + 16.0f;
                local_34k->f04 = (float)local_14a + 20.0f;
                local_34k->f08 = local_10n;
                local_34k->f0C = 0x3f800000;
                local_34k->f10 = -0x7f000001;
                local_34k->f14 = -0x1000000;
                local_34k->f18 = local_4i + local_18c;
                local_34k->f1C = local_8h + local_20e;
                *D_00F409E8->f78 = arg3;
                D_00F409E8->f7C = (S_00428FFC_mC *)arg3;
            }
            arg0 += D_0098DCB0[local_1Ce + local_24d * 8] >> 1;
        }
        arg2++;
    }
}

/* @draft 0x0079F2D4 ff7 func_0079F2D4 */
void func_0079F2D4(int arg0, int arg1, s8 *arg2, int arg3)
{
    S_0079F2D4_m34 *local_34k;
    S_0079F2D4_m30 *local_30;
    S_0079F2D4_m2C *local_2Cl;
    S_0079F804_m28 *local_28f;
    int local_24d;
    float local_20e;
    int local_1Ce;
    float local_18c;
    int local_14a;
    int local_10n;
    int local_Cj;
    float local_8h;
    float local_4i;

    local_10n = 0x3dcccccd;
    local_18c = 0.03125f;
    local_20e = 0.0390625f;
    while (*arg2 != 127) {
        if (*arg2 > 47) {
            switch (*arg2) {
            case 48:
                arg0 = D_00F40A08 >> 1;
            }
        } else {
            local_1Ce = *arg2 % 8;
            local_24d = *arg2 / 8;
            local_4i = (float)local_1Ce * 0.03125f + 0.5f;
            local_8h = (float)local_24d * 0.0390625f + 0.5f;
            if (func_0066DC3B(1, D_00F409E8)) {
                local_Cj = arg0 + D_00F40A00;
                local_14a = arg1 + D_00F40A04;
                local_28f = (S_0079F804_m28 *)D_00F409E8->f70;
                local_28f->f00 = (float)local_Cj;
                local_28f->f04 = (float)local_14a;
                local_28f->f08 = local_10n;
                local_28f->f0C = 0x3f800000;
                local_28f->f10 = -0x7f000001;
                local_28f->f14 = -0x1000000;
                local_28f->f18 = *(int *)&local_4i;
                local_28f->f1C = *(int *)&local_8h;
                local_2Cl = (S_0079F2D4_m2C *)((int)D_00F409E8->f70 + 32);
                local_2Cl->f00 = (float)local_Cj;
                local_2Cl->f04 = (float)local_14a + 10.0f;
                local_2Cl->f08 = local_10n;
                local_2Cl->f0C = 0x3f800000;
                local_2Cl->f10 = -0x7f000001;
                local_2Cl->f14 = -0x1000000;
                local_2Cl->f18 = *(int *)&local_4i;
                local_2Cl->f1C = local_8h + local_20e;
                local_30 = (S_0079F2D4_m30 *)((int)D_00F409E8->f70 + 64);
                local_30->f00 = (float)local_Cj + 8.0f;
                local_30->f04 = (float)local_14a;
                local_30->f08 = local_10n;
                local_30->f0C = 0x3f800000;
                local_30->f10 = -0x7f000001;
                local_30->f14 = -0x1000000;
                local_30->f18 = local_4i + local_18c;
                local_30->f1C = *(int *)&local_8h;
                local_34k = (S_0079F2D4_m34 *)((int)D_00F409E8->f70 + 96);
                local_34k->f00 = (float)local_Cj + 8.0f;
                local_34k->f04 = (float)local_14a + 10.0f;
                local_34k->f08 = local_10n;
                local_34k->f0C = 0x3f800000;
                local_34k->f10 = -0x7f000001;
                local_34k->f14 = -0x1000000;
                local_34k->f18 = local_4i + local_18c;
                local_34k->f1C = local_8h + local_20e;
                *D_00F409E8->f78 = arg3;
                D_00F409E8->f7C = (S_00428FFC_mC *)arg3;
            }
            arg0 += D_0098DCB0[local_1Ce + local_24d * 8] >> 2;
        }
        arg2++;
    }
}

/* @draft 0x0079F56C ff7 func_0079F56C */
void func_0079F56C(int arg0, int arg1, s8 *arg2, int arg3)
{
    S_0079F56C_m34 *local_34k;
    S_0079F56C_m30 *local_30;
    S_0079F56C_m2C *local_2Cl;
    S_0079F804_m28 *local_28f;
    int local_24d;
    float local_20e;
    int local_1Ce;
    float local_18c;
    int local_14a;
    int local_10n;
    int local_Cj;
    float local_8h;
    float local_4i;

    local_10n = 0x3dcccccd;
    local_18c = 0.03125f;
    local_20e = 0.0390625f;
    while (*arg2 != 127) {
        if (*arg2 > 47) {
            switch (*arg2) {
            case 48:
                arg0 = D_00F40A08 >> 1;
            }
        } else {
            local_1Ce = *arg2 % 8;
            local_24d = *arg2 / 8;
            local_4i = (float)local_1Ce * 0.03125f + 0.5f;
            local_8h = (float)local_24d * 0.0390625f + 0.75f;
            if (func_0066DC3B(1, D_00F409E8)) {
                local_Cj = arg0 + D_00F40A00;
                local_14a = arg1 + D_00F40A04;
                local_28f = (S_0079F804_m28 *)D_00F409E8->f70;
                local_28f->f00 = (float)local_Cj;
                local_28f->f04 = (float)local_14a;
                local_28f->f08 = local_10n;
                local_28f->f0C = 0x3f800000;
                local_28f->f10 = -0x7f000001;
                local_28f->f14 = -0x1000000;
                local_28f->f18 = *(int *)&local_4i;
                local_28f->f1C = *(int *)&local_8h;
                local_2Cl = (S_0079F56C_m2C *)((int)D_00F409E8->f70 + 32);
                local_2Cl->f00 = (float)local_Cj;
                local_2Cl->f04 = (float)local_14a + 10.0f;
                local_2Cl->f08 = local_10n;
                local_2Cl->f0C = 0x3f800000;
                local_2Cl->f10 = -0x7f000001;
                local_2Cl->f14 = -0x1000000;
                local_2Cl->f18 = *(int *)&local_4i;
                local_2Cl->f1C = local_8h + local_20e;
                local_30 = (S_0079F56C_m30 *)((int)D_00F409E8->f70 + 64);
                local_30->f00 = (float)local_Cj + 8.0f;
                local_30->f04 = (float)local_14a;
                local_30->f08 = local_10n;
                local_30->f0C = 0x3f800000;
                local_30->f10 = -0x7f000001;
                local_30->f14 = -0x1000000;
                local_30->f18 = local_4i + local_18c;
                local_30->f1C = *(int *)&local_8h;
                local_34k = (S_0079F56C_m34 *)((int)D_00F409E8->f70 + 96);
                local_34k->f00 = (float)local_Cj + 8.0f;
                local_34k->f04 = (float)local_14a + 10.0f;
                local_34k->f08 = local_10n;
                local_34k->f0C = 0x3f800000;
                local_34k->f10 = -0x7f000001;
                local_34k->f14 = -0x1000000;
                local_34k->f18 = local_4i + local_18c;
                local_34k->f1C = local_8h + local_20e;
                *D_00F409E8->f78 = arg3;
                D_00F409E8->f7C = (S_00428FFC_mC *)arg3;
            }
            arg0 += D_0098DCB0[local_1Ce + local_24d * 8] >> 2;
        }
        arg2++;
    }
}

/* @draft 0x0079F804 ff7 func_0079F804 */
void func_0079F804(int arg0, int arg1, s8 *arg2, int arg3)
{
    S_0079F804_m34 *local_34k;
    S_0079F804_m30 *local_30;
    S_0079F804_m2C *local_2Cl;
    S_0079F804_m28 *local_28f;
    int local_24d;
    float local_20e;
    int local_1Ce;
    float local_18c;
    int local_14a;
    int local_10n;
    int local_Cj;
    float local_8h;
    float local_4i;

    local_10n = 0x3dcccccd;
    local_18c = 0.03125f;
    local_20e = 0.0390625f;
    while (*arg2 != 127) {
        if (*arg2 > 47) {
            switch (*arg2) {
            case 48:
                arg0 = D_00F40A08 >> 1;
            }
        } else {
            local_1Ce = *arg2 % 8;
            local_24d = *arg2 / 8;
            local_4i = (float)local_1Ce * 0.03125f + 0.75f;
            local_8h = (float)local_24d * 0.0390625f + 0.5f;
            if (func_0066DC3B(1, D_00F409E8)) {
                local_Cj = arg0 + D_00F40A00;
                local_14a = arg1 + D_00F40A04;
                local_28f = (S_0079F804_m28 *)D_00F409E8->f70;
                local_28f->f00 = (float)local_Cj;
                local_28f->f04 = (float)local_14a;
                local_28f->f08 = local_10n;
                local_28f->f0C = 0x3f800000;
                local_28f->f10 = -0x7f000001;
                local_28f->f14 = -0x1000000;
                local_28f->f18 = *(int *)&local_4i;
                local_28f->f1C = *(int *)&local_8h;
                local_2Cl = (S_0079F804_m2C *)((int)D_00F409E8->f70 + 32);
                local_2Cl->f00 = (float)local_Cj;
                local_2Cl->f04 = (float)local_14a + 10.0f;
                local_2Cl->f08 = local_10n;
                local_2Cl->f0C = 0x3f800000;
                local_2Cl->f10 = -0x7f000001;
                local_2Cl->f14 = -0x1000000;
                local_2Cl->f18 = *(int *)&local_4i;
                local_2Cl->f1C = local_8h + local_20e;
                local_30 = (S_0079F804_m30 *)((int)D_00F409E8->f70 + 64);
                local_30->f00 = (float)local_Cj + 8.0f;
                local_30->f04 = (float)local_14a;
                local_30->f08 = local_10n;
                local_30->f0C = 0x3f800000;
                local_30->f10 = -0x7f000001;
                local_30->f14 = -0x1000000;
                local_30->f18 = local_4i + local_18c;
                local_30->f1C = *(int *)&local_8h;
                local_34k = (S_0079F804_m34 *)((int)D_00F409E8->f70 + 96);
                local_34k->f00 = (float)local_Cj + 8.0f;
                local_34k->f04 = (float)local_14a + 10.0f;
                local_34k->f08 = local_10n;
                local_34k->f0C = 0x3f800000;
                local_34k->f10 = -0x7f000001;
                local_34k->f14 = -0x1000000;
                local_34k->f18 = local_4i + local_18c;
                local_34k->f1C = local_8h + local_20e;
                *D_00F409E8->f78 = arg3;
                D_00F409E8->f7C = (S_00428FFC_mC *)arg3;
            }
            arg0 += D_0098DCB0[local_1Ce + local_24d * 8] >> 2;
        }
        arg2++;
    }
}
