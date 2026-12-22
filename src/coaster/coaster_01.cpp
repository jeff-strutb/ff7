/* @flags /Od /Ob1 /GX */
#include "game.h"

/* The object that draws the coaster: 0xD8 bytes, made by 005EF440 and taken down by 005EF698. */
class S_005E9850_m10 {
public:
    S_005E9850_m10(void);
    ~S_005E9850_m10(void);
    int f00[54];
};

/* An offset of the table D_00C30DF4 as an address, or 0 when it lies past the end. */
inline int EntryAddress(int i)
{
    int offset = D_00C30DF4[i];
    int entry;

    if (offset >= D_00C30DEC) {
        entry = 0;
    } else {
        entry = D_00C30DE8 + offset;
    }
    return entry;
}

/* WHAT IT DOES: Sets up the coaster game: its folder, its drawing object, its tables and its first record.
 * HOW: Goes to the minigame folder and keeps the old one in D_00C30E58, makes the drawing object with new,
 *      takes entry 7 of the offset table, keeps the addresses that func_005EAA63 finds for 0 and 1, and
 *      makes a record through func_005EF28E. The clean-up code at 007AB430 belongs to the new.
 * Entry: none.
 * Exit: nothing; the globals from D_00C30F20 to D_00C30F38 are set. */
/* @draft 0x005E9850 ff7 func_005E9850 */
void func_005E9850(void)
{
    func_0068E7FC((s8 *)func_00407791(), (u8 *)D_00C30E58);
    func_005E9125();
    D_00C30F38 = (int)new S_005E9850_m10;
    D_00C30F20 = EntryAddress(7);
    func_005EAA63(0);
    D_00C30F24 = D_00C30F80;
    func_005EAA63(1);
    D_00C30F28 = D_00C30F80;
    func_005E92FD();
    D_00C30F30 = (int *)func_005EF28E(30, (S_005EF28E_m8 *)D_00C51800, 1200, 50, 3000, 0, 1000, 0);
}

/* @draft 0x005E996B ff7 func_005E996B */
void func_005E996B(S_005EB53F_m68_D4 *arg0, S_005EB53F_m68 *arg1)
{
    s16 local_88i;
    int local_84f;
    s16 local_80h;
    s16 local_7Ch[8];
    int local_6Cf[3];
    S_005E996B_8_0 *local_60d;
    s16 local_5Cd[8];
    int local_4C[8];
    int local_2Cd[4];
    int local_1Ca[4];
    s16 local_Cj;
    s16 local_8h;
    s16 local_4i;

    D_00C30F6A = 0;
    D_00C30F66 = D_00C30F6A;
    D_00C30F62 = D_00C30F66;
    if (arg0->f24 != (int)D_00C51800) {
        func_00661945((S_005D2B8F_C *)(arg0->f24 + 4), (char *)((int)arg0 + 4), (S_00660E0B_8 *)(int)local_4C);
        func_00661945((S_005D2B8F_C *)(int)local_4C, D_00C30F50, (S_00660E0B_8 *)(int)local_2Cd);
    } else {
        func_00661945((S_005D2B8F_C *)((int)arg0 + 4), D_00C30F50, (S_00660E0B_8 *)(int)local_2Cd);
    }
    local_6Cf[0] = arg0->f00->f0C;
    local_60d = arg0->f00;
    ((Object *)D_00C30F38)->func_005F272F((S_005D2B8F_C *)(int)local_2Cd);
    if (D_008F74A8) {
        ((Object *)D_00C30F38)->func_005EF9AA((S_005EF9AA_8 *)(int)local_6Cf);
    }
    ((Object *)D_00C30F38)->func_005EF8CA((int)arg1 + 220, (int *)((int)arg1 + 284));
    local_7Ch[0] = (u32)(arg1->f11C & ~0xffff) >> 16;
    local_5Cd[0] = arg1->f11C & 0xffff;
    local_80h = local_5Cd[0];
    local_4i = local_5Cd[0];
    local_88i = local_7Ch[0];
    local_Cj = local_7Ch[0];
    for (local_8h = 1; local_8h < 6; local_8h++) {
        local_7Ch[local_8h] = (u32)(*(int *)((char *)arg1 + local_8h * 4 + 284) & ~0xffff) >> 16;
        local_5Cd[local_8h] = *(int *)((char *)arg1 + local_8h * 4 + 284) & 0xffff;
        if (local_80h > local_5Cd[local_8h]) {
            local_80h = local_5Cd[local_8h];
        }
        if (local_4i < local_5Cd[local_8h]) {
            local_4i = local_5Cd[local_8h];
        }
        if (local_88i > local_7Ch[local_8h]) {
            local_88i = local_7Ch[local_8h];
        }
        if (local_Cj < local_7Ch[local_8h]) {
            local_Cj = local_7Ch[local_8h];
        }
    }
    local_84f = func_005EEC25((S_005EEC25_8 *)(int)(char *)((char *)local_1Ca + 2));
    if (local_84f) {
        arg1->f2C = 0;
        if (local_4i > D_00C31208 * D_008F747C + D_00C30E34 && (local_80h < D_00C31208 * D_008F747C + D_00C30E34 && (local_Cj > D_00C3120C * D_008F7480 + D_00C30E38 && (local_88i < D_00C3120C * D_008F7480 + D_00C30E38 && D_00C31120 == 1)))) {
            arg1->f2C = 1;
        }
    }
}

