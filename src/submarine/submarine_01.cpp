#include "game.h"

/* WHAT IT DOES: Works out where every live enemy submarine has to point to
 *      reach the waypoint it is heading for.
 * HOW: Takes the unit vector from the enemy to its waypoint and its cross
 *      product with the up vector, or with another axis where the two are
 *      parallel. The wanted pitch and yaw come from these two; the wanted roll
 *      is always zero.
 * Entry: nothing. Exit: nothing; the wanted angles of the 12 enemies are set. */
/* @implements 0x00782D80 ff7 func_00782D80 */
void func_00782D80(void)
{
    int local_58i;
    int local_54j;
    P_00824EA0 *local_50g;
    int local_4Cj;
    P_00824EA0 *local_48h;
    int local_44e;
    P_00824EA0 *local_40g;
    int unused_3Cd;
    int local_38c;
    P_00A21A58 *local_34e;
    int local_30e;
    int local_2Ce;
    int local_28c;
    int unused_24l;
    int local_20p;
    P_00824EA0 *local_1Cd;
    P_00824EA0 *local_18n;
    P_00824EA0 *local_14o;
    int unused_10i;
    int local_Ck;
    S_00782D80_m8 *local_8i;
    S_00663133_8 *local_4i;

    local_4i = func_00660ACD();
    local_34e = func_00660AC0(0);
    local_8i = (S_00782D80_m8 *)D_0097B868;
    do {
        if (!(local_8i->f34 & 3)) {
        } else {
            local_34e->f00 = local_8i->f58->f00 - local_8i->f00 >> 12;
            local_34e->f04 = local_8i->f58->f04 - local_8i->f04 >> 12;
            local_34e->f08 = local_8i->f58->f08 - local_8i->f08 >> 12;
            func_0078310E(local_34e);
            local_1Cd = (P_00824EA0 *)local_34e->f00;
            local_18n = (P_00824EA0 *)local_34e->f04;
            local_14o = (P_00824EA0 *)local_34e->f08;
            local_30e = D_00E8ACD0;
            local_2Ce = D_00E8ACD4;
            local_28c = D_00E8ACD8;
            func_0066365F((P_00A97BB4 *)(int)&local_1Cd, (P_00A97BB4 *)(int)&local_30e, (P_00A21A58 *)(int)&local_48h);
            local_34e->f10 = local_48h;
            local_34e->f14 = local_44e;
            local_34e->f18 = local_40g;
            if (!func_0078310E((P_00A21A58 *)((int)local_34e + 16))) {
                local_30e = D_00978760;
                local_2Ce = D_00978764;
                local_28c = D_00978768;
                func_0066365F((P_00A97BB4 *)(int)&local_1Cd, (P_00A97BB4 *)(int)&local_30e, (P_00A21A58 *)(int)&local_48h);
                local_34e->f10 = local_48h;
                local_34e->f14 = local_44e;
                local_34e->f18 = local_40g;
                if (!func_0078310E((P_00A21A58 *)((int)local_34e + 16))) {
                    local_30e = D_00978740;
                    local_2Ce = D_00978744;
                    local_28c = D_00978748;
                    func_0066365F((P_00A97BB4 *)(int)&local_1Cd, (P_00A97BB4 *)(int)&local_30e, (P_00A21A58 *)(int)&local_48h);
                    local_34e->f10 = local_48h;
                    local_34e->f14 = local_44e;
                    local_34e->f18 = local_40g;
                    func_0078310E((P_00A21A58 *)((int)local_34e + 16));
                }
            }
            local_Ck = local_34e->f00;
            local_20p = 0;
            local_38c = local_34e->f08;
            local_48h = (P_00824EA0 *)(local_Ck * local_Ck);
            local_40g = (P_00824EA0 *)(local_38c * local_38c);
            local_4Cj = (int)local_48h;
            local_50g = local_40g;
            local_4Cj += (int)local_50g;
            local_58i = func_007990A8(local_4Cj);
            local_58i = (local_58i >> 1) * 2;
            local_54j = (31 - local_58i) / 2;
            if (local_58i == 32) {
                local_4Cj = 0;
            }
            if (local_58i < 24) {
                local_4Cj >>= 24 - local_58i;
            } else {
                local_4Cj <<= local_58i - 24;
            }
            local_4Cj = D_0097B398[local_4Cj] << local_54j >> 12;
            local_8i->f24 = -func_00783046((P_00824EA0 *)local_34e->f04, (P_00824EA0 *)local_4Cj);
            local_8i->f26 = -func_00783046(local_34e->f18, local_34e->f10);
            local_8i->f28 = 0;
        }
    } while ((u32)(*(int *)&local_8i += 112) < (u32)D_0097BDA8);
}

/* @draft 0x00783046 ff7 func_00783046 */
int func_00783046(P_00824EA0 *arg0, P_00824EA0 *arg1)
{
    int local_10i;
    P_00824EA0 *local_Cd;
    P_00824EA0 *local_8e;
    int local_4i;

    local_4i = 0;
    if ((int)arg0 < 0) {
        local_Cd = (P_00824EA0 *)-(int)arg0;
    } else {
        local_Cd = arg0;
    }
    if ((int)arg1 < 0) {
        local_8e = (P_00824EA0 *)-(int)arg1;
    } else {
        local_8e = arg1;
    }
    if (!local_8e) {
        if (!local_Cd) {
            return 0;
        }
        local_4i = 0x400;
        goto L_007830E4;
    }
    local_10i = 0;
    if ((int)local_Cd >= (int)local_8e) {
        local_10i = (int)local_8e;
        local_8e = local_Cd;
        local_Cd = (P_00824EA0 *)local_10i;
        local_10i = 1;
    }
    local_4i = func_00662033((int)local_Cd, (int)local_8e);
    if (local_10i == 1) {
        local_4i = 0x400 - local_4i;
    }
L_007830E4:
    if ((int)arg1 < 0) {
        local_4i = 0x800 - local_4i;
    }
    if ((int)arg0 < 0) {
        local_4i = -local_4i;
    }
    return local_4i;
}

