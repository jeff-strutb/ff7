#include "game.h"

#pragma pack(push, 1)
/* one line of the standings while they are sorted */
typedef struct RaceRank {
    int racer; /* 0x0 */
    int key;   /* 0x4: f70 of the racer, or f82 plus ten */
} RaceRank;
#pragma pack(pop)

/* WHAT IT DOES: Draws the race display: the standings, the racers' marks on the course map and a bar.
 * HOW: Every 16th frame the six racers are sorted by f70 when f7E is set, else by f82 plus ten, and the pictures of the
 *      standings are set up in that order, in one of two sizes. Every frame the standings and the marks of the racers
 *      without f7E are drawn. When D_00E62710 is set, a bar shows the first racer's f68 as a part of f6C.
 * Entry: nothing. Exit: nothing; the drawing records and the count D_00E626F0 are changed. */
/* @implements 0x00764460 ff7 func_00764460 */
void func_00764460(void)
{
    int local_50j;
    u32 local_4Cj;
    u32 local_48h;
    S_00764460_m44 *local_44f;
    RaceRank ranks[6];
    RaceRank tmp;
    int local_8h;
    S_00764460_m4 *local_4i;

    if (!(D_00E62600 % 16)) {
        for (local_48h = 0; local_48h < 6; local_48h++) {
            if (D_00E62740[local_48h].f7E) {
                ranks[local_48h].key = D_00E62740[local_48h].f70;
            } else {
                ranks[local_48h].key = D_00E62740[local_48h].f82 + 10;
            }
            ranks[local_48h].racer = local_48h;
        }
        for (local_48h = 0; local_48h < 6; local_48h++) {
            for (local_4Cj = 0; local_4Cj < 5; local_4Cj++) {
                if (ranks[local_4Cj].key > ranks[local_4Cj + 1].key) {
                    tmp = ranks[local_4Cj];
                    ranks[local_4Cj] = ranks[local_4Cj + 1];
                    ranks[local_4Cj + 1] = tmp;
                }
            }
        }
        for (local_48h = 0; local_48h < 6; local_48h++) {
            local_44f = (S_00764460_m44 *)(ranks[local_48h].racer * 164 + (int)&D_00E62740[0].f00);
            D_00E62C58[local_48h].f00 = 17;
            D_00E62C58[local_48h].f06 = 128;
            D_00E62C58[local_48h].f05 = 128;
            D_00E62C58[local_48h].f04 = 128;
            D_00E62E20[local_48h].f00 = 16;
            if (D_00E62710) {
                D_00E62C58[local_48h].f14 = local_48h * 40 + 8;
                D_00E62E20[local_48h].f14 = D_00E62C58[local_48h].f14 + 8;
                D_00E62E20[local_48h].f16 = D_009601D8[local_48h];
                D_00E62C58[local_48h].f16 = D_00E62E20[local_48h].f16 + 22;
            } else {
                D_00E62C58[local_48h].f14 = local_48h * 50 + 16;
                D_00E62E20[local_48h].f14 = D_00E62C58[local_48h].f14 + 8;
                D_00E62E20[local_48h].f16 = D_009601D8[local_48h] + 140;
                D_00E62C58[local_48h].f16 = D_00E62E20[local_48h].f16 + 22;
            }
            if (D_00E2D054 == 2) {
                if (local_44f->f92 < 3) {
                    D_00E62E20[local_48h].f08 = local_44f->f92 * 48;
                    D_00E62E20[local_48h].f0A = 0;
                    D_00E62E20[local_48h].f10 = 0;
                } else {
                    D_00E62E20[local_48h].f08 = (local_44f->f92 - 3) * 48;
                    D_00E62E20[local_48h].f0A = 48;
                    D_00E62E20[local_48h].f10 = 0x3ec00000;
                }
                D_00E62E20[local_48h].f0C = D_009601F0[local_44f->f92];
                D_00E62E20[local_48h].f2C = 24;
                D_00E62E20[local_48h].f28 = 24;
                D_00E62E20[local_48h].f40 = 0x42400000;
                D_00E62E20[local_48h].f3C = 0x42400000;
                D_00E62E20[local_48h].f34 = D_00960228;
                D_00E62E20[local_48h].f38 = D_0096022C;
                if (local_44f->f7E) {
                    D_00E62C58[local_48h].f0C = D_00960208[D_0095FF7C[local_44f->f70]];
                    if (D_0095FF7C[local_44f->f70] < 4) {
                        D_00E62C58[local_48h].f0A = 0;
                        D_00E62C58[local_48h].f10 = 0;
                        D_00E62C58[local_48h].f08 = D_0095FF7C[local_44f->f70] * 64;
                    } else {
                        D_00E62C58[local_48h].f0A = 64;
                        D_00E62C58[local_48h].f10 = 0x3f000000;
                        D_00E62C58[local_48h].f08 = (D_0095FF7C[local_44f->f70] - 4) * 64;
                    }
                } else {
                    D_00E62C58[local_48h].f0C = D_00960208[D_0095FF68[local_44f->f80]];
                    if (D_0095FF68[local_44f->f80] < 4) {
                        D_00E62C58[local_48h].f08 = D_0095FF68[local_44f->f80] * 64;
                        D_00E62C58[local_48h].f0A = 0;
                        D_00E62C58[local_48h].f10 = 0;
                    } else {
                        D_00E62C58[local_48h].f08 = (D_0095FF68[local_44f->f80] - 4) * 64;
                        D_00E62C58[local_48h].f0A = 64;
                        D_00E62C58[local_48h].f10 = 0x3f000000;
                    }
                }
                D_00E62E20[local_48h].f30 = 0;
                D_00E62C58[local_48h].f30 = D_00E62E08[local_44f->f92];
                D_00E62C58[local_48h].f28 = 31;
                D_00E62C58[local_48h].f2C = 32;
                D_00E62C58[local_48h].f3C = 0x427c0000;
                D_00E62C58[local_48h].f40 = 0x42800000;
                D_00E62C58[local_48h].f34 = D_00960230;
                D_00E62C58[local_48h].f38 = D_00960234;
            } else {
                D_00E62E20[local_48h].f08 = local_44f->f92 * 24;
                D_00E62E20[local_48h].f0A = 0;
                D_00E62E20[local_48h].f0C = D_00960238[local_44f->f92];
                D_00E62E20[local_48h].f10 = 0;
                D_00E62E20[local_48h].f2C = 24;
                D_00E62E20[local_48h].f28 = 24;
                D_00E62E20[local_48h].f40 = 0x41c00000;
                D_00E62E20[local_48h].f3C = 0x41c00000;
                D_00E62E20[local_48h].f34 = D_00960270;
                D_00E62E20[local_48h].f38 = D_00960274;
                if (local_44f->f7E) {
                    D_00E62C58[local_48h].f08 = D_0095FF7C[local_44f->f70] * 32;
                    D_00E62C58[local_48h].f0C = D_00960250[D_0095FF7C[local_44f->f70]];
                } else {
                    D_00E62C58[local_48h].f0C = D_00960250[D_0095FF68[local_44f->f80]];
                    D_00E62C58[local_48h].f08 = D_0095FF68[local_44f->f80] * 32;
                }
                D_00E62C58[local_48h].f0A = 0;
                D_00E62C58[local_48h].f10 = 0;
                D_00E62E20[local_48h].f30 = 0;
                D_00E62C58[local_48h].f30 = D_00E62E08[local_44f->f92];
                D_00E62C58[local_48h].f28 = 31;
                D_00E62C58[local_48h].f2C = 32;
                D_00E62C58[local_48h].f3C = 0x41f80000;
                D_00E62C58[local_48h].f40 = 0x42000000;
                D_00E62C58[local_48h].f34 = D_00960278;
                D_00E62C58[local_48h].f38 = D_0096027C;
            }
        }
    }
    if (D_00E62710) {
        if (D_00E62740[0].f60) {
            func_00770619(D_00E2D0A0);
        } else {
            func_00770619((S_00770619_8 *)((int)D_00E2D0A0 + 72));
        }
        D_00E626F0++;
    }
    for (local_8h = 0; local_8h < 6; local_8h++) {
        if (D_00E62620) {
            local_50j = D_00E62600 & 8;
            if (local_50j) {
                D_00E2D09C->f30 = 0;
            } else {
                D_00E2D09C->f30 = 1;
            }
            if (!D_00E62710) {
                D_00E2D09C->f16 = 166;
                D_00E2D09C->f14 = 23;
            }
            func_00770619((S_00770619_8 *)D_00E2D09C);
            D_00E626F0++;
            if (local_50j) {
                D_00E2D09C->f78 = 0;
            } else {
                D_00E2D09C->f78 = 1;
            }
            if (!D_00E62710) {
                D_00E2D09C->f5E = 174;
                D_00E2D09C->f5C = 71;
            }
            func_00770619((S_00770619_8 *)((int)D_00E2D09C + 72));
            D_00E626F0++;
        }
        if (D_00E626E0) {
            func_00770619((S_00770619_8 *)(local_8h * 72 + (int)&D_00E62E20[0].f00));
            D_00E626F0++;
            func_00770619((S_00770619_8 *)(local_8h * 72 + (int)&D_00E62C58[0].f00));
            D_00E626F0++;
        }
        local_4i = (S_00764460_m4 *)(local_8h * 164 + (int)&D_00E62740[0].f00);
        if (local_4i->f7E) {
            continue;
        }
        D_00E2CD40[local_8h].f1C = local_4i->f10 / 650 + 282;
        D_00E2CD40[local_8h].f14 = D_00E2CD40[local_8h].f1C;
        D_00E2CD40[local_8h].f20 = *(s16 *)((char *)D_00E626D8 + local_8h * 24 + 0x186b8) + 3;
        D_00E2CD40[local_8h].f18 = D_00E2CD40[local_8h].f20;
        D_00E2CD40[local_8h].f1A = local_4i->f14 / 610 + 40;
        D_00E2CD40[local_8h].f16 = D_00E2CD40[local_8h].f1A;
        D_00E2CD40[local_8h].f22 = D_00E2CD40[local_8h].f16 + 3;
        D_00E2CD40[local_8h].f1E = D_00E2CD40[local_8h].f22;
        D_00E2CD40[local_8h].f2C = 3;
        D_00E2CD40[local_8h].f28 = 3;
        if (local_8h == D_00E62C0C && D_00E62600 & 8) {
            D_00E2CD40[local_8h].f04 = D_0095FF38[local_8h].f00;
            D_00E2CD40[local_8h].f05 = D_0095FF38[local_8h].f01;
            D_00E2CD40[local_8h].f06 = D_0095FF38[local_8h].f02;
        } else {
            D_00E2CD40[local_8h].f04 = D_0095FF38[local_8h].f00 / 2;
            D_00E2CD40[local_8h].f05 = D_0095FF38[local_8h].f01 / 2;
            D_00E2CD40[local_8h].f06 = D_0095FF38[local_8h].f02 / 2;
        }
        if (local_8h == D_00E62C0C) {
            D_00E2CD40[local_8h].f24 = 0x3e6147ae;
        } else {
            D_00E2CD40[local_8h].f24 = 0x3e6b851f;
        }
        func_00770980((S_00770980_8 *)(local_8h * 72 + (int)&D_00E2CD40[0].f00));
    }
    func_00770619((S_00770619_8 *)&D_00E2CF38);
    local_4i = (S_00764460_m4 *)&D_00E62740[0].f00;
    if (D_00E62710) {
        if (local_4i->f48 && D_00E62600 & 4) {
            D_00E2CFC8 = 23;
        } else {
            D_00E2CFC8 = 22;
        }
        func_00770619((S_00770619_8 *)&D_00E2CFC8);
        local_8h = 208 - local_4i->f68 * 68 / local_4i->f6C;
        if (local_8h > 209) {
            local_8h = 209;
        }
        D_00E2CF9A = local_8h;
        D_00E2CF96 = D_00E2CF9A;
        D_00E2CFAC = D_00E2CFA2 - D_00E2CF9A;
        func_00770980((S_00770980_8 *)&D_00E2CF80);
    }
}

/* @draft 0x00765069 ff7 func_00765069 */
void func_00765069(void)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_10i = 624;
    local_Cd = 250;
    local_8e = 16;
    local_4i = 6;
    D_00E62E08[0] = 0;
    D_00E62E0C = 3;
    D_00E62E10 = 8;
    D_00E62E14 = 5;
    D_00E62E18 = 6;
    D_00E62E1C = 7;
    if (D_00E2CD2C) {
        switch (D_00DB20D5) {
        case 0:
            D_00E62E08[0] = 1;
            break;
        case 1:
            D_00E62E08[0] = 2;
            break;
        case 2:
            D_00E62E08[0] = 3;
            break;
        case 3:
            D_00E62E08[0] = 4;
            break;
        case 4:
            D_00E62E08[0] = 1;
        }
    }
    if (D_00DB20DA) {
        D_00E62E0C = 4;
    }
    if (D_00E62710) {
        *(int *)D_0095FF38 = D_0095FF50[D_00DB20D5];
    }
    if (D_00DB20DA) {
        D_0095FF3E = 128;
        D_0095FF3D = D_0095FF3E;
        D_0095FF3C = D_0095FF3D;
    }
}
