#include "game.h"

/* @draft 0x00561B00 ff7 func_00561B00 */
void func_00561B00(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B665D0) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_0089EAF8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("magic/deth", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B665D0, local_18e);
    }
}

/* @draft 0x00561B90 ff7 func_00561B90 */
int func_00561B90(int arg0, int arg1)
{
    func_00561B00();
    func_00561BAC(arg0, arg1);
    return 0;
}

/* @draft 0x00561BAC ff7 func_00561BAC */
void func_00561BAC(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_00561BF7);
    D_00B65B20 = arg0;
    D_00B66328 = arg1;
    D_00B65698 = 0;
}

/* @draft 0x00561BF7 ff7 func_00561BF7 */
void func_00561BF7(void)
{
    int local_54j[8];
    S_00561BF7_m34 *local_34h;
    s16 local_30i[2];
    s16 local_2Ci;
    int local_28;
    int local_24e;
    int local_20b;
    int local_1Cf;
    s16 local_18a[2];
    s16 local_14n;
    int local_10o;
    int local_Ck;
    int unused_8l[2];

    local_20b = 0;
    for (local_24e = 0; local_20b < 10; local_20b++) {
        if (D_00B65B20 & 1 << local_20b) {
            local_24e++;
            if (local_24e == 1) {
                local_28 = local_20b;
            }
        }
    }
    local_34h = (S_00561BF7_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_34h->f00 = 0xffff;
    if (local_24e == 1 && D_00BD2828[D_00B66328].f23 != 20) {
        local_34h = (S_00561BF7_m34 *)(func_005BEBC0((int)func_00561F1F) * 32 + (int)&D_00BECDC8[0].f00);
        func_005D2D70(local_28, D_00BD2828[local_28].f35, (P_00BADF18 *)((int)local_34h + 4));
        local_1Cf = D_00BD2828[local_28].f12 + 224;
        if (local_1Cf > 0x76c) {
            local_1Cf = 0x76c;
        }
        local_34h->f0C = D_00BD2828[local_28].f160;
        local_34h->f10 = local_1Cf;
        local_34h->f12 = 0;
        local_34h->f18 = 0;
    } else {
        local_34h = (S_00561BF7_m34 *)(func_005BEBC0((int)func_00561F1F) * 32 + (int)&D_00BECDC8[0].f00);
        func_005D2D70(D_00B66328, D_00BD2828[D_00B66328].f35, (P_00BADF18 *)((int)local_34h + 4));
        local_1Cf = D_00BD2828[D_00B66328].f12 + 448;
        if (local_1Cf > 0x76c) {
            local_1Cf = 0x76c;
        }
        local_34h->f10 = local_1Cf;
        local_34h->f12 = 0;
        local_34h->f18 = 1;
        func_005BFE39(D_00B65B20, (S_005BFE39_C *)&D_00B665C8);
        D_00B65688 = D_00B665C8 - local_34h->f04;
        D_00B6568C = 0;
        D_00B65690 = D_00B665CC - local_34h->f08;
        func_00663370((P_00A21A58 *)&D_00B65688, (P_00A21A58 *)&D_00B65688);
        local_34h->f0C = func_005D31B0((P_00A97BB4 *)D_0089EB18, (P_00A97BB4 *)&D_00B65688, (P_00A21A58 *)(int)&local_10o);
        if (local_Ck < 0) {
            local_34h->f0C = -local_34h->f0C;
        }
    }
    local_18a[0] = 0;
    local_18a[1] = local_34h->f0C;
    local_14n = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_18a, (S_00663133_8 *)(int)local_54j);
    local_30i[0] = 0;
    local_30i[1] = 0;
    local_2Ci = -local_1Cf;
    func_006617FF((S_005D2B8F_C *)(int)local_54j, (P_009E5084 *)(int)local_30i, (P_00BADF18 *)(int)local_30i);
    local_34h->f04 += local_30i[0];
    local_34h->f06 += local_30i[1] + 300;
    local_34h->f08 += local_2Ci;
    if (local_34h->f06 > 0) {
        local_34h->f06 = 0;
    }
    *(Block8 *)&D_00B665C0 = *(Block8 *)((char *)local_34h + 4);
    func_005BFF63(40, func_005C0035((P_009E5084 *)((int)local_34h + 4)), 421);
}

