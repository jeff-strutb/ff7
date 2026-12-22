#include "game.h"

/* @draft 0x00796340 ff7 func_00796340 */
int func_00796340(void)
{
    S_00796340_m1FC *local_1FCg;
    S_00796340_m1F8 *local_1F8d;
    S_00796340_m1F4 *local_1F4d;
    S_00796340_m1F0 *local_1F0e;
    S_00796340_m1EC *local_1ECh;
    S_00796340_m1E8 *local_1E8d;
    S_00796340_m1E4 *local_1E4f;
    S_00796340_m1E0 *local_1E0f;
    S_00796340_m1DC *local_1DCi;
    S_00796340_m1D8 *local_1D8f;
    S_00796340_m1D4 *local_1D4f;
    S_00796340_m1D0 *local_1D0f;
    int local_1CCf;
    S_00796340_m1C8 *local_1C8c;
    S_00796340_m1C4 *local_1C4c;
    S_00796340_m1C0 *local_1C0c;
    S_00796340_m1BC *local_1BCf;
    S_00796340_m1B8 *local_1B8c;
    S_00796340_m1B4 *local_1B4d;
    S_00796340_m1B0 *local_1B0;
    S_00796340_m1AC *local_1ACh;
    S_00796340_m1A8 *local_1A8d;
    S_00796340_m1A4 *local_1A4;
    S_00796340_m1A0 *local_1A0e;
    S_00796340_m19C *local_19Ck;
    int local_198g;
    S_00796340_m194 *local_194h;
    S_00796340_m190 *local_190h;
    S_00796340_m18C *local_18Ck;
    S_00796340_m188 *local_188h;
    S_00796340_m184 *local_184i;
    S_00796340_m1E8 *local_180i;
    S_00796340_m17C *local_17Cl;
    S_00796340_m178 *local_178i;
    S_00796340_m174 *local_174i;
    S_00796340_m170 *local_170i;
    S_00796340_m16C *local_16Cj;
    S_00796340_m1B4 *local_168f;
    S_00796340_m164 *local_164f;
    S_00796340_m160 *local_160g;
    S_00796340_m15C *local_15Cj;
    S_00796340_m160 *local_158f;
    S_00796340_m154 *local_154h;
    S_00796340_m150 *local_150h;
    S_00796340_m14C *local_14Ck;
    S_00796340_m160 *local_148h;
    S_00796340_m144 *local_144h;
    S_00796340_m140 *local_140h;
    S_00796340_m13C *local_13Ch;
    S_00796340_m138 *local_138e;
    S_00796340_m134 *local_134e;
    S_00796340_m1D0 *local_130e;
    S_00796340_m12C *local_12Ci;
    S_00796340_m128 *local_128e;
    S_00796340_m124 *local_124f;
    S_00796340_m120 *local_120g;
    S_00796340_m11C *local_11Cj;
    S_00796340_m19C *local_118f;
    S_00796340_m114 *local_114g;
    S_00796340_m160 *local_110g;
    S_00796340_m10C *local_10Cg;
    S_00796340_m160 *local_108d;
    S_00796340_m104 *local_104d;
    S_00796340_m100 *local_100;
    S_00796340_mFC *local_FCj;
    S_00796340_m160 *local_F8g;
    int local_F4h;
    float local_F0h;
    float local_ECk;
    float local_E8h;
    float local_E4h;
    int local_E0;
    int local_DCh;
    int local_D8e;
    int local_D4e;
    int local_D0f;
    int local_CCi;
    int local_C8e;
    int local_C4g;
    int local_C0g;
    int local_BCj;
    int local_B8g;
    int local_B4g;
    int local_B0g;
    float local_AC;
    int local_A8d;
    int local_A4d;
    int local_A0d;
    int local_9Cm;
    int local_98j[16];
    int local_58l;
    int local_54l;
    int local_50l;
    S_0040AA70_m8 *local_4Co;
    int local_48l[16];
    int local_8i;
    int local_4i;

    local_4Co = func_00675C8B();
    func_006612A9(func_00660ACD(), (S_006612A9_C *)(int)local_48l);
    func_0067C95F((int)local_48l, (int)local_98j);
    func_0066E0D3(0, (S_0042F358_m48 *)(int)local_48l, D_00EDEC70);
    func_0066E0D3(0, (S_0042F358_m48 *)(int)local_48l, D_00EDEC78);
    local_8i = (D_009789F8 >> 12) + 0x800 >> 6;
    local_A0d = 63 - ((D_00978A00 >> 12) + 0x800 >> 6);
    local_B0g = local_8i - 12 > 0 ? local_8i - 12 : 0;
    local_50l = local_B0g + 24;
    if (local_50l > 63) {
        local_50l = 63;
        local_B0g = 39;
    }
    local_4i = local_A0d - 12 > 0 ? local_A0d - 12 : 0;
    local_9Cm = local_4i + 24;
    if (local_9Cm > 63) {
        local_9Cm = 63;
        local_4i = 39;
    }
    if (D_00E65D44 & 0x40) {
        for (local_A4d = 0; local_A4d < 63; local_A4d++) {
            for (local_A8d = 0; local_A8d < 63; local_A8d++) {
                local_58l = -0x1000000;
                func_0066C8B0((int)local_98j, (int)&D_00ECBC70[0].f00 + local_A4d * 0x400 + local_A8d * 16, (int)&local_F0h);
                func_0066C8B0((int)local_98j, (int)&D_00ECBC70[0].f00 + local_A4d * 0x400 + (local_A8d + 1) * 16, (int)&local_E0);
                func_0066C8B0((int)local_98j, (int)&D_00ECBC70[0].f00 + (local_A4d + 1) * 0x400 + local_A8d * 16, (int)&local_D0f);
                func_0066C8B0((int)local_98j, (int)&D_00ECBC70[0].f00 + (local_A4d + 1) * 0x400 + (local_A8d + 1) * 16, (int)&local_C0g);
                local_58l += (u32)*(int *)((char *)D_00ECBC70 + local_A4d * 1024 + local_A8d * 16 + 12) >> 2;
                local_58l += (u32)*(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16 + 12) >> 2;
                local_58l += (u32)*(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16 + 12) >> 2;
                local_58l += (u32)*(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + (local_A8d + 1) * 16 + 12) >> 2;
                local_54l = 0;
                for (local_F4h = 0; local_F4h < 4; local_F4h++) {
                    if (*(float *)((char *)&local_E4h + local_F4h * 16) < 1.0f) {
                        local_54l++;
                    } else {
                        local_AC = 1.0f / *(float *)((char *)&local_E4h + local_F4h * 16);
                        *(float *)((char *)&local_F0h + local_F4h * 16) *= local_AC;
                        *(float *)((char *)&local_ECk + local_F4h * 16) *= local_AC;
                        *(float *)((char *)&local_E8h + local_F4h * 16) *= local_AC;
                    }
                }
                if (!local_54l && local_4Co->fA60 != 1) {
                    if (func_0066E115(2, D_00E65DA0)) {
                        local_F8g = (S_00796340_m160 *)D_00E65DA0->f70;
                        local_F8g->f00 = *(int *)&local_F0h;
                        local_F8g->f04 = *(int *)&local_ECk;
                        local_F8g->f08 = *(int *)&local_E8h;
                        local_F8g->f0C = *(int *)&local_E4h;
                        local_F8g->f10 = -0x808081;
                        local_FCj = (S_00796340_mFC *)((int)D_00E65DA0->f70 + 32);
                        local_FCj->f00 = local_E0;
                        local_FCj->f04 = local_DCh;
                        local_FCj->f08 = local_D8e;
                        local_FCj->f0C = local_D4e;
                        local_FCj->f10 = -0x808081;
                        local_100 = (S_00796340_m100 *)((int)D_00E65DA0->f70 + 64);
                        local_100->f00 = local_E0;
                        local_100->f04 = local_DCh;
                        local_100->f08 = local_D8e;
                        local_100->f0C = local_D4e;
                        local_100->f10 = -0x808081;
                        local_104d = (S_00796340_m104 *)((int)D_00E65DA0->f70 + 96);
                        local_104d->f00 = local_C0g;
                        local_104d->f04 = local_BCj;
                        local_104d->f08 = local_B8g;
                        local_104d->f0C = local_B4g;
                        local_104d->f10 = -0x808081;
                    }
                    if (!local_A8d && func_0066E115(1, D_00E65DA0)) {
                        local_108d = (S_00796340_m160 *)D_00E65DA0->f70;
                        local_108d->f00 = local_D0f;
                        local_108d->f04 = local_CCi;
                        local_108d->f08 = local_C8e;
                        local_108d->f0C = local_C4g;
                        local_108d->f10 = -0x808081;
                        local_10Cg = (S_00796340_m10C *)((int)D_00E65DA0->f70 + 32);
                        local_10Cg->f00 = *(int *)&local_F0h;
                        local_10Cg->f04 = *(int *)&local_ECk;
                        local_10Cg->f08 = *(int *)&local_E8h;
                        local_10Cg->f0C = *(int *)&local_E4h;
                        local_10Cg->f10 = -0x808081;
                    }
                    if (local_A4d == 62 && func_0066E115(1, D_00E65DA0)) {
                        local_110g = (S_00796340_m160 *)D_00E65DA0->f70;
                        local_110g->f00 = local_C0g;
                        local_110g->f04 = local_BCj;
                        local_110g->f08 = local_B8g;
                        local_110g->f0C = local_B4g;
                        local_110g->f10 = -0x808081;
                        local_114g = (S_00796340_m114 *)((int)D_00E65DA0->f70 + 32);
                        local_114g->f00 = local_D0f;
                        local_114g->f04 = local_CCi;
                        local_114g->f08 = local_C8e;
                        local_114g->f0C = local_C4g;
                        local_114g->f10 = -0x808081;
                    }
                    if (local_A4d >= local_4i && (local_A4d < local_9Cm && (local_A8d >= local_B0g && local_A8d < local_50l))) {
                        if (!(D_00E65D44 & 0x20)) {
                            if (func_0066DC3B(2, D_00ECBC68)) {
                                local_118f = (S_00796340_m19C *)D_00ECBC68->f70;
                                local_118f->f00 = *(int *)&local_F0h;
                                local_118f->f04 = *(int *)&local_ECk;
                                local_118f->f08 = *(int *)&local_E8h;
                                local_118f->f0C = *(int *)&local_E4h;
                                local_118f->f10 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + local_A8d * 16 + 12);
                                local_11Cj = (S_00796340_m11C *)((int)D_00ECBC68->f70 + 32);
                                local_11Cj->f00 = local_E0;
                                local_11Cj->f04 = local_DCh;
                                local_11Cj->f08 = local_D8e;
                                local_11Cj->f0C = local_D4e;
                                local_11Cj->f10 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16 + 12);
                                local_120g = (S_00796340_m120 *)((int)D_00ECBC68->f70 + 64);
                                local_120g->f00 = local_D0f;
                                local_120g->f04 = local_CCi;
                                local_120g->f08 = local_C8e;
                                local_120g->f0C = local_C4g;
                                local_120g->f10 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16 + 12);
                                local_124f = (S_00796340_m124 *)((int)D_00ECBC68->f70 + 96);
                                local_124f->f00 = local_D0f;
                                local_124f->f04 = local_CCi;
                                local_124f->f08 = local_C8e;
                                local_124f->f0C = local_C4g;
                                local_124f->f10 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16 + 12);
                                local_128e = (S_00796340_m128 *)((int)D_00ECBC68->f70 + 128);
                                local_128e->f00 = local_E0;
                                local_128e->f04 = local_DCh;
                                local_128e->f08 = local_D8e;
                                local_128e->f0C = local_D4e;
                                local_128e->f10 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16 + 12);
                                local_12Ci = (S_00796340_m12C *)((int)D_00ECBC68->f70 + 160);
                                local_12Ci->f00 = local_C0g;
                                local_12Ci->f04 = local_BCj;
                                local_12Ci->f08 = local_B8g;
                                local_12Ci->f0C = local_B4g;
                                local_12Ci->f10 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + (local_A8d + 1) * 16 + 12);
                            }
                        } else {
                            if (func_0066DC3B(2, D_00EDEC74)) {
                                local_130e = (S_00796340_m1D0 *)D_00EDEC74->f70;
                                local_130e->f00 = *(int *)&local_F0h;
                                local_130e->f04 = *(int *)&local_ECk;
                                local_130e->f08 = *(int *)&local_E8h;
                                local_130e->f0C = *(int *)&local_E4h;
                                local_130e->f10 = local_58l;
                                local_134e = (S_00796340_m134 *)((int)D_00EDEC74->f70 + 32);
                                local_134e->f00 = local_E0;
                                local_134e->f04 = local_DCh;
                                local_134e->f08 = local_D8e;
                                local_134e->f0C = local_D4e;
                                local_134e->f10 = local_58l;
                                local_138e = (S_00796340_m138 *)((int)D_00EDEC74->f70 + 64);
                                local_138e->f00 = local_D0f;
                                local_138e->f04 = local_CCi;
                                local_138e->f08 = local_C8e;
                                local_138e->f0C = local_C4g;
                                local_138e->f10 = local_58l;
                                local_13Ch = (S_00796340_m13C *)((int)D_00EDEC74->f70 + 96);
                                local_13Ch->f00 = local_D0f;
                                local_13Ch->f04 = local_CCi;
                                local_13Ch->f08 = local_C8e;
                                local_13Ch->f0C = local_C4g;
                                local_13Ch->f10 = local_58l;
                                local_140h = (S_00796340_m140 *)((int)D_00EDEC74->f70 + 128);
                                local_140h->f00 = local_E0;
                                local_140h->f04 = local_DCh;
                                local_140h->f08 = local_D8e;
                                local_140h->f0C = local_D4e;
                                local_140h->f10 = local_58l;
                                local_144h = (S_00796340_m144 *)((int)D_00EDEC74->f70 + 160);
                                local_144h->f00 = local_C0g;
                                local_144h->f04 = local_BCj;
                                local_144h->f08 = local_B8g;
                                local_144h->f0C = local_B4g;
                                local_144h->f10 = local_58l;
                            }
                        }
                    }
                } else if (local_54l < 4 || local_4Co->fA60 == 1) {
                    if (func_0066E115(2, D_00E65DA0)) {
                        local_148h = (S_00796340_m160 *)D_00E65DA0->f70;
                        local_148h->f00 = *(int *)&local_F0h;
                        local_148h->f04 = *(int *)&local_ECk;
                        local_148h->f08 = *(int *)&local_E8h;
                        local_148h->f0C = *(int *)&local_E4h;
                        local_148h->f10 = -0x808081;
                        local_14Ck = (S_00796340_m14C *)((int)D_00E65DA0->f70 + 32);
                        local_14Ck->f00 = local_E0;
                        local_14Ck->f04 = local_DCh;
                        local_14Ck->f08 = local_D8e;
                        local_14Ck->f0C = local_D4e;
                        local_14Ck->f10 = -0x808081;
                        local_150h = (S_00796340_m150 *)((int)D_00E65DA0->f70 + 64);
                        local_150h->f00 = local_E0;
                        local_150h->f04 = local_DCh;
                        local_150h->f08 = local_D8e;
                        local_150h->f0C = local_D4e;
                        local_150h->f10 = -0x808081;
                        local_154h = (S_00796340_m154 *)((int)D_00E65DA0->f70 + 96);
                        local_154h->f00 = local_C0g;
                        local_154h->f04 = local_BCj;
                        local_154h->f08 = local_B8g;
                        local_154h->f0C = local_B4g;
                        local_154h->f10 = -0x808081;
                    }
                    if (!local_A8d && func_0066E115(1, D_00E65DA0)) {
                        local_158f = (S_00796340_m160 *)D_00E65DA0->f70;
                        local_158f->f00 = local_D0f;
                        local_158f->f04 = local_CCi;
                        local_158f->f08 = local_C8e;
                        local_158f->f0C = local_C4g;
                        local_158f->f10 = -0x808081;
                        local_15Cj = (S_00796340_m15C *)((int)D_00E65DA0->f70 + 32);
                        local_15Cj->f00 = *(int *)&local_F0h;
                        local_15Cj->f04 = *(int *)&local_ECk;
                        local_15Cj->f08 = *(int *)&local_E8h;
                        local_15Cj->f0C = *(int *)&local_E4h;
                        local_15Cj->f10 = -0x808081;
                    }
                    if (local_A4d == 62 && func_0066E115(1, D_00E65DA0)) {
                        local_160g = (S_00796340_m160 *)D_00E65DA0->f70;
                        local_160g->f00 = local_C0g;
                        local_160g->f04 = local_BCj;
                        local_160g->f08 = local_B8g;
                        local_160g->f0C = local_B4g;
                        local_160g->f10 = -0x808081;
                        local_164f = (S_00796340_m164 *)((int)D_00E65DA0->f70 + 32);
                        local_164f->f00 = local_D0f;
                        local_164f->f04 = local_CCi;
                        local_164f->f08 = local_C8e;
                        local_164f->f0C = local_C4g;
                        local_164f->f10 = -0x808081;
                    }
                    if (local_A4d >= local_4i && (local_A4d < local_9Cm && (local_A8d >= local_B0g && local_A8d < local_50l))) {
                        if (!(D_00E65D44 & 0x20)) {
                            if (func_0066DC3B(2, D_00EDEC70)) {
                                local_168f = (S_00796340_m1B4 *)D_00EDEC70->f70;
                                local_168f->f00 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + local_A8d * 16);
                                local_168f->f04 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + local_A8d * 16 + 4);
                                local_168f->f08 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + local_A8d * 16 + 8);
                                local_168f->f10 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + local_A8d * 16 + 12);
                                local_16Cj = (S_00796340_m16C *)((int)D_00EDEC70->f70 + 32);
                                local_16Cj->f00 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16);
                                local_16Cj->f04 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16 + 4);
                                local_16Cj->f08 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16 + 8);
                                local_16Cj->f10 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16 + 12);
                                local_170i = (S_00796340_m170 *)((int)D_00EDEC70->f70 + 64);
                                local_170i->f00 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16);
                                local_170i->f04 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16 + 4);
                                local_170i->f08 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16 + 8);
                                local_170i->f10 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16 + 12);
                                local_174i = (S_00796340_m174 *)((int)D_00EDEC70->f70 + 96);
                                local_174i->f00 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16);
                                local_174i->f04 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16 + 4);
                                local_174i->f08 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16 + 8);
                                local_174i->f10 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16 + 12);
                                local_178i = (S_00796340_m178 *)((int)D_00EDEC70->f70 + 128);
                                local_178i->f00 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16);
                                local_178i->f04 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16 + 4);
                                local_178i->f08 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16 + 8);
                                local_178i->f10 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16 + 12);
                                local_17Cl = (S_00796340_m17C *)((int)D_00EDEC70->f70 + 160);
                                local_17Cl->f00 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + (local_A8d + 1) * 16);
                                local_17Cl->f04 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + (local_A8d + 1) * 16 + 4);
                                local_17Cl->f08 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + (local_A8d + 1) * 16 + 8);
                                local_17Cl->f10 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + (local_A8d + 1) * 16 + 12);
                            }
                        } else {
                            if (func_0066DC3B(2, D_00EDEC78)) {
                                local_180i = (S_00796340_m1E8 *)D_00EDEC78->f70;
                                local_180i->f00 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + local_A8d * 16);
                                local_180i->f04 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + local_A8d * 16 + 4);
                                local_180i->f08 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + local_A8d * 16 + 8);
                                local_180i->f10 = local_58l;
                                local_184i = (S_00796340_m184 *)((int)D_00EDEC78->f70 + 32);
                                local_184i->f00 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16);
                                local_184i->f04 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16 + 4);
                                local_184i->f08 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16 + 8);
                                local_184i->f10 = local_58l;
                                local_188h = (S_00796340_m188 *)((int)D_00EDEC78->f70 + 64);
                                local_188h->f00 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16);
                                local_188h->f04 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16 + 4);
                                local_188h->f08 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16 + 8);
                                local_188h->f10 = local_58l;
                                local_18Ck = (S_00796340_m18C *)((int)D_00EDEC78->f70 + 96);
                                local_18Ck->f00 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16);
                                local_18Ck->f04 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16 + 4);
                                local_18Ck->f08 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16 + 8);
                                local_18Ck->f10 = local_58l;
                                local_190h = (S_00796340_m190 *)((int)D_00EDEC78->f70 + 128);
                                local_190h->f00 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16);
                                local_190h->f04 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16 + 4);
                                local_190h->f08 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16 + 8);
                                local_190h->f10 = local_58l;
                                local_194h = (S_00796340_m194 *)((int)D_00EDEC78->f70 + 160);
                                local_194h->f00 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + (local_A8d + 1) * 16);
                                local_194h->f04 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + (local_A8d + 1) * 16 + 4);
                                local_194h->f08 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + (local_A8d + 1) * 16 + 8);
                                local_194h->f10 = local_58l;
                            }
                        }
                    }
                }
            }
        }
    } else if (!(D_00E65D44 & 0x20)) {
        for (local_A4d = local_4i; local_A4d < local_9Cm; local_A4d++) {
            for (local_A8d = local_B0g; local_A8d < local_50l; local_A8d++) {
                func_0066C8B0((int)local_98j, (int)&D_00ECBC70[0].f00 + local_A4d * 0x400 + local_A8d * 16, (int)&local_F0h);
                func_0066C8B0((int)local_98j, (int)&D_00ECBC70[0].f00 + local_A4d * 0x400 + (local_A8d + 1) * 16, (int)&local_E0);
                func_0066C8B0((int)local_98j, (int)&D_00ECBC70[0].f00 + (local_A4d + 1) * 0x400 + local_A8d * 16, (int)&local_D0f);
                func_0066C8B0((int)local_98j, (int)&D_00ECBC70[0].f00 + (local_A4d + 1) * 0x400 + (local_A8d + 1) * 16, (int)&local_C0g);
                local_54l = 0;
                if (local_4Co->fA60 != 1) {
                    for (local_198g = 0; local_198g < 4; local_198g++) {
                        if (*(float *)((char *)&local_E4h + local_198g * 16) < 1.0f) {
                            local_54l++;
                        } else {
                            local_AC = 1.0f / *(float *)((char *)&local_E4h + local_198g * 16);
                            *(float *)((char *)&local_F0h + local_198g * 16) *= local_AC;
                            *(float *)((char *)&local_ECk + local_198g * 16) *= local_AC;
                            *(float *)((char *)&local_E8h + local_198g * 16) *= local_AC;
                        }
                    }
                }
                if (!local_54l && local_4Co->fA60 != 1) {
                    if (func_0066DC3B(2, D_00ECBC68)) {
                        local_19Ck = (S_00796340_m19C *)D_00ECBC68->f70;
                        local_19Ck->f00 = *(int *)&local_F0h;
                        local_19Ck->f04 = *(int *)&local_ECk;
                        local_19Ck->f08 = *(int *)&local_E8h;
                        local_19Ck->f0C = *(int *)&local_E4h;
                        local_19Ck->f10 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + local_A8d * 16 + 12);
                        local_1A0e = (S_00796340_m1A0 *)((int)D_00ECBC68->f70 + 32);
                        local_1A0e->f00 = local_E0;
                        local_1A0e->f04 = local_DCh;
                        local_1A0e->f08 = local_D8e;
                        local_1A0e->f0C = local_D4e;
                        local_1A0e->f10 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16 + 12);
                        local_1A4 = (S_00796340_m1A4 *)((int)D_00ECBC68->f70 + 64);
                        local_1A4->f00 = local_D0f;
                        local_1A4->f04 = local_CCi;
                        local_1A4->f08 = local_C8e;
                        local_1A4->f0C = local_C4g;
                        local_1A4->f10 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16 + 12);
                        local_1A8d = (S_00796340_m1A8 *)((int)D_00ECBC68->f70 + 96);
                        local_1A8d->f00 = local_D0f;
                        local_1A8d->f04 = local_CCi;
                        local_1A8d->f08 = local_C8e;
                        local_1A8d->f0C = local_C4g;
                        local_1A8d->f10 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16 + 12);
                        local_1ACh = (S_00796340_m1AC *)((int)D_00ECBC68->f70 + 128);
                        local_1ACh->f00 = local_E0;
                        local_1ACh->f04 = local_DCh;
                        local_1ACh->f08 = local_D8e;
                        local_1ACh->f0C = local_D4e;
                        local_1ACh->f10 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16 + 12);
                        local_1B0 = (S_00796340_m1B0 *)((int)D_00ECBC68->f70 + 160);
                        local_1B0->f00 = local_C0g;
                        local_1B0->f04 = local_BCj;
                        local_1B0->f08 = local_B8g;
                        local_1B0->f0C = local_B4g;
                        local_1B0->f10 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + (local_A8d + 1) * 16 + 12);
                    }
                } else {
                    if ((local_54l < 4 || local_4Co->fA60 == 1) && func_0066DC3B(2, D_00EDEC70)) {
                        local_1B4d = (S_00796340_m1B4 *)D_00EDEC70->f70;
                        local_1B4d->f00 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + local_A8d * 16);
                        local_1B4d->f04 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + local_A8d * 16 + 4);
                        local_1B4d->f08 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + local_A8d * 16 + 8);
                        local_1B4d->f10 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + local_A8d * 16 + 12);
                        local_1B8c = (S_00796340_m1B8 *)((int)D_00EDEC70->f70 + 32);
                        local_1B8c->f00 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16);
                        local_1B8c->f04 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16 + 4);
                        local_1B8c->f08 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16 + 8);
                        local_1B8c->f10 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16 + 12);
                        local_1BCf = (S_00796340_m1BC *)((int)D_00EDEC70->f70 + 64);
                        local_1BCf->f00 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16);
                        local_1BCf->f04 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16 + 4);
                        local_1BCf->f08 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16 + 8);
                        local_1BCf->f10 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16 + 12);
                        local_1C0c = (S_00796340_m1C0 *)((int)D_00EDEC70->f70 + 96);
                        local_1C0c->f00 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16);
                        local_1C0c->f04 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16 + 4);
                        local_1C0c->f08 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16 + 8);
                        local_1C0c->f10 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16 + 12);
                        local_1C4c = (S_00796340_m1C4 *)((int)D_00EDEC70->f70 + 128);
                        local_1C4c->f00 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16);
                        local_1C4c->f04 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16 + 4);
                        local_1C4c->f08 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16 + 8);
                        local_1C4c->f10 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16 + 12);
                        local_1C8c = (S_00796340_m1C8 *)((int)D_00EDEC70->f70 + 160);
                        local_1C8c->f00 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + (local_A8d + 1) * 16);
                        local_1C8c->f04 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + (local_A8d + 1) * 16 + 4);
                        local_1C8c->f08 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + (local_A8d + 1) * 16 + 8);
                        local_1C8c->f10 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + (local_A8d + 1) * 16 + 12);
                    }
                }
            }
        }
    } else {
        for (local_A4d = local_4i; local_A4d < local_9Cm; local_A4d++) {
            for (local_A8d = local_B0g; local_A8d < local_50l; local_A8d++) {
                local_58l = -0x1000000;
                func_0066C8B0((int)local_98j, (int)&D_00ECBC70[0].f00 + local_A4d * 0x400 + local_A8d * 16, (int)&local_F0h);
                func_0066C8B0((int)local_98j, (int)&D_00ECBC70[0].f00 + local_A4d * 0x400 + (local_A8d + 1) * 16, (int)&local_E0);
                func_0066C8B0((int)local_98j, (int)&D_00ECBC70[0].f00 + (local_A4d + 1) * 0x400 + local_A8d * 16, (int)&local_D0f);
                func_0066C8B0((int)local_98j, (int)&D_00ECBC70[0].f00 + (local_A4d + 1) * 0x400 + (local_A8d + 1) * 16, (int)&local_C0g);
                local_58l += (u32)*(int *)((char *)D_00ECBC70 + local_A4d * 1024 + local_A8d * 16 + 12) >> 2;
                local_58l += (u32)*(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16 + 12) >> 2;
                local_58l += (u32)*(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16 + 12) >> 2;
                local_58l += (u32)*(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + (local_A8d + 1) * 16 + 12) >> 2;
                local_54l = 0;
                if (local_4Co->fA60 != 1) {
                    for (local_1CCf = 0; local_1CCf < 4; local_1CCf++) {
                        if (*(float *)((char *)&local_E4h + local_1CCf * 16) < 1.0f) {
                            local_54l++;
                        } else {
                            local_AC = 1.0f / *(float *)((char *)&local_E4h + local_1CCf * 16);
                            *(float *)((char *)&local_F0h + local_1CCf * 16) *= local_AC;
                            *(float *)((char *)&local_ECk + local_1CCf * 16) *= local_AC;
                            *(float *)((char *)&local_E8h + local_1CCf * 16) *= local_AC;
                        }
                    }
                }
                if (!local_54l && local_4Co->fA60 != 1) {
                    if (func_0066DC3B(2, D_00EDEC74)) {
                        local_1D0f = (S_00796340_m1D0 *)D_00EDEC74->f70;
                        local_1D0f->f00 = *(int *)&local_F0h;
                        local_1D0f->f04 = *(int *)&local_ECk;
                        local_1D0f->f08 = *(int *)&local_E8h;
                        local_1D0f->f0C = *(int *)&local_E4h;
                        local_1D0f->f10 = local_58l;
                        local_1D4f = (S_00796340_m1D4 *)((int)D_00EDEC74->f70 + 32);
                        local_1D4f->f00 = local_E0;
                        local_1D4f->f04 = local_DCh;
                        local_1D4f->f08 = local_D8e;
                        local_1D4f->f0C = local_D4e;
                        local_1D4f->f10 = local_58l;
                        local_1D8f = (S_00796340_m1D8 *)((int)D_00EDEC74->f70 + 64);
                        local_1D8f->f00 = local_D0f;
                        local_1D8f->f04 = local_CCi;
                        local_1D8f->f08 = local_C8e;
                        local_1D8f->f0C = local_C4g;
                        local_1D8f->f10 = local_58l;
                        local_1DCi = (S_00796340_m1DC *)((int)D_00EDEC74->f70 + 96);
                        local_1DCi->f00 = local_D0f;
                        local_1DCi->f04 = local_CCi;
                        local_1DCi->f08 = local_C8e;
                        local_1DCi->f0C = local_C4g;
                        local_1DCi->f10 = local_58l;
                        local_1E0f = (S_00796340_m1E0 *)((int)D_00EDEC74->f70 + 128);
                        local_1E0f->f00 = local_E0;
                        local_1E0f->f04 = local_DCh;
                        local_1E0f->f08 = local_D8e;
                        local_1E0f->f0C = local_D4e;
                        local_1E0f->f10 = local_58l;
                        local_1E4f = (S_00796340_m1E4 *)((int)D_00EDEC74->f70 + 160);
                        local_1E4f->f00 = local_C0g;
                        local_1E4f->f04 = local_BCj;
                        local_1E4f->f08 = local_B8g;
                        local_1E4f->f0C = local_B4g;
                        local_1E4f->f10 = local_58l;
                    }
                } else {
                    if ((local_54l < 4 || local_4Co->fA60 == 1) && func_0066DC3B(2, D_00EDEC78)) {
                        local_1E8d = (S_00796340_m1E8 *)D_00EDEC78->f70;
                        local_1E8d->f00 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + local_A8d * 16);
                        local_1E8d->f04 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + local_A8d * 16 + 4);
                        local_1E8d->f08 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + local_A8d * 16 + 8);
                        local_1E8d->f10 = local_58l;
                        local_1ECh = (S_00796340_m1EC *)((int)D_00EDEC78->f70 + 32);
                        local_1ECh->f00 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16);
                        local_1ECh->f04 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16 + 4);
                        local_1ECh->f08 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16 + 8);
                        local_1ECh->f10 = local_58l;
                        local_1F0e = (S_00796340_m1F0 *)((int)D_00EDEC78->f70 + 64);
                        local_1F0e->f00 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16);
                        local_1F0e->f04 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16 + 4);
                        local_1F0e->f08 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16 + 8);
                        local_1F0e->f10 = local_58l;
                        local_1F4d = (S_00796340_m1F4 *)((int)D_00EDEC78->f70 + 96);
                        local_1F4d->f00 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16);
                        local_1F4d->f04 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16 + 4);
                        local_1F4d->f08 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + local_A8d * 16 + 8);
                        local_1F4d->f10 = local_58l;
                        local_1F8d = (S_00796340_m1F8 *)((int)D_00EDEC78->f70 + 128);
                        local_1F8d->f00 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16);
                        local_1F8d->f04 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16 + 4);
                        local_1F8d->f08 = *(int *)((char *)D_00ECBC70 + local_A4d * 1024 + (local_A8d + 1) * 16 + 8);
                        local_1F8d->f10 = local_58l;
                        local_1FCg = (S_00796340_m1FC *)((int)D_00EDEC78->f70 + 160);
                        local_1FCg->f00 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + (local_A8d + 1) * 16);
                        local_1FCg->f04 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + (local_A8d + 1) * 16 + 4);
                        local_1FCg->f08 = *(int *)((char *)D_00ECBC70 + (local_A4d + 1) * 1024 + (local_A8d + 1) * 16 + 8);
                        local_1FCg->f10 = local_58l;
                    }
                }
            }
        }
    }
    return 0;
}

