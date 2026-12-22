#include "game.h"

#pragma pack(push, 1)
/* One command of a character's battle command window. */
struct MenuCommand {
    /* 0x00 */ u8 id;
    /* 0x01 */ u8 unk01[5];
};

/* One magic, summon or enemy skill entry of a character. */
struct MenuAbility {
    /* 0x00 */ u8 id;
    /* 0x01 */ u8 unk01[7];
};

/* What a character can do in battle, one record of 0x440 bytes for each member of the party.
 * The abilities are one list: magic from 0, summons from 56, enemy skills from 72. */
struct MateriaMenuCharacter {
    /* 0x000 */ u8 unk000[0x4C];
    /* 0x04C */ MenuCommand commands[16];
    /* 0x0AC */ u8 unk0AC[0x5C];
    /* 0x108 */ MenuAbility abilities[96];
    /* 0x408 */ u8 unk408[0x38];
};
#pragma pack(pop)

/* @draft 0x006FE830 ff7 func_006FE830 */
void func_006FE830(void)
{
}

/* @draft 0x006FE835 ff7 func_006FE835 */
S_006EBCC3_10 *func_006FE835(int arg0, int arg1)
{
    S_006EBCC3_10 *local_4i;

    switch (arg0) {
    case 1:
        local_4i = func_004195AC(13, arg1, 0);
        break;
    case 0:
        local_4i = func_004195AC(5, arg1, 0);
    }
    return local_4i;
}

/* @draft 0x006FE87E ff7 func_006FE87E */
void func_006FE87E(void)
{
    int local_1Ck;
    int local_18g;
    int local_14e;
    int local_10;
    int local_Cj[2];
    S_006FE87E_m4 *local_4i;

    local_4i = (S_006FE87E_m4 *)(D_00DC2C20 * 0x440 + (int)D_00DABA80);
    local_1Ck = local_4i->f21;
    for (local_10 = 0; local_10 < local_1Ck; local_10++) {
        for (local_14e = 0; local_14e < 4; local_14e++) {
            if (*(u8 *)((char *)local_4i + (local_10 * 4 + local_14e) * 6 + 76) != 255) {
                local_18g = local_1Ck > 1 && local_10 > 0 ? 8 : 0;
                func_006EBCC3(D_00DC2C2C->f00 + local_10 * 73 + local_18g + 10, D_00DC2C2C->f02 + local_14e * 26 + 11, (char *)func_004195AC(5, *(u8 *)((char *)local_4i + (local_10 * 4 + local_14e) * 6 + 76), 8), 7, 0x3dcccccd);
            }
        }
    }
    func_006DDD61((S_006DDD61_8 *)(int)local_Cj, D_00DC2C2C->f00, D_00DC2C2C->f02, D_00DC2890[local_1Ck - 1], D_00DC2C2C->f06);
    func_006DDEE0((P_00DC5CF8 *)(int)local_Cj, 0.101f);
}

/* @draft 0x006FE9D7 ff7 func_006FE9D7 */
void func_006FE9D7(void)
{
    int local_1Ck;
    int local_18g;
    int local_14e;
    int local_10;
    int local_Cj[2];
    S_006FE9D7_m4 *local_4i;

    local_4i = (S_006FE9D7_m4 *)(D_00DC2C20 * 0x440 + (int)D_00DABA80);
    local_1Ck = local_4i->f21;
    for (local_10 = 0; local_10 < local_1Ck; local_10++) {
        for (local_14e = 0; local_14e < 4; local_14e++) {
            if (*(u8 *)((char *)local_4i + (local_10 * 4 + local_14e) * 6 + 76) != 255) {
                local_18g = local_1Ck > 1 && local_10 > 0 ? 8 : 0;
                func_006F0CEA(D_00DC2C2C->f00 + local_10 * 37 + local_18g + 5, D_00DC2C2C->f02 + local_14e * 13 + 6, (char *)func_004195AC(5, *(u8 *)((char *)local_4i + (local_10 * 4 + local_14e) * 6 + 76), 8), 7, 0x3dcccccd);
            }
        }
    }
    func_006DDD61((S_006DDD61_8 *)(int)local_Cj, D_00DC2C2C->f00, D_00DC2C2C->f02, D_00DC2890[local_1Ck - 1], D_00DC2C2C->f06);
    func_006E3FDD((P_00DC5CF8 *)(int)local_Cj, 0.101f);
}

/* @draft 0x006FEB30 ff7 func_006FEB30 */
void func_006FEB30(int arg0)
{
    S_006FEB30_m30 *local_30k;
    s16 local_2Ck[2];
    s16 local_28f[2];
    s16 local_24g[2];
    s16 local_20e;
    int local_1Ce;
    int local_18p;
    int local_14a;
    int local_10o;
    int local_Ck;
    int local_8i[2];

    func_006F02EA(D_00DC2C2C->f08, D_00DC2C2C->f0A + 6, D_00DC2C2C->f0C, D_00DC2C2C->f0E - 12);
    local_2Ck[0] = 3;
    local_2Ck[1] = 18;
    local_28f[0] = D_00DC29CC;
    local_28f[1] = D_00DC2C2C->f08 + 397;
    local_24g[0] = D_00DC2C2C->f0A + 6;
    local_24g[1] = 17;
    local_20e = 108;
    func_006ED430((S_006ED430_8 *)(int)local_2Ck, 0x3e570a3d);
    local_30k = (S_006FEB30_m30 *)(D_00DC2C20 * 0x440 + (int)D_00DABB88);
    local_1Ce = (D_00DC29E8 != 0) + 3;
    local_10o = D_00DC29CC * 3;
    for (local_18p = 0; local_18p < local_1Ce; local_18p++) {
        for (local_14a = 0; local_14a < 3; local_14a++) {
            if (local_30k[local_14a + local_18p * 3 + local_10o].f00 != 255) {
                func_006EBCC3(D_00DC2C2C->f08 + local_14a * 130 + 35, D_00DC2C2C->f0A + 13 + local_18p * 34 + D_00DC29DC * 9, (char *)func_004195AC(0, local_30k[local_14a + local_18p * 3 + local_10o].f00, 8), 7, 0x3e570a3d);
            }
        }
    }
    for (local_18p = 0; local_18p < local_1Ce; local_18p++) {
        for (local_14a = 0; local_14a < 3; local_14a++) {
            if (local_30k[local_14a + local_10o + local_18p * 3].f00 != 255) {
                if ((local_30k[local_14a + local_10o + local_18p * 3].f02 || local_30k[local_14a + local_10o + local_18p * 3].f04) && (local_30k[local_14a + local_10o + local_18p * 3].f05 & 4 && local_30k[local_14a + local_10o + local_18p * 3].f05 & 8)) {
                    local_Ck = 1;
                } else {
                    local_Ck = 0;
                }
                if (local_Ck) {
                    func_006EDDBB(D_00DC2C2C->f08 + local_14a * 130 + 122, D_00DC2C2C->f0A + 17 + local_18p * 34 + D_00DC29DC * 9, 128, 8, 8, 8, 2, 0, 0, 0x3e570a3d);
                }
            }
        }
    }
    func_006F0502();
    local_14a = D_00DC2C2C->f08 + D_00DC2C2C->f0C;
    local_18p = D_00DC2C2C->f0A;
    func_006FEEBC(local_14a, local_18p, D_00DC29B8 + D_00DC29BC * 3 + D_00DC29CC * 3, D_00DC2C20, 0);
    func_006DDEE0((P_00DC5CF8 *)((int)D_00DC2C2C + 8), 0.21f);
    func_006DDD61((S_006DDD61_8 *)(int)local_8i, local_14a, local_18p, D_00DC2C2C->f14, D_00DC2C2C->f16);
    func_006DDEE0((P_00DC5CF8 *)(int)local_8i, 0.21f);
}

/* @draft 0x006FEEBC ff7 func_006FEEBC */
void func_006FEEBC(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    S_006FEEBC_m4 *local_4i;

    arg0 += 20;
    func_006EDDBB(arg0 + 5, arg1, 0, 16, 40, 16, 1, 0, 0, 0);
    switch (arg4) {
    case 0:
        local_4i = (S_006FEEBC_m4 *)(arg3 * 0x440 + (int)D_00DABB88);
        if (local_4i[arg2].f00 != 255 && local_4i[arg2].f02) {
            func_006EBCC3(arg0 - 8, arg1 + 84, (char *)func_004195AC(5, 14, 8), 7, 0);
        }
        break;
    case 1:
        local_4i = (S_006FEEBC_m4 *)(arg3 * 0x440 + (int)D_00DABD48);
        break;
    case 2:
        local_4i = (S_006FEEBC_m4 *)(arg3 * 0x440 + (int)D_00DABDC8);
    }
    if (local_4i[arg2].f00 != 255) {
        if (arg4 != 2) {
            if (local_4i[arg2].f04) {
                func_006EBCC3(arg0 - 8, arg1 + 60, (char *)func_004195AC(5, 15, 8), 7, 0);
                if (local_4i[arg2].f04 != 255) {
                    func_006EF8F4(arg0 + 32, arg1 + 64, local_4i[arg2].f04, 2, 7, 0);
                } else {
                    func_006EDDBB(arg0 + 32, arg1 + 64, 144, 96, 16, 8, 6, 0, 0, 0);
                }
                func_006EDDBB(arg0 + 58, arg1 + 64, 120, 8, 8, 8, 7, 0, 0, 0);
            }
            if (local_4i[arg2].f02) {
                if (local_4i[arg2].f02 != 255) {
                    func_006EF8F4(arg0 + 32, arg1 + 90, local_4i[arg2].f02, 2, 7, 0);
                } else {
                    func_006EDDBB(arg0 + 32, arg1 + 90, 144, 96, 16, 8, 6, 0, 0, 0);
                }
                func_006EDDBB(arg0 + 58, arg1 + 90, 120, 8, 8, 8, 7, 0, 0, 0);
            }
        }
        func_006EF8F4(arg0, arg1 + 39, local_4i[arg2].f01, 3, 7, 0);
    }
    func_006EF8F4(arg0 + 44, arg1 + 39, D_00DABA81[arg3].f13, 3, 7, 0);
    func_006EDDBB(arg0 + 35, arg1 + 39, 216, 0, 4, 8, 1, 0, 0, 0);
}

/* @draft 0x006FF19F ff7 func_006FF19F */
void func_006FF19F(int arg0)
{
    S_006FF19F_m30 *local_30k;
    s16 local_2Ck[2];
    s16 local_28f[2];
    s16 local_24g[2];
    s16 local_20e;
    int local_1Ce;
    int local_18p;
    int local_14a;
    int local_10o;
    int local_Ck;
    int local_8i[2];

    func_006F3B5E(D_00DC2C2C->f08, D_00DC2C2C->f0A + 3, D_00DC2C2C->f0C, D_00DC2C2C->f0E - 6);
    local_2Ck[0] = 3;
    local_2Ck[1] = 18;
    local_28f[0] = D_00DC29CC;
    local_28f[1] = D_00DC2C2C->f08 + 199;
    local_24g[0] = D_00DC2C2C->f0A + 3;
    local_24g[1] = 9;
    local_20e = 54;
    func_006F2547((S_006F2547_8 *)(int)local_2Ck, 0x3e570a3d);
    local_30k = (S_006FF19F_m30 *)(D_00DC2C20 * 0x440 + (int)D_00DABB88);
    local_1Ce = (D_00DC29E8 != 0) + 3;
    local_10o = D_00DC29CC * 3;
    for (local_18p = 0; local_18p < local_1Ce; local_18p++) {
        for (local_14a = 0; local_14a < 3; local_14a++) {
            if (local_30k[local_14a + local_18p * 3 + local_10o].f00 != 255) {
                func_006F0CEA(D_00DC2C2C->f08 + local_14a * 65 + 17, D_00DC2C2C->f0A + 7 + local_18p * 17 + D_00DC29DC * 5, (char *)func_004195AC(0, local_30k[local_14a + local_18p * 3 + local_10o].f00, 8), 7, 0x3e570a3d);
            }
        }
    }
    for (local_18p = 0; local_18p < local_1Ce; local_18p++) {
        for (local_14a = 0; local_14a < 3; local_14a++) {
            if (local_30k[local_14a + local_10o + local_18p * 3].f00 != 255) {
                if ((local_30k[local_14a + local_10o + local_18p * 3].f02 || local_30k[local_14a + local_10o + local_18p * 3].f04) && (local_30k[local_14a + local_10o + local_18p * 3].f05 & 4 && local_30k[local_14a + local_10o + local_18p * 3].f05 & 8)) {
                    local_Ck = 1;
                } else {
                    local_Ck = 0;
                }
                if (local_Ck) {
                    func_006F2F00(D_00DC2C2C->f08 + local_14a * 65 + 61, D_00DC2C2C->f0A + 9 + local_18p * 17 + D_00DC29DC * 9, 128, 8, 8, 8, 2, 0, 0, 0x3e570a3d);
                }
            }
        }
    }
    func_006F3CA6();
    local_14a = D_00DC2C2C->f08 + D_00DC2C2C->f0C;
    local_18p = D_00DC2C2C->f0A;
    func_006FF525(local_14a, local_18p, D_00DC29B8 + D_00DC29BC * 3 + D_00DC29CC * 3, D_00DC2C20, 0);
    func_006E3FDD((P_00DC5CF8 *)((int)D_00DC2C2C + 8), 0.21f);
    func_006DDD61((S_006DDD61_8 *)(int)local_8i, local_14a, local_18p, D_00DC2C2C->f14, D_00DC2C2C->f16);
    func_006E3FDD((P_00DC5CF8 *)(int)local_8i, 0.21f);
}

/* @draft 0x006FF525 ff7 func_006FF525 */
void func_006FF525(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    S_006FF525_m4 *local_4i;

    arg0 += 10;
    func_006F2F00(arg0 + 3, arg1, 0, 16, 40, 16, 1, 0, 0, 0x3c23d70a);
    switch (arg4) {
    case 0:
        local_4i = (S_006FF525_m4 *)(arg3 * 0x440 + (int)D_00DABB88);
        if (local_4i[arg2].f00 != 255 && local_4i[arg2].f02) {
            func_006F0CEA(arg0 - 4, arg1 + 42, (char *)func_004195AC(5, 14, 8), 7, 0);
        }
        break;
    case 1:
        local_4i = (S_006FF525_m4 *)(arg3 * 0x440 + (int)D_00DABD48);
        break;
    case 2:
        local_4i = (S_006FF525_m4 *)(arg3 * 0x440 + (int)D_00DABDC8);
    }
    if (local_4i[arg2].f00 != 255) {
        if (arg4 != 2) {
            if (local_4i[arg2].f04) {
                func_006F0CEA(arg0 - 4, arg1 + 30, (char *)func_004195AC(5, 15, 8), 7, 0);
                if (local_4i[arg2].f04 != 255) {
                    func_006F3116(arg0 + 16, arg1 + 32, local_4i[arg2].f04, 2, 7, 0);
                } else {
                    func_006F2F00(arg0 + 16, arg1 + 32, 144, 96, 16, 8, 6, 0, 0, 0);
                }
                func_006F2F00(arg0 + 29, arg1 + 32, 120, 8, 8, 8, 7, 0, 0, 0);
            }
            if (local_4i[arg2].f02) {
                if (local_4i[arg2].f02 != 255) {
                    func_006F3116(arg0 + 16, arg1 + 45, local_4i[arg2].f02, 2, 7, 0);
                } else {
                    func_006F2F00(arg0 + 16, arg1 + 45, 144, 96, 16, 8, 6, 0, 0, 0);
                }
                func_006F2F00(arg0 + 29, arg1 + 45, 120, 8, 8, 8, 7, 0, 0, 0);
            }
        }
        func_006F3116(arg0, arg1 + 20, local_4i[arg2].f01, 3, 7, 0);
    }
    func_006F3116(arg0 + 22, arg1 + 20, D_00DABA81[arg3].f13, 3, 7, 0);
    func_006F2F00(arg0 + 18, arg1 + 20, 216, 0, 4, 8, 1, 0, 0, 0);
}