/* WHAT IT DOES: Finds the screen places of the ends of two edges of the model at D_00C4E8DC.
 * HOW: Turns the object's matrix into view space, through its parent's when it has one, and gives it
 *      to the drawing object. Then projects two sets of three points and splits each result: the low
 *      half is x and the high half is y.
 * Entry: the object whose matrix is used.
 * Exit: nothing; the eight globals D_00C30FC8 to D_00C311FC hold the points. */
/* @implements 0x005E9C25 ff7 func_005E9C25 */
void func_005E9C25(S_005EB53F_m68_D4 *arg0)
{
    int local_6C;
    int local_68h[3];
    S_005E996B_8_0 *local_5Ci;
    int local_58d[6];
    int local_40l[8];
    int local_20m[8];

    D_00C30F6A = 0;
    D_00C30F66 = D_00C30F6A;
    D_00C30F62 = D_00C30F66;
    if (arg0->f24 != (int)D_00C51800) {
        func_00661945((S_005D2B8F_C *)(arg0->f24 + 4), (char *)((int)arg0 + 4), (S_00660E0B_8 *)(int)local_40l);
        func_00661945((S_005D2B8F_C *)(int)local_40l, D_00C30F50, (S_00660E0B_8 *)(int)local_20m);
    } else {
        func_00661945((S_005D2B8F_C *)((int)arg0 + 4), D_00C30F50, (S_00660E0B_8 *)(int)local_20m);
    }
    local_68h[0] = arg0->f00->f0C;
    local_5Ci = arg0->f00;
    ((Object *)D_00C30F38)->func_005F272F((S_005D2B8F_C *)(int)local_20m);
    if (D_008F74A8) {
        ((Object *)D_00C30F38)->func_005EF9AA((S_005EF9AA_8 *)(int)local_68h);
    }
    local_6C = D_00C4E8DC->f0C;
    ((Object *)D_00C30F38)->func_005EF93A(local_6C, local_58d);
    D_00C30FD8 = (u32)(local_58d[1] & ~0xffff) >> 16;
    D_00C30FC8 = local_58d[1] & 0xffff;
    D_00C30FD4 = (u32)(local_58d[2] & ~0xffff) >> 16;
    D_00C30FD0 = local_58d[2] & 0xffff;
    local_6C = D_00C4E8DC->f0C + 36;
    ((Object *)D_00C30F38)->func_005EF93A(local_6C, local_58d);
    D_00C311F8 = (u32)(local_58d[1] & ~0xffff) >> 16;
    D_00C311FC = local_58d[1] & 0xffff;
    D_00C31128 = (u32)(local_58d[2] & ~0xffff) >> 16;
    D_00C3112C = local_58d[2] & 0xffff;
}

/* @draft 0x005E9DA7 ff7 func_005E9DA7 */
void func_005E9DA7(int *arg0)
{
    int local_10e[3];
    S_005EE83F_mC *local_4i;

    local_10e[0] = *(int *)((char *)*arg0 + 12);
    local_4i = (S_005EE83F_mC *)*arg0;
    ((Object *)D_00C30F38)->func_005F272F((S_005D2B8F_C *)((int)arg0 + 4));
    if (D_008F74A8) {
        ((Object *)D_00C30F38)->func_005EFA3A((S_005EFA3A_8 *)(int)local_10e);
    }
}

