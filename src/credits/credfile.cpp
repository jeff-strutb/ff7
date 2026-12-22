#include "game.h"

/* @draft 0x0079FAA0 ff7 func_0079FAA0 */
void func_0079FAA0(void)
{
    int local_78e[28];
    int local_8;
    S_0040AA70_m8 *local_4i;

    func_0079FFE8();
    local_4i = func_00675C8B();
    func_00673D06(4, (S_00673C7E_8 *)(int)local_78e);
    func_00673D06(0, (S_00673C7E_8 *)(int)local_78e);
    local_8 |= 0x4000;
    D_00F40930 = func_00670A6F(0, 8, (S_00673C7E_8 *)(int)local_78e, 0, local_4i->f910);
}

/* @draft 0x0079FAFD ff7 func_0079FAFD */
void func_0079FAFD(void)
{
    int local_7Ck[28];
    int local_Cd;
    S_0040AA70_m8 *local_8e;
    int local_4i;

    local_8e = func_00675C8B();
    D_00F40A14 = func_0065FA29(539, 64, "C:\\FF7\\src\\Credits\\credfile.cpp", 88);
    local_4i = func_007A0708("people.bin", 0x86c0, D_00F40A14);
    if (!local_4i) {
        func_007A081A();
    }
    func_007A0615();
    func_00673D06(4, (S_00673C7E_8 *)(int)local_7Ck);
    func_00673D06(0, (S_00673C7E_8 *)(int)local_7Ck);
    local_Cd |= 0x4000;
    D_00F40930 = func_00670A6F(0, 8, (S_00673C7E_8 *)(int)local_7Ck, 0, local_8e->f910);
}

/* @draft 0x0079FB9B ff7 func_0079FB9B */
void func_0079FB9B(void)
{
    int local_4i;

    if (D_00F40A14) {
        func_0065F610((int)D_00F40A14, "C:\\FF7\\src\\Credits\\credfile.cpp", 112);
        D_00F40A14 = 0;
    }
    for (local_4i = 0; local_4i < 5; local_4i++) {
        func_00670A45((int *)((int)&D_00F409DC[0] + local_4i * 4));
    }
    func_00670A45((int *)&D_00F40930);
}

/* @draft 0x0079FC05 ff7 func_0079FC05 */
void func_0079FC05(void)
{
    int local_4i;

    if (func_00404D80() == 2) {
        for (local_4i = 0; local_4i < 6; local_4i++) {
            func_00670A45((int *)((int)&D_00F40934[0] + local_4i * 4));
        }
        for (local_4i = 0; local_4i < 16; local_4i++) {
            func_00670A45((int *)((int)&D_00F4094C[0] + local_4i * 4));
            func_00670A45((int *)((int)&D_00F4098C[0] + local_4i * 4));
        }
        func_0079FFB3();
    } else {
        for (local_4i = 0; local_4i < 6; local_4i++) {
            func_00670A45((int *)((int)&D_00F40934[0] + local_4i * 4));
        }
        for (local_4i = 0; local_4i < 16; local_4i++) {
            func_00670A45((int *)((int)&D_00F4094C[0] + local_4i * 4));
            func_00670A45((int *)((int)&D_00F4098C[0] + local_4i * 4));
        }
        func_0079FFB3();
    }
}

/* @draft 0x0079FCFD ff7 func_0079FCFD */
void func_0079FCFD(void)
{
    int local_4i;

    if (func_00404D80() == 2) {
        for (local_4i = 0; local_4i < 6; local_4i++) {
            func_00670A45((int *)((int)&D_00F40934[0] + local_4i * 4));
        }
        for (local_4i = 0; local_4i < 16; local_4i++) {
            func_00670A45((int *)((int)&D_00F4094C[0] + local_4i * 4));
            func_00670A45((int *)((int)&D_00F4098C[0] + local_4i * 4));
        }
        func_0079FFB3();
    } else {
        for (local_4i = 0; local_4i < 6; local_4i++) {
            func_00670A45((int *)((int)&D_00F40934[0] + local_4i * 4));
        }
        for (local_4i = 0; local_4i < 16; local_4i++) {
            func_00670A45((int *)((int)&D_00F4094C[0] + local_4i * 4));
            func_00670A45((int *)((int)&D_00F4098C[0] + local_4i * 4));
        }
        func_0079FFB3();
    }
    func_00670A45((int *)&D_00F40930);
}

