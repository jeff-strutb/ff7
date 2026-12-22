#include "game.h"

/* @draft 0x00455920 ff7 func_00455920 */
void func_00455920(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00A2A124) {
        local_E4o = 5;
        local_4i = (S_00428FFC_mC *)D_007D90C8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/TOSEKI", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00A2A124, local_18e);
    }
}

/* @draft 0x004559B0 ff7 func_004559B0 */
void func_004559B0(int arg0, int arg1)
{
    func_00455920();
    func_004559CA(arg0, arg1);
}

/* @draft 0x004559CA ff7 func_004559CA */
void func_004559CA(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 4, (int)func_00455AAF);
    func_00430CA2(355, arg1, 0);
    func_004559FF();
}

/* @draft 0x004559FF ff7 func_004559FF */
void func_004559FF(void)
{
    s16 local_34h[2];
    s16 local_30g;
    int local_2Ch[8];
    s16 local_Cg;
    s16 local_8g[2];
    s16 local_4i;

    for (local_Cg = 0; local_Cg < 20; local_Cg++) {
        D_00A2A080[local_Cg].f04 = 0;
        D_00A2A080[local_Cg].f02 = 0;
        D_00A2A080[local_Cg].f00 = 0;
        local_8g[0] = 0;
        local_8g[1] = 0;
        local_4i = 600;
        local_34h[0] = rand();
        local_34h[1] = rand();
        local_30g = 0;
        func_00662598((P_009E5084 *)(int)local_34h, (S_005D2B8F_C *)(int)local_2Ch);
        func_006617FF((S_005D2B8F_C *)(int)local_2Ch, (P_009E5084 *)(int)local_8g, (P_00BADF18 *)((int)&D_00A29FE0[0].f00 + local_Cg * 8));
    }
}

