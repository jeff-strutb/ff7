#include "game.h"

/* @todo 0x006B2510 ff7 func_006B2510: fistp dword ptr [ebp - 4] */

/* @todo 0x006B2527 ff7 func_006B2527: esp read before it is set */

/* @todo 0x006B25CC ff7 func_006B25CC: esp read before it is set */

/* @todo 0x006B266C ff7 func_006B266C: esp read before it is set */

/* @todo 0x006B2746 ff7 func_006B2746: esp read before it is set */

/* @todo 0x006B281B ff7 func_006B281B: esp read before it is set */

/* @todo 0x006B28DC ff7 func_006B28DC: esp read before it is set */

/* @todo 0x006B2998 ff7 func_006B2998: esp read before it is set */

/* @todo 0x006B2A8F ff7 func_006B2A8F: esp read before it is set */

/* @todo 0x006B2B7D ff7 func_006B2B7D: esp read before it is set */

/* @todo 0x006B2C48 ff7 func_006B2C48: esp read before it is set */

/* @todo 0x006B2D0E ff7 func_006B2D0E: esp read before it is set */

/* @todo 0x006B2E0F ff7 func_006B2E0F: esp read before it is set */

/* @todo 0x006B2F0B ff7 func_006B2F0B: esp read before it is set */

/* @todo 0x006B2FE4 ff7 func_006B2FE4: esp read before it is set */

/* @todo 0x006B30B8 ff7 func_006B30B8: esp read before it is set */

/* @todo 0x006B31DD ff7 func_006B31DD: esp read before it is set */

/* @todo 0x006B32FD ff7 func_006B32FD: esp read before it is set */

/* @todo 0x006B33FC ff7 func_006B33FC: esp read before it is set */

/* @todo 0x006B34F6 ff7 func_006B34F6: esp read before it is set */

/* @todo 0x006B362F ff7 func_006B362F: esp read before it is set */

/* @todo 0x006B3766 ff7 func_006B3766: adc ebx, dword ptr [esi + 0x78] */

/* @todo 0x006B37BD ff7 func_006B37BD: esp read before it is set */

/* @todo 0x006B385A ff7 func_006B385A: esp read before it is set */

/* @todo 0x006B38F2 ff7 func_006B38F2: esp read before it is set */

/* @todo 0x006B39BC ff7 func_006B39BC: esp read before it is set */