/* @draft 0x00561F1F ff7 func_00561F1F */
void func_00561F1F(void)
{
    S_00561F1F_m1C *local_1Ck;
    S_00561F1F_m18 *local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    s16 local_4i;

    if (D_00DB2454) {
    } else {
        local_1Ck = (S_00561F1F_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_1Ck->f02 == 30) {
            if (local_1Ck->f18) {
                local_18f = (S_00561F1F_m18 *)(func_005BEBC0((int)func_00562BD0) * 32 + (int)&D_00BECDC8[0].f00);
            } else {
                local_18f = (S_00561F1F_m18 *)(func_005BEBC0((int)func_00562415) * 32 + (int)&D_00BECDC8[0].f00);
            }
            *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
            local_18f->f0C = local_1Ck->f0C;
        }
        if (local_1Ck->f02 >= 1 && local_1Ck->f02 <= 16) {
            local_10c = D_00B65698;
            local_18f = (S_00561F1F_m18 *)(func_005BEBC0((int)func_00564101) * 32 + (int)&D_00BECDC8[0].f00);
            local_18f->f18 = local_10c;
            local_8g = 0x12aa;
            for (local_Ch = 0; local_Ch < 4; local_Ch++) {
                local_14d = rand() % 0x1000 + 0x800;
                D_00B656A0[local_10c].f00 = local_1Ck->f04 + rand() % 0x708 + (-900);
                D_00B656A0[local_10c].f02 = local_1Ck->f06 - 0xa5a;
                D_00B656A0[local_10c].f04 = local_1Ck->f08 + rand() % 0x708 + (-900);
                D_00B656A0[local_10c].f06 = local_8g * local_14d >> 12;
                local_10c++;
                if (local_10c >= 144) {
                    local_10c = 0;
                }
            }
            D_00B65698 = local_10c;
        }
        if (local_1Ck->f02 >= 6 && local_1Ck->f02 <= 26) {
            local_8g = 0x12aa;
            for (local_Ch = 0; local_Ch < 5; local_Ch++) {
                local_14d = rand() % 0x800 + 0x700;
                local_18f = (S_00561F1F_m18 *)(func_005BEBC0((int)func_00563F2D) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
                local_18f->f06 -= 0x9f6;
                local_18f->f0C = (D_00B65698 + local_Ch & 0xfff) * 64;
                local_18f->f0E = rand() % 28 + 32;
                local_18f->f10 = local_8g * local_14d >> 12;
                local_18f->f12 = rand() % 30 + 28;
                local_18f->f14 = rand() % 60 + 220;
                local_18f->f16 = rand() % 15 + 20;
            }
        }
        if (local_1Ck->f02 >= 21 && local_1Ck->f02 <= 95) {
            local_10c = D_00B65698;
            local_18f = (S_00561F1F_m18 *)(func_005BEBC0((int)func_00563D35) * 32 + (int)&D_00BECDC8[0].f00);
            local_18f->f18 = local_10c;
            local_8g = 0x12aa;
            local_1Ck->f12++;
            if (local_1Ck->f12 >= 5) {
                local_1Ck->f12 = 5;
            }
            for (local_Ch = 0; local_Ch < local_1Ck->f12; local_Ch++) {
                local_14d = rand() % 0xc00 + 0x700;
                D_00B656A0[local_10c].f00 = local_1Ck->f04 + rand() % 0x44c + (-550);
                D_00B656A0[local_10c].f02 = local_1Ck->f06;
                D_00B656A0[local_10c].f04 = local_1Ck->f08 + rand() % 0x44c + (-550);
                D_00B656A0[local_10c].f06 = local_8g * local_14d >> 12;
                local_10c++;
                if (local_10c >= 144) {
                    local_10c = 0;
                }
            }
            D_00B65698 = local_10c;
        }
        if (local_1Ck->f02 < 10) {
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
            local_4i = local_1Ck->f02 * 204;
        } else if (local_1Ck->f02 >= 95) {
            local_4i = 0x800 - (local_1Ck->f02 - 95) * 256;
            if (local_4i < 0) {
                local_4i = 0;
            }
        } else {
            local_4i = 0x800;
        }
        if (local_1Ck->f02 >= 103) {
            local_4i = 0;
            local_1Ck->f00 = 0xffff;
        }
        D_00BF757C = local_4i;
        local_1Ck->f02++;
    }
}

/* @draft 0x00562415 ff7 func_00562415 */
void func_00562415(void)
{
    int unused_40[8];
    S_00562415_m20 *local_20f;
    int unused_1Cc[2];
    int local_14c;
    int local_10a;
    int unused_Cb[2];
    S_004FAA1C_m14 *local_4i;

    local_20f = (S_00562415_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_20f->f02 == 1) {
        local_4i = func_005BFA10(1);
        *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_20f + 4);
        local_4i->f10 = local_20f->f0C + 0x800 & 0xfff;
        func_005BFF63(41, func_005C0035((P_009E5084 *)((int)local_20f + 4)), 420);
    } else if (local_20f->f02 == 55) {
        func_005BFA10(2);
    }
    if (local_20f->f02 > 23 && local_20f->f02 < 40) {
        if (local_20f->f02 < 31) {
            func_00562624(1);
        } else {
            func_00562624(0);
        }
    } else if (local_20f->f02 == 1) {
        D_00B663B0 = 0;
        D_00B663B8 = 0;
        D_00B663B4 = 0;
        for (local_10a = 0; local_10a < 16; local_10a++) {
            D_00B663C0[local_10a].f0E = 0;
        }
    }
    if (local_20f->f02 == 24) {
        func_005BFF63(41, func_005C0035((P_009E5084 *)((int)local_20f + 4)), 419);
    }
    if (local_20f->f02 == 40) {
        local_10a = 0;
        for (local_14c = 0; local_10a < 10; local_10a++) {
            if (D_00B65B20 & 1 << local_10a) {
                func_005C00C8(local_10a);
                if (D_00BEE73C & 1 << local_10a) {
                    local_14c++;
                }
            }
        }
        if (local_14c) {
            func_005BFF63(41, func_005C0035((P_009E5084 *)((int)local_20f + 4)), 424);
        }
    }
    if (local_20f->f02 >= 65) {
        local_20f->f00 = 0xffff;
    }
    local_20f->f02++;
}