/* @draft 0x0078310E ff7 func_0078310E */
int func_0078310E(P_00A21A58 *arg0)
{
    int local_2C;
    int local_28h;
    int local_24f;
    int local_20g;
    int local_1Ch;
    int local_18b;
    int local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_1Ch = arg0->f00;
    local_24f = arg0->f04;
    local_28h = arg0->f08;
    local_10a = local_1Ch * local_1Ch;
    local_Cj = local_24f * local_24f;
    local_8h = local_28h * local_28h;
    local_14p = local_10a + local_Cj + local_8h;
    local_18b = func_007990A8(local_14p);
    local_18b = (local_18b >> 1) * 2;
    local_2C = (31 - local_18b) / 2;
    if (local_18b == 32) {
        local_14p = 0;
    }
    if (local_18b < 24) {
        local_14p >>= 24 - local_18b;
    } else {
        local_14p <<= local_18b - 24;
    }
    local_20g = D_0097B518[local_14p];
    local_14p = D_0097B398[local_14p];
    local_10a = local_1Ch * local_20g;
    local_Cj = local_24f * local_20g;
    local_8h = local_28h * local_20g;
    local_14p = local_14p << local_2C >> 12;
    local_1Ch = local_10a;
    local_24f = local_Cj;
    local_28h = local_8h;
    arg0->f00 = local_1Ch >> local_2C;
    arg0->f04 = local_24f >> local_2C;
    arg0->f08 = local_28h >> local_2C;
    return local_20g;
}

/* WHAT IT DOES: Moves the 12 enemy submarines on by one frame and lets them
 *      notice the player and fire.
 * HOW: A live one turns to its wanted angles by a small fixed step, moves along
 *      its heading and nears its wanted speed; one that would leave the sea is
 *      stopped. One without hull left sinks until it lies on the ground.
 *      The distance and the direction to the player give the two flags for the
 *      player in front of it and for it in front of the player. A waypoint that
 *      is near enough is changed for the next one. A near and alerted enemy
 *      with a loaded tube puts a torpedo in a free record of the upper 16. The sonar
 *      ring raises the alert level, and a timer lowers it again. Last, the four
 *      tubes load.
 * Entry: nothing. Exit: nothing; the enemies, the torpedoes and the counts of
 *      sinking and sunk enemies are changed. */