/* @draft 0x00798C95 ff7 func_00798C95 */
void func_00798C95(S_0040AA70_m8 *arg0)
{
    func_00660965(0, arg0);
    if (!(D_00E65D44 & 0x20)) {
        func_0066E00A(D_00ECBC68, arg0);
        func_0066E00A(D_00EDEC70, arg0);
    } else {
        func_0066E00A(D_00EDEC74, arg0);
        func_0066E00A(D_00EDEC78, arg0);
    }
}

/* WHAT IT DOES: Builds the ground of the sea from a stage's map.
 * HOW: The map holds a digit for each of its 64 by 64 cells. The digit gives the
 *      height, in steps of 64, and two bytes of the color; the place follows
 *      from the row and the column, 64 units to a cell.
 * Entry: the map. Exit: nothing; the points of the ground are set. */
/* @implements 0x00798D01 ff7 func_00798D01 */
void func_00798D01(s8 *arg0)
{
    int local_Cb;
    int local_8;
    u8 local_4i;

    for (local_8 = 0; local_8 < 64; local_8++) {
        for (local_Cb = 0; local_Cb < 64; local_Cb++) {
            *(int *)((char *)D_00ECBC70 + local_8 * 1024 + local_Cb * 16 + 12) = -0xff7f40;
            *(float *)((char *)D_00ECBC70 + local_8 * 1024 + local_Cb * 16) = (float)((local_Cb - 32) * 64 + 32);
            local_4i = arg0[local_8 * 64 + local_Cb] - 48;
            *(float *)((char *)D_00ECBC70 + local_8 * 1024 + local_Cb * 16 + 4) = (float)((local_4i * 64 << 12) + 0x1ff000 >> 12);
            *(float *)((char *)D_00ECBC70 + local_8 * 1024 + local_Cb * 16 + 8) = (float)((64 - (local_8 + 32)) * 64 - 32);
            *(u8 *)((char *)D_00ECBC70 + local_8 * 1024 + local_Cb * 16 + 12) = 192 - local_4i * 21;
            *(u8 *)((char *)D_00ECBC70 + local_8 * 1024 + local_Cb * 16 + 13) = 128 - local_4i * 16;
        }
    }
}
