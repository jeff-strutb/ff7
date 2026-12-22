#include "game.h"

/* @draft 0x005A0110 ff7 func_005A0110 */
void func_005A0110(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BC7120) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_008BF710;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/HITMARK", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BC7120, local_18e);
    }
}

/* @draft 0x005A01A0 ff7 func_005A01A0 */
void func_005A01A0(void)
{
    D_00BC1CA0 = (S_0044246C_m50 *)D_00D7FB00;
    func_005A0110();
    func_005A01C0(0, 0);
}

/* @draft 0x005A01C0 ff7 func_005A01C0 */
void func_005A01C0(int arg0, int arg1)
{
    int local_4i;

    D_00BC7118 = 0;
    D_00BC711A = 0xfc18;
    D_00BC711C = 0xee6c;
    D_00BC1C98 = D_00BC7118 - D_008BF728;
    D_00BC1C9C = D_00BC711C - D_008BF72C;
    D_00BC1C94 = D_00BC1C98 * D_00BC1C98 + D_00BC1C9C * D_00BC1C9C + (-0x895440) >> 12;
    for (local_4i = 0; local_4i < 600; local_4i++) {
        D_00BC1CB0[local_4i].f00 = 0;
    }
    func_005BEBC0((int)func_005A053E);
    func_005BEBC0((int)func_005A02AB);
    func_0043927D(0, 4, 19, 0x5dc, 0, 45);
    func_0043927D(0, 4, 35, 0x5dc, 0, 45);
}

/* @draft 0x005A02AB ff7 func_005A02AB */
void func_005A02AB(void)
{
    int local_Cb;
    s16 *local_8;
    int local_4i;

    local_8 = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = 0;
    for (local_Cb = 0; local_Cb < 600; local_Cb++) {
        if (D_00BC1CB0[local_Cb].f00) {
            func_005A0334((S_005A0334_8 *)(local_Cb * 36 + (int)&D_00BC1CB0[0].f00));
            local_4i++;
        }
    }
    if (!local_4i && D_00BF756C <= 2) {
        *local_8 = 0xffff;
    }
}

/* @draft 0x005A0334 ff7 func_005A0334 */
void func_005A0334(S_005A0334_8 *arg0)
{
    int *local_14i;
    S_00663133_8 *local_10d;
    int *local_Cf;
    int local_8f;
    S_0044246C_m50 *local_4i;

    local_10d = (S_00663133_8 *)func_00660AC0(0);
    local_14i = (int *)((int)local_10d + 30);
    local_Cf = (int *)((int)local_14i + 4);
    func_00662598((P_009E5084 *)((int)arg0 + 20), (S_005D2B8F_C *)local_10d);
    local_10d->f12 = arg0->f04;
    local_10d->f16 = arg0->f06;
    local_10d->f1A = arg0->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_10d, (S_00660E0B_8 *)local_10d);
    func_00663133(local_10d);
    func_006631C7((S_00660E0B_8 *)local_10d);
    func_00666D40();
    local_4i = D_00BC1CA0;
    func_0066749B((P_00A9D7E0 *)D_008BF730, (P_00A488B4 *)D_008BF738, (P_00A488B4 *)D_008BF740);
    func_006674CD();
    func_0066750E(local_Cf);
    if (!(*local_Cf & 0x60000)) {
        local_8f = arg0->f00 * 128 / 15;
        local_8f = local_8f << 16 | 0x22000000 | local_8f * 256 | local_8f;
        func_0066752E(local_14i);
        local_4i->f00 = 0x4000000;
        local_4i->f04 = local_8f;
        func_00669EEE((S_00669EEE_m64 *)local_4i);
    }
    if (1) {
        arg0->f04 += arg0->f0C;
        arg0->f06 += arg0->f0E;
        arg0->f08 += arg0->f10;
        arg0->f0C = arg0->f0C * 0xc00 >> 12;
        arg0->f0E = arg0->f0E + 200;
        arg0->f10 = arg0->f10 * 0xc00 >> 12;
        arg0->f14 += arg0->f1C;
        arg0->f16 += arg0->f1E;
        arg0->f18 += arg0->f20;
        arg0->f00--;
    }
}