/* @implements 0x00783242 ff7 func_00783242 */
void func_00783242(void)
{
    u32 local_11Ca;
    int local_118m;
    int local_114n;
    int local_110n;
    int local_10Cb;
    int local_108o;
    int local_104o;
    int local_100o;
    int local_FC;
    int local_F8o;
    int local_F4o;
    int local_F0o;
    int local_ECc;
    int local_E8;
    int local_E4p;
    int local_E0p;
    int local_DCc;
    int local_D8m;
    int local_D4m;
    int local_D0n;
    int local_CCa;
    int local_C8n;
    int local_C4o;
    int local_C0o;
    int local_BCb;
    int local_B8l;
    int local_B4l;
    int local_B0l;
    int local_ACo;
    int local_A8l;
    int local_A4m;
    int local_A0m;
    int local_9Cf;
    int local_98c;
    s16 local_94p;
    s16 local_90p;
    s16 local_8Cc;
    s16 local_88p;
    int local_84a;
    int local_80b;
    int local_7Ce;
    int local_78a;
    int local_74b;
    int local_70o;
    int unused_6Cn;
    int local_68o;
    s16 local_64o[2];
    s16 local_60p[2];
    s16 local_5Cc[2];
    s16 local_58p[2];
    s16 local_54p;
    int unused_50i[3];
    int local_44m;
    int local_40n;
    int local_3Ca;
    S_00783242_m38 *local_38m;
    int local_34o;
    int local_30o;
    int local_2Cb;
    int local_28o;
    int unused_24;
    int local_20;
    int local_1Co;
    int local_18l;
    int unused_14g;
    int local_10m;
    int local_Cl;
    int local_8i;
    int unused_4m;

    local_68o = 0;
    local_38m = (S_00783242_m38 *)D_0097B868;
    do {
        if (local_38m->f34 & 3) {
            local_80b = local_38m->f24 + 0x1000 & 0xfff;
            local_84a = local_38m->f1C + 0x1000 & 0xfff;
            local_7Ce = local_80b - local_84a;
            if (local_7Ce > 0x800) {
                local_7Ce -= 0x1000;
            }
            if (local_7Ce < -0x800) {
                local_7Ce += 0x1000;
            }
            if (local_7Ce > 0) {
                local_7Ce = 4;
            } else if (local_7Ce < 0) {
                local_7Ce = -4;
            }
            local_84a += local_7Ce;
            if (local_84a > 0x800) {
                local_84a -= 0x1000;
            }
            if (local_84a < -0x800) {
                local_84a += 0x1000;
            }
            local_38m->f1C = local_84a;
            local_80b = local_38m->f26 + 0x1000 & 0xfff;
            local_84a = local_38m->f1E + 0x1000 & 0xfff;
            local_7Ce = local_80b - local_84a;
            if (local_7Ce > 0x800) {
                local_7Ce -= 0x1000;
            }
            if (local_7Ce < -0x800) {
                local_7Ce += 0x1000;
            }
            if (local_7Ce > 0) {
                local_7Ce = 8;
            } else if (local_7Ce < 0) {
                local_7Ce = -8;
            }
            local_84a += local_7Ce;
            if (local_84a > 0x800) {
                local_84a -= 0x1000;
            }
            if (local_84a < -0x800) {
                local_84a += 0x1000;
            }
            local_38m->f1E = local_84a;
            local_90p = func_00661FF8(local_38m->f1C + 0x1000 & 0xfff);
            local_88p = func_00661FBD(local_38m->f1C + 0x1000 & 0xfff);
            local_94p = func_00661FF8(local_38m->f1E + 0x1000 & 0xfff);
            local_8Cc = func_00661FBD(local_38m->f1E + 0x1000 & 0xfff);
            local_38m->f14 = local_88p * local_94p >> 12;
            local_38m->f16 = -local_90p;
            local_38m->f18 = local_88p * local_8Cc >> 12;
        }
        if (local_38m->f34 & 1) {
            local_98c = local_38m->f2C;
            local_9Cf = local_38m->f00 + (local_38m->f14 * local_98c >> 12);
            local_A0m = local_38m->f04 + (local_38m->f16 * local_98c >> 12);
            local_A4m = local_38m->f08 + (local_38m->f18 * local_98c >> 12);
            if (local_9Cf < -0x800000 || (local_9Cf > (int)D_00800000 || (local_A0m < 0 || (local_A0m > 0x400000 || (local_A4m < -0x800000 || local_A4m > (int)D_00800000))))) {
                local_38m->f34 = local_38m->f34 & ~0x1 | 2;
                continue;
            }
            local_38m->f00 = local_9Cf;
            local_38m->f04 = local_A0m;
            local_38m->f08 = local_A4m;
            local_A8l = local_38m->f30 - local_98c;
            if (local_A8l < -8 || local_A8l > 8) {
                local_A8l /= 8;
            } else if (local_A8l > 0) {
                local_A8l = 1;
            } else if (local_A8l < 0) {
                local_A8l = -1;
            }
            local_98c += local_A8l;
            local_38m->f2C = local_98c;
        } else if (local_38m->f34 & 0x20) {
            local_B0l = (0x800 - (local_38m->f08 >> 12)) / 64 * 64 + ((local_38m->f00 >> 12) + 0x800) / 64;
            local_ACo = D_00EB9090[local_B0l].f0E << 12;
            if (local_38m->f04 < local_ACo) {
                local_38m->f04 += 0x800;
                if (local_38m->f1C > -768) {
                    local_38m->f1C -= 4;
                }
                if (local_38m->f20 > -768) {
                    local_38m->f20 -= 4;
                    local_38m->f00 += local_38m->f14 / 4;
                    local_38m->f08 += local_38m->f18 / 4;
                }
            } else {
                local_38m->f34 = 0;
                D_00E897AC++;
                D_00E897B0--;
            }
        }
        if (local_38m->f34 & 1) {
            local_B4l = local_38m->f58->f00 - local_38m->f00 >> 12;
            local_B8l = local_38m->f58->f04 - local_38m->f04 >> 12;
            local_BCb = local_38m->f58->f08 - local_38m->f08 >> 12;
            local_3Ca = local_B4l;
            local_40n = local_B8l;
            local_44m = local_BCb;
            local_10m = local_3Ca * local_3Ca;
            local_Cl = local_40n * local_40n;
            local_8i = local_44m * local_44m;
            local_C0o = local_10m;
            local_C4o = local_Cl;
            local_C8n = local_8i;
            local_C0o += local_C4o;
            local_C0o += local_C8n;
            local_D0n = func_007990A8(local_C0o);
            local_D0n = (local_D0n >> 1) * 2;
            local_CCa = (31 - local_D0n) / 2;
            if (local_D0n == 32) {
                local_C0o = 0;
            }
            if (local_D0n < 24) {
                local_C0o >>= 24 - local_D0n;
            } else {
                local_C0o <<= local_D0n - 24;
            }
            local_C0o = D_0097B398[local_C0o] << local_CCa >> 12;
            local_38m->f5C = local_C0o;
        }
        if (local_38m->f34 & 3) {
            local_D8m = local_38m->f00 - D_009789F8 >> 12;
            local_DCc = local_38m->f04 - D_009789FC >> 12;
            local_E0p = local_38m->f08 - D_00978A00 >> 12;
            local_3Ca = local_D8m;
            local_40n = local_DCc;
            local_44m = local_E0p;
            local_10m = local_3Ca * local_3Ca;
            local_Cl = local_40n * local_40n;
            local_8i = local_44m * local_44m;
            local_38m->f4C = local_D8m;
            local_38m->f4E = local_DCc;
            local_38m->f50 = local_E0p;
            local_D4m = local_10m;
            local_E4p = local_Cl;
            local_E8 = local_8i;
            local_D4m += local_E4p;
            local_D4m += local_E8;
            local_3Ca = local_D8m;
            local_40n = local_DCc;
            local_44m = local_E0p;
            local_F0o = func_007990A8(local_D4m);
            local_F0o = (local_F0o >> 1) * 2;
            local_ECc = (31 - local_F0o) / 2;
            if (local_F0o == 32) {
                local_D4m = 0;
            }
            if (local_F0o < 24) {
                local_D4m >>= 24 - local_F0o;
            } else {
                local_D4m <<= local_F0o - 24;
            }
            local_34o = D_0097B518[local_D4m];
            local_D4m = D_0097B398[local_D4m];
            local_10m = local_3Ca * local_34o;
            local_Cl = local_40n * local_34o;
            local_8i = local_44m * local_34o;
            local_38m->f40 = local_D4m << local_ECc >> 12;
            local_F4o = local_10m;
            local_F8o = local_Cl;
            local_FC = local_8i;
            local_F4o >>= local_ECc;
            local_F8o >>= local_ECc;
            local_FC >>= local_ECc;
            local_64o[0] = local_F4o & 0xffff;
            local_64o[1] = local_F8o & 0xffff;
            local_60p[0] = local_FC & 0xffff;
            local_60p[1] = -local_F4o & 0xffff;
            local_5Cc[0] = -local_F8o & 0xffff;
            local_5Cc[1] = -local_FC & 0xffff;
            local_58p[0] = 0;
            local_58p[1] = 0;
            local_54p = 0;
            local_78a = D_00978A24;
            local_74b = D_00978A26;
            local_70o = D_00978A28;
            local_10m = local_64o[0] * local_78a + local_64o[1] * local_74b + local_60p[0] * local_70o >> 12;
            local_20 = D_00978A14;
            local_1Co = D_00978A16;
            local_18l = D_00978A18;
            local_30o = local_38m->f14;
            local_2Cb = local_38m->f16;
            local_28o = local_38m->f18;
            local_100o = local_10m;
            local_10m = local_64o[0] * local_20 + local_64o[1] * local_1Co + local_60p[0] * local_18l >> 12;
            if (local_100o < D_009786D8) {
                local_38m->f34 &= ~0x4;
            } else {
                local_38m->f34 |= 4;
            }
            local_38m->f44 = local_100o;
            local_100o = local_10m;
            local_Cl = local_60p[1] * local_30o + local_5Cc[0] * local_2Cb + local_5Cc[1] * local_28o >> 12;
            local_38m->f48 = local_100o;
            local_100o = local_Cl;
            if (local_100o < D_009786DC) {
                local_38m->f34 &= ~0x8;
            } else {
                local_38m->f34 |= 8;
            }
        }
        if (!(local_38m->f34 & 3)) {
        } else if (local_38m->f10 <= 0) {
            local_38m->f34 = 32;
            local_38m->f38 = 0;
            local_38m->f3C = 0;
            local_38m->f10 = 0;
            D_00E897B0++;
        } else {
            if (local_38m->f5C < local_38m->f58->f10) {
                local_38m->f58 = local_38m->f58->f18;
                local_38m->f30 = local_38m->f58->f14;
            }
            if (local_38m->f34 & 8 && (D_009786E0 && local_38m->f38)) {
                local_104o = 0;
                do {
                    if (*(int *)((char *)local_38m + local_104o * 4 + 96) == 0x20000) {
                        local_108o = 16;
                        do {
                            if (D_00EB2E20[local_108o].f7C == 1) {
                                if (local_38m->f40 < 512) {
                                    D_00EB2E20[local_108o].f00 = local_38m->f00;
                                    D_00EB2E20[local_108o].f04 = local_38m->f04;
                                    D_00EB2E20[local_108o].f08 = local_38m->f08;
                                    *(s16 *)((char *)D_00EB2E20 + local_108o * 200 + 160) = local_38m->f00 >> 12;
                                    *(s16 *)((char *)D_00EB2E20 + local_108o * 200 + 162) = local_38m->f04 >> 12;
                                    *(s16 *)((char *)D_00EB2E20 + local_108o * 200 + 164) = local_38m->f08 >> 12;
                                    D_00EB2E20[local_108o].f10 = D_009789F8;
                                    D_00EB2E20[local_108o].f14 = D_009789FC;
                                    D_00EB2E20[local_108o].f18 = D_00978A00;
                                    D_00EB2E20[local_108o].f20 = local_38m->f1C;
                                    D_00EB2E20[local_108o].f22 = local_38m->f1E;
                                    D_00EB2E20[local_108o].f24 = local_38m->f20;
                                    D_00EB2E20[local_108o].f70 = D_00979BDC / 2;
                                    D_00EB2E20[local_108o].f74 = 48;
                                    D_00EB2E20[local_108o].f7C = 2;
                                    D_00EB2E20[local_108o].f84 = (int)&D_009789F8;
                                    D_00EB2E20[local_108o].f88 = D_00978BA8;
                                    D_00EB2E20[local_108o].f8C = local_108o * 200 + (int)&D_00EB2E20[0].fA0;
                                    D_00EB2E20[local_108o].f90 = local_108o * 200 + (int)&D_00EB2E20[0].fA8;
                                    D_00EB2E20[local_108o].f94 = local_108o * 200 + (int)&D_00EB2E20[0].fB0;
                                    D_00EB2E20[local_108o].f98 = local_108o * 200 + (int)&D_00EB2E20[0].fB8;
                                    D_00EB2E20[local_108o].f9C = local_108o * 200 + (int)&D_00EB2E20[0].fC0;
                                    local_10Cb = D_00EB2E20[local_108o].fA0;
                                    local_110n = D_00EB2E20[local_108o].fA4;
                                    D_00EB2E20[local_108o].fA8 = local_10Cb;
                                    D_00EB2E20[local_108o].fAC = local_110n;
                                    D_00EB2E20[local_108o].fB0 = local_10Cb;
                                    D_00EB2E20[local_108o].fB4 = local_110n;
                                    D_00EB2E20[local_108o].fB8 = local_10Cb;
                                    D_00EB2E20[local_108o].fBC = local_110n;
                                    D_00EB2E20[local_108o].fC0 = local_10Cb;
                                    D_00EB2E20[local_108o].fC4 = local_110n;
                                    *(int *)((char *)local_38m + local_104o * 4 + 96) = 0;
                                }
                                break;
                            } else {
                                local_108o++;
                            }
                        } while (local_108o < 32);
                        break;
                    } else {
                        local_104o++;
                    }
                } while (local_104o < 4);
            }
            if (local_38m->f40 <= D_00978AB8) {
                local_38m->f34 |= 0x10;
                if (D_00EB2E0C) {
                    local_114n = D_00EB2E10 - local_38m->f40;
                    if (local_114n >= 0 && local_114n <= D_00978ABC) {
                        switch ((u32)local_38m->f38) {
                        case 0:
                            local_38m->f38 = 256;
                            local_38m->f3C = 60;
                            break;
                        case 512:
                            local_38m->f38 = 0x400;
                            local_38m->f3C = 45;
                            break;
                        case 0x400:
                            local_38m->f38 = 0x400;
                            local_38m->f3C = 45;
                            break;
                        case 0x800:
                            local_38m->f3C = 45;
                        }
                    } else {
                        switch (local_38m->f38) {
                        case 256:
                            local_38m->f38 = 512;
                            local_38m->f3C = 45;
                        case 0:
                            ;
                        }
                    }
                }
            } else {
                local_38m->f34 &= ~0x10;
                local_38m->f38 = 0;
                local_38m->f3C = 0;
            }
            local_38m->f3C--;
            if (local_38m->f3C < 0) {
                switch ((u32)local_38m->f38) {
                case 0x800:
                    local_38m->f38 = 0x400;
                    local_38m->f3C = 45;
                    break;
                case 0x400:
                    local_38m->f38 = 512;
                    local_38m->f3C = 45;
                    break;
                case 256:
                case 512:
                    local_38m->f38 = 0;
                default:
                    local_38m->f3C = 0;
                }
            }
            local_118m = 0;
            do {
                local_11Ca = *(int *)((char *)local_38m + local_118m * 4 + 96);
                if (local_11Ca & 0x10000) {
                    local_11Ca = local_11Ca & 0xffff;
                    local_11Ca--;
                    if (local_11Ca <= 0) {
                        local_11Ca = 0x20000;
                    } else {
                        local_11Ca = local_11Ca & 0xffff | 0x10000;
                    }
                } else if (!(local_11Ca & 0x20000)) {
                    local_11Ca = 0x10060;
                }
            } while (*(int *)((char *)local_38m + local_118m * 4 + 96) = local_11Ca, (++local_118m) < 4);
            local_68o++;
        }
    } while ((u32)(*(int *)&local_38m += 112) < (u32)D_0097BDA8);
}