/* @draft 0x006FF80B ff7 func_006FF80B */
void func_006FF80B(int arg0)
{
    u8 *local_2C;
    s16 local_28i[2];
    s16 local_24f[2];
    s16 local_20d[2];
    s16 local_1Ch;
    int local_18c;
    int local_14a;
    int local_10n;
    int local_Ck;
    int local_8i[2];

    func_006F02EA(D_00DC2C2C->f08, D_00DC2C2C->f0A + 6, D_00DC2C2C->f0C, D_00DC2C2C->f0E - 12);
    local_28i[0] = 3;
    local_28i[1] = 16;
    local_24f[0] = D_00DC2A04;
    local_24f[1] = D_00DC2C2C->f08 + 397;
    local_20d[0] = D_00DC2C2C->f0A + 6;
    local_20d[1] = 17;
    local_1Ch = 108;
    func_006ED430((S_006ED430_8 *)(int)local_28i, 0x3dcccccd);
    local_2C = (u8 *)(D_00DC2C20 * 0x440 + (int)D_00DABD48);
    local_18c = (D_00DC2A20 != 0) + 3;
    local_Ck = D_00DC2A04;
    for (local_14a = 0; local_14a < local_18c; local_14a++) {
        if (*(u8 *)((char *)local_2C + (local_14a + local_Ck) * 8) != 255) {
            func_006EBCC3(D_00DC2C2C->f08 + 93, D_00DC2C2C->f0A + 13 + local_14a * 34 + D_00DC2A14 * 9, (char *)func_004195AC(1, *(u8 *)((char *)local_2C + (local_14a + local_Ck) * 8), 8), 7, 0x3dcccccd);
        }
    }
    func_006F0502();
    local_10n = D_00DC2C2C->f08 + D_00DC2C2C->f0C;
    local_14a = D_00DC2C2C->f0A;
    func_006FEEBC(local_10n, local_14a, D_00DC29F0 + D_00DC29F4 + D_00DC2A04, D_00DC2C20, 1);
    func_006DDEE0((P_00DC5CF8 *)((int)D_00DC2C2C + 8), 0.1f);
    func_006DDD61((S_006DDD61_8 *)(int)local_8i, local_10n, local_14a, D_00DC2C2C->f14, D_00DC2C2C->f16);
    func_006DDEE0((P_00DC5CF8 *)(int)local_8i, 0.1f);
}

/* @draft 0x006FFA03 ff7 func_006FFA03 */
void func_006FFA03(int arg0)
{
    u8 *local_2C;
    s16 local_28i[2];
    s16 local_24f[2];
    s16 local_20d[2];
    s16 local_1Ch;
    int local_18c;
    int local_14a;
    int local_10n;
    int local_Ck;
    int local_8i[2];

    func_006F3B5E(D_00DC2C2C->f08, D_00DC2C2C->f0A + 3, D_00DC2C2C->f0C, D_00DC2C2C->f0E - 6);
    local_28i[0] = 3;
    local_28i[1] = 16;
    local_24f[0] = D_00DC2A04;
    local_24f[1] = D_00DC2C2C->f08 + 199;
    local_20d[0] = D_00DC2C2C->f0A + 3;
    local_20d[1] = 9;
    local_1Ch = 54;
    func_006F2547((S_006F2547_8 *)(int)local_28i, 0x3dcccccd);
    local_2C = (u8 *)(D_00DC2C20 * 0x440 + (int)D_00DABD48);
    local_18c = (D_00DC2A20 != 0) + 3;
    local_Ck = D_00DC2A04;
    for (local_14a = 0; local_14a < local_18c; local_14a++) {
        if (*(u8 *)((char *)local_2C + (local_14a + local_Ck) * 8) != 255) {
            func_006F0CEA(D_00DC2C2C->f08 + 47, D_00DC2C2C->f0A + 7 + local_14a * 17 + D_00DC2A14 * 5, (char *)func_004195AC(1, *(u8 *)((char *)local_2C + (local_14a + local_Ck) * 8), 8), 7, 0x3dcccccd);
        }
    }
    func_006F3CA6();
    local_10n = D_00DC2C2C->f08 + D_00DC2C2C->f0C;
    local_14a = D_00DC2C2C->f0A;
    func_006FF525(local_10n, local_14a, D_00DC29F0 + D_00DC29F4 + D_00DC2A04, D_00DC2C20, 1);
    func_006E3FDD((P_00DC5CF8 *)((int)D_00DC2C2C + 8), 0.1f);
    func_006DDD61((S_006DDD61_8 *)(int)local_8i, local_10n, local_14a, D_00DC2C2C->f14, D_00DC2C2C->f16);
    func_006E3FDD((P_00DC5CF8 *)(int)local_8i, 0.1f);
}

/* @draft 0x006FFBFB ff7 func_006FFBFB */
void func_006FFBFB(int arg0)
{
    u8 *local_2C;
    s16 local_28i[2];
    s16 local_24f[2];
    s16 local_20d[2];
    s16 local_1Ch;
    int local_18c;
    int local_14a;
    int local_10n;
    int local_Ck;
    int local_8i[2];

    func_006F02EA(D_00DC2C2C->f08, D_00DC2C2C->f0A + 6, D_00DC2C2C->f0C, D_00DC2C2C->f0E - 12);
    local_28i[0] = 3;
    local_28i[1] = 12;
    local_24f[0] = D_00DC2A3C;
    local_24f[1] = D_00DC2C2C->f08 + 397;
    local_20d[0] = D_00DC2C2C->f0A + 6;
    local_20d[1] = 17;
    local_1Ch = 108;
    func_006ED430((S_006ED430_8 *)(int)local_28i, 0x3dcccccd);
    local_2C = (u8 *)(D_00DC2C20 * 0x440 + (int)D_00DABDC8);
    local_18c = (D_00DC2A58 != 0) + 3;
    local_Ck = D_00DC2A3C * 2;
    for (local_14a = 0; local_14a < local_18c; local_14a++) {
        for (local_10n = 0; local_10n < 2; local_10n++) {
            if (*(u8 *)((char *)local_2C + (local_14a * 2 + local_10n + local_Ck) * 8) != 255) {
                func_006EBCC3(D_00DC2C2C->f08 + local_10n * 200 + 40, D_00DC2C2C->f0A + 13 + local_14a * 34 + D_00DC2A4C * 9, (char *)func_004195AC(2, *(u8 *)((char *)local_2C + (local_14a * 2 + local_10n + local_Ck) * 8), 8), 7, 0x3dcccccd);
            }
        }
    }
    func_006F0502();
    local_10n = D_00DC2C2C->f08 + D_00DC2C2C->f0C;
    local_14a = D_00DC2C2C->f0A;
    func_006FEEBC(local_10n, local_14a, D_00DC2A2C * 2 + D_00DC2A28 + D_00DC2A3C * 2, D_00DC2C20, 2);
    func_006DDEE0((P_00DC5CF8 *)((int)D_00DC2C2C + 8), 0.1f);
    func_006DDD61((S_006DDD61_8 *)(int)local_8i, local_10n, local_14a, D_00DC2C2C->f14, D_00DC2C2C->f16);
    func_006DDEE0((P_00DC5CF8 *)(int)local_8i, 0.1f);
}

/* @draft 0x006FFE3A ff7 func_006FFE3A */
void func_006FFE3A(int arg0)
{
    u8 *local_2C;
    s16 local_28i[2];
    s16 local_24f[2];
    s16 local_20d[2];
    s16 local_1Ch;
    int local_18c;
    int local_14a;
    int local_10n;
    int local_Ck;
    int local_8i[2];

    func_006F3B5E(D_00DC2C2C->f08, D_00DC2C2C->f0A + 3, D_00DC2C2C->f0C, D_00DC2C2C->f0E - 6);
    local_28i[0] = 3;
    local_28i[1] = 12;
    local_24f[0] = D_00DC2A3C;
    local_24f[1] = D_00DC2C2C->f08 + 199;
    local_20d[0] = D_00DC2C2C->f0A + 3;
    local_20d[1] = 9;
    local_1Ch = 54;
    func_006F2547((S_006F2547_8 *)(int)local_28i, 0x3dcccccd);
    local_2C = (u8 *)(D_00DC2C20 * 0x440 + (int)D_00DABDC8);
    local_18c = (D_00DC2A58 != 0) + 3;
    local_Ck = D_00DC2A3C * 2;
    for (local_14a = 0; local_14a < local_18c; local_14a++) {
        for (local_10n = 0; local_10n < 2; local_10n++) {
            if (*(u8 *)((char *)local_2C + (local_14a * 2 + local_10n + local_Ck) * 8) != 255) {
                func_006F0CEA(D_00DC2C2C->f08 + local_10n * 100 + 20, D_00DC2C2C->f0A + 7 + local_14a * 17 + D_00DC2A4C * 5, (char *)func_004195AC(2, *(u8 *)((char *)local_2C + (local_14a * 2 + local_10n + local_Ck) * 8), 8), 7, 0x3dcccccd);
            }
        }
    }
    func_006F3CA6();
    local_10n = D_00DC2C2C->f08 + D_00DC2C2C->f0C;
    local_14a = D_00DC2C2C->f0A;
    func_006FF525(local_10n, local_14a, D_00DC2A2C * 2 + D_00DC2A28 + D_00DC2A3C * 2, D_00DC2C20, 2);
    func_006E3FDD((P_00DC5CF8 *)((int)D_00DC2C2C + 8), 0.1f);
    func_006DDD61((S_006DDD61_8 *)(int)local_8i, local_10n, local_14a, D_00DC2C2C->f14, D_00DC2C2C->f16);
    func_006E3FDD((P_00DC5CF8 *)(int)local_8i, 0.1f);
}

/* @draft 0x00700076 ff7 func_00700076 */
void func_00700076(void)
{
    int local_4i;

    D_00912660 = 1;
    D_00DC2C20 = D_00DB2870;
    func_006EAEF0((S_006EAEF0_8 *)D_00DC28A0, 0, 0, 1, 2, 0, 0, 1, 2, 0, 0, 0, 1, 0, 0);
    func_006EAEF0((S_006EAEF0_8 *)&D_00DC28A4[0].f34, 0, 0, 8, 2, 0, 0, 8, 2, 0, 0, 0, 0, 0, 0);
    func_006EAEF0((S_006EAEF0_8 *)D_00DC2948, 0, 0, 1, 10, 0, 0, 1, 200, 0, 0, 0, 0, 0, 1);
    if (D_00DB28F4 != 1) {
        D_00DC2800 = (P_00DC5CF8 *)D_009125B0;
        D_00DC2C2C = (P_00DC2C2C *)D_00912668;
        D_00DC2890 = (s16 *)D_00912698;
    } else {
        D_00DC2800 = (P_00DC5CF8 *)D_00912608;
        D_00DC2C2C = (P_00DC2C2C *)D_00912680;
        D_00DC2890 = (s16 *)D_009126A0;
    }
    for (local_4i = 0; local_4i < 3; local_4i++) {
        func_006BB61B(local_4i);
        func_005CB23C(local_4i);
    }
    func_005CB097();
    D_00DB245C = 1;
}

/* WHAT IT DOES: Draws the cursors of the materia menu and the texts that belong to them, on the 640 by
 *      480 screen.
 * HOW: One case for each step in D_00912660. The steps that show commands, magic, summons and enemy
 *      skills also draw the text for the entry under the cursor, when it is not empty (255).
 * Entry: frame counter, its bit 1 makes the cursors that wait blink. Exit: nothing. */
/* @implements 0x00700198 ff7 func_00700198 */
void func_00700198(int arg0)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    MateriaMenuCharacter *local_4i;

    local_4i = (MateriaMenuCharacter *)(D_00DC2C20 * 0x440 + (int)D_00DABA80);
    switch ((u32)D_00912660) {
    case 0:
        func_006E1578(240, D_00DC28A4[0].f00 * 51 + 62, 0x3dced917);
        break;
    case 1:
        func_006E1578(D_00DC28A4[0].f34 * 28 + 317, D_00DC28DC * 51 + 62, 0x3dced917);
        break;
    case 3:
        if (arg0 & 2) {
            func_006E1578(D_00DC28A4[0].f34 * 28 + 317, D_00DC28DC * 51 + 62, 0x3dced917);
        }
        func_006E1578(362, D_00DC294C * 26 + 214, 0x3dced917);
        break;
    case 4:
        if (arg0 & 2) {
            func_006E1578(240, D_00DC28A4[0].f00 * 51 + 62, 0);
        }
        local_Cd = D_00DC2C2C->f00 + D_00DC2980 * 73 + (-33);
        if (D_00DC2980) {
            local_Cd += 13;
        }
        func_006E1578(local_Cd, D_00DC2C2C->f02 + D_00DC2984 * 26 + 17, 0);
        local_10i = local_4i->commands[D_00DC2980 * 4 + D_00DC2984].id;
        if (local_10i != 255) {
            func_006EBCC3(27, D_00DC2800->f0A + 13, (char *)func_004195AC(5, local_10i, 0), 7, 0x3dced917);
        }
        break;
    case 5:
        if (arg0 & 2) {
            func_006E1578(240, D_00DC28A4[0].f00 * 51 + 62, 0x3dcccccd);
        }
        func_006E1578(D_00DC2C2C->f08 + D_00DC29B8 * 130 + (-5), D_00DC2C2C->f0A + D_00DC29BC * 34 + 17, 0x3dcccccd);
        local_10i = local_4i->abilities[D_00DC29B8 + D_00DC29BC * 3 + D_00DC29CC * 3].id;
        if (local_10i != 255) {
            func_006EBCC3(27, D_00DC2800->f0A + 13, (char *)func_004195AC(0, local_10i, 0), 7, 0x3dced917);
        }
        break;
    case 6:
        if (arg0 & 2) {
            func_006E1578(240, D_00DC28A4[0].f00 * 51 + 62, 0x3dcccccd);
        }
        func_006E1578(D_00DC2C2C->f08 + 50, D_00DC2C2C->f0A + D_00DC29F4 * 34 + 17, 0x3dcccccd);
        local_10i = local_4i->abilities[D_00DC29F4 + 56 + D_00DC2A04].id;
        if (local_10i != 255) {
            func_006EBCC3(27, D_00DC2800->f0A + 13, (char *)func_004195AC(1, local_10i, 0), 7, 0x3dced917);
        }
        break;
    case 7:
        if (arg0 & 2) {
            func_006E1578(240, D_00DC28A4[0].f00 * 51 + 62, 0x3dcccccd);
        }
        func_006E1578(D_00DC2C2C->f08 + D_00DC2A28 * 200, D_00DC2C2C->f0A + D_00DC2A2C * 34 + 17, 0x3dcccccd);
        local_10i = local_4i->abilities[D_00DC2A28 + 72 + D_00DC2A2C * 2 + D_00DC2A3C * 2].id;
        if (local_10i != 255) {
            func_006EBCC3(27, D_00DC2800->f0A + 13, (char *)func_004195AC(2, local_10i, 0), 7, 0x3dced917);
        }
        break;
    case 9:
        func_006E1578(362, D_00DC2A9C * 26 + 214, 0x3a83126f);
    case 8:
        if (D_00912660 == 9) {
            if (arg0 & 2) {
                func_006E1578(D_00DC2800->f28 - 30, D_00DC2800->f2A + D_00DC2A64 * 26 + 11, 0x3a83126f);
            }
        } else {
            func_006E1578(D_00DC2800->f28 - 30, D_00DC2800->f2A + D_00DC2A64 * 26 + 11, 0x3a83126f);
        }
        for (local_8e = 0; local_8e < 4; local_8e++) {
            func_006EBCC3(D_00DC2800->f28 + 13, D_00DC2800->f2A + local_8e * 26 + 9, (char *)((local_8e + 10) * 20 + (int)D_00912268), 7, 0x3c23d70a);
        }
        func_006DDEE0((P_00DC5CF8 *)((int)D_00DC2800 + 40), 0.01f);
        break;
    case 10:
        if (arg0 & 2) {
            func_006E1578(347, D_00DC2A9C * 26 + 214, 0);
        }
        func_006E1578(D_00DC2800->f30 + 53, D_00DC2800->f32 + D_00DC2AD4 * 26 + 51, 0);
        func_006EBCC3(D_00DC2800->f30 + 13, D_00DC2800->f32 + 13, "$O", 7, 0);
        func_006EBCC3(D_00DC2800->f30 + 107, D_00DC2800->f32 + 45, D_009121FC, 7, 0);
        func_006EBCC3(D_00DC2800->f30 + 107, D_00DC2800->f32 + 73, "7AIT", 7, 0);
        func_006DDEE0((P_00DC5CF8 *)((int)D_00DC2800 + 48), 0.0f);
    }
}

