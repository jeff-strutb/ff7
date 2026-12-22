#include "game.h"

/* @draft 0x006A4090 ff7 func_006A4090 */
void func_006A4090(int arg0, S_00680F57_m8 *arg1, S_006A4090_10 *arg2)
{
    S_00428FFC_mC *local_Cb;
    int local_8;
    int local_4i;

    local_Cb = arg1->f28;
    if (local_Cb) {
        arg2->f00 = 4;
        if (arg1->f0F) {
            local_4i = 0;
            local_8 = 0;
            if (arg0 & 0x8000) {
                arg2->f24 = (int)func_006AE482;
            } else if (arg0 & 0x10000) {
                arg2->f24 = (int)func_006AE226;
            } else {
                arg2->f24 = (int)func_006AE044;
            }
        } else {
            local_4i = 5;
            local_8 = 4;
            if (arg0 & 0x8000) {
                arg2->f24 = (int)func_006AE5C4;
            } else if (arg0 & 0x10000) {
                arg2->f24 = (int)func_006AE367;
            } else {
                arg2->f24 = (int)func_006AE148;
            }
        }
        if (arg1->f08) {
            arg2->f08 = 1;
        } else {
            arg2->f08 = 0;
            local_8++;
        }
        if (*(int *)((char *)local_Cb->f80 + 16)) {
            arg2->f04 = 1;
        } else {
            arg2->f04 = 0;
            local_8 += 2;
        }
        arg2->f0C = D_00909170[arg2->f00 + local_4i];
        arg2->f10 = D_00909198[arg2->f00 + local_4i];
        arg2->f14 = D_009091C0[arg2->f00 + local_4i];
        switch ((int)arg1->f20) {
        case 0:
            if (arg0 & 0x100000) {
                arg2->f18 = D_00909248[local_8];
            } else {
                arg2->f18 = D_00909228[local_8];
            }
            break;
        case 1:
            arg2->f18 = D_00909268[local_8];
            break;
        case 2:
            arg2->f18 = D_00909268[local_8];
            break;
        case 3:
            arg2->f18 = D_00909268[local_8];
            break;
        case 4:
            arg2->f18 = D_009091E8[local_8];
        }
    } else {
        arg2->f00 = arg1->f24;
        if (arg1->f24 == 1) {
            if (arg0 & 1) {
                arg2->f00 = 2;
            }
            if (arg0 & 2) {
                arg2->f00 = 3;
            }
        }
        if (arg1->f0F) {
            local_4i = 0;
        } else {
            local_4i = 5;
        }
        local_8 = arg2->f00;
        arg2->f0C = D_00909170[arg2->f00 + local_4i];
        arg2->f10 = D_00909198[arg2->f00 + local_4i];
        arg2->f14 = D_009091C0[arg2->f00 + local_4i];
        switch ((int)arg1->f20) {
        case 0:
            if (arg0 & 0x4000) {
                arg2->f18 = D_009092D8[local_8 + local_4i];
                if (!arg2->f00) {
                    arg2->f0C = (int)func_006A6655;
                }
            } else {
                arg2->f18 = D_009092B0[local_8 + local_4i];
            }
            break;
        case 1:
            arg2->f18 = D_00909300[local_8 + local_4i];
            break;
        case 2:
            arg2->f18 = D_00909300[local_8 + local_4i];
            break;
        case 3:
            arg2->f18 = D_00909300[local_8 + local_4i];
            break;
        case 4:
            arg2->f18 = D_00909288[local_8 + local_4i];
        }
        arg2->f24 = D_00909378[arg2->f00 + local_4i];
    }
    arg2->f1C = D_00909328[arg2->f00 + local_4i];
    arg2->f20 = D_00909350[arg2->f00 + local_4i];
}

