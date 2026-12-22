#include "game.h"

/* WHAT IT DOES: Works out how far each torpedo is from its target and where it
 *      has to point to reach it.
 * HOW: For all 32 records, takes the vector to the target, makes a unit vector
 *      of it and keeps its length as the distance. The cross product with the up
 *      vector, or with another axis where the two are parallel, gives the wanted
 *      yaw, the vector itself the wanted pitch; the wanted roll is zero.
 * Entry: nothing. Exit: nothing; the records of the torpedoes are changed. */
/* @implements 0x007921E0 ff7 func_007921E0 */
void func_007921E0(void)
{
    int local_48i;
    int local_44j;
    P_00824EA0 *local_40h;
    int local_3Cl;
    S_007921E0_m38 *local_38e;
    int local_34g;
    int local_30d;
    int local_2Ch;
    int unused_28n;
    P_00824EA0 *local_24b;
    P_00824EA0 *local_20c;
    P_00824EA0 *local_1Cc;
    int unused_18k;
    P_00A21A58 *local_14n;
    P_00824EA0 *local_10o;
    int local_Ck;
    P_00824EA0 *local_8i;
    int unused_4m;

    local_14n = func_00660AC0(0);
    local_38e = (S_007921E0_m38 *)&D_00EB2E20[0].f00;
    do {
        local_14n->f00 = local_38e->f10 - local_38e->f00 >> 12;
        local_14n->f04 = local_38e->f14 - local_38e->f04 >> 12;
        local_14n->f08 = local_38e->f18 - local_38e->f08 >> 12;
        local_38e->f64 = func_0079255B(local_14n);
        local_24b = (P_00824EA0 *)local_14n->f00;
        local_20c = (P_00824EA0 *)local_14n->f04;
        local_1Cc = (P_00824EA0 *)local_14n->f08;
        local_34g = D_00E8ACD0;
        local_30d = D_00E8ACD4;
        local_2Ch = D_00E8ACD8;
        func_0066365F((P_00A97BB4 *)(int)&local_24b, (P_00A97BB4 *)(int)&local_34g, (P_00A21A58 *)(int)&local_10o);
        local_14n->f10 = local_10o;
        local_14n->f14 = local_Ck;
        local_14n->f18 = local_8i;
        if (!func_0079255B((P_00A21A58 *)((int)local_14n + 16))) {
            local_34g = D_00978760;
            local_30d = D_00978764;
            local_2Ch = D_00978768;
            func_0066365F((P_00A97BB4 *)(int)&local_24b, (P_00A97BB4 *)(int)&local_34g, (P_00A21A58 *)(int)&local_10o);
            local_14n->f10 = local_10o;
            local_14n->f14 = local_Ck;
            local_14n->f18 = local_8i;
            if (!func_0079255B((P_00A21A58 *)((int)local_14n + 16))) {
                local_34g = D_00978740;
                local_30d = D_00978744;
                local_2Ch = D_00978748;
                func_0066365F((P_00A97BB4 *)(int)&local_24b, (P_00A97BB4 *)(int)&local_34g, (P_00A21A58 *)(int)&local_10o);
                local_14n->f10 = local_10o;
                local_14n->f14 = local_Ck;
                local_14n->f18 = local_8i;
                func_0079255B((P_00A21A58 *)((int)local_14n + 16));
            }
        }
        local_34g = local_14n->f00;
        local_30d = 0;
        local_2Ch = local_14n->f08;
        local_10o = (P_00824EA0 *)(local_34g * local_34g);
        local_Ck = 0;
        local_8i = (P_00824EA0 *)(local_2Ch * local_2Ch);
        local_3Cl = (int)local_10o;
        local_40h = local_8i;
        local_3Cl += (int)local_40h;
        local_48i = func_007990A8(local_3Cl);
        local_48i = (local_48i >> 1) * 2;
        local_44j = (31 - local_48i) / 2;
        if (local_48i == 32) {
            local_3Cl = 0;
        }
        if (local_48i < 24) {
            local_3Cl >>= 24 - local_48i;
        } else {
            local_3Cl <<= local_48i - 24;
        }
        local_3Cl = D_0097B398[local_3Cl] << local_44j >> 12;
        local_38e->f40 = -func_00792493((P_00824EA0 *)local_14n->f04, (P_00824EA0 *)local_3Cl);
        local_38e->f42 = -func_00792493(local_14n->f18, local_14n->f10);
        local_38e->f44 = 0;
    } while ((u32)(*(int *)&local_38e += 200) < (u32)D_00EB4720);
}

/* @draft 0x00792493 ff7 func_00792493 */
int func_00792493(P_00824EA0 *arg0, P_00824EA0 *arg1)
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
        goto L_00792531;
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
L_00792531:
    if ((int)arg1 < 0) {
        local_4i = 0x800 - local_4i;
    }
    if ((int)arg0 < 0) {
        local_4i = -local_4i;
    }
    return local_4i;
}

/* @draft 0x0079255B ff7 func_0079255B */
int func_0079255B(P_00A21A58 *arg0)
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
    return local_14p;
}

