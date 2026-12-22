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

struct SubCorner {
    float x, y, z;
};

/* One point of the ground, and one row of them. */
struct SubGridPoint {
    /* 0x00 */ SubCorner pos;
    /* 0x0C */ u8 color[4];
};
typedef SubGridPoint SubGridRow[64];

struct SubScreenPoint {
    float x, y, z, w;
};

/* WHAT IT DOES: Draws the markers of flagged cells that the ring of the sonar
 *      passes, and four walls around each such cell.
 * HOW: The ring's radius grows with every frame until it is out of range. Each
 *      marker is eight triangles between six points. Those whose distance lies
 *      in the ring are projected and added to the triangle list. The cell gets
 *      four walls of four corners each, two at height 1023 and two at the top of
 *      the marker's own cell; on the rim of the map, where the next cell is
 *      missing, the corners are worked out instead. The walls are added only if
 *      all 16 corners lie in front of the camera and D_00978A68 is zero. They
 *      fade with the ring's age.
 * Entry: nothing. Exit: nothing; the ring's radius and age are changed. */
/* @implements 0x007907CE ff7 func_007907CE */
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
    SubScreenPoint screenPos[4][4];
    int local_1C8m;
    int local_1C4m;
    int local_1C0m;
    u32 local_1BCp;
    u32 local_1B8m;
    int local_1B4m;
    int color[4][4];
    SubCorner corners[4][4];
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
            corners[0][2] = ((SubGridRow *)D_00ECBC70)[local_34Cl][local_348].pos;
            corners[0][0] = corners[0][2];
            corners[0][3] = ((SubGridRow *)D_00ECBC70)[local_34Cl + 1][local_348].pos;
            corners[0][1] = corners[0][3];
            corners[0][1].y = 1023.0f;
            corners[0][0].y = corners[0][1].y;
            corners[0][3].y = local_354;
            corners[0][2].y = corners[0][3].y;
            corners[1][2] = ((SubGridRow *)D_00ECBC70)[local_34Cl + 1][local_348].pos;
            corners[1][0] = corners[1][2];
            corners[1][3] = ((SubGridRow *)D_00ECBC70)[local_34Cl + 1][local_348 + 1].pos;
            corners[1][1] = corners[1][3];
            corners[1][1].y = 1023.0f;
            corners[1][0].y = corners[1][1].y;
            corners[1][3].y = local_354;
            corners[1][2].y = corners[1][3].y;
            corners[2][2] = ((SubGridRow *)D_00ECBC70)[local_34Cl + 1][local_348 + 1].pos;
            corners[2][0] = corners[2][2];
            corners[2][3] = ((SubGridRow *)D_00ECBC70)[local_34Cl][local_348 + 1].pos;
            corners[2][1] = corners[2][3];
            corners[2][1].y = 1023.0f;
            corners[2][0].y = corners[2][1].y;
            corners[2][3].y = local_354;
            corners[2][2].y = corners[2][3].y;
            corners[3][2] = ((SubGridRow *)D_00ECBC70)[local_34Cl][local_348 + 1].pos;
            corners[3][0] = corners[3][2];
            corners[3][3] = ((SubGridRow *)D_00ECBC70)[local_34Cl][local_348].pos;
            corners[3][1] = corners[3][3];
            corners[3][1].y = 1023.0f;
            corners[3][0].y = corners[3][1].y;
            corners[3][3].y = local_354;
            corners[3][2].y = corners[3][3].y;
            if (local_348 == 63) {
                corners[3][2].x = corners[0][0].x + 64.0f;
                corners[3][0].x = corners[3][2].x;
                corners[1][3].x = corners[3][0].x;
                corners[1][1].x = corners[1][3].x;
                corners[2][3].x = corners[1][1].x;
                corners[2][2].x = corners[2][3].x;
                corners[2][1].x = corners[2][2].x;
                corners[2][0].x = corners[2][1].x;
                corners[2][2].z = corners[0][1].z;
                corners[2][0].z = corners[2][2].z;
                corners[1][3].z = corners[2][0].z;
                corners[1][2].z = corners[1][3].z;
                corners[1][1].z = corners[1][2].z;
                corners[1][0].z = corners[1][1].z;
                corners[2][2].z = corners[0][2].z;
                corners[2][1].z = corners[2][2].z;
                corners[3][3].z = corners[2][1].z;
                corners[3][2].z = corners[3][3].z;
                corners[3][1].z = corners[3][2].z;
                corners[3][0].z = corners[3][1].z;
            }
            if (local_34Cl == 63) {
                corners[2][2].z = corners[3][0].z - 64.0f;
                corners[2][0].z = corners[2][2].z;
                corners[0][3].z = corners[2][0].z;
                corners[0][1].z = corners[0][3].z;
                corners[1][3].z = corners[0][1].z;
                corners[1][2].z = corners[1][3].z;
                corners[1][1].z = corners[1][2].z;
                corners[1][0].z = corners[1][1].z;
                corners[1][3].x = corners[3][0].x;
                corners[1][1].x = corners[1][3].x;
                corners[2][3].x = corners[1][1].x;
                corners[2][2].x = corners[2][3].x;
                corners[2][1].x = corners[2][2].x;
                corners[2][0].x = corners[2][1].x;
                corners[1][2].x = corners[3][1].x;
                corners[1][0].x = corners[1][2].x;
                corners[0][3].x = corners[1][0].x;
                corners[0][2].x = corners[0][3].x;
                corners[0][1].x = corners[0][2].x;
                corners[0][0].x = corners[0][1].x;
            }
            for (local_350i = 0; local_350i < 4 && !local_35Co; local_350i++) {
                for (local_358h = 0; local_358h < 4 && !local_35Co; local_358h++) {
                    corners[local_350i][local_358h].x -= 32.0f;
                    corners[local_350i][local_358h].z += 32.0f;
                    func_0066C8B0((int)local_308k, (int)&corners[local_350i][local_358h], (int)&screenPos[local_350i][local_358h]);
                    if (screenPos[local_350i][local_358h].w > 0.0) {
                        local_360h = 1.0f / screenPos[local_350i][local_358h].w;
                        screenPos[local_350i][local_358h].x *= local_360h;
                        screenPos[local_350i][local_358h].y *= local_360h;
                        screenPos[local_350i][local_358h].z *= local_360h;
                        if (local_358h >> 1) {
                            if (D_00978A68) {
                                color[local_350i][local_358h] = 0x7fff7f7f;
                            } else {
                                color[local_350i][local_358h] = 255 - D_00EB2E08 * 4 << 24 | 0xff7f7f;
                            }
                        } else {
                            color[local_350i][local_358h] = 0xff7f7f;
                        }
                    } else {
                        local_35Co = 1;
                    }
                }
            }
            if (!local_35Co && (!D_00978A68 && func_0066DC3B(8, D_00EB1E60))) {
                local_364g = (S_007907CE_m364 *)D_00EB1E60->f70;
                local_364g->f00 = *(int *)&screenPos[0][0].x;
                local_364g->f04 = *(int *)&screenPos[0][0].y;
                local_364g->f08 = *(int *)&screenPos[0][0].z;
                local_364g->f0C = *(int *)&screenPos[0][0].w;
                local_364g->f10 = color[0][0];
                local_368g = (S_007907CE_m368 *)((int)D_00EB1E60->f70 + 32);
                local_368g->f00 = *(int *)&screenPos[0][1].x;
                local_368g->f04 = *(int *)&screenPos[0][1].y;
                local_368g->f08 = *(int *)&screenPos[0][1].z;
                local_368g->f0C = *(int *)&screenPos[0][1].w;
                local_368g->f10 = color[0][1];
                local_36Cj = (S_007907CE_m36C *)((int)D_00EB1E60->f70 + 64);
                local_36Cj->f00 = *(int *)&screenPos[0][2].x;
                local_36Cj->f04 = *(int *)&screenPos[0][2].y;
                local_36Cj->f08 = *(int *)&screenPos[0][2].z;
                local_36Cj->f0C = *(int *)&screenPos[0][2].w;
                local_36Cj->f10 = color[0][2];
                local_370g = (S_007907CE_m370 *)((int)D_00EB1E60->f70 + 96);
                local_370g->f00 = *(int *)&screenPos[0][2].x;
                local_370g->f04 = *(int *)&screenPos[0][2].y;
                local_370g->f08 = *(int *)&screenPos[0][2].z;
                local_370g->f0C = *(int *)&screenPos[0][2].w;
                local_370g->f10 = color[0][2];
                local_374g = (S_007907CE_m374 *)((int)D_00EB1E60->f70 + 128);
                local_374g->f00 = *(int *)&screenPos[0][1].x;
                local_374g->f04 = *(int *)&screenPos[0][1].y;
                local_374g->f08 = *(int *)&screenPos[0][1].z;
                local_374g->f0C = *(int *)&screenPos[0][1].w;
                local_374g->f10 = color[0][1];
                local_378g = (S_007907CE_m378 *)((int)D_00EB1E60->f70 + 160);
                local_378g->f00 = *(int *)&screenPos[0][3].x;
                local_378g->f04 = *(int *)&screenPos[0][3].y;
                local_378g->f08 = *(int *)&screenPos[0][3].z;
                local_378g->f0C = *(int *)&screenPos[0][3].w;
                local_378g->f10 = color[0][3];
                local_37Cj = (S_007907CE_m37C *)((int)D_00EB1E60->f70 + 192);
                local_37Cj->f00 = *(int *)&screenPos[1][0].x;
                local_37Cj->f04 = *(int *)&screenPos[1][0].y;
                local_37Cj->f08 = *(int *)&screenPos[1][0].z;
                local_37Cj->f0C = *(int *)&screenPos[1][0].w;
                local_37Cj->f10 = color[1][0];
                local_380g = (S_007907CE_m380 *)((int)D_00EB1E60->f70 + 224);
                local_380g->f00 = *(int *)&screenPos[1][1].x;
                local_380g->f04 = *(int *)&screenPos[1][1].y;
                local_380g->f08 = *(int *)&screenPos[1][1].z;
                local_380g->f0C = *(int *)&screenPos[1][1].w;
                local_380g->f10 = color[1][1];
                local_384g = (S_007907CE_m384 *)((int)D_00EB1E60->f70 + 256);
                local_384g->f00 = *(int *)&screenPos[1][2].x;
                local_384g->f04 = *(int *)&screenPos[1][2].y;
                local_384g->f08 = *(int *)&screenPos[1][2].z;
                local_384g->f0C = *(int *)&screenPos[1][2].w;
                local_384g->f10 = color[1][2];
                local_388g = (S_007907CE_m388 *)((int)D_00EB1E60->f70 + 288);
                local_388g->f00 = *(int *)&screenPos[1][2].x;
                local_388g->f04 = *(int *)&screenPos[1][2].y;
                local_388g->f08 = *(int *)&screenPos[1][2].z;
                local_388g->f0C = *(int *)&screenPos[1][2].w;
                local_388g->f10 = color[1][2];
                local_38Cj = (S_007907CE_m38C *)((int)D_00EB1E60->f70 + 320);
                local_38Cj->f00 = *(int *)&screenPos[1][1].x;
                local_38Cj->f04 = *(int *)&screenPos[1][1].y;
                local_38Cj->f08 = *(int *)&screenPos[1][1].z;
                local_38Cj->f0C = *(int *)&screenPos[1][1].w;
                local_38Cj->f10 = color[1][1];
                local_390f = (S_007907CE_m390 *)((int)D_00EB1E60->f70 + 352);
                local_390f->f00 = *(int *)&screenPos[1][3].x;
                local_390f->f04 = *(int *)&screenPos[1][3].y;
                local_390f->f08 = *(int *)&screenPos[1][3].z;
                local_390f->f0C = *(int *)&screenPos[1][3].w;
                local_390f->f10 = color[1][3];
                local_394f = (S_007907CE_m394 *)((int)D_00EB1E60->f70 + 384);
                local_394f->f00 = *(int *)&screenPos[2][0].x;
                local_394f->f04 = *(int *)&screenPos[2][0].y;
                local_394f->f08 = *(int *)&screenPos[2][0].z;
                local_394f->f0C = *(int *)&screenPos[2][0].w;
                local_394f->f10 = color[2][0];
                local_398e = (S_007907CE_m398 *)((int)D_00EB1E60->f70 + 416);
                local_398e->f00 = *(int *)&screenPos[2][1].x;
                local_398e->f04 = *(int *)&screenPos[2][1].y;
                local_398e->f08 = *(int *)&screenPos[2][1].z;
                local_398e->f0C = *(int *)&screenPos[2][1].w;
                local_398e->f10 = color[2][1];
                local_39Ci = (S_007907CE_m39C *)((int)D_00EB1E60->f70 + 448);
                local_39Ci->f00 = *(int *)&screenPos[2][2].x;
                local_39Ci->f04 = *(int *)&screenPos[2][2].y;
                local_39Ci->f08 = *(int *)&screenPos[2][2].z;
                local_39Ci->f0C = *(int *)&screenPos[2][2].w;
                local_39Ci->f10 = color[2][2];
                local_3A0d = (S_007907CE_m3A0 *)((int)D_00EB1E60->f70 + 480);
                local_3A0d->f00 = *(int *)&screenPos[2][2].x;
                local_3A0d->f04 = *(int *)&screenPos[2][2].y;
                local_3A0d->f08 = *(int *)&screenPos[2][2].z;
                local_3A0d->f0C = *(int *)&screenPos[2][2].w;
                local_3A0d->f10 = color[2][2];
                local_3A4d = (S_007907CE_m3A4 *)((int)D_00EB1E60->f70 + 512);
                local_3A4d->f00 = *(int *)&screenPos[2][1].x;
                local_3A4d->f04 = *(int *)&screenPos[2][1].y;
                local_3A4d->f08 = *(int *)&screenPos[2][1].z;
                local_3A4d->f0C = *(int *)&screenPos[2][1].w;
                local_3A4d->f10 = color[2][1];
                local_3A8c = (S_007907CE_m3A8 *)((int)D_00EB1E60->f70 + 544);
                local_3A8c->f00 = *(int *)&screenPos[2][3].x;
                local_3A8c->f04 = *(int *)&screenPos[2][3].y;
                local_3A8c->f08 = *(int *)&screenPos[2][3].z;
                local_3A8c->f0C = *(int *)&screenPos[2][3].w;
                local_3A8c->f10 = color[2][3];
                local_3ACg = (S_007907CE_m3AC *)((int)D_00EB1E60->f70 + 576);
                local_3ACg->f00 = *(int *)&screenPos[3][0].x;
                local_3ACg->f04 = *(int *)&screenPos[3][0].y;
                local_3ACg->f08 = *(int *)&screenPos[3][0].z;
                local_3ACg->f0C = *(int *)&screenPos[3][0].w;
                local_3ACg->f10 = color[3][0];
                local_3B0d = (S_007907CE_m3B0 *)((int)D_00EB1E60->f70 + 608);
                local_3B0d->f00 = *(int *)&screenPos[3][1].x;
                local_3B0d->f04 = *(int *)&screenPos[3][1].y;
                local_3B0d->f08 = *(int *)&screenPos[3][1].z;
                local_3B0d->f0C = *(int *)&screenPos[3][1].w;
                local_3B0d->f10 = color[3][1];
                local_3B4c = (S_007907CE_m3B4 *)((int)D_00EB1E60->f70 + 640);
                local_3B4c->f00 = *(int *)&screenPos[3][2].x;
                local_3B4c->f04 = *(int *)&screenPos[3][2].y;
                local_3B4c->f08 = *(int *)&screenPos[3][2].z;
                local_3B4c->f0C = *(int *)&screenPos[3][2].w;
                local_3B4c->f10 = color[3][2];
                local_3B8c = (S_007907CE_m3B8 *)((int)D_00EB1E60->f70 + 672);
                local_3B8c->f00 = *(int *)&screenPos[3][2].x;
                local_3B8c->f04 = *(int *)&screenPos[3][2].y;
                local_3B8c->f08 = *(int *)&screenPos[3][2].z;
                local_3B8c->f0C = *(int *)&screenPos[3][2].w;
                local_3B8c->f10 = color[3][2];
                local_3BCf = (S_007907CE_m3BC *)((int)D_00EB1E60->f70 + 704);
                local_3BCf->f00 = *(int *)&screenPos[3][1].x;
                local_3BCf->f04 = *(int *)&screenPos[3][1].y;
                local_3BCf->f08 = *(int *)&screenPos[3][1].z;
                local_3BCf->f0C = *(int *)&screenPos[3][1].w;
                local_3BCf->f10 = color[3][1];
                local_3C0c = (S_007907CE_m3C0 *)((int)D_00EB1E60->f70 + 736);
                local_3C0c->f00 = *(int *)&screenPos[3][3].x;
                local_3C0c->f04 = *(int *)&screenPos[3][3].y;
                local_3C0c->f08 = *(int *)&screenPos[3][3].z;
                local_3C0c->f0C = *(int *)&screenPos[3][3].w;
                local_3C0c->f10 = color[3][3];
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