/* WHAT IT DOES: Draws the cursors of the materia menu and the texts that belong to them, on the 320 by
 *      240 screen.
 * HOW: One case for each step in D_00912660. The steps that show commands, magic, summons and enemy
 *      skills also draw the text for the entry under the cursor, when it is not empty (255).
 * Entry: frame counter, its bit 1 makes the cursors that wait blink. Exit: nothing. */
/* @implements 0x007007CA ff7 func_007007CA */
void func_007007CA(int arg0)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    MateriaMenuCharacter *local_4i;

    local_4i = (MateriaMenuCharacter *)(D_00DC2C20 * 0x440 + (int)D_00DABA80);
    switch ((u32)D_00912660) {
    case 0:
        func_006E6F3D(120, D_00DC28A4[0].f00 * 26 + 31, 0x3dced917);
        break;
    case 1:
        func_006E6F3D(D_00DC28A4[0].f34 * 14 + 157, D_00DC28DC * 26 + 31, 0x3dced917);
        break;
    case 3:
        if (arg0 & 2) {
            func_006E6F3D(D_00DC28A4[0].f34 * 14 + 157, D_00DC28DC * 26 + 31, 0x3dced917);
        }
        func_006E6F3D(181, D_00DC294C * 13 + 107, 0x3dced917);
        break;
    case 4:
        if (arg0 & 2) {
            func_006E6F3D(120, D_00DC28A4[0].f00 * 26 + 31, 0);
        }
        local_Cd = D_00DC2C2C->f00 + D_00DC2980 * 37 + (-17);
        if (D_00DC2980) {
            local_Cd += 7;
        }
        func_006E6F3D(local_Cd, D_00DC2C2C->f02 + D_00DC2984 * 13 + 9, 0x3c23d70a);
        local_10i = local_4i->commands[D_00DC2980 * 4 + D_00DC2984].id;
        if (local_10i != 255) {
            func_006F0CEA(14, D_00DC2800->f0A + 7, (char *)func_004195AC(5, local_10i, 0), 7, 0x3dced917);
        }
        break;
    case 5:
        if (arg0 & 2) {
            func_006E6F3D(120, D_00DC28A4[0].f00 * 26 + 31, 0x3dcccccd);
        }
        func_006E6F3D(D_00DC2C2C->f08 + D_00DC29B8 * 65 + (-3), D_00DC2C2C->f0A + D_00DC29BC * 17 + 9, 0x3dcccccd);
        local_10i = local_4i->abilities[D_00DC29B8 + D_00DC29BC * 3 + D_00DC29CC * 3].id;
        if (local_10i != 255) {
            func_006F0CEA(14, D_00DC2800->f0A + 7, (char *)func_004195AC(0, local_10i, 0), 7, 0x3dced917);
        }
        break;
    case 6:
        if (arg0 & 2) {
            func_006E6F3D(120, D_00DC28A4[0].f00 * 26 + 31, 0x3dcccccd);
        }
        func_006E6F3D(D_00DC2C2C->f08 + 25, D_00DC2C2C->f0A + D_00DC29F4 * 17 + 9, 0x3dcccccd);
        local_10i = local_4i->abilities[D_00DC29F4 + 56 + D_00DC2A04].id;
        if (local_10i != 255) {
            func_006F0CEA(14, D_00DC2800->f0A + 7, (char *)func_004195AC(1, local_10i, 0), 7, 0x3dced917);
        }
        break;
    case 7:
        if (arg0 & 2) {
            func_006E6F3D(120, D_00DC28A4[0].f00 * 26 + 31, 0x3dcccccd);
        }
        func_006E6F3D(D_00DC2C2C->f08 + D_00DC2A28 * 100, D_00DC2C2C->f0A + D_00DC2A2C * 17 + 9, 0x3dcccccd);
        local_10i = local_4i->abilities[D_00DC2A28 + 72 + D_00DC2A2C * 2 + D_00DC2A3C * 2].id;
        if (local_10i != 255) {
            func_006F0CEA(14, D_00DC2800->f0A + 7, (char *)func_004195AC(2, local_10i, 0), 7, 0x3dced917);
        }
        break;
    case 9:
        func_006E6F3D(181, D_00DC2A9C * 13 + 107, 0x3a83126f);
    case 8:
        if (D_00912660 == 9) {
            if (arg0 & 2) {
                func_006E6F3D(D_00DC2800->f28 - 15, D_00DC2800->f2A + D_00DC2A64 * 13 + 6, 0x3a83126f);
            }
        } else {
            func_006E6F3D(D_00DC2800->f28 - 15, D_00DC2800->f2A + D_00DC2A64 * 13 + 6, 0x3a83126f);
        }
        for (local_8e = 0; local_8e < 4; local_8e++) {
            func_006F0CEA(D_00DC2800->f28 + 7, D_00DC2800->f2A + local_8e * 13 + 5, (char *)((local_8e + 10) * 20 + (int)D_00912268), 7, 0x3c23d70a);
        }
        func_006E3FDD((P_00DC5CF8 *)((int)D_00DC2800 + 40), 0.01f);
        break;
    case 10:
        if (arg0 & 2) {
            func_006E6F3D(174, D_00DC2A9C * 13 + 107, 0);
        }
        func_006E6F3D(D_00DC2800->f30 + 27, D_00DC2800->f32 + D_00DC2AD4 * 13 + 26, 0);
        func_006F0CEA(D_00DC2800->f30 + 7, D_00DC2800->f32 + 7, "$O", 7, 0);
        func_006F0CEA(D_00DC2800->f30 + 54, D_00DC2800->f32 + 23, D_009121FC, 7, 0);
        func_006F0CEA(D_00DC2800->f30 + 54, D_00DC2800->f32 + 37, "7AIT", 7, 0);
        func_006E3FDD((P_00DC5CF8 *)((int)D_00DC2800 + 48), 0.0f);
    }
}

/* @draft 0x00700DE4 ff7 func_00700DE4 */
void func_00700DE4(void)
{
    D_00DC2898 = -1;
    switch (D_00912660) {
    case 1:
        switch (D_00DC28DC) {
        case 0:
            if (*(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 64) != -1) {
                func_006EBCC3(16, D_00DC2800->f0A + 13, (char *)func_006FE835(1, *(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 64) & 0xff), 7, 0x3e4ccccd);
            }
            D_00DC2898 = *(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 64) & 0xff;
            break;
        case 1:
            if (*(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 96) != -1) {
                func_006EBCC3(16, D_00DC2800->f0A + 13, (char *)func_006FE835(1, *(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 96) & 0xff), 7, 0x3e4ccccd);
            }
            D_00DC2898 = *(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 96) & 0xff;
        }
        break;
    case 3:
        func_006EB650(128);
        if (D_00DB1A9C[D_00DC294C + D_00DC295C] != -1) {
            func_006EBCC3(16, D_00DC2800->f0A + 13, (char *)func_006FE835(1, D_00DB1A9C[D_00DC294C + D_00DC295C] & 0xff), 7, 0x3e4ccccd);
        }
        D_00DC2898 = D_00DB1A9C[D_00DC294C + D_00DC295C] & 0xff;
    }
}

/* @draft 0x00700FEB ff7 func_00700FEB */
void func_00700FEB(void)
{
    D_00DC2898 = -1;
    switch (D_00912660) {
    case 1:
        switch (D_00DC28DC) {
        case 0:
            if (*(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 64) != -1) {
                func_006F0CEA(8, D_00DC2800->f0A + 7, (char *)func_006FE835(1, *(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 64) & 0xff), 7, 0x3e4ccccd);
            }
            D_00DC2898 = *(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 64) & 0xff;
            break;
        case 1:
            if (*(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 96) != -1) {
                func_006F0CEA(8, D_00DC2800->f0A + 7, (char *)func_006FE835(1, *(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 96) & 0xff), 7, 0x3e4ccccd);
            }
            D_00DC2898 = *(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 96) & 0xff;
        }
        break;
    case 3:
        func_006EB650(128);
        if (D_00DB1A9C[D_00DC294C + D_00DC295C] != -1) {
            func_006F0CEA(8, D_00DC2800->f0A + 7, (char *)func_006FE835(1, D_00DB1A9C[D_00DC294C + D_00DC295C] & 0xff), 7, 0x3e4ccccd);
        }
        D_00DC2898 = D_00DB1A9C[D_00DC294C + D_00DC295C] & 0xff;
    }
}

/* @draft 0x007011F2 ff7 func_007011F2 */
void func_007011F2(int arg0, int arg1)
{
    D_00BF7FC4 = 1;
    func_005CCFE8(D_00DB1A9C[D_00DC28A4[arg0].f00 + D_00DC28A4[arg0].f10]);
    func_00701252(D_00DB1A9C[D_00DC28A4[arg0].f00 + D_00DC28A4[arg0].f10], arg1);
}

/* @draft 0x00701252 ff7 func_00701252 */
void func_00701252(int arg0, int arg1)
{
    int local_28k;
    int local_24i;
    int local_20f;
    int local_1Cg;
    int local_18e;
    int local_14c;
    s16 local_10a[2];
    s16 local_Ci[2];
    int local_8h;
    S_006EBCC3_10 *local_4i;

    local_14c = arg0 & 0xff;
    if (arg0 != -1) {
        local_4i = func_004195AC(8, 11, 8);
        local_20f = D_00DAF546[local_14c].f0E;
        if (local_20f < 9) {
            func_006EBCC3(40, 244, (char *)(local_20f * 10 + (int)D_00911C00), 6, 0x3dcccccd);
        }
        func_006EBCC3(40, 214, (char *)func_006BCCC6(local_14c), 7, 0x3dced917);
        local_8h = func_006C1EB3(arg0 & 0xff);
        func_006EDDBB(13, 212, 128, 32, 16, 16, local_8h, 0, 0, 0x3dcccccd);
        if (local_14c != 48 && (local_14c != 73 && (local_14c != 90 && local_14c != 44))) {
            for (local_1Cg = 0; local_1Cg < D_00DC2894->f01; local_1Cg++) {
                if (local_1Cg < D_00DC2894->f00) {
                    func_006EDDBB(local_1Cg * 25 + 207, 212, 144, 32, 16, 16, local_8h, 0, 0, 0x3dcccccd);
                } else {
                    func_006EDDBB(local_1Cg * 25 + 207, 212, 144, 48, 16, 16, local_8h, 0, 0, 0x3dcccccd);
                }
            }
            func_006EF8F4(250, 270, D_00DC2894->f04, 7, 7, 0x3dcccccd);
            local_24i = (u32)arg0 >> 8 & 0xffffff;
            if (local_24i != 0xffffff) {
                func_006EF8F4(238, 244, local_24i, 8, 7, 0x3dcccccd);
            } else {
                func_006EBCC3(250, 244, D_0091231C, 7, 0x3dcccccd);
            }
            func_006EBCC3(108, 270, "4O", 5, 0x3dcccccd);
            func_006EBCC3(187, 300, "%QUIP", 5, 0x3dcccccd);
            func_006EBCC3(207, 244, D_009122F4, 5, 0x3dcccccd);
            func_006EBCC3(8, 300, "!BILITY", 5, 0x3dcccccd);
            func_006EBCC3(187, 300, "%QUIP", 5, 0x3dcccccd);
            switch (D_00BF7F64) {
            case 1:
                local_1Cg = 0;
                for (local_18e = local_1Cg; local_1Cg < 5; local_1Cg++) {
                    if (*(u8 *)((char *)D_00DC2894 + local_1Cg * 2 + 26) != 255) {
                        local_8h = *(u8 *)((char *)D_00DC2894 + local_1Cg * 2 + 27) ? 7 : 0;
                        func_006EBCC3(40, local_18e * 26 + 326, (char *)func_004195AC(0, *(u8 *)((char *)D_00DC2894 + local_1Cg * 2 + 26), 8), local_8h, 0x3dced917);
                        local_18e++;
                    }
                }
                break;
            case 2:
                func_006EBCC3(33, 326, (char *)func_004195AC(1, D_00DC2894->f1A, 8), 7, 0x3dced917);
                break;
            case 3:
            case 19:
                local_1Cg = 0;
                for (local_18e = local_1Cg; local_1Cg < 5; local_1Cg++) {
                    if (*(u8 *)((char *)D_00DC2894 + local_1Cg * 2 + 26) != 255) {
                        local_8h = *(u8 *)((char *)D_00DC2894 + local_1Cg * 2 + 27) ? 7 : 0;
                        func_006EBCC3(40, local_18e * 26 + 326, (char *)func_004195AC(5, *(u8 *)((char *)D_00DC2894 + local_1Cg * 2 + 26), 8), local_8h, 0x3dced917);
                        local_18e++;
                    }
                }
                break;
            default:
                switch (local_14c) {
                case 0:
                    func_006EBCC3(30, 326, D_009124AC, 7, 0);
                    func_006EFDFF(140, 330, D_00DC2894->f1B, 2, 6, 0x3dced917);
                    func_006EBDCC(127, 330, 179, 7, 0x3dced917);
                    func_006EBDCC(163, 330, 211, 7, 0x3dced917);
                    break;
                case 1:
                    func_006EBCC3(30, 326, D_00912498, 7, 0x3dcccccd);
                    func_006EFDFF(140, 330, D_00DC2894->f1B, 2, 6, 0x3dcccccd);
                    func_006EBDCC(127, 330, 179, 7, 0x3dced917);
                    func_006EBDCC(163, 330, 211, 7, 0x3dced917);
                    break;
                case 2:
                    func_006EBCC3(30, 326, D_00912394, 7, 0x3dcccccd);
                    func_006EFDFF(143, 330, D_00DC2894->f1B, 2, 6, 0x3dcccccd);
                    func_006EBDCC(130, 330, 179, 7, 0x3dced917);
                    func_006EBDCC(166, 330, 211, 7, 0x3dced917);
                    break;
                case 3:
                    func_006EBCC3(30, 326, D_009123BC, 7, 0);
                    func_006EFDFF(113, 328, D_00DC2894->f1B, 2, 6, 0x3dcccccd);
                    func_006EBDCC(100, 330, 179, 7, 0x3dced917);
                    func_006EBDCC(137, 330, 211, 7, 0x3dced917);
                    break;
                case 4:
                    func_006EBCC3(18, 326, D_009123D0, 7, 0x3dcccccd);
                    func_006EFDFF(100, 330, D_00DC2894->f1B, 2, 6, 0x3dcccccd);
                    func_006EBDCC(87, 328, 179, 7, 0x3dced917);
                    func_006EBDCC(123, 328, 211, 7, 0x3dced917);
                    break;
                case 16:
                    func_006EBCC3(30, 326, D_009123A8, 7, 0x3dcccccd);
                    func_006EFDFF(113, 330, D_00DC2894->f1B, 3, 6, 0x3dcccccd);
                    func_006EBDCC(102, 330, 179, 7, 0x3dced917);
                    func_006EBDCC(148, 330, 211, 7, 0x3dced917);
                    break;
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                    func_006EBCC3(30, 326, (char *)((local_14c + 25) * 20 + (int)D_00912268), 7, 0x3dcccccd);
                    break;
                default:
                    func_006EBCC3(30, 326, (char *)func_006BCCC6(local_14c), 7, 0x3dcccccd);
                }
            }
            func_00701C3E();
        } else {
            switch (local_14c) {
            case 44:
                local_28k = (u32)arg0 >> 8;
                func_006F02EA(40, 306, 300, 156);
                for (local_1Cg = 0; local_1Cg < 7; local_1Cg++) {
                    for (local_20f = 0; local_20f < 2; local_20f++) {
                        if (local_28k & 1 << (local_20f + local_1Cg * 2 + arg1 / 26 * 2) % 24) {
                            func_006EBCC3(local_20f ? 203 : 48, local_1Cg * 26 + 309 - arg1 % 26, (char *)func_004195AC(2, (local_20f + local_1Cg * 2 + arg1 / 26 * 2) % 24, 8), 7, 0x3dcccccd);
                        }
                    }
                }
                func_006F0502();
                local_10a[0] = 40;
                local_10a[1] = 304;
                local_Ci[0] = 300;
                local_Ci[1] = 161;
                func_006ECBCC((S_006ECBCC_8 *)(int)local_10a, 0.11f);
                for (local_1Cg = 0; local_1Cg < 24; local_1Cg++) {
                    if (local_28k & 1 << local_1Cg) {
                        func_006EDDBB(local_1Cg % 12 * 25 + 40, local_1Cg / 12 * 29 + 246, 144, 32, 16, 16, local_8h, 0, 0, 0x3dcccccd);
                    } else {
                        func_006EDDBB(local_1Cg % 12 * 25 + 40, local_1Cg / 12 * 29 + 246, 144, 48, 16, 16, local_8h, 0, 0, 0x3dcccccd);
                    }
                }
            }
        }
    }
}