/* @draft 0x00562624 ff7 func_00562624 */
void func_00562624(int arg0)
{
    int local_2C;
    int local_28h;
    int unused_24b;
    int local_20g;
    int local_1Ch;
    S_00562624_m18 *local_18b;
    int local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_18b = (S_00562624_m18 *)func_00660AC0(0);
    func_00562B0A(3, 6, (P_009E5084 *)D_00B665D8, (P_00BADF18 *)(int)&local_8h);
    func_00562B0A(3, 6, (P_009E5084 *)D_0089EB10, (P_00BADF18 *)(int)&local_10a);
    if (arg0) {
        local_14p = D_00B663B0;
        local_1Ch = D_00B663B8;
        local_20g = D_00B663B4;
        *(Block8 *)((char *)D_00B663C0 + local_14p * 32) = *(Block8 *)&local_8h;
        *(Block8 *)((char *)D_00B663C0 + local_14p * 32 + 8) = *(Block8 *)&local_10a;
        D_00B663C0[local_14p].f0E = 1;
        local_14p++;
        local_20g++;
        if (local_20g >= 8) {
            local_20g = 8;
        }
        if (local_14p >= 8) {
            local_14p = 0;
        }
        if (local_14p == local_1Ch) {
            D_00B663C0[local_1Ch].f0E = 0;
            local_1Ch++;
            local_20g--;
            if (local_20g < 0) {
                local_20g = 0;
            }
            if (local_1Ch >= 8) {
                local_1Ch = 0;
            }
        }
        D_00B663B0 = local_14p;
        D_00B663B8 = local_1Ch;
        D_00B663B4 = local_20g;
    } else if (D_00B663B8 != D_00B663B0) {
        local_1Ch = D_00B663B8;
        D_00B663C0[local_1Ch].f0E = 0;
        local_1Ch++;
        if (local_1Ch >= 8) {
            local_1Ch = 0;
        }
        D_00B663B8 = local_1Ch;
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    func_00662E1F(104, 40, 40);
    local_18b->fD8 = 16;
    local_18b->fD4 = 16;
    local_20g = D_00B663B8;
    local_2C = D_00B663B4;
    func_00562A85(local_18b, (P_009E5084 *)(local_20g * 32 + (int)&D_00B663C0[0].f00), (P_009E5084 *)(local_20g * 32 + (int)&D_00B663C0[0].f08));
    local_14p = local_20g;
    for (local_28h = 1;; local_14p++, local_28h++) {
        if (local_14p >= 8) {
            local_14p = 0;
        }
        local_1Ch = local_14p + 1;
        if (local_1Ch >= 8) {
            local_1Ch = 0;
        }
        if (!D_00B663C0[local_1Ch].f0E) {
            break;
        }
        local_18b->f80 = local_18b->f30;
        local_18b->f84 = local_18b->f34;
        local_18b->f1A0 = *(int *)((char *)local_18b + 336);
        local_18b->f1A4 = *(int *)((char *)local_18b + 340);
        local_18b->f1C8 = *(int *)((char *)local_18b + 376);
        local_18b->f1CC = *(int *)((char *)local_18b + 380);
        local_18b->fD0 = local_18b->f08;
        local_18b->fDC = local_18b->fD8;
        func_00562A85(local_18b, (P_009E5084 *)(local_1Ch * 32 + (int)&D_00B663C0[0].f00), (P_009E5084 *)(local_1Ch * 32 + (int)&D_00B663C0[0].f08));
        func_00562932(local_18b, local_28h, local_2C);
    }
}

/* @draft 0x00562932 ff7 func_00562932 */
void func_00562932(S_00562624_m18 *arg0, int arg1, int arg2)
{
    int local_18;
    int unused_14a;
    int local_10e;
    S_00562932_mC *local_Cg;
    int local_8g;
    int local_4i;

    local_10e = 0x1000 / arg2 * arg1;
    func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 212), local_10e, (P_00A76A28 *)((int)arg0 + 216));
    local_4i = arg0->fD8;
    local_8g = arg0->fDC;
    local_Cg = (S_00562932_mC *)func_00666D07();
    local_18 = arg0->fD0 + arg0->f08 >> 1 >> 2;
    local_Cg->f08 = arg0->f30;
    local_Cg->f10 = arg0->f34;
    local_Cg->f18 = arg0->f80;
    local_Cg->f20 = arg0->f84;
    local_Cg->f04 = local_4i;
    local_Cg->f0C = local_4i;
    local_Cg->f14 = local_8g;
    local_Cg->f1C = local_8g;
    local_Cg->f00 = local_Cg->f00 & 0xffffff | 0x8000000;
    *(u8 *)((char *)local_Cg + 7) = 58;
    func_00666A17(*(int *)((char *)arg0 + 336), *(int *)((char *)arg0 + 376), *(int *)((char *)arg0 + 340), *(int *)((char *)arg0 + 380), arg0->f1A0, arg0->f1C8, arg0->f1A4, arg0->f1CC);
    func_00669EEE((S_00669EEE_m64 *)local_Cg);
    D_00C10118 = (S_0044246C_m50 *)local_Cg;
}

