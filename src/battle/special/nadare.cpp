#include "game.h"

/* @draft 0x00528F60 ff7 func_00528F60 */
void func_00528F60(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B4FAA8) {
        local_E4o = 7;
        local_4i = (S_00428FFC_mC *)D_00894BD0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/NADARE", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B4FAA8, local_18e);
    }
}

/* @draft 0x00528FF0 ff7 func_00528FF0 */
void func_00528FF0(int arg0, int arg1)
{
    *(Block756 *)&D_00894C60 = *(Block756 *)D_00894F58;
    func_00528F60();
    D_0089524C = 1;
    D_00B4F990 = 0x2000;
    D_00B4F994 = 0;
    D_00B4F998 = 0x5000;
    D_00B4F588 = 0;
    func_0052904F(arg0, arg1);
}

/* @draft 0x0052904F ff7 func_0052904F */
void func_0052904F(int arg0, int arg1)
{
    S_0052904F_m4 *local_4i;

    local_4i = (S_0052904F_m4 *)(func_005BEBC0((int)func_00529257) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f1C = arg1;
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)((int)local_4i + 4));
    func_005BFE39(arg0, (S_005BFE39_C *)((int)local_4i + 12));
    if (local_4i->f08 > local_4i->f10) {
        D_0089524C *= -1;
    }
    D_00B4F9A4 = arg0;
    func_005290FC();
    func_00430CA2(395, arg1, 64);
}

/* @draft 0x005290FC ff7 func_005290FC */
void func_005290FC(void)
{
    s16 local_1Ck;
    s16 local_18f;
    s16 *local_14d;
    s16 local_10c;
    int local_Ch;
    s16 local_8g;
    S_005290FC_m4 *local_4i;

    for (local_18f = 0; local_18f < 36; local_18f++) {
        D_00B4F488[local_18f] = 0;
        D_00B4F590[local_18f].f04 = 0;
        D_00B4F590[local_18f].f02 = 0;
        D_00B4F590[local_18f].f00 = 0;
    }
    local_Ch = (int)D_00894C64;
    local_14d = (s16 *)(local_Ch + D_00894C60);
    local_14d += 2;
    for (local_18f = 0; local_18f < 36; local_18f++) {
        local_10c = 0x8000;
        for (local_1Ck = 0; local_1Ck < 36; local_1Ck++) {
            if (!D_00B4F488[local_1Ck]) {
                local_4i = (S_005290FC_m4 *)(local_Ch + local_14d[local_1Ck * 8]);
                if (local_4i->f02 > local_10c) {
                    local_10c = local_4i->f02;
                    local_8g = local_1Ck;
                }
            }
        }
        D_00B4F9A8[local_18f] = local_8g;
        D_00B4F488[local_8g] = 1;
    }
    for (local_18f = 0; local_18f < 36; local_18f++) {
        D_00B4F488[local_18f] = 0;
    }
}