/* @draft 0x005A053E ff7 func_005A053E */
void func_005A053E(void)
{
    S_005A053E_m10 *local_10i;
    S_005A053E_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_005A053E_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (0) {
    } else {
        if (local_Cd->f02 < 45 && !(local_Cd->f02 % 1)) {
            local_8e = local_Cd->f02 * 0x500 / 45;
            D_00BC7110 = func_00661FF8(local_8e - 768);
            D_00BC7112 = rand() % 512 - 256;
            D_00BC7114 = func_00661FBD(local_8e - 768);
            D_00BC1C80 = func_005A0BE3((S_005A0BE3_8 *)&D_00BC7110, (S_005A0BE3_C *)&D_00BC1C88, (S_005A0BE3_10 *)D_00BC1CA8);
            if (!D_00BC1C80) {
                func_005A0A30((S_005A0A30_8 *)&D_00BC1C88, (P_009E5084 *)&D_00BC7110);
                func_005A0A30((S_005A0A30_8 *)D_00BC1CA8, (P_009E5084 *)&D_00BC7110);
                if (!(local_Cd->f02 & 1)) {
                    func_005A0889((S_005A0889_8 *)&D_00BC1C88);
                    func_005A0889((S_005A0889_8 *)D_00BC1CA8);
                }
                if (!D_00BC713C) {
                    func_005BFF63(41, func_005C0035((P_009E5084 *)&D_00BC1C88), 551);
                    D_00BC713C = 1;
                }
            } else {
                local_4i = (-0xce4 - D_00BC7118 << 12) / D_00BC7110;
                D_00BC1C8C = D_00BC711C + (D_00BC7114 * local_4i >> 12);
                if (D_00BC1C8C > -0xdac && D_00BC1C8C < 700) {
                    D_00BC1C88 = 0xf31c;
                    D_00BC1C8A = D_00BC711A + (D_00BC7112 * local_4i >> 12);
                    local_10i = (S_005A053E_m10 *)(func_005BEBC0((int)func_005A07A9) * 32 + (int)&D_00BECDC8[0].f00);
                    *(Block8 *)((char *)local_10i + 4) = *(Block8 *)&D_00BC1C88;
                    local_10i->f14 = 0x4000;
                }
                if (!D_00BC713C) {
                    func_005BFF63(40, func_005C0035((P_009E5084 *)&D_00BC1C88), 487);
                }
            }
        }
        local_Cd->f02++;
        if (local_Cd->f02 >= 45) {
            local_Cd->f00 = 0xffff;
        }
    }
}