/* @draft 0x005E9DEE ff7 func_005E9DEE */
void func_005E9DEE(void)
{
    int local_10i;
    u16 local_Cd;
    int local_8e;
    S_005F26C9_8 *local_4i;

    local_10i = Entry_00C30DF4(10);
    if (local_10i >= D_00C30DEC) {
        local_8e = 0;
    } else {
        local_8e = D_00C30DE8 + local_10i;
    }
    if (D_00C41A4C) {
        local_Cd = D_00C4D5F4;
        ((Object *)D_00C30F38)->func_005F272F((S_005D2B8F_C *)D_00C30F50);
        do {
            local_4i = (S_005F26C9_8 *)(local_8e + local_Cd * 36);
            if (D_008F74A8) {
                ((Object *)D_00C30F38)->func_005F03F2(local_4i);
            }
            local_Cd = D_00C41A60[local_Cd].f02;
        } while (local_Cd != 0xffff);
    }
}

/* @draft 0x005E9EA3 ff7 func_005E9EA3 */
void func_005E9EA3(void)
{
    u16 local_4i;

    local_4i = D_00C41A54;
    ((Object *)D_00C30F38)->func_005F272F((S_005D2B8F_C *)D_00C30F50);
    do {
        if (D_008F74A8) {
            ((Object *)D_00C30F38)->func_005EFACA((S_005F26C9_8 *)(D_00C30F24 + local_4i * 8), D_00C30F28 + local_4i * 8);
        }
        local_4i = D_00C38DA0[local_4i].f02;
    } while (local_4i != 0xffff);
}

/* @draft 0x005E9F23 ff7 func_005E9F23 */
void func_005E9F23(S_006613F9_8 *arg0)
{
    func_006613F9(arg0);
    arg0->f12 = -D_00C30F88;
    arg0->f16 = -D_00C30F8C;
    arg0->f1A = -D_00C30F90;
}

/* @draft 0x005E9F5D ff7 func_005E9F5D */
void func_005E9F5D(S_005D2B8F_C *arg0, S_005D2B8F_C *arg1, S_005D2B8F_C *arg2)
{
    float local_5Cm;
    float local_58;
    float local_54h;
    float local_50f;
    float local_4Cf;
    float local_48d;
    int unused_44l;
    int local_40p[12];
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_5Cm = (float)arg1->f12;
    local_58 = (float)arg1->f16;
    local_54h = (float)arg1->f1A;
    func_00661945(arg0, (char *)arg1, (S_00660E0B_8 *)arg2);
    func_00660CBB(arg2, (S_00660CBB_C *)(int)local_40p);
    local_8h = 0;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_0066C8B0((int)local_40p, (int)&local_5Cm, (int)&local_50f);
    arg2->f12 = (int)local_50f + arg0->f12;
    arg2->f16 = (int)local_4Cf + arg0->f16;
    arg2->f1A = (int)local_48d + arg0->f1A;
}

/* @draft 0x005EA009 ff7 func_005EA009 */
S_00660E0B_8 *func_005EA009(S_005EA009_8 *arg0, S_00660E0B_8 *arg1)
{
    int local_140n[16];
    int local_100m[16];
    int local_C0o[16];
    int local_80d[12];
    float local_50a;
    float local_4Cb;
    float local_48m;
    int unused_44g;
    int local_40m[16];

    func_0067B4B3((float)arg0->f00 * 0.087890625f, (S_005EF440_m4 *)(int)local_100m);
    func_0067B511((float)arg0->f02 * 0.087890625f, (S_005EF440_m4 *)(int)local_40m);
    func_0067B56E((float)arg0->f04 * 0.087890625f, (S_005EF440_m4 *)(int)local_C0o);
    func_0066BFDE((int)local_C0o, (int)local_100m, (int)local_140n);
    func_0066BFDE((int)local_140n, (int)local_40m, (int)local_80d);
    func_0066BFAC((S_005EF440_m4 *)(int)local_80d);
    local_50a = (float)arg1->f12;
    local_4Cb = (float)arg1->f16;
    local_48m = (float)arg1->f1A;
    func_00660E0B(arg1, (S_00660E0B_C *)(int)local_80d);
    return arg1;
}