/* @draft 0x0079268F ff7 func_0079268F */
void func_0079268F(S_007930F7_m4 *arg0)
{
    int local_60i;
    int local_5Cm;
    int local_58;
    int local_54h;
    int local_50e;
    int local_4Ci;
    s16 local_48f;
    s16 local_44c;
    s16 local_40e;
    s16 local_3Ce;
    int local_38b;
    int local_34p;
    int local_30p;
    int local_2Cd;
    s16 local_28n[2];
    s16 local_24o;
    s16 local_20[2];
    s16 local_1Cp;
    int unused_18g[6];

    local_34p = 0;
    local_30p = arg0->f40 + 0x1000 & 0xfff;
    local_38b = arg0->f20 + 0x1000 & 0xfff;
    local_2Cd = local_30p - local_38b;
    if (local_2Cd > 0x800) {
        local_2Cd -= 0x1000;
    }
    if (local_2Cd < -0x800) {
        local_2Cd += 0x1000;
    }
    if (local_2Cd > 0) {
        local_34p = local_2Cd / 16;
        if (!local_34p) {
            local_34p = local_2Cd / 8;
        }
        if (!local_34p) {
            local_34p = local_2Cd / 4;
        }
        if (!local_34p) {
            local_34p = local_2Cd / 2;
        }
        if (!local_34p) {
            local_34p = local_2Cd;
        }
    } else if (local_2Cd < 0) {
        local_34p = local_2Cd / 16;
        if (!local_34p) {
            local_34p = local_2Cd / 8;
        }
        if (!local_34p) {
            local_34p = local_2Cd / 4;
        }
        if (!local_34p) {
            local_34p = local_2Cd / 2;
        }
        if (!local_34p) {
            local_34p = local_2Cd;
        }
    }
    local_38b += local_34p;
    if (local_38b > 0x800) {
        local_38b -= 0x1000;
    }
    if (local_38b < -0x800) {
        local_38b += 0x1000;
    }
    arg0->f20 = local_38b;
    local_30p = arg0->f42 + 0x1000 & 0xfff;
    local_38b = arg0->f22 + 0x1000 & 0xfff;
    local_2Cd = local_30p - local_38b;
    if (local_2Cd > 0x800) {
        local_2Cd -= 0x1000;
    } else if (local_2Cd < -0x800) {
        local_2Cd += 0x1000;
    }
    if (local_2Cd > 0) {
        local_34p = local_2Cd / 16;
        if (!local_34p) {
            local_34p = local_2Cd / 8;
        }
        if (!local_34p) {
            local_34p = local_2Cd / 4;
        }
        if (!local_34p) {
            local_34p = local_2Cd / 2;
        }
        if (!local_34p) {
            local_34p = local_2Cd;
        }
    } else if (local_2Cd < 0) {
        local_34p = local_2Cd / 16;
        if (!local_34p) {
            local_34p = local_2Cd / 8;
        }
        if (!local_34p) {
            local_34p = local_2Cd / 4;
        }
        if (!local_34p) {
            local_34p = local_2Cd / 2;
        }
        if (!local_34p) {
            local_34p = local_2Cd;
        }
    }
    local_38b += local_34p;
    if (local_38b > 0x800) {
        local_38b -= 0x1000;
    }
    if (local_38b < -0x800) {
        local_38b += 0x1000;
    }
    arg0->f22 = local_38b;
    arg0->f24 = arg0->f24 + 256 & 0xfff;
    func_00792B20((S_00792B20_8 *)((int)arg0 + 32), (S_00792B20_C *)((int)arg0 + 40));
    local_44c = func_00661FF8(arg0->f40);
    local_3Ce = func_00661FBD(arg0->f40);
    local_48f = func_00661FF8(arg0->f42);
    local_40e = func_00661FBD(arg0->f42);
    arg0->f48 = local_3Ce * local_48f >> 12;
    arg0->f4A = -local_44c;
    arg0->f4C = local_3Ce * local_40e >> 12;
    local_20[0] = arg0->f38;
    local_20[1] = arg0->f3A;
    local_1Cp = arg0->f3C;
    local_28n[0] = arg0->f48;
    local_28n[1] = arg0->f4A;
    local_24o = arg0->f4C;
    local_4Ci = local_20[0] * local_28n[0] + local_20[1] * local_28n[1] + local_1Cp * local_24o >> 12;
    arg0->f68 = local_4Ci;
    local_58 = ((arg0->f00 >> 12) + 0x800) / 64;
    local_50e = (0x800 - (arg0->f08 >> 12)) / 64;
    local_54h = local_58 + local_50e * 64;
    arg0->f80 = local_54h;
    local_5Cm = arg0->f70;
    local_60i = arg0->f6C - local_5Cm;
    if (local_60i > 4) {
        local_5Cm += local_60i / 4;
    } else if (local_60i > 0) {
        local_5Cm++;
    } else if (local_60i < 0) {
        local_5Cm--;
    }
    arg0->f70 = local_5Cm;
}

/* @draft 0x00792B20 ff7 func_00792B20 */
void func_00792B20(S_00792B20_8 *arg0, S_00792B20_C *arg1)
{
    s16 local_78h;
    int local_74j;
    s16 local_70j;
    int local_6Cj;
    s16 local_68g;
    int local_64h;
    int local_60h;
    int local_5Ch;
    int local_58f;
    int unused_54p;
    int local_50c;
    int local_4Cf;
    int local_48d;
    int unused_44n;
    s16 local_40b[2];
    s16 local_3Cf[2];
    s16 local_38b[2];
    s16 local_34p[2];
    s16 local_30p;
    int unused_2Cn[3];
    int local_20a;
    int local_1Ca;
    int local_18o;
    int unused_14i;
    int local_10l;
    int local_Ck;
    int local_8i;
    int unused_4m;

    *(int *)&local_68g = func_00661FBD(arg0->f00 + 0x1000 & 0xfff);
    local_64h = func_00661FF8(arg0->f00 + 0x1000 & 0xfff);
    local_40b[0] = 0x1000;
    local_40b[1] = 0;
    local_3Cf[0] = 0;
    local_3Cf[1] = 0;
    local_38b[0] = local_68g;
    local_38b[1] = -local_64h;
    local_34p[0] = 0;
    local_34p[1] = local_64h;
    local_30p = local_68g;
    *(int *)&local_70j = func_00661FBD(arg0->f04 + 0x1000 & 0xfff);
    local_6Cj = func_00661FF8(arg0->f04 + 0x1000 & 0xfff);
    local_60h = local_70j;
    local_5Ch = *(s16 *)&local_6Cj;
    local_58f = 0;
    local_20a = (s16)-local_6Cj;
    local_1Ca = local_70j;
    local_18o = 0;
    local_50c = 0;
    local_4Cf = 0;
    local_48d = 0x1000;
    func_00661763((S_005D2B8F_C *)(int)local_40b, (P_00A21A58 *)(int)&local_60h, (S_00661763_10 *)(int)&local_10l);
    local_60h = local_10l;
    local_5Ch = local_Ck;
    local_58f = local_8i;
    func_00661763((S_005D2B8F_C *)(int)local_40b, (P_00A21A58 *)(int)&local_20a, (S_00661763_10 *)(int)&local_10l);
    local_20a = local_10l;
    local_1Ca = local_Ck;
    local_18o = local_8i;
    func_00661763((S_005D2B8F_C *)(int)local_40b, (P_00A21A58 *)(int)&local_50c, (S_00661763_10 *)(int)&local_10l);
    local_50c = local_10l;
    local_4Cf = local_Ck;
    local_48d = local_8i;
    *(int *)&local_78h = func_00661FBD(arg0->f02 + 0x1000 & 0xfff);
    local_74j = func_00661FF8(arg0->f02 + 0x1000 & 0xfff);
    local_40b[0] = local_78h;
    local_40b[1] = 0;
    local_3Cf[0] = local_74j;
    local_3Cf[1] = 0;
    local_38b[0] = 0x1000;
    local_38b[1] = 0;
    local_34p[0] = -local_74j;
    local_34p[1] = 0;
    local_30p = local_78h;
    func_00661763((S_005D2B8F_C *)(int)local_40b, (P_00A21A58 *)(int)&local_60h, (S_00661763_10 *)(int)&local_10l);
    arg1->f00 = local_10l;
    arg1->f02 = local_Ck;
    arg1->f04 = local_8i;
    func_00661763((S_005D2B8F_C *)(int)local_40b, (P_00A21A58 *)(int)&local_20a, (S_00661763_10 *)(int)&local_10l);
    arg1->f08 = local_10l;
    arg1->f0A = local_Ck;
    arg1->f0C = local_8i;
    func_00661763((S_005D2B8F_C *)(int)local_40b, (P_00A21A58 *)(int)&local_50c, (S_00661763_10 *)(int)&local_10l);
    arg1->f10 = local_10l;
    arg1->f12 = local_Ck;
    arg1->f14 = local_8i;
}