/* @draft 0x00701C3E ff7 func_00701C3E */
void func_00701C3E(void)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = 0;
    for (local_8 = local_Cb; local_Cb < 8; local_Cb++) {
        if (*(s16 *)((char *)D_00DC2894 + local_Cb * 2 + 10)) {
            if (func_00701D9A(*(s16 *)((char *)D_00DC2894 + local_Cb * 2 + 10))) {
                func_006EBDCC(300, local_8 * 24 + 330, 225, 7, 0x3dcccccd);
                local_4i = 2;
            } else {
                func_006EBDCC(300, local_8 * 24 + 330, 179, 7, 0x3dcccccd);
                local_4i = 6;
            }
            func_006EFDFF(313, local_8 * 24 + 330, func_00701DA8(*(s16 *)((char *)D_00DC2894 + local_Cb * 2 + 10)), 2, local_4i, 0x3dcccccd);
            func_006EBCC3(200, local_8 * 24 + 326, (char *)((local_Cb + 20) * 20 + (int)D_00912268), 7, 0x3dcccccd);
            if (local_Cb > 5) {
                func_006EBDCC(337, local_8 * 24 + 328, 211, 7, 0x3dcccccd);
            }
            local_8++;
        }
    }
}

/* @draft 0x00701D9A ff7 func_00701D9A */
int func_00701D9A(int arg0)
{
    return arg0 < 0;
}

/* @draft 0x00701DA8 ff7 func_00701DA8 */
int func_00701DA8(int arg0)
{
    return arg0 < 0 ? 0 - arg0 : arg0;
}

/* @draft 0x00701DC9 ff7 func_00701DC9 */
void func_00701DC9(int arg0, int arg1)
{
    D_00BF7FC4 = 1;
    func_005CCFE8(D_00DB1A9C[D_00DC28A4[arg0].f00 + D_00DC28A4[arg0].f10]);
    func_00701E29(D_00DB1A9C[D_00DC28A4[arg0].f00 + D_00DC28A4[arg0].f10], arg1);
}

/* @draft 0x00701E29 ff7 func_00701E29 */
void func_00701E29(int arg0, int arg1)
{
    int local_28k;
    int local_24i;
    int local_20f;
    int local_1Cg;
    int local_18e;
    int local_14c;
    s16 local_10a[2];
    s16 local_Ci[2];
    int local_8h;
    S_006EBCC3_10 *local_4i;

    local_14c = arg0 & 0xff;
    if (arg0 != -1) {
        local_4i = func_004195AC(8, 11, 8);
        local_20f = D_00DAF546[local_14c].f0E;
        if (local_20f < 9) {
            func_006F0CEA(20, 122, (char *)(local_20f * 10 + (int)D_00911C00), 6, 0x3dcccccd);
        }
        func_006F0CEA(20, 107, (char *)func_006BCCC6(local_14c), 7, 0x3dced917);
        local_8h = func_006C1EB3(arg0 & 0xff);
        func_006F2F00(7, 106, 128, 32, 16, 16, local_8h, 0, 0, 0x3dcccccd);
        if (local_14c != 48 && (local_14c != 73 && (local_14c != 90 && local_14c != 44))) {
            for (local_1Cg = 0; local_1Cg < D_00DC2894->f01; local_1Cg++) {
                if (local_1Cg < D_00DC2894->f00) {
                    func_006F2F00(local_1Cg * 13 + 104, 106, 144, 32, 16, 16, local_8h, 0, 0, 0x3dcccccd);
                } else {
                    func_006F2F00(local_1Cg * 13 + 104, 106, 144, 48, 16, 16, local_8h, 0, 0, 0x3dcccccd);
                }
            }
            func_006F3116(125, 135, D_00DC2894->f04, 7, 7, 0x3dcccccd);
            local_24i = (u32)arg0 >> 8 & 0xffffff;
            if (local_24i != 0xffffff) {
                func_006F3116(119, 122, local_24i, 8, 7, 0x3dcccccd);
            } else {
                func_006F0CEA(125, 122, D_0091231C, 7, 0x3dcccccd);
            }
            func_006F0CEA(54, 135, "4O", 5, 0x3dcccccd);
            func_006F0CEA(94, 150, "%QUIP", 5, 0x3dcccccd);
            func_006F0CEA(104, 122, D_009122F4, 5, 0x3dcccccd);
            func_006F0CEA(4, 150, "!BILITY", 5, 0x3dcccccd);
            func_006F0CEA(94, 150, "%QUIP", 5, 0x3dcccccd);
            switch (D_00BF7F64) {
            case 1:
                local_1Cg = 0;
                for (local_18e = local_1Cg; local_1Cg < 5; local_1Cg++) {
                    if (*(u8 *)((char *)D_00DC2894 + local_1Cg * 2 + 26) != 255) {
                        local_8h = *(u8 *)((char *)D_00DC2894 + local_1Cg * 2 + 27) ? 7 : 0;
                        func_006F0CEA(20, local_18e * 13 + 163, (char *)func_004195AC(0, *(u8 *)((char *)D_00DC2894 + local_1Cg * 2 + 26), 8), local_8h, 0x3dced917);
                        local_18e++;
                    }
                }
                break;
            case 2:
                func_006F0CEA(17, 163, (char *)func_004195AC(1, D_00DC2894->f1A, 8), 7, 0x3dced917);
                break;
            case 3:
            case 19:
                local_1Cg = 0;
                for (local_18e = local_1Cg; local_1Cg < 5; local_1Cg++) {
                    if (*(u8 *)((char *)D_00DC2894 + local_1Cg * 2 + 26) != 255) {
                        local_8h = *(u8 *)((char *)D_00DC2894 + local_1Cg * 2 + 27) ? 7 : 0;
                        func_006F0CEA(20, local_18e * 13 + 163, (char *)func_004195AC(5, *(u8 *)((char *)D_00DC2894 + local_1Cg * 2 + 26), 8), local_8h, 0x3dced917);
                        local_18e++;
                    }
                }
                break;
            default:
                switch (local_14c) {
                case 0:
                    func_006F0CEA(15, 163, D_009124AC, 7, 0);
                    func_006F3646(70, 165, D_00DC2894->f1B, 2, 6, 0x3dced917);
                    func_006F0DF3(64, 165, 179, 7, 0x3dced917);
                    func_006F0DF3(82, 165, 211, 7, 0x3dced917);
                    break;
                case 1:
                    func_006F0CEA(15, 163, D_00912498, 7, 0x3dcccccd);
                    func_006F3646(70, 165, D_00DC2894->f1B, 2, 6, 0x3dcccccd);
                    func_006F0DF3(64, 165, 179, 7, 0x3dced917);
                    func_006F0DF3(82, 165, 211, 7, 0x3dced917);
                    break;
                case 2:
                    func_006F0CEA(15, 163, D_00912394, 7, 0x3dcccccd);
                    func_006F3646(72, 165, D_00DC2894->f1B, 2, 6, 0x3dcccccd);
                    func_006F0DF3(65, 165, 179, 7, 0x3dced917);
                    func_006F0DF3(83, 165, 211, 7, 0x3dced917);
                    break;
                case 3:
                    func_006F0CEA(15, 163, D_009123BC, 7, 0);
                    func_006F3646(57, 164, D_00DC2894->f1B, 2, 6, 0x3dcccccd);
                    func_006F0DF3(50, 165, 179, 7, 0x3dced917);
                    func_006F0DF3(69, 165, 211, 7, 0x3dced917);
                    break;
                case 4:
                    func_006F0CEA(9, 163, D_009123D0, 7, 0x3dcccccd);
                    func_006F3646(50, 165, D_00DC2894->f1B, 2, 6, 0x3dcccccd);
                    func_006F0DF3(44, 164, 179, 7, 0x3dced917);
                    func_006F0DF3(62, 164, 211, 7, 0x3dced917);
                    break;
                case 16:
                    func_006F0CEA(15, 163, D_009123A8, 7, 0x3dcccccd);
                    func_006F3646(57, 165, D_00DC2894->f1B, 3, 6, 0x3dcccccd);
                    func_006F0DF3(51, 165, 179, 7, 0x3dced917);
                    func_006F0DF3(74, 165, 211, 7, 0x3dced917);
                    break;
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                    func_006F0CEA(15, 163, (char *)((local_14c + 25) * 20 + (int)D_00912268), 7, 0x3dcccccd);
                    break;
                default:
                    func_006F0CEA(15, 163, (char *)func_006BCCC6(local_14c), 7, 0x3dcccccd);
                }
            }
            func_007027C1();
        } else {
            switch (local_14c) {
            case 44:
                local_28k = (u32)arg0 >> 8;
                func_006F3B5E(20, 153, 150, 78);
                for (local_1Cg = 0; local_1Cg < 7; local_1Cg++) {
                    for (local_20f = 0; local_20f < 2; local_20f++) {
                        if (local_28k & 1 << (local_20f + local_1Cg * 2 + arg1 / 13 * 2) % 24) {
                            func_006F0CEA(local_20f ? 102 : 24, local_1Cg * 13 + 155 - arg1 % 13, (char *)func_004195AC(2, (local_20f + local_1Cg * 2 + arg1 / 13 * 2) % 24, 8), 7, 0x3dcccccd);
                        }
                    }
                }
                func_006F3CA6();
                local_10a[0] = 20;
                local_10a[1] = 152;
                local_Ci[0] = 150;
                local_Ci[1] = 81;
                func_006F1C5F((S_006F1C5F_8 *)(int)local_10a, 0.11f);
                for (local_1Cg = 0; local_1Cg < 24; local_1Cg++) {
                    if (local_28k & 1 << local_1Cg) {
                        func_006F2F00(local_1Cg % 12 * 13 + 20, local_1Cg / 12 * 15 + 123, 144, 32, 16, 16, local_8h, 0, 0, 0x3dcccccd);
                    } else {
                        func_006F2F00(local_1Cg % 12 * 13 + 20, local_1Cg / 12 * 15 + 123, 144, 48, 16, 16, local_8h, 0, 0, 0x3dcccccd);
                    }
                }
            }
        }
    }
}

/* @draft 0x007027C1 ff7 func_007027C1 */
void func_007027C1(void)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = 0;
    for (local_8 = local_Cb; local_Cb < 8; local_Cb++) {
        if (*(s16 *)((char *)D_00DC2894 + local_Cb * 2 + 10)) {
            if (func_00701D9A(*(s16 *)((char *)D_00DC2894 + local_Cb * 2 + 10))) {
                func_006F0DF3(150, local_8 * 12 + 165, 225, 7, 0x3dcccccd);
                local_4i = 2;
            } else {
                func_006F0DF3(150, local_8 * 12 + 165, 179, 7, 0x3dcccccd);
                local_4i = 6;
            }
            func_006F3646(157, local_8 * 12 + 165, func_00701DA8(*(s16 *)((char *)D_00DC2894 + local_Cb * 2 + 10)), 2, local_4i, 0x3dcccccd);
            func_006F0CEA(100, local_8 * 12 + 163, (char *)((local_Cb + 20) * 20 + (int)D_00912268), 7, 0x3dcccccd);
            if (local_Cb > 5) {
                func_006F0DF3(169, local_8 * 12 + 164, 211, 7, 0x3dcccccd);
            }
            local_8++;
        }
    }
}

/* @draft 0x0070291A ff7 func_0070291A */
void func_0070291A(int arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    func_006F02EA(0, 197, 640, 277);
    local_Cb = (D_00DC28A4[arg0].f2C != 0) + 10;
    for (local_8 = 0; local_8 < local_Cb; local_8++) {
        if (D_00DB1A9C[local_8 + D_00DC28A4[arg0].f10] != -1) {
            func_006EBCC3(427, local_8 * 26 + D_00DC28A4[arg0].f20 * 6 + 210, (char *)func_006BCCC6(D_00DB1A9C[local_8 + D_00DC28A4[arg0].f10] & 0xff), 7, 0x3e4ccccd);
        }
    }
    D_00DBBDE8 = 10;
    D_00DBBDEA = 200;
    D_00DBBDEC = D_00DC28A4[arg0].f10;
    D_00DBBDEE = 618;
    D_00DBBDF0 = 197;
    D_00DBBDF2 = 17;
    D_00DBBDF4 = 277;
    func_006ED430((S_006ED430_8 *)&D_00DBBDE8, 0x3e4ccccd);
    for (local_8 = 0; local_8 < local_Cb; local_8++) {
        local_4i = func_006C1EB3(D_00DB1A9C[local_8 + D_00DC28A4[arg0].f10] & 0xff);
        if (D_00DB1A9C[local_8 + D_00DC28A4[arg0].f10] != -1) {
            func_006EDDBB(403, local_8 * 26 + D_00DC28A4[arg0].f20 * 6 + 210, 128, 32, 16, 16, local_4i, 0, 0, 0x3e4ccccd);
        }
    }
    func_006F0502();
}

/* @draft 0x00702AEB ff7 func_00702AEB */
void func_00702AEB(int arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    func_006F3B5E(0, 99, 320, 139);
    local_Cb = (D_00DC28A4[arg0].f2C != 0) + 10;
    for (local_8 = 0; local_8 < local_Cb; local_8++) {
        if (D_00DB1A9C[local_8 + D_00DC28A4[arg0].f10] != -1) {
            func_006F0CEA(214, local_8 * 13 + D_00DC28A4[arg0].f20 * 3 + 105, (char *)func_006BCCC6(D_00DB1A9C[local_8 + D_00DC28A4[arg0].f10] & 0xff), 7, 0x3e4ccccd);
        }
    }
    D_00DBBDE8 = 10;
    D_00DBBDEA = 200;
    D_00DBBDEC = D_00DC28A4[arg0].f10;
    D_00DBBDEE = 309;
    D_00DBBDF0 = 99;
    D_00DBBDF2 = 9;
    D_00DBBDF4 = 139;
    func_006F2547((S_006F2547_8 *)&D_00DBBDE8, 0x3e4ccccd);
    for (local_8 = 0; local_8 < local_Cb; local_8++) {
        local_4i = func_006C1EB3(D_00DB1A9C[local_8 + D_00DC28A4[arg0].f10] & 0xff);
        if (D_00DB1A9C[local_8 + D_00DC28A4[arg0].f10] != -1) {
            func_006F2F00(202, local_8 * 13 + D_00DC28A4[arg0].f20 * 3 + 105, 128, 32, 16, 16, local_4i, 0, 0, 0x3e4ccccd);
        }
    }
    func_006F3CA6();
}