/* @draft 0x007844A8 ff7 func_007844A8 */
void func_007844A8(void)
{
    S_007844A8_m4 *local_Cb;
    int local_8;
    S_007844A8_m4 *local_4i;

    local_4i = (S_007844A8_m4 *)D_0097B868;
    do {
        if (local_4i->f38 & 0x800) {
            if (!(local_4i->f34 & 0x10)) {
                local_4i->f38 = 0;
                local_4i->f3C = 0;
                break;
            }
            if (!(local_4i->f34 & 4)) {
                local_4i->f38 = 512;
                local_4i->f3C = 45;
                break;
            }
            return;
        }
        *(int *)&local_4i += 112;
    } while ((u32)(int)local_4i < (int)D_0097BDA8);
    local_8 = 0x7fffffff;
    local_Cb = 0;
    local_4i = (S_007844A8_m4 *)D_0097B868;
    do {
        if (local_4i->f34 & 4 && (local_4i->f34 & 0x10 && (local_4i->f38 & 0x400 && local_8 > local_4i->f40))) {
            local_8 = local_4i->f40;
            local_Cb = local_4i;
        }
        *(int *)&local_4i += 112;
    } while ((u32)(int)local_4i < (int)D_0097BDA8);
    if (local_Cb) {
        local_Cb->f38 = 0x800;
        local_Cb->f3C = 45;
    }
}