/* @draft 0x0079FE02 ff7 func_0079FE02 */
void func_0079FE02(void)
{
    int local_84i[9];
    int local_60g;
    int unused_5Ce[7];
    int local_40g;
    int local_3Cg;
    int local_38d;
    int unused_34l[8];
    int local_14p;
    int local_10a;
    int local_Cj;
    S_0040AA70_m8 *local_8h;
    int local_4i;

    local_10a = func_00404D80();
    local_8h = func_00675C8B();
    if (local_10a == 2) {
        for (local_Cj = 0; local_Cj < 4; local_Cj++) {
            func_00670A45((int *)((int)&D_00F409CC[0] + local_Cj * 4));
        }
    } else {
        for (local_Cj = 0; local_Cj < 4; local_Cj++) {
            func_00670A45((int *)((int)&D_00F409CC[0] + local_Cj * 4));
        }
    }
    local_4i = func_00673C50();
    func_00673C5A(0);
    func_00673D06(4, (S_00673C7E_8 *)(int)local_84i);
    local_40g = 1;
    local_3Cg = 15;
    local_38d = 0;
    local_60g = (int)D_00F40B78;
    local_84i[0] |= 0x10;
    local_14p |= 0x20;
    local_14p |= 0x400;
    if (local_10a == 2) {
        func_00673D79(0, (S_00673C7E_8 *)(int)local_84i);
        for (local_Cj = 0; local_Cj < 4; local_Cj++) {
            D_00F409CC[local_Cj] = (int)func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_84i, (char *)D_0098DD88[local_Cj], local_8h->f910);
        }
    } else {
        func_00673D79(0, (S_00673C7E_8 *)(int)local_84i);
        D_00F409CC[0] = (int)func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_84i, (char *)D_0098DDE0, local_8h->f910);
        for (local_Cj = 1; local_Cj < 4; local_Cj++) {
            D_00F409CC[local_Cj] = 0;
        }
    }
    func_00673C5A(local_4i);
}

/* @draft 0x0079FFB3 ff7 func_0079FFB3 */
void func_0079FFB3(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 4; local_4i++) {
        func_00670A45((int *)((int)&D_00F409CC[0] + local_4i * 4));
    }
}