/* @draft 0x00529257 ff7 func_00529257 */
void func_00529257(void)
{
    int unused_58c[13];
    S_00529257_m24 *local_24f;
    int unused_20p;
    s16 local_1Cf;
    int unused_18k[3];
    S_00529257_mC *local_Cj;
    int unused_8l[2];

    local_Cj = (S_00529257_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_Cj->f02) {
            local_24f = (S_00529257_m24 *)(func_005BEBC0((int)func_0052A129) * 32 + (int)&D_00BECDC8[0].f00);
            local_24f->f04 = 0;
            local_24f->f08 = D_0089524C * -0x2000;
            local_24f->f06 = 0;
            local_24f->f10 = D_0089524C * 1000;
        }
        if (local_Cj->f02 > 86 && local_Cj->f02 < 94) {
            for (local_1Cf = 0; local_1Cf < 10; local_1Cf++) {
                if (D_00B4F9A4 & 1 << local_1Cf) {
                    local_24f = (S_00529257_m24 *)(func_005BEBC0((int)func_0052A056) * 32 + (int)&D_00BECDC8[0].f00);
                    func_005D2D70(local_1Cf, D_00BD2828[local_1Cf].f2B, (P_00BADF18 *)((int)local_24f + 4));
                    local_24f->f04 += rand() % 600 - 300;
                    local_24f->f06 += rand() % 600 - 300;
                    local_24f->f08 += rand() % 600 - 300;
                }
            }
        }
        if (local_Cj->f02 == 40) {
            for (local_1Cf = 0; local_1Cf < 10; local_1Cf++) {
                if (D_00B4F9A4 & 1 << local_1Cf) {
                    local_24f = (S_00529257_m24 *)(func_005BEBC0((int)func_00529685) * 32 + (int)&D_00BECDC8[0].f00);
                    func_005D2D70(local_1Cf, D_00BD2828[local_1Cf].f2B, (P_00BADF18 *)((int)local_24f + 4));
                }
            }
            func_005BEBC0((int)func_00529512);
            func_00430CA2(393, -1, 64);
        }
        if (local_Cj->f02 == 90) {
            for (local_1Cf = 0; local_1Cf < 10; local_1Cf++) {
                if (D_00B4F9A4 & 1 << local_1Cf) {
                    func_005C00C8(local_1Cf);
                }
            }
        }
        local_Cj->f02++;
        if (local_Cj->f02 == 100) {
            local_Cj->f00 = 0xffff;
        }
    }
}

/* @draft 0x00529512 ff7 func_00529512 */
void func_00529512(void)
{
    s16 local_10i;
    s16 *local_Cd;
    S_00529512_m8 *local_8e;
    int local_4i;

    local_8e = (S_00529512_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_8e->f02 == 30) {
            func_00430CA2(394, -1, 64);
        }
        if (local_8e->f02 >= 30) {
            if (D_00B4F588 != 36) {
                for (local_10i = 0; local_10i < 2; local_10i++, D_00B4F588++) {
                    D_00B4F488[D_00B4F9A8[D_00B4F588]] = 1;
                }
            }
            local_4i = (int)D_00894C64;
            local_Cd = (s16 *)(local_4i + D_00894C60);
            local_Cd += 2;
            for (local_10i = 0; local_10i < 36; local_10i++) {
                if (D_00B4F488[local_10i] == 1) {
                    D_00B4F590[local_10i].f02 += 40;
                    if (local_Cd[local_10i * 8 + 3]) {
                        local_Cd[local_10i * 8 + 3] -= 16;
                    }
                }
            }
        }
        local_8e->f02++;
        if (local_8e->f02 == 60) {
            local_8e->f00 = 0xffff;
        }
    }
}

/* @draft 0x00529685 ff7 func_00529685 */
void func_00529685(void)
{
    int local_54j[8];
    int local_34i[4];
    int local_24g[2];
    int local_1Ch[2];
    S_00529685_m14 *local_14b;
    int unused_10l;
    s16 local_Ci;
    s16 local_8h;
    S_00529685_m4 *local_4i;

    local_4i = (S_00529685_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00662598((P_009E5084 *)D_00B4FAB0, (S_005D2B8F_C *)(int)local_34i);
    func_00662E50((S_005D2B8F_C *)(int)local_34i, (P_00A97BB4 *)D_00895260);
    *(int *)((char *)local_24g + 2) = local_4i->f04;
    *(int *)((char *)local_24g + 6) = local_4i->f06;
    *(int *)((char *)local_1Ch + 2) = local_4i->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34i, (S_00660E0B_8 *)(int)local_34i);
    func_00662598((P_009E5084 *)D_00B4FAB0, (S_005D2B8F_C *)(int)local_54j);
    func_00662E1F(0, 0, 0);
    func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(5, D_00B4FAA8));
    func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(6, D_00B4FAA8));
    D_00B4F9A0 = func_0052988B((S_0052988B_8 *)D_00895270, D_00BD27D8 + 112, 12, (int)D_00B4F9A0, (S_0052988B_18 *)&D_00B4F590[0].f00, (S_005D2B8F_C *)(int)local_34i, (S_005D2B8F_C *)(int)local_54j);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 >= 30 && local_4i->f02 < 48) {
            local_8h = local_4i->f02 - 30;
            local_14b = (S_00529685_m14 *)(func_005BEBC0((int)func_00529F71) * 32 + (int)&D_00BECDC8[0].f00);
            local_Ci = rand() % 0x1000;
            local_14b->f04 = local_4i->f04 + (func_00661FF8(local_Ci) * 700 >> 12);
            local_14b->f08 = local_4i->f08 + (func_00661FBD(local_Ci) * 700 >> 12);
            local_14b->f06 = -local_8h * 90 + rand() % 400 + (-200);
        }
        local_4i->f02++;
        if (local_4i->f02 == 60) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0052988B ff7 func_0052988B */