/* WHAT IT DOES: Draws the enemy submarines that can be seen.
 * HOW: An enemy is drawn while it sinks, or while it is live, in range and
 *      alerted. Its place and angles go to the globals the model routine reads.
 *      The camera's matrix is set again at the end.
 * Entry: nothing. Exit: nothing. */
/* @implements 0x007845AB ff7 func_007845AB */
void func_007845AB(void)
{
    int local_8a;
    S_007845AB_m4 *local_4i;

    local_8a = D_00E65D5C * 0x10680 + (int)D_00E68AA8;
    local_4i = (S_007845AB_m4 *)D_0097B868;
    do {
        if (local_4i->f34 & 0x20) {
            goto L_00784612;
        }
        if (!(local_4i->f34 & 3)) {
        } else if (!(local_4i->f34 & 0x10)) {
        } else if (!(local_4i->f38 & 0xf00)) {
        } else {
L_00784612:
            D_00ECBC58 = local_4i->f00 >> 12;
            D_00ECBC5A = local_4i->f04 >> 12;
            D_00ECBC5C = local_4i->f08 >> 12;
            D_00ECBC60 = local_4i->f1C;
            D_00ECBC62 = local_4i->f1E;
            D_00ECBC64 = local_4i->f20;
            func_00795CD0(local_4i->f54);
        }
    } while ((u32)(*(int *)&local_4i += 112) < (u32)D_0097BDA8);
    func_00663133((S_00663133_8 *)D_00E8ACE0);
    func_006631C7((S_00660E0B_8 *)D_00E8ACE0);
}