/* @draft 0x006B3A81 ff7 func_006B3A81 */
int func_006B3A81(int arg0, int arg1, int arg2, S_006B3A81_m1498 *arg3, S_0040AA70_m8 *arg4)
{
    int local_14A4j;
    int local_14A0j;
    float local_149Cb;
    S_006B3A81_m1498 *local_1498o;
    float local_1494o;
    float local_1490n;
    float local_148Ca;
    float local_1488n;
    float local_1484m;
    float local_1480m;
    int local_147Co;
    int local_1478l;
    int local_1474l;
    int local_1470l;
    float local_146Co;
    float local_1468k;
    S_006B3A81_m1464 *local_1464k;
    float local_1460k;
    float local_145Cm;
    int local_1458j;
    S_006B3A81_m1454 *local_1454;
    int local_1450i;
    int local_144Cl;
    int local_1448i;
    int local_1444h;
    int local_1440h;
    int local_143Cj;
    S_006B3A81_m1438 *local_1438g;
    int local_1434g[640];
    int local_A34d;
    int local_A30d;
    int local_A2Cg;
    int local_A28a;
    S_00680F57_m8 *local_A24a;
    int local_A20b;
    int local_A1C;
    int local_A18b;
    int local_A14o;
    S_006B3A81_m1498 *local_A10;
    int local_A0Cc;
    S_006B3A81_mA08 *local_A08p;
    int local_A04p;
    int local_A00a[640];

    local_A08p = (S_006B3A81_mA08 *)((int)arg4->f930 + 56);
    local_143Cj = (int)local_A08p + 340;
    local_1454 = local_A08p->f188;
    local_1438g = local_A08p->f18C;
    local_A0Cc = local_1438g->f0C;
    local_A24a = arg4->f944;
    local_A10 = arg3;
    local_A2Cg = 0;
    local_A30d = local_A24a->f08;
    if (arg0 & 0x400) {
    } else {
        local_A30d += 2;
    }
    if (arg0 & 0x20) {
        switch ((int)local_A24a->f20) {
        case 0:
            local_A20b = D_0090AF50[local_A30d];
            local_A2Cg = 1;
            break;
        case 1:
        case 2:
        case 3:
            local_A20b = D_0090AF60[local_A30d];
            local_A2Cg = 1;
            break;
        case 4:
            local_A20b = D_0090AF40[local_A30d];
            local_A2Cg = 1;
        }
    } else if (arg0 & 0x40) {
        switch ((int)local_A24a->f20) {
        case 0:
            break;
        case 4:
            local_A20b = D_0090AF70[local_A30d];
            local_A2Cg = 1;
        }
    } else if (arg0 & 0x80) {
        switch ((int)local_A24a->f20) {
        case 0:
            break;
        case 4:
            local_A04p = D_0090AF90[local_A30d];
            local_A2Cg = 1;
        }
    }
    if (local_A2Cg) {
        for (local_1458j = 0; local_1458j < arg1; local_1458j++) {
            local_1498o = local_A10;
            local_1464k = (S_006B3A81_m1464 *)((int)local_A10 + 96);
            local_A10 += 4;
            local_A14o = ((int (*)(int))func_006B2510)(*(int *)local_1498o);
            local_A1C = ((int (*)(int))func_006B2510)(*(int *)((char *)local_1498o + 4));
            local_1468k = local_1464k->f00 - local_1498o->f00;
            local_1460k = local_1464k->f04 - local_1498o->f04;
            local_A18b = ((int (*)(int))func_006B2510)(*(int *)&local_1468k);
            local_A28a = ((int (*)(int))func_006B2510)(*(int *)&local_1460k);
            if (local_A18b > 0 && local_A28a > 0) {
                local_A34d = func_006B53E0(local_A14o, local_A1C, local_A18b, local_A28a, (S_006B53E0_18 *)(int)&local_1450i, arg4);
                switch (local_A34d) {
                case 0:
                    if (arg0 & 0x80) {
                        local_1454->f1C = local_A14o;
                        local_1454->f0C = local_A1C;
                        local_149Cb = local_1498o->f08 * local_1438g->f38;
                        func_006B1DE4(*(int *)&local_149Cb, (int)&local_147Co);
                        local_1454->f144 = local_1478l + local_1438g->f4C;
                        local_1488n = local_1498o->f18 * local_1438g->f3C;
                        local_1480m = local_1498o->f1C * local_1438g->f40;
                        local_1484m = local_1464k->f18 * local_1438g->f3C;
                        local_145Cm = local_1464k->f1C * local_1438g->f40;
                        local_1490n = local_1484m - local_1488n;
                        local_146Co = local_145Cm - local_1480m;
                        local_148Ca = local_1490n / (float)local_A18b;
                        local_1494o = local_146Co / (float)local_A28a;
                        func_006B1DE4(*(int *)&local_1488n, (int)local_1454 + 108);
                        func_006B1DE4(*(int *)&local_1480m, (int)local_1454 + 124);
                        func_006B1DE4(*(int *)&local_148Ca, (int)local_1454 + 116);
                        func_006B1DE4(*(int *)&local_1494o, (int)local_1454 + 132);
                        func_006B3766(local_A18b, local_A28a, (int)local_1434g, (int)local_A00a, (int)local_1454);
                        ((int (*)(int, int, int, int, int))local_A04p)(local_A18b, local_A28a, (int)local_1434g, (int)local_A00a, (int)local_1454);
                    } else {
                        local_1454->f1C = local_A14o;
                        local_1454->f0C = local_A1C;
                        local_1470l = func_006B2510(local_1498o->f18 * local_1438g->f3C);
                        local_1474l = func_006B2510(local_1498o->f1C * local_1438g->f40);
                        local_1454->f70 = local_1470l;
                        local_1454->f80 = local_1474l;
                        local_149Cb = local_1498o->f08 * local_1438g->f38;
                        func_006B1DE4(*(int *)&local_149Cb, (int)&local_147Co);
                        local_1454->f144 = local_1478l + local_1438g->f4C;
                        ((int (*)(int, int, int, int))local_A20b)(local_A18b, local_A28a, local_1438g->f44, (int)local_1454);
                    }
                    break;
                case 1:
                case 2:
                case 3:
                    local_14A4j = local_A18b;
                    local_14A0j = local_A28a;
                    local_A14o += local_144Cl;
                    local_A18b -= local_144Cl + local_1448i;
                    local_A1C += local_1444h;
                    local_A28a -= local_1444h + local_1440h;
                    if (local_A18b > 0 && local_A28a > 0) {
                        if (arg0 & 0x80) {
                            local_1454->f1C = local_A14o;
                            local_1454->f0C = local_A1C;
                            local_149Cb = local_1498o->f08 * local_1438g->f38;
                            func_006B1DE4(*(int *)&local_149Cb, (int)&local_147Co);
                            local_1454->f144 = local_1478l + local_1438g->f4C;
                            local_1488n = local_1498o->f18 * local_1438g->f3C;
                            local_1480m = local_1498o->f1C * local_1438g->f40;
                            local_1484m = local_1464k->f18 * local_1438g->f3C;
                            local_145Cm = local_1464k->f1C * local_1438g->f40;
                            local_1490n = local_1484m - local_1488n;
                            local_146Co = local_145Cm - local_1480m;
                            local_148Ca = local_1490n / (float)local_14A4j;
                            local_1494o = local_146Co / (float)local_14A0j;
                            local_1488n = (float)local_144Cl * local_148Ca + local_1488n;
                            local_1480m = (float)local_1444h * local_1494o + local_1480m;
                            func_006B1DE4(*(int *)&local_1488n, (int)local_1454 + 108);
                            func_006B1DE4(*(int *)&local_1480m, (int)local_1454 + 124);
                            func_006B1DE4(*(int *)&local_148Ca, (int)local_1454 + 116);
                            func_006B1DE4(*(int *)&local_1494o, (int)local_1454 + 132);
                            func_006B3766(local_A18b, local_A28a, (int)local_1434g, (int)local_A00a, (int)local_1454);
                            ((int (*)(int, int, int, int, int))local_A04p)(local_A18b, local_A28a, (int)local_1434g, (int)local_A00a, (int)local_1454);
                        } else {
                            local_1454->f1C = local_A14o;
                            local_1454->f0C = local_A1C;
                            local_1470l = func_006B2510(local_1498o->f18 * local_1438g->f3C);
                            local_1474l = func_006B2510(local_1498o->f1C * local_1438g->f40);
                            if (arg0 & 0x20) {
                                local_1454->f70 = local_1470l + local_144Cl;
                                local_1454->f80 = local_1474l + local_1444h;
                            } else {
                                local_1454->f70 = local_1470l + (local_144Cl >> 1);
                                local_1454->f80 = local_1474l + (local_1444h >> 1);
                            }
                            local_149Cb = local_1498o->f08 * local_1438g->f38;
                            func_006B1DE4(*(int *)&local_149Cb, (int)&local_147Co);
                            local_1454->f144 = local_1478l + local_1438g->f4C;
                            ((int (*)(int, int, int, int))local_A20b)(local_A18b, local_A28a, local_1438g->f44, (int)local_1454);
                        }
                    }
                }
            }
        }
    }
    return local_A2Cg;
}