/* @draft 0x00562A85 ff7 func_00562A85 */
void func_00562A85(S_00562624_m18 *arg0, P_009E5084 *arg1, P_009E5084 *arg2)
{
    arg0->f08 = func_00662D3E(arg1, (S_004A9F41_10 *)((int)arg0 + 48), (P_00A21A58 *)((int)arg0 + 4), (int *)((int)arg0 + 12));
    arg0->f150 = func_00660AE7();
    arg0->f178 = func_00660AF4();
    func_00662D3E(arg2, (S_004A9F41_10 *)((int)arg0 + 52), (P_00A21A58 *)((int)arg0 + 4), (int *)((int)arg0 + 12));
    arg0->f154 = func_00660AE7();
    arg0->f17C = func_00660AF4();
}

/* @draft 0x00562B0A ff7 func_00562B0A */
void func_00562B0A(int arg0, int arg1, P_009E5084 *arg2, P_00BADF18 *arg3)
{
    int local_68g[8];
    s16 local_48e[2];
    s16 local_44c;
    int local_40c[8];
    int local_20a[4];
    int local_10o[2];
    int local_8i[2];

    func_00429328(arg0, arg1, (S_00663133_8 *)(int)local_20a);
    local_48e[0] = *(int *)((char *)local_10o + 2) - D_00BEE1F2;
    local_48e[1] = *(int *)((char *)local_10o + 6) - D_00BEE1F6;
    local_44c = *(int *)((char *)local_8i + 2) - D_00BEE1FA;
    func_00663251((int)D_00BEE1E0, (S_00663133_8 *)(int)local_40c);
    func_006617FF((S_005D2B8F_C *)(int)local_40c, (P_009E5084 *)(int)local_48e, (P_00BADF18 *)(int)local_48e);
    func_00661AF5((S_005D2B8F_C *)(int)local_40c, (S_005D2B8F_C *)(int)local_20a, (S_00663133_8 *)(int)local_68g);
    func_006617FF((S_005D2B8F_C *)(int)local_68g, arg2, arg3);
    arg3->f00 += local_48e[0];
    arg3->f02 += local_48e[1];
    arg3->f04 += local_44c;
}

/* @draft 0x00562BD0 ff7 func_00562BD0 */
void func_00562BD0(void)
{
    int unused_3Cg[8];
    S_00562BD0_m1C *local_1Cj;
    int unused_18o[2];
    int local_10;
    int unused_Cb[2];
    S_004FAA1C_m14 *local_4i;

    local_1Cj = (S_00562BD0_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_1Cj->f02 == 1) {
        local_4i = func_005BFA10(1);
        *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_1Cj + 4);
        local_4i->f10 = local_1Cj->f0C;
        func_005BFF63(41, func_005C0035((P_009E5084 *)((int)local_1Cj + 4)), 420);
    } else if (local_1Cj->f02 == 55) {
        func_005BFA10(2);
    }
    if (local_1Cj->f02 > 24 && local_1Cj->f02 < 44) {
        if (local_1Cj->f02 < 31) {
            func_00562DA2(1);
        } else {
            func_00562DA2(0);
        }
    } else if (local_1Cj->f02 == 1) {
        D_00B663B0 = 0;
        D_00B663B8 = 0;
        D_00B663B4 = 0;
        for (local_10 = 0; local_10 < 16; local_10++) {
            D_00B663C0[local_10].f0E = 0;
        }
    }
    if (local_1Cj->f02 == 24) {
        func_005BFF63(41, func_005C0035((P_009E5084 *)((int)local_1Cj + 4)), 419);
    }
    if (local_1Cj->f02 == 40) {
        for (local_10 = 0; local_10 < 10; local_10++) {
            if (D_00B65B20 & 1 << local_10) {
                func_005C00C8(local_10);
            }
        }
        func_005BFF63(41, func_005C0035((P_009E5084 *)((int)local_1Cj + 4)), 424);
    }
    if (local_1Cj->f02 >= 65) {
        local_1Cj->f00 = 0xffff;
    }
    local_1Cj->f02++;
}