/* @draft 0x005EA104 ff7 func_005EA104 */
void func_005EA104(int arg0, int arg1, S_005EB53F_m68 *arg2, S_005EA104_14 *arg3)
{
    S_005EA104_mDC *local_DCd;
    int local_D8a;
    int local_D4a;
    int local_D0c;
    int unused_CCo;
    int local_C8b;
    int local_C4p;
    int local_C0p;
    int unused_BCo;
    int local_B8a;
    int local_B4;
    int local_B0a;
    int unused_ACn;
    S_005EA104_mA8 *local_A8n;
    int local_A4n;
    int local_A0n;
    int local_9Ch;
    int unused_98k;
    int local_94e;
    int local_90b[4];
    S_005EA104_m80 *local_80;
    int local_7Cf;
    int local_78c;
    int local_74d;
    int unused_70j;
    int local_6Cg;
    int local_68a;
    S_005EA104_m64 *local_64a;
    int local_60a;
    int local_5Ce;
    int local_58b;
    int unused_54l;
    int local_50;
    int local_4Cb;
    int local_48o;
    int local_44p;
    int unused_40j;
    S_005EA104_m3C *local_3Cd;
    int local_38p;
    int local_34n;
    int local_30n;
    int unused_2Cm;
    S_005EA104_m28 *local_28o;
    int local_24o;
    int local_20o;
    int local_1Co;
    int local_18l;
    int unused_14h;
    int local_10m;
    int local_Cl;
    int local_8i;
    int unused_4m;

    local_94e = (u32)(arg0 & ~0xffff) >> 16;
    local_24o = arg0 & 0xffff;
    local_28o = (S_005EA104_m28 *)(D_00C30F20 + local_94e * 8);
    local_80 = (S_005EA104_m80 *)(D_00C30F20 + local_94e * 8 + 8);
    local_50 = local_80->f00 - local_28o->f00;
    local_68a = (local_80->f02 - local_28o->f02) / 32;
    local_6Cg = local_80->f04 - local_28o->f04;
    if (local_50 > 0x800) {
        local_50 -= 0x1000;
    }
    if (local_68a > 0x800) {
        local_68a -= 0x1000;
    }
    if (local_6Cg > 0x800) {
        local_6Cg -= 0x1000;
    }
    if (local_50 < -0x800) {
        local_50 += 0x1000;
    }
    if (local_68a < -0x800) {
        local_68a += 0x1000;
    }
    if (local_6Cg < -0x800) {
        local_6Cg += 0x1000;
    }
    local_50 = local_24o * local_50;
    local_68a = local_24o * local_68a;
    local_6Cg = local_24o * local_6Cg;
    local_50 >>= 16;
    local_68a >>= 16;
    local_6Cg >>= 16;
    local_64a = (S_005EA104_m64 *)(D_00C30F24 + local_94e * 8);
    local_DCd = (S_005EA104_mDC *)(D_00C30F24 + local_94e * 8 + 8);
    local_10m = (local_DCd->f00 - local_64a->f00) * local_24o;
    local_Cl = (local_DCd->f02 - local_64a->f02) * local_24o;
    local_8i = (local_DCd->f04 - local_64a->f04) * local_24o;
    local_20o = local_64a->f00 + (s16)(local_10m >> 16);
    local_1Co = local_64a->f02 + (s16)(local_Cl >> 16);
    local_18l = local_64a->f04 + (s16)(local_8i >> 16);
    local_3Cd = (S_005EA104_m3C *)(D_00C30F28 + local_94e * 8);
    local_A8n = (S_005EA104_mA8 *)(D_00C30F28 + local_94e * 8 + 8);
    local_B8a = (local_A8n->f00 - local_3Cd->f00) * local_24o;
    local_B4 = (local_A8n->f02 - local_3Cd->f02) * local_24o;
    local_B0a = (local_A8n->f04 - local_3Cd->f04) * local_24o;
    local_7Cf = local_3Cd->f00 + (s16)(local_B8a >> 16);
    local_78c = local_3Cd->f02 + (s16)(local_B4 >> 16);
    local_74d = local_3Cd->f04 + (s16)(local_B0a >> 16);
    local_A4n = local_7Cf + local_20o >> 1;
    local_A0n = local_78c + local_1Co >> 1;
    local_9Ch = local_74d + local_18l >> 1;
    local_D8a = local_3Cd->f00 + local_64a->f00 >> 1;
    local_D4a = local_3Cd->f02 + local_64a->f02 >> 1;
    local_D0c = local_3Cd->f04 + local_64a->f04 >> 1;
    local_60a = local_A8n->f00 + local_DCd->f00 >> 1;
    local_5Ce = local_A8n->f02 + local_DCd->f02 >> 1;
    local_58b = local_A8n->f04 + local_DCd->f04 >> 1;
    local_C8b = local_60a - local_D8a;
    local_C4p = local_5Ce - local_D4a;
    local_C0p = local_58b - local_D0c;
    local_4Cb = local_7Cf - local_20o;
    local_48o = local_78c - local_1Co;
    local_44p = local_74d - local_18l;
    func_006635F2((P_00A21A58 *)(int)&local_C8b, (P_00A21A58 *)(int)&local_4Cb, (S_00660C64_8 *)(int)local_90b);
    func_00663370((P_00A21A58 *)(int)local_90b, (P_00A21A58 *)(int)&local_38p);
    arg2->f00 = *(s16 *)&local_A4n + (local_38p * arg1 >> 12);
    arg2->f04 = *(s16 *)&local_A0n + (local_34n * arg1 >> 12);
    arg2->f08 = *(s16 *)&local_9Ch + (local_30n * arg1 >> 12);
    arg3->f00 = local_28o->f00 + local_50;
    arg3->f02 = -local_28o->f02 + local_68a;
    arg3->f04 = local_28o->f04 + local_6Cg;
}