/* @draft 0x006A4444 ff7 func_006A4444 */
void func_006A4444(S_006A462F_8 *arg0, S_006A462F_C *arg1, S_006A462F_10 *arg2, S_006A4444_14 *arg3, S_006A5FD0_14 *arg4)
{
    int local_30k;
    int local_2Ck;
    int *local_28i;
    int local_24g;
    int local_20d;
    int local_1Ch;
    int local_18c;
    int local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_4i = (int)arg4 + 244;
    local_28i = (int *)((int)arg4 + 72);
    local_30k = arg4->f188;
    *local_28i = (int)arg0;
    local_28i[1] = (int)arg1;
    local_28i[2] = (int)arg2;
    local_Cj = arg0->f2C;
    local_14p = arg0->f34;
    local_20d = arg0->f2C;
    local_24g = arg0->f34;
    local_2Ck = 0;
    local_8h = 0;
    if (arg1->f2C < local_Cj) {
        local_Cj = arg1->f2C;
    }
    if (arg1->f2C > local_20d) {
        local_20d = arg1->f2C;
    }
    if (arg2->f2C < local_Cj) {
        local_Cj = arg2->f2C;
    }
    if (arg2->f2C > local_20d) {
        local_20d = arg2->f2C;
    }
    if (arg1->f34 < local_14p) {
        local_14p = arg1->f34;
        local_2Ck = 1;
    }
    if (arg1->f34 > local_24g) {
        local_24g = arg1->f34;
        local_8h = 1;
    }
    if (arg2->f34 < local_14p) {
        local_14p = arg2->f34;
        local_2Ck = 2;
    }
    if (arg2->f34 > local_24g) {
        local_24g = arg2->f34;
        local_8h = 2;
    }
    local_18c = local_20d - local_Cj;
    if (local_18c > 0) {
        local_10a = local_24g - local_14p;
        if (local_10a > 0) {
            local_28i[41] = local_18c;
            ((int (*)(int, int, int))arg3->f0C)(local_4i, local_30k, (int)local_28i);
            func_006A5FD0(local_2Ck, local_8h, local_28i, arg4);
            if (local_28i[3] > 0) {
                local_1Ch = ((int (*)(int, int, int))arg3->f10)(local_30k, (int)local_28i, local_4i);
                ((int (*)(int))arg3->f18)(local_30k);
                if (local_1Ch) {
                    ((int (*)(int, int, int, int))arg3->f14)(local_1Ch, local_30k, (int)local_28i, local_4i);
                    ((int (*)(int))arg3->f18)(local_30k);
                }
            }
        }
    }
}

/* @draft 0x006A462F ff7 func_006A462F */
void func_006A462F(S_006A462F_8 *arg0, S_006A462F_C *arg1, S_006A462F_10 *arg2, S_006A462F_14 *arg3, S_006A5FD0_14 *arg4)
{
    float local_3Cn;
    int local_38g;
    int local_34i;
    int *local_30f;
    int local_2Cj;
    int local_28;
    S_006A462F_m24 *local_24e;
    int local_20b;
    S_006A462F_m1C *local_1Cf;
    int local_18p;
    int local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_1Cf = arg3->f30;
    local_4i = (int)arg4 + 244;
    local_30f = (int *)((int)arg4 + 72);
    local_24e = arg4->f18C;
    local_38g = arg4->f188;
    *local_30f = (int)arg0;
    local_30f[1] = (int)arg1;
    local_30f[2] = (int)arg2;
    switch (local_1Cf->f07) {
    case 0:
        break;
    case 2:
        *(int *)&local_3Cn = local_1Cf->f20;
        local_3Cn *= local_24e->f38;
        arg0->f08 = *(int *)&local_3Cn;
        arg1->f08 = *(int *)&local_3Cn;
        arg2->f08 = *(int *)&local_3Cn;
    }
    local_Cj = arg0->f2C;
    local_14a = arg0->f34;
    local_28 = arg0->f2C;
    local_2Cj = arg0->f34;
    local_34i = 0;
    local_8h = 0;
    if (arg1->f2C < local_Cj) {
        local_Cj = arg1->f2C;
    }
    if (arg1->f2C > local_28) {
        local_28 = arg1->f2C;
    }
    if (arg2->f2C < local_Cj) {
        local_Cj = arg2->f2C;
    }
    if (arg2->f2C > local_28) {
        local_28 = arg2->f2C;
    }
    if (arg1->f34 < local_14a) {
        local_14a = arg1->f34;
        local_34i = 1;
    }
    if (arg1->f34 > local_2Cj) {
        local_2Cj = arg1->f34;
        local_8h = 1;
    }
    if (arg2->f34 < local_14a) {
        local_14a = arg2->f34;
        local_34i = 2;
    }
    if (arg2->f34 > local_2Cj) {
        local_2Cj = arg2->f34;
        local_8h = 2;
    }
    local_18p = local_28 - local_Cj;
    if (local_18p > 0) {
        local_10n = local_2Cj - local_14a;
        if (local_10n > 0) {
            local_30f[41] = local_18p;
            ((int (*)(int, int, int))arg3->f0C)(local_4i, local_38g, (int)local_30f);
            func_006A5FD0(local_34i, local_8h, local_30f, arg4);
            if (local_30f[3] > 0) {
                local_20b = ((int (*)(int, int, int))arg3->f10)(local_38g, (int)local_30f, local_4i);
                ((int (*)(int))arg3->f18)(local_38g);
                if (local_20b) {
                    ((int (*)(int, int, int, int))arg3->f14)(local_20b, local_38g, (int)local_30f, local_4i);
                    ((int (*)(int))arg3->f18)(local_38g);
                }
            }
        }
    }
}