/* @draft 0x00792DAD ff7 func_00792DAD */
void func_00792DAD(S_007930F7_m4 *arg0)
{
    int local_84h;
    int local_80j;
    int local_7Cm;
    int local_78f;
    int local_74g;
    int local_70h;
    int local_6Ck;
    int local_68e;
    int local_64e;
    int local_60f;
    int local_5Cf;
    s16 local_58c[2];
    s16 local_54d;
    int local_50d;
    int local_4Cd;
    int local_48a;
    int unused_44l;
    s16 local_40c[2];
    s16 local_3Cc[2];
    s16 local_38p[2];
    int unused_34j[5];
    int local_20n;
    int local_1Ca;
    s16 local_18o[2];
    s16 local_14o;
    int local_10l;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_5Cf = arg0->f00 - D_009789F8 >> 12;
    local_60f = arg0->f04 - D_009789FC >> 12;
    local_64e = arg0->f08 - D_00978A00 >> 12;
    local_50d = local_5Cf;
    local_4Cd = local_60f;
    local_48a = local_64e;
    local_10l = local_50d * local_50d;
    local_Ck = local_4Cd * local_4Cd;
    local_8i = local_48a * local_48a;
    arg0->f50 = local_5Cf;
    arg0->f52 = local_60f;
    arg0->f54 = local_64e;
    local_20n = local_10l;
    local_68e = local_Ck;
    local_6Ck = local_8i;
    local_20n += local_68e;
    local_20n += local_6Ck;
    local_50d = local_5Cf;
    local_4Cd = local_60f;
    local_48a = local_64e;
    local_74g = func_007990A8(local_20n);
    local_74g = (local_74g >> 1) * 2;
    local_70h = (31 - local_74g) / 2;
    if (local_74g == 32) {
        local_20n = 0;
    }
    if (local_74g < 24) {
        local_20n >>= 24 - local_74g;
    } else {
        local_20n <<= local_74g - 24;
    }
    local_1Ca = D_0097B518[local_20n];
    local_20n = D_0097B398[local_20n];
    local_10l = local_50d * local_1Ca;
    local_Ck = local_4Cd * local_1Ca;
    local_8i = local_4Cd * local_1Ca;
    local_20n = local_20n << local_70h >> 12;
    arg0->f58 = local_20n;
    local_78f = local_10l;
    local_7Cm = local_Ck;
    local_80j = local_8i;
    local_78f >>= local_70h;
    local_7Cm >>= local_70h;
    local_80j >>= local_70h;
    local_40c[0] = local_78f;
    local_40c[1] = local_7Cm;
    local_3Cc[0] = local_80j;
    local_3Cc[1] = -local_78f;
    local_38p[0] = -local_7Cm;
    local_38p[1] = -local_80j;
    local_58c[0] = D_00978A24;
    local_58c[1] = D_00978A26;
    local_54d = D_00978A28;
    local_10l = local_40c[0] * local_58c[0] + local_40c[1] * local_58c[1] + local_3Cc[0] * local_54d >> 12;
    local_18o[0] = D_00978A14;
    local_18o[1] = D_00978A16;
    local_14o = D_00978A18;
    local_84h = local_10l;
    local_Ck = local_3Cc[1] * local_18o[0] + local_38p[0] * local_18o[1] + local_38p[1] * local_14o >> 12;
    arg0->f60 = local_84h;
    local_84h = local_Ck;
    arg0->f5C = local_84h;
}

/* @draft 0x0079304D ff7 func_0079304D */
void func_0079304D(S_007930F7_m4 *arg0)
{
    int local_Cb;
    int local_8;
    S_0079304D_m4 *local_4i;

    local_4i = arg0->f9C;
    local_8 = arg0->f00;
    local_Cb = arg0->f04;
    local_4i->f00 = local_8 >> 12;
    local_8 = arg0->f08;
    local_4i->f02 = local_Cb >> 12;
    local_4i->f04 = local_8 >> 12;
    arg0->f9C = arg0->f98;
    arg0->f98 = arg0->f94;
    arg0->f94 = arg0->f90;
    arg0->f90 = arg0->f8C;
    arg0->f8C = local_4i;
}

/* WHAT IT DOES: Moves the 32 torpedoes on by one frame and settles what they hit.
 * HOW: State 1 is a free record, 2 a torpedo after its target, 4 one that runs
 *      straight on; 8, 16 and 32 are the ways it ends, on the ground, by itself
 *      or on the target. The first two of the running states are steered, moved
 *      and leave a trail. A hit takes 512 from the target's hull. An ending one
 *      is freed when its time is over. The camera's matrix is set again last.
 * Entry: nothing. Exit: nothing; the torpedoes and the hulls are changed. */