/* @draft 0x0079FFE8 ff7 func_0079FFE8 */
void func_0079FFE8(void)
{
    int local_84i[9];
    int local_60g;
    int unused_5Ce[7];
    int local_40f;
    int local_3Cg;
    int local_38d;
    int local_34b;
    int unused_30m[7];
    int local_14a;
    int local_10n;
    int local_Cj;
    S_0040AA70_m8 *local_8h;
    int local_4i;

    local_10n = func_00404D80();
    local_8h = func_00675C8B();
    if (local_10n == 2) {
        for (local_Cj = 0; local_Cj < 6; local_Cj++) {
            func_00670A45((int *)((int)&D_00F40934[0] + local_Cj * 4));
        }
        for (local_Cj = 0; local_Cj < 16; local_Cj++) {
            func_00670A45((int *)((int)&D_00F4094C[0] + local_Cj * 4));
            func_00670A45((int *)((int)&D_00F4098C[0] + local_Cj * 4));
        }
    } else {
        for (local_Cj = 0; local_Cj < 6; local_Cj++) {
            func_00670A45((int *)((int)&D_00F40934[0] + local_Cj * 4));
        }
        for (local_Cj = 0; local_Cj < 16; local_Cj++) {
            func_00670A45((int *)((int)&D_00F4094C[0] + local_Cj * 4));
            func_00670A45((int *)((int)&D_00F4098C[0] + local_Cj * 4));
        }
    }
    local_4i = func_00673C50();
    func_00673C5A(0);
    func_00673D06(4, (S_00673C7E_8 *)(int)local_84i);
    local_40f = 1;
    local_3Cg = 15;
    local_38d = 0;
    local_60g = (int)D_00F40B7C;
    local_84i[0] |= 0x10;
    local_34b |= 1;
    local_14a |= 0x20;
    local_14a |= 0x400;
    if (local_10n == 2) {
        func_00673D79(4, (S_00673C7E_8 *)(int)local_84i);
        for (local_Cj = 0; local_Cj < 6; local_Cj++) {
            D_00F40934[local_Cj] = (int)func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_84i, (char *)D_0098DD70[local_Cj], local_8h->f910);
        }
        for (local_Cj = 0; local_Cj < 16; local_Cj++) {
            func_00673D79(1, (S_00673C7E_8 *)(int)local_84i);
            D_00F4094C[local_Cj] = (int)func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_84i, (char *)D_0098DD98[local_Cj], local_8h->f910);
            func_00673D79(0, (S_00673C7E_8 *)(int)local_84i);
            D_00F4098C[local_Cj] = (int)func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_84i, (char *)D_0098DD98[local_Cj], local_8h->f910);
        }
    } else {
        func_00673D79(4, (S_00673C7E_8 *)(int)local_84i);
        for (local_Cj = 0; local_Cj < 2; local_Cj++) {
            D_00F40934[local_Cj] = (int)func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_84i, (char *)D_0098DDD8[local_Cj], local_8h->f910);
        }
        for (local_Cj = 0; local_Cj < 8; local_Cj++) {
            func_00673D79(1, (S_00673C7E_8 *)(int)local_84i);
            D_00F4094C[local_Cj] = (int)func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_84i, (char *)D_0098DDE8[local_Cj], local_8h->f910);
            func_00673D79(0, (S_00673C7E_8 *)(int)local_84i);
            D_00F4098C[local_Cj] = (int)func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_84i, (char *)D_0098DDE8[local_Cj], local_8h->f910);
        }
        for (local_Cj = 2; local_Cj < 6; local_Cj++) {
            D_00F40934[local_Cj] = 0;
        }
        for (local_Cj = 8; local_Cj < 16; local_Cj++) {
            D_00F4094C[local_Cj] = 0;
            D_00F4098C[local_Cj] = 0;
        }
    }
    func_00673C5A(local_4i);
}

/* @draft 0x007A03D0 ff7 func_007A03D0 */
void func_007A03D0(void)
{
    int local_4i;

    D_00F40930 = 0;
    D_00F40A14 = 0;
    for (local_4i = 0; local_4i < 6; local_4i++) {
        D_00F40934[local_4i] = 0;
    }
    for (local_4i = 0; local_4i < 16; local_4i++) {
        D_00F4094C[local_4i] = 0;
        D_00F4098C[local_4i] = 0;
    }
    for (local_4i = 0; local_4i < 4; local_4i++) {
        D_00F409CC[local_4i] = 0;
        D_00F409DC[local_4i] = 0;
    }
    D_00F409EC = 0;
    D_00F409FC = 0;
    D_00F409F8 = D_00F409FC;
    D_00F409F0 = D_00F409F8;
    D_00F409F4 = 0;
    D_00F40A1C = 1;
    D_00F40A20 = 0;
    D_00F40A24 = D_00F40A20;
    D_00F40A28 = 0;
    D_00F40A38 = D_00F40A28;
    D_00F40A34 = 0;
    D_00F40A2C = D_00F40A34;
    D_00F40A30 = D_00F40A2C;
}

/* @draft 0x007A050A ff7 func_007A050A */
void func_007A050A(void)
{
    D_00F40A28 = 0;
    D_00F40A2C = 0;
    D_00F40A30 = D_00F40A2C;
    D_00F40A3C = 1;
    *(int *)&D_00F40A70 = 0;
    D_00F40A74 = 0x404e8000;
    D_00F40A38 = 1;
}