/* @draft 0x00562DA2 ff7 func_00562DA2 */
void func_00562DA2(int arg0)
{
    int local_3Cn;
    int local_38g;
    int local_34i;
    int local_30f;
    int local_2Cj;
    S_00562DA2_m28 *local_28;
    int local_24e;
    int local_20b;
    int local_1Cf;
    int local_18p;
    s16 local_14a[2];
    s16 local_10n;
    int local_Cj;
    s16 local_8h[2];
    s16 local_4i;

    local_28 = (S_00562DA2_m28 *)func_00660AC0(0);
    func_00562B0A(3, 6, (P_009E5084 *)D_00B665D8, (P_00BADF18 *)(int)local_8h);
    local_28->f10E = local_8h[0] - D_00B665C0;
    local_28->f112 = 0;
    local_28->f116 = local_4i - D_00B665C4;
    func_00663370((P_00A21A58 *)((int)local_28 + 270), (P_00A21A58 *)((int)local_28 + 270));
    local_8h[0] = D_00B665C0 + (local_28->f10E * 300 >> 12);
    local_4i = D_00B665C4 + (local_28->f116 * 300 >> 12);
    local_14a[0] = D_00B665C0 + (local_28->f10E * 0x1130 >> 12);
    local_10n = D_00B665C4 + (local_28->f116 * 0x1130 >> 12);
    local_14a[1] = D_00B665C2 - 700;
    local_8h[1] = local_14a[1];
    if (arg0) {
        if (!D_00DB2454) {
            local_24e = D_00B663B0;
            local_2Cj = D_00B663B8;
            local_30f = D_00B663B4;
            *(Block8 *)((char *)D_00B663C0 + local_24e * 32) = *(Block8 *)local_8h;
            *(Block8 *)((char *)D_00B663C0 + local_24e * 32 + 8) = *(Block8 *)local_14a;
            D_00B663C0[local_24e].f0E = 1;
            *(Block16 *)((char *)D_00B663D0 + local_24e * 32) = *(Block16 *)((char *)local_28 + 270);
            local_24e++;
            local_30f++;
            if (local_30f >= 8) {
                local_30f = 8;
            }
            if (local_24e >= 8) {
                local_24e = 0;
            }
            if (local_24e == local_2Cj) {
                D_00B663C0[local_2Cj].f0E = 0;
                local_2Cj++;
                local_30f--;
                if (local_30f < 0) {
                    local_30f = 0;
                }
                if (local_2Cj >= 8) {
                    local_2Cj = 0;
                }
            }
            D_00B663B0 = local_24e;
            D_00B663B8 = local_2Cj;
            D_00B663B4 = local_30f;
        }
    } else if (D_00B663B8 != D_00B663B0) {
        local_2Cj = D_00B663B8;
        D_00B663C0[local_2Cj].f0E = 0;
        local_2Cj++;
        if (local_2Cj >= 8) {
            local_2Cj = 0;
        }
        D_00B663B8 = local_2Cj;
    }
    local_28->fD8 = 16;
    local_28->fD4 = 16;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    func_00563B24(local_28, (S_00563B24_C *)(D_00B663B8 * 32 + (int)&D_00B663C0[0].f00), D_00B663B8 * 32 + (int)&D_00B663C0[0].f08);
    local_24e = D_00B663B8;
    local_3Cn = D_00B663B4;
    for (local_38g = 1;; local_24e++, local_38g++) {
        if (local_24e >= 8) {
            local_24e = 0;
        }
        local_2Cj = local_24e + 1;
        if (local_2Cj >= 8) {
            local_2Cj = 0;
        }
        if (!D_00B663C0[local_2Cj].f0E) {
            break;
        }
        *(Block8 *)D_00B65B28 = *(Block8 *)((char *)D_00B663C0 + local_24e * 32);
        *(Block8 *)((char *)local_28 + 32) = *(Block8 *)D_00B65B28;
        *(Block8 *)((char *)D_00B65B28 + 8) = *(Block8 *)((char *)D_00B663C0 + local_24e * 32 + 8);
        *(Block8 *)((char *)local_28 + 40) = *(Block8 *)((char *)D_00B65B28 + 8);
        local_28->f10E = local_28->f20 - D_00B665C0;
        local_28->f112 = 0;
        local_28->f116 = local_28->f24 - D_00B665C4;
        local_28->fE0 = func_00663370((P_00A21A58 *)((int)local_28 + 270), (P_00A21A58 *)((int)local_28 + 270));
        local_28->fE0 = func_006631F6(local_28->fE0);
        local_28->f10E = local_28->f28 - D_00B665C0;
        local_28->f112 = 0;
        local_28->f116 = local_28->f2C - D_00B665C4;
        local_28->fE4 = func_00663370((P_00A21A58 *)((int)local_28 + 270), (P_00A21A58 *)((int)local_28 + 270));
        local_28->fE4 = func_006631F6(local_28->fE4);
        local_28->f10E = D_00B663C0[local_2Cj].f00 - D_00B665C0;
        local_28->f112 = 0;
        local_28->f116 = D_00B663C0[local_2Cj].f04 - D_00B665C4;
        local_28->fE8 = func_00663370((P_00A21A58 *)((int)local_28 + 270), (P_00A21A58 *)((int)local_28 + 270));
        local_28->fE8 = func_006631F6(local_28->fE8);
        local_28->f10E = D_00B663C0[local_2Cj].f08 - D_00B665C0;
        local_28->f112 = 0;
        local_28->f116 = D_00B663C0[local_2Cj].f0C - D_00B665C4;
        local_28->fEC = func_00663370((P_00A21A58 *)((int)local_28 + 270), (P_00A21A58 *)((int)local_28 + 270));
        local_28->fEC = func_006631F6(local_28->fEC);
        *(Block16 *)((char *)local_28 + 270) = *(Block16 *)((char *)D_00B663D0 + local_24e * 32);
        *(Block16 *)((char *)local_28 + 286) = *(Block16 *)((char *)D_00B663D0 + local_2Cj * 32);
        local_Cj = func_005D31B0((P_00A97BB4 *)((int)local_28 + 270), (P_00A97BB4 *)((int)local_28 + 286), (P_00A21A58 *)((int)local_28 + 302));
        local_18p = local_Cj >> 7;
        local_20b = 1;
        if (local_18p > 1) {
            local_28->fE0 = (local_28->fE0 - local_28->fE8) / local_18p;
            local_28->fE4 = (local_28->fE4 - local_28->fEC) / local_18p;
            local_28->fE8 = local_28->fE0;
            local_28->fEC = local_28->fE4;
            local_28->f20 -= D_00B665C0;
            local_28->f24 -= D_00B665C4;
            local_28->f28 -= D_00B665C0;
            local_28->f2C -= D_00B665C4;
            local_28->f1A = local_28->f22;
            local_28->f12 = local_28->f1A;
            for (local_1Cf = 1; local_1Cf < local_18p; local_1Cf++) {
                local_28->f10 = local_28->f20 - (local_28->fE0 * local_28->f10E >> 12);
                local_28->f14 = local_28->f24 - (local_28->fE0 * local_28->f116 >> 12);
                local_28->f18 = local_28->f28 - (local_28->fE4 * local_28->f10E >> 12);
                local_28->f1C = local_28->f2C - (local_28->fE4 * local_28->f116 >> 12);
                local_28->fE0 += local_28->fE8;
                local_28->fE4 += local_28->fEC;
                func_005D3261(local_1Cf * 128, (S_005D3261_C *)((int)local_28 + 240), (S_005D3261_10 *)((int)local_28 + 302));
                func_006617FF((S_005D2B8F_C *)((int)local_28 + 240), (P_009E5084 *)((int)local_28 + 16), (P_00BADF18 *)((int)local_28 + 16));
                func_006617FF((S_005D2B8F_C *)((int)local_28 + 240), (P_009E5084 *)((int)local_28 + 24), (P_00BADF18 *)((int)local_28 + 24));
                D_00B65B28[local_20b].f00 = local_28->f10 + D_00B665C0;
                D_00B65B28[local_20b].f04 = local_28->f14 + D_00B665C4;
                D_00B65B28[local_20b].f08 = local_28->f18 + D_00B665C0;
                D_00B65B28[local_20b].f0C = local_28->f1C + D_00B665C4;
                D_00B65B28[local_20b].f0A = local_28->f12;
                D_00B65B28[local_20b].f02 = D_00B65B28[local_20b].f0A;
                local_20b++;
            }
            local_18p--;
        } else {
            local_18p = 0;
        }
        *(Block8 *)((char *)D_00B65B28 + local_20b * 16) = *(Block8 *)((char *)D_00B663C0 + local_2Cj * 32);
        *(Block8 *)((char *)D_00B65B28 + local_20b * 16 + 8) = *(Block8 *)((char *)D_00B663C0 + local_2Cj * 32 + 8);
        local_18p += 2;
        D_00B663C0[local_24e].f00 += local_28->f10E * 800 >> 12;
        D_00B663C0[local_24e].f04 += local_28->f116 * 800 >> 12;
        D_00B663C0[local_24e].f08 += local_28->f10E * 0x640 >> 12;
        D_00B663C0[local_24e].f0C += local_28->f116 * 0x640 >> 12;
        local_28->fDC = local_28->fD8;
        local_34i = 0x1000 / local_3Cn * local_38g;
        func_00662E1F(120, 26, 26);
        func_0066BCF7((S_0066BCF7_8 *)((int)local_28 + 212), local_34i, (P_00A76A28 *)((int)local_28 + 216));
        func_00663133((S_00663133_8 *)D_00BEE1E0);
        func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
        func_00666D40();
        local_20b = 0x1000 / local_18p;
        local_Cj = local_28->fDC;
        for (local_1Cf = 1; local_1Cf < local_18p; local_1Cf++) {
            for (local_34i = 0; local_34i < 9; local_34i++) {
                *(int *)((char *)local_28 + local_34i * 4 + 128) = *(int *)((char *)local_28 + local_34i * 4 + 48);
                *(int *)((char *)local_28 + local_34i * 4 + 168) = *(int *)((char *)local_28 + local_34i * 4 + 88);
                *(int *)((char *)local_28 + local_34i * 4 + 416) = *(int *)((char *)local_28 + local_34i * 4 + 336);
                *(int *)((char *)local_28 + local_34i * 4 + 456) = *(int *)((char *)local_28 + local_34i * 4 + 376);
            }
            func_00563B24(local_28, (S_00563B24_C *)(local_1Cf * 16 + (int)&D_00B65B28[0].f00), local_1Cf * 16 + (int)&D_00B65B28[0].f08);
            local_30f = local_Cj;
            local_34i = local_20b * local_1Cf;
            func_00662E1F(*(u8 *)((char *)local_28 + 216), *(u8 *)((char *)local_28 + 217), *(u8 *)((char *)local_28 + 218));
            func_0066BCF7((S_0066BCF7_8 *)((int)local_28 + 220), local_34i, (P_00A76A28 *)(int)&local_Cj);
            func_00563997(local_28, local_Cj, local_30f);
        }
    }
}