/* @implements 0x007930F7 ff7 func_007930F7 */
void func_007930F7(void)
{
    int local_18;
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    S_007930F7_m4 *local_4i;

    func_007921E0();
    local_4i = (S_007930F7_m4 *)&D_00EB2E20[0].f00;
    do {
        if (local_4i->f7C & 2) {
            func_0079268F(local_4i);
        }
        local_8g = local_4i->f00;
        local_Cg = local_4i->f04;
        local_10e = local_4i->f08;
        if (local_4i->f7C & 6) {
            local_8g += local_4i->f38 * local_4i->f70 >> 12;
            local_Cg += local_4i->f3A * local_4i->f70 >> 12;
            local_10e += local_4i->f3C * local_4i->f70 >> 12;
        }
        if (local_8g < -0x800000 || (local_8g > (int)D_00800000 || (local_10e < -0x800000 || (local_10e > (int)D_00800000 || (local_Cg < 0 || local_Cg > 0x400000))))) {
            local_4i->f7C = 1;
            local_4i->f74 = 0;
            local_4i->f84 = 0;
        } else {
            local_4i->f00 = local_8g;
            local_4i->f04 = local_Cg;
            local_4i->f08 = local_10e;
        }
        if (local_4i->f7C & 6) {
            local_4i->f88--;
            if (local_4i->f88 <= 0) {
                func_0079304D(local_4i);
                local_4i->f88 = D_00978BA8;
            }
        }
        if (local_4i->f7C & 6) {
            func_00792DAD(local_4i);
        }
        if (local_4i->f7C & 6) {
            if (D_00EB9090[local_4i->f80].f0A & 0x2000 && !(D_00EB9090[local_4i->f80].f0A & 0x8000)) {
                local_14g = (local_4i->f04 >> 12) - D_00EB9090[local_4i->f80].f0C;
                if (local_14g > -64 && local_14g < 0) {
                    local_4i->f7C = 8;
                    local_4i->f74 = 12;
                    local_4i->f84 = 0;
                    D_00EB9090[local_4i->f80].f0A |= 0x8080;
                    func_00736F40(43, 64, 553, 0, 0, 0, 0, 0, 0);
                }
            }
            local_18 = D_00EB9090[local_4i->f80].f0E - (local_4i->f04 >> 12);
            if (local_18 < 0) {
                local_4i->f7C = 8;
                local_4i->f74 = 12;
                local_4i->f84 = 0;
            }
        }
        switch ((u32)local_4i->f7C) {
        case 2:
            if (local_4i->f74 > 0) {
                if (local_4i->f64 < local_4i->f78) {
                    if (local_4i->f84) {
                        func_00736F40(43, 64, 554, 0, 0, 0, 0, 0, 0);
                        if ((int)local_4i->f84 == (int)&D_009789F8) {
                            D_00978710 += D_00978700;
                        }
                        local_4i->f84->f10 -= 512;
                        local_4i->f84 = 0;
                    }
                    local_4i->f7C = 32;
                    local_4i->f74 = 12;
                } else if (local_4i->f68 < 0x800 || (local_4i->f84 && local_4i->f84->f10 <= 0)) {
                    local_4i->f7C = 4;
                    local_4i->f84 = 0;
                    if (local_4i->f74 >= 32) {
                        local_4i->f74 = 32;
                    }
                    if ((u32)(int)local_4i < (int)D_00EB3AA0) {
                        D_00EB9088++;
                    }
                } else {
                    local_4i->f10 = local_4i->f84->f00;
                    local_4i->f14 = local_4i->f84->f04;
                    local_4i->f18 = local_4i->f84->f08;
                }
                local_4i->f74--;
            } else {
                local_4i->f7C = 16;
                local_4i->f84 = 0;
                local_4i->f74 = 12;
                if ((u32)(int)local_4i < (int)D_00EB3AA0) {
                    D_00EB9088++;
                }
            }
            break;
        case 4:
            if (local_4i->f74 > 0) {
                if (local_4i->f64 < local_4i->f78) {
                    local_4i->f7C = 16;
                    local_4i->f74 = 12;
                }
                local_4i->f74--;
            } else {
                local_4i->f7C = 16;
                local_4i->f74 = 12;
            }
            break;
        case 8:
        case 16:
        case 32:
            local_4i->f74--;
            if (local_4i->f74 <= 0) {
                local_4i->f7C = 1;
                local_4i->f74 = 0;
                local_4i->f84 = 0;
            }
        }
    } while ((u32)(*(int *)&local_4i += 200) < (u32)D_00EB4720);
    func_00663133((S_00663133_8 *)D_00E8ACE0);
    func_006631C7((S_00660E0B_8 *)D_00E8ACE0);
}