/* @draft 0x005A07A9 ff7 func_005A07A9 */
void func_005A07A9(void)
{
    S_005A07A9_m4 *local_4i;

    local_4i = (S_005A07A9_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008BF748 = func_00688985(0, D_00BC7120);
    D_008BF74C = func_00428470(3, D_0099F688);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f14, local_4i->f14 * -32 >> 12);
    D_008BF754 = local_4i->f02 + 4 | 0x8000;
    D_00BC1CA0 = func_005D1F6B((S_005D1F6B_8 *)&D_008BF748, D_00BD27D8 + 112, 12, D_00BC1CA0);
    if (1) {
        local_4i->f06 = local_4i->f06;
        local_4i->f02++;
        if (local_4i->f02 >= 4) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005A0889 ff7 func_005A0889 */
void func_005A0889(S_005A0889_8 *arg0)
{
    int local_7Cm[4];
    int local_6Cj[2];
    int local_64h[2];
    int local_5Ci;
    int local_58c;
    s16 local_54d[2];
    s16 local_50b[30];
    s16 local_14p[2];
    s16 local_10a;
    S_005A0889_mC *local_Cj;
    int local_8h;
    int local_4i;

    local_14p[0] = arg0->f00 - D_008BF728;
    local_14p[1] = 0;
    local_10a = arg0->f04 - D_008BF72C;
    func_005D2B8F((P_00A76A1C *)(int)local_14p, (S_005D2B8F_C *)(int)local_7Cm);
    *(int *)((char *)local_6Cj + 2) = arg0->f00;
    *(int *)((char *)local_6Cj + 6) = arg0->f02;
    *(int *)((char *)local_64h + 2) = arg0->f04;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_7Cm, (S_00660E0B_8 *)(int)local_7Cm);
    func_00663133((S_00663133_8 *)(int)local_7Cm);
    func_006631C7((S_00660E0B_8 *)(int)local_7Cm);
    func_00666D40();
    for (local_58c = 0; local_58c < 8; local_58c++) {
        local_5Ci = rand() % 500 + 1000;
        *(s16 *)((char *)local_54d + local_58c * 8) = func_00661FF8((local_58c << 12) / 8) * local_5Ci >> 12;
        *(s16 *)((char *)local_54d + local_58c * 8 + 2) = func_00661FBD((local_58c << 12) / 8) * local_5Ci >> 11;
        *(s16 *)((char *)local_50b + local_58c * 8) = 0;
    }
    local_Cj = (S_005A0889_mC *)D_00BC1CA0;
    for (local_58c = 0; local_58c < 8; local_58c++) {
        local_Cj->f00 = 0x6000000;
        func_00667651((P_00A9D7E0 *)((int)local_54d + local_58c * 8), (P_00A488B4 *)((int)local_54d + (local_58c + 1 & 7) * 8), (P_00A488B4 *)D_00BC7128, (int)&local_4i, (int *)(int)&local_8h);
        local_Cj->f04 = 0x32000000;
        local_Cj->f0C = 0x30000000;
        local_Cj->f14 = 0x30808080;
        func_00669EEE((S_00669EEE_m64 *)local_Cj);
    }
    D_00BC1CA0 = (S_0044246C_m50 *)local_Cj;
}

/* @draft 0x005A0A30 ff7 func_005A0A30 */
void func_005A0A30(S_005A0A30_8 *arg0, P_009E5084 *arg1)
{
    int local_2Cl[8];
    S_005A0A30_mC *local_Cd;
    int local_8e;
    S_005A0A30_m4 *local_4i;

    for (local_8e = 0; local_8e < 20; local_8e++) {
        local_Cd = func_005A0B8C();
        local_Cd->f04 = arg0->f00;
        local_Cd->f06 = arg0->f02;
        local_Cd->f08 = arg0->f04;
        D_00BC7132 = rand() % 0x700 - 896;
        D_00BC7130 = rand() % 0x700 - 896;
        func_00662598((P_009E5084 *)&D_00BC7130, (S_005D2B8F_C *)(int)local_2Cl);
        func_00662E50((S_005D2B8F_C *)(int)local_2Cl, (P_00A97BB4 *)D_008BF758);
        func_006617FF((S_005D2B8F_C *)(int)local_2Cl, arg1, (P_00BADF18 *)((int)local_Cd + 12));
        local_Cd->f18 = 0;
        local_Cd->f16 = 0;
        local_Cd->f14 = 0;
        local_Cd->f1C = (rand() & 0x3ff) - 512;
        local_Cd->f1E = (rand() & 0x3ff) - 512;
        local_Cd->f20 = (rand() & 0x3ff) - 512;
    }
    local_4i = (S_005A0A30_m4 *)(func_005BEBC0((int)func_005A07A9) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_4i + 4) = *(Block8 *)arg0;
    local_4i->f14 = 0x1000;
}

/* @draft 0x005A0B8C ff7 func_005A0B8C */
S_005A0A30_mC *func_005A0B8C(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 600; local_4i++) {
        if (!D_00BC1CB0[local_4i].f00) {
            D_00BC1CB0[local_4i].f00 = 15;
            return (S_005A0A30_mC *)(local_4i * 36 + (int)&D_00BC1CB0[0].f00);
        }
    }
    return (S_005A0A30_mC *)&D_00BC1CB0[0].f00;
}

/* @draft 0x005A0BE3 ff7 func_005A0BE3 */
int func_005A0BE3(S_005A0BE3_8 *arg0, S_005A0BE3_C *arg1, S_005A0BE3_10 *arg2)
{
    int local_8a;
    int local_4i;

    D_00BC1C90 = (arg0->f00 * D_00BC1C98 + arg0->f04 * D_00BC1C9C) * 2 >> 12;
    local_8a = D_00BC1C90 * D_00BC1C90 - (D_00BC1C94 << 14);
    if (local_8a < 0) {
        return -1;
    }
    local_8a = func_006631F6(local_8a);
    local_4i = (-D_00BC1C90 - local_8a) / 2;
    arg1->f00 = D_00BC7118 + (arg0->f00 * local_4i >> 12);
    arg1->f02 = D_00BC711A + (arg0->f02 * local_4i >> 12);
    arg1->f04 = D_00BC711C + (arg0->f04 * local_4i >> 12);
    local_4i = (-D_00BC1C90 + local_8a) / 2;
    arg2->f00 = D_00BC7118 + (arg0->f00 * local_4i >> 12);
    arg2->f02 = D_00BC711A + (arg0->f02 * local_4i >> 12);
    arg2->f04 = D_00BC711C + (arg0->f04 * local_4i >> 12);
    return 0;
}
