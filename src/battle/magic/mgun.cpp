#include "game.h"

/* @draft 0x00439060 ff7 func_00439060 */
void func_00439060(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_009A01A4) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_007B92D0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/MGUN", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_009A01A4, local_18e);
    }
}

/* @draft 0x004390F0 ff7 func_004390F0 */
void func_004390F0(int arg0)
{
    s16 *local_4i;

    local_4i = (s16 *)(func_005BED02((int)func_0043912C) * 32 + (int)&D_00BEDA50[0].f00);
    *(Block8 *)((char *)local_4i + 8) = *(Block8 *)arg0;
    *local_4i = 1;
}

/* @draft 0x0043912C ff7 func_0043912C */
void func_0043912C(void)
{
    S_0043912C_m34 *local_34h;
    P_00824EA0 *local_30g;
    int local_2Ch[8];
    int local_Cg;
    S_0043912C_m8 *local_8g;
    int local_4i;

    local_8g = (S_0043912C_m8 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    D_009A01AA = rand() & 0x3ff;
    func_00662598((P_009E5084 *)D_009A01A8, (S_005D2B8F_C *)D_007B9328);
    D_007B933A = local_8g->f08;
    D_007B9342 = local_8g->f0C;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_007B9328, (S_00660E0B_8 *)(int)local_2Ch);
    func_00663133((S_00663133_8 *)(int)local_2Ch);
    func_006631C7((S_00660E0B_8 *)(int)local_2Ch);
    func_00666D40();
    func_00666D6A(11, 1, func_00428510(1, D_0099F688));
    local_34h = D_009A01A0;
    local_30g = func_0066767F((P_00A2AB88 *)D_007B9308, (S_006672BF_C *)D_007B9310, (S_006672BF_10 *)D_007B9318, (S_006672BF_14 *)D_007B9320, (int)&local_4i, (int *)(int)&local_Cg);
    if ((int)local_30g > 0) {
        local_34h->f00 = 0x9000000;
        if (!local_8g->f00) {
            local_34h->f04 = 0x2e808080;
        } else {
            local_34h->f04 = 0x2e202020;
        }
        local_34h->f0E = 0x78c7;
        local_34h->f16 = 58;
        local_34h->f0C = 0xc000;
        local_34h->f14 = 0xc03f;
        local_34h->f1C = 0xff00;
        local_34h->f24 = 0xff3f;
        func_00669EEE((S_00669EEE_m64 *)local_34h);
    }
    local_8g->f00 = 0xffff;
}

/* @draft 0x0043927D ff7 func_0043927D */
void func_0043927D(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    S_0043927D_m4 *local_4i;

    D_009A01A0 = (S_0043912C_m34 *)D_00D7FB00;
    func_00439060();
    local_4i = (S_0043927D_m4 *)(func_005BED02((int)func_004392EF) * 32 + (int)&D_00BEDA50[0].f00);
    local_4i->f04 = arg0;
    local_4i->f06 = arg1;
    local_4i->f1C = arg2;
    local_4i->f1A = arg3;
    local_4i->f08 = arg4;
    local_4i->f0A = arg5;
}