/* @draft 0x0079365D ff7 func_0079365D */
void func_0079365D(void)
{
    S_0079365D_m2A4 *local_2A4e;
    S_0079365D_m2A0 *local_2A0e;
    S_0079365D_m29C *local_29Cn;
    S_0079365D_m298 *local_298j;
    S_0079365D_m294 *local_294k;
    S_0079365D_m290 *local_290k;
    S_0079365D_m28C *local_28Cn;
    S_0079365D_m298 *local_288k;
    S_0079365D_m284 *local_284l;
    S_0079365D_m280 *local_280l;
    S_0079365D_m27C *local_27Co;
    S_0079365D_m298 *local_278l;
    S_0079365D_m274 *local_274l;
    S_0079365D_m270 *local_270l;
    S_0079365D_m26C *local_26C;
    S_0079365D_m298 *local_268l;
    S_0079365D_m264 *local_264l;
    S_0079365D_m260 *local_260;
    S_0079365D_m25C *local_25Cm;
    S_0079365D_m298 *local_258i;
    s16 local_254;
    s16 local_250j;
    int local_24Cm;
    int local_248;
    int local_244j;
    S_0079365D_m240 *local_240k;
    s16 local_23Cn;
    s16 local_238k;
    s16 local_234k;
    int local_230k;
    int local_22Co;
    int local_228k;
    S_0079365D_m224 *local_224k;
    s16 local_220l;
    int local_21Cl;
    int *local_218h;
    int *local_214i;
    int *local_210i;
    int *local_20Cl;
    float local_208i;
    float local_204i;
    float local_200i;
    float local_1FCd;
    float local_1F8a;
    float local_1F4a;
    float local_1F0b;
    float local_1ECe;
    float local_1E8a;
    float local_1E4b;
    float local_1E0b;
    float local_1DCe;
    float local_1D8o;
    float local_1D4o;
    float local_1D0o;
    float local_1CCb;
    float local_1C8o;
    float local_1C4o;
    float local_1C0o;
    float local_1BCb;
    float local_1B8p;
    float local_1B4p;
    float local_1B0a;
    float local_1ACd;
    float local_1A8p;
    float local_1A4a;
    float local_1A0;
    float local_19Cj;
    float local_198f;
    float local_194d;
    float local_190d;
    float local_18Cg;
    float local_188d;
    float local_184d;
    float local_180d;
    float local_17Cg;
    int local_178d[16];
    float local_138e;
    S_0079365D_m134 *local_134f;
    S_0079365D_m130 *local_130f;
    int local_12Cj[18];
    int local_E4j;
    int local_E0j;
    int local_DCm;
    int local_D8j;
    int local_D4j;
    int local_D0h;
    int local_CCk;
    int local_C8g;
    float local_C4h;
    float local_C0h;
    float local_BCk;
    float local_B8h;
    float local_B4h;
    float local_B0h;
    float local_ACl;
    float local_A8i;
    float local_A4i;
    float local_A0;
    float local_9Cb;
    float local_98o;
    float local_94o;
    float local_90o;
    float local_8Co;
    float local_88l;
    float local_84l;
    float local_80m;
    float local_7Cp;
    float local_78l;
    float local_74m;
    float local_70m;
    float local_6Cp;
    float local_68n;
    float local_64n;
    float local_60n;
    float local_5C;
    float local_58n;
    float local_54n;
    float local_50n;
    float local_4Ca;
    float local_48;
    float local_44k;
    float local_40l;
    float local_3Co;
    float local_38k;
    float local_34l;
    float local_30l;
    float local_2Co;
    float local_28l;
    float local_24m;
    float local_20m;
    float local_1Cp;
    float local_18m;
    float local_14m;
    float local_10m;
    float local_Cl;
    float local_8i;
    u32 local_4i;

    local_130f = (S_0079365D_m130 *)func_00660AC0(0);
    local_130f->f94 = D_00E65D5C * 0x1734 + (int)D_00EB6220;
    local_130f->f78 = D_00E65D5C * 0x1800 + (int)D_00EDBC70;
    local_130f->f8C = 0x3a000000;
    local_210i = (int *)D_00978B38;
    local_20Cl = (int *)((int)local_130f + 156);
    local_4i = 0;
    do {
        *local_20Cl = *local_210i;
        local_20Cl++;
        local_210i++;
    } while (local_4i++ < 20);
    local_218h = (int *)D_00978B88;
    local_214i = (int *)((int)local_130f + 236);
    local_4i = 0;
    do {
        *local_214i = *local_218h;
        local_214i++;
        local_218h++;
    } while (local_4i++ < 6);
    local_130f->f98 = (S_0079365D_m134 *)((int)local_130f + 236);
    func_00663133((S_00663133_8 *)D_00E8ACE0);
    func_006631C7((S_00660E0B_8 *)D_00E8ACE0);
    func_006612A9(func_00660ACD(), (S_006612A9_C *)(int)local_12Cj);
    func_0067C95F((int)local_12Cj, (int)local_178d);
    local_4i = 0;
    do {
        local_21Cl = D_00EB2E20[local_4i].f7C;
        if (local_21Cl == 1) {
        } else {
            if (local_21Cl == 2) {
                local_130f->f98->f00 = local_130f->f9C;
                local_130f->f98->f04 = local_130f->f98->f00;
            } else if (local_21Cl == 4) {
                local_130f->f98->f00 = local_130f->fAC;
                local_130f->f98->f04 = local_130f->f98->f00;
            } else if (local_21Cl == 32) {
                local_130f->f98->f00 = local_130f->fCC;
                local_130f->f98->f04 = local_130f->f98->f00;
            } else if (local_21Cl == 8) {
                local_130f->f98->f00 = local_130f->fDC;
                local_130f->f98->f04 = local_130f->f98->f00;
            } else {
                local_130f->f98->f00 = local_130f->fBC;
                local_130f->f98->f04 = local_130f->f98->f00;
            }
            local_134f = local_130f->f98;
            *(int *)&local_234k = D_00EB2E20[local_4i].f28 >> 10;
            *(int *)&local_238k = D_00EB2E20[local_4i].f2A >> 10;
            *(int *)&local_220l = D_00EB2E20[local_4i].f2C >> 10;
            local_130f->f104 = local_234k;
            local_130f->f106 = local_238k;
            local_130f->f108 = local_220l;
            local_224k = (S_0079365D_m224 *)D_00EB2E20[local_4i].f8C;
            local_228k = D_00EB2E20[local_4i].f00;
            local_22Co = D_00EB2E20[local_4i].f04;
            local_230k = D_00EB2E20[local_4i].f08;
            local_228k >>= 12;
            local_22Co >>= 12;
            local_230k >>= 12;
            local_130f->f00 = local_228k + local_234k;
            local_208i = (float)local_130f->f00;
            local_130f->f02 = local_22Co + local_238k;
            local_204i = (float)local_130f->f02;
            local_130f->f04 = local_230k + local_220l;
            local_200i = (float)local_130f->f04;
            local_130f->f08 = local_228k - local_234k;
            local_1FCd = (float)local_130f->f08;
            local_130f->f0A = local_22Co - local_238k;
            local_1F8a = (float)local_130f->f0A;
            local_130f->f0C = local_230k - local_220l;
            local_1F4a = (float)local_130f->f0C;
            local_228k = local_224k->f00;
            local_22Co = local_224k->f02;
            local_230k = local_224k->f04;
            local_130f->f10 = local_228k + local_234k;
            local_1F0b = (float)local_130f->f10;
            local_130f->f12 = local_22Co + local_238k;
            local_1ECe = (float)local_130f->f12;
            local_130f->f14 = local_230k + local_220l;
            local_1E8a = (float)local_130f->f14;
            local_130f->f18 = local_228k - local_234k;
            local_1E4b = (float)local_130f->f18;
            local_130f->f1A = local_22Co - local_238k;
            local_1E0b = (float)local_130f->f1A;
            local_130f->f1C = local_230k - local_220l;
            local_1DCe = (float)local_130f->f1C;
            local_224k = (S_0079365D_m224 *)D_00EB2E20[local_4i].f90;
            local_228k = local_224k->f00;
            local_22Co = local_224k->f02;
            local_230k = local_224k->f04;
            local_224k = (S_0079365D_m224 *)D_00EB2E20[local_4i].f94;
            local_130f->f20 = local_228k + local_234k;
            local_1D8o = (float)local_130f->f20;
            local_130f->f22 = local_22Co + local_238k;
            local_1D4o = (float)local_130f->f22;
            local_130f->f24 = local_230k + local_220l;
            local_1D0o = (float)local_130f->f24;
            local_130f->f28 = local_228k - local_234k;
            local_1CCb = (float)local_130f->f28;
            local_130f->f2A = local_22Co - local_238k;
            local_1C8o = (float)local_130f->f2A;
            local_130f->f2C = local_230k - local_220l;
            local_1C4o = (float)local_130f->f2C;
            local_228k = local_224k->f00;
            local_22Co = local_224k->f02;
            local_230k = local_224k->f04;
            local_130f->f30 = local_228k + local_234k;
            local_1C0o = (float)local_130f->f30;
            local_130f->f32 = local_22Co + local_238k;
            local_1BCb = (float)local_130f->f32;
            local_130f->f34 = local_230k + local_220l;
            local_1B8p = (float)local_130f->f34;
            local_130f->f38 = local_228k - local_234k;
            local_1B4p = (float)local_130f->f38;
            local_130f->f3A = local_22Co - local_238k;
            local_1B0a = (float)local_130f->f3A;
            local_130f->f3C = local_230k - local_220l;
            local_1ACd = (float)local_130f->f3C;
            local_240k = (S_0079365D_m240 *)D_00EB2E20[local_4i].f98;
            local_244j = local_240k->f00;
            local_248 = local_240k->f02;
            local_24Cm = local_240k->f04;
            *(int *)&local_250j = local_130f->f104;
            *(int *)&local_254 = local_130f->f106;
            *(int *)&local_23Cn = local_130f->f108;
            local_240k = (S_0079365D_m240 *)D_00EB2E20[local_4i].f9C;
            local_130f->f40 = local_244j + local_250j;
            local_1A8p = (float)local_130f->f40;
            local_130f->f42 = local_248 + local_254;
            local_1A4a = (float)local_130f->f42;
            local_130f->f44 = local_24Cm + local_23Cn;
            local_1A0 = (float)local_130f->f44;
            local_130f->f48 = local_244j - local_250j;
            local_19Cj = (float)local_130f->f48;
            local_130f->f4A = local_248 - local_254;
            local_198f = (float)local_130f->f4A;
            local_130f->f4C = local_24Cm - local_23Cn;
            local_194d = (float)local_130f->f4C;
            local_244j = local_240k->f00;
            local_248 = local_240k->f02;
            local_24Cm = local_240k->f04;
            local_130f->f50 = local_244j + local_250j;
            local_190d = (float)local_130f->f50;
            local_130f->f52 = local_248 + local_254;
            local_18Cg = (float)local_130f->f52;
            local_130f->f54 = local_24Cm + local_23Cn;
            local_188d = (float)local_130f->f54;
            local_130f->f58 = local_244j - local_250j;
            local_184d = (float)local_130f->f58;
            local_130f->f5A = local_248 - local_254;
            local_180d = (float)local_130f->f5A;
            local_130f->f5C = local_24Cm - local_23Cn;
            local_17Cg = (float)local_130f->f5C;
            func_0066C8B0((int)local_178d, (int)&local_208i, (int)&local_C4h);
            if (local_B8h > 0.0) {
                func_0066C8B0((int)local_178d, (int)&local_1FCd, (int)&local_B4h);
                if (local_A8i > 0.0) {
                    func_0066C8B0((int)local_178d, (int)&local_1F0b, (int)&local_A4i);
                    if (local_98o > 0.0) {
                        local_E4j = 1;
                        func_0066C8B0((int)local_178d, (int)&local_1E4b, (int)&local_94o);
                        if (local_88l > 0.0) {
                            local_E0j = 1;
                            local_138e = 1.0f / local_B8h;
                            local_C4h *= local_138e;
                            local_C0h *= local_138e;
                            local_BCk *= local_138e;
                            local_138e = 1.0f / local_A8i;
                            local_B4h *= local_138e;
                            local_B0h *= local_138e;
                            local_ACl *= local_138e;
                            local_138e = 1.0f / local_98o;
                            local_A4i *= local_138e;
                            local_A0 *= local_138e;
                            local_9Cb *= local_138e;
                            local_138e = 1.0f / local_88l;
                            local_94o *= local_138e;
                            local_90o *= local_138e;
                            local_8Co *= local_138e;
                            if (func_0066DC3B(1, D_00EB2E18)) {
                                local_258i = (S_0079365D_m298 *)D_00EB2E18->f70;
                                local_258i->f00 = *(int *)&local_C4h;
                                local_258i->f04 = *(int *)&local_C0h;
                                local_258i->f08 = *(int *)&local_BCk;
                                local_258i->f0C = *(int *)&local_B8h;
                                local_258i->f10 = local_134f->f00;
                                local_25Cm = (S_0079365D_m25C *)((int)D_00EB2E18->f70 + 32);
                                local_25Cm->f00 = *(int *)&local_B4h;
                                local_25Cm->f04 = *(int *)&local_B0h;
                                local_25Cm->f08 = *(int *)&local_ACl;
                                local_25Cm->f0C = *(int *)&local_A8i;
                                local_25Cm->f10 = local_134f->f00;
                                local_260 = (S_0079365D_m260 *)((int)D_00EB2E18->f70 + 64);
                                local_260->f00 = *(int *)&local_A4i;
                                local_260->f04 = *(int *)&local_A0;
                                local_260->f08 = *(int *)&local_9Cb;
                                local_260->f0C = *(int *)&local_98o;
                                local_260->f10 = local_134f->f04;
                                local_264l = (S_0079365D_m264 *)((int)D_00EB2E18->f70 + 96);
                                local_264l->f00 = *(int *)&local_94o;
                                local_264l->f04 = *(int *)&local_90o;
                                local_264l->f08 = *(int *)&local_8Co;
                                local_264l->f0C = *(int *)&local_88l;
                                local_264l->f10 = local_134f->f04;
                            }
                        }
                    }
                }
            }
            func_0066C8B0((int)local_178d, (int)&local_1D8o, (int)&local_84l);
            if (local_78l > 0.0) {
                local_DCm = 1;
                func_0066C8B0((int)local_178d, (int)&local_1CCb, (int)&local_74m);
                if (local_68n > 0.0) {
                    local_D8j = 1;
                    if (local_E4j && local_E0j) {
                        local_138e = 1.0f / local_78l;
                        local_84l *= local_138e;
                        local_80m *= local_138e;
                        local_7Cp *= local_138e;
                        local_138e = 1.0f / local_68n;
                        local_74m *= local_138e;
                        local_70m *= local_138e;
                        local_6Cp *= local_138e;
                        if (func_0066DC3B(1, D_00EB2E18)) {
                            local_268l = (S_0079365D_m298 *)D_00EB2E18->f70;
                            local_268l->f00 = *(int *)&local_A4i;
                            local_268l->f04 = *(int *)&local_A0;
                            local_268l->f08 = *(int *)&local_9Cb;
                            local_268l->f0C = *(int *)&local_98o;
                            local_268l->f10 = local_134f->f04;
                            local_26C = (S_0079365D_m26C *)((int)D_00EB2E18->f70 + 32);
                            local_26C->f00 = *(int *)&local_94o;
                            local_26C->f04 = *(int *)&local_90o;
                            local_26C->f08 = *(int *)&local_8Co;
                            local_26C->f0C = *(int *)&local_88l;
                            local_26C->f10 = local_134f->f04;
                            local_270l = (S_0079365D_m270 *)((int)D_00EB2E18->f70 + 64);
                            local_270l->f00 = *(int *)&local_84l;
                            local_270l->f04 = *(int *)&local_80m;
                            local_270l->f08 = *(int *)&local_7Cp;
                            local_270l->f0C = *(int *)&local_78l;
                            local_270l->f10 = local_134f->f08;
                            local_274l = (S_0079365D_m274 *)((int)D_00EB2E18->f70 + 96);
                            local_274l->f00 = *(int *)&local_74m;
                            local_274l->f04 = *(int *)&local_70m;
                            local_274l->f08 = *(int *)&local_6Cp;
                            local_274l->f0C = *(int *)&local_68n;
                            local_274l->f10 = local_134f->f08;
                        }
                    }
                }
            }
            func_0066C8B0((int)local_178d, (int)&local_1C0o, (int)&local_64n);
            if (local_58n > 0.0) {
                local_D4j = 1;
                func_0066C8B0((int)local_178d, (int)&local_1B4p, (int)&local_54n);
                if (local_48 > 0.0) {
                    local_D0h = 1;
                    if (local_DCm && local_D8j) {
                        local_138e = 1.0f / local_58n;
                        local_64n *= local_138e;
                        local_60n *= local_138e;
                        local_5C *= local_138e;
                        local_138e = 1.0f / local_48;
                        local_54n *= local_138e;
                        local_50n *= local_138e;
                        local_4Ca *= local_138e;
                        if (func_0066DC3B(1, D_00EB2E18)) {
                            local_278l = (S_0079365D_m298 *)D_00EB2E18->f70;
                            local_278l->f00 = *(int *)&local_84l;
                            local_278l->f04 = *(int *)&local_80m;
                            local_278l->f08 = *(int *)&local_7Cp;
                            local_278l->f0C = *(int *)&local_78l;
                            local_278l->f10 = local_134f->f08;
                            local_27Co = (S_0079365D_m27C *)((int)D_00EB2E18->f70 + 32);
                            local_27Co->f00 = *(int *)&local_74m;
                            local_27Co->f04 = *(int *)&local_70m;
                            local_27Co->f08 = *(int *)&local_6Cp;
                            local_27Co->f0C = *(int *)&local_68n;
                            local_27Co->f10 = local_134f->f08;
                            local_280l = (S_0079365D_m280 *)((int)D_00EB2E18->f70 + 64);
                            local_280l->f00 = *(int *)&local_64n;
                            local_280l->f04 = *(int *)&local_60n;
                            local_280l->f08 = *(int *)&local_5C;
                            local_280l->f0C = *(int *)&local_58n;
                            local_280l->f10 = local_134f->f0C;
                            local_284l = (S_0079365D_m284 *)((int)D_00EB2E18->f70 + 96);
                            local_284l->f00 = *(int *)&local_54n;
                            local_284l->f04 = *(int *)&local_50n;
                            local_284l->f08 = *(int *)&local_4Ca;
                            local_284l->f0C = *(int *)&local_48;
                            local_284l->f10 = local_134f->f0C;
                        }
                    }
                }
            }
            func_0066C8B0((int)local_178d, (int)&local_1A8p, (int)&local_44k);
            if (local_38k > 0.0) {
                local_CCk = 1;
                func_0066C8B0((int)local_178d, (int)&local_19Cj, (int)&local_34l);
                if (local_28l > 0.0) {
                    local_C8g = 1;
                    if (local_D4j && local_D0h) {
                        local_138e = 1.0f / local_38k;
                        local_44k *= local_138e;
                        local_40l *= local_138e;
                        local_3Co *= local_138e;
                        local_138e = 1.0f / local_28l;
                        local_34l *= local_138e;
                        local_30l *= local_138e;
                        local_2Co *= local_138e;
                        if (func_0066DC3B(1, D_00EB2E18)) {
                            local_288k = (S_0079365D_m298 *)D_00EB2E18->f70;
                            local_288k->f00 = *(int *)&local_64n;
                            local_288k->f04 = *(int *)&local_60n;
                            local_288k->f08 = *(int *)&local_5C;
                            local_288k->f0C = *(int *)&local_58n;
                            local_288k->f10 = local_134f->f0C;
                            local_28Cn = (S_0079365D_m28C *)((int)D_00EB2E18->f70 + 32);
                            local_28Cn->f00 = *(int *)&local_54n;
                            local_28Cn->f04 = *(int *)&local_50n;
                            local_28Cn->f08 = *(int *)&local_4Ca;
                            local_28Cn->f0C = *(int *)&local_48;
                            local_28Cn->f10 = local_134f->f0C;
                            local_290k = (S_0079365D_m290 *)((int)D_00EB2E18->f70 + 64);
                            local_290k->f00 = *(int *)&local_44k;
                            local_290k->f04 = *(int *)&local_40l;
                            local_290k->f08 = *(int *)&local_3Co;
                            local_290k->f0C = *(int *)&local_38k;
                            local_290k->f10 = local_134f->f10;
                            local_294k = (S_0079365D_m294 *)((int)D_00EB2E18->f70 + 96);
                            local_294k->f00 = *(int *)&local_34l;
                            local_294k->f04 = *(int *)&local_30l;
                            local_294k->f08 = *(int *)&local_2Co;
                            local_294k->f0C = *(int *)&local_28l;
                            local_294k->f10 = local_134f->f10;
                        }
                    }
                }
            }
            func_0066C8B0((int)local_178d, (int)&local_190d, (int)&local_24m);
            if (local_18m > 0.0) {
                func_0066C8B0((int)local_178d, (int)&local_184d, (int)&local_14m);
                if (local_8i > 0.0 && (local_CCk && local_C8g)) {
                    local_138e = 1.0f / local_18m;
                    local_24m *= local_138e;
                    local_20m *= local_138e;
                    local_1Cp *= local_138e;
                    local_138e = 1.0f / local_8i;
                    local_14m *= local_138e;
                    local_10m *= local_138e;
                    local_Cl *= local_138e;
                    if (func_0066DC3B(1, D_00EB2E18)) {
                        local_298j = (S_0079365D_m298 *)D_00EB2E18->f70;
                        local_298j->f00 = *(int *)&local_44k;
                        local_298j->f04 = *(int *)&local_40l;
                        local_298j->f08 = *(int *)&local_3Co;
                        local_298j->f0C = *(int *)&local_38k;
                        local_298j->f10 = local_134f->f10;
                        local_29Cn = (S_0079365D_m29C *)((int)D_00EB2E18->f70 + 32);
                        local_29Cn->f00 = *(int *)&local_34l;
                        local_29Cn->f04 = *(int *)&local_30l;
                        local_29Cn->f08 = *(int *)&local_2Co;
                        local_29Cn->f0C = *(int *)&local_28l;
                        local_29Cn->f10 = local_134f->f10;
                        local_2A0e = (S_0079365D_m2A0 *)((int)D_00EB2E18->f70 + 64);
                        local_2A0e->f00 = *(int *)&local_24m;
                        local_2A0e->f04 = *(int *)&local_20m;
                        local_2A0e->f08 = *(int *)&local_1Cp;
                        local_2A0e->f0C = *(int *)&local_18m;
                        local_2A0e->f10 = local_134f->f14;
                        local_2A4e = (S_0079365D_m2A4 *)((int)D_00EB2E18->f70 + 96);
                        local_2A4e->f00 = *(int *)&local_14m;
                        local_2A4e->f04 = *(int *)&local_10m;
                        local_2A4e->f08 = *(int *)&local_Cl;
                        local_2A4e->f0C = *(int *)&local_8i;
                        local_2A4e->f10 = local_134f->f14;
                    }
                }
            }
        }
    } while ((++local_4i) < 32);
}

