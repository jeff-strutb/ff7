#include "game.h"

/* @draft 0x005B0250 ff7 func_005B0250 */
void func_005B0250(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BD1A68) {
        local_E4o = 9;
        local_4i = (S_00428FFC_mC *)D_008EA818;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SUMMON/riva", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BD1A68, local_18e);
        func_0073F54D(D_008E96E8);
    }
}

/* @draft 0x005B02F1 ff7 func_005B02F1 */
void func_005B02F1(int arg0, S_005B02F1_C *arg1)
{
    S_005B02F1_mC *local_Cb;
    int local_8;
    float local_4i;

    local_4i = 0.5f;
    local_8 = D_008F20D0[D_00BD1A78];
    local_Cb = (S_005B02F1_mC *)(local_8 + arg0 * 8);
    D_008F20F0[arg0].f00 = (int)(((float)local_Cb->f00 - arg1->f00) * local_4i);
    D_008F20F0[arg0].f02 = (int)(((float)local_Cb->f02 - arg1->f04) * local_4i);
    D_008F20F0[arg0].f04 = (int)(((float)local_Cb->f04 - arg1->f08) * local_4i);
}

/* @draft 0x005B0395 ff7 func_005B0395 */
void func_005B0395(int arg0, S_005B0395_C *arg1, S_005B0395_10 *arg2)
{
    arg2->f00 = (float)D_008F20F0[arg0].f00 + arg1->f00;
    arg2->f04 = (float)D_008F20F0[arg0].f02 + arg1->f04;
    arg2->f08 = (float)D_008F20F0[arg0].f04 + arg1->f08;
}

/* @draft 0x005B03FB ff7 func_005B03FB */
int func_005B03FB(int arg0, int arg1)
{
    P_00824EA0 *local_4i;

    D_00BEC990 = (S_0044246C_m50 *)func_00666D07();
    D_00BD1A74 = 0;
    D_00BD1A72 = D_00BD1A74;
    D_00BD1A70 = D_00BD1A72;
    func_005B0250();
    local_4i = func_00688905(4, D_00BD1A68);
    if (local_4i) {
        D_00BD1A78 = 0;
        func_006735AA((int)func_005B02F1, local_4i->f04);
        func_006735AA((int)func_005B0395, local_4i->f04);
    }
    local_4i = func_00688905(5, D_00BD1A68);
    if (local_4i) {
        D_00BD1A78 = 0;
        func_006735AA((int)func_005B0395, local_4i->f04);
    }
    func_005B04CB(arg0, arg1);
    return 0;
}

/* @draft 0x005B04CB ff7 func_005B04CB */
void func_005B04CB(int arg0, int arg1)
{
    S_005B04CB_m10 *local_10i;
    int local_Cd;
    s16 local_8e;
    int unused_4m;

    D_00BCEA42 = 0;
    D_00BCEA46 = 0;
    func_005BFE39(D_00BCEA28 = arg0, (S_005BFE39_C *)(int)&local_Cd);
    if (local_8e > D_00BD2828[arg1].f16A) {
        D_00BCEA4A = local_8e - 0x1388;
    } else {
        D_00BD1A72 = 0x800;
        D_00BCEA4A = local_8e + 0x1388;
    }
    func_00662598((P_009E5084 *)&D_00BD1A70, (S_005D2B8F_C *)D_00BCEA30);
    D_00BCEA28 = arg0;
    D_00BCF950 = arg1;
    D_00BCEA20 = (P_00BCEA20 *)(D_00BCF950 * 0x1aec + (int)&D_00BD2828[0].f00);
    D_00BCF958 = 3;
    D_00BCE9E4 = D_00BCF958 * 0x1aec + (int)&D_00BD2828[0].f00;
    local_10i = (S_005B04CB_m10 *)(func_005BEBC0((int)func_005B16E5) * 32 + (int)&D_00BECDC8[0].f00);
    local_10i->f04 = 0;
    local_10i->f06 = 0xf830;
    local_10i->f08 = 0;
    local_10i->f1C = D_00BEE490;
    local_10i->f1E = arg1;
    if (rand() & 0x100) {
        func_005B0646((int)D_008F20F8, (int)D_00BCEA30, arg1);
    } else {
        func_005B0646((int)D_008F21C0, (int)D_00BCEA30, arg1);
    }
    D_00BEE214 |= 8;
}