/* @draft 0x00563997 ff7 func_00563997 */
void func_00563997(S_00562DA2_m28 *arg0, int arg1, int arg2)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    S_00563997_m4 *local_4i;

    local_4i = (S_00563997_m4 *)func_00666D07();
    for (local_8e = 0; local_8e < 8; local_8e++) {
        local_Cd = local_8e + 1;
        local_10i = *(int *)((char *)arg0 + local_8e * 4 + 88) + *(int *)((char *)arg0 + local_Cd * 4 + 88) + *(int *)((char *)arg0 + local_8e * 4 + 168) + *(int *)((char *)arg0 + local_Cd * 4 + 168);
        local_10i = local_10i >> 2 >> 2;
        local_4i->f08 = *(int *)((char *)arg0 + local_Cd * 4 + 48);
        local_4i->f10 = *(int *)((char *)arg0 + local_8e * 4 + 48);
        local_4i->f18 = *(int *)((char *)arg0 + local_Cd * 4 + 128);
        local_4i->f20 = *(int *)((char *)arg0 + local_8e * 4 + 128);
        local_4i->f04 = arg1;
        local_4i->f0C = arg1;
        local_4i->f14 = arg2;
        local_4i->f1C = arg2;
        local_4i->f00 = local_4i->f00 & 0xffffff | 0x8000000;
        *(u8 *)((char *)local_4i + 7) = 58;
        func_00666A17(*(int *)((char *)arg0 + local_Cd * 4 + 336), *(int *)((char *)arg0 + local_Cd * 4 + 376), *(int *)((char *)arg0 + local_8e * 4 + 336), *(int *)((char *)arg0 + local_8e * 4 + 376), *(int *)((char *)arg0 + local_Cd * 4 + 416), *(int *)((char *)arg0 + local_Cd * 4 + 456), *(int *)((char *)arg0 + local_8e * 4 + 416), *(int *)((char *)arg0 + local_8e * 4 + 456));
        func_00669EEE((S_00669EEE_m64 *)local_4i);
    }
    D_00C10118 = (S_0044246C_m50 *)local_4i;
}