/* @draft 0x00795051 ff7 func_00795051 */
void func_00795051(void)
{
    u32 local_4i;

    for (local_4i = 0; local_4i < 32; local_4i++) {
        D_00EB2E20[local_4i].f00 = 0;
        D_00EB2E20[local_4i].f04 = 0;
        D_00EB2E20[local_4i].f08 = 0;
        D_00EB2E20[local_4i].f10 = 0;
        D_00EB2E20[local_4i].f14 = 0;
        D_00EB2E20[local_4i].f18 = 0;
        D_00EB2E20[local_4i].f20 = 0;
        D_00EB2E20[local_4i].f22 = 0;
        D_00EB2E20[local_4i].f24 = 0;
        D_00EB2E20[local_4i].f38 = 0;
        D_00EB2E20[local_4i].f3A = 0;
        D_00EB2E20[local_4i].f3C = 0x1000;
        D_00EB2E20[local_4i].f40 = 0;
        D_00EB2E20[local_4i].f42 = 0;
        D_00EB2E20[local_4i].f44 = 0;
        D_00EB2E20[local_4i].f48 = 0;
        D_00EB2E20[local_4i].f4A = 0;
        D_00EB2E20[local_4i].f4C = 0x1000;
        D_00EB2E20[local_4i].f64 = 0;
        D_00EB2E20[local_4i].f68 = 0x1000;
        D_00EB2E20[local_4i].f70 = 0;
        D_00EB2E20[local_4i].f74 = 48;
        D_00EB2E20[local_4i].f78 = 32;
        D_00EB2E20[local_4i].f7C = 1;
        D_00EB2E20[local_4i].f80 = 0;
        D_00EB2E20[local_4i].f84 = 0;
    }
    for (local_4i = 0; local_4i < 16; local_4i++) {
        D_00EB2E20[local_4i].f6C = D_00979BD0;
    }
    for (local_4i = 16; local_4i < 32; local_4i++) {
        D_00EB2E20[local_4i].f6C = D_00979BDC;
    }
    D_00EB9088 = 0;
}