/* @draft 0x005B0646 ff7 func_005B0646 */
void func_005B0646(int arg0, int arg1, int arg2)
{
    S_005B0646_m4 *local_4i;

    local_4i = (S_005B0646_m4 *)(func_005BEBC0((int)func_005B0686) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f0C = arg0;
    local_4i->f10 = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x005B0686 ff7 func_005B0686 */
void func_005B0686(void)
{
    s16 local_12C;
    int unused_128l[66];
    S_005B0686_m20 *local_20f;
    int unused_1Cc;
    P_009E5084 *local_18e;
    int local_14c;
    int local_10a;
    S_005B0686_mC *local_Ci;
    P_00A21A58 *local_8h;
    int local_4i;

    local_Ci = (S_005B0686_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18e = (P_009E5084 *)func_00660AC0(0);
    local_20f = (S_005B0686_m20 *)((int)local_18e + 8);
    local_8h = (P_00A21A58 *)((int)local_20f + 8);
    if (!D_00DB2454) {
        if (!local_Ci->f02) {
            D_00BD10DA = 0;
            D_00BCE9F2 = 0;
            D_00BD10E4 = 0xffff;
            D_00BCE9FC = 0xffff;
            local_Ci->f02 = 1;
        }
        while (!D_00BD10DA || !D_00BCE9F2) {
            local_12C = *local_Ci->f0C;
            local_Ci->f0C++;
            if (local_12C & 0x40) {
                D_00BCF954 = (P_00BCF954 *)&D_00BD10D8;
                D_00BCF95C = (P_00BCF95C *)&D_00BCE9F0;
            } else {
                D_00BCF954 = (P_00BCF954 *)&D_00BCE9F0;
                D_00BCF95C = (P_00BCF95C *)&D_00BD10D8;
            }
            D_00BCF954->f00 = local_12C & ~0xc0;
            switch ((u32)D_00BCF954->f00) {
            case 0:
                D_00BCF954->f02 = func_005B15CC((int *)((int)local_Ci + 12));
                break;
            case 1:
                D_00BCF954->f10 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00BCF954->f12 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00BCF954->f14 = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 2:
                D_00BCF954->f02 = func_005B15CC((int *)((int)local_Ci + 12));
                D_00BCF954->f20 = (*local_Ci->f0C - D_00BCF954->f10) / D_00BCF954->f02;
                local_Ci->f0C++;
                D_00BCF954->f22 = (*local_Ci->f0C - D_00BCF954->f12) / D_00BCF954->f02;
                local_Ci->f0C++;
                D_00BCF954->f24 = (*local_Ci->f0C - D_00BCF954->f14) / D_00BCF954->f02;
                local_Ci->f0C++;
                break;
            case 3:
                local_18e->f00 = D_00BCF95C->f10 - D_00BCF954->f10;
                local_18e->f02 = D_00BCF95C->f12 - D_00BCF954->f12;
                local_18e->f04 = D_00BCF95C->f14 - D_00BCF954->f14;
                D_00BCF954->f04 = func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04);
                *(Block8 *)((char *)D_00BCF954 + 24) = *(Block8 *)((char *)D_00BCF954 + 16);
                D_00BCF954->f02 = func_005B15CC((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00BCF954->f20 = (local_18e->f00 - D_00BCF954->f10) / D_00BCF954->f02;
                D_00BCF954->f22 = (local_18e->f02 - D_00BCF954->f12) / D_00BCF954->f02;
                D_00BCF954->f24 = (local_18e->f04 - D_00BCF954->f14) / D_00BCF954->f02;
                switch (D_00BCF95C->f00) {
                case 2:
                    local_20f->f00 = D_00BCF95C->f10 + D_00BCF95C->f20 * D_00BCF95C->f02;
                    local_20f->f02 = D_00BCF95C->f12 + D_00BCF95C->f22 * D_00BCF95C->f02;
                    local_20f->f04 = D_00BCF95C->f14 + D_00BCF95C->f24 * D_00BCF95C->f02;
                    break;
                default:
                    local_20f->f00 = D_00BCF95C->f10;
                    local_20f->f02 = D_00BCF95C->f12;
                    local_20f->f04 = D_00BCF95C->f14;
                }
                local_18e->f00 -= local_20f->f00;
                local_18e->f02 -= local_20f->f02;
                local_18e->f04 -= local_20f->f04;
                D_00BCF954->f08 = (func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04) - D_00BCF954->f04) / D_00BCF954->f02;
                break;
            case 4:
                D_00BCF954->f02 = func_005B15CC((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C - D_00BCF954->f10;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C - D_00BCF954->f12;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C - D_00BCF954->f14;
                local_Ci->f0C++;
                D_00BCF954->f18 = (local_18e->f00 - D_00BCF954->f20 * D_00BCF954->f02) * 2 / (D_00BCF954->f02 * D_00BCF954->f02);
                D_00BCF954->f1A = (local_18e->f02 - D_00BCF954->f22 * D_00BCF954->f02) * 2 / (D_00BCF954->f02 * D_00BCF954->f02);
                D_00BCF954->f1C = (local_18e->f04 - D_00BCF954->f24 * D_00BCF954->f02) * 2 / (D_00BCF954->f02 * D_00BCF954->f02);
                break;
            case 5:
                D_00BCF954->f02 = func_005B15CC((int *)((int)local_Ci + 12));
                D_00BCF954->f28 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00BCF954->f04 = 0;
                D_00BCF954->f08 = 0x1000 / D_00BCF954->f02;
                D_00BCF954->f18 = D_00BCF954->f10;
                D_00BCF954->f1A = D_00BCF954->f12;
                D_00BCF954->f1C = D_00BCF954->f14;
                D_00BCF954->f20 = *local_Ci->f0C - D_00BCF954->f10;
                local_Ci->f0C++;
                D_00BCF954->f22 = *local_Ci->f0C - D_00BCF954->f12;
                local_Ci->f0C++;
                D_00BCF954->f24 = *local_Ci->f0C - D_00BCF954->f14;
                local_Ci->f0C++;
                break;
            case 6:
                if (!(D_00BCF954->f0C = *local_Ci->f0C++)) {
                    D_00BCF954->f0C = local_Ci->f14;
                }
                D_00BCF954->f0E = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 7:
                D_00BCF954->f0C = 0xffff;
                break;
            case 9:
                D_00BCF954->f02 = func_005B15CC((int *)((int)local_Ci + 12));
                break;
            case 8:
                D_00BF762C = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            default:
                local_Ci->f00 = 0xffff;
                return;
            }
        }
        D_00BCF954 = (P_00BCF954 *)&D_00BD10D8;
        D_00BCF95C = (P_00BCF95C *)&D_00BCE9F0;
        for (local_14c = 0; local_14c < 2; local_14c++) {
            switch ((u32)D_00BCF954->f00) {
            case 0:
                break;
            case 4:
                D_00BCF954->f20 += D_00BCF954->f18;
                D_00BCF954->f22 += D_00BCF954->f1A;
                D_00BCF954->f24 += D_00BCF954->f1C;
            case 2:
                D_00BCF954->f10 += D_00BCF954->f20;
                D_00BCF954->f12 += D_00BCF954->f22;
                D_00BCF954->f14 += D_00BCF954->f24;
                break;
            case 3:
                D_00BCF954->f18 += D_00BCF954->f20;
                D_00BCF954->f1A += D_00BCF954->f22;
                D_00BCF954->f1C += D_00BCF954->f24;
                D_00BCF954->f04 += D_00BCF954->f08;
                local_8h->f00 = D_00BCF95C->f10 - D_00BCF954->f18;
                local_8h->f04 = D_00BCF95C->f12 - D_00BCF954->f1A;
                local_8h->f08 = D_00BCF95C->f14 - D_00BCF954->f1C;
                func_00663433(local_8h, local_18e);
                D_00BCF954->f10 = D_00BCF95C->f10 - (local_18e->f00 * D_00BCF954->f04 >> 12);
                D_00BCF954->f12 = D_00BCF95C->f12 - (local_18e->f02 * D_00BCF954->f04 >> 12);
                D_00BCF954->f14 = D_00BCF95C->f14 - (local_18e->f04 * D_00BCF954->f04 >> 12);
                break;
            case 5:
                D_00BCF954->f04 += D_00BCF954->f08;
                local_4i = D_00BCF954->f04;
                local_4i = func_005B1606(local_4i, D_00BCF954->f28);
                D_00BCF954->f10 = D_00BCF954->f18 + (D_00BCF954->f20 * local_4i >> 12);
                D_00BCF954->f12 = D_00BCF954->f1A + (D_00BCF954->f22 * local_4i >> 12);
                D_00BCF954->f14 = D_00BCF954->f1C + (D_00BCF954->f24 * local_4i >> 12);
            }
            D_00BCF954->f02--;
            D_00BCF954 = (P_00BCF954 *)&D_00BCE9F0;
            D_00BCF95C = (P_00BCF95C *)&D_00BD10D8;
        }
    }
    if (local_Ci->f10) {
        if (D_00BD10D8 != 9) {
            func_00663133(local_Ci->f10);
            func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            if (D_00BD10E4 == -1) {
                func_0066298C((P_009E5084 *)&D_00BD10E8, local_8h, (int *)(int)&local_10a);
                D_00BE3808 = local_8h->f00;
                D_00BE380A = local_8h->f04;
                D_00BE380C = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00BD10E8, local_8h);
                if (D_00BD10E6 != -1) {
                    func_005D2D70(D_00BD10E4, D_00BD10E6, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00BD10E4].f166;
                    local_18e->f02 = D_00BD2828[D_00BD10E4].f168;
                    local_18e->f04 = D_00BD2828[D_00BD10E4].f16A;
                }
                D_00BE3808 = local_8h->f00 + local_18e->f00;
                D_00BE380A = local_8h->f04 + local_18e->f02;
                D_00BE380C = local_8h->f08 + local_18e->f04;
                func_00663133(local_Ci->f10);
                func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            }
        }
        if (D_00BCE9F0 != 9) {
            if (D_00BCE9FC == -1) {
                func_0066298C((P_009E5084 *)&D_00BCEA00, local_8h, (int *)(int)&local_10a);
                D_00BEC850 = local_8h->f00;
                D_00BEC852 = local_8h->f04;
                D_00BEC854 = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00BCEA00, local_8h);
                if (D_00BCE9FE != -1) {
                    func_005D2D70(D_00BCE9FC, D_00BCE9FE, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00BCE9FC].f166;
                    local_18e->f02 = D_00BD2828[D_00BCE9FC].f168;
                    local_18e->f04 = D_00BD2828[D_00BCE9FC].f16A;
                }
                D_00BEC850 = local_8h->f00 + local_18e->f00;
                D_00BEC852 = local_8h->f04 + local_18e->f02;
                D_00BEC854 = local_8h->f08 + local_18e->f04;
            }
        }
    } else {
        if (D_00BD10D8 != 9) {
            *(int *)&D_00BE3808 = D_00BD10E8;
            *(int *)&D_00BE380C = D_00BD10EC;
        }
        if (D_00BCE9F0 != 9) {
            *(int *)&D_00BEC850 = D_00BCEA00;
            *(int *)&D_00BEC854 = D_00BCEA04;
        }
    }
}

/* @draft 0x005B15CC ff7 func_005B15CC */
s16 func_005B15CC(int *arg0)
{
    int local_4i;

    local_4i = *(s16 *)*arg0;
    *arg0 += 2;
    if (local_4i < 0) {
        local_4i = D_00BCE9CE[-local_4i];
    }
    return local_4i;
}

/* @draft 0x005B1606 ff7 func_005B1606 */
int func_005B1606(int arg0, int arg1)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = arg0;
    if (arg1 > 0) {
        local_8 = arg1 >> 8;
        for (local_4i = 0; local_4i < local_8; local_4i++) {
            arg0 = func_00661FF8(arg0 / 4);
        }
    } else {
        arg1 = -arg1;
        local_8 = arg1 >> 8;
        arg0 = 0x1000 - arg0;
        for (local_4i = 0; local_4i < local_8; local_4i++) {
            arg0 = func_00661FF8(arg0 / 4);
        }
        arg0 = 0x1000 - arg0;
    }
    local_8 = (arg1 & 0xff) + 1;
    arg0 = arg0 * local_8 + local_Cb * (256 - local_8) >> 8;
    return arg0;
}

/* @draft 0x005B16E5 ff7 func_005B16E5 */
void func_005B16E5(void)
{
    int local_44j[8];
    int local_24i;
    S_005B16E5_m20 *local_20f;
    int local_1Cg;
    S_004FAA1C_m14 *local_18e;
    int local_14c;
    S_005B16E5_m10 *local_10a;
    s16 local_Ci[2];
    s16 local_8h;
    int local_4i;

    local_10a = (S_005B16E5_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_00BCEA30, (S_00660E0B_8 *)D_00BCE048);
    if (D_00DB2454) {
    } else {
        local_4i = local_10a->f02;
        if (local_4i < 60) {
            if (!local_4i) {
                func_005BFF63(42, 64, 19);
            }
            if (local_10a->f02 == 15) {
                local_20f = (S_005B16E5_m20 *)(func_005BEBC0((int)func_005B1E05) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_20f + 4) = *(Block8 *)((char *)local_10a + 4);
            }
            if (local_10a->f02 < 45) {
                for (local_1Cg = 0; local_1Cg < 2; local_1Cg++) {
                    local_20f = (S_005B16E5_m20 *)(func_005BEBC0((int)func_005B25A6) * 32 + (int)&D_00BECDC8[0].f00);
                    D_00BD1B08 += 0x456;
                    D_00BD1B0A += 0x567;
                    D_00BD1B0C += 0x678;
                    func_00662598((P_009E5084 *)&D_00BD1B08, (S_005D2B8F_C *)(int)local_44j);
                    D_008F2388 = ((local_4i * 0x1800 / 45 + 0x600) * 1000 >> 12) + 0xbb8;
                    func_006617FF((S_005D2B8F_C *)(int)local_44j, (P_009E5084 *)&D_008F2388, (P_00BADF18 *)(int)local_Ci);
                    local_20f->f04 = local_10a->f04 + local_Ci[0];
                    local_20f->f06 = local_10a->f06 + local_Ci[1];
                    local_20f->f08 = local_10a->f08 + local_8h;
                    local_20f->f0C = -local_Ci[0] / 15;
                    local_20f->f0E = -local_Ci[1] / 15;
                    local_20f->f10 = -local_8h / 15;
                }
            }
        } else {
            local_4i -= 60;
            if (local_4i < 15) {
                if (!local_4i) {
                    for (local_1Cg = 0; local_1Cg < 300; local_1Cg++) {
                        D_008F20F4[local_1Cg].f00 = 0;
                        D_00BD1B08 += 0x456;
                        D_00BD1B0A += 0x567;
                        D_00BD1B0C += 0x678;
                        func_00662598((P_009E5084 *)&D_00BD1B08, (S_005D2B8F_C *)(int)local_44j);
                        D_008F2388 = 0x5dc;
                        func_006617FF((S_005D2B8F_C *)(int)local_44j, (P_009E5084 *)&D_008F2388, (P_00BADF18 *)(int)local_Ci);
                        D_008F20F4[local_1Cg].f04 = local_10a->f04 + local_Ci[0];
                        D_008F20F4[local_1Cg].f06 = local_10a->f06 + local_Ci[1];
                        D_008F20F4[local_1Cg].f08 = local_10a->f08 + local_8h;
                        D_008F20F4[local_1Cg].f0C = local_Ci[0] >> 2;
                        D_008F20F4[local_1Cg].f0E = local_Ci[1] >> 2;
                        D_008F20F4[local_1Cg].f10 = local_8h >> 2;
                    }
                    func_005BEBC0((int)func_005B291D);
                    D_00BCEA1C = func_005BEBC0((int)func_005B2B16) * 32 + (int)&D_00BECDC8[0].f00;
                    local_18e = func_005BFA10(1);
                    local_18e->f04 = 0;
                    local_18e->f06 = 0;
                    local_18e->f08 = D_00BCEA4A;
                    local_18e->f10 = D_00BD1A72 + 0x800;
                }
            } else {
                local_4i -= 15;
                if (local_4i < 20) {
                } else {
                    local_4i -= 20;
                    if (local_4i < 10) {
                    } else {
                        local_4i -= 10;
                        if (local_4i < 30) {
                            if (!local_4i) {
                                func_005BFF63(40, 64, 14);
                                func_005BFF63(41, 64, 17);
                            }
                        } else {
                            local_4i -= 30;
                            if (local_4i < 15) {
                            } else {
                                local_4i -= 15;
                                if (local_4i < 30) {
                                    if (!local_4i) {
                                        local_20f = (S_005B16E5_m20 *)(func_005BEBC0((int)func_005B2C7A) * 32 + (int)&D_00BECDC8[0].f00);
                                        D_00BCE9E8 = local_20f;
                                        local_24i = local_10a->f1E * 0x1aec + (int)&D_00BD2828[0].f00;
                                        local_20f->f04 = 0;
                                        local_20f->f06 = 0;
                                        local_20f->f08 = 0xec78;
                                        local_20f->f0C = 0;
                                        local_20f->f10 = 80;
                                        local_20f->f1C = local_10a->f1C;
                                        local_20f->f1E = local_10a->f1E;
                                    }
                                } else {
                                    local_4i -= 30;
                                    if (local_4i < 15) {
                                        if (local_4i == 13) {
                                            local_18e = func_005BFA10(2);
                                        }
                                    } else {
                                        local_4i -= 15;
                                        if (local_4i < 13) {
                                            if (!local_4i) {
                                                local_20f = (S_005B16E5_m20 *)(func_005BEBC0((int)func_005B2E88) * 32 + (int)&D_00BECDC8[0].f00);
                                                local_20f->f04 = 0;
                                                local_20f->f06 = 0xff38;
                                                local_20f->f08 = 0xc568;
                                                local_20f->f0C = 0;
                                                local_20f->f0E = 0;
                                                local_20f->f10 = 500;
                                            }
                                        } else {
                                            local_4i -= 13;
                                            if (local_4i < 35) {
                                                if (!local_4i) {
                                                    for (local_1Cg = 0; local_1Cg < 10; local_1Cg++) {
                                                        if (D_00BCEA28 & 1 << local_1Cg) {
                                                            func_005C00C8(local_1Cg);
                                                        }
                                                    }
                                                }
                                                if (local_4i < 20) {
                                                    for (local_1Cg = 0; local_1Cg < 10; local_1Cg++) {
                                                        if (D_00BCEA28 & 1 << local_1Cg) {
                                                            local_20f = (S_005B16E5_m20 *)(func_005BEBC0((int)func_005B307F) * 32 + (int)&D_00BECDC8[0].f00);
                                                            func_005D2D70(local_1Cg, D_00BD2828[local_1Cg].f2B, (P_00BADF18 *)((int)local_20f + 4));
                                                            local_14c = D_00BCEA20->f160 + (rand() & 0x3ff) + 0x600 & 0xfff;
                                                            local_20f->f04 += func_00661FF8(local_14c) * D_00BD2828[local_1Cg].f12 >> 12;
                                                            local_20f->f06 = 0xfce0;
                                                            local_20f->f08 -= func_00661FBD(local_14c) * D_00BD2828[local_1Cg].f12 >> 12;
                                                        }
                                                    }
                                                }
                                            } else {
                                                D_00BEE214 = 0;
                                                local_10a->f00 = 0xffff;
                                                func_0073BF7B(14, 15);
                                                func_0073BF7B(17, 15);
                                                func_0073BF7B(19, 15);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        local_10a->f02++;
    }
}

/* @draft 0x005B1E05 ff7 func_005B1E05 */
void func_005B1E05(void)
{
    int local_3Cn[4];
    int local_2Cl[2];
    int local_24f[2];
    int local_1Cg;
    s16 local_18e;
    S_005B1E05_m14 *local_14c;
    int local_10a;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_14c = (S_005B1E05_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008F2298 = func_00688905(0, D_00BD1A68);
    if (local_14c->f02 < 45) {
        local_18e = local_14c->f02 * 240 / 45;
        if (local_18e < 0) {
            local_18e = 0;
        } else if (local_18e > 255) {
            local_18e = 255;
        }
        D_008F22A2 = local_18e;
        func_00662598((P_009E5084 *)&D_00BD1AA0, (S_005D2B8F_C *)(int)local_3Cn);
        local_8h = local_14c->f02 * 102 + 0x600;
        local_Ci = local_8h;
        local_10a = local_Ci;
        func_00662E50((S_005D2B8F_C *)(int)local_3Cn, (P_00A97BB4 *)(int)&local_10a);
        *(int *)((char *)local_2Cl + 2) = local_14c->f04;
        *(int *)((char *)local_2Cl + 6) = local_14c->f06;
        *(int *)((char *)local_24f + 2) = local_14c->f08;
        func_00661945((S_005D2B8F_C *)D_00BCE048, (char *)(int)local_3Cn, (S_00660E0B_8 *)(int)local_3Cn);
        func_00663133((S_00663133_8 *)(int)local_3Cn);
        func_006631C7((S_00660E0B_8 *)(int)local_3Cn);
        D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_008F2298, D_00BD27D8 + 112, 12, D_00BEC990);
        func_00662598((P_009E5084 *)&D_00BD1AA8, (S_005D2B8F_C *)(int)local_3Cn);
        local_8h = local_14c->f02 * 136 + 0x800;
        local_Ci = local_8h;
        local_10a = local_Ci;
        func_00662E50((S_005D2B8F_C *)(int)local_3Cn, (P_00A97BB4 *)(int)&local_10a);
        func_00661945((S_005D2B8F_C *)D_00BCE048, (char *)(int)local_3Cn, (S_00660E0B_8 *)(int)local_3Cn);
        func_00663133((S_00663133_8 *)(int)local_3Cn);
        D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_008F2298, D_00BD27D8 + 112, 12, D_00BEC990);
    } else {
        if (!D_00DB2454) {
            for (local_1Cg = 0; local_1Cg < D_00BCEA24; local_1Cg++) {
                D_00BD1108[local_1Cg].f00 += D_00BCE068[local_1Cg].f00;
                D_00BD1108[local_1Cg].f02 += D_00BCE068[local_1Cg].f02;
                D_00BD1108[local_1Cg].f04 += D_00BCE068[local_1Cg].f04;
            }
        }
        D_008F22B2 = 255 - (local_14c->f02 - 45) * 255 / 19;
        func_00662598((P_009E5084 *)&D_00BD1AA0, (S_005D2B8F_C *)(int)local_3Cn);
        local_8h = 0x1800;
        local_Ci = local_8h;
        local_10a = local_Ci;
        func_00662E50((S_005D2B8F_C *)(int)local_3Cn, (P_00A97BB4 *)(int)&local_10a);
        *(int *)((char *)local_2Cl + 2) = local_14c->f04;
        *(int *)((char *)local_2Cl + 6) = local_14c->f06;
        *(int *)((char *)local_24f + 2) = local_14c->f08;
        func_00661945((S_005D2B8F_C *)D_00BCE048, (char *)(int)local_3Cn, (S_00660E0B_8 *)(int)local_3Cn);
        func_00663133((S_00663133_8 *)(int)local_3Cn);
        func_006631C7((S_00660E0B_8 *)(int)local_3Cn);
        D_00BEC990 = func_005D3840((S_005D3840_8 *)D_008F22A8, D_00BD27D8 + 112, 12, D_00BEC990, 0, 0, 0, (S_00428FFC_mC *)func_00688945(8, D_00BD1A68));
        func_00662598((P_009E5084 *)&D_00BD1AA8, (S_005D2B8F_C *)(int)local_3Cn);
        local_8h = 0x2000;
        local_Ci = local_8h;
        local_10a = local_Ci;
        func_00662E50((S_005D2B8F_C *)(int)local_3Cn, (P_00A97BB4 *)(int)&local_10a);
        func_00661945((S_005D2B8F_C *)D_00BCE048, (char *)(int)local_3Cn, (S_00660E0B_8 *)(int)local_3Cn);
        func_00663133((S_00663133_8 *)(int)local_3Cn);
        D_00BEC990 = func_005D3840((S_005D3840_8 *)D_008F22A8, D_00BD27D8 + 112, 12, D_00BEC990, 0, 0, 0, (S_00428FFC_mC *)func_00688945(8, D_00BD1A68));
    }
    if (!D_00DB2454) {
        local_14c->f02++;
        if (local_14c->f02 < 65) {
            D_00BD1AA0 += 16;
            D_00BD1AA2 += 32;
            D_00BD1AA4 += 64;
            D_00BD1AA8 -= 16;
            D_00BD1AAA -= 32;
            D_00BD1AAC -= 64;
        }
        if (local_14c->f02 == 45) {
            func_005B2290((int *)D_008E96F0);
        }
        if (local_14c->f02 >= 65) {
            local_14c->f00 = 0xffff;
        }
    }
}

/* @draft 0x005B2290 ff7 func_005B2290 */
void func_005B2290(int *arg0)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    S_005B2290_m14 *local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    S_005B2290_m4 *local_4i;

    if (arg0) {
        local_14b = (S_005B2290_m14 *)((int)arg0 + 4);
        local_4i = (S_005B2290_m4 *)((int)local_14b + *arg0 / 8 * 8);
        local_1Cj = 0;
        local_24k = local_4i->f00;
        *(int *)&local_4i += 4;
        for (local_10 = 0; local_10 < local_24k; local_10++) {
            local_8h = local_4i->f00 / 8;
            local_Ci = local_4i->f02 / 8;
            local_18e = local_4i->f04 / 8;
            local_4i += 2;
            D_00BCE068[local_1Cj].f00 = (local_14b[local_8h].f00 + local_14b[local_Ci].f00 + local_14b[local_18e].f00) / 6;
            D_00BCE068[local_1Cj].f02 = (local_14b[local_8h].f02 + local_14b[local_Ci].f02 + local_14b[local_18e].f02) / 6;
            D_00BCE068[local_1Cj].f04 = (local_14b[local_8h].f04 + local_14b[local_Ci].f04 + local_14b[local_18e].f04) / 6;
            D_00BD1108[local_1Cj].f04 = 0;
            D_00BD1108[local_1Cj].f02 = 0;
            D_00BD1108[local_1Cj].f00 = 0;
            local_1Cj++;
        }
        local_24k = local_4i->f00;
        *(int *)&local_4i += 4;
        for (local_10 = 0; local_10 < local_24k; local_10++) {
            local_8h = local_4i->f00 / 8;
            local_Ci = local_4i->f02 / 8;
            local_18e = local_4i->f04 / 8;
            local_20i = local_4i->f06 / 8;
            *(int *)&local_4i += 20;
            D_00BCE068[local_1Cj].f00 = (local_14b[local_8h].f00 + local_14b[local_Ci].f00 + local_14b[local_18e].f00 + local_14b[local_20i].f00) / 8;
            D_00BCE068[local_1Cj].f02 = (local_14b[local_8h].f02 + local_14b[local_Ci].f02 + local_14b[local_18e].f02 + local_14b[local_20i].f02) / 8;
            D_00BCE068[local_1Cj].f04 = (local_14b[local_8h].f04 + local_14b[local_Ci].f04 + local_14b[local_18e].f04 + local_14b[local_20i].f04) / 8;
            D_00BD1108[local_1Cj].f04 = 0;
            D_00BD1108[local_1Cj].f02 = 0;
            D_00BD1108[local_1Cj].f00 = 0;
            local_1Cj++;
        }
        D_00BCEA24 = local_1Cj;
    }
}

/* @draft 0x005B25A6 ff7 func_005B25A6 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_005B25A6(void)
{
    int local_3Cn;
    int local_38g;
    int local_34i;
    int unused_30b;
    s16 local_2Cj[2];
    s16 local_28;
    S_005B25A6_m24 *local_24e;
    int local_20b;
    int local_1Cf;
    int local_18p;
    int unused_14k;
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_24e = (S_005B25A6_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!D_00DB2454) {
        local_24e->f02++;
        if (local_24e->f02 >= 15) {
            local_24e->f00 = 0xffff;
            return;
        }
        local_24e->f04 += local_24e->f0C;
        local_24e->f06 += local_24e->f0E;
        local_24e->f08 += local_24e->f10;
    }
    local_3Cn = local_24e->f0C;
    local_38g = local_24e->f0E;
    local_34i = local_24e->f10;
    local_10n = 0;
    local_Cj = 0;
    local_8h = 0x1000;
    func_006635F2((P_00A21A58 *)(int)&local_3Cn, (P_00A21A58 *)(int)&local_10n, (S_00660C64_8 *)(int)&local_20b);
    while (abs(local_20b) > 0x4000 | abs(local_1Cf) > 0x4000 | abs(local_18p) > 0x4000) {
        local_20b /= 2;
        local_1Cf /= 2;
        local_18p /= 2;
    }
    func_00663370((P_00A21A58 *)(int)&local_20b, (P_00A21A58 *)(int)&local_20b);
    local_2Cj[0] = local_24e->f04 + (local_20b * func_00661FF8(local_24e->f02 * 136) >> 14);
    local_2Cj[1] = local_24e->f06 + (local_1Cf * func_00661FF8(local_24e->f02 * 136) >> 14);
    local_28 = local_24e->f08 + (local_18p * func_00661FF8(local_24e->f02 * 136) >> 14);
    D_008F22CA = local_24e->f02 < 7 ? local_24e->f02 * 18 : 128;
    D_008F22C9 = D_008F22CA;
    D_008F22C8 = D_008F22C9;
    D_00BD1AB0 = func_00661FF8(local_24e->f02 * 500 & 0xfff) / 16 + 0x800;
    D_00BD1AB8 = func_00661FBD(local_24e->f02 * 500 & 0xfff) / 16 + 0x800;
    func_005B287E((P_009E5084 *)(int)local_2Cj, 0, (S_005B287E_10 *)&D_00BD1AB0);
    func_00663133((S_00663133_8 *)&D_00BD1AB0);
    func_006631C7((S_00660E0B_8 *)&D_00BD1AB0);
    D_008F22D0 = func_00688945(7, D_00BD1A68);
    D_00BEC990 = func_005D2532((S_005D2532_8 *)D_008F22C0, D_00BD27D8 + 112, 12, D_00BEC990);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x005B287E ff7 func_005B287E */
S_005B287E_10 *func_005B287E(P_009E5084 *arg0, int arg1, S_005B287E_10 *arg2)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int unused_8m;
    int local_4i;

    func_00663133((S_00663133_8 *)D_00BCE048);
    func_006631C7((S_00660E0B_8 *)D_00BCE048);
    func_0066298C(arg0, (P_00A21A58 *)((int)arg2 + 18), (int *)(int)&local_4i);
    if (arg1) {
        func_00663370((P_00A21A58 *)((int)arg2 + 18), (P_00A21A58 *)(int)&local_14i);
        arg2->f12 += local_14i * arg1 >> 12;
        arg2->f16 += local_10d * arg1 >> 12;
        arg2->f1A += local_Cf * arg1 >> 12;
    }
    return arg2;
}

/* @draft 0x005B291D ff7 func_005B291D */
void func_005B291D(void)
{
    int local_Cb;
    int local_8;
    s16 *local_4i;

    local_4i = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = 0;
    for (local_8 = 0; local_8 < 300; local_8++) {
        if (D_008F20F4[local_8].f00 != -1) {
            func_005B299E((S_005B299E_8 *)((int)D_008F20F4 + local_8 * 20));
            local_Cb++;
        }
    }
    if (!local_Cb) {
        *local_4i = 0xffff;
    }
}

/* @draft 0x005B299E ff7 func_005B299E */
void func_005B299E(S_005B299E_8 *arg0)
{
    if (!D_00DB2454 && (arg0->f04 += arg0->f0C, arg0->f06 += arg0->f0E, arg0->f08 += arg0->f10, arg0->f06 >= 0)) {
        arg0->f00 = 0xffff;
    } else {
        arg0->f0E += 12;
        arg0->f0C -= arg0->f0C >> 3;
        arg0->f10 -= arg0->f10 >> 3;
        D_00BD1AD0 = func_00661FF8(arg0->f02 * 500 & 0xfff) / 16 + 0x600;
        D_00BD1AD8 = func_00661FBD(arg0->f02 * 500 & 0xfff) / 16 + 0x600;
        func_005B287E((P_009E5084 *)((int)arg0 + 4), 0, (S_005B287E_10 *)&D_00BD1AD0);
        func_00663133((S_00663133_8 *)&D_00BD1AD0);
        func_006631C7((S_00660E0B_8 *)&D_00BD1AD0);
        D_008F22E8 = func_00688945(7, D_00BD1A68);
        D_00BEC990 = func_005D2532((S_005D2532_8 *)D_008F22D8, D_00BD27D8 + 112, 12, D_00BEC990);
    }
}

/* @draft 0x005B2B16 ff7 func_005B2B16 */
void func_005B2B16(void)
{
    S_005B2B16_m28 *local_28g;
    int local_24p[8];
    int local_4i;

    local_28g = (S_005B2B16_m28 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008F22F0 = func_00688905(3, D_00BD1A68);
    D_008F2310 = (func_00661FF8(local_28g->f02 * 64 & 0xfff) >> 5) + 0x1000;
    D_008F2308 = D_008F2310;
    D_008F2300 = D_008F2308;
    func_00661945((S_005D2B8F_C *)D_00BCE048, (char *)&D_008F2300, (S_00660E0B_8 *)(int)local_24p);
    func_00663133((S_00663133_8 *)(int)local_24p);
    func_006631C7((S_00660E0B_8 *)(int)local_24p);
    local_4i = local_28g->f02 - 135;
    if (local_4i < 0) {
        D_008F22F4 = 0;
        D_008F22FA = 128;
        D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_008F22F0, D_00BD27D8 + 112, 12, D_00BEC990);
    } else {
        local_4i -= 33;
        if (local_4i < 0) {
            D_008F22F4 = 0;
            D_008F22FA = 128;
        } else {
            local_28g->f00 = 0xffff;
            return;
        }
        D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_008F22F0, D_00BD27D8 + 0x406c, 0, D_00BEC990);
    }
    if (!D_00DB2454) {
        local_28g->f02++;
    }
}

/* @draft 0x005B2C7A ff7 func_005B2C7A */
void func_005B2C7A(void)
{
    int local_14i;
    S_00663133_8 *local_10d;
    S_005D2B8F_C *local_Cf;
    int local_8f;
    S_005B2C7A_m4 *local_4i;

    local_4i = (S_005B2C7A_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008F2320 = func_00688905(1, D_00BD1A68);
    D_008F2330 = func_00688905(2, D_00BD1A68);
    local_Cf = (S_005D2B8F_C *)func_00660AC0(0);
    local_10d = (S_00663133_8 *)((int)local_Cf + 30);
    func_00663133((S_00663133_8 *)D_00BCE048);
    func_006631C7((S_00660E0B_8 *)D_00BCE048);
    func_00662598((P_009E5084 *)&D_00BD1AF0, local_Cf);
    local_Cf->f12 = local_4i->f04;
    local_Cf->f16 = 0x1000 - local_4i->f02 * 93;
    local_Cf->f1A = local_4i->f08;
    func_00661945((S_005D2B8F_C *)D_00BCE048, (char *)local_Cf, (S_00660E0B_8 *)local_10d);
    func_00663133(local_10d);
    func_006631C7((S_00660E0B_8 *)local_10d);
    local_14i = func_00662B3D((P_009E5084 *)D_00BD1B00, (S_00662B3D_C *)(int)&local_8f, (int *)(int)&local_8f, (int *)(int)&local_8f);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_008F2320, D_00BD27D8 + (local_14i >> 2) * 4 + 116, 0, D_00BEC990);
    func_00662598((P_009E5084 *)D_00BD1AF8, local_Cf);
    local_Cf->f16 -= local_4i->f02 * 100 / 45;
    func_00661945((S_005D2B8F_C *)D_00BCE048, (char *)local_Cf, (S_00660E0B_8 *)local_10d);
    func_00663133(local_10d);
    func_006631C7((S_00660E0B_8 *)local_10d);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_008F2330, D_00BD27D8 + (local_14i >> 2) * 4 + 112, 0, D_00BEC990);
    if (!D_00DB2454) {
        D_00BD1AF0 -= 64;
        local_4i->f08 += local_4i->f10;
        local_4i->f02++;
        if (local_4i->f02 >= 45) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005B2E88 ff7 func_005B2E88 */
void func_005B2E88(void)
{
    int local_5Cj[4];
    int local_4Ch[2];
    int local_44c[2];
    int unused_3Cp[4];
    S_005B2E88_m2C *local_2Cd;
    int local_28o[9];
    S_005D1B14_8 *local_4i;

    local_2Cd = (S_005B2E88_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008F2340 = func_00688905(4, D_00BD1A68);
    D_008F2350 = func_00688905(5, D_00BD1A68);
    if (!D_00DB2454 && local_2Cd->f02 < 13) {
        if (!(local_2Cd->f02 % 2)) {
            D_00BD1A78 = local_2Cd->f02 / 2 + 1;
            func_006735AA((int)func_005B02F1, D_008F2340->f04);
        }
        func_006735AA((int)func_005B0395, D_008F2340->f04);
        func_006735AA((int)func_005B0395, D_008F2350->f04);
    }
    func_00662598((P_009E5084 *)D_008F2360, (S_005D2B8F_C *)(int)local_5Cj);
    *(int *)((char *)local_4Ch + 2) = local_2Cd->f04;
    *(int *)((char *)local_4Ch + 6) = local_2Cd->f06;
    *(int *)((char *)local_44c + 2) = local_2Cd->f08;
    func_00661945((S_005D2B8F_C *)D_00BCE048, (char *)(int)local_5Cj, (S_00660E0B_8 *)(int)local_28o);
    if (local_2Cd->f02 >= 33) {
        func_00662E1F(0, 0, 0);
        D_008F2344 = 200;
        D_008F234A = (local_2Cd->f02 - 33 << 12) / 15;
        local_4i = (S_005D1B14_8 *)&D_008F2350;
    } else {
        D_008F2344 = 192;
        D_008F234A = 0;
        local_4i = (S_005D1B14_8 *)&D_008F2340;
    }
    func_00663133((S_00663133_8 *)(int)local_28o);
    func_006631C7((S_00660E0B_8 *)(int)local_28o);
    D_00BEC990 = func_005D1B14(local_4i, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_2Cd->f08 += local_2Cd->f10;
        local_2Cd->f02++;
        if (local_2Cd->f02 >= 48) {
            local_2Cd->f00 = 0xffff;
        }
    }
}

/* @draft 0x005B307F ff7 func_005B307F */
void func_005B307F(void)
{
    S_005B307F_m4 *local_4i;

    local_4i = (S_005B307F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008F2378 = func_00688985(6, D_00BD1A68);
    D_008F237C = func_00688945(6, D_00BD1A68);
    D_008F2384 = local_4i->f02;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, -500);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_008F2378, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454 && D_008F2378) {
        local_4i->f02++;
        if (local_4i->f02 >= D_008F2378->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}