/* @draft 0x005EA56D ff7 func_005EA56D */
void func_005EA56D(s16 arg0, s16 arg1, s16 arg2, s16 arg3)
{
    s16 local_20f[2];
    s16 local_1Cg[2];
    s16 local_18c[2];
    s16 local_14a[2];
    s16 local_10o[4];
    int local_8i[2];

    s16 local_40h[15] = {0};
    local_20f[0] = 512;
    local_20f[1] = 0;
    local_1Cg[0] = 0;
    local_1Cg[1] = 0;
    local_18c[0] = 512;
    local_18c[1] = 0;
    local_14a[0] = 0;
    local_14a[1] = 0;
    local_10o[0] = 512;
    *(int *)((char *)local_10o + 2) = 130;
    *(int *)((char *)local_10o + 6) = 0;
    *(int *)((char *)local_8i + 2) = 400;
    if (arg0 && arg0 != 91) {
        *D_00C30F30 = D_00C4E7A0[arg0];
        D_00C30DD8 += arg1;
        D_00C30DDA += arg2;
        D_00C30DDC += arg3;
        if (D_00C30DE0 == 1) {
            func_00662598((P_009E5084 *)&D_00C30DD8, (S_005D2B8F_C *)(int)local_40h);
            func_00661945((S_005D2B8F_C *)(int)local_40h, (char *)(int)local_20f, (S_00660E0B_8 *)((int)D_00C30F30 + 4));
            func_005E9DA7(D_00C30F30);
            if (D_008F74A8) {
                ((Object *)D_00C30F38)->func_005F2089(D_00C30DA4, 440, 320, 0);
            }
        }
        D_00C30DD4--;
        if (D_00C30DD4 < 50) {
            if (!D_00C30DE0) {
                D_00C30DE0 = 1;
            } else {
                D_00C30DE0 = 0;
            }
        }
        if (!D_00C30DD4) {
            D_00C30E1C = 0;
        }
    }
}

/* @draft 0x005EA6EE ff7 func_005EA6EE */
void func_005EA6EE(u8 arg0)
{
    if (D_008F74A8) {
        ((Object *)D_00C30F38)->func_005F2387(arg0);
    }
}

/* @draft 0x005EA70B ff7 func_005EA70B */
void func_005EA70B(void)
{
    if (D_008F74A8) {
        ((Object *)D_00C30F38)->func_005F0934();
    }
}

/* @draft 0x005EA724 ff7 func_005EA724 */
void func_005EA724(void)
{
    if (D_00C31120 == 1) {
        ((Object *)D_00C30F38)->func_005F0BF1();
    }
}

/* @draft 0x005EA740 ff7 func_005EA740 */
void func_005EA740(void)
{
    if (D_008F74A8) {
        ((Object *)D_00C30F38)->func_005F1537();
        ((Object *)D_00C30F38)->func_005F17A8();
        ((Object *)D_00C30F38)->func_005F19E1();
        ((Object *)D_00C30F38)->func_005F1E70();
    }
}

/* @draft 0x005EA77A ff7 func_005EA77A */
void func_005EA77A(void)
{
    if (D_008F74A8) {
        ((Object *)D_00C30F38)->func_005F19E1();
        ((Object *)D_00C30F38)->func_005F1C25();
    }
}

/* @draft 0x005EA79E ff7 func_005EA79E */
void func_005EA79E(void)
{
    if (D_008F74A8) {
        ((Object *)D_00C30F38)->func_005F2894();
    }
}

/* WHAT IT DOES: Ends the coaster game: frees the drawing object and leaves the folder.
 * HOW: Deletes the object that func_005E9850 made, closes file library 9, frees the game's pictures, and
 *      goes back to the folder kept in D_00C30E58.
 * Entry: none.
 * Exit: nothing. */
/* @implements 0x005EA7B7 ff7 func_005EA7B7 */
void func_005EA7B7(void)
{
    delete (S_005E9850_m10 *)D_00C30F38;
    func_0067563D(9);
    func_005E9248();
    func_0068E7FC((s8 *)D_00C30E58, 0);
}

/* WHAT IT DOES: Frees the memory of a new in func_005E9850 when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB430 ff7 by func_005E9850 */