/* @draft 0x00563B24 ff7 func_00563B24 */
void func_00563B24(S_00562DA2_m28 *arg0, S_00563B24_C *arg1, int arg2)
{
    int unused_Ch[2];
    int local_4i;

    *(Block8 *)&D_00B66330 = *(Block8 *)arg1;
    *(Block8 *)&D_00B66370 = *(Block8 *)arg2;
    D_00B66350 = D_00B66330 + D_00B66370 >> 1;
    D_00B66354 = D_00B66332[0].f02 + D_00B66374 >> 1;
    D_00B66340 = D_00B66330 + D_00B66350 >> 1;
    D_00B66344 = D_00B66332[0].f02 + D_00B66354 >> 1;
    D_00B66360 = D_00B66350 + D_00B66370 >> 1;
    D_00B66364 = D_00B66354 + D_00B66374 >> 1;
    D_00B66332[0].f06 = D_00B66330 + D_00B66340 >> 1;
    D_00B6633C = D_00B66332[0].f02 + D_00B66344 >> 1;
    D_00B66348 = D_00B66340 + D_00B66350 >> 1;
    D_00B6634C = D_00B66344 + D_00B66354 >> 1;
    D_00B66358 = D_00B66350 + D_00B66360 >> 1;
    D_00B6635C = D_00B66354 + D_00B66364 >> 1;
    D_00B66368 = D_00B66360 + D_00B66370 >> 1;
    D_00B6636C = D_00B66364 + D_00B66374 >> 1;
    for (local_4i = 0; local_4i < 9; local_4i++) {
        D_00B66332[local_4i].f00 = arg1->f02;
        *(int *)((char *)arg0 + local_4i * 4 + 88) = func_00662D3E((P_009E5084 *)((int)&D_00B66330 + local_4i * 8), (S_004A9F41_10 *)((int)arg0 + local_4i * 4 + 48), (P_00A21A58 *)((int)arg0 + 4), (int *)((int)arg0 + 12));
        *(float *)((char *)arg0 + local_4i * 4 + 336) = func_00660AE7();
        *(float *)((char *)arg0 + local_4i * 4 + 376) = func_00660AF4();
    }
}

/* WHAT IT DOES: Draws four of the lights of the effect and pushes them away from the centre.
 * HOW: The slot holds the number of the first light (f18) in the ring of 144. Each light moves
 *      away from D_00B665C0 by the root of its distance figure over 32, and is drawn as a
 *      picture at its size. Each empty if (0) is a test the compiler left out: no code of it is
 *      left, only a gap in the order the registers are used.
 * Entry: the task slot of the running effect (D_00BE3A68).
 * Exit: nothing. */
/* @implements 0x00563D35 ff7 func_00563D35 */
void func_00563D35(void)
{
    S_00563D35_m24 *local_24k;
    S_00663133_8 *local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int unused_10l;
    int local_Ci;
    int local_8h;
    int local_4i;

    local_24k = (S_00563D35_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089EB34 = local_24k->f02;
    local_8h = local_24k->f18;
    D_0089EB28 = func_00688985(0, D_00B665D0);
    D_0089EB2C = func_00688945(0, D_00B665D0);
    for (local_4i = 0; local_4i < 4; local_4i++) {
        if (!D_00DB2454) {
            local_1Cj = D_00B656A0[local_8h].f00 - D_00B665C0;
            local_18e = D_00B656A0[local_8h].f02 - D_00B665C2;
            local_14b = D_00B656A0[local_8h].f04 - D_00B665C4;
            local_Ci = func_00663370((P_00A21A58 *)(int)&local_1Cj, (P_00A21A58 *)(int)&local_1Cj);
            local_Ci = func_006631F6(local_Ci) >> 5;
            D_00B656A0[local_8h].f00 += local_Ci * local_1Cj >> 12;
            D_00B656A0[local_8h].f02 += local_Ci * local_18e >> 12;
            D_00B656A0[local_8h].f04 += local_Ci * local_14b >> 12;
        }
        local_20i = func_005D2AB4((P_009E5084 *)((int)&D_00B656A0[0].f00 + local_8h * 8), D_00B656A0[local_8h].f06, 0);
        if (0) {
            /* left out by the compiler */
        }
        D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_0089EB28, D_00BD27D8 + 112, 12, D_00C10118);
        local_8h++;
        if (local_8h >= 144) {
            local_8h = 0;
        }
    }
    if (local_24k->f02 >= 11) {
        local_24k->f00 = 0xffff;
    }
    if (D_00DB2454) {
        return;
    }
    local_24k->f02++;
}