/* @draft 0x00702CB0 ff7 func_00702CB0 */
void func_00702CB0(int arg0)
{
    switch (D_00912660) {
    case 1:
        func_006FE830();
        D_00BF7FC4 = 1;
        switch (D_00DC28DC) {
        case 0:
            func_005CCFE8(*(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 64));
            func_00701252(*(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 64), arg0);
            break;
        case 1:
            func_005CCFE8(*(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 96));
            func_00701252(*(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 96), arg0);
        }
        break;
    case 3:
        func_007011F2(3, arg0);
        func_0070291A(3);
        break;
    case 0:
        if (!D_00DC28A4[0].f00) {
            func_006FE87E();
        }
    case 8:
    case 9:
    case 10:
        if (D_00DC28A4[0].f00) {
            if (D_00912660 && D_00912660 != 8) {
                func_007011F2(9, arg0);
            }
            func_0070291A(9);
        }
        break;
    case 4:
        func_006FE87E();
        break;
    default:
        func_006FE87E();
        switch (D_00DBBDE0[D_00DC2984 + D_00DC2980 * 4].f01) {
        case 1:
        case 8:
            func_006FEB30((int)D_00DAAC78);
            break;
        case 2:
        case 9:
            func_006FF80B((int)D_00DAB298);
            break;
        case 4:
            func_006FFBFB((int)D_00DAB458);
        }
    }
}

/* @draft 0x00702EC0 ff7 func_00702EC0 */
void func_00702EC0(int arg0)
{
    switch (D_00912660) {
    case 1:
        D_00BF7FC4 = 1;
        switch (D_00DC28DC) {
        case 0:
            func_005CCFE8(*(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 64));
            func_00701E29(*(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 64), arg0);
            break;
        case 1:
            func_005CCFE8(*(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 96));
            func_00701E29(*(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 96), arg0);
        }
        break;
    case 3:
        func_00701DC9(3, arg0);
        func_00702AEB(3);
        break;
    case 0:
        if (!D_00DC28A4[0].f00) {
            func_006FE9D7();
        }
    case 8:
    case 9:
    case 10:
        if (D_00DC28A4[0].f00) {
            if (D_00912660 && D_00912660 != 8) {
                func_00701DC9(9, arg0);
            }
            func_00702AEB(9);
        }
        break;
    case 4:
        func_006FE9D7();
        break;
    default:
        func_006FE9D7();
        switch (D_00DBBDE0[D_00DC2984 + D_00DC2980 * 4].f01) {
        case 1:
        case 8:
            func_006FF19F((int)D_00DAAC78);
            break;
        case 2:
        case 9:
            func_006FFA03((int)D_00DAB298);
            break;
        case 4:
            func_006FFE3A((int)D_00DAB458);
        }
    }
}

/* WHAT IT DOES: Draws the materia menu and handles its input, for one frame.
 * HOW: Finds the records of the character shown, draws the parts of the menu for the 640 by 480
 *      or the 320 by 240 screen, and runs the step in D_00912660. While the lowest bit of
 *      D_00DB2133 is set, several of the actions are refused. Each empty if (0) is a test the
 *      compiler left out: no code of it is left, only a gap in the order the registers are
 *      used.
 * Entry: frame counter, handed on to the drawing. Exit: nothing. */
/* @implements 0x007030CB ff7 func_007030CB */
void func_007030CB(int arg0)
{
    int local_38j;
    int unused_34b[2];
    int local_2Ci;
    int local_28;
    u8 *local_24e;
    int local_20c;
    int local_1Cd;
    int local_18n;
    int local_14;
    int unused_10g[4];

    if (0) {
        /* left out by the compiler */
    }
    local_38j = D_00DB2133 & 1;
    D_00DC2894 = (P_00DC2894 *)&D_00DC2808[0];
    D_00BF7FC0 = (S_005CD1E8_m4 *)&D_00DC2808[0];
    for (local_20c = 0; local_20c < 128; local_20c++) {
        D_00DC2808[local_20c] = 255;
    }
    D_00DBBDE0 = (P_00DBBDE0 *)(D_00DC2C20 * 0x440 + (int)D_00DABACC);
    D_00DC2C24 = D_0090AFE8[D_00DB1818[D_00DC2C20]];
    D_00DBBDF8 = (P_00DBBDF8 *)&D_00DB1374[0].f00;
    if (D_00DB28F4 != 1) {
        func_006BFA66(D_00DB27F8);
        if (!D_00DC2C44) {
            func_00700198(arg0);
            func_00700DE4();
            func_00702CB0(arg0);
            func_00704D47();
            func_006EB650(10);
            func_006EBCC3(320, 32, (char *)func_006BCCDB(D_00DBBDF8[D_00DC2C24].f1C + 128), 7, 0x3e4ccccd);
            func_006EBCC3(320, 84, (char *)func_006BCCDB(D_00DBBDF8[D_00DC2C24].f1D + 256), 7, 0x3e4ccccd);
            func_006EBCC3(267, 32, D_00912268, 5, 0x3e4ccccd);
            func_006EBCC3(267, 84, D_0091227C, 5, 0x3e4ccccd);
            func_006EBCC3(280, 60, D_009122B8, 7, 0x3e4ccccd);
            func_006EBCC3(280, 111, D_009122CC, local_38j ? 0 : 7, 0x3e4ccccd);
            func_007049F1(357, 59, (u8 *)(D_00DBBDF8[D_00DC2C24].f1C * 44 + (int)&D_00DAFD18[0].f1C), (int *)((int)D_00DBBDF8 + D_00DC2C24 * 132 + 64));
            func_007049F1(357, 109, (u8 *)(D_00DBBDF8[D_00DC2C24].f1D * 36 + (int)&D_00DAE2CA[0].f07), (int *)((int)D_00DBBDF8 + D_00DC2C24 * 132 + 96));
            func_006DDEE0(D_00DC2800, 0.3f);
            func_006DDEE0((P_00DC5CF8 *)((int)D_00DC2800 + 8), 0.4f);
            switch ((u32)D_00912660) {
            case 1:
            case 3:
            case 8:
            case 9:
L_0070337E:
                func_006DDEE0((P_00DC5CF8 *)((int)D_00DC2800 + 16), 0.5f);
                func_006DDEE0((P_00DC5CF8 *)((int)D_00DC2800 + 24), 0.6f);
                break;
            default:
                if (D_00DC28A4[0].f00) {
                    goto L_0070337E;
                }
                func_006DDEE0((P_00DC5CF8 *)((int)D_00DC2800 + 32), 0.5f);
            }
        } else {
            func_00704EB4(arg0);
        }
    } else {
        func_006BFEC7(D_00DB27F8);
        if (!D_00DC2C44) {
            func_007007CA(arg0);
            func_00700FEB();
            func_00702EC0(arg0);
            func_00704D7B();
            func_006EB650(10);
            func_006F0CEA(160, 16, (char *)func_006BCCDB(D_00DBBDF8[D_00DC2C24].f1C + 128), 7, 0x3e4ccccd);
            func_006F0CEA(160, 42, (char *)func_006BCCDB(D_00DBBDF8[D_00DC2C24].f1D + 256), 7, 0x3e4ccccd);
            func_006F0CEA(134, 16, D_00912268, 5, 0x3e4ccccd);
            func_006F0CEA(134, 42, D_0091227C, 5, 0x3e4ccccd);
            func_006F0CEA(140, 30, D_009122B8, 7, 0x3e4ccccd);
            func_006F0CEA(140, 56, D_009122CC, local_38j ? 0 : 7, 0x3e4ccccd);
            func_00704B9C(179, 30, (u8 *)(D_00DBBDF8[D_00DC2C24].f1C * 44 + (int)&D_00DAFD18[0].f1C), (int *)((int)D_00DBBDF8 + D_00DC2C24 * 132 + 64));
            func_00704B9C(179, 55, (u8 *)(D_00DBBDF8[D_00DC2C24].f1D * 36 + (int)&D_00DAE2CA[0].f07), (int *)((int)D_00DBBDF8 + D_00DC2C24 * 132 + 96));
            func_006E3FDD(D_00DC2800, 0.3f);
            func_006E3FDD((P_00DC5CF8 *)((int)D_00DC2800 + 8), 0.4f);
            switch ((u32)D_00912660) {
            case 1:
            case 3:
            case 8:
            case 9:
L_007035FC:
                func_006E3FDD((P_00DC5CF8 *)((int)D_00DC2800 + 16), 0.5f);
                func_006E3FDD((P_00DC5CF8 *)((int)D_00DC2800 + 24), 0.6f);
                break;
            default:
                if (D_00DC28A4[0].f00) {
                    goto L_007035FC;
                }
                func_006E3FDD((P_00DC5CF8 *)((int)D_00DC2800 + 32), 0.5f);
            }
        } else {
            func_0070579E(arg0);
        }
    }
    if (!func_006BF9C8() && !func_006BAB30()) {
        switch (D_00912660) {
        case 0:
        case 1:
        case 8:
            if (func_006EB5B1(4)) {
                do {
                    D_00DC2C20--;
                    if (D_00DC2C20 < 0) {
                        D_00DC2C20 = 2;
                    }
                } while (D_00DB1818[D_00DC2C20] == 255);
            } else {
                if (func_006EB5B1(8)) {
                    do {
                        D_00DC2C20++;
                        if (D_00DC2C20 > 2) {
                            D_00DC2C20 = 0;
                        }
                    } while (D_00DB1818[D_00DC2C20] == 255);
                }
            }
        }
        switch (D_00912660) {
        case 1:
            local_28 = D_00DC28A4[0].f34;
            func_006EAF72((S_006EAF72_8 *)&D_00DC28A4[0].f34);
            break;
        case 4:
            local_28 = D_00DC2980;
            local_2Ci = D_00DC2984;
            func_006EAF72((S_006EAF72_8 *)&D_00DC2980);
            local_14 = D_00DC2980 - local_28;
            local_1Cd = D_00DC2984 - local_2Ci;
            while (1) {
                if (!local_1Cd && (!local_14 && D_00DBBDE0[D_00DC2980 * 4 + D_00DC2984].f03)) {
                    D_00DC2984 = 0;
                    D_00DC2980 = 0;
                }
                if (!D_00DBBDE0[D_00DC2980 * 4 + D_00DC2984].f03) {
                    break;
                }
                D_00DC2984 += local_1Cd;
                D_00DC2980 += local_14;
                D_00DC2984 &= 3;
                D_00DC2980 %= D_00DABA81[D_00DC2C20].f20;
            }
            break;
        case 11:
            break;
        default:
            func_006EAF72((S_006EAF72_8 *)(D_00912660 * 56 + (int)D_00DC28A0));
        }
        switch ((u32)D_00912660) {
        case 0:
            if (func_006EB5B1(64) || func_006EB51C(0x2000, 4)) {
                D_00DC28DC = D_00DC28A4[0].f00;
                D_00912660 = 1;
            } else {
                if (func_0041AAE4(32)) {
                    if (!D_00DC28A4[0].f00) {
                        func_0073B9CA(1);
                        D_00912660 = 4;
                        func_006EAEF0((S_006EAEF0_8 *)&D_00DC2980, 0, 0, D_00DABA81[D_00DC2C20].f20, 4, 0, 0, D_00DABA81[D_00DC2C20].f20, 4, 0, 0, 1, 1, 0, 0);
                    } else if (!local_38j) {
                        func_0073B9CA(1);
                        D_00912660 = 8;
                        func_006C39C8(1);
                        func_006EAEF0((S_006EAEF0_8 *)D_00DC2A60, 0, 0, 1, 4, 0, 0, 1, 4, 0, 0, 0, 1, 0, 0);
                        func_006EAEF0((S_006EAEF0_8 *)D_00DC2A98, 0, 0, 1, 10, 0, 0, 1, 200, 0, 0, 0, 0, 0, 0);
                    } else {
                        func_0073B9CA(3);
                    }
                }
            }
            break;
        case 1:
            if (func_006EB51C(0x8000, 8) && (local_28 == D_00DC28A4[0].f34 && !local_28)) {
                D_00DC28A4[0].f00 = D_00DC28DC;
                D_00912660 = 0;
            } else {
                if (func_0041AAE4(32)) {
                    switch (D_00DC28DC) {
                    case 0:
                        local_24e = func_006C1AE8(D_00DC2C20);
                        break;
                    case 1:
                        local_24e = func_006C1AA2(D_00DC2C20);
                    }
                    if (local_24e[D_00DC28A4[0].f34] && !local_38j) {
                        func_0073B9CA(1);
                        D_00912660 = 3;
                    } else {
                        if (local_38j && D_00DB1818[D_00DC2C20] == 10) {
                            func_006BAB3C(D_00912244, 7);
                        }
                        func_0073B9CA(3);
                    }
                } else {
                    if (func_0041AAE4(16)) {
                        switch (D_00DC28DC) {
                        case 0:
                            local_24e = func_006C1AE8(D_00DC2C20);
                            if (local_24e[D_00DC28A4[0].f34] && !local_38j) {
                                if (*(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 64) != -1) {
                                    if (func_006C22AA(*(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 64)) == -1) {
                                        func_0073B9CA(447);
                                        *(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 64) = -1;
                                        func_006BB61B(D_00DC2C20);
                                        func_005CB23C(D_00DC2C20);
                                        func_005CB097();
                                    } else {
                                        func_0073B9CA(3);
                                    }
                                } else {
                                    func_0073B9CA(3);
                                }
                            } else {
                                if (local_38j && D_00DB1818[D_00DC2C20] == 10) {
                                    func_006BAB3C(D_00912244, 7);
                                }
                                func_0073B9CA(3);
                            }
                            break;
                        case 1:
                            local_24e = func_006C1AA2(D_00DC2C20);
                            if (local_24e[D_00DC28A4[0].f34] && !local_38j) {
                                if (*(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 96) != -1) {
                                    if (func_006C22AA(*(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 96)) == -1) {
                                        func_0073B9CA(447);
                                        *(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 96) = -1;
                                        func_006BB61B(D_00DC2C20);
                                        func_005CB23C(D_00DC2C20);
                                        func_005CB097();
                                    } else {
                                        func_0073B9CA(3);
                                    }
                                } else {
                                    func_0073B9CA(3);
                                }
                            } else {
                                if (local_38j && D_00DB1818[D_00DC2C20] == 10) {
                                    func_006BAB3C(D_00912244, 7);
                                }
                                func_0073B9CA(3);
                            }
                        }
                    } else {
                        if (func_0041AAE4(64)) {
                            func_0073B9CA(4);
                            func_006BF9D2(5, 0);
                            func_006BCCAE(0);
                            func_00706DFC();
                        } else {
                            if (func_0041AAE4(128)) {
                                func_0073B9CA(1);
                                func_006BF9D2(4, 4);
                                func_006BCCAE(4);
                                D_00DB2870 = D_00DC2C20;
                                func_00706DFC();
                            }
                        }
                    }
                }
            }
            break;
        case 3:
            if (!D_00DC2978) {
                if (func_0041AAE4(32)) {
                    func_0073B9CA(447);
                    switch (D_00DC28DC) {
                    case 0:
                        local_18n = *(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 64);
                        *(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 64) = D_00DB1A9C[D_00DC295C + D_00DC294C];
                        D_00DB1A9C[D_00DC295C + D_00DC294C] = local_18n;
                        D_00912660 = 1;
                        break;
                    case 1:
                        local_18n = *(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 96);
                        *(int *)((char *)D_00DBBDF8 + D_00DC2C24 * 132 + D_00DC28A4[0].f34 * 4 + 96) = D_00DB1A9C[D_00DC295C + D_00DC294C];
                        D_00DB1A9C[D_00DC295C + D_00DC294C] = local_18n;
                        D_00912660 = 1;
                    }
                    func_006BB61B(D_00DC2C20);
                    func_005CB23C(D_00DC2C20);
                    func_005CB097();
                } else {
                    if (func_0041AAE4(64)) {
                        func_0073B9CA(4);
                        D_00912660 = 1;
                    }
                }
            }
            break;
        case 4:
            if (func_0041AAE4(32)) {
                func_0073B9CA(1);
                switch ((u32)D_00DBBDE0[D_00DC2980 * 4 + D_00DC2984].f01) {
                case 1:
                case 8:
                    func_00704946();
                    D_00912660 = 5;
                    func_006EAEF0((S_006EAEF0_8 *)&D_00DC29B8, 0, 0, 3, 3, 0, 0, 3, 18, 0, 0, 2, 0, 0, 1);
                    break;
                case 2:
                case 9:
                    D_00912660 = 6;
                    func_006EAEF0((S_006EAEF0_8 *)&D_00DC29F0, 0, 0, 1, 3, 0, 0, 1, 16, 0, 0, 0, 0, 0, 1);
                    break;
                case 4:
                    D_00912660 = 7;
                    func_006EAEF0((S_006EAEF0_8 *)&D_00DC2A28, 0, 0, 2, 3, 0, 0, 2, 12, 0, 0, 2, 0, 0, 1);
                }
            } else {
                if (func_0041AAE4(64)) {
                    func_0073B9CA(4);
                    D_00912660 = 0;
                }
            }
            break;
        case 5:
            if (!D_00DC29E8 && func_0041AAE4(64)) {
                func_0073B9CA(4);
                D_00912660 = 4;
            }
            break;
        case 6:
            if (!D_00DC2A20 && func_0041AAE4(64)) {
                func_0073B9CA(4);
                D_00912660 = 4;
            }
            break;
        case 7:
            if (!D_00DC2A58 && func_0041AAE4(64)) {
                func_0073B9CA(4);
                D_00912660 = 4;
            }
            break;
        case 8:
            if (func_0041AAE4(32)) {
                switch ((u32)D_00DC2A64) {
                case 0:
                    func_0073B9CA(1);
                    func_0070446A(0);
                    break;
                case 1:
                    func_00704DAF();
                    func_0073B9CA(1);
                    D_00912660 = 11;
                    D_00DC2C44 = 1;
                    break;
                case 2:
                    func_0073B9CA(447);
                    for (local_20c = 0; local_20c < 8; local_20c++) {
                        local_18n = *(int *)((char *)D_00DB1374 + D_0090AFE8[D_00DB1818[D_00DC2C20]] * 132 + local_20c * 4 + 64);
                        if (local_18n != -1 && local_18n != func_006C22AA(local_18n)) {
                            *(int *)((char *)D_00DB1374 + D_0090AFE8[D_00DB1818[D_00DC2C20]] * 132 + local_20c * 4 + 64) = -1;
                        }
                        local_18n = *(int *)((char *)D_00DB1374 + D_0090AFE8[D_00DB1818[D_00DC2C20]] * 132 + local_20c * 4 + 96);
                        if (local_18n != -1 && local_18n != func_006C22AA(local_18n)) {
                            *(int *)((char *)D_00DB1374 + D_0090AFE8[D_00DB1818[D_00DC2C20]] * 132 + local_20c * 4 + 96) = -1;
                        }
                    }
                    func_006BB61B(D_00DC2C20);
                    func_005CB23C(D_00DC2C20);
                    func_005CB097();
                    break;
                case 3:
                    func_0073B9CA(1);
                    D_00912660 = 9;
                }
            } else {
                if (func_0041AAE4(64)) {
                    func_0073B9CA(4);
                    D_00912660 = 0;
                }
            }
            break;
        case 9:
            if (!D_00DC2AC8) {
                if (func_0041AAE4(32)) {
                    if (D_00DB1A9C[D_00DC2A9C + D_00DC2AAC] != -1) {
                        func_0073B9CA(1);
                        func_006EAEF0((S_006EAEF0_8 *)D_00DC2AD0, 0, 1, 1, 2, 0, 0, 1, 2, 0, 0, 0, 1, 0, 0);
                        D_00912660 = 10;
                    } else {
                        func_0073B9CA(3);
                    }
                } else {
                    if (func_0041AAE4(64)) {
                        func_0073B9CA(4);
                        D_00912660 = 8;
                    }
                }
            }
            break;
        case 10:
            if (func_0041AAE4(32)) {
                if (!D_00DC2AD4) {
                    func_0073B9CA(1);
                    D_00DB1A9C[D_00DC2A9C + D_00DC2AAC] = -1;
                    D_00912660 = 9;
                } else {
                    func_0073B9CA(1);
                }
                D_00912660 = 9;
            } else {
                if (func_0041AAE4(64)) {
                    func_0073B9CA(4);
                    D_00912660 = 9;
                }
            }
            break;
        case 11:
            func_00706082();
        }
    }
}