/* @draft 0x007846B3 ff7 func_007846B3 */
void func_007846B3(S_007846B3_8 *arg0, int arg1)
{
    S_007846B3_m1C *local_1Ck;
    S_007846B3_m18 *local_18f;
    S_007846B3_m14 *local_14d;
    S_007846B3_m10 *local_10c;
    S_007846B3_mC *local_Ch;
    S_007846B3_m8 *local_8g;
    int local_4i;

    switch (arg1) {
    case 0:
        local_8g = (S_007846B3_m8 *)D_00989DD8;
        do {
            arg0->f00 = local_8g->f00 * 64 << 12;
            arg0->f04 = local_8g->f04 * 64 << 12;
            arg0->f08 = local_8g->f08 * 64 << 12;
            local_4i = local_8g->f18;
            if (local_4i < 0 || local_4i > 128) {
                local_4i = 0;
            }
            arg0->f18 = local_4i * 32 + (int)D_0097A3B8;
            *(int *)&arg0 += 32;
            *(int *)&local_8g += 32;
        } while ((u32)(int)local_8g < (int)D_0098ADD8);
        break;
    case 1:
        local_Ch = (S_007846B3_mC *)D_009875D0;
        do {
            arg0->f00 = local_Ch->f00 * 64 << 12;
            arg0->f04 = local_Ch->f04 * 64 << 12;
            arg0->f08 = local_Ch->f08 * 64 << 12;
            local_4i = local_Ch->f18;
            if (local_4i < 0 || local_4i > 128) {
                local_4i = 0;
            }
            arg0->f18 = local_4i * 32 + (int)D_0097A3B8;
            *(int *)&arg0 += 32;
            *(int *)&local_Ch += 32;
        } while ((u32)(int)local_Ch < (int)D_009885D0);
        break;
    case 2:
        local_10c = (S_007846B3_m10 *)D_00984DC8;
        do {
            arg0->f00 = local_10c->f00 * 64 << 12;
            arg0->f04 = local_10c->f04 * 64 << 12;
            arg0->f08 = local_10c->f08 * 64 << 12;
            local_4i = local_10c->f18;
            if (local_4i < 0 || local_4i > 128) {
                local_4i = 0;
            }
            arg0->f18 = local_4i * 32 + (int)D_0097A3B8;
            *(int *)&arg0 += 32;
            *(int *)&local_10c += 32;
        } while ((u32)(int)local_10c < (int)D_00985DC8);
        break;
    case 3:
        local_14d = (S_007846B3_m14 *)D_009825C0;
        do {
            arg0->f00 = local_14d->f00 * 64 << 12;
            arg0->f04 = local_14d->f04 * 64 << 12;
            arg0->f08 = local_14d->f08 * 64 << 12;
            local_4i = local_14d->f18;
            if (local_4i < 0 || local_4i > 128) {
                local_4i = 0;
            }
            arg0->f18 = local_4i * 32 + (int)D_0097A3B8;
            *(int *)&arg0 += 32;
            *(int *)&local_14d += 32;
        } while ((u32)(int)local_14d < (int)D_009835C0);
        break;
    case 4:
        local_18f = (S_007846B3_m18 *)D_0097FDB8;
        do {
            arg0->f00 = local_18f->f00 * 64 << 12;
            arg0->f04 = local_18f->f04 * 64 << 12;
            arg0->f08 = local_18f->f08 * 64 << 12;
            local_4i = local_18f->f18;
            if (local_4i < 0 || local_4i > 128) {
                local_4i = 0;
            }
            arg0->f18 = local_4i * 32 + (int)D_0097A3B8;
            *(int *)&arg0 += 32;
            *(int *)&local_18f += 32;
        } while ((u32)(int)local_18f < (int)D_00980DB8);
        break;
    case 5:
        local_1Ck = (S_007846B3_m1C *)D_0097D5B0;
        do {
            arg0->f00 = local_1Ck->f00 * 64 << 12;
            arg0->f04 = local_1Ck->f04 * 64 << 12;
            arg0->f08 = local_1Ck->f08 * 64 << 12;
            local_4i = local_1Ck->f18;
            if (local_4i < 0 || local_4i > 128) {
                local_4i = 0;
            }
            arg0->f18 = local_4i * 32 + (int)D_0097A3B8;
            *(int *)&arg0 += 32;
            *(int *)&local_1Ck += 32;
        } while ((u32)(int)local_1Ck < (int)D_0097E5B0);
    }
}

/* @draft 0x00784A32 ff7 func_00784A32 */
void func_00784A32(S_00784A32_8 *arg0)
{
    int local_8a;
    S_00784A32_m4 *local_4i;

    D_00E897A8 = 0;
    D_00E897AC = 0;
    D_00E897B0 = 0;
    D_00E897B4 = 0;
    local_8a = 0;
    local_4i = (S_00784A32_m4 *)D_0097B868;
    do {
        local_4i->f00 = arg0->f00 * 64 << 12;
        local_4i->f04 = arg0->f04 * 64 << 12;
        local_4i->f08 = arg0->f08 * 64 << 12;
        local_4i->f10 = arg0->f10;
        local_4i->f1C = arg0->f14;
        local_4i->f1E = arg0->f16;
        local_4i->f20 = arg0->f18;
        local_4i->f2C = arg0->f1C;
        local_4i->f30 = arg0->f20;
        local_4i->f34 = arg0->f24;
        if (arg0->f24 & 1) {
            local_4i->f58 = arg0->f2C * 32 + (int)D_0097A3B8;
            local_4i->f54 = arg0->f28 * 16 + (int)D_0097B3B8;
            D_00E897A8++;
            D_00E897B4 += arg0->f10;
        }
        arg0++;
        local_8a++;
        *(int *)&local_4i += 112;
    } while ((u32)(int)local_4i < (int)D_0097BDA8);
}

/* WHAT IT DOES: Draws the square marker around every enemy submarine that has
 *      an alert level.
 * HOW: Projects the enemy's place, makes four corners around it whose distance
 *      from the middle shrinks with the range, and adds four lines to the line
 *      list. The color is meant to follow the alert level.
 *      A bug: the case of the lowest level runs on into the default, so that
 *      level gets the default's color.
 * Entry: nothing. Exit: nothing. */