/* @draft 0x00455AAF ff7 func_00455AAF */
void func_00455AAF(int arg0, int arg1)
{
    S_00455AAF_m4 *local_4i;

    local_4i = (S_00455AAF_m4 *)(func_005BEBC0((int)func_00455B30) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f3A, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f35, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1E = arg1;
    local_4i->f1C = arg0;
}

/* @draft 0x00455B30 ff7 func_00455B30 */
void func_00455B30(void)
{
    s16 local_44j[2];
    s16 local_40i;
    int unused_3Ce;
    s16 local_38c[2];
    s16 local_34e;
    int local_30c[8];
    S_00455B30_m10 *local_10a;
    int unused_Ca;
    s16 local_8h;
    S_00455B30_m4 *local_4i;

    local_4i = (S_00455B30_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_10a = (S_00455B30_m10 *)(func_005BEBC0((int)func_00455EFB) * 32 + (int)&D_00BECDC8[0].f00);
            local_10a->f04 = local_4i->f04;
            local_10a->f06 = local_4i->f06;
            local_10a->f08 = local_4i->f08;
            local_10a->f0C = (local_4i->f0C - local_4i->f04) / 20;
            local_10a->f0E = (local_4i->f0E - local_4i->f06) / 20;
            local_10a->f10 = (local_4i->f10 - local_4i->f08) / 20;
            local_10a = (S_00455B30_m10 *)(func_005BEBC0((int)func_00455D86) * 32 + (int)&D_00BECDC8[0].f00);
            local_10a->f04 = local_4i->f04;
            local_10a->f06 = local_4i->f06;
            local_10a->f08 = local_4i->f08;
            local_10a->f0C = 0;
            local_10a->f0E = 0xffb0;
            local_10a->f10 = 0;
        }
        if (local_4i->f02 == 20) {
            for (local_8h = 0; local_8h < 10; local_8h++) {
                local_10a = (S_00455B30_m10 *)(func_005BEBC0((int)func_00455D86) * 32 + (int)&D_00BECDC8[0].f00);
                local_10a->f04 = local_4i->f0C;
                local_10a->f06 = local_4i->f0E;
                local_10a->f08 = local_4i->f10;
                local_38c[0] = 0;
                local_38c[1] = 0;
                local_34e = 400;
                local_44j[0] = rand();
                local_44j[1] = rand();
                local_40i = 0;
                func_00662598((P_009E5084 *)(int)local_44j, (S_005D2B8F_C *)(int)local_30c);
                func_006617FF((S_005D2B8F_C *)(int)local_30c, (P_009E5084 *)(int)local_38c, (P_00BADF18 *)((int)local_10a + 12));
            }
            func_005C00C8(local_4i->f1C);
            func_00430CA2(20, local_4i->f1C, 0);
        }
        local_4i->f02++;
        if (local_4i->f02 == 30) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00455D86 ff7 func_00455D86 */
void func_00455D86(void)
{
    S_00455D86_m4 *local_4i;

    local_4i = (S_00455D86_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007D9130 = func_00688985(4, D_00A2A124);
    D_007D9134 = func_00688945(4, D_00A2A124);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_007D913C = local_4i->f02;
    D_00A2A120 = func_005D1F6B((S_005D1F6B_8 *)&D_007D9130, D_00BD27D8 + 112, 12, D_00A2A120);
    if (D_00DB2454) {
    } else {
        local_4i->f0C = local_4i->f0C * 192 / 256;
        local_4i->f0E = local_4i->f0E * 192 / 256;
        local_4i->f10 = local_4i->f10 * 192 / 256;
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        if (D_007D9130) {
            local_4i->f02++;
            if (local_4i->f02 == D_007D9130->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x00455EFB ff7 func_00455EFB */
void func_00455EFB(void)
{
    int local_6C[8];
    int local_4Ck[4];
    int local_3C[2];
    int local_34e[2];
    int unused_2C;
    s16 local_28a;
    S_00455EFB_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_00455EFB_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_24o->f02 < 20) {
        D_00A2A128 = -local_24o->f02 * 128;
        func_00662598((P_009E5084 *)&D_00A2A128, (S_005D2B8F_C *)(int)local_4Ck);
        func_00662E50((S_005D2B8F_C *)(int)local_4Ck, (P_00A97BB4 *)D_007D9150);
        *(int *)((char *)local_3C + 2) = local_24o->f04;
        *(int *)((char *)local_3C + 6) = local_24o->f06 - (func_00661FF8(local_24o->f02 * 102) * 0x7d0 >> 12);
        *(int *)((char *)local_34e + 2) = local_24o->f08;
        func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_4Ck, (S_00660E0B_8 *)(int)local_20m);
        func_00663133((S_00663133_8 *)(int)local_20m);
        func_006631C7((S_00660E0B_8 *)(int)local_20m);
        func_00666D40();
        func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(0, D_00A2A124));
        func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(1, D_00A2A124));
        func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(2, D_00A2A124));
        func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(3, D_00A2A124));
        D_00A2A120 = (S_0044246C_m50 *)func_00456920((S_00456920_8 *)D_007D9140, D_00BD27D8 + 112, 12, (int)D_00A2A120);
    } else {
        local_28a = local_24o->f02 - 20;
        D_007D9144 = 8;
        D_007D914A = 128 - local_28a * 16;
        func_00662598((P_009E5084 *)&D_00A2A128, (S_005D2B8F_C *)(int)local_4Ck);
        func_00662E50((S_005D2B8F_C *)(int)local_4Ck, (P_00A97BB4 *)D_007D9150);
        *(int *)((char *)local_3C + 2) = local_24o->f04;
        *(int *)((char *)local_3C + 6) = local_24o->f06;
        *(int *)((char *)local_34e + 2) = local_24o->f08;
        func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_4Ck, (S_00660E0B_8 *)(int)local_20m);
        D_00A2A130 = local_28a * 256;
        func_00662598((P_009E5084 *)&D_00A2A130, (S_005D2B8F_C *)(int)local_6C);
        func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(0, D_00A2A124));
        func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(1, D_00A2A124));
        func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(2, D_00A2A124));
        func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(3, D_00A2A124));
        D_00A2A120 = (S_0044246C_m50 *)func_0045623A((S_0045623A_8 *)D_007D9140, D_00BD27D8 + 112, 12, (int)D_00A2A120, (S_0045623A_18 *)&D_00A2A080[0].f00, (S_005D2B8F_C *)(int)local_20m, (S_005D2B8F_C *)(int)local_6C);
    }
    if (D_00DB2454) {
    } else {
        if (local_24o->f02 < 20) {
            local_24o->f04 += local_24o->f0C;
            local_24o->f06 += local_24o->f0E;
            local_24o->f08 += local_24o->f10;
        } else {
            func_00456F17();
        }
        local_24o->f02++;
        if (local_24o->f02 == 28) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0045623A ff7 func_0045623A */
S_0045623A_m40 *func_0045623A(S_0045623A_8 *arg0, int arg1, int arg2, int arg3, S_0045623A_18 *arg4, S_005D2B8F_C *arg5, S_005D2B8F_C *arg6)
{
    int local_4Cl;
    S_00663133_8 *local_48j;
    int unused_44c;
    S_0045623A_m40 *local_40i;
    int local_3Ci;
    P_00A9D7E0 *local_38f;
    S_0045623A_m34 *local_34;
    s16 local_30e;
    int local_2Ch[2];
    S_0045623A_m40 *local_24b;
    int unused_20m;
    int local_1Cc;
    S_0045623A_m18 *local_18a;
    int local_14n;
    s16 local_10o;
    S_0045623A_mC *local_Ck;
    int unused_8l;
    S_0045623A_m4 *local_4i;

    local_38f = (P_00A9D7E0 *)func_00660AC0(192);
    local_48j = (S_00663133_8 *)((int)local_38f + 40);
    local_14n = (int)arg0->f00 + 4;
    local_34 = (S_0045623A_m34 *)(local_14n + *arg0->f00);
    local_40i = (S_0045623A_m40 *)func_00666D07();
    local_1Cc = local_34->f00;
    *(int *)&local_34 += 2;
    local_10o = local_34->f00 & 0x19f | arg0->f0C;
    *(int *)&local_34 += 2;
    local_4i = (S_0045623A_m4 *)(local_14n + local_34->f00);
    local_Ck = (S_0045623A_mC *)(local_14n + local_34->f02);
    local_18a = (S_0045623A_m18 *)(local_14n + local_34->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        local_38f->f20 = (local_4i->f00 + local_Ck->f00 + local_18a->f00) / 3;
        local_38f->f22 = (local_4i->f02 + local_Ck->f02 + local_18a->f02) / 3;
        local_38f->f24 = (local_4i->f04 + local_Ck->f04 + local_18a->f04) / 3;
        local_38f->f00 = local_4i->f00 - local_38f->f20;
        local_38f->f02 = local_4i->f02 - local_38f->f22;
        local_38f->f04 = local_4i->f04 - local_38f->f24;
        local_38f->f08 = local_Ck->f00 - local_38f->f20;
        local_38f->f0A = local_Ck->f02 - local_38f->f22;
        local_38f->f0C = local_Ck->f04 - local_38f->f24;
        local_38f->f10 = local_18a->f00 - local_38f->f20;
        local_38f->f12 = local_18a->f02 - local_38f->f22;
        local_38f->f14 = local_18a->f04 - local_38f->f24;
        arg6->f12 = local_38f->f20 + arg4->f00;
        arg6->f16 = local_38f->f22 + arg4->f02;
        arg6->f1A = local_38f->f24 + arg4->f04;
        arg4++;
        func_00661945(arg5, (char *)arg6, (S_00660E0B_8 *)local_48j);
        func_00663133(local_48j);
        func_006631C7((S_00660E0B_8 *)local_48j);
        func_00666D40();
        func_0066749B(local_38f, (P_00A488B4 *)((int)local_38f + 8), (P_00A488B4 *)((int)local_38f + 16));
        func_006674CD();
        local_4i = (S_0045623A_m4 *)(local_14n + local_34->f10);
        local_Ck = (S_0045623A_mC *)(local_14n + local_34->f12);
        local_18a = (S_0045623A_m18 *)(local_14n + local_34->f14);
        func_0066750E((int *)(int)local_2Ch);
        if (!(local_2Ch[0] & 0x60000)) {
            local_40i->f00 = 0x7000000;
            func_0066752E((int *)(int)&local_4Cl);
            local_40i->f0C = local_34->f08;
            local_40i->f14 = local_34->f0C;
            local_40i->f1C = local_34->f0E;
            local_40i->f16 = local_10o;
            if (arg0->f04 & 0x80) {
                local_30e = local_34->f06 & 0xff;
                local_40i->f04 = local_30e << 16 | 0x24000000 | local_30e * 256 | local_30e;
            } else {
                local_30e = arg0->f0A;
                local_40i->f04 = local_30e << 16 | 0x24000000 | local_30e * 256 | local_30e;
            }
            *(u8 *)((char *)local_40i + 7) |= arg0->f04 & 8 ? 2 : 0;
            func_00669EEE((S_00669EEE_m64 *)local_40i);
        }
        *(int *)&local_34 += 16;
    }
    *(int *)&local_34 += 4;
    local_1Cc = local_34->f00;
    *(int *)&local_34 += 4;
    local_24b = local_40i;
    local_4i = (S_0045623A_m4 *)(local_14n + local_34->f00);
    local_Ck = (S_0045623A_mC *)(local_14n + local_34->f02);
    local_18a = (S_0045623A_m18 *)(local_14n + local_34->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        local_38f->f20 = (local_4i->f00 + local_Ck->f00 + local_18a->f00) / 3;
        local_38f->f22 = (local_4i->f02 + local_Ck->f02 + local_18a->f02) / 3;
        local_38f->f24 = (local_4i->f04 + local_Ck->f04 + local_18a->f04) / 3;
        local_38f->f00 = local_4i->f00 - local_38f->f20;
        local_38f->f02 = local_4i->f02 - local_38f->f22;
        local_38f->f04 = local_4i->f04 - local_38f->f24;
        local_38f->f08 = local_Ck->f00 - local_38f->f20;
        local_38f->f0A = local_Ck->f02 - local_38f->f22;
        local_38f->f0C = local_Ck->f04 - local_38f->f24;
        local_38f->f10 = local_18a->f00 - local_38f->f20;
        local_38f->f12 = local_18a->f02 - local_38f->f22;
        local_38f->f14 = local_18a->f04 - local_38f->f24;
        arg6->f12 = local_38f->f20 + arg4->f00;
        arg6->f16 = local_38f->f22 + arg4->f02;
        arg6->f1A = local_38f->f24 + arg4->f04;
        arg4++;
        func_00661945(arg5, (char *)arg6, (S_00660E0B_8 *)local_48j);
        func_00663133(local_48j);
        func_006631C7((S_00660E0B_8 *)local_48j);
        func_00666D40();
        func_0066749B(local_38f, (P_00A488B4 *)((int)local_38f + 8), (P_00A488B4 *)((int)local_38f + 16));
        func_006674CD();
        local_4i = (S_0045623A_m4 *)(local_14n + local_34->f14);
        local_Ck = (S_0045623A_mC *)(local_14n + local_34->f16);
        local_18a = (S_0045623A_m18 *)(local_14n + local_34->f18);
        func_0066750E((int *)(int)local_2Ch);
        if (!(local_2Ch[0] & 0x60000)) {
            local_24b->f00 = 0x6000000;
            func_0066752E((int *)(int)&local_4Cl);
            func_0066BDE1((S_0066BCF7_8 *)((int)local_34 + 8), (S_0066BCF7_8 *)((int)local_34 + 12), (S_0066BCF7_8 *)((int)local_34 + 16), arg0->f0A, (P_00A76A28 *)((int)local_24b + 4), (P_00A76A28 *)((int)local_24b + 12), (P_00A76A28 *)((int)local_24b + 20));
            *(u8 *)((char *)local_24b + 7) = arg0->f04 & 8 ? 50 : 48;
            func_00669EEE((S_00669EEE_m64 *)local_24b);
        }
        *(int *)&local_34 += 20;
    }
    return local_24b;
}

/* @draft 0x00456920 ff7 func_00456920 */
S_00456920_m34 *func_00456920(S_00456920_8 *arg0, int arg1, int arg2, int arg3)
{
    int local_4Cl;
    S_00456920_m48 *local_48j;
    int unused_44c;
    S_00456920_m48 *local_40i;
    int local_3Ci;
    S_00456920_m38 *local_38f;
    S_00456920_m34 *local_34g;
    int local_30d;
    int local_2Ch;
    S_00456920_m34 *local_28b;
    s16 local_24c;
    int unused_20;
    int local_1Cc;
    P_00A488B4 *local_18a;
    int local_14n;
    s16 local_10o;
    P_00A488B4 *local_Ck;
    int unused_8l;
    P_00A9D7E0 *local_4i;

    local_14n = (int)arg0->f00 + 4;
    local_38f = (S_00456920_m38 *)(local_14n + *arg0->f00);
    local_40i = (S_00456920_m48 *)func_00666D07();
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 2;
    local_10o = local_38f->f00 & 0x19f | arg0->f0C;
    *(int *)&local_38f += 2;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + *(s16 *)((char *)local_38f + 16));
        local_Ck = (P_00A488B4 *)(local_14n + *(s16 *)((char *)local_38f + 18));
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f14);
        func_0066750E((int *)(int)&local_30d);
        if (!(local_30d & 0x60000)) {
            func_00667540((int *)(int)&local_2Ch);
            if (local_2Ch > 0) {
                local_40i->f00 = 0x7000000;
                func_0066752E((int *)(int)&local_4Cl);
                local_40i->f0C = local_38f->f08;
                local_40i->f14 = local_38f->f0C;
                local_40i->f1C = *(s16 *)((char *)local_38f + 14);
                local_40i->f16 = local_10o;
                if (arg0->f04 & 0x80) {
                    local_24c = local_38f->f06 & 0xff;
                    local_40i->f04 = local_24c << 16 | 0x24000000 | local_24c * 256 | local_24c;
                } else {
                    local_40i->f04 = 0x24808080;
                }
                func_00669EEE((S_00669EEE_m64 *)local_40i);
            }
        }
        *(int *)&local_38f += 16;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_48j = local_40i;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f14);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f16);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f18);
        func_0066750E((int *)(int)&local_30d);
        if (!(local_30d & 0x60000)) {
            func_00667540((int *)(int)&local_2Ch);
            if (local_2Ch >= 0) {
                func_006674EE((S_006670D7_8 *)(local_14n + local_38f->f06));
                func_006674FB();
                func_0066752E((int *)(int)&local_4Cl);
                local_48j->f00 = 0x9000000;
                local_48j->f0C = local_38f->f08;
                local_48j->f14 = local_38f->f0C;
                local_48j->f1C = *(s16 *)((char *)local_38f + 14);
                local_48j->f24 = local_38f->f10;
                local_48j->f16 = local_10o;
                if (arg0->f04 & 0x80) {
                    local_24c = *(s16 *)((char *)local_38f + 18) & 0xff;
                    local_48j->f04 = local_24c << 16 | 0x2c000000 | local_24c * 256 | local_24c;
                } else {
                    local_48j->f04 = 0x2c808080;
                }
                func_00669EEE((S_00669EEE_m64 *)local_48j);
            }
        }
        *(int *)&local_38f += 20;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_28b = (S_00456920_m34 *)local_48j;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f14);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f16);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f18);
        func_0066750E((int *)(int)&local_30d);
        if (!(local_30d & 0x60000)) {
            func_00667540((int *)(int)&local_2Ch);
            if (local_2Ch >= 0) {
                local_28b->f00 = 0x6000000;
                func_0066752E((int *)(int)&local_4Cl);
                local_28b->f04 = local_38f->f08;
                local_28b->f0C = local_38f->f0C;
                local_28b->f14 = local_38f->f10;
                func_00669EEE((S_00669EEE_m64 *)local_28b);
            }
        }
        *(int *)&local_38f += 20;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_34g = local_28b;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f18);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f1A);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f1C);
        func_0066750E((int *)(int)&local_30d);
        if (!(local_30d & 0x60000)) {
            func_00667540((int *)(int)&local_2Ch);
            if (local_2Ch >= 0) {
                func_006674EE((S_006670D7_8 *)(local_14n + local_38f->f06));
                func_006674FB();
                func_0066752E((int *)(int)&local_4Cl);
                local_34g->f00 = 0x8000000;
                local_34g->f04 = local_38f->f08;
                local_34g->f0C = local_38f->f0C;
                local_34g->f14 = local_38f->f10;
                local_34g->f1C = *(int *)((char *)local_38f + 20);
                func_00669EEE((S_00669EEE_m64 *)local_34g);
            }
        }
        *(int *)&local_38f += 24;
    }
    return local_34g;
}

/* @draft 0x00456F17 ff7 func_00456F17 */
void func_00456F17(void)
{
    s16 local_4i;

    for (local_4i = 0; local_4i < 20; local_4i++) {
        D_00A2A080[local_4i].f00 += D_00A29FE0[local_4i].f00;
        D_00A2A080[local_4i].f02 += D_00A29FE0[local_4i].f02;
        D_00A2A080[local_4i].f04 += D_00A29FE0[local_4i].f04;
    }
}