S_0052988B_m40 *func_0052988B(S_0052988B_8 *arg0, int arg1, int arg2, int arg3, S_0052988B_18 *arg4, S_005D2B8F_C *arg5, S_005D2B8F_C *arg6)
{
    int local_4Cl;
    S_00663133_8 *local_48j;
    int unused_44c;
    S_0052988B_m40 *local_40i;
    int local_3Ci;
    P_00A9D7E0 *local_38f;
    S_0052988B_m34 *local_34;
    s16 local_30e;
    int local_2Ch[2];
    S_0052988B_m40 *local_24b;
    int unused_20m;
    int local_1Cc;
    S_0052988B_m18 *local_18a;
    int local_14n;
    s16 local_10o;
    S_0052988B_mC *local_Ck;
    int unused_8l;
    S_0052988B_m4 *local_4i;

    local_38f = (P_00A9D7E0 *)func_00660AC0(192);
    local_48j = (S_00663133_8 *)((int)local_38f + 40);
    local_14n = (int)arg0->f00 + 4;
    local_34 = (S_0052988B_m34 *)(local_14n + *arg0->f00);
    local_40i = (S_0052988B_m40 *)func_00666D07();
    local_1Cc = local_34->f00;
    *(int *)&local_34 += 2;
    local_10o = local_34->f00 & 0x19f | arg0->f0C;
    *(int *)&local_34 += 2;
    local_4i = (S_0052988B_m4 *)(local_14n + local_34->f00);
    local_Ck = (S_0052988B_mC *)(local_14n + local_34->f02);
    local_18a = (S_0052988B_m18 *)(local_14n + local_34->f04);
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
        local_4i = (S_0052988B_m4 *)(local_14n + local_34->f10);
        local_Ck = (S_0052988B_mC *)(local_14n + local_34->f12);
        local_18a = (S_0052988B_m18 *)(local_14n + local_34->f14);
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
    local_4i = (S_0052988B_m4 *)(local_14n + local_34->f00);
    local_Ck = (S_0052988B_mC *)(local_14n + local_34->f02);
    local_18a = (S_0052988B_m18 *)(local_14n + local_34->f04);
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
        local_4i = (S_0052988B_m4 *)(local_14n + local_34->f14);
        local_Ck = (S_0052988B_mC *)(local_14n + local_34->f16);
        local_18a = (S_0052988B_m18 *)(local_14n + local_34->f18);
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

/* @draft 0x00529F71 ff7 func_00529F71 */
void func_00529F71(void)
{
    S_00529F71_m4 *local_4i;

    local_4i = (S_00529F71_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00895250 = func_00688985(4, D_00B4FAA8);
    D_00895254 = func_00428470(1, D_0099F688);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_0089525C = local_4i->f02;
    D_00B4F9A0 = (S_0052988B_m40 *)func_005D1F6B((S_005D1F6B_8 *)&D_00895250, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B4F9A0);
    if (D_00DB2454) {
    } else {
        local_4i->f06 += 80;
        if (D_00895250) {
            local_4i->f02++;
            if (local_4i->f02 >= D_00895250->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x0052A056 ff7 func_0052A056 */
void func_0052A056(void)
{
    S_0052A056_m4 *local_4i;

    local_4i = (S_0052A056_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00895290 = func_00688985(3, D_00B4FAA8);
    D_00895294 = func_00688945(3, D_00B4FAA8);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1800, 0);
    D_0089529C = local_4i->f02;
    D_00B4F9A0 = (S_0052988B_m40 *)func_005D1F6B((S_005D1F6B_8 *)&D_00895290, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B4F9A0);
    if (D_00DB2454) {
    } else if (D_00895290) {
        local_4i->f02++;
        if (local_4i->f02 >= D_00895290->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0052A129 ff7 func_0052A129 */
void func_0052A129(void)
{
    s16 local_68j[2];
    s16 local_64;
    int unused_60a[2];
    int local_58f[4];
    int local_48d[2];
    int local_40b[2];
    S_0052A129_m38 *local_38;
    s16 local_34a;
    int unused_30i[2];
    S_0052A129_m28 *local_28l;
    int unused_24g[9];

    local_28l = (S_0052A129_m28 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_64 = 0;
    local_68j[0] = local_64;
    local_68j[1] = D_0089524C * -0x400;
    func_00662598((P_009E5084 *)(int)local_68j, (S_005D2B8F_C *)(int)local_58f);
    func_00662E50((S_005D2B8F_C *)(int)local_58f, (P_00A97BB4 *)&D_00B4F990);
    *(int *)((char *)local_48d + 2) = local_28l->f04;
    *(int *)((char *)local_48d + 6) = local_28l->f06;
    *(int *)((char *)local_40b + 2) = local_28l->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_58f, (S_00660E0B_8 *)(int)local_58f);
    func_00663133((S_00663133_8 *)(int)local_58f);
    func_006631C7((S_00660E0B_8 *)(int)local_58f);
    D_008952AA = local_28l->f02 < 42 ? 128 : (50 - local_28l->f02) * 16;
    D_008952A4 = D_008952AA - 128 ? 8 : 0;
    if (D_008952AA == 128) {
        D_008952A0 = func_00688905(0, D_00B4FAA8);
    } else {
        D_008952A0 = func_00688905(1, D_00B4FAA8);
    }
    D_00B4F9A0 = (S_0052988B_m40 *)func_005D1B14((S_005D1B14_8 *)&D_008952A0, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B4F9A0);
    if (D_00DB2454) {
    } else {
        D_00B4F990 += 300;
        D_00B4F994 += 400;
        if (local_28l->f02 < 15) {
            for (local_34a = 0; local_34a < 6; local_34a++) {
                local_38 = (S_0052A129_m38 *)(func_005BEBC0((int)func_0052A3B0) * 32 + (int)&D_00BECDC8[0].f00);
                local_38->f04 = rand() % 0x4000 - 0x2000;
                local_38->f08 = local_28l->f08;
                local_38->f06 = 0;
            }
        }
        local_28l->f08 += local_28l->f10;
        local_28l->f10 -= D_0089524C * 15;
        D_00BEC852 += 64 - local_28l->f02 % 2 * 128;
        local_28l->f02++;
        if (local_28l->f02 == 50) {
            local_28l->f00 = 0xffff;
        }
    }
}

/* @draft 0x0052A3B0 ff7 func_0052A3B0 */
void func_0052A3B0(void)
{
    S_0052A3B0_m4 *local_4i;

    local_4i = (S_0052A3B0_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00895280 = func_00688985(2, D_00B4FAA8);
    D_00895284 = func_00688945(2, D_00B4FAA8);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x3000, 0);
    D_0089528C = local_4i->f02;
    D_00B4F9A0 = (S_0052988B_m40 *)func_005D1F6B((S_005D1F6B_8 *)&D_00895280, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B4F9A0);
    if (D_00DB2454) {
    } else {
        local_4i->f06 -= 100;
        local_4i->f08 += D_0089524C * 900;
        if (D_00895280) {
            local_4i->f02++;
            if (local_4i->f02 >= D_00895280->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}