/* WHAT IT DOES: Draws one light on a circle, which grows and fades.
 * HOW: The place is a point on a circle (f12 the radius, f0C the angle) round the place of the
 *      slot. The colour is 48 less 4 for each frame. The slot is freed at frame 11. Each empty
 *      if (0) is a test the compiler left out: no code of it is left, only a gap in the order
 *      the registers are used.
 * Entry: the task slot of the running effect (D_00BE3A68).
 * Exit: nothing. */
/* @implements 0x00563F2D ff7 func_00563F2D */
void func_00563F2D(void)
{
    int local_3Cn[8];
    S_00563F2D_m1C *local_1Cl;
    s16 local_18g[2];
    s16 local_14e;
    S_00663133_8 *local_10c;
    s16 local_Ch[2];
    s16 local_8g;
    u8 local_4i;

    local_1Cl = (S_00563F2D_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089EB44 = local_1Cl->f02;
    local_4i = 48 - local_1Cl->f02 * 4;
    D_0089EB42 = local_4i;
    D_0089EB41 = D_0089EB42;
    D_0089EB40 = D_0089EB41;
    local_Ch[0] = 0;
    local_Ch[1] = local_1Cl->f0C;
    local_8g = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_Ch, (S_00663133_8 *)(int)local_3Cn);
    local_18g[0] = local_1Cl->f12;
    local_18g[1] = 0;
    local_14e = 0;
    func_006617FF((S_005D2B8F_C *)(int)local_3Cn, (P_009E5084 *)(int)local_18g, (P_00BADF18 *)(int)local_18g);
    local_18g[0] += local_1Cl->f04;
    local_18g[1] += local_1Cl->f06;
    local_14e += local_1Cl->f08;
    local_10c = func_005D2AB4((P_009E5084 *)(int)local_18g, local_1Cl->f10, 0);
    if (0) {
        /* left out by the compiler */
    }
    D_0089EB38 = func_00688985(0, D_00B665D0);
    D_0089EB3C = func_00688945(0, D_00B665D0);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_0089EB38, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_1Cl->f02 >= 11) {
        local_1Cl->f00 = 0xffff;
    }
    if (D_00DB2454) {
        return;
    }
    local_1Cl->f06 += local_1Cl->f14;
    local_1Cl->f0C -= local_1Cl->f0E;
    local_1Cl->f10 += local_1Cl->f10 >> 8;
    local_1Cl->f12 += local_1Cl->f16;
    local_1Cl->f02++;
}

/* WHAT IT DOES: Draws four of the lights of the effect and pulls them to the centre.
 * HOW: The twin of func_00563D35: the direction is turned round, and the step is the root over
 *      64. Each empty if (0) is a test the compiler left out: no code of it is left, only a gap
 *      in the order the registers are used.
 * Entry: the task slot of the running effect (D_00BE3A68).
 * Exit: nothing. */
/* @implements 0x00564101 ff7 func_00564101 */
void func_00564101(void)
{
    S_00564101_m24 *local_24k;
    S_00663133_8 *local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int unused_10l;
    int local_Ci;
    int local_8h;
    int local_4i;

    local_24k = (S_00564101_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089EB54 = local_24k->f02;
    local_8h = local_24k->f18;
    D_0089EB48 = func_00688985(0, D_00B665D0);
    D_0089EB4C = func_00688945(0, D_00B665D0);
    for (local_4i = 0; local_4i < 4; local_4i++) {
        if (!D_00DB2454) {
            local_1Cj = D_00B665C0 - D_00B656A0[local_8h].f00;
            local_18e = D_00B665C2 - D_00B656A0[local_8h].f02;
            local_14b = D_00B665C4 - D_00B656A0[local_8h].f04;
            local_Ci = func_00663370((P_00A21A58 *)(int)&local_1Cj, (P_00A21A58 *)(int)&local_1Cj);
            local_Ci = func_006631F6(local_Ci) >> 6;
            D_00B656A0[local_8h].f00 += local_Ci * local_1Cj >> 12;
            D_00B656A0[local_8h].f02 += local_Ci * local_18e >> 12;
            D_00B656A0[local_8h].f04 += local_Ci * local_14b >> 12;
        }
        local_20i = func_005D2AB4((P_009E5084 *)((int)&D_00B656A0[0].f00 + local_8h * 8), D_00B656A0[local_8h].f06, 0);
        if (0) {
            /* left out by the compiler */
        }
        D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_0089EB48, D_00BD27D8 + 112, 12, D_00C10118);
        local_8h++;
        if (local_8h >= 144) {
            local_8h = 0;
        }
    }
    if (local_24k->f02 >= 11) {
        local_24k->f00 = 0xffff;
    }
    if (D_00DB2454) {
        return;
    }
    local_24k->f02++;
}
