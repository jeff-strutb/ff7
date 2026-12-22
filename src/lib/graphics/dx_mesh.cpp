#include "game.h"

/* @draft 0x006AB580 ff7 func_006AB580 */
void func_006AB580(int arg0, int *arg1, int arg2)
{
    int local_4i;

    do {
        local_4i = ((Com29_5 *)arg1)->m29(4, 3, arg0, 3, 8);
        switch (local_4i) {
        case 0:
            break;
        case -0x7789fde4:
            break;
        default:
            func_006646C9(local_4i, "C:\\lib\\src\\graphics\\dx_mesh.cpp", 43);
            local_4i = 0;
        }
    } while (local_4i);
}

/* @draft 0x006AB5E0 ff7 func_006AB5E0 */
void func_006AB5E0(S_00428FFC_mC *arg0, int *arg1, S_0040AA70_m8 *arg2)
{
    int local_4i;

    do {
        local_4i = ((Com30_7 *)arg1)->m30(*(int *)((char *)arg0 + 8), 3, *(int *)((char *)arg0 + 16), *(int *)((char *)arg0 + 20), *(int *)((char *)arg0 + 24), *(int *)((char *)arg0 + 28), 8);
        switch (local_4i) {
        case 0:
            break;
        case -0x7789fde4:
            func_006A00DC(1, (int)arg2);
            break;
        default:
            func_006646C9(local_4i, "C:\\lib\\src\\graphics\\dx_mesh.cpp", 88);
            local_4i = 0;
        }
    } while (local_4i);
}