/* @draft 0x004392EF ff7 func_004392EF */
void func_004392EF(void)
{
    int local_34h[8];
    S_004392EF_m14 *local_14g;
    s16 local_10e[2];
    s16 local_Cg;
    S_004392EF_m8 *local_8g;
    int local_4i;

    local_8g = (S_004392EF_m8 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    if (D_00DB2454) {
    } else {
        local_4i = local_8g->f02;
        if (local_4i < local_8g->f08) {
        } else {
            local_4i -= local_8g->f08;
            if (local_4i < (local_8g->f0A & ~0x80)) {
                if (!D_00BE3EF8) {
                    local_14g = (S_004392EF_m14 *)(func_005BED02((int)func_004396E4) * 32 + (int)&D_00BEDA50[0].f00);
                    local_14g->f06 = local_8g->f06;
                    local_14g->f04 = local_8g->f04;
                    local_14g->f1C = local_8g->f1C;
                    local_14g->f1A = local_8g->f1A;
                    if (!(local_8g->f0A & 0x80)) {
                        local_14g = (S_004392EF_m14 *)(func_005BED02((int)func_00439502) * 32 + (int)&D_00BEDA50[0].f00);
                        if (local_8g->f1C != -1) {
                            func_005D2D70(local_8g->f06, local_8g->f1C, (P_00BADF18 *)((int)local_14g + 8));
                        } else {
                            func_005D2E41((S_005D2E41_8 *)(local_8g->f06 * 64 + (int)D_00BD24E0), (P_00BADF18 *)((int)local_14g + 8));
                        }
                        local_10e[0] = -60 - (rand() & 0xf);
                        local_10e[1] = (rand() & 0x1f) - 150;
                        local_Cg = (rand() & 0xf) + 20;
                        func_00662598((P_009E5084 *)(local_8g->f06 * 0x1aec + (int)&D_00BD2828[0].f15E), (S_005D2B8F_C *)(int)local_34h);
                        func_006617FF((S_005D2B8F_C *)(int)local_34h, (P_009E5084 *)(int)local_10e, (P_00BADF18 *)((int)local_14g + 16));
                        local_14g->f06 = local_8g->f06;
                        local_14g->f00 = 0;
                        local_14g->f18 = D_00BD2828[local_8g->f06].f160;
                        func_005BE686((int)local_14g + 8, 0x400, 0x800);
                    }
                }
            } else {
                local_8g->f00 = 0xffff;
            }
        }
        local_8g->f02++;
    }
}

/* @draft 0x00439502 ff7 func_00439502 */
void func_00439502(void)
{
    s16 local_2Ck[2];
    s16 local_28g;
    int local_24e[4];
    int local_14p[2];
    int local_Cj[2];
    S_00439502_m4 *local_4i;

    local_4i = (S_00439502_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    local_28g = 0;
    local_2Ck[0] = local_28g;
    local_2Ck[1] = local_4i->f18;
    func_00662598((P_009E5084 *)(int)local_2Ck, (S_005D2B8F_C *)(int)local_24e);
    *(int *)((char *)local_14p + 2) = local_4i->f08;
    *(int *)((char *)local_14p + 6) = local_4i->f0A;
    *(int *)((char *)local_Cj + 2) = local_4i->f0C;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_24e, (S_00660E0B_8 *)(int)local_24e);
    func_00663133((S_00663133_8 *)(int)local_24e);
    func_006631C7((S_00660E0B_8 *)(int)local_24e);
    D_007B92F8 = func_00688905(0, D_009A01A4);
    D_009A01A0 = (S_0043912C_m34 *)func_005D1B14((S_005D1B14_8 *)&D_007B92F8, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_009A01A0);
    if (!D_00DB2454) {
        local_4i->f08 += local_4i->f10;
        local_4i->f0A += local_4i->f12;
        local_4i->f0C += local_4i->f14;
        local_4i->f12 += 30;
        if (local_4i->f0A >= 0) {
            local_4i->f12 = (-local_4i->f12 >> 2) - (rand() & 0x1f);
            local_4i->f0A = -local_4i->f0A >> 2;
            local_4i->f10 = (local_4i->f10 >> 2) + (rand() & 0x1f) + (-16);
            local_4i->f14 = (local_4i->f14 >> 2) + (rand() & 0x1f) + (-16);
            local_4i->f00++;
            if (local_4i->f00 == 2) {
                local_4i->f00 = 0xffff;
            }
            func_005BE686((int)local_4i + 8, 512, 0x400);
        }
    }
}

/* @draft 0x004396E4 ff7 func_004396E4 */
void func_004396E4(void)
{
    int local_4Cj[8];
    S_00663133_8 *local_2Ci;
    S_004396E4_m28 *local_28;
    S_004396E4_m24 *local_24c;
    int local_20a[4];
    int local_10o[2];
    int local_8i[2];

    local_24c = (S_004396E4_m24 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    if (!D_00DB2454 && local_24c->f02) {
        local_24c->f00 = 0xffff;
    } else {
        D_007B9362 = -local_24c->f1A;
        if (local_24c->f1C != -1) {
            local_2Ci = (S_00663133_8 *)(int)local_4Cj;
            func_00429328(local_24c->f06, local_24c->f1C, local_2Ci);
        } else {
            local_2Ci = (S_00663133_8 *)(local_24c->f06 * 64 + (int)D_00BD24E0);
        }
        func_00661945((S_005D2B8F_C *)local_2Ci, D_007B9348, (S_00660E0B_8 *)(int)local_20a);
        func_00663133((S_00663133_8 *)(int)local_20a);
        func_006631C7((S_00660E0B_8 *)(int)local_20a);
        D_007B9368 = func_00688905(1, D_009A01A4);
        D_009A01A0 = (S_0043912C_m34 *)func_005D1B14((S_005D1B14_8 *)&D_007B9368, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_009A01A0);
        if (!D_00DB2454) {
            local_28 = (S_004396E4_m28 *)(func_005BED02((int)func_0043912C) * 32 + (int)&D_00BEDA50[0].f00);
            local_28->f08 = *(int *)((char *)local_10o + 2) - D_00BEE1F2;
            local_28->f0A = *(int *)((char *)local_10o + 6) - D_00BEE1F6;
            local_28->f0C = *(int *)((char *)local_8i + 2) - D_00BEE1FA;
            func_00663251((int)D_00BEE1E0, (S_00663133_8 *)(int)local_20a);
            func_006617FF((S_005D2B8F_C *)(int)local_20a, (P_009E5084 *)((int)local_28 + 8), (P_00BADF18 *)((int)local_28 + 8));
            local_28->f00 = 0;
            local_24c->f02++;
        }
    }
}

/* @draft 0x00439877 ff7 func_00439877 */
void func_00439877(int arg0, int arg1, int arg2, int arg3)
{
    func_0043927D(arg0, arg1, D_00BD2828[arg1].f31, D_00BD2828[arg1].f1A, arg2, arg3);
}

/* @draft 0x004398B6 ff7 func_004398B6 */
void func_004398B6(int arg0, int arg1, int arg2, int arg3)
{
    func_0043927D(arg0, arg1, D_00BD2828[arg1].f32, D_00BD2828[arg1].f1C, arg2, arg3);
}

/* @draft 0x004398F5 ff7 func_004398F5 */
void func_004398F5(int arg0, int arg1, int arg2, int arg3)
{
    func_0043927D(arg0, arg1, D_00BD2828[arg1].f31, D_00BD2828[arg1].f1A, arg2, arg3);
    func_0043927D(arg0, arg1, D_00BD2828[arg1].f32, D_00BD2828[arg1].f1C, arg2, arg3);
}