/* @draft 0x0070446A ff7 func_0070446A */
void func_0070446A(int arg0)
{
    switch (arg0) {
    case 0:
        func_0070449C((int)&D_00DB1A9C[0], 200, (int)func_0070479A, (int)func_007048F4);
    }
}

/* WHAT IT DOES: Sorts the list of materia, with the order and the exchange given as functions.
 * HOW: A quicksort without recursion: the first entry of a part divides it, two arrays of 64 hold the
 *      parts still to do, and the larger part is put there first. The exchange inside a part moves both
 *      ends on after it has taken their values.
 * Entry: the list, its length, function that compares two entries by index, function that exchanges two.
 *      Exit: 1 when sorted, 0 when 64 parts or more are waiting. */
/* @implements 0x0070449C ff7 func_0070449C */
s16 func_0070449C(int arg0, u32 arg1, int arg2, int arg3)
{
    int local_210k[64];
    u32 local_110k;
    u32 local_10Cl;
    u32 local_108d;
    u32 local_104c;
    int local_100a[64];

    if (arg1 < 2) {
        return 1;
    }
    local_104c = 1;
    local_210k[0] = 0;
    local_100a[0] = arg1 - 1;
    while (local_104c--) {
        local_108d = local_210k[local_104c];
        local_10Cl = local_108d + 1;
        local_110k = local_100a[local_104c];
        arg1 = local_110k;
        while (local_10Cl < local_110k) {
            while (local_10Cl < local_110k && ((s16 (*)(s16, s16, int))arg2)(local_10Cl, local_108d, (int)&arg0) < 1) {
                local_10Cl++;
            }
            while (local_10Cl <= local_110k && ((s16 (*)(s16, s16, int))arg2)(local_108d, local_110k, (int)&arg0) < 1) {
                local_110k--;
            }
            if (local_10Cl < local_110k) {
                ((int (*)(s16, s16, int))arg3)(local_10Cl++, local_110k--, (int)&arg0);
            }
        }
        if (((s16 (*)(s16, s16, int))arg2)(local_108d, local_110k, (int)&arg0) > 0) {
            ((int (*)(s16, s16, int))arg3)(local_108d, local_110k, (int)&arg0);
        }
        if (local_110k > local_108d) {
            local_110k--;
        }
        if (local_110k > local_108d && (arg1 > local_10Cl && local_110k - local_108d < arg1 - local_10Cl)) {
            func_00704778((int *)(int)&local_110k, (int *)(int)&arg1);
            func_00704778((int *)(int)&local_108d, (int *)(int)&local_10Cl);
        }
        if (local_110k > local_108d) {
            local_210k[local_104c] = local_108d;
            local_100a[local_104c] = local_110k;
            local_104c++;
        }
        if (arg1 > local_10Cl) {
            local_210k[local_104c] = local_10Cl;
            local_100a[local_104c] = arg1;
            local_104c++;
        }
        if (local_104c >= 64) {
            return 0;
        }
    }
    return 1;
}

/* @draft 0x00704778 ff7 func_00704778 */
void func_00704778(int *arg0, int *arg1)
{
    int local_4i;

    local_4i = *arg0;
    *arg0 = *arg1;
    *arg1 = local_4i;
}

/* @draft 0x0070479A ff7 func_0070479A */
void func_0070479A(u16 arg0, u16 arg1, int *arg2)
{
    u8 local_10i;
    u8 local_Cd;
    int local_8e;
    int local_4i;

    if (*(int *)((char *)*arg2 + arg0 * 4) == -1) {
        local_Cd = 128;
        local_4i = 0;
    } else {
        local_Cd = func_006C1EB3(*(int *)((char *)*arg2 + arg0 * 4));
        local_4i = ((u32)*(int *)((char *)*arg2 + arg0 * 4) >> 8) + ((*(int *)((char *)*arg2 + arg0 * 4) & 0xff) << 24);
    }
    if (*(int *)((char *)*arg2 + arg1 * 4) == -1) {
        local_10i = 128;
        local_8e = 0;
    } else {
        local_10i = func_006C1EB3(*(int *)((char *)*arg2 + arg1 * 4));
        local_8e = ((u32)*(int *)((char *)*arg2 + arg1 * 4) >> 8) + ((*(int *)((char *)*arg2 + arg1 * 4) & 0xff) << 24);
    }
    func_0070489A(local_Cd, local_10i, local_4i, local_8e);
}

/* @draft 0x0070489A ff7 func_0070489A */
int func_0070489A(u8 arg0, u8 arg1, u32 arg2, u32 arg3)
{
    if (arg0 == arg1) {
        if (arg2 == arg3) {
            return 0;
        }
        if (arg2 > arg3) {
            return -1;
        }
        return 1;
    }
    if (arg0 > arg1) {
        return 1;
    }
    return -1;
}

/* @draft 0x007048F4 ff7 func_007048F4 */
void func_007048F4(u16 arg0, u16 arg1, int *arg2)
{
    func_00704924((int *)(*arg2 + arg0 * 4), (int *)(*arg2 + arg1 * 4));
}

/* @draft 0x00704924 ff7 func_00704924 */
void func_00704924(int *arg0, int *arg1)
{
    int local_4i;

    local_4i = *arg0;
    *arg0 = *arg1;
    *arg1 = local_4i;
}

/* @draft 0x00704946 ff7 func_00704946 */
void func_00704946(void)
{
    S_00704946_mC *local_Cb;
    int local_8;
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        local_Cb = (S_00704946_mC *)(local_4i * 0x440 + (int)D_00DABB88);
        for (local_8 = 0; local_8 < 56; local_8++) {
            if (local_Cb[local_8].f00 != 255 && (local_Cb[local_8].f02 && (!(local_Cb[local_8].f05 & 4) || !(local_Cb[local_8].f05 & 8)))) {
                local_Cb[local_8].f02 = 0;
            }
        }
    }
}

/* @draft 0x007049F1 ff7 func_007049F1 */
void func_007049F1(int arg0, int arg1, u8 *arg2, int *arg3)
{
    int local_10i;
    s16 local_Cd[2];
    s16 local_8e[2];
    int local_4i;

    for (local_10i = 0; local_10i < 8; local_10i++) {
        if (arg2[local_10i]) {
            if ((arg3[local_10i] & 0xff) != 255) {
                local_4i = func_006C1EB3(arg3[local_10i] & 0xff);
                func_006EDDBB(arg0 + local_10i * 28, arg1, 128, 32, 16, 16, local_4i, 1, 0, 0x3e4ccccd);
            }
            if (arg2[local_10i] > 4) {
                func_006EDDBB(arg0 + local_10i * 28, arg1, 128, 48, 16, 16, 1, 0, 0, 0x3e4dd2f2);
            } else {
                func_006EDDBB(arg0 + local_10i * 28, arg1, 112, 32, 16, 16, 1, 0, 0, 0x3e4dd2f2);
            }
        }
    }
    for (local_10i = 0; local_10i < 8; local_10i++) {
        if (arg2[local_10i] && (arg2[local_10i] == 3 || arg2[local_10i] == 7)) {
            func_006EDDBB(arg0 + local_10i * 28 + (-12), arg1, 112, 48, 16, 16, 1, 0, 0, 0x3e4ce704);
        }
    }
    local_Cd[0] = arg0 - 3;
    local_Cd[1] = arg1;
    local_8e[0] = 226;
    local_8e[1] = 24;
    func_006ECBCC((S_006ECBCC_8 *)(int)local_Cd, 0.201f);
}

/* @draft 0x00704B9C ff7 func_00704B9C */
void func_00704B9C(int arg0, int arg1, u8 *arg2, int *arg3)
{
    int local_10i;
    s16 local_Cd[2];
    s16 local_8e[2];
    int local_4i;

    for (local_10i = 0; local_10i < 8; local_10i++) {
        if (arg2[local_10i]) {
            if ((arg3[local_10i] & 0xff) != 255) {
                local_4i = func_006C1EB3(arg3[local_10i] & 0xff);
                func_006F2F00(arg0 + local_10i * 14, arg1, 128, 32, 16, 16, local_4i, 1, 0, 0x3e4ccccd);
            }
            if (arg2[local_10i] > 4) {
                func_006F2F00(arg0 + local_10i * 14, arg1, 128, 48, 16, 16, 1, 0, 0, 0x3e4dd2f2);
            } else {
                func_006F2F00(arg0 + local_10i * 14, arg1, 112, 32, 16, 16, 1, 0, 0, 0x3e4dd2f2);
            }
        }
    }
    for (local_10i = 0; local_10i < 8; local_10i++) {
        if (arg2[local_10i] && (arg2[local_10i] == 3 || arg2[local_10i] == 7)) {
            func_006F2F00(arg0 + local_10i * 14 + (-7), arg1, 112, 48, 16, 16, 1, 0, 0, 0x3e4ce704);
        }
    }
    local_Cd[0] = arg0 - 2;
    local_Cd[1] = arg1;
    local_8e[0] = 113;
    local_8e[1] = 12;
    func_006F1C5F((S_006F1C5F_8 *)(int)local_Cd, 0.201f);
}

/* @draft 0x00704D47 ff7 func_00704D47 */
void func_00704D47(void)
{
    func_006BC462(103, 30, D_00DC2C20, 0x3e4ccccd);
    func_006DCE1B(17, 19, D_00DC2C20, 0x3de147ae);
}

/* @draft 0x00704D7B ff7 func_00704D7B */
void func_00704D7B(void)
{
    func_006BC888(52, 15, D_00DC2C20, 0x3e4ccccd);
    func_006E308E(9, 10, D_00DC2C20, 0x3de147ae);
}

/* @draft 0x00704DAF ff7 func_00704DAF */
void func_00704DAF(void)
{
    int local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < 9; local_4i++) {
        D_00DC2C30[local_4i] = 255;
    }
    local_4i = 0;
    for (local_8a = local_4i; local_4i < 9; local_4i++) {
        if (D_00DB23C6 & 1 << local_4i) {
            D_00DC2C30[local_8a] = local_4i;
            local_8a++;
        }
    }
    D_00DC2C3C = local_8a;
    func_006EAEF0((S_006EAEF0_8 *)D_00DC2B08, 0, 0, 1, 10, 0, 0, 1, 200, 0, 0, 0, 0, 0, 1);
    func_006EAEF0((S_006EAEF0_8 *)&D_00DC2B40, 0, 0, 8, 2, 0, 0, 8, 2, 0, 0, 0, 0, 0, 0);
    func_006EAEF0((S_006EAEF0_8 *)&D_00DC2B78, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 0, 0, 0);
}