/* @draft 0x006AB669 ff7 func_006AB669 */
void func_006AB669(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1, S_0068173D_8 *arg2, int arg3, S_00428FFC_mC *arg4, S_006AB669_1C *arg5, S_0040AA70_m8 *arg6)
{
    float local_1A0f;
    float local_19Co;
    float local_198k;
    float local_194l;
    float local_190m;
    float local_18Cp;
    S_006AB669_m188 *local_188m;
    S_00428FFC_mC *local_184m;
    float local_180j;
    float local_17Cm;
    float local_178j;
    float local_174j;
    float local_170j;
    float local_16Co;
    float local_168k;
    S_006AB669_m164 *local_164k;
    float local_160l;
    float local_15Cl;
    float local_158h;
    S_006AB669_m154 *local_154i;
    S_006AB669_m150 *local_150i;
    float local_14Cl;
    float local_148j;
    float local_144j;
    S_006AB669_m140 *local_140j;
    S_006AB669_m13C *local_13Cm;
    float local_138;
    float local_134g;
    float local_130g;
    float local_12Ck;
    float local_128g;
    float local_124h;
    u16 *local_120i;
    S_006AB669_m11C *local_11Cl;
    int local_118h;
    S_006AB669_m114 *local_114f;
    S_006AB669_m110 *local_110f;
    int local_10Ci;
    S_006AB669_m108 *local_108f;
    int local_104g[4];
    int local_F4j;
    int local_F0j[4];
    int local_E0j[4];
    S_006AB669_mD0 *local_D0k;
    S_006AB669_mCC *local_CCk;
    int local_C8g[4];
    int local_B8h;
    int unused_B4d;
    int local_B0i;
    int local_ACl;
    int local_A8i[4];
    int local_98o;
    int unused_94;
    int local_90l;
    int local_8Co;
    int local_88l[4];
    int local_78l;
    int unused_74c;
    int local_70n;
    int local_6Ca;
    S_006AB669_m68 *local_68n;
    S_006AB669_m64 *local_64n;
    S_00428FFC_mC *local_60;
    int local_5Cn[16];
    int *local_1Co;
    S_00428FFC_mC *local_18l;
    S_006AB669_m188 *local_14m;
    S_00428FFC_mC *local_10m;
    int local_Cl;
    S_006AB669_m164 *local_8i;
    S_006AB669_m4 *local_4i;

    local_1Co = arg6->f2E0;
    if (local_1Co && arg0) {
        local_4i = arg2->f30;
        if (arg4) {
            local_10m = (S_00428FFC_mC *)*(int *)((char *)arg4 + 8);
            local_18l = (S_00428FFC_mC *)*(int *)((char *)arg4 + 16);
            local_14m = (S_006AB669_m188 *)((int)local_4i->f40 + *(int *)((char *)arg4 + 12) * 12);
            local_Cl = local_4i->f74 + *(int *)((char *)arg4 + 12) * 4;
        } else {
            local_10m = arg2->f30->f24;
            local_18l = arg2->f30->f0C;
            local_14m = local_4i->f40;
            local_Cl = local_4i->f74;
        }
        local_8i = (S_006AB669_m164 *)*(int *)((char *)arg1 + 16);
        func_0066C13D((int)arg0, (int)arg6 + 0x8d0, (int)local_5Cn);
        if (0) {
            local_13Cm = (S_006AB669_m13C *)(int)local_E0j;
            local_150i = (S_006AB669_m150 *)(int)local_104g;
            local_64n = (S_006AB669_m64 *)(int)local_F0j;
            local_140j = (S_006AB669_m140 *)(int)local_C8g;
            local_154i = (S_006AB669_m154 *)(int)local_A8i;
            local_11Cl = (S_006AB669_m11C *)(int)local_88l;
            local_120i = (u16 *)*(int *)((char *)arg1 + 24);
            for (local_60 = local_10m; (int)local_60 > 0; (*(int *)&local_60)--) {
                local_F4j = *local_120i;
                local_120i++;
                local_118h = *local_120i;
                local_120i++;
                local_10Ci = *local_120i;
                local_120i++;
                local_D0k = (S_006AB669_mD0 *)((int)local_8i + local_F4j * 32);
                local_108f = (S_006AB669_m108 *)((int)local_8i + local_118h * 32);
                local_114f = (S_006AB669_m114 *)((int)local_8i + local_10Ci * 32);
                if (arg5->f06) {
                    local_14Cl = local_D0k->f00 + arg5->f14;
                    local_148j = local_D0k->f04 + arg5->f18;
                    local_144j = local_D0k->f08 + arg5->f1C;
                    local_138 = local_108f->f00 + arg5->f14;
                    local_134g = local_108f->f04 + arg5->f18;
                    local_130g = local_108f->f08 + arg5->f1C;
                    local_12Ck = local_114f->f00 + arg5->f14;
                    local_128g = local_114f->f04 + arg5->f18;
                    local_124h = local_114f->f08 + arg5->f1C;
                    func_0066C8B0((int)local_5Cn, (int)&local_14Cl, (int)local_13Cm);
                    func_0066C8B0((int)local_5Cn, (int)&local_138, (int)local_150i);
                    func_0066C8B0((int)local_5Cn, (int)&local_12Ck, (int)local_64n);
                } else {
                    func_0066C8B0((int)local_5Cn, (int)local_D0k, (int)local_13Cm);
                    func_0066C8B0((int)local_5Cn, (int)local_108f, (int)local_150i);
                    func_0066C8B0((int)local_5Cn, (int)local_114f, (int)local_64n);
                }
                if (local_13Cm->f0C > 0.0 && (local_150i->f0C > 0.0 && local_64n->f0C > 0.0)) {
                    local_158h = 1.0f / local_13Cm->f0C;
                    local_15Cl = 1.0f / local_150i->f0C;
                    local_160l = 1.0f / local_64n->f0C;
                    local_140j->f00 = local_13Cm->f00 * local_158h;
                    local_140j->f04 = local_13Cm->f04 * local_158h;
                    local_140j->f08 = local_13Cm->f08 * local_158h;
                    local_140j->f0C = *(int *)&local_158h;
                    local_154i->f00 = local_150i->f00 * local_15Cl;
                    local_154i->f04 = local_150i->f04 * local_15Cl;
                    local_154i->f08 = local_150i->f08 * local_15Cl;
                    local_154i->f0C = *(int *)&local_15Cl;
                    local_11Cl->f00 = local_64n->f00 * local_160l;
                    local_11Cl->f04 = local_64n->f04 * local_160l;
                    local_11Cl->f08 = local_64n->f08 * local_160l;
                    local_11Cl->f0C = *(int *)&local_160l;
                    switch (arg5->f07) {
                    case 0:
                        break;
                    case 1:
                        local_140j->f08 += arg5->f20;
                        local_154i->f08 += arg5->f20;
                        local_11Cl->f08 += arg5->f20;
                        break;
                    case 2:
                        local_140j->f08 = arg5->f20;
                        local_154i->f08 = arg5->f20;
                        local_11Cl->f08 = arg5->f20;
                    }
                    if ((local_140j->f00 - local_154i->f00) * (local_11Cl->f04 - local_154i->f04) <= (local_140j->f04 - local_154i->f04) * (local_11Cl->f00 - local_154i->f00)) {
                        local_110f = (S_006AB669_m110 *)((int)local_8i + local_F4j * 32);
                        local_68n = (S_006AB669_m68 *)((int)local_8i + local_118h * 32);
                        local_CCk = (S_006AB669_mCC *)((int)local_8i + local_10Ci * 32);
                        local_B8h = local_110f->f10;
                        local_B0i = local_110f->f18;
                        local_ACl = local_110f->f1C;
                        local_98o = local_68n->f10;
                        local_90l = local_68n->f18;
                        local_8Co = local_68n->f1C;
                        local_78l = local_CCk->f10;
                        local_70n = local_CCk->f18;
                        local_6Ca = local_CCk->f1C;
                        func_006AB580((int)local_C8g, local_1Co, (int)arg6);
                    }
                }
            }
        } else {
            local_188m = local_14m;
            local_164k = local_8i;
            switch (arg5->f07) {
            case 0:
                if (arg5->f06) {
                    for (local_184m = local_18l; (int)local_184m > 0; (*(int *)&local_184m)--) {
                        local_180j = local_188m->f00 + arg5->f14;
                        local_17Cm = local_188m->f04 + arg5->f18;
                        local_178j = local_188m->f08 + arg5->f1C;
                        func_0066C8B0((int)local_5Cn, (int)&local_180j, (int)&local_174j);
                        if (local_168k > 0.0f) {
                            local_18Cp = 1.0f / local_168k;
                            local_164k->f00 = local_174j * local_18Cp;
                            local_164k->f04 = local_170j * local_18Cp;
                            local_164k->f08 = local_16Co * local_18Cp;
                            local_164k->f0C = *(int *)&local_18Cp;
                        } else {
                            local_164k->f00 = -1.0f;
                            local_164k->f04 = -1.0f;
                            local_164k->f08 = -1.0f;
                            local_164k->f0C = -0x40800000;
                        }
                        local_164k += 2;
                        local_188m++;
                    }
                } else {
                    for (local_184m = local_18l; (int)local_184m > 0; (*(int *)&local_184m)--) {
                        func_0066C8B0((int)local_5Cn, (int)local_188m, (int)&local_174j);
                        if (local_168k > 0.0f) {
                            local_190m = 1.0f / local_168k;
                            local_164k->f00 = local_174j * local_190m;
                            local_164k->f04 = local_170j * local_190m;
                            local_164k->f08 = local_16Co * local_190m;
                            local_164k->f0C = *(int *)&local_190m;
                        } else {
                            local_164k->f00 = -1.0f;
                            local_164k->f04 = -1.0f;
                            local_164k->f08 = -1.0f;
                            local_164k->f0C = -0x40800000;
                        }
                        local_164k += 2;
                        local_188m++;
                    }
                }
                break;
            case 1:
                if (arg5->f06) {
                    for (local_184m = local_18l; (int)local_184m > 0; (*(int *)&local_184m)--) {
                        local_180j = local_188m->f00 + arg5->f14;
                        local_17Cm = local_188m->f04 + arg5->f18;
                        local_178j = local_188m->f08 + arg5->f1C;
                        func_0066C8B0((int)local_5Cn, (int)&local_180j, (int)&local_174j);
                        if (local_168k > 0.0f) {
                            local_194l = 1.0f / local_168k;
                            local_164k->f00 = local_174j * local_194l;
                            local_164k->f04 = local_170j * local_194l;
                            local_164k->f08 = local_16Co * local_194l + arg5->f20;
                            local_164k->f0C = *(int *)&local_194l;
                        } else {
                            local_164k->f00 = -1.0f;
                            local_164k->f04 = -1.0f;
                            local_164k->f08 = -1.0f;
                            local_164k->f0C = -0x40800000;
                        }
                        local_164k += 2;
                        local_188m++;
                    }
                } else {
                    for (local_184m = local_18l; (int)local_184m > 0; (*(int *)&local_184m)--) {
                        func_0066C8B0((int)local_5Cn, (int)local_188m, (int)&local_174j);
                        if (local_168k > 0.0f) {
                            local_198k = 1.0f / local_168k;
                            local_164k->f00 = local_174j * local_198k;
                            local_164k->f04 = local_170j * local_198k;
                            local_164k->f08 = local_16Co * local_198k + arg5->f20;
                            local_164k->f0C = *(int *)&local_198k;
                        } else {
                            local_164k->f00 = -1.0f;
                            local_164k->f04 = -1.0f;
                            local_164k->f08 = -1.0f;
                            local_164k->f0C = -0x40800000;
                        }
                        local_164k += 2;
                        local_188m++;
                    }
                }
                break;
            case 2:
                if (arg5->f06) {
                    for (local_184m = local_18l; (int)local_184m > 0; (*(int *)&local_184m)--) {
                        local_180j = local_188m->f00 + arg5->f14;
                        local_17Cm = local_188m->f04 + arg5->f18;
                        local_178j = local_188m->f08 + arg5->f1C;
                        func_0066C8B0((int)local_5Cn, (int)&local_180j, (int)&local_174j);
                        if (local_168k > 0.0f) {
                            local_19Co = 1.0f / local_168k;
                            local_164k->f00 = local_174j * local_19Co;
                            local_164k->f04 = local_170j * local_19Co;
                            local_164k->f08 = arg5->f20;
                            local_164k->f0C = *(int *)&local_19Co;
                        } else {
                            local_164k->f00 = -1.0f;
                            local_164k->f04 = -1.0f;
                            local_164k->f08 = -1.0f;
                            local_164k->f0C = -0x40800000;
                        }
                        local_164k += 2;
                        local_188m++;
                    }
                } else {
                    for (local_184m = local_18l; (int)local_184m > 0; (*(int *)&local_184m)--) {
                        func_0066C8B0((int)local_5Cn, (int)local_188m, (int)&local_174j);
                        if (local_168k > 0.0f) {
                            local_1A0f = 1.0f / local_168k;
                            local_164k->f00 = local_174j * local_1A0f;
                            local_164k->f04 = local_170j * local_1A0f;
                            local_164k->f08 = arg5->f20;
                            local_164k->f0C = *(int *)&local_1A0f;
                        } else {
                            local_164k->f00 = -1.0f;
                            local_164k->f04 = -1.0f;
                            local_164k->f08 = -1.0f;
                            local_164k->f0C = -0x40800000;
                        }
                        local_164k += 2;
                        local_188m++;
                    }
                }
            }
            func_006AB5E0(arg1, local_1Co, arg6);
        }
    }
}