/* WHAT IT DOES: Fires one of the player's torpedoes at the enemy he has locked.
 * HOW: Needs a loaded tube of the four and a free record of the first 16, and
 *      takes the first enemy whose alert level is the highest. The torpedo
 *      starts beside the player's submarine, on the other side for odd tubes,
 *      with the player's angles and speed, or half the stage's torpedo speed
 *      where that is more. The tube is then empty, and the sound is played.
 * Entry: nothing. Exit: nothing; one record of the torpedoes is filled. */
/* @implements 0x007952C4 ff7 func_007952C4 */
void func_007952C4(void)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    S_007952C4_mC *local_Ci;
    int local_8h;
    int local_4i;

    local_4i = 0;
    do {
        if (D_00978AA4[local_4i] == 0x20000) {
            break;
        }
        local_4i++;
    } while (local_4i < 4);
    if (local_4i >= 4) {
        return;
    }
    local_8h = local_4i;
    local_4i = 0;
    do {
        if (D_00EB2E20[local_4i].f7C == 1) {
            break;
        }
        local_4i++;
    } while (local_4i < 16);
    if (local_4i >= 16) {
        return;
    }
    local_Ci = (S_007952C4_mC *)D_0097B868;
    do {
        if (!(local_Ci->f38 & 0x800)) {
        } else {
            local_14b = D_00978A14 * D_00978BA0;
            local_18e = D_00978A16 * D_00978BA0;
            local_10 = D_00978A18 * D_00978BA0;
            if (local_8h & 1) {
                local_14b = -local_14b;
                local_18e = -local_18e;
                local_10 = -local_10;
            }
            local_14b += D_00978A1C * D_00978BA4;
            local_18e += D_00978A1E * D_00978BA4;
            local_10 += D_00978A20 * D_00978BA4;
            local_14b += D_009789F8;
            local_18e += D_009789FC;
            local_10 += D_00978A00;
            D_00EB2E20[local_4i].f00 = local_14b;
            D_00EB2E20[local_4i].f04 = local_18e;
            D_00EB2E20[local_4i].f08 = local_10;
            *(s16 *)((char *)D_00EB2E20 + local_4i * 200 + 160) = local_14b >> 12;
            *(s16 *)((char *)D_00EB2E20 + local_4i * 200 + 162) = local_18e >> 12;
            *(s16 *)((char *)D_00EB2E20 + local_4i * 200 + 164) = local_10 >> 12;
            D_00EB2E20[local_4i].f10 = local_Ci->f00;
            D_00EB2E20[local_4i].f14 = local_Ci->f04;
            D_00EB2E20[local_4i].f18 = local_Ci->f08;
            D_00EB2E20[local_4i].f20 = D_00978A0C;
            D_00EB2E20[local_4i].f22 = D_00978A0E;
            D_00EB2E20[local_4i].f24 = D_00978A10;
            local_1Cj = D_00978A9C;
            if (local_1Cj <= D_00979BD0 / 2) {
                local_1Cj = D_00979BD0 / 2;
            }
            D_00EB2E20[local_4i].f70 = local_1Cj;
            D_00EB2E20[local_4i].f74 = 48;
            D_00EB2E20[local_4i].f7C = 2;
            D_00EB2E20[local_4i].f84 = (int)local_Ci;
            D_00978AA4[local_8h] = 0;
            D_00EB2E20[local_4i].f88 = D_00978BA8;
            D_00EB2E20[local_4i].f8C = local_4i * 200 + (int)&D_00EB2E20[0].fA0;
            D_00EB2E20[local_4i].f90 = local_4i * 200 + (int)&D_00EB2E20[0].fA8;
            D_00EB2E20[local_4i].f94 = local_4i * 200 + (int)&D_00EB2E20[0].fB0;
            D_00EB2E20[local_4i].f98 = local_4i * 200 + (int)&D_00EB2E20[0].fB8;
            D_00EB2E20[local_4i].f9C = local_4i * 200 + (int)&D_00EB2E20[0].fC0;
            local_20i = D_00EB2E20[local_4i].fA0;
            local_24k = D_00EB2E20[local_4i].fA4;
            D_00EB2E20[local_4i].fA8 = local_20i;
            D_00EB2E20[local_4i].fAC = local_24k;
            D_00EB2E20[local_4i].fB0 = local_20i;
            D_00EB2E20[local_4i].fB4 = local_24k;
            D_00EB2E20[local_4i].fB8 = local_20i;
            D_00EB2E20[local_4i].fBC = local_24k;
            D_00EB2E20[local_4i].fC0 = local_20i;
            D_00EB2E20[local_4i].fC4 = local_24k;
            func_00736F40(43, 64, 466, 0, 0, 0, 0, 0, 0);
            break;
        }
    } while ((u32)(*(int *)&local_Ci += 112) < (u32)D_0097BDA8);
}

/* @draft 0x0079571B ff7 func_0079571B */
void func_0079571B(S_0040AA70_m8 *arg0)
{
    func_00660965(1, arg0);
    func_0066070A(14, 1, arg0);
    func_0066E00A(D_00EB2E18, arg0);
    func_0066070A(14, 0, arg0);
    func_00660965(0, arg0);
}