/* @draft 0x00704EB4 ff7 func_00704EB4 */
void func_00704EB4(int arg0)
{
    int local_2C;
    int local_28i;
    int local_24f;
    int local_20d;
    int local_1Ch;
    int local_18c;
    int local_14a;
    int local_10n[2];
    int *local_8h;
    int local_4i;

    local_14a = D_00DC2C3C > 4 ? 3 : D_00DC2C3C - 1;
    local_18c = D_00DC2C3C - 4;
    local_8h = (int *)(*(u8 *)((char *)D_00DC2C30 + D_00DC2C54 + D_00DC2C50) * 132 + (int)&D_00DB1374[0].f00);
    if (D_00DC2C60) {
        switch (D_00DBBDFC) {
        case 0:
            if (arg0 & 2 && D_00DC2C28 - D_00DC2C54 >= 0) {
                func_006E1578(D_00DC288C * 27 + 69, D_00DC2888 * 26 + 135 + (D_00DC2C28 - D_00DC2C54) * 92 + D_00DC2C58 * 11, 0);
            }
            break;
        case 2:
            if (arg0 & 2 && D_00DC2C28 - D_00DC2C54 >= 0) {
                func_006E1578(12, D_00DC2888 * 26 + 120 + (D_00DC2C28 - D_00DC2C54) * 94 + D_00DC2C58 * 11, 0);
            }
        }
    }
    D_00BF7FC4 = 1;
    switch (D_00DC2C4C) {
    case 0:
        func_006E1578(D_00DC2B40 * 28 + 72, D_00DC2B44 * 26 + D_00DC2C50 * 94 + 139, 0x3c23d70a);
        func_006EB650(128);
        switch (D_00DC2B44) {
        case 0:
            if (local_8h[D_00DC2B40 + 16] != -1) {
                func_006EBCC3(16, 64, (char *)func_006FE835(1, local_8h[D_00DC2B40 + 16] & 0xff), 7, 0x3c23d70a);
                local_4i = func_00705651(27, 13, local_8h[D_00DC2B40 + 16]);
            }
            break;
        case 1:
            if (local_8h[D_00DC2B40 + 24] != -1) {
                func_006EBCC3(16, 64, (char *)func_006FE835(1, local_8h[D_00DC2B40 + 24] & 0xff), 7, 0x3c23d70a);
                local_4i = func_00705651(27, 13, local_8h[D_00DC2B40 + 24]);
            }
        }
        break;
    case 1:
        func_006E1578(D_00DC2800->f48 - 18, D_00DC2800->f4A + D_00DC2B0C * 36 + 17, 0x3c23d70a);
        if (D_00DB1A9C[D_00DC2B0C + D_00DC2B1C] != -1) {
            func_006EBCC3(16, 64, (char *)func_006FE835(1, D_00DB1A9C[D_00DC2B0C + D_00DC2B1C] & 0xff), 7, 0x3c23d70a);
            local_4i = func_00705651(27, 13, D_00DB1A9C[D_00DC2B0C + D_00DC2B1C]);
        }
        break;
    case 2:
        func_006E1578(15, D_00DC2B7C * 26 + D_00DC2C50 * 94 + 114, 0x3c23d70a);
    }
    func_007054A9();
    func_006DDEE0((P_00DC5CF8 *)((int)D_00DC2800 + 56), 0.1f);
    func_006DDEE0((P_00DC5CF8 *)((int)D_00DC2800 + 64), 0.1f);
    func_006DDEE0((P_00DC5CF8 *)((int)D_00DC2800 + 72), 0.2f);
    local_28i = (D_00DC2C5C != 0) + 4;
    func_006F02EA(0, 103, 640, 377);
    for (local_1Ch = 0; local_1Ch < local_28i; local_1Ch++) {
        local_2C = D_00DC2C54 + local_1Ch;
        local_20d = 0;
        local_24f = local_1Ch * 94 + D_00DC2C58 * 11 + 103;
        if (D_00DC2C30[local_2C] != 255) {
            func_007049F1(local_20d + 112, local_24f + 32, (u8 *)(D_00DBBDF8[D_00DC2C30[local_2C]].f1C * 44 + (int)&D_00DAFD18[0].f1C), (int *)((int)D_00DBBDF8 + D_00DC2C30[local_2C] * 132 + 64));
            func_007049F1(local_20d + 112, local_24f + 58, (u8 *)(D_00DBBDF8[D_00DC2C30[local_2C]].f1D * 36 + (int)&D_00DAE2CA[0].f07), (int *)((int)D_00DBBDF8 + D_00DC2C30[local_2C] * 132 + 96));
            func_006EBCC3(local_20d + 55, local_24f + 9, (char *)(D_00DC2C30[local_2C] * 132 + (int)&D_00DB1374[0].f10), 7, 0x3e4ccccd);
            func_006EBCC3(local_20d + 55, local_24f + 34, D_00912268, 5, 0x3e4ccccd);
            func_006EBCC3(local_20d + 55, local_24f + 60, D_0091227C, 5, 0x3e4ccccd);
        }
        func_006DDD61((S_006DDD61_8 *)(int)local_10n, local_20d, local_24f, 359, 95);
        func_006DDEE0((P_00DC5CF8 *)(int)local_10n, 0.3f);
    }
    func_006F0502();
    if (local_18c > 0) {
        D_00DBBDE8 = 4;
        D_00DBBDEA = D_00DC2C3C;
        D_00DBBDEC = D_00DC2C54;
        D_00DBBDEE = D_00DC2800->f50 + 9;
        D_00DBBDF0 = 109;
        D_00DBBDF2 = 17;
        D_00DBBDF4 = 365;
        func_006ED430((S_006ED430_8 *)&D_00DBBDE8, 0x3ecccccd);
    }
    func_006DDEE0((P_00DC5CF8 *)((int)D_00DC2800 + 80), 0.4f);
}

/* WHAT IT DOES: Draws the list of materia in the exchange screen, on the 640 by 480 screen.
 * HOW: Draws the names of ten rows, eleven while the list is moving, then the bar beside it, then the
 *      picture of each materia. An entry of -1 is empty.
 * Entry: nothing. Exit: nothing; the record of the bar at D_00DBBDE8 is filled. */
/* @implements 0x007054A9 ff7 func_007054A9 */
void func_007054A9(void)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    func_006F02EA(0, 0, 640, 480);
    local_Cf = 427;
    local_10d = 116;
    local_14i = (D_00DC2B38 != 0) + 10;
    for (local_8f = 0; local_8f < local_14i; local_8f++) {
        if (D_00DB1A9C[local_8f + D_00DC2B1C] != -1) {
            func_006EBCC3(local_Cf, local_10d + local_8f * 36 + D_00DC2B2C * 9, (char *)func_006BCCC6(D_00DB1A9C[local_8f + D_00DC2B1C] & 0xff), 7, 0x3e4ccccd);
        }
    }
    D_00DBBDE8 = 10;
    D_00DBBDEA = 200;
    D_00DBBDEC = D_00DC2B1C;
    D_00DBBDEE = 618;
    D_00DBBDF0 = 109;
    D_00DBBDF2 = 17;
    D_00DBBDF4 = 365;
    func_006ED430((S_006ED430_8 *)&D_00DBBDE8, 0x3e4ccccd);
    for (local_8f = 0; local_8f < local_14i; local_8f++) {
        local_4i = func_006C1EB3(D_00DB1A9C[local_8f + D_00DC2B1C] & 0xff);
        if (D_00DB1A9C[local_8f + D_00DC2B1C] != -1) {
            func_006EDDBB(local_Cf - 27, local_10d - 2 + local_8f * 36 + D_00DC2B2C * 9, 128, 32, 16, 16, local_4i, 0, 0, 0x3e4ccccd);
        }
    }
    func_006F0502();
}

/* @draft 0x00705651 ff7 func_00705651 */
int func_00705651(int arg0, int arg1, int arg2)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_8 = arg2 & 0xff;
    func_006EBCC3(arg0 + 27, arg1, (char *)func_006BCCC6(arg2 & 0xff), 7, 0x3c23d70a);
    local_4i = func_006C1EB3(arg2 & 0xff);
    func_006EDDBB(arg0, arg1 - 2, 128, 32, 16, 16, local_4i, 0, 0, 0x3c23d70a);
    func_005CCFE8(arg2);
    if (local_8 != 48 && (local_8 != 73 && (local_8 != 90 && local_8 != 44))) {
        for (local_Cb = 0; local_Cb < D_00DC2894->f01; local_Cb++) {
            if (local_Cb < D_00DC2894->f00) {
                func_006EDDBB(local_Cb * 25 + 283, 13, 144, 32, 16, 16, local_4i, 0, 0, 0x3c23d70a);
            } else {
                func_006EDDBB(local_Cb * 25 + 283, 13, 144, 48, 16, 16, local_4i, 0, 0, 0x3c23d70a);
            }
        }
    }
    return local_4i;
}

/* @draft 0x0070579E ff7 func_0070579E */
void func_0070579E(int arg0)
{
    int local_2C;
    int local_28i;
    int local_24f;
    int local_20d;
    int local_1Ch;
    int local_18c;
    int local_14a;
    int local_10n[2];
    int *local_8h;
    int local_4i;

    local_14a = D_00DC2C3C > 4 ? 3 : D_00DC2C3C - 1;
    local_18c = D_00DC2C3C - 4;
    local_8h = (int *)(*(u8 *)((char *)D_00DC2C30 + D_00DC2C54 + D_00DC2C50) * 132 + (int)&D_00DB1374[0].f00);
    if (D_00DC2C60) {
        switch (D_00DBBDFC) {
        case 0:
            if (arg0 & 2 && D_00DC2C28 - D_00DC2C54 >= 0) {
                func_006E6F3D(D_00DC288C * 14 + 34, D_00DC2888 * 13 + 67 + (D_00DC2C28 - D_00DC2C54) * 46 + D_00DC2C58 * 5, 0);
            }
            break;
        case 2:
            if (arg0 & 2 && D_00DC2C28 - D_00DC2C54 >= 0) {
                func_006E6F3D(6, D_00DC2888 * 13 + 60 + (D_00DC2C28 - D_00DC2C54) * 47 + D_00DC2C58 * 5, 0);
            }
        }
    }
    D_00BF7FC4 = 1;
    switch (D_00DC2C4C) {
    case 0:
        func_006E6F3D(D_00DC2B40 * 14 + 36, D_00DC2B44 * 13 + D_00DC2C50 * 47 + 70, 0x3c23d70a);
        func_006EB650(128);
        switch (D_00DC2B44) {
        case 0:
            if (local_8h[D_00DC2B40 + 16] != -1) {
                func_006F0CEA(8, 32, (char *)func_006FE835(1, local_8h[D_00DC2B40 + 16] & 0xff), 7, 0x3c23d70a);
                local_4i = func_00705F35(14, 7, local_8h[D_00DC2B40 + 16]);
            }
            break;
        case 1:
            if (local_8h[D_00DC2B40 + 24] != -1) {
                func_006F0CEA(8, 32, (char *)func_006FE835(1, local_8h[D_00DC2B40 + 24] & 0xff), 7, 0x3c23d70a);
                local_4i = func_00705F35(14, 7, local_8h[D_00DC2B40 + 24]);
            }
        }
        break;
    case 1:
        func_006E6F3D(D_00DC2800->f48 - 9, D_00DC2800->f4A + D_00DC2B0C * 18 + 9, 0x3c23d70a);
        if (D_00DB1A9C[D_00DC2B0C + D_00DC2B1C] != -1) {
            func_006F0CEA(8, 32, (char *)func_006FE835(1, D_00DB1A9C[D_00DC2B0C + D_00DC2B1C] & 0xff), 7, 0x3c23d70a);
            local_4i = func_00705F35(14, 7, D_00DB1A9C[D_00DC2B0C + D_00DC2B1C]);
        }
        break;
    case 2:
        func_006E6F3D(8, D_00DC2B7C * 13 + D_00DC2C50 * 47 + 57, 0x3c23d70a);
    }
    func_00705D8D();
    func_006E3FDD((P_00DC5CF8 *)((int)D_00DC2800 + 56), 0.1f);
    func_006E3FDD((P_00DC5CF8 *)((int)D_00DC2800 + 64), 0.1f);
    func_006E3FDD((P_00DC5CF8 *)((int)D_00DC2800 + 72), 0.2f);
    local_28i = (D_00DC2C5C != 0) + 4;
    func_006F3B5E(0, 51, 320, 189);
    for (local_1Ch = 0; local_1Ch < local_28i; local_1Ch++) {
        local_2C = D_00DC2C54 + local_1Ch;
        local_20d = 0;
        local_24f = local_1Ch * 47 + D_00DC2C58 * 5 + 52;
        if (D_00DC2C30[local_2C] != 255) {
            func_00704B9C(local_20d + 56, local_24f + 16, (u8 *)(D_00DBBDF8[D_00DC2C30[local_2C]].f1C * 44 + (int)&D_00DAFD18[0].f1C), (int *)((int)D_00DBBDF8 + D_00DC2C30[local_2C] * 132 + 64));
            func_00704B9C(local_20d + 56, local_24f + 29, (u8 *)(D_00DBBDF8[D_00DC2C30[local_2C]].f1D * 36 + (int)&D_00DAE2CA[0].f07), (int *)((int)D_00DBBDF8 + D_00DC2C30[local_2C] * 132 + 96));
            func_006F0CEA(local_20d + 28, local_24f + 5, (char *)(D_00DC2C30[local_2C] * 132 + (int)&D_00DB1374[0].f10), 7, 0x3e4ccccd);
            func_006F0CEA(local_20d + 28, local_24f + 17, D_00912268, 5, 0x3e4ccccd);
            func_006F0CEA(local_20d + 28, local_24f + 30, D_0091227C, 5, 0x3e4ccccd);
        }
        func_006DDD61((S_006DDD61_8 *)(int)local_10n, local_20d, local_24f, 180, 47);
        func_006E3FDD((P_00DC5CF8 *)(int)local_10n, 0.3f);
    }
    func_006F3CA6();
    if (local_18c > 0) {
        D_00DBBDE8 = 4;
        D_00DBBDEA = D_00DC2C3C;
        D_00DBBDEC = D_00DC2C54;
        D_00DBBDEE = D_00DC2800->f50 + 5;
        D_00DBBDF0 = 55;
        D_00DBBDF2 = 9;
        D_00DBBDF4 = 183;
        func_006F2547((S_006F2547_8 *)&D_00DBBDE8, 0x3ecccccd);
    }
    func_006E3FDD((P_00DC5CF8 *)((int)D_00DC2800 + 80), 0.4f);
}

/* WHAT IT DOES: Draws the list of materia in the exchange screen, on the 320 by 240 screen.
 * HOW: Draws the names of ten rows, eleven while the list is moving, then the bar beside it, then the
 *      picture of each materia. An entry of -1 is empty.
 * Entry: nothing. Exit: nothing; the record of the bar at D_00DBBDE8 is filled. */
/* @implements 0x00705D8D ff7 func_00705D8D */
void func_00705D8D(void)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    func_006F3B5E(0, 0, 320, 240);
    local_Cf = 214;
    local_10d = 58;
    local_14i = (D_00DC2B38 != 0) + 10;
    for (local_8f = 0; local_8f < local_14i; local_8f++) {
        if (D_00DB1A9C[local_8f + D_00DC2B1C] != -1) {
            func_006F0CEA(local_Cf, local_10d + local_8f * 18 + D_00DC2B2C * 5, (char *)func_006BCCC6(D_00DB1A9C[local_8f + D_00DC2B1C] & 0xff), 7, 0x3e4ccccd);
        }
    }
    D_00DBBDE8 = 10;
    D_00DBBDEA = 200;
    D_00DBBDEC = D_00DC2B1C;
    D_00DBBDEE = 309;
    D_00DBBDF0 = 55;
    D_00DBBDF2 = 9;
    D_00DBBDF4 = 183;
    func_006F2547((S_006F2547_8 *)&D_00DBBDE8, 0x3e4ccccd);
    for (local_8f = 0; local_8f < local_14i; local_8f++) {
        local_4i = func_006C1EB3(D_00DB1A9C[local_8f + D_00DC2B1C] & 0xff);
        if (D_00DB1A9C[local_8f + D_00DC2B1C] != -1) {
            func_006F2F00(local_Cf - 14, local_10d - 2 + local_8f * 18 + D_00DC2B2C * 5, 128, 32, 16, 16, local_4i, 0, 0, 0x3e4ccccd);
        }
    }
    func_006F3CA6();
}