/* @draft 0x007A0555 ff7 func_007A0555 */
void func_007A0555(void)
{
    D_00F40A38 = 1;
    D_00F40A28 = 0;
    D_00F40A2C = 0;
    D_00F40A30 = D_00F40A2C;
    D_00F40A34 = 1;
    D_00F40A3C = 1;
    *(int *)&D_00F40A70 = 0;
    D_00F40A74 = 0x40438000;
}

/* @draft 0x007A05AA ff7 func_007A05AA */
void func_007A05AA(int arg0)
{
    S_0040AA70_m8 *local_8a;
    int local_4i;

    local_8a = func_00675C8B();
    if (arg0 < 0 || arg0 > 3) {
        arg0 = 1;
    }
    local_4i = D_0098DE20[arg0];
    sprintf((int)D_00F40A78, (int)"%s%s", (int)D_00991D4C, local_4i);
    func_00416A95((int)D_00F40A78, 0, local_8a->f74, local_8a->f78);
}

/* @draft 0x007A0615 ff7 func_007A0615 */
void func_007A0615(void)
{
    int local_80j[9];
    int local_5Cj;
    int unused_58a[7];
    int local_3C;
    int local_38d;
    int local_34b;
    int unused_30l[8];
    int local_10a;
    int local_Cj;
    S_0040AA70_m8 *local_8h;
    int local_4i;

    local_8h = func_00675C8B();
    for (local_Cj = 0; local_Cj < 5; local_Cj++) {
        func_00670A45((int *)((int)&D_00F409DC[0] + local_Cj * 4));
    }
    local_4i = func_00673C50();
    func_00673C5A(0);
    func_00673D06(4, (S_00673C7E_8 *)(int)local_80j);
    local_3C = 1;
    local_38d = 15;
    local_34b = 0;
    local_5Cj = (int)D_00F40B80;
    local_10a |= 0x20;
    local_10a |= 0x400;
    func_00673D79(4, (S_00673C7E_8 *)(int)local_80j);
    for (local_Cj = 0; local_Cj < 5; local_Cj++) {
        D_00F409DC[local_Cj] = (int)func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80j, (char *)D_0098DE08[local_Cj], local_8h->f910);
    }
    func_00673C5A(local_4i);
}

/* @draft 0x007A0708 ff7 func_007A0708 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_007A0708(char *arg0, int arg1, S_00428FFC_mC *arg2)
{
    int local_308k;
    int local_304[64];
    int local_204f[64];
    S_00428FFC_mC *local_104b;
    int local_100a[64];

    _splitpath((int)arg0, (int)&local_308k, (int)local_304, (int)local_100a, (int)local_204f);
    strcat((char *)(int)local_100a, (char *)(int)local_204f);
    local_104b = func_006750F2((char *)(int)local_100a, 15);
    if (local_104b) {
        func_00675A5E(local_104b, 15, (int)arg2, arg1);
        return 0;
    }
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x007A07BA ff7 func_007A07BA */
void func_007A07BA(S_007A07BA_8 *arg0)
{
    arg0->f00 = 0;
    arg0->f04 = 1;
    arg0->f08 = -1;
    arg0->f3C = 0x7fff;
    arg0->f0C = 4;
    arg0->f0D = 17;
    arg0->f0E = 17;
    arg0->f0F = 14;
    arg0->f10 = 17;
    arg0->f11 = 127;
    arg0->f3C = 80;
}

/* @draft 0x007A081A ff7 func_007A081A */
void func_007A081A(void)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    local_Cf = func_00404D80() != 2;
    for (local_10d = 0; local_10d < 539; local_10d++) {
        local_4i = *(int *)((char *)D_00F40A14 + local_10d * 64);
        if (local_4i < 0 || local_4i > 5) {
            func_007A07BA((S_007A07BA_8 *)((int)D_00F40A14 + local_10d * 64));
        }
        local_14i = local_4i / 3 + local_Cf;
        local_8f = func_0079E300((s8 *)((int)D_00F40A14 + local_10d * 64 + 12), local_14i);
        *(int *)((char *)D_00F40A14 + local_10d * 64 + 8) = D_00F40A08 - local_8f >> 1;
        *(int *)((char *)D_00F40A14 + local_10d * 64 + 60) >>= local_Cf;
    }
}