/* @implements 0x00784B7E ff7 func_00784B7E */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00784B7E(void)
{
    S_00784B7E_m120 *local_120n;
    S_00784B7E_m11C *local_11Ca;
    S_00784B7E_m118 *local_118n;
    S_00784B7E_m114 *local_114o;
    S_00784B7E_m110 *local_110o;
    S_00784B7E_m10C *local_10Co;
    S_00784B7E_m108 *local_108;
    S_00784B7E_m104 *local_104m;
    float local_100m;
    int local_FCc;
    int local_F8m;
    float local_F4m;
    float local_F0m;
    float local_ECa;
    float local_E8n;
    float local_E4k;
    int local_E0k[16];
    float local_A0l;
    float local_9Cf;
    int local_98c;
    int local_94c;
    float local_90p;
    float local_8Cc;
    int local_88a;
    int local_84a;
    float local_80b;
    float local_7Cb;
    int local_78;
    int local_74p;
    float local_70p;
    float local_6Cc;
    int local_68m;
    int local_64m;
    float local_60m;
    int local_5C[16];
    S_00784B7E_m1C *local_1C;
    float local_18l;
    float local_14;
    float local_10l;
    float local_Cl;
    int local_8i;
    float local_4i;

    local_8i = -1;
    local_1C = (S_00784B7E_m1C *)D_0097B868;
    do {
        if (!local_1C->f38) {
        } else {
            switch ((u32)local_1C->f38) {
            case 0x800:
                local_8i = -0x10000;
                break;
            case 0x400:
                local_8i = -0x3f4000;
                break;
            case 512:
                local_8i = -0xbfc000;
                break;
            case 256:
                local_8i = -0xff0100;
            default:
                local_8i = -1;
            }
            local_F0m = (float)(s16)(local_1C->f00 >> 12);
            local_ECa = (float)(s16)(local_1C->f04 >> 12);
            local_E8n = (float)(s16)(local_1C->f08 >> 12);
            local_E4k = local_F0m - (float)(D_009789F8 >> 12);
            local_F4m = local_ECa - (float)(D_009789FC >> 12);
            local_4i = local_E8n - (float)(D_00978A00 >> 12);
            local_E4k *= local_E4k;
            local_F4m *= local_F4m;
            local_4i *= local_4i;
            local_60m = sqrt(local_E4k + local_F4m + local_4i);
            func_006612A9(func_00660ACD(), (S_006612A9_C *)(int)local_5C);
            func_0067C95F((int)local_5C, (int)local_E0k);
            func_0066C8B0((int)local_E0k, (int)&local_F0m, (int)&local_18l);
            if (local_Cl > 0.0) {
                local_100m = 1.0f / local_Cl;
                local_18l *= local_100m;
                local_14 *= local_100m;
                local_10l *= local_100m;
                local_FCc = (int)(local_60m / 100.0f);
                if (local_FCc < 1) {
                    local_FCc = 1;
                }
                if (local_FCc > 5) {
                    local_FCc = 8;
                }
                local_F8m = 1 - local_FCc + 8;
                local_70p = local_18l;
                local_6Cc = local_14;
                local_68m = *(int *)&local_10l;
                local_64m = *(int *)&local_Cl;
                local_80b = local_70p;
                local_7Cb = local_6Cc;
                local_78 = local_68m;
                local_74p = local_64m;
                local_90p = local_80b;
                local_8Cc = local_7Cb;
                local_88a = local_78;
                local_84a = local_74p;
                local_A0l = local_90p;
                local_9Cf = local_8Cc;
                local_98c = local_88a;
                local_94c = local_84a;
                local_A0l -= (float)local_F8m;
                local_9Cf -= (float)local_F8m;
                local_90p = (float)local_F8m + local_90p;
                local_8Cc -= (float)local_F8m;
                local_80b = (float)local_F8m + local_80b;
                local_7Cb = (float)local_F8m + local_7Cb;
                local_70p -= (float)local_F8m;
                local_6Cc = (float)local_F8m + local_6Cc;
                if (func_0066E115(4, D_00E65DA0)) {
                    local_104m = (S_00784B7E_m104 *)D_00E65DA0->f70;
                    local_104m->f00 = *(int *)&local_A0l;
                    local_104m->f04 = *(int *)&local_9Cf;
                    local_104m->f08 = local_98c;
                    local_104m->f0C = local_94c;
                    local_104m->f10 = local_8i;
                    local_108 = (S_00784B7E_m108 *)((int)D_00E65DA0->f70 + 32);
                    local_108->f00 = *(int *)&local_90p;
                    local_108->f04 = *(int *)&local_8Cc;
                    local_108->f08 = local_88a;
                    local_108->f0C = local_84a;
                    local_108->f10 = local_8i;
                    local_10Co = (S_00784B7E_m10C *)((int)D_00E65DA0->f70 + 64);
                    local_10Co->f00 = *(int *)&local_90p;
                    local_10Co->f04 = *(int *)&local_8Cc;
                    local_10Co->f08 = local_88a;
                    local_10Co->f0C = local_84a;
                    local_10Co->f10 = local_8i;
                    local_110o = (S_00784B7E_m110 *)((int)D_00E65DA0->f70 + 96);
                    local_110o->f00 = *(int *)&local_80b;
                    local_110o->f04 = *(int *)&local_7Cb;
                    local_110o->f08 = local_78;
                    local_110o->f0C = local_74p;
                    local_110o->f10 = local_8i;
                    local_114o = (S_00784B7E_m114 *)((int)D_00E65DA0->f70 + 128);
                    local_114o->f00 = *(int *)&local_80b;
                    local_114o->f04 = *(int *)&local_7Cb;
                    local_114o->f08 = local_78;
                    local_114o->f0C = local_74p;
                    local_114o->f10 = local_8i;
                    local_118n = (S_00784B7E_m118 *)((int)D_00E65DA0->f70 + 160);
                    local_118n->f00 = *(int *)&local_70p;
                    local_118n->f04 = *(int *)&local_6Cc;
                    local_118n->f08 = local_68m;
                    local_118n->f0C = local_64m;
                    local_118n->f10 = local_8i;
                    local_11Ca = (S_00784B7E_m11C *)((int)D_00E65DA0->f70 + 192);
                    local_11Ca->f00 = *(int *)&local_70p;
                    local_11Ca->f04 = *(int *)&local_6Cc;
                    local_11Ca->f08 = local_68m;
                    local_11Ca->f0C = local_64m;
                    local_11Ca->f10 = local_8i;
                    local_120n = (S_00784B7E_m120 *)((int)D_00E65DA0->f70 + 224);
                    local_120n->f00 = *(int *)&local_A0l;
                    local_120n->f04 = *(int *)&local_9Cf;
                    local_120n->f08 = local_98c;
                    local_120n->f0C = local_94c;
                    local_120n->f10 = local_8i;
                }
            }
        }
    } while ((u32)(*(int *)&local_1C += 112) < (u32)D_0097BDA8);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Draws a line from the surface down to every live enemy that is
 *      in range and alerted, with a tick at each step, to show its depth.
 * HOW: Goes down from height 1024 in steps of 64 until the enemy's height. Each
 *      step projects its two ends and adds the line between them and a short
 *      one to the side at the lower end. The color follows the alert level; the
 *      lowest level falls through to the default's color.
 * Entry: nothing. Exit: nothing. */
/* @implements 0x007851B0 ff7 func_007851B0 */
void func_007851B0(void)
{
    S_007851B0_mFC *local_FCd;
    S_007851B0_mF8 *local_F8a;
    S_007851B0_mF4 *local_F4b;
    S_007851B0_mF0 *local_F0b;
    float local_ECb;
    int local_E8o;
    int local_E4p;
    float local_E0p;
    int local_DCp;
    int local_D8m;
    int local_D4n;
    int local_D0o;
    float local_CC;
    float local_C8k;
    float local_C4;
    int local_C0m[16];
    u32 local_80a;
    int local_7Cd[16];
    u32 local_3Cf;
    S_007851B0_m38 *local_38b;
    float local_34p;
    float local_30p;
    float local_2Cd;
    float local_28a;
    int local_24n;
    int local_20n;
    int local_1C;
    float local_18o;
    float local_14;
    int local_10l;
    int local_Cl;
    float local_8i;
    int local_4i;

    local_4i = -1;
    local_38b = (S_007851B0_m38 *)D_0097B868;
    do {
        if (!(local_38b->f34 & 3)) {
        } else if (!(local_38b->f34 & 0x10)) {
        } else if (!(local_38b->f38 & 0xf00)) {
        } else {
            func_006612A9(func_00660ACD(), (S_006612A9_C *)(int)local_7Cd);
            func_0067C95F((int)local_7Cd, (int)local_C0m);
            local_3Cf = 0x400;
            local_80a = local_38b->f04 >> 12;
            local_CC = (float)(local_38b->f00 >> 12);
            local_D8m = *(int *)&local_CC;
            local_E4p = local_D8m;
            local_C4 = (float)(local_38b->f08 >> 12);
            local_D0o = *(int *)&local_C4;
            local_DCp = local_D0o;
            switch ((u32)local_38b->f38) {
            case 0x800:
                local_4i = -0x10000;
                break;
            case 0x400:
                local_4i = -0x3f4000;
                break;
            case 512:
                local_4i = -0xbfc000;
                break;
            case 256:
                local_4i = -0xff0100;
            default:
                local_4i = -1;
            }
            while (local_3Cf > local_80a) {
                local_E0p = (float)local_3Cf;
                local_3Cf -= 64;
                if (local_3Cf <= local_80a) {
                    local_3Cf = local_80a;
                }
                local_C8k = (float)local_3Cf;
                local_D4n = *(int *)&local_C8k;
                func_0066C8B0((int)local_C0m, (int)&local_E4p, (int)&local_34p);
                if (local_28a > 0.0f) {
                    func_0066C8B0((int)local_C0m, (int)&local_D8m, (int)&local_24n);
                    if (local_18o > 0.0f) {
                        func_0066C8B0((int)local_C0m, (int)&local_CC, (int)&local_14);
                        if (local_8i > 0.0f) {
                            local_14 = 2.0f * local_8i + local_14;
                            for (local_E8o = 0; local_E8o < 3; local_E8o++) {
                                local_ECb = 1.0f / *(float *)((char *)&local_28a + local_E8o * 16);
                                *(float *)((char *)&local_34p + local_E8o * 16) *= local_ECb;
                                *(float *)((char *)&local_30p + local_E8o * 16) *= local_ECb;
                                *(float *)((char *)&local_2Cd + local_E8o * 16) *= local_ECb;
                            }
                            if (func_0066E115(2, D_00E65DA0)) {
                                local_F0b = (S_007851B0_mF0 *)D_00E65DA0->f70;
                                local_F0b->f00 = *(int *)&local_34p;
                                local_F0b->f04 = *(int *)&local_30p;
                                local_F0b->f08 = *(int *)&local_2Cd;
                                local_F0b->f0C = *(int *)&local_28a;
                                local_F0b->f10 = local_4i;
                                local_F4b = (S_007851B0_mF4 *)((int)D_00E65DA0->f70 + 32);
                                local_F4b->f00 = local_24n;
                                local_F4b->f04 = local_20n;
                                local_F4b->f08 = local_1C;
                                local_F4b->f0C = *(int *)&local_18o;
                                local_F4b->f10 = local_4i;
                                local_F8a = (S_007851B0_mF8 *)((int)D_00E65DA0->f70 + 64);
                                local_F8a->f00 = local_24n;
                                local_F8a->f04 = local_20n;
                                local_F8a->f08 = local_1C;
                                local_F8a->f0C = *(int *)&local_18o;
                                local_F8a->f10 = local_4i;
                                local_FCd = (S_007851B0_mFC *)((int)D_00E65DA0->f70 + 96);
                                local_FCd->f00 = *(int *)&local_14;
                                local_FCd->f04 = local_10l;
                                local_FCd->f08 = local_Cl;
                                local_FCd->f0C = *(int *)&local_8i;
                                local_FCd->f10 = local_4i;
                            }
                        }
                    }
                }
            }
        }
    } while ((u32)(*(int *)&local_38b += 112) < (u32)D_0097BDA8);
}

/* @draft 0x00785622 ff7 func_00785622 */
void func_00785622(S_0040AA70_m8 *arg0)
{
    func_00660965(0, arg0);
    func_0066E00A(D_00E65DA0, arg0);
}