/* @draft 0x00705F35 ff7 func_00705F35 */
int func_00705F35(int arg0, int arg1, int arg2)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_8 = arg2 & 0xff;
    func_006F0CEA(arg0 + 14, arg1, (char *)func_006BCCC6(arg2 & 0xff), 7, 0x3c23d70a);
    local_4i = func_006C1EB3(arg2 & 0xff);
    func_006F2F00(arg0, arg1 - 1, 128, 32, 16, 16, local_4i, 0, 0, 0x3c23d70a);
    func_005CCFE8(arg2);
    if (local_8 != 48 && (local_8 != 73 && (local_8 != 90 && local_8 != 44))) {
        for (local_Cb = 0; local_Cb < D_00DC2894->f01; local_Cb++) {
            if (local_Cb < D_00DC2894->f00) {
                func_006F2F00(local_Cb * 13 + 142, 7, 144, 32, 16, 16, local_4i, 0, 0, 0x3c23d70a);
            } else {
                func_006F2F00(local_Cb * 13 + 142, 7, 144, 48, 16, 16, local_4i, 0, 0, 0x3c23d70a);
            }
        }
    }
    return local_4i;
}

/* @draft 0x00706082 ff7 func_00706082 */
void func_00706082(void)
{
    int local_2C;
    int local_28h;
    u8 *local_24f;
    u8 *local_20g;
    u8 *local_1Ch;
    int local_18b;
    int local_14p;
    int *local_10a;
    int local_Cj;
    int local_8h;
    int *local_4i;

    local_8h = D_00DC2C3C > 4 ? 3 : D_00DC2C3C - 1;
    local_14p = D_00DC2C3C - 4;
    if (!D_00DC2C5C) {
        if (func_0041AAE4(64)) {
            if (!D_00DC2C60) {
                func_0073B9CA(4);
                func_006C39C8(1);
                D_00DC2C44 = 0;
                D_00912660 = 8;
                for (local_18b = 0; local_18b < 3; local_18b++) {
                    func_006BB61B(local_18b);
                    func_005CB23C(local_18b);
                }
                func_005CB097();
            } else {
                D_00DC2C60 = 0;
                if (D_00DC2C4C == 1) {
                    D_00DC2C4C = 0;
                }
            }
        } else {
            if (func_0041AAE4(16) && !D_00DC2C4C) {
                switch (D_00DC2B44) {
                case 0:
                    local_24f = (u8 *)(D_00DB1374[*(u8 *)((char *)D_00DC2C30 + D_00DC2C54 + D_00DC2C50)].f1C * 44 + (int)&D_00DAFD18[0].f1C);
                    local_4i = (int *)((int)&D_00DB1374[0].f40 + *(u8 *)((char *)D_00DC2C30 + D_00DC2C54 + D_00DC2C50) * 132 + D_00DC2B40 * 4);
                    if (local_24f[D_00DC2B40]) {
                        if (*local_4i != -1) {
                            if (func_006C22AA(*local_4i) == -1) {
                                func_0073B9CA(447);
                                *local_4i = -1;
                            } else {
                                func_0073B9CA(3);
                            }
                        } else {
                            func_0073B9CA(3);
                        }
                    } else {
                        func_0073B9CA(3);
                    }
                    break;
                case 1:
                    local_24f = (u8 *)(D_00DB1374[*(u8 *)((char *)D_00DC2C30 + D_00DC2C54 + D_00DC2C50)].f1D * 36 + (int)&D_00DAE2CA[0].f07);
                    local_4i = (int *)((int)&D_00DB1374[0].f60 + *(u8 *)((char *)D_00DC2C30 + D_00DC2C54 + D_00DC2C50) * 132 + D_00DC2B40 * 4);
                    if (local_24f[D_00DC28A4[0].f34]) {
                        if (*local_4i != -1) {
                            if (func_006C22AA(*local_4i) == -1) {
                                func_0073B9CA(447);
                                *local_4i = -1;
                            } else {
                                func_0073B9CA(3);
                            }
                        } else {
                            func_0073B9CA(3);
                        }
                    } else {
                        func_0073B9CA(3);
                    }
                }
            } else {
                if (func_0041AAE4(32)) {
                    if (!D_00DC2C60) {
                        D_00DBBDFC = D_00DC2C4C;
                        switch (D_00DC2C4C) {
                        case 0:
                            if (!D_00DC2B44) {
                                local_24f = (u8 *)(D_00DB1374[*(u8 *)((char *)D_00DC2C30 + D_00DC2C54 + D_00DC2C50)].f1C * 44 + (int)&D_00DAFD18[0].f1C);
                            } else {
                                local_24f = (u8 *)(D_00DB1374[*(u8 *)((char *)D_00DC2C30 + D_00DC2C54 + D_00DC2C50)].f1D * 36 + (int)&D_00DAE2CA[0].f07);
                            }
                            if (local_24f[D_00DC2B40]) {
                                D_00DC288C = D_00DC2B40;
                                D_00DC2888 = D_00DC2B44;
                                D_00DC2C28 = D_00DC2C54 + D_00DC2C50;
                                D_00DC2C60 = 1;
                                func_0073B9CA(1);
                            } else {
                                func_0073B9CA(3);
                            }
                            break;
                        case 2:
                            D_00DC288C = 0;
                            D_00DC2888 = D_00DC2B7C;
                            D_00DC2C28 = D_00DC2C54 + D_00DC2C50;
                            D_00DC2C60 = 1;
                        }
                    } else {
                        switch (D_00DBBDFC) {
                        case 0:
                            if (!D_00DC2C4C) {
                                if (!D_00DC2B44) {
                                    local_24f = (u8 *)(D_00DB1374[*(u8 *)((char *)D_00DC2C30 + D_00DC2C54 + D_00DC2C50)].f1C * 44 + (int)&D_00DAFD18[0].f1C);
                                } else {
                                    local_24f = (u8 *)(D_00DB1374[*(u8 *)((char *)D_00DC2C30 + D_00DC2C54 + D_00DC2C50)].f1D * 36 + (int)&D_00DAE2CA[0].f07);
                                }
                                if (!local_24f[D_00DC2B40]) {
                                    func_0073B9CA(3);
                                    break;
                                }
                            }
                            if (!D_00DC2888) {
                                local_4i = (int *)((int)&D_00DB1374[0].f40 + D_00DC2C30[D_00DC2C28] * 132 + D_00DC288C * 4);
                            } else {
                                local_4i = (int *)((int)&D_00DB1374[0].f60 + D_00DC2C30[D_00DC2C28] * 132 + D_00DC288C * 4);
                            }
                            switch (D_00DC2C4C) {
                            case 0:
                                if (!D_00DC2B44) {
                                    local_10a = (int *)((int)&D_00DB1374[0].f40 + *(u8 *)((char *)D_00DC2C30 + D_00DC2C54 + D_00DC2C50) * 132 + D_00DC2B40 * 4);
                                } else {
                                    local_10a = (int *)((int)&D_00DB1374[0].f60 + *(u8 *)((char *)D_00DC2C30 + D_00DC2C54 + D_00DC2C50) * 132 + D_00DC2B40 * 4);
                                }
                                break;
                            case 1:
                                local_10a = (int *)((int)&D_00DB1A9C[0] + (D_00DC2B0C + D_00DC2B1C) * 4);
                            }
                            local_Cj = *local_4i;
                            *local_4i = *local_10a;
                            *local_10a = local_Cj;
                            D_00DC2C60 = 0;
                            if (D_00DC2C4C == 1) {
                                D_00DC2C4C = 0;
                            }
                            break;
                        case 2:
                            switch (D_00DC2888) {
                            case 0:
                                if (D_00DC2B7C) {
                                    func_0073B9CA(3);
                                    break;
                                }
                                local_1Ch = (u8 *)(D_00DB1374[D_00DC2C30[D_00DC2C28]].f1C * 44 + (int)&D_00DAFD18[0].f1C);
                                local_4i = (int *)(D_00DC2C30[D_00DC2C28] * 132 + (int)&D_00DB1374[0].f40);
                                local_20g = (u8 *)(D_00DB1374[*(u8 *)((char *)D_00DC2C30 + D_00DC2C54 + D_00DC2C50)].f1C * 44 + (int)&D_00DAFD18[0].f1C);
                                local_10a = (int *)(*(u8 *)((char *)D_00DC2C30 + D_00DC2C54 + D_00DC2C50) * 132 + (int)&D_00DB1374[0].f40);
                                func_00706D90(local_1Ch, local_20g, local_4i, local_10a);
                                local_1Ch = (u8 *)(D_00DB1374[D_00DC2C30[D_00DC2C28]].f1D * 36 + (int)&D_00DAE2CA[0].f07);
                                local_4i = (int *)(D_00DC2C30[D_00DC2C28] * 132 + (int)&D_00DB1374[0].f60);
                                local_20g = (u8 *)(D_00DB1374[*(u8 *)((char *)D_00DC2C30 + D_00DC2C54 + D_00DC2C50)].f1D * 36 + (int)&D_00DAE2CA[0].f07);
                                local_10a = (int *)(*(u8 *)((char *)D_00DC2C30 + D_00DC2C54 + D_00DC2C50) * 132 + (int)&D_00DB1374[0].f60);
                                func_00706D90(local_1Ch, local_20g, local_4i, local_10a);
                                D_00DC2C60 = 0;
                                break;
                            case 1:
                            case 2:
                                if (!D_00DC2B7C) {
                                    func_0073B9CA(3);
                                } else {
                                    if (D_00DC2888 == 1) {
                                        local_1Ch = (u8 *)(D_00DB1374[D_00DC2C30[D_00DC2C28]].f1C * 44 + (int)&D_00DAFD18[0].f1C);
                                        local_4i = (int *)(D_00DC2C30[D_00DC2C28] * 132 + (int)&D_00DB1374[0].f40);
                                    } else {
                                        local_1Ch = (u8 *)(D_00DB1374[D_00DC2C30[D_00DC2C28]].f1D * 36 + (int)&D_00DAE2CA[0].f07);
                                        local_4i = (int *)(D_00DC2C30[D_00DC2C28] * 132 + (int)&D_00DB1374[0].f60);
                                    }
                                    if (D_00DC2B7C == 1) {
                                        local_20g = (u8 *)(D_00DB1374[*(u8 *)((char *)D_00DC2C30 + D_00DC2C54 + D_00DC2C50)].f1C * 44 + (int)&D_00DAFD18[0].f1C);
                                        local_10a = (int *)(*(u8 *)((char *)D_00DC2C30 + D_00DC2C54 + D_00DC2C50) * 132 + (int)&D_00DB1374[0].f40);
                                    } else {
                                        local_20g = (u8 *)(D_00DB1374[*(u8 *)((char *)D_00DC2C30 + D_00DC2C54 + D_00DC2C50)].f1D * 36 + (int)&D_00DAE2CA[0].f07);
                                        local_10a = (int *)(*(u8 *)((char *)D_00DC2C30 + D_00DC2C54 + D_00DC2C50) * 132 + (int)&D_00DB1374[0].f60);
                                    }
                                    func_00706D90(local_1Ch, local_20g, local_4i, local_10a);
                                    D_00DC2C60 = 0;
                                }
                            }
                        }
                    }
                } else {
                    switch (D_00DC2C4C) {
                    case 0:
                        local_28h = D_00DC2B40;
                        local_2C = D_00DC2B44;
                        func_006EAF72((S_006EAF72_8 *)&D_00DC2B40);
                        if (func_006EB572(0x2000, 4) && local_28h == D_00DC2B40) {
                            if (D_00DC2C60) {
                                func_0073B9CA(1);
                                D_00DC2C4C = 1;
                            }
                        } else {
                            if (func_006EB572(0x4000, 2) && local_2C == D_00DC2B44) {
                                if (D_00DC2C50 < local_8h) {
                                    func_0073B9CA(1);
                                    D_00DC2C50++;
                                    D_00DC2B44 = 0;
                                } else if (D_00DC2C50 == 3 && D_00DC2C54 < local_14p) {
                                    func_0073B9CA(1);
                                    D_00DC2C5C = 1;
                                    D_00DC2C58 = -1;
                                    D_00DC2B44 = 0;
                                }
                            } else {
                                if (func_006EB572(0x1000, 1) && local_2C == D_00DC2B44) {
                                    if (D_00DC2C50) {
                                        func_0073B9CA(1);
                                        D_00DC2C50--;
                                        D_00DC2B44 = 1;
                                    } else if (D_00DC2C54 > 0) {
                                        func_0073B9CA(1);
                                        D_00DC2C5C = 2;
                                        D_00DC2C58 = -7;
                                        D_00DC2C54--;
                                        D_00DC2B44 = 1;
                                    }
                                } else {
                                    if (func_006EB572(0x8000, 8) && (local_28h == D_00DC2B40 && !D_00DC2C60)) {
                                        func_0073B9CA(1);
                                        D_00DC2B7C = D_00DC2B44 + 1;
                                        D_00DC2C4C = 2;
                                    }
                                }
                            }
                        }
                        break;
                    case 1:
                        func_006EAF72((S_006EAF72_8 *)D_00DC2B08);
                        if (func_006EB51C(0x8000, 8) && !D_00DC2B38) {
                            func_0073B9CA(1);
                            D_00DC2C4C = 0;
                        }
                        break;
                    case 2:
                        local_28h = D_00DC2B78;
                        local_2C = D_00DC2B7C;
                        func_006EAF72((S_006EAF72_8 *)&D_00DC2B78);
                        if (func_006EB51C(0x2000, 4) && (D_00DC2B7C && !D_00DC2C60)) {
                            func_0073B9CA(1);
                            D_00DC2C4C = 0;
                            D_00DC2B44 = D_00DC2B7C - 1;
                        } else {
                            if (func_006EB572(0x4000, 2) && local_2C == D_00DC2B7C) {
                                if (D_00DC2C50 < local_8h) {
                                    func_0073B9CA(1);
                                    D_00DC2C50++;
                                    D_00DC2B7C = 0;
                                } else if (D_00DC2C50 == 3 && D_00DC2C54 < local_14p) {
                                    func_0073B9CA(1);
                                    D_00DC2C5C = 1;
                                    D_00DC2C58 = -1;
                                    D_00DC2B7C = 0;
                                }
                            } else {
                                if (func_006EB572(0x1000, 1) && local_2C == D_00DC2B7C) {
                                    if (D_00DC2C50) {
                                        func_0073B9CA(1);
                                        D_00DC2C50--;
                                        D_00DC2B7C = 2;
                                    } else if (D_00DC2C54 > 0) {
                                        func_0073B9CA(1);
                                        D_00DC2C5C = 2;
                                        D_00DC2C58 = -7;
                                        D_00DC2C54--;
                                        D_00DC2B7C = 2;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        switch (D_00DC2C5C) {
        case 2:
            D_00DC2C58++;
            if (!D_00DC2C58) {
                D_00DC2C58 = 0;
                D_00DC2C5C = D_00DC2C58;
            }
            break;
        case 1:
            D_00DC2C58--;
            if (D_00DC2C58 == -8) {
                D_00DC2C54++;
                D_00DC2C58 = 0;
                D_00DC2C5C = D_00DC2C58;
            }
        }
    }
}

/* @draft 0x00706D90 ff7 func_00706D90 */
void func_00706D90(u8 *arg0, u8 *arg1, int *arg2, int *arg3)
{
    int local_8a;
    int local_4i;

    for (local_8a = 0; local_8a < 8; local_8a++) {
        if (arg0[local_8a] && arg1[local_8a]) {
            local_4i = arg2[local_8a];
            arg2[local_8a] = arg3[local_8a];
            arg3[local_8a] = local_4i;
        }
    }
}

/* @draft 0x00706DFC ff7 func_00706DFC */
void func_00706DFC(void)
{
    D_00DB245C = 0;
}
