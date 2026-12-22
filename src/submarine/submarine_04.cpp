#include "game.h"

/* @draft 0x00790700 ff7 func_00790700 */
void func_00790700(int arg0)
{
    S_00790700_mC *local_Cb;
    int local_8;
    int local_4i;

    local_4i = 0;
    local_8 = 0;
    do {
        local_Cb = (S_00790700_mC *)(local_4i * 16 + (int)&D_00EB9090[0].f00);
        if (local_Cb->f0A & 0x2000 && (D_00EB1E68[local_8].f00 = local_4i % 64 * 64 - 0x7e0, D_00EB1E68[local_8].f02 = local_Cb->f0C - 32, D_00EB1E68[local_8].f04 = 0x800 - local_4i / 64 * 64 - 32, D_00EB1E68[local_8].f06 = local_4i, (++local_8) > arg0)) {
            return;
        }
        local_4i++;
    } while (local_4i < 0x1000);
}

/* @draft 0x007907CE ff7 func_007907CE */
void func_007907CE(void)
{
    S_007907CE_m3C0 *local_3C0c;
    S_007907CE_m3BC *local_3BCf;
    S_007907CE_m3B8 *local_3B8c;
    S_007907CE_m3B4 *local_3B4c;
    S_007907CE_m3B0 *local_3B0d;
    S_007907CE_m3AC *local_3ACg;
    S_007907CE_m3A8 *local_3A8c;
    S_007907CE_m3A4 *local_3A4d;
    S_007907CE_m3A0 *local_3A0d;
    S_007907CE_m39C *local_39Ci;
    S_007907CE_m398 *local_398e;
    S_007907CE_m394 *local_394f;
    S_007907CE_m390 *local_390f;
    S_007907CE_m38C *local_38Cj;
    S_007907CE_m388 *local_388g;
    S_007907CE_m384 *local_384g;
    S_007907CE_m380 *local_380g;
    S_007907CE_m37C *local_37Cj;
    S_007907CE_m378 *local_378g;
    S_007907CE_m374 *local_374g;
    S_007907CE_m370 *local_370g;
    S_007907CE_m36C *local_36Cj;
    S_007907CE_m368 *local_368g;
    S_007907CE_m364 *local_364g;
    float local_360h;
    int local_35Co;
    int local_358h;
    float local_354;
    int local_350i;
    int local_34Cl;
    int local_348;
    S_007907CE_m344 *local_344i;
    float local_340i;
    S_007907CE_m33C *local_33Cl;
    float local_338i;
    S_007907CE_m334 *local_334i;
    float local_330i;
    int local_32Cm;
    int local_328i;
    int local_324j;
    int local_320k;
    int local_31Cn;
    int local_318j;
    int local_314k;
    S_007907CE_m310 *local_310k;
    int local_30Cn;
    int local_308k[16];
    float local_2C8c;
    float local_2C4c;
    float local_2C0c;
    float local_2BCf;
    int local_2B8c;
    int local_2B4p;
    int local_2B0a;
    int local_2ACd;
    int local_2A8p;
    int local_2A4a;
    int local_2A0a;
    int local_29Cj;
    int local_298f;
    int local_294g;
    int local_290g;
    int local_28Cj;
    int local_288g;
    int local_284g;
    int local_280h;
    int local_27Ck;
    int local_278h;
    int local_274h;
    int local_270h;
    int local_26Cl;
    int local_268h;
    int local_264h;
    int local_260i;
    int local_25C;
    int local_258h;
    int local_254i;
    int local_250i;
    int local_24Ci;
    int local_248f;
    int local_244;
    int local_240f;
    int local_23Ci;
    int local_238;
    int local_234f;
    int local_230f;
    int local_22Cj;
    int local_228f;
    int local_224f;
    int local_220g;
    int local_21Cj;
    int local_218g;
    int local_214h;
    int local_210h;
    int local_20Ck;
    int local_208h;
    int local_204h;
    int local_200h;
    int local_1FCb;
    int local_1F8o;
    int local_1F4o;
    int local_1F0p;
    int local_1ECc;
    int local_1E8o;
    int local_1E4p;
    int local_1E0m;
    int local_1DCp;
    int local_1D8m;
    int local_1D4m;
    int local_1D0m;
    int local_1CCp;
    int local_1C8m;
    int local_1C4m;
    int local_1C0m;
    u32 local_1BCp;
    u32 local_1B8m;
    int local_1B4m;
    int local_1B0n;
    int local_1ACb;
    int local_1A8n;
    int local_1A4o;
    int local_1A0o;
    int local_19Ch;
    int local_198d;
    int local_194e;
    int local_190e;
    int local_18C;
    int local_188e;
    int local_184e;
    int local_180e;
    int local_17Ch;
    int local_178b;
    int local_174;
    float local_170b;
    int local_16Cf;
    float local_168;
    int local_164b;
    int local_160c;
    int local_15Cf;
    int local_158b;
    int local_154c;
    int local_150c;
    int local_14Cf;
    int local_148c;
    int local_144d;
    int local_140d;
    int local_13Cg;
    int local_138d;
    int local_134d;
    int local_130d;
    int local_12Ch;
    int local_128d;
    int local_124d;
    int local_120e;
    int local_11Ch;
    int local_118d;
    int local_114e;
    int local_110b;
    int local_10Ce;
    int local_108b;
    int local_104b;
    int local_100b;
    int local_FCh;
    int local_F8e;
    int local_F4e;
    float local_F0e;
    int local_ECh;
    int local_E8e;
    int local_E4e;
    int local_E0e;
    int local_DCi;
    float local_D8f;
    int local_D4f;
    int local_D0g;
    int local_CCj;
    float local_C8f;
    int local_C4g;
    int local_C0g;
    int local_BCj;
    int local_B8g;
    int local_B4g;
    s16 local_B0g[2];
    s16 local_ACj[2];
    int local_A8d;
    float local_A4d;
    float local_A0d;
    float local_9Cm;
    int local_98j;
    S_0040AA70_m8 *local_94;
    int local_90j[16];
    float local_50k;
    float local_4Cn;
    float local_48;
    float local_44k;
    float local_40l;
    float local_3Co;
    float local_38l;
    S_007907CE_m34 *local_34m;
    float local_30m;
    float local_2Cp;
    float local_28m;
    float local_24m;
    float local_20m;
    float local_1Cp;
    float local_18m;
    float local_14m;
    float local_10m;
    float local_Cl;
    float local_8i;
    u8 local_4i[4];

    local_94 = func_00675C8B();
    local_98j = 0;
    local_34m = (S_007907CE_m34 *)func_00660AC0(0);
    local_34m->f30 = D_00979BC4;
    local_34m->f24 = (int)&D_00EB1E68[0].f00;
    local_34m->f28 = (S_007907CE_m34_28 *)D_00978AC8;
    local_34m->f2C = (int *)D_00978AF8;
    local_34m->f40 = D_009789F8 >> 12;
    local_34m->f44 = D_009789FC >> 12;
    local_34m->f48 = D_00978A00 >> 12;
    func_006612A9(func_00660ACD(), (S_006612A9_C *)(int)local_90j);
    func_0067C95F((int)local_90j, (int)local_308k);
    local_34m->f50 = D_00978ABC;
    local_34m->f58 = D_00978AB8;
    local_34m->f4C = 1;
    if (D_00EB2E0C) {
        local_30Cn = D_00EB2E10 + D_00978AC0;
        if (local_30Cn > local_34m->f58 + local_34m->f50) {
            local_30Cn = 1;
            D_00EB2E0C = 0;
        }
        D_00EB2E10 = local_30Cn;
        local_34m->f4C = D_00EB2E10;
    }
    if (D_00978A68) {
        local_4i[3] = 127;
    } else {
        local_4i[3] = 255 - D_00EB2E08 * 4;
    }
    for (local_1B8m = 0; local_1B8m < local_34m->f30; local_1B8m++) {
        for (local_1BCp = 0; local_1BCp < 8; local_1BCp++) {
            local_1B4m = local_34m->f2C[local_1BCp];
            *(Block8 *)local_B0g = ((Block8 *)local_34m->f24)[local_1B8m];
            local_A8d = D_00978B18[local_1BCp];
            local_1C0m = local_B0g[0];
            local_1C4m = local_B0g[1];
            local_1C8m = local_ACj[0];
            local_310k = (S_007907CE_m310 *)(local_ACj[1] * 16 + (int)&D_00EB9090[0].f00);
            if (!(local_310k->f0A & 0x2000)) {
                continue;
            }
            if (local_310k->f0A & 0x8000) {
                continue;
            }
            local_34m->f54 = 0;
            local_320k = local_1C0m - local_34m->f40;
            local_324j = local_1C4m - local_34m->f44;
            local_328i = local_1C8m - local_34m->f48;
            local_314k = local_320k * local_320k;
            local_318j = local_324j * local_324j;
            local_31Cn = local_328i * local_328i;
            local_314k += local_318j + local_31Cn;
            local_318j = func_007990A8(local_314k);
            local_318j = (local_318j >> 1) * 2;
            local_31Cn = (31 - local_318j) / 2;
            if (local_318j == 32) {
                local_314k = 0;
            }
            if (local_318j < 24) {
                local_314k >>= 24 - local_318j;
            } else {
                local_314k <<= local_318j - 24;
            }
            local_314k = D_0097B398[local_314k] << local_31Cn >> 12;
            local_34m->f54 = local_314k;
            if (local_314k >= local_34m->f58) {
                continue;
            }
            local_32Cm = local_34m->f4C - local_314k;
            if (local_32Cm < 0) {
                continue;
            }
            if (local_32Cm > local_34m->f50) {
                continue;
            }
            local_4i[2] = local_A8d << 24 >> 24;
            local_4i[1] = local_A8d << 16 >> 24;
            local_4i[0] = local_A8d * 256 >> 24;
            local_30m = (float)(local_34m->f28[local_1B4m << 24 >> 24].f00 + local_1C0m);
            local_2Cp = (float)(local_34m->f28[local_1B4m << 24 >> 24].f02 + local_1C4m);
            local_28m = (float)(local_34m->f28[local_1B4m << 24 >> 24].f04 + local_1C8m);
            local_50k = (float)(local_34m->f28[local_1B4m << 16 >> 24].f00 + local_1C0m);
            local_4Cn = (float)(local_34m->f28[local_1B4m << 16 >> 24].f02 + local_1C4m);
            local_48 = (float)(local_34m->f28[local_1B4m << 16 >> 24].f04 + local_1C8m);
            local_A4d = (float)(local_34m->f28[local_1B4m * 256 >> 24].f00 + local_1C0m);
            local_A0d = (float)(local_34m->f28[local_1B4m * 256 >> 24].f02 + local_1C4m);
            local_9Cm = (float)(local_34m->f28[local_1B4m * 256 >> 24].f04 + local_1C8m);
            func_0066C8B0((int)local_308k, (int)&local_30m, (int)&local_14m);
            if (local_8i > 0.0) {
                func_0066C8B0((int)local_308k, (int)&local_50k, (int)&local_24m);
                if (local_18m > 0.0) {
                    func_0066C8B0((int)local_308k, (int)&local_A4d, (int)&local_44k);
                    if (local_38l > 0.0 && func_0066DC3B(1, D_00EB1E64)) {
                        local_330i = 1.0f / local_8i;
                        local_334i = (S_007907CE_m334 *)D_00EB1E64->f70;
                        local_334i->f00 = local_14m * local_330i;
                        local_334i->f04 = local_10m * local_330i;
                        local_334i->f08 = local_Cl * local_330i;
                        local_334i->f0C = *(int *)&local_330i;
                        local_334i->f10 = *(int *)local_4i;
                        local_338i = 1.0f / local_18m;
                        local_33Cl = (S_007907CE_m33C *)((int)D_00EB1E64->f70 + 32);
                        local_33Cl->f00 = local_24m * local_338i;
                        local_33Cl->f04 = local_20m * local_338i;
                        local_33Cl->f08 = local_1Cp * local_338i;
                        local_33Cl->f0C = *(int *)&local_338i;
                        local_33Cl->f10 = *(int *)local_4i;
                        local_340i = 1.0f / local_38l;
                        local_344i = (S_007907CE_m344 *)((int)D_00EB1E64->f70 + 64);
                        local_344i->f00 = local_44k * local_340i;
                        local_344i->f04 = local_40l * local_340i;
                        local_344i->f08 = local_3Co * local_340i;
                        local_344i->f0C = *(int *)&local_340i;
                        local_344i->f10 = *(int *)local_4i;
                        local_98j = 1;
                    }
                }
            }
        }
        if (local_98j) {
            local_35Co = 0;
            local_354 = (float)((local_1C4m >> 6) * 64 + 64);
            local_348 = local_ACj[1] % 64;
            local_34Cl = (local_ACj[1] - local_348) / 64;
            *(Block12 *)&local_158b = *(Block12 *)((char *)D_00ECBC70 + local_34Cl * 1024 + local_348 * 16);
            *(int *)&local_170b = local_158b;
            local_16Cf = local_154c;
            *(int *)&local_168 = local_150c;
            *(Block12 *)&local_14Cf = *(Block12 *)((char *)D_00ECBC70 + (local_34Cl + 1) * 1024 + local_348 * 16);
            local_164b = local_14Cf;
            local_160c = local_148c;
            local_15Cf = local_144d;
            local_160c = 0x447fc000;
            local_16Cf = local_160c;
            local_148c = *(int *)&local_354;
            local_154c = local_148c;
            *(Block12 *)&local_128d = *(Block12 *)((char *)D_00ECBC70 + (local_34Cl + 1) * 1024 + local_348 * 16);
            local_140d = local_128d;
            local_13Cg = local_124d;
            local_138d = local_120e;
            *(Block12 *)&local_11Ch = *(Block12 *)((char *)D_00ECBC70 + (local_34Cl + 1) * 1024 + (local_348 + 1) * 16);
            local_134d = local_11Ch;
            local_130d = local_118d;
            local_12Ch = local_114e;
            local_130d = 0x447fc000;
            local_13Cg = local_130d;
            local_118d = *(int *)&local_354;
            local_124d = local_118d;
            *(Block12 *)&local_F8e = *(Block12 *)((char *)D_00ECBC70 + (local_34Cl + 1) * 1024 + (local_348 + 1) * 16);
            local_110b = local_F8e;
            local_10Ce = local_F4e;
            local_108b = *(int *)&local_F0e;
            *(Block12 *)&local_ECh = *(Block12 *)((char *)D_00ECBC70 + local_34Cl * 1024 + (local_348 + 1) * 16);
            local_104b = local_ECh;
            local_100b = local_E8e;
            local_FCh = local_E4e;
            local_100b = 0x447fc000;
            local_10Ce = local_100b;
            local_E8e = *(int *)&local_354;
            local_F4e = local_E8e;
            *(Block12 *)&local_C8f = *(Block12 *)((char *)D_00ECBC70 + local_34Cl * 1024 + (local_348 + 1) * 16);
            local_E0e = *(int *)&local_C8f;
            local_DCi = local_C4g;
            *(int *)&local_D8f = local_C0g;
            *(Block12 *)&local_BCj = *(Block12 *)((char *)D_00ECBC70 + local_34Cl * 1024 + local_348 * 16);
            local_D4f = local_BCj;
            local_D0g = local_B8g;
            local_CCj = local_B4g;
            local_D0g = 0x447fc000;
            local_DCi = local_D0g;
            local_B8g = *(int *)&local_354;
            local_C4g = local_B8g;
            if (local_348 == 63) {
                local_C8f = local_170b + 64.0f;
                local_E0e = *(int *)&local_C8f;
                local_11Ch = local_E0e;
                local_134d = local_11Ch;
                local_ECh = local_134d;
                local_F8e = local_ECh;
                local_104b = local_F8e;
                local_110b = local_104b;
                *(int *)&local_F0e = local_15Cf;
                local_108b = *(int *)&local_F0e;
                local_114e = local_108b;
                local_120e = local_114e;
                local_12Ch = local_120e;
                local_138d = local_12Ch;
                *(int *)&local_F0e = local_150c;
                local_FCh = *(int *)&local_F0e;
                local_B4g = local_FCh;
                local_C0g = local_B4g;
                local_CCj = local_C0g;
                *(int *)&local_D8f = local_CCj;
            }
            if (local_34Cl == 63) {
                local_F0e = local_D8f - 64.0f;
                local_108b = *(int *)&local_F0e;
                local_144d = local_108b;
                local_15Cf = local_144d;
                local_114e = local_15Cf;
                local_120e = local_114e;
                local_12Ch = local_120e;
                local_138d = local_12Ch;
                local_11Ch = local_E0e;
                local_134d = local_11Ch;
                local_ECh = local_134d;
                local_F8e = local_ECh;
                local_104b = local_F8e;
                local_110b = local_104b;
                local_128d = local_D4f;
                local_140d = local_128d;
                local_14Cf = local_140d;
                local_158b = local_14Cf;
                local_164b = local_158b;
                *(int *)&local_170b = local_164b;
            }
            for (local_350i = 0; local_350i < 4 && !local_35Co; local_350i++) {
                for (local_358h = 0; local_358h < 4 && !local_35Co; local_358h++) {
                    *(float *)((char *)&local_170b + local_350i * 48 + local_358h * 12) -= 32.0f;
                    *(float *)((char *)&local_168 + local_350i * 48 + local_358h * 12) += 32.0f;
                    func_0066C8B0((int)local_308k, (int)&local_170b + local_350i * 48 + local_358h * 12, (int)&local_2C8c + local_350i * 64 + local_358h * 16);
                    if (*(float *)((char *)&local_2BCf + local_350i * 64 + local_358h * 16) > 0.0) {
                        local_360h = 1.0f / *(float *)((char *)&local_2BCf + local_350i * 64 + local_358h * 16);
                        *(float *)((char *)&local_2C8c + local_350i * 64 + local_358h * 16) *= local_360h;
                        *(float *)((char *)&local_2C4c + local_350i * 64 + local_358h * 16) *= local_360h;
                        *(float *)((char *)&local_2C0c + local_350i * 64 + local_358h * 16) *= local_360h;
                        if (local_358h >> 1) {
                            if (D_00978A68) {
                                *(int *)((char *)&local_1B0n + local_350i * 16 + local_358h * 4) = 0x7fff7f7f;
                            } else {
                                *(int *)((char *)&local_1B0n + local_350i * 16 + local_358h * 4) = 255 - D_00EB2E08 * 4 << 24 | 0xff7f7f;
                            }
                        } else {
                            *(int *)((char *)&local_1B0n + local_350i * 16 + local_358h * 4) = 0xff7f7f;
                        }
                    } else {
                        local_35Co = 1;
                    }
                }
            }
            if (!local_35Co && (!D_00978A68 && func_0066DC3B(8, D_00EB1E60))) {
                local_364g = (S_007907CE_m364 *)D_00EB1E60->f70;
                local_364g->f00 = *(int *)&local_2C8c;
                local_364g->f04 = *(int *)&local_2C4c;
                local_364g->f08 = *(int *)&local_2C0c;
                local_364g->f0C = *(int *)&local_2BCf;
                local_364g->f10 = local_1B0n;
                local_368g = (S_007907CE_m368 *)((int)D_00EB1E60->f70 + 32);
                local_368g->f00 = local_2B8c;
                local_368g->f04 = local_2B4p;
                local_368g->f08 = local_2B0a;
                local_368g->f0C = local_2ACd;
                local_368g->f10 = local_1ACb;
                local_36Cj = (S_007907CE_m36C *)((int)D_00EB1E60->f70 + 64);
                local_36Cj->f00 = local_2A8p;
                local_36Cj->f04 = local_2A4a;
                local_36Cj->f08 = local_2A0a;
                local_36Cj->f0C = local_29Cj;
                local_36Cj->f10 = local_1A8n;
                local_370g = (S_007907CE_m370 *)((int)D_00EB1E60->f70 + 96);
                local_370g->f00 = local_2A8p;
                local_370g->f04 = local_2A4a;
                local_370g->f08 = local_2A0a;
                local_370g->f0C = local_29Cj;
                local_370g->f10 = local_1A8n;
                local_374g = (S_007907CE_m374 *)((int)D_00EB1E60->f70 + 128);
                local_374g->f00 = local_2B8c;
                local_374g->f04 = local_2B4p;
                local_374g->f08 = local_2B0a;
                local_374g->f0C = local_2ACd;
                local_374g->f10 = local_1ACb;
                local_378g = (S_007907CE_m378 *)((int)D_00EB1E60->f70 + 160);
                local_378g->f00 = local_298f;
                local_378g->f04 = local_294g;
                local_378g->f08 = local_290g;
                local_378g->f0C = local_28Cj;
                local_378g->f10 = local_1A4o;
                local_37Cj = (S_007907CE_m37C *)((int)D_00EB1E60->f70 + 192);
                local_37Cj->f00 = local_288g;
                local_37Cj->f04 = local_284g;
                local_37Cj->f08 = local_280h;
                local_37Cj->f0C = local_27Ck;
                local_37Cj->f10 = local_1A0o;
                local_380g = (S_007907CE_m380 *)((int)D_00EB1E60->f70 + 224);
                local_380g->f00 = local_278h;
                local_380g->f04 = local_274h;
                local_380g->f08 = local_270h;
                local_380g->f0C = local_26Cl;
                local_380g->f10 = local_19Ch;
                local_384g = (S_007907CE_m384 *)((int)D_00EB1E60->f70 + 256);
                local_384g->f00 = local_268h;
                local_384g->f04 = local_264h;
                local_384g->f08 = local_260i;
                local_384g->f0C = local_25C;
                local_384g->f10 = local_198d;
                local_388g = (S_007907CE_m388 *)((int)D_00EB1E60->f70 + 288);
                local_388g->f00 = local_268h;
                local_388g->f04 = local_264h;
                local_388g->f08 = local_260i;
                local_388g->f0C = local_25C;
                local_388g->f10 = local_198d;
                local_38Cj = (S_007907CE_m38C *)((int)D_00EB1E60->f70 + 320);
                local_38Cj->f00 = local_278h;
                local_38Cj->f04 = local_274h;
                local_38Cj->f08 = local_270h;
                local_38Cj->f0C = local_26Cl;
                local_38Cj->f10 = local_19Ch;
                local_390f = (S_007907CE_m390 *)((int)D_00EB1E60->f70 + 352);
                local_390f->f00 = local_258h;
                local_390f->f04 = local_254i;
                local_390f->f08 = local_250i;
                local_390f->f0C = local_24Ci;
                local_390f->f10 = local_194e;
                local_394f = (S_007907CE_m394 *)((int)D_00EB1E60->f70 + 384);
                local_394f->f00 = local_248f;
                local_394f->f04 = local_244;
                local_394f->f08 = local_240f;
                local_394f->f0C = local_23Ci;
                local_394f->f10 = local_190e;
                local_398e = (S_007907CE_m398 *)((int)D_00EB1E60->f70 + 416);
                local_398e->f00 = local_238;
                local_398e->f04 = local_234f;
                local_398e->f08 = local_230f;
                local_398e->f0C = local_22Cj;
                local_398e->f10 = local_18C;
                local_39Ci = (S_007907CE_m39C *)((int)D_00EB1E60->f70 + 448);
                local_39Ci->f00 = local_228f;
                local_39Ci->f04 = local_224f;
                local_39Ci->f08 = local_220g;
                local_39Ci->f0C = local_21Cj;
                local_39Ci->f10 = local_188e;
                local_3A0d = (S_007907CE_m3A0 *)((int)D_00EB1E60->f70 + 480);
                local_3A0d->f00 = local_228f;
                local_3A0d->f04 = local_224f;
                local_3A0d->f08 = local_220g;
                local_3A0d->f0C = local_21Cj;
                local_3A0d->f10 = local_188e;
                local_3A4d = (S_007907CE_m3A4 *)((int)D_00EB1E60->f70 + 512);
                local_3A4d->f00 = local_238;
                local_3A4d->f04 = local_234f;
                local_3A4d->f08 = local_230f;
                local_3A4d->f0C = local_22Cj;
                local_3A4d->f10 = local_18C;
                local_3A8c = (S_007907CE_m3A8 *)((int)D_00EB1E60->f70 + 544);
                local_3A8c->f00 = local_218g;
                local_3A8c->f04 = local_214h;
                local_3A8c->f08 = local_210h;
                local_3A8c->f0C = local_20Ck;
                local_3A8c->f10 = local_184e;
                local_3ACg = (S_007907CE_m3AC *)((int)D_00EB1E60->f70 + 576);
                local_3ACg->f00 = local_208h;
                local_3ACg->f04 = local_204h;
                local_3ACg->f08 = local_200h;
                local_3ACg->f0C = local_1FCb;
                local_3ACg->f10 = local_180e;
                local_3B0d = (S_007907CE_m3B0 *)((int)D_00EB1E60->f70 + 608);
                local_3B0d->f00 = local_1F8o;
                local_3B0d->f04 = local_1F4o;
                local_3B0d->f08 = local_1F0p;
                local_3B0d->f0C = local_1ECc;
                local_3B0d->f10 = local_17Ch;
                local_3B4c = (S_007907CE_m3B4 *)((int)D_00EB1E60->f70 + 640);
                local_3B4c->f00 = local_1E8o;
                local_3B4c->f04 = local_1E4p;
                local_3B4c->f08 = local_1E0m;
                local_3B4c->f0C = local_1DCp;
                local_3B4c->f10 = local_178b;
                local_3B8c = (S_007907CE_m3B8 *)((int)D_00EB1E60->f70 + 672);
                local_3B8c->f00 = local_1E8o;
                local_3B8c->f04 = local_1E4p;
                local_3B8c->f08 = local_1E0m;
                local_3B8c->f0C = local_1DCp;
                local_3B8c->f10 = local_178b;
                local_3BCf = (S_007907CE_m3BC *)((int)D_00EB1E60->f70 + 704);
                local_3BCf->f00 = local_1F8o;
                local_3BCf->f04 = local_1F4o;
                local_3BCf->f08 = local_1F0p;
                local_3BCf->f0C = local_1ECc;
                local_3BCf->f10 = local_17Ch;
                local_3C0c = (S_007907CE_m3C0 *)((int)D_00EB1E60->f70 + 736);
                local_3C0c->f00 = local_1D8m;
                local_3C0c->f04 = local_1D4m;
                local_3C0c->f08 = local_1D0m;
                local_3C0c->f0C = local_1CCp;
                local_3C0c->f10 = local_174;
            }
            local_35Co = 0;
            local_98j = 0;
        }
    }
    D_00EB2E08++;
}

/* @draft 0x0079216B ff7 func_0079216B */
void func_0079216B(S_0040AA70_m8 *arg0)
{
    func_00660965(1, arg0);
    func_0066E00A(D_00EB1E64, arg0);
    func_0066070A(14, 1, arg0);
    func_0066E00A(D_00EB1E60, arg0);
    func_0066070A(14, 0, arg0);
    func_00660965(0, arg0);
}
